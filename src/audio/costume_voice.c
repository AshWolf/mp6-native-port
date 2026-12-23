/* MP6 native port -- what a character costume changes besides its model (porting/CHARACTER_MODS.md):
 * voice, name and card art. All three are set by the skins menu (src/gx/ui/skins.cpp) and read by
 * the game.
 *
 * A model may carry WAV files in mods/characters/models/<id>/voice/. While that model is over a
 * character, the files play in place of that character's voice lines:
 *     <n>.wav      voice line n (0..23) of the character
 *     any*.wav     every other line, one of them in turn
 * A line with neither keeps the character's own. These have a small mixer of their own rather than
 * msm_bridge.c's voices: those are replayed from a sound id when a save state loads, which a file
 * off disk is not. A line lasts about a second, so save states simply leave it out.
 */
#include "msm_internal.h"

#include <msm_se.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp6_host_section.h"

#define CV_CHARS 11
#define CV_LINES 24
#define CV_ANY 8
#define CV_VOICES 8

typedef struct { int16_t *pcm; uint32_t frames, rate; } CvClip;
typedef struct { CvClip line[CV_LINES], any[CV_ANY]; int anyCount, next; char dir[512]; } CvSet;
typedef struct { const CvClip *clip; uint64_t pos; uint32_t step; float left, right; } CvVoice;

/* First voice line id per character, CharVoiceSeTable order (game/audio.c). */
static const int kVoiceBase[CV_CHARS] = {
    MSM_SE_CHARVOICE_MARIO, MSM_SE_CHARVOICE_LUIGI, MSM_SE_CHARVOICE_PEACH, MSM_SE_CHARVOICE_YOSHI,
    MSM_SE_CHARVOICE_WARIO, MSM_SE_CHARVOICE_DAISY, MSM_SE_CHARVOICE_WALUIGI, MSM_SE_CHARVOICE_KINOPIO,
    MSM_SE_CHARVOICE_TERESA, MSM_SE_CHARVOICE_MINIKOOPAR, MSM_SE_CHARVOICE_KINOPIKO,
};

static CvSet g_set[CV_CHARS];
static CvVoice g_voice[CV_VOICES];

static uint32_t cv_le(const uint8_t *p, int n)
{
    uint32_t v = 0;
    while (n--) v = (v << 8) | p[n];
    return v;
}

/* 16-bit PCM WAV; the first channel only. */
static int cv_load(const char *path, CvClip *out)
{
    uint8_t head[12], chunk[8], fmt[16];
    uint32_t channels = 0, rate = 0, size, i;
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    if (fread(head, 1, 12, f) != 12 || memcmp(head, "RIFF", 4) || memcmp(head + 8, "WAVE", 4)) goto bad;
    while (fread(chunk, 1, 8, f) == 8) {
        size = cv_le(chunk + 4, 4);
        if (!memcmp(chunk, "fmt ", 4) && size >= 16) {
            if (fread(fmt, 1, 16, f) != 16 || cv_le(fmt, 2) != 1 || cv_le(fmt + 14, 2) != 16) goto bad;
            channels = cv_le(fmt + 2, 2);
            rate = cv_le(fmt + 4, 4);
            fseek(f, (long)(size - 16 + (size & 1)), SEEK_CUR);
        } else if (!memcmp(chunk, "data", 4)) {
            int16_t *pcm;
            uint32_t frames;
            if (channels < 1 || channels > 2 || rate < 4000 || rate > 96000 || size > 8u << 20) goto bad;
            frames = size / (2 * channels);
            pcm = frames ? (int16_t *)malloc((size_t)frames * channels * 2) : NULL;
            if (!pcm || fread(pcm, 2 * channels, frames, f) != frames) { free(pcm); goto bad; }
            for (i = 1; i < frames && channels == 2; i++) pcm[i] = pcm[i * 2];
            fclose(f);
            out->pcm = pcm;
            out->frames = frames;
            out->rate = rate;
            return 1;
        } else {
            fseek(f, (long)(size + (size & 1)), SEEK_CUR);
        }
    }
bad:
    fclose(f);
    return 0;
}

/* dir == NULL or "" gives the character its own voice back. Game thread only. */
void mp6_costume_voice_set(int charNo, const char *dir)
{
    CvSet fresh, old;
    char path[600];
    int i, loaded = 0;
    if (charNo < 0 || charNo >= CV_CHARS) return;
    if (!dir) dir = "";
    if (!strcmp(g_set[charNo].dir, dir)) return;
    memset(&fresh, 0, sizeof(fresh));
    snprintf(fresh.dir, sizeof(fresh.dir), "%s", dir);
    if (dir[0]) {
        for (i = 0; i < CV_LINES; i++) {
            snprintf(path, sizeof(path), "%s/%d.wav", dir, i);
            loaded += cv_load(path, &fresh.line[i]);
        }
        for (i = 0; i < CV_ANY; i++) {
            if (i == 0) snprintf(path, sizeof(path), "%s/any.wav", dir);
            else snprintf(path, sizeof(path), "%s/any%d.wav", dir, i + 1);
            fresh.anyCount += cv_load(path, &fresh.any[fresh.anyCount]);
        }
        printf("[AUDIO] costume voice: character %d, %d file(s) from %s\n",
               charNo, loaded + fresh.anyCount, dir);
    }
    mp6_lock();
    for (i = 0; i < CV_VOICES; i++) /* the mixer must let go of what is about to be freed */
        if (g_voice[i].clip >= g_set[charNo].line && g_voice[i].clip < g_set[charNo].any + CV_ANY)
            g_voice[i].clip = NULL;
    old = g_set[charNo];
    g_set[charNo] = fresh;
    mp6_unlock();
    for (i = 0; i < CV_LINES; i++) free(old.line[i].pcm);
    for (i = 0; i < CV_ANY; i++) free(old.any[i].pcm);
}

/* 1 if seId is a voice line a costume replaces (and it is now playing). */
int mp6_costume_voice_play(int seId, int vol, int pan)
{
    const CvClip *clip;
    CvSet *set;
    int c, i, line = -1;
    for (c = 0; c < CV_CHARS && line < 0; c++)
        if (seId >= kVoiceBase[c] && seId < kVoiceBase[c] + CV_LINES) line = seId - kVoiceBase[c];
    if (line < 0) return 0;
    set = &g_set[c - 1];
    if (set->line[line].pcm) clip = &set->line[line];
    else if (set->anyCount) clip = &set->any[set->next++ % set->anyCount];
    else return 0;
    mp6_lock();
    for (i = 0; i < CV_VOICES - 1 && g_voice[i].clip; i++) { }
    g_voice[i].clip = clip;
    g_voice[i].pos = 0;
    g_voice[i].step = (uint32_t)(((uint64_t)clip->rate << 16) / MP6_MSM_OUT_RATE);
    g_voice[i].left = (vol / 127.0f) * ((127 - pan) / 127.0f);
    g_voice[i].right = (vol / 127.0f) * (pan / 127.0f);
    mp6_unlock();
    printf("[AUDIO] costume voice: line %d of character %d (se %d)\n", line, c - 1, seId);
    return 1;
}

/* Adds the playing lines to the mixer's interleaved stereo output. */
void mp6_costume_voice_mix(int16_t *out, uint32_t frames, int masterVol)
{
    const float master = masterVol / 127.0f;
    uint32_t f;
    int i;
    mp6_lock();
    for (i = 0; i < CV_VOICES; i++) {
        CvVoice *v = &g_voice[i];
        for (f = 0; v->clip && f < frames; f++, v->pos += v->step) {
            uint32_t at = (uint32_t)(v->pos >> 16);
            int k;
            if (at >= v->clip->frames) { v->clip = NULL; break; }
            for (k = 0; k < 2; k++) {
                int s = out[f * 2 + k] + (int)(v->clip->pcm[at] * master * (k ? v->right : v->left));
                out[f * 2 + k] = (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
            }
        }
    }
    mp6_unlock();
}

/* The name, in the message files' own coding: character names are messages 0..10, which
 * game/window.c asks here for first. */
static char g_name[CV_CHARS][32];

void mp6_costume_name_set(int charNo, const char *name)
{
    int n = 0;
    if (charNo < 0 || charNo >= CV_CHARS) return;
    for (; name && *name && n < (int)sizeof(g_name[0]) - 1; name++) {
        unsigned char c = (unsigned char)*name;
        if (c == ' ') c = 0x10;
        else if (c == '-') c = '=';
        else if (c == '.') c = 0x85;
        else if (c == '\'') c = '\\';
        else if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) continue;
        g_name[charNo][n++] = (char)c;
    }
    g_name[charNo][n] = '\0';
}

const char *mp6_costume_name(int charNo)
{
    return charNo >= 0 && charNo < CV_CHARS && g_name[charNo][0] ? g_name[charNo] : NULL;
}

/* The card texture porting/menu_art.py draws (models/<id>/card.bin), ready for the GPU. */
#define CV_CARD_BYTES 0x20000 /* 128x512 RGB5A3 */
static _Alignas(32) unsigned char g_card[CV_CHARS][CV_CARD_BYTES];
static int g_cardOn[CV_CHARS];

void mp6_costume_card_set(int charNo, const char *path)
{
    FILE *f;
    if (charNo < 0 || charNo >= CV_CHARS) return;
    g_cardOn[charNo] = 0;
    if (!path || !path[0] || !(f = fopen(path, "rb"))) return;
    g_cardOn[charNo] = fread(g_card[charNo], 1, CV_CARD_BYTES, f) == CV_CARD_BYTES;
    fclose(f);
}

void *mp6_costume_card(int charNo)
{
    return charNo >= 0 && charNo < CV_CHARS && g_cardOn[charNo] ? g_card[charNo] : NULL;
}
