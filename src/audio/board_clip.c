/* MP6 native port -- a custom board's own recordings: 16-bit stereo WAV files at the mixer's rate, beside the board's
 * file (files/data/<name>.wav of the mod folder), played as they are. For what the game's own effects cannot do:
 * porting/village/awaken_sound.py mixes Chrismouth's awakening scene into four of them.
 *
 * They are loaded before they are needed and let go after, by the game thread; the mixer only reads. Like a costume's
 * voice lines (costume_voice.c) they are not part of a save state.
 */
#include "msm_internal.h"

#include "mp4_data.h" /* mod_file_read */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp6_host_section.h"

#define BC_CLIPS 4
#define BC_FADE (MP6_MSM_OUT_RATE / 5) /* a clip that is stopped goes in 0.2 s */

typedef struct {
    uint8_t *file;
    const int16_t *pcm;
    uint32_t frames, pos;
    int playing;
    uint32_t fade; /* frames left of its fade, 0: not fading */
} BoardClip;

static BoardClip g_clip[BC_CLIPS];

static uint32_t bc_le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* 1 if data/<name>.wav is there and is what the mixer needs. */
int mp6_board_clip_load(int no, const char *name)
{
    char path[64];
    uint8_t *file = NULL;
    const int16_t *pcm = NULL;
    uint32_t frames = 0;
    int size, at, ok = 0;

    if (no < 0 || no >= BC_CLIPS) return 0;
    snprintf(path, sizeof(path), "data/%s.wav", name);
    size = mod_file_read(path, NULL, 0);
    if (size > 44 && size < 16 << 20 && (file = (uint8_t *)malloc((size_t)size)) != NULL &&
        mod_file_read(path, file, size) == size && !memcmp(file, "RIFF", 4) && !memcmp(file + 8, "WAVE", 4)) {
        for (at = 12; at <= size - 8;) {
            uint32_t n = bc_le32(file + at + 4);
            if (n > (uint32_t)(size - at - 8)) break;
            if (!memcmp(file + at, "fmt ", 4) && n >= 16) {
                const uint8_t *f = file + at + 8;
                ok = bc_le32(f) == (1u | 2u << 16) && bc_le32(f + 4) == MP6_MSM_OUT_RATE && f[14] == 16;
            } else if (!memcmp(file + at, "data", 4) && !(at & 1)) {
                pcm = (const int16_t *)(file + at + 8);
                frames = n / 4;
            }
            at += 8 + (int)n + (int)(n & 1);
        }
    }
    if (!ok || !pcm || !frames) {
        printf("[AUDIO] board clip: cannot use %s\n", path);
        free(file);
        file = NULL;
    }
    mp6_lock();
    {
        uint8_t *old = g_clip[no].file;
        memset(&g_clip[no], 0, sizeof(g_clip[no]));
        g_clip[no].file = file;
        g_clip[no].pcm = pcm;
        g_clip[no].frames = file ? frames : 0;
        file = old;
    }
    mp6_unlock();
    free(file);
    return g_clip[no].file != NULL;
}

void mp6_board_clip_play(int no)
{
    if (no < 0 || no >= BC_CLIPS || !g_clip[no].file) return;
    mp6_lock();
    g_clip[no].pos = 0;
    g_clip[no].fade = 0;
    g_clip[no].playing = 1;
    mp6_unlock();
    printf("[AUDIO] board clip %d\n", no);
}

void mp6_board_clip_stop(int no)
{
    if (no < 0 || no >= BC_CLIPS) return;
    mp6_lock();
    if (g_clip[no].playing && !g_clip[no].fade) g_clip[no].fade = BC_FADE;
    mp6_unlock();
}

/* Adds them to the mixer's interleaved stereo output, as loud as the sound effects are set. */
void mp6_board_clip_mix(int16_t *out, uint32_t frames, int masterVol)
{
    uint32_t f;
    int i, k;

    mp6_lock();
    for (i = 0; i < BC_CLIPS; i++) {
        BoardClip *c = &g_clip[i];
        for (f = 0; c->playing && f < frames; f++) {
            float gain = masterVol / 127.0f;
            if (c->pos >= c->frames) {
                c->playing = 0;
                break;
            }
            if (c->fade) {
                gain *= (float)c->fade / BC_FADE;
                if (--c->fade == 0) c->playing = 0;
            }
            for (k = 0; k < 2; k++) {
                int s = out[f * 2 + k] + (int)(c->pcm[c->pos * 2 + k] * gain);
                out[f * 2 + k] = (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
            }
            c->pos++;
        }
    }
    mp6_unlock();
}
