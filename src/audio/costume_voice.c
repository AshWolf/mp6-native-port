/* MP6 native port -- what a character costume changes besides its model (porting/CHARACTER_MODS.md):
 * voice, name, card art and face icons. All are set by the skins menu (src/gx/ui/skins.cpp) and read by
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

#include "datadir_enum.h"
#include "../dvd/dvd_overlay.h"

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
    mp6_lock_init();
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
static char g_name[CV_CHARS][32], g_guestName[CV_CHARS][32];

static void cv_name_encode(char *out, const char *name)
{
    int n = 0;
    for (; name && *name && n < (int)sizeof(g_name[0]) - 1; name++) {
        unsigned char c = (unsigned char)*name;
        if (c == ' ') c = 0x10;
        else if (c == '-') c = '=';
        else if (c == '.') c = 0x85;
        else if (c == '\'') c = '\\';
        else if (c == '?') c = 0xC3;
        else if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) continue;
        out[n++] = (char)c;
    }
    out[n] = '\0';
}

void mp6_costume_name_set(int charNo, const char *name)
{
    if (charNo >= 0 && charNo < CV_CHARS) cv_name_encode(g_name[charNo], name);
}

const char *mp6_costume_name(int charNo)
{
    if (charNo < 0 || charNo >= CV_CHARS) return NULL;
    if (g_guestName[charNo][0]) return g_guestName[charNo];
    return g_name[charNo][0] ? g_name[charNo] : NULL;
}

/* The same name for the minigames' "... Won!" banner: plain capitals. */
char *mp6_costume_banner_name(int charNo)
{
    static char upper[CV_CHARS][32];
    const char *name = mp6_costume_name(charNo);
    int n;
    if (!name) return NULL;
    for (n = 0; name[n]; n++) {
        unsigned char c = (unsigned char)name[n];
        upper[charNo][n] = c == 0x10 ? ' ' : c == '=' ? '-' : c == 0x85 ? '.' : c == '\\' ? '\'' : c == 0xC3 ? '?'
                           : c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
    }
    upper[charNo][n] = '\0';
    return upper[charNo];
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

/* The face pictures (models/<id>/faces.bin, from porting/menu_art.py). The disc keeps one file per
 * character for each place a face is drawn, in character order from `first`; only the pictures
 * differ between characters, so a costume's are written over the base character's as the file is
 * loaded. menu_art.py's FACE_SETS is this table. */
enum { ART_PANEL, ART_WHITE, ART_OCTAGON, ART_BANNER, ART_STRIP, ART_PLAIN, ART_DARK };
static const struct { int dir, other, first, count, art; } kIconSet[] = {
    { DATA_board, DATA_board_us, 54, 14, ART_PANEL },        /* player panels and the map */
    { DATA_board, DATA_board_us, 121, 11, ART_WHITE },       /* roulette */
    { DATA_bpause6, DATA_bpause6_us, 20, 11, ART_OCTAGON },  /* pause menu */
    { DATA_board, DATA_board_us, 147, 11, ART_WHITE },       /* battle minigame picker */
    { DATA_board_us, DATA_board_us, 77, 12, ART_BANNER },    /* "Go, ...!" */
    { DATA_mgconst, DATA_mgconst, 0, 14, ART_PLAIN },        /* minigames' own HUD */
    { DATA_mgconst, DATA_mgconst, 14, 14, ART_DARK },
    { DATA_mgconst, DATA_mgconst, 32, 14, ART_DARK },
    { DATA_bbattle, DATA_bbattle, 15, 13, ART_WHITE },
    { DATA_m603, DATA_m603, 38, 14, ART_PANEL },
    { DATA_m639, DATA_m639, 19, 14, ART_PLAIN },
    { DATA_m655, DATA_m655, 15, 14, ART_PLAIN },
    { DATA_decathlon, DATA_decathlon, 39, 10, ART_WHITE },
    { DATA_mgmbingo, DATA_mgmbingo, 31, 11, ART_WHITE },
    { DATA_mgmtournament, DATA_mgmtournament, 16, 11, ART_WHITE },
    { DATA_micquiz, DATA_micquiz, 109, 10, ART_WHITE },
    { DATA_option, DATA_option, 48, 10, ART_WHITE },
    { DATA_option, DATA_option, 36, 11, ART_STRIP },         /* the other modes' character cards */
    { DATA_mdmic, DATA_mdmic, 29, 11, ART_STRIP },
    { DATA_mdmini, DATA_mdmini, 28, 11, ART_STRIP },
    { DATA_mdsing, DATA_mdsing, 22, 11, ART_STRIP },
    { DATA_mgmbattle, DATA_mgmbattle, 37, 11, ART_STRIP },
};
#define CV_ICON_SETS ((int)(sizeof(kIconSet) / sizeof(kIconSet[0])))
static unsigned char *g_icons[2 * CV_CHARS]; /* each character's, then the guests' */
static long g_iconBytes[2 * CV_CHARS];

static void cv_icons_load(int charNo, const char *path)
{
    FILE *f;
    long size;
    free(g_icons[charNo]);
    g_icons[charNo] = NULL;
    if (!path || !path[0] || !(f = fopen(path, "rb"))) return;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    if (size > 4 && size < 0x1000000 && (g_icons[charNo] = malloc(size)) != NULL) {
        if (fread(g_icons[charNo], 1, size, f) != (size_t)size || memcmp(g_icons[charNo], "FAC1", 4)) {
            free(g_icons[charNo]);
            g_icons[charNo] = NULL;
        }
        g_iconBytes[charNo] = size;
    }
    fclose(f);
}

void mp6_costume_icons_set(int charNo, const char *path)
{
    if (charNo >= 0 && charNo < CV_CHARS) cv_icons_load(charNo, path);
}

/* Someone else plays as this character for a while (a custom board's event), over whatever costume the
 * character has. `folder`: data/ and mp4/data/ as in a build of the character library, for as many
 * characters as wanted, and a faces.bin. NULL: gone again. Shows on what is loaded from then on. */
void mp6_costume_guest_set(int charNo, const char *name, const char *folder)
{
    char path[1300];
    if (charNo < 0 || charNo >= CV_CHARS) return;
    cv_name_encode(g_guestName[charNo], folder ? name : NULL);
    snprintf(path, sizeof(path), "%s/faces.bin", folder ? folder : "");
    cv_icons_load(CV_CHARS + charNo, folder ? path : NULL);
    mp6_dvd_overlay_guest_set(charNo, folder);
}

static uint32_t cv_be32(const unsigned char *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

/* Set by the skins menu (src/gx/ui/skins.cpp): reads the selection, which calls the setters above.
 * Starting straight into a board gets here before anything has opened the menu. */
void (*mp6_costume_sync_hook)(void);

void mp6_mg_faces_patch(int dataNum, void *data); /* src/mp4/mg_faces.c */
void mp6_board_logo_patch(int dataNum, void *data); /* src/mp4/board_pictures.c */

/* game/data.c calls this with every file it has just unpacked, still as it is on disc (an ANIM's
 * header holds big-endian offsets: its first bitmap's at 16, then size at +8 and pixels at +16). */
void mp6_costume_icons_patch(int dataNum, void *data)
{
    unsigned char *anim = data;
    int set;
    mp6_mg_faces_patch(dataNum, data); /* MP4's and MP7's minigames */
    mp6_board_logo_patch(dataNum, data); /* custom boards */
    for (set = 0; set < CV_ICON_SETS; set++) {
        int dir = dataNum & ~0xFFFF, charNo = (dataNum & 0xFFFF) - kIconSet[set].first;
        uint32_t bmp, fmt, bytes, colours;
        long at;
        if (dir != kIconSet[set].dir && dir != kIconSet[set].other) continue;
        if (charNo < 0 || charNo >= kIconSet[set].count || !anim) continue;
        /* after the characters come Koopa Kid's colours; the banners and board battle have fewer */
        if (kIconSet[set].art == ART_BANNER) {
            if (charNo >= 10) charNo--;
        } else if (kIconSet[set].count == 13 ? charNo >= 10 : charNo >= CV_CHARS) {
            charNo = 9;
        }
        if (mp6_costume_sync_hook) mp6_costume_sync_hook();
        if (g_icons[CV_CHARS + charNo]) charNo += CV_CHARS;
        if (!g_icons[charNo]) return;
        bmp = cv_be32(anim + 16);
        if (bmp > 0x1000) return;
        fmt = anim[bmp + 1] & 0xF;
        colours = (anim[bmp + 2] << 8 | anim[bmp + 3]) & 0x7FFF;
        bytes = cv_be32(anim + bmp + 8);
        /* kind, format, palette entries, texel bytes, texels, palette */
        for (at = 4; at + 8 <= g_iconBytes[charNo];) {
            const unsigned char *p = g_icons[charNo] + at;
            uint32_t entries = p[2] << 8 | p[3], size = cv_be32(p + 4);
            at += 8 + (long)size + 2 * entries;
            if (p[0] != kIconSet[set].art || p[1] != fmt || size != bytes) continue;
            if (at > g_iconBytes[charNo] || (entries && entries > colours)) return;
            memcpy(anim + cv_be32(anim + bmp + 16), p + 8, size);
            if (entries) memcpy(anim + cv_be32(anim + bmp + 12), p + 8 + size, 2 * entries);
            return;
        }
        return;
    }
}
