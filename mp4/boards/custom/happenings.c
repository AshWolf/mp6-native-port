/* Named happenings (happenings.h).
 *
 * To add one: write its function, and add it to eventTbl under the name the settings file uses.
 *
 *   fold   The town folds up over the player's head until its far side hangs above them. They jump, the
 *          town rolls round them, and they stand on a space over there. No choice: any blue or red space
 *          on the far side, and landing on it does nothing more.
 *
 * Test lever: MP6_MOD_TEST_HAPPENING=<name> makes every blue space run that event, from one of the
 * event's own spaces in turn; MP6_MOD_TEST_HAPPENING_TO=<space> is where the fold then lands. */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/board/window.h"
#include "game/gamework.h"
#include "game/process.h"
#include "mp6_events.h"
#include "msm_se.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"
#include "happenings.h"
#include "stages.h"

extern int mp6_quick_play_scale_ticks(int ticks);

typedef struct {
    const char *name;
    void (*run)(int playerNo, s16 masuId);
} HAPPENING;

static const MODBOARDINFO *info;
static s16 spaceId[MOD_BOARD_HAPPENING_MAX][MOD_BOARD_HAPPENING_SPACE_MAX];
static const char *testName; /* test lever, NULL off */
static int testNext;
static char mesBuf[160];

static void Say(const char *text)
{
    Mp4TextEncode(mesBuf, text);
    mbWinCreate(2, (u32)(uintptr_t)mesBuf, -1);
    mbWinTopWait();
}

static float Ease(int tick, int ticks)
{
    float t = (float)tick / (float)ticks;

    return t * t * (3.0f - 2.0f * t);
}

/* ---- The Fold ---- */

#define FOLD_LEVEL 260.0f  /* level ground kept round the player */
#define FOLD_ANGLE 2.9f    /* where the landing space hangs: all but upside down above the player */
#define FOLD_PITCH 27.0f   /* camera: from looking down to nearly level */
#define FOLD_HOLD 50       /* the town hangs there a moment before the jump */
#define FOLD_NEAR 0.6f     /* the far side: at least this much of the way to the furthest space */
#define FOLD_EYE 100.0f    /* the board camera looks this far above the ground */
#define MASU_MATTR_HIDE 0x40000000

/* How far along the fold a space is: the town folds up to both sides and away from the camera. */
static float FoldDistance(const HuVecF *from, const HuVecF *to)
{
    float dx = to->x - from->x;
    float dz = to->z < from->z ? from->z - to->z : 0.0f;

    return sqrtf(dx * dx + dz * dz);
}

static float FoldTargetDistance(const HuVecF *from, int id)
{
    HuVecF pos;
    int type = mbMasuTypeGet((s16)id);

    if ((type != 1 && type != 2 && !(testName != NULL && type == 3)) ||
        (mbMasuMAttrGet((s16)id) & MASU_MATTR_HIDE)) {
        return -1.0f;
    }
    mbMasuPosGet((s16)id, &pos);
    return FoldDistance(from, &pos);
}

static s16 FoldTargetPick(const HuVecF *from)
{
    int num = mbMasuRawNumGet(), count = 0, i, pick;
    float far = 0.0f;

    for (i = 1; i <= num; i++) {
        float d = FoldTargetDistance(from, i);

        if (d > far) far = d;
    }
    for (i = 1; i <= num; i++) {
        count += far > 0.0f && FoldTargetDistance(from, i) >= far * FOLD_NEAR;
    }
    if (count == 0) {
        return 0;
    }
    pick = mbRandMod(count);
    for (i = 1; i <= num; i++) {
        if (FoldTargetDistance(from, i) >= far * FOLD_NEAR && pick-- == 0) {
            return (s16)i;
        }
    }
    return 0;
}

/* The camera looks at the middle of the folded town, straight above the ground point. */
static void FoldCamera(const HuVecF *ground, float lift)
{
    HuVecF pos = *ground;

    pos.y += FOLD_EYE + lift;
    mbCameraFocusPosSet(&pos);
    mbCameraSpeedSet(1.0f);
}

static void FoldRun(int playerNo, s16 masuId)
{
    HuVecF from, to, pos;
    s16 target;
    float radius, lift, zoom;
    int ticks, i;

    mbMasuPosGet(masuId, &from);
    target = FoldTargetPick(&from);
    if (testName != NULL && getenv("MP6_MOD_TEST_HAPPENING_TO") != NULL) {
        target = (s16)atoi(getenv("MP6_MOD_TEST_HAPPENING_TO"));
    }
    if (target == 0) {
        OSReport("[HAPPENING] fold: no space to land on\n");
        return;
    }
    mbMasuPosGet(target, &to);
    radius = (FoldDistance(&from, &to) - FOLD_LEVEL) / FOLD_ANGLE;
    if (radius < 500.0f) radius = 500.0f;
    lift = radius * 0.95f;
    zoom = radius * 5.0f / 2400.0f; /* the whole circle in view; 2400 = the walking camera */
    OSReport("[HAPPENING] fold: player %d, space %d -> %d, bowl radius %.0f\n", playerNo, masuId, target, radius);
    mp6_event_post("board.fold", target, "start");

    mbPlayerMotIdleSet(playerNo);
    mbPlayerRotateStart(playerNo, 0, 15);
    Say("The town is folding over\nyour head!\nYou jump to the other side!#");
    mbStatusDispBackup();
    mbStatusDispSetAll(FALSE);
    mbCameraMoveWait();

    /* The town folds up. */
    ticks = mp6_quick_play_scale_ticks(170);
    mbAudFXPlay(1053);
    mbCameraShakeSet(ticks * 2 / 3, 14.0f);
    for (i = 1; i <= ticks; i++) {
        float t = Ease(i, ticks);

        StagesFoldOver(t, radius, FOLD_LEVEL, FOLD_PITCH, zoom, lift);
        FoldCamera(&from, lift * t);
        HuPrcVSleep();
    }
    mp6_event_post("board.fold", target, "over");
    HuPrcSleep(mp6_quick_play_scale_ticks(FOLD_HOLD));

    /* The jump: the player's ground point runs to the landing space and the fold goes with it. */
    ticks = mp6_quick_play_scale_ticks(120);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(MSM_SE_BRD00_40);
    for (i = 1; i <= ticks; i++) {
        float t = Ease(i, ticks), u = (float)i / (float)ticks;

        pos.x = from.x + (to.x - from.x) * t;
        pos.y = from.y + (to.y - from.y) * t;
        pos.z = from.z + (to.z - from.z) * t;
        FoldCamera(&pos, lift);
        pos.y += radius * 1.1f * 4.0f * u * (1.0f - u);
        mbPlayerPosSetV(playerNo, &pos);
        if (i == ticks / 2) {
            mp6_event_post("board.fold", target, "air");
        }
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = target;
    GwPlayer[playerNo].masuIdNext = target;
    mbPlayerPosSetV(playerNo, &to);
    mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(1053);
    mbCameraShakeSet(20, 60.0f);
    mp6_event_post("board.fold", target, "land");

    /* It opens again. */
    ticks = mp6_quick_play_scale_ticks(120);
    for (i = 1; i <= ticks; i++) {
        float t = 1.0f - Ease(i, ticks);

        StagesFoldOver(t, radius, FOLD_LEVEL, FOLD_PITCH, zoom, lift);
        FoldCamera(&to, lift * t);
        if (i == 30) {
            mbPlayerMotIdleSet(playerNo);
        }
        HuPrcVSleep();
    }
    StagesFoldOver(0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbPlayerPosResetAll(); /* beside anyone already there */
    mbCameraFocusPlayerSet(playerNo);
    mbStatusDispRestore();
    mp6_event_post("board.fold", target, "done");
}

/* ---- Which space runs what ---- */

static const HAPPENING eventTbl[] = {
    { "fold", FoldRun },
};
#define EVENT_NUM ((int)(sizeof(eventTbl) / sizeof(eventTbl[0])))

static const HAPPENING *EventFind(const char *name)
{
    int i;

    for (i = 0; i < EVENT_NUM; i++) {
        if (strcmp(eventTbl[i].name, name) == 0) {
            return &eventTbl[i];
        }
    }
    return NULL;
}

/* The Happening space nearest a point of the settings file (Blender x y). */
static s16 SpaceNear(const float *xy)
{
    int num = mbMasuRawNumGet(), i;
    float best = 200.0f;
    s16 id = 0;

    for (i = 1; i <= num; i++) {
        HuVecF pos;
        float d;

        if (mbMasuTypeGet((s16)i) != 3) {
            continue;
        }
        mbMasuPosGet((s16)i, &pos);
        d = hypotf(pos.x - xy[0], pos.z + xy[1]);
        if (d < best) {
            best = d;
            id = (s16)i;
        }
    }
    return id;
}

void HappeningsCreate(const MODBOARDINFO *boardInfo)
{
    int i, k;

    info = boardInfo;
    memset(spaceId, 0, sizeof(spaceId));
    for (i = 0; i < info->happeningNum; i++) {
        const MODBOARDHAPPENING *h = &info->happening[i];

        if (EventFind(h->name) == NULL) {
            OSReport("[HAPPENING] %s.ini: no happening called \"%s\"\n", info->id, h->name);
            continue;
        }
        for (k = 0; k < h->num; k++) {
            spaceId[i][k] = SpaceNear(h->at[k]);
            if (spaceId[i][k] == 0) {
                OSReport("[HAPPENING] %s.ini: %s: no Happening space near %.0f %.0f\n", info->id, h->name,
                    h->at[k][0], h->at[k][1]);
            } else {
                OSReport("[HAPPENING] space %d: %s\n", spaceId[i][k], h->name);
            }
        }
    }
    testName = getenv("MP6_MOD_TEST_HAPPENING");
    if (testName != NULL && EventFind(testName) == NULL) {
        testName = NULL;
    }
    if (testName != NULL) {
        int num = mbMasuRawNumGet();

        for (i = 1; i <= num; i++) {
            if (mbMasuTypeGet((s16)i) == 1) {
                mbMasuTypeSet((s16)i, 3);
            }
        }
    }
}

/* Test lever: the player is put on one of the event's own spaces first. */
static s16 TestSpace(int playerNo, s16 masuId)
{
    int i;

    for (i = 0; i < info->happeningNum; i++) {
        const MODBOARDHAPPENING *h = &info->happening[i];

        if (strcmp(h->name, testName) == 0 && h->num > 0 && spaceId[i][testNext % h->num] != 0) {
            HuVecF pos;

            masuId = spaceId[i][testNext++ % h->num];
            GwPlayer[playerNo].masuId = GwPlayer[playerNo].masuIdNext = masuId;
            mbMasuPosGet(masuId, &pos);
            mbPlayerPosSetV(playerNo, &pos);
            mbCameraFocusPlayerSet(playerNo);
            HuPrcSleep(60);
            break;
        }
    }
    return masuId;
}

BOOL HappeningRun(int playerNo, s16 masuId)
{
    const HAPPENING *event = NULL;
    int i, k;

    if (testName != NULL) {
        event = EventFind(testName);
        masuId = TestSpace(playerNo, masuId);
    }
    for (i = 0; i < info->happeningNum && event == NULL; i++) {
        for (k = 0; k < info->happening[i].num; k++) {
            if (spaceId[i][k] == masuId) {
                event = EventFind(info->happening[i].name);
            }
        }
    }
    if (event == NULL) {
        return FALSE;
    }
    mbMoveNumDispSet(playerNo, FALSE);
    event->run(playerNo, masuId);
    mbMoveNumDispSet(playerNo, TRUE);
    return TRUE;
}
