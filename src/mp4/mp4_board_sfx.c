/* mods branch -- MP4 sound effects for rebuilt MP4 boards. See mp4_board_sfx.h. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_board_sfx.h"
#include "mp4_music.h"
#include "../audio/mp4msm.h"

#define SFX_GRP_MAX 4
#define SFX_TRACK_MAX 16

static const char *sfxBoard = "board";
static int sfxGrp[SFX_GRP_MAX];
static int sfxGrpNum;
static int sfxBegun;
static int sfxVol = -1;
static int sfxTrack[SFX_TRACK_MAX]; /* effects this helper started, stopped by End */
static int sfxTrackPos;

static int SfxVolGet(void)
{
    if (sfxVol < 0) {
        const char *e = getenv("MP4_BOARD_SFX_VOL");

        sfxVol = (e != NULL && e[0] != '\0') ? atoi(e) : MP4_BOARD_SFX_VOL_DEFAULT;
        if (sfxVol < 0) sfxVol = 0;
        if (sfxVol > 127) sfxVol = 127;
    }
    return sfxVol;
}

/* Loads the board's groups that aren't loaded (mp4msm_load_group returns 0 at once for a loaded
 * one). Returns the first error, else 0. */
static int SfxGroupsLoad(int logF)
{
    int i, r, err = 0;

    for (i = 0; i < sfxGrpNum; i++) {
        r = mp4msm_load_group(sfxGrp[i]);
        if (logF || r < 0) {
            printf("[MP4SFX] %s group %d -> %d%s\n", sfxBoard, sfxGrp[i], r,
                   r > 0 ? " (evicted that group)" : (r < 0 ? " (FAILED)" : ""));
        }
        if (r < 0 && err == 0) {
            err = r;
        }
    }
    return err;
}

int Mp4BoardSfxBegin(const char *board, int grpSet, const int *grpTbl, int grpNum)
{
    int i;

    sfxBoard = board != NULL ? board : "board";
    sfxGrpNum = 0;
    for (i = 0; i < grpNum && i < SFX_GRP_MAX; i++) {
        sfxGrp[sfxGrpNum++] = grpTbl[i];
    }
    memset(sfxTrack, 0, sizeof(sfxTrack));
    sfxTrackPos = 0;
    sfxBegun = 0;
    if (!mp4_sound_init()) {
        printf("[MP4SFX] %s: MP4 sound is off; board events keep MP6's sounds\n", sfxBoard);
        return 0;
    }
    printf("[MP4SFX] %s: loading MP4 group set %d's groups (vol %d)\n", sfxBoard, grpSet, SfxVolGet());
    SfxGroupsLoad(1);
    sfxBegun = 1;
    fflush(stdout);
    return 1;
}

void Mp4BoardSfxEnd(int fadeMs)
{
    int i;

    if (sfxBegun && mp4msm_ready()) {
        for (i = 0; i < SFX_TRACK_MAX; i++) {
            if (sfxTrack[i] > 0 && mp4msm_se_status(sfxTrack[i]) != 0) {
                mp4msm_se_stop(sfxTrack[i], fadeMs > 0 ? fadeMs : 0);
            }
        }
    }
    memset(sfxTrack, 0, sizeof(sfxTrack));
    sfxBegun = 0;
}

int Mp4BoardSfxReady(void) { return sfxBegun && mp4msm_ready(); }

int Mp4BoardSfxPlayVol(const char *tag, int seId, int vol)
{
    Mp4MsmSeParam param;
    int seNo;

    if (!Mp4BoardSfxReady()) {
        return 0;
    }
    SfxGroupsLoad(0);
    if (vol < 0) vol = 0;
    if (vol > 127) vol = 127;
    memset(&param, 0, sizeof(param));
    param.flag = MP4MSM_SEPARAM_VOL | MP4MSM_SEPARAM_PAN;
    param.vol = vol * SfxVolGet() / 127;
    param.pan = 64;
    seNo = mp4msm_se_play(seId, &param);
    printf("[MP4SFX] %s %s se=0x%03x -> %d\n", sfxBoard, tag != NULL ? tag : "-", seId, seNo);
    fflush(stdout);
    if (seNo > 0) {
        sfxTrack[sfxTrackPos] = seNo;
        sfxTrackPos = (sfxTrackPos + 1) % SFX_TRACK_MAX;
    }
    return seNo;
}

int Mp4BoardSfxPlay(const char *tag, int seId) { return Mp4BoardSfxPlayVol(tag, seId, 127); }

void Mp4BoardSfxStop(int seNo, int fadeMs)
{
    if (seNo > 0 && mp4msm_ready()) {
        mp4msm_se_stop(seNo, fadeMs > 0 ? fadeMs : 0);
    }
}

int Mp4BoardSfxStatus(int seNo) { return (seNo > 0 && mp4msm_ready()) ? mp4msm_se_status(seNo) : 0; }

int Mp4BoardSfxJingle(const char *tag, int streamId)
{
    int h;

    if (!Mp4BoardSfxReady()) {
        return -1;
    }
    h = mp4_jingle_play(streamId, 127, 64);
    printf("[MP4SFX] %s %s jingle=%d -> %d\n", sfxBoard, tag != NULL ? tag : "-", streamId, h);
    fflush(stdout);
    return h;
}
