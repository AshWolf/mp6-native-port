/* mods branch -- MP4 music through MusyX. See mp4_music.h.
 *
 * Reads MP4's sound bank mp4:/sound/mpgcsnd.msm (MSM version 2, big-endian)
 * the way MP4's own msm library does (MP4 decomp src/msm/msmsys.c and
 * msmmus.c), but only the music side: MP6's own engine keeps the sound
 * effects.
 *
 * The bank, as MP4 USA ships it:
 *   header 0x60 bytes, then an info block (voice counts, ARAM size, base
 *   groups), a 0x20-byte record per group, and a 0x10-byte record per song.
 *   Each group's data blob opens with four offsets (pool, project, sample
 *   directory, songs), and its samples sit in a separate region.
 *   Songs live in "stack A" groups (stackNo 0): group 94 (gid 0x65) and 95
 *   are base groups, the rest each hold one board or mode's songs, e.g. group
 *   96 (gid 0x67) = Toad's Midway Madness, songs 0x0D-0x10.
 *
 * Group handling: the stack-A base groups are pushed once, at first use. At
 * most one other song group is loaded at a time; playing a song from a
 * different group stops whatever uses the old one, pops it and pushes the
 * new one (MusyX's group stack is LIFO). MP4 kept two; one is enough for a
 * board and its event tunes, which share a group.
 */

#include "dolphin.h"
#include "game/msm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_music.h"
#include "../audio/mp4mx.h"
/* This file's state mirrors MusyX's (which groups are pushed, which songs play), and MusyX is
 * carved out of savestates, so this has to be too: after its headers, see mp6_host_section.h. */
#include "mp6_host_section.h"

#define MP4MUS_PATH "mp4:/sound/mpgcsnd.msm"
#define MP4MUS_MAX_GROUPS 256
#define MP4MUS_MAX_SONGS 256

typedef struct {
    u16 gid;
    s8 stackNo;
    s8 subGrpId;
    u32 dataOfs, dataSize, sampOfs, sampSize;
} Mp4MusGroup;

typedef struct {
    u16 sgid, sid;
    u32 songOfs, songSize;
    s8 songGrp;
    s8 vol;
} Mp4MusSong;

typedef struct {
    int grpIdx;     /* index into groups[], -1 = free */
    u8 *blob;       /* group data (project/pool converted in place by MusyX) */
    u8 *samples;
    u8 swapped[MP4MUS_MAX_SONGS]; /* song arrangement already in host order */
} Mp4MusLoaded;

enum { SLOT_FREE, SLOT_PLAY, SLOT_PAUSING, SLOT_PAUSED, SLOT_UNPAUSING, SLOT_STOPPING };

typedef struct {
    int state;
    int musId;
    u32 seq;
    int vol;        /* 0-127 caller volume */
    int target;     /* volume handed to MusyX: song vol * caller vol / 127 */
    int fadeTicks;  /* ticks left in a pause/unpause fade */
} Mp4MusSlot;

static int g_tried, g_ok;
static Mp4MusGroup g_groups[MP4MUS_MAX_GROUPS];
static int g_groupCount;
static Mp4MusSong g_songs[MP4MUS_MAX_SONGS];
static int g_songCount;
static u32 g_grpDataOfs, g_sampOfs;
static Mp4MusLoaded g_base[8];
static int g_baseCount;
static Mp4MusLoaded g_dyn = { -1 };
static Mp4MusSlot g_slot[MP4_MUS_SLOTS];

static u32 Be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static u16 Be16(const u8 *p) { return (u16)((p[0] << 8) | p[1]); }

static BOOL ReadRange(u32 ofs, u32 len, void *dst)
{
    DVDFileInfo fi;
    BOOL ok;

    if (len == 0) {
        return TRUE;
    }
    if (!DVDOpen(MP4MUS_PATH, &fi)) {
        return FALSE;
    }
    ok = ofs <= fi.length && len <= fi.length - ofs && DVDReadPrio(&fi, dst, (s32)len, (s32)ofs, 2) > 0;
    DVDClose(&fi);
    return ok;
}

static int LoadGroup(int grpIdx, Mp4MusLoaded *out)
{
    const Mp4MusGroup *g = &g_groups[grpIdx];
    u8 *blob, *samp;
    u32 poolOfs, projOfs, sdirOfs;

    if (g->dataSize < 16) {
        return MSM_ERR_INVALIDFILE;
    }
    blob = (u8 *)malloc(g->dataSize);
    samp = (u8 *)malloc(g->sampSize ? g->sampSize : 32);
    if (blob == NULL || samp == NULL) {
        free(blob);
        free(samp);
        return MSM_ERR_OUTOFMEM;
    }
    if (!ReadRange(g_grpDataOfs + g->dataOfs, g->dataSize, blob)
        || !ReadRange(g_sampOfs + g->sampOfs, g->sampSize, samp)) {
        free(blob);
        free(samp);
        return MSM_ERR_READFAIL;
    }
    poolOfs = Be32(blob);
    projOfs = Be32(blob + 4);
    sdirOfs = Be32(blob + 8);
    if (poolOfs >= g->dataSize || projOfs >= g->dataSize || sdirOfs >= g->dataSize
        || !mp4mx_push_group(blob + projOfs, g->gid, samp, blob + sdirOfs, blob + poolOfs)) {
        printf("[MP4MUS] couldn't push group %d (gid %#x)\n", grpIdx, g->gid);
        free(blob);
        free(samp);
        return MSM_ERR_GRP_FAILPUSH;
    }
    memset(out, 0, sizeof(*out));
    out->grpIdx = grpIdx;
    out->blob = blob;
    out->samples = samp;
    printf("[MP4MUS] loaded group %d (gid %#x): %u bytes data, %u bytes samples\n", grpIdx, g->gid,
           (unsigned)g->dataSize, (unsigned)g->sampSize);
    return 0;
}

static void FreeLoaded(Mp4MusLoaded *l)
{
    free(l->blob);
    free(l->samples);
    memset(l, 0, sizeof(*l));
    l->grpIdx = -1;
}

static BOOL Init(void)
{
    u8 header[0x60];
    u8 info[0x40];
    u8 *tab;
    u32 infoOfs, infoSize, grpInfoOfs, grpInfoSize, musOfs, musSize, aramSize;
    int voices, music, sfx, baseGrpNum, i;

    if (g_tried) {
        return g_ok;
    }
    g_tried = TRUE;
    g_dyn.grpIdx = -1;
    if (!ReadRange(0, sizeof(header), header) || Be32(header) != 0x47534E44 /* 'GSND' */
        || Be32(header + 4) != 2) {
        printf("[MP4MUS] %s missing or not an MSM v2 bank; MP4 music is off\n", MP4MUS_PATH);
        return FALSE;
    }
    infoOfs = Be32(header + 0x10);
    infoSize = Be32(header + 0x14);
    grpInfoOfs = Be32(header + 0x20);
    grpInfoSize = Be32(header + 0x24);
    musOfs = Be32(header + 0x28);
    musSize = Be32(header + 0x2C);
    g_grpDataOfs = Be32(header + 0x38);
    g_sampOfs = Be32(header + 0x40);
    if (infoSize < sizeof(info) || !ReadRange(infoOfs, sizeof(info), info)) {
        return FALSE;
    }
    voices = (s8)info[0];
    music = (s8)info[1];
    sfx = (s8)info[2];
    aramSize = Be32(info + 0x14);
    baseGrpNum = (s8)info[0x28];

    g_groupCount = (int)(grpInfoSize / 0x20);
    if (g_groupCount > MP4MUS_MAX_GROUPS) g_groupCount = MP4MUS_MAX_GROUPS;
    g_songCount = (int)(musSize / 0x10);
    if (g_songCount > MP4MUS_MAX_SONGS) g_songCount = MP4MUS_MAX_SONGS;
    tab = (u8 *)malloc(g_groupCount * 0x20 + g_songCount * 0x10);
    if (tab == NULL || !ReadRange(grpInfoOfs, g_groupCount * 0x20, tab)
        || !ReadRange(musOfs, g_songCount * 0x10, tab + g_groupCount * 0x20)) {
        free(tab);
        return FALSE;
    }
    for (i = 0; i < g_groupCount; i++) {
        const u8 *p = tab + i * 0x20;
        g_groups[i].gid = Be16(p);
        g_groups[i].stackNo = (s8)p[2];
        g_groups[i].subGrpId = (s8)p[3];
        g_groups[i].dataOfs = Be32(p + 4);
        g_groups[i].dataSize = Be32(p + 8);
        g_groups[i].sampOfs = Be32(p + 12);
        g_groups[i].sampSize = Be32(p + 16);
    }
    for (i = 0; i < g_songCount; i++) {
        const u8 *p = tab + g_groupCount * 0x20 + i * 0x10;
        g_songs[i].sgid = Be16(p);
        g_songs[i].sid = Be16(p + 2);
        g_songs[i].songOfs = Be32(p + 4);
        g_songs[i].songSize = Be32(p + 8);
        g_songs[i].songGrp = (s8)p[12];
        g_songs[i].vol = (s8)p[13];
    }
    free(tab);

    if (mp4mx_init(voices, music, sfx, aramSize) != 0) {
        return FALSE;
    }
    /* The base groups on the song stack (MP4's stack A); the others are sound effects. */
    for (i = 0; i < baseGrpNum && i < 23; i++) {
        int grp = (s8)info[0x29 + i];
        if (grp > 0 && grp < g_groupCount && g_groups[grp].stackNo == 0
            && g_baseCount < (int)(sizeof(g_base) / sizeof(g_base[0]))) {
            if (LoadGroup(grp, &g_base[g_baseCount]) == 0) {
                g_baseCount++;
            }
        }
    }
    g_ok = TRUE;
    printf("[MP4MUS] ready: %d songs, %d groups, %d base song groups\n", g_songCount, g_groupCount,
           g_baseCount);
    return TRUE;
}

static Mp4MusLoaded *FindLoaded(int grpIdx)
{
    int i;
    for (i = 0; i < g_baseCount; i++) {
        if (g_base[i].grpIdx == grpIdx) {
            return &g_base[i];
        }
    }
    return g_dyn.grpIdx == grpIdx ? &g_dyn : NULL;
}

static void SlotHardStop(Mp4MusSlot *s)
{
    if (s->state != SLOT_FREE && mp4mx_seq_valid(s->seq)) {
        mp4mx_seq_stop(s->seq);
    }
    s->state = SLOT_FREE;
    s->seq = MP4MX_SEQ_ERROR;
    s->musId = -1;
}

/* Makes grpIdx loaded, swapping out the dynamic group if needed. */
static Mp4MusLoaded *EnsureGroup(int grpIdx, int *err)
{
    Mp4MusLoaded *l = FindLoaded(grpIdx);
    int i, r;

    if (l != NULL) {
        return l;
    }
    if (g_groups[grpIdx].subGrpId > 0 && FindLoaded(g_groups[grpIdx].subGrpId) == NULL) {
        printf("[MP4MUS] group %d needs group %d, which isn't loaded\n", grpIdx, g_groups[grpIdx].subGrpId);
        *err = MSM_ERR_GRP_NOTLOADED;
        return NULL;
    }
    if (g_dyn.grpIdx >= 0) {
        for (i = 0; i < MP4_MUS_SLOTS; i++) {
            if (g_slot[i].state != SLOT_FREE && g_songs[g_slot[i].musId].songGrp == g_dyn.grpIdx) {
                SlotHardStop(&g_slot[i]);
            }
        }
        mp4mx_pop_group();
        FreeLoaded(&g_dyn);
    }
    r = LoadGroup(grpIdx, &g_dyn);
    if (r != 0) {
        g_dyn.grpIdx = -1;
        *err = r;
        return NULL;
    }
    return &g_dyn;
}

int mp4_music_play(int slot, int musId, int vol, int fadeInMs, int paused)
{
    Mp4MusSlot *s;
    Mp4MusSong *song;
    Mp4MusLoaded *l;
    u8 *arr;
    u32 sngOfs;
    int err = 0;

    if (slot < 0 || slot >= MP4_MUS_SLOTS) {
        return MSM_ERR_CHANLIMIT;
    }
    if (!Init()) {
        return MSM_ERR_OPENFAIL;
    }
    if (musId < 0 || musId >= g_songCount) {
        return MSM_ERR_INVALIDID;
    }
    song = &g_songs[musId];
    if (song->sgid == 0xFFFF) {
        return MSM_ERR_REMOVEDID;
    }
    if (song->songGrp < 0 || song->songGrp >= g_groupCount) {
        /* MP4's "dummy" songs stream from a scratch buffer; none are worth porting. */
        return MSM_ERR_INVALIDID;
    }
    s = &g_slot[slot];
    SlotHardStop(s);
    l = EnsureGroup(song->songGrp, &err);
    if (l == NULL) {
        return err;
    }
    sngOfs = Be32(l->blob + 12);
    if (sngOfs + song->songOfs + song->songSize > g_groups[song->songGrp].dataSize) {
        return MSM_ERR_INVALIDFILE;
    }
    arr = l->blob + sngOfs + song->songOfs;
    if (!l->swapped[musId]) {
        if (!mp4mx_swap_song(arr, song->songSize)) {
            printf("[MP4MUS] song %#x: arrangement didn't convert\n", musId);
            return MSM_ERR_INVALIDFILE;
        }
        l->swapped[musId] = 1;
    }
    if (vol < 0) vol = 127;
    if (vol > 127) vol = 127;
    s->vol = vol;
    s->target = song->vol * vol / 127;
    s->seq = mp4mx_seq_play(song->sgid, song->sid, arr, fadeInMs > 0 ? 0 : s->target, 0, paused);
    if (s->seq == MP4MX_SEQ_ERROR) {
        printf("[MP4MUS] song %#x: sndSeqPlay failed\n", musId);
        s->state = SLOT_FREE;
        return MSM_ERR_PLAYFAIL;
    }
    if (fadeInMs > 0) {
        mp4mx_seq_volume(s->seq, s->target, fadeInMs, MP4MX_VOL_CONTINUE);
    }
    s->musId = musId;
    s->fadeTicks = 0;
    s->state = paused ? SLOT_PAUSED : SLOT_PLAY;
    printf("[MP4MUS] slot %d: song %#x (group %d, vol %d)%s\n", slot, musId, song->songGrp, s->target,
           paused ? " paused" : "");
    return 0;
}

void mp4_music_stop(int slot, int fadeMs)
{
    Mp4MusSlot *s;

    if (slot < 0 || slot >= MP4_MUS_SLOTS) {
        return;
    }
    s = &g_slot[slot];
    if (s->state == SLOT_FREE) {
        return;
    }
    if (fadeMs > 0 && s->state != SLOT_PAUSED && mp4mx_seq_valid(s->seq)) {
        mp4mx_seq_volume(s->seq, 0, fadeMs, MP4MX_VOL_STOP);
        s->state = SLOT_STOPPING;
    } else {
        SlotHardStop(s);
    }
}

static int MsToTicks(int ms) { return (ms * 60 + 999) / 1000; }

void mp4_music_pause(int slot, int pause, int fadeMs)
{
    Mp4MusSlot *s;

    if (slot < 0 || slot >= MP4_MUS_SLOTS) {
        return;
    }
    s = &g_slot[slot];
    if (s->state == SLOT_FREE || s->state == SLOT_STOPPING || !mp4mx_seq_valid(s->seq)) {
        return;
    }
    if (pause) {
        if (s->state == SLOT_PAUSED || s->state == SLOT_PAUSING) {
            return;
        }
        if (fadeMs > 0) {
            mp4mx_seq_volume(s->seq, 0, fadeMs, MP4MX_VOL_PAUSE);
            s->state = SLOT_PAUSING;
            s->fadeTicks = MsToTicks(fadeMs);
        } else {
            mp4mx_seq_pause(s->seq);
            s->state = SLOT_PAUSED;
        }
    } else {
        if (s->state == SLOT_PLAY || s->state == SLOT_UNPAUSING) {
            return;
        }
        mp4mx_seq_continue(s->seq);
        if (fadeMs > 0) {
            mp4mx_seq_volume(s->seq, 0, 0, MP4MX_VOL_CONTINUE);
            mp4mx_seq_volume(s->seq, s->target, fadeMs, MP4MX_VOL_CONTINUE);
            s->state = SLOT_UNPAUSING;
            s->fadeTicks = MsToTicks(fadeMs);
        } else {
            mp4mx_seq_volume(s->seq, s->target, 0, MP4MX_VOL_CONTINUE);
            s->state = SLOT_PLAY;
        }
    }
}

void mp4_music_set_volume(int slot, int vol)
{
    Mp4MusSlot *s;

    if (slot < 0 || slot >= MP4_MUS_SLOTS) {
        return;
    }
    s = &g_slot[slot];
    if (s->state == SLOT_FREE || s->musId < 0) {
        return;
    }
    if (vol < 0) vol = 0;
    if (vol > 127) vol = 127;
    s->vol = vol;
    s->target = g_songs[s->musId].vol * vol / 127;
    if (s->state == SLOT_PLAY && mp4mx_seq_valid(s->seq)) {
        mp4mx_seq_volume(s->seq, s->target, 0, MP4MX_VOL_CONTINUE);
    }
}

int mp4_music_status(int slot)
{
    Mp4MusSlot *s;

    if (slot < 0 || slot >= MP4_MUS_SLOTS) {
        return MSM_STREAM_DONE;
    }
    s = &g_slot[slot];
    if (s->state == SLOT_FREE || !mp4mx_seq_valid(s->seq)) {
        return MSM_STREAM_DONE;
    }
    switch (s->state) {
    case SLOT_PAUSING:
    case SLOT_PAUSED:
    case SLOT_STOPPING:
        return MSM_STREAM_PAUSEIN;
    case SLOT_UNPAUSING:
        return MSM_STREAM_PAUSEOUT;
    default:
        return MSM_STREAM_PLAY;
    }
}

int mp4_music_slot_busy(int slot) { return mp4_music_status(slot) != MSM_STREAM_DONE; }

void mp4_music_frame(void)
{
    int i;

    if (!g_ok) {
        return;
    }
    for (i = 0; i < MP4_MUS_SLOTS; i++) {
        Mp4MusSlot *s = &g_slot[i];
        if (s->state == SLOT_FREE) {
            continue;
        }
        if (!mp4mx_seq_valid(s->seq)) {
            s->state = SLOT_FREE;
            s->musId = -1;
            continue;
        }
        if ((s->state == SLOT_PAUSING || s->state == SLOT_UNPAUSING) && --s->fadeTicks <= 0) {
            s->state = s->state == SLOT_PAUSING ? SLOT_PAUSED : SLOT_PLAY;
        }
    }
}

void mp4_music_render_add(int16_t *out, uint32_t frames, int masterVol)
{
    if (!g_ok) {
        return;
    }
    if (masterVol < 0) masterVol = 0;
    if (masterVol > 127) masterVol = 127;
    mp4mx_render(out, frames, 1, masterVol * 256 / 127);
}
