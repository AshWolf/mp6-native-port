/* mods branch -- MP4 sound in Starlit, MP6-side glue. See mp4_music.h.
 *
 * MP4's sound manager itself (groups, songs, sound effects) is the port in
 * src/audio/mp4msm.c, which runs on MusyX (src/audio/mp4mx_host.c). This
 * file feeds it the .msm through the DVD layer, runs its 15 ms periodic pass
 * from the game tick, hands MP6's master volumes to MusyX, maps MP6 stream
 * slots onto host music players, and plays MP4's .pdt jingles, which MP4
 * streamed outside MusyX (msmstream.c) and which are decoded here whole on
 * start, like msm_bridge.c does for MP6's own streams.
 */

#include "dolphin.h"
#include "game/msm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_music.h"
#include "../audio/mp4mx.h"
#include "../audio/mp4msm.h"
#include "../audio/dspadpcm.h"
/* This file's state mirrors MusyX's and is tied to the audio thread, and MusyX is carved out of
 * savestates, so this file is too: after its headers, see mp6_host_section.h. */
#include "mp6_host_section.h"

#define MP4MSM_PATH "mp4:/sound/mpgcsnd.msm"
#define MP4PDT_PATH "mp4:/sound/mpgcstr.pdt"
#define MP4_OUT_RATE 32000

extern int g_masterVol;   /* msm_bridge.c: MP6's stream (music) master volume */
extern int g_seMasterVol; /* msm_bridge.c: MP6's sound-effect master volume */
void mp6_msm_wav_arm_mp4(void); /* msm_bridge.c: starts MP6_AUDIO_WAV_DUMP's window */

static int g_soundTried, g_soundOk;
static int g_periodicAccUs;
static int g_lastMusVol = -1, g_lastSeVol = -1;
static int g_capArmed;

static u32 Be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static u16 Be16(const u8 *p) { return (u16)((p[0] << 8) | p[1]); }

static int ReadFile(const char *path, u32 ofs, u32 len, void *dst)
{
    DVDFileInfo fi;
    int ok;

    if (len == 0) {
        return 1;
    }
    if (!DVDOpen((char *)path, &fi)) {
        return 0;
    }
    ok = ofs <= fi.length && len <= fi.length - ofs && DVDReadPrio(&fi, dst, (s32)len, (s32)ofs, 2) > 0;
    DVDClose(&fi);
    return ok;
}

static int MsmRead(uint32_t ofs, uint32_t len, void *dst) { return ReadFile(MP4MSM_PATH, ofs, len, dst); }

int mp4_sound_init(void)
{
    if (!g_soundTried) {
        g_soundTried = 1;
        g_soundOk = mp4msm_init(MsmRead) == 0;
        if (!g_soundOk) {
            printf("[MP4SND] MP4 sound is off (no MP4 disc or its sound bank didn't load)\n");
        }
    }
    return g_soundOk;
}

/* ---- MP6 stream slots -> MP4 host music players ---- */

static int SlotChan(int slot) { return MP4MSM_MUS_CHAN_HOST + slot; }

static int SlotValid(int slot) { return slot >= 0 && slot < MP4_MUS_SLOTS && slot < MP4MSM_MUS_HOST_CHANS; }

int mp4_music_play(int slot, int musId, int vol, int fadeInMs, int paused)
{
    Mp4MsmMusParam param;
    int grp, r;

    if (!SlotValid(slot)) {
        return MSM_ERR_CHANLIMIT;
    }
    if (!mp4_sound_init()) {
        return MSM_ERR_OPENFAIL;
    }
    grp = mp4msm_song_group(musId);
    if (grp > 0) {
        r = mp4msm_load_group(grp); /* > 0 names a group it had to evict */
        if (r < 0) {
            printf("[MP4SND] song %#x: group %d didn't load (%d)\n", musId, grp, r);
            return r;
        }
    }
    memset(&param, 0, sizeof(param));
    param.flag = MP4MSM_MUSPARAM_CHAN | MP4MSM_MUSPARAM_VOL;
    param.chan = SlotChan(slot);
    param.vol = vol < 0 ? 127 : (vol > 127 ? 127 : vol);
    if (fadeInMs > 0) {
        param.flag |= MP4MSM_MUSPARAM_FADESPEED;
        param.fadeSpeed = fadeInMs;
    }
    if (paused) {
        param.flag |= MP4MSM_MUSPARAM_PAUSE;
    }
    r = mp4msm_mus_play(musId, &param);
    printf("[MP4SND] slot %d: song %#x (group %d)%s -> %d\n", slot, musId, grp, paused ? " paused" : "", r);
    return r < 0 ? r : 0;
}

void mp4_music_stop(int slot, int fadeMs)
{
    if (SlotValid(slot) && g_soundOk) {
        mp4msm_mus_stop(SlotChan(slot), fadeMs > 0 ? fadeMs : 0);
    }
}

void mp4_music_pause(int slot, int pause, int fadeMs)
{
    if (SlotValid(slot) && g_soundOk) {
        mp4msm_mus_pause(SlotChan(slot), pause, fadeMs > 0 ? fadeMs : 0);
    }
}

void mp4_music_set_volume(int slot, int vol)
{
    if (SlotValid(slot) && g_soundOk) {
        mp4msm_mus_set_vol(SlotChan(slot), vol < 0 ? 0 : (vol > 127 ? 127 : vol), 0);
    }
}

int mp4_music_status(int slot)
{
    if (!SlotValid(slot) || !g_soundOk) {
        return MSM_STREAM_DONE;
    }
    switch (mp4msm_mus_status(SlotChan(slot))) {
    case MP4MSM_MUS_PLAY:
        return MSM_STREAM_PLAY;
    case MP4MSM_MUS_PAUSE:
        return MSM_STREAM_PAUSEIN;
    default:
        return MSM_STREAM_DONE;
    }
}

int mp4_music_slot_busy(int slot) { return mp4_music_status(slot) != MSM_STREAM_DONE; }

/* ======================================================================
 * MP4 jingles (.pdt streams)
 * ====================================================================== */

typedef struct {
    int active, paused, loop;
    int16_t *pcm;      /* interleaved stereo */
    uint32_t frames, loopStart;
    uint64_t posQ16, stepQ16;
    float gainL, gainR;
    float fade, fadeStep; /* fadeStep < 0: fading out to a stop */
} Mp4Jingle;

static Mp4Jingle g_jingle[MP4_JINGLE_SLOTS];
static int g_pdtTried, g_pdtOk;
static u32 g_pdtStreamMax, g_pdtListOfs, g_pdtCoefOfs, g_pdtRate;

static int PdtInit(void)
{
    u8 h[32];

    if (g_pdtTried) {
        return g_pdtOk;
    }
    g_pdtTried = 1;
    if (!ReadFile(MP4PDT_PATH, 0, sizeof(h), h) || Be16(h) != 1) {
        printf("[MP4SND] %s missing or not a v1 stream bank; MP4 jingles are off\n", MP4PDT_PATH);
        return 0;
    }
    g_pdtStreamMax = Be16(h + 2);
    g_pdtRate = Be32(h + 8);
    g_pdtListOfs = Be32(h + 16);
    g_pdtCoefOfs = Be32(h + 20);
    g_pdtOk = g_pdtStreamMax > 0 && g_pdtRate >= 8000;
    return g_pdtOk;
}

static int DecodeSub(u32 sampleOfs, int coefIdx, u32 adpcmFrames, int16_t *out, int stride)
{
    u8 coefRaw[32];
    MP6AdpcmCoefTable coef;
    MP6AdpcmState st = { 0, 0 };
    u8 *raw;
    int16_t *mono;
    u32 i, n = adpcmFrames * 14;

    if (!ReadFile(MP4PDT_PATH, g_pdtCoefOfs + (u32)coefIdx * 32, 32, coefRaw)) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        ((int16_t *)coef.coef)[i] = (int16_t)Be16(coefRaw + i * 2);
    }
    raw = (u8 *)malloc(adpcmFrames * 8);
    mono = (int16_t *)malloc(n * sizeof(int16_t));
    if (raw == NULL || mono == NULL || !ReadFile(MP4PDT_PATH, sampleOfs, adpcmFrames * 8, raw)) {
        free(raw);
        free(mono);
        return 0;
    }
    mp6_dspadpcm_decode(raw, adpcmFrames, &coef, &st, mono);
    for (i = 0; i < n; i++) {
        out[i * 2 + stride] = mono[i];
    }
    free(raw);
    free(mono);
    return 1;
}

int mp4_jingle_play(int streamId, int vol, int pan)
{
    u8 ofsRaw[4], pack[32];
    u32 packOfs, endByte, loopByte, frames, adpcmFrames;
    int stereo, slot, packVol, packPan, rate;
    int16_t *pcm;
    float g;
    Mp4Jingle j;

    if (!mp4_sound_init() || !PdtInit()) { /* the jingle mixer shares MusyX's lock */
        return MSM_ERR_OPENFAIL;
    }
    if (streamId < 0 || (u32)streamId >= g_pdtStreamMax) {
        return MSM_ERR_INVALIDID;
    }
    if (!ReadFile(MP4PDT_PATH, g_pdtListOfs + (u32)streamId * 4, 4, ofsRaw)) {
        return MSM_ERR_READFAIL;
    }
    packOfs = Be32(ofsRaw);
    if (packOfs == 0) {
        return MSM_ERR_REMOVEDID;
    }
    if (!ReadFile(MP4PDT_PATH, packOfs, 32, pack)) {
        return MSM_ERR_READFAIL;
    }
    stereo = pack[0] & 1; /* bit0 stereo, bit1 loop: see msm_bridge.c's header */
    packVol = (s8)pack[1];
    packPan = (s8)pack[2];
    rate = Be16(pack + 6) ? Be16(pack + 6) : (int)g_pdtRate;
    endByte = (Be32(pack + 8) >> 1) & ~0x1Fu;
    loopByte = (Be32(pack + 12) >> 1) & ~0x7u;
    adpcmFrames = endByte / 8;
    if (adpcmFrames == 0 || adpcmFrames > 0x400000) {
        return MSM_ERR_INVALIDFILE;
    }
    frames = adpcmFrames * 14;
    pcm = (int16_t *)calloc((size_t)frames * 2, sizeof(int16_t));
    if (pcm == NULL) {
        return MSM_ERR_OUTOFMEM;
    }
    if (!DecodeSub(Be32(pack + 16), (s16)Be16(pack + 20), adpcmFrames, pcm, 0)
        || !DecodeSub(stereo ? Be32(pack + 24) : Be32(pack + 16),
                      stereo ? (s16)Be16(pack + 28) : (s16)Be16(pack + 20), adpcmFrames, pcm, 1)) {
        free(pcm);
        return MSM_ERR_READFAIL;
    }

    memset(&j, 0, sizeof(j));
    j.active = 1;
    j.loop = (pack[0] & 2) != 0;
    j.pcm = pcm;
    j.frames = frames;
    j.loopStart = (loopByte / 8) * 14;
    if (j.loopStart >= frames) j.loopStart = 0;
    j.stepQ16 = ((uint64_t)rate << 16) / MP4_OUT_RATE;
    if (vol < 0) vol = 127;
    if (vol > 127) vol = 127;
    g = (packVol / 127.0f) * (vol / 127.0f);
    if (stereo) {
        j.gainL = j.gainR = g;
    } else {
        int p = pan + packPan - 64;
        float l, r;
        if (p < 0) p = 0;
        if (p > 127) p = 127;
        l = (127 - p) / 63.5f;
        r = p / 63.5f;
        j.gainL = g * (l > 1.0f ? 1.0f : l);
        j.gainR = g * (r > 1.0f ? 1.0f : r);
    }
    j.fade = 1.0f;

    mp4mx_lock();
    for (slot = 0; slot < MP4_JINGLE_SLOTS && g_jingle[slot].active; slot++) {
    }
    if (slot == MP4_JINGLE_SLOTS) {
        mp4mx_unlock();
        free(pcm);
        return MSM_ERR_CHANLIMIT;
    }
    pcm = g_jingle[slot].pcm; /* a finished jingle's buffer, freed below */
    g_jingle[slot] = j;
    mp4mx_unlock();
    free(pcm);
    printf("[MP4SND] jingle %d -> handle %d (%.1f s%s)\n", streamId, slot, frames / (double)rate,
           j.loop ? ", loops" : "");
    return slot;
}

void mp4_jingle_stop(int handle, int fadeMs)
{
    if (!g_soundOk || handle < 0 || handle >= MP4_JINGLE_SLOTS) {
        return;
    }
    mp4mx_lock();
    if (g_jingle[handle].active) {
        if (fadeMs > 0 && !g_jingle[handle].paused) {
            g_jingle[handle].fadeStep = -1.0f / (fadeMs * (MP4_OUT_RATE / 1000.0f));
        } else {
            g_jingle[handle].active = 0;
        }
    }
    mp4mx_unlock();
}

void mp4_jingle_stop_all(int fadeMs)
{
    int i;
    for (i = 0; i < MP4_JINGLE_SLOTS; i++) {
        mp4_jingle_stop(i, fadeMs);
    }
}

int mp4_jingle_status(int handle)
{
    int r;
    if (!g_soundOk || handle < 0 || handle >= MP4_JINGLE_SLOTS) {
        return MSM_STREAM_DONE;
    }
    mp4mx_lock();
    r = !g_jingle[handle].active ? MSM_STREAM_DONE : g_jingle[handle].paused ? MSM_STREAM_PAUSEIN : MSM_STREAM_PLAY;
    mp4mx_unlock();
    return r;
}

static void JinglesPause(int pause)
{
    int i;
    mp4mx_lock();
    for (i = 0; i < MP4_JINGLE_SLOTS; i++) {
        g_jingle[i].paused = g_jingle[i].active && pause;
    }
    mp4mx_unlock();
}

/* Audio thread, under mp4mx_lock. */
static void JinglesMix(int16_t *out, uint32_t frames, float master)
{
    int i;
    for (i = 0; i < MP4_JINGLE_SLOTS; i++) {
        Mp4Jingle *j = &g_jingle[i];
        uint32_t f;
        if (!j->active || j->paused) {
            continue;
        }
        for (f = 0; f < frames; f++) {
            uint32_t idx = (uint32_t)(j->posQ16 >> 16);
            int32_t l, r;
            if (idx >= j->frames) {
                if (!j->loop) {
                    j->active = 0;
                    break;
                }
                j->posQ16 = (uint64_t)j->loopStart << 16;
                idx = j->loopStart;
            }
            l = out[f * 2] + (int32_t)(j->pcm[idx * 2] * j->gainL * j->fade * master);
            r = out[f * 2 + 1] + (int32_t)(j->pcm[idx * 2 + 1] * j->gainR * j->fade * master);
            out[f * 2] = (int16_t)(l > 32767 ? 32767 : (l < -32768 ? -32768 : l));
            out[f * 2 + 1] = (int16_t)(r > 32767 ? 32767 : (r < -32768 ? -32768 : r));
            j->posQ16 += j->stepQ16;
            if (j->fadeStep < 0.0f) {
                j->fade += j->fadeStep;
                if (j->fade <= 0.0f) {
                    j->active = 0;
                    break;
                }
            }
        }
    }
}

/* ====================================================================== */

void mp4_sound_pause_all(int music, int se, int pause, int fadeMs)
{
    if (!g_soundOk) {
        return;
    }
    if (music) {
        mp4msm_mus_pause_all(pause, fadeMs);
        JinglesPause(pause);
    }
    if (se) {
        mp4msm_se_pause_all(pause, fadeMs);
    }
}

void mp4_music_frame(void)
{
    int musVol, seVol;

    if (!g_soundOk) {
        return;
    }
    /* MP4 ran its periodic pass every third 5 ms audio frame; here it runs in game time. */
    g_periodicAccUs += 1000000 / 60;
    while (g_periodicAccUs >= 15000) {
        g_periodicAccUs -= 15000;
        mp4msm_periodic();
    }
    if (!g_capArmed) {
        int i, jingle = 0;
        for (i = 0; i < MP4_JINGLE_SLOTS; i++) {
            jingle |= g_jingle[i].active;
        }
        if (jingle || mp4msm_mus_num_play(0) > 0 || mp4msm_se_num_play(0) > 0) {
            g_capArmed = 1;
            mp6_msm_wav_arm_mp4();
        }
    }
    musVol = g_masterVol;
    seVol = g_seMasterVol;
    if (musVol != g_lastMusVol) {
        g_lastMusVol = musVol;
        mp4msm_mus_master_volume(musVol);
    }
    if (seVol != g_lastSeVol) {
        g_lastSeVol = seVol;
        mp4msm_se_master_volume(seVol);
    }
}

void mp4_music_render_add(int16_t *out, uint32_t frames, int masterVol)
{
    if (!g_soundOk) {
        return;
    }
    /* MusyX applies MP6's master volumes itself (mp4_music_frame). */
    mp4mx_render(out, frames, 1, 256);
    if (!g_pdtOk) {
        return;
    }
    if (masterVol < 0) masterVol = 0;
    if (masterVol > 127) masterVol = 127;
    mp4mx_lock();
    JinglesMix(out, frames, masterVol / 127.0f);
    mp4mx_unlock();
}
