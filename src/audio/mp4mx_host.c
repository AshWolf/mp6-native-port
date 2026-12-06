/* mods branch -- host side of MusyX for MP4 music. See mp4mx.h.
 *
 * Compiled with the "musyx" flavor (MusyX's own headers, no decomp headers).
 * Provides the seven functions MusyX's PC backend expects from the host --
 * renamed to mp4mx_* by that flavor's -D flags -- and the mp4mx_* API.
 *
 * ARAM is a flat host buffer: an "ARAM address" is an offset into it
 * (hw_aramdma.c, PC branch). The audio interface is a 4-deep ring of 5 ms
 * blocks owned by hw_pc.c: each "DMA interrupt" (our call to the registered
 * callback) runs the synth and mixes the next block, and the block to play
 * now is read back with salAiGetPlayBuffer(). */

#include <musyx/musyx.h>
#include <musyx/sal.h>
#include <musyx/hardware.h> /* hwDisableIrq / hwEnableIrq: the PC backend's recursive lock */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "mp4mx.h"

/* ---- host hooks (MusyX calls these under their original names) ---- */

typedef void (*Mp4mxDmaCallback)(void);

#define MP4MX_ARAM_BASE 0x4000u /* same as the GameCube's ARGetBaseAddress() */

static uint8_t *g_aram;
static uint32_t g_aramSize;
static volatile Mp4mxDmaCallback g_dmaCallback;
static volatile int g_dmaRunning;
static volatile int g_ready;

void *mp4mx_ARGetStorageAddress(void) { return g_aram; }
u32 mp4mx_ARGetBaseAddress(void) { return MP4MX_ARAM_BASE; }
u32 mp4mx_ARGetSize(void) { return g_aramSize; }
u32 mp4mx_ARQGetChunkSize(void) { return 0x1000; }

Mp4mxDmaCallback mp4mx_AIRegisterDMACallback(Mp4mxDmaCallback cb)
{
    Mp4mxDmaCallback old = g_dmaCallback;
    g_dmaCallback = cb;
    return old;
}

void mp4mx_AIStartDMA(void) { g_dmaRunning = 1; }
void mp4mx_AIStopDMA(void) { g_dmaRunning = 0; }

/* ---- API ---- */

static void *mp4mx_malloc(size_t n) { return malloc(n); }
static void mp4mx_free(void *p) { free(p); }

int mp4mx_init(int voices, int music, int sfx, uint32_t aramBytes)
{
    SND_HOOKS hooks;

    if (g_ready) {
        return 0;
    }
    g_aramSize = MP4MX_ARAM_BASE + aramBytes;
    g_aram = (uint8_t *)calloc(1, g_aramSize);
    if (g_aram == NULL) {
        fprintf(stderr, "[MP4MX] out of memory for %u bytes of ARAM\n", (unsigned)g_aramSize);
        return -1;
    }
    hooks.malloc = mp4mx_malloc;
    hooks.free = mp4mx_free;
    sndSetHooks(&hooks);
    if (sndInit((u8)voices, (u8)music, (u8)sfx, 1, 0, aramBytes) != 0) {
        fprintf(stderr, "[MP4MX] sndInit failed\n");
        free(g_aram);
        g_aram = NULL;
        return -2;
    }
    sndOutputMode(SND_OUTPUTMODE_STEREO);
    sndVolume(127, 0, 0xFF);
    g_ready = 1;
    fprintf(stderr, "[MP4MX] MusyX up: %d voices (%d music, %d sfx), ARAM %u KiB\n", voices, music,
            sfx, (unsigned)(aramBytes >> 10));
    return 0;
}

int mp4mx_ready(void) { return g_ready; }

int mp4mx_push_group(void *proj, uint16_t gid, void *samples, void *sdir, void *pool)
{
    if (!g_ready) {
        return 0;
    }
    {
        /* The audio thread walks the group tables while it mixes; hold the
         * lock it takes (hw_pc.c) across the whole push. */
        bool ok;
        hwDisableIrq();
        ok = sndPushGroup(proj, (SND_GROUPID)gid, samples, sdir, pool);
        hwEnableIrq();
        return ok ? 1 : 0;
    }
}

int mp4mx_pop_group(void)
{
    if (!g_ready) {
        return 0;
    }
    {
        bool ok;
        hwDisableIrq();
        ok = sndPopGroup();
        hwEnableIrq();
        return ok ? 1 : 0;
    }
}

int mp4mx_swap_song(void *arr, uint32_t size) { return sndSwapSongData(arr, size) ? 1 : 0; }

uint32_t mp4mx_seq_play(uint16_t sgid, uint16_t sid, void *arr, int volume, int speed, int paused)
{
    SND_PLAYPARA para;
    SND_SEQID id;

    if (!g_ready) {
        return MP4MX_SEQ_ERROR;
    }
    memset(&para, 0, sizeof(para));
    para.flags = SND_PLAYPARA_VOLUME;
    para.volume.time = 0;
    para.volume.target = (u8)(volume < 0 ? 0 : (volume > 127 ? 127 : volume));
    if (speed > 0) {
        para.flags |= SND_PLAYPARA_SPEED;
        para.speed = (u16)speed;
    }
    if (paused) {
        para.flags |= SND_PLAYPARA_PAUSE;
    }
    id = sndSeqPlay((SND_GROUPID)sgid, (SND_SONGID)sid, arr, &para);
    return id == SND_ID_ERROR ? MP4MX_SEQ_ERROR : (uint32_t)id;
}

void mp4mx_seq_stop(uint32_t seq) { if (g_ready) sndSeqStop(seq); }
void mp4mx_seq_pause(uint32_t seq) { if (g_ready) sndSeqPause(seq); }
void mp4mx_seq_continue(uint32_t seq) { if (g_ready) sndSeqContinue(seq); }
void mp4mx_seq_speed(uint32_t seq, int speed) { if (g_ready) sndSeqSpeed(seq, (u16)speed); }
int mp4mx_seq_valid(uint32_t seq) { return g_ready && seq != MP4MX_SEQ_ERROR && sndSeqGetValid(seq); }

void mp4mx_seq_volume(uint32_t seq, int volume, int timeMs, int mode)
{
    u8 sndMode;

    if (!g_ready) {
        return;
    }
    if (volume < 0) volume = 0;
    if (volume > 127) volume = 127;
    if (timeMs < 0) timeMs = 0;
    if (timeMs > 0xFFFF) timeMs = 0xFFFF;
    sndMode = mode == MP4MX_VOL_STOP ? SND_SEQVOL_STOP
              : mode == MP4MX_VOL_PAUSE ? SND_SEQVOL_PAUSE : SND_SEQVOL_CONTINUE;
    sndSeqVolume((u8)volume, (u16)timeMs, seq, sndMode);
}

void mp4mx_master_volume(int volume)
{
    if (!g_ready) {
        return;
    }
    sndMasterVolume((u8)(volume & 127), 0, 1, 0);
}

void mp4mx_lock(void) { hwDisableIrq(); }
void mp4mx_unlock(void) { hwEnableIrq(); }

/* Leftover frames of the last block the device didn't take yet. Audio thread only. */
static int16_t g_pending[MP4MX_BLOCK_FRAMES * 2];
static uint32_t g_pendingPos = MP4MX_BLOCK_FRAMES;

static void mp4mx_next_block(void)
{
    u32 len = 0;
    const int16_t *src;

    if (g_dmaCallback != NULL && g_dmaRunning) {
        g_dmaCallback();
    }
    src = (const int16_t *)salAiGetPlayBuffer(&len);
    if (src != NULL && len >= sizeof(g_pending)) {
        memcpy(g_pending, src, sizeof(g_pending));
    } else {
        memset(g_pending, 0, sizeof(g_pending));
    }
    g_pendingPos = 0;
}

void mp4mx_render(int16_t *out, uint32_t frames, int mix, int gain)
{
    if (!g_ready) {
        if (!mix) {
            memset(out, 0, (size_t)frames * 2 * sizeof(int16_t));
        }
        return;
    }
    while (frames > 0) {
        uint32_t n, i;
        if (g_pendingPos >= MP4MX_BLOCK_FRAMES) {
            mp4mx_next_block();
        }
        n = MP4MX_BLOCK_FRAMES - g_pendingPos;
        if (n > frames) {
            n = frames;
        }
        for (i = 0; i < n * 2; i++) {
            int32_t s = ((int32_t)g_pending[g_pendingPos * 2 + i] * gain) >> 8;
            if (mix) {
                s += out[i];
            }
            if (s > 32767) s = 32767;
            if (s < -32768) s = -32768;
            out[i] = (int16_t)s;
        }
        out += n * 2;
        frames -= n;
        g_pendingPos += n;
    }
}
