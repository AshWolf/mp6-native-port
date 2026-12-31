/* Named happenings (happenings.h).
 *
 * To add one that any board can use: write its function, and add it to eventTbl under the name the settings
 * file uses. One board's own go in its script's table instead (board_script.h).
 *
 *   fold   The far half of the board folds over like the page of a book and hangs above the player. They
 *          leap up and land on it, the world turns over, and the half they left opens out again. No
 *          choice: any blue or red space on the far side, and landing on it does nothing more.
 *   boo    Meets the board's Boo (boo.c) by landing. The "boo" line does it in passing.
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
#include "game/gamework.h"
#include "game/process.h"
#include "mp6_events.h"
#include "mp6_world_bend.h"
#include "msm_se.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "boo.h"
#include "happenings.h"
#include "stages.h"

extern int mp6_quick_play_scale_ticks(int ticks);

static const MODBOARDINFO *info;
static const HAPPENING *scriptTbl; /* the board script's, or NULL */
static s16 spaceId[MOD_BOARD_HAPPENING_MAX][MOD_BOARD_HAPPENING_SPACE_MAX];
static const char *testName; /* test lever, NULL off */
static int testNext;

float HappeningEase(int tick, int ticks)
{
    float t = (float)tick / (float)ticks;

    return t * t * (3.0f - 2.0f * t);
}

/* ---- The Fold ---- */

#define FOLD_RADIUS 700.0f /* the far half hangs twice this high */
#define FOLD_PITCH 27.0f   /* camera: from looking down to nearly level */
#define FOLD_NEAR 0.6f     /* the far side: at least this much of the way to the furthest space */
#define FOLD_EYE 100.0f    /* the board camera looks this far above the ground */
#define FOLD_BODY 70.0f    /* players flip round their middle */
#define FOLD_PI 3.14159265f
#define MASU_MATTR_HIDE 0x40000000

/* Ticks each part takes. */
#define FOLD_CLOSE 130
#define FOLD_HANG 20
#define FOLD_LEAP 56
#define FOLD_STAND 24
#define FOLD_TURN 80
#define FOLD_OPEN 110

typedef struct {
    int playerNo;
    HuVecF from, to; /* the two spaces */
    float side;      /* +1: the far half is towards +x */
    STAGEFOLD fold;
    float flat;      /* level ground between the player and the crease */
    HuVecF apart;    /* how much further apart the islands carry the two spaces */
} FOLD;

/* The board folds along a line away from the camera, so only x counts. */
static float FoldTargetDistance(const HuVecF *from, int id)
{
    HuVecF pos;
    int type = mbMasuTypeGet((s16)id);

    if ((type != 1 && type != 2 && !(testName != NULL && type == 3)) ||
        (mbMasuMAttrGet((s16)id) & MASU_MATTR_HIDE)) {
        return -1.0f;
    }
    mbMasuPosGet((s16)id, &pos);
    return fabsf(pos.x - from->x);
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

static void FoldLook(float x, float y, float z)
{
    HuVecF pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mbCameraFocusPosSet(&pos);
    mbCameraSpeedSet(1.0f);
}

/* Seen from the space the player leaves: the far half closes over it (close 0..1), then all turns over. */
static void FoldFrom(FOLD *f, float close, float turn)
{
    float dist, angle = f->side * FOLD_PI * turn, axisY = f->from.y + f->fold.radius;

    mp6_world_bend_drift(&f->from.x, &f->to.x, &f->apart.x);
    dist = fabsf(f->to.x + f->apart.x - f->from.x);
    f->flat = (dist - FOLD_PI * f->fold.radius) * 0.5f; /* the landing space ends up straight above */
    f->fold.anchor = f->from;
    f->fold.anchor.y += FOLD_EYE;
    f->fold.edge = f->from.x + f->side * f->flat;
    f->fold.angle = f->side * FOLD_PI * close;
    f->fold.ground = f->from.y;
    f->fold.turn = angle; /* about a line half way up, straight above the player */
    f->fold.shift.x = f->from.x - (f->from.x * cosf(angle) - axisY * sinf(angle));
    f->fold.shift.y = axisY - (f->from.x * sinf(angle) + axisY * cosf(angle));
    StagesFoldSet(&f->fold);
}

/* The same picture, once turned over, seen from the landing space: the half they left hangs above. Skies are
 * not folded, so the view does not cut to the landing space: it starts where it was (away 1) and glides there. */
static void FoldTo(FOLD *f, float close, float away)
{
    mp6_world_bend_drift(&f->from.x, &f->to.x, &f->apart.x);
    f->fold.anchor = f->to;
    f->fold.anchor.y += FOLD_EYE;
    f->fold.edge = f->to.x - f->side * f->flat;
    f->fold.angle = -f->side * FOLD_PI * close;
    f->fold.ground = f->from.y - f->apart.y;
    f->fold.turn = 0.0f;
    f->fold.shift.x = (f->from.x - f->to.x) * away;
    f->fold.shift.y = f->apart.y * away;
    f->fold.shift.z = f->apart.z * away;
    StagesFoldSet(&f->fold);
}

/* Puts the player's middle at a point of the picture, turned `angle` radians about the line of sight.
 * They are short of the crease, so only the islands (if adrift) move them: that is taken off first. */
static void FoldPose(const FOLD *f, float x, float y, float z, float angle)
{
    HuVecF want, pos, off;
    int i;

    want.x = pos.x = x + FOLD_BODY * sinf(angle);
    want.y = pos.y = y - FOLD_BODY * cosf(angle);
    want.z = pos.z = z;
    for (i = 0; i < 4; i++) {
        mp6_world_bend_drift(&f->from.x, &pos.x, &off.x);
        pos.x = want.x - off.x;
        pos.y = want.y - off.y;
        pos.z = want.z - off.z;
    }
    mbPlayerPosSetV(f->playerNo, &pos);
    mbPlayerRotSet(f->playerNo, 0.0f, 0.0f, angle * 180.0f / FOLD_PI);
}

static void FoldRun(int playerNo, s16 masuId)
{
    static FOLD f; /* static: small stacks */
    float r, dist, top, topZ;
    int ticks, i;
    s16 target;

    mbMasuPosGet(masuId, &f.from);
    target = FoldTargetPick(&f.from);
    if (testName != NULL && getenv("MP6_MOD_TEST_HAPPENING_TO") != NULL) {
        target = (s16)atoi(getenv("MP6_MOD_TEST_HAPPENING_TO"));
    }
    if (target == 0) {
        OSReport("[HAPPENING] fold: no space to land on\n");
        return;
    }
    mbMasuPosGet(target, &f.to);
    f.playerNo = playerNo;
    f.side = f.to.x > f.from.x ? 1.0f : -1.0f;
    dist = fabsf(f.to.x - f.from.x);
    r = dist / FOLD_PI * 0.95f;
    if (r > FOLD_RADIUS) r = FOLD_RADIUS;
    memset(&f.fold, 0, sizeof(f.fold));
    f.fold.radius = r;
    f.fold.pitch = FOLD_PITCH;
    f.fold.zoom = r * 5.2f / 2400.0f; /* both halves in view; 2400 = the walking camera */
    OSReport("[HAPPENING] fold: player %d, space %d -> %d, height %.0f\n", playerNo, masuId, target, 2.0f * r);
    mp6_event_post("board.fold", target, "start");

    mbPlayerMotIdleSet(playerNo);
    mbPlayerRotateStart(playerNo, 0, 15);
    mbStatusDispBackup();
    mbStatusDispSetAll(FALSE);
    mbCameraMoveWait();
    mbPlayerColSnapPlayerSet(playerNo, FALSE);

    /* The far half swings up and over. */
    ticks = mp6_quick_play_scale_ticks(FOLD_CLOSE);
    mbAudFXPlay(1053);
    for (i = 1; i <= ticks; i++) {
        float t = HappeningEase(i, ticks), early = i * 2 < ticks ? HappeningEase(i * 2, ticks) : 1.0f;

        f.fold.flatten = early;
        f.fold.camera = early;
        FoldFrom(&f, t, 0.0f);
        FoldLook(f.from.x, f.from.y + FOLD_EYE + (r - FOLD_EYE) * early, f.from.z);
        HuPrcVSleep();
    }
    mbCameraShakeSet(16, 30.0f);
    mp6_event_post("board.fold", target, "over");
    ticks = mp6_quick_play_scale_ticks(FOLD_HANG);
    for (i = 1; i <= ticks; i++) {
        FoldFrom(&f, 1.0f, 0.0f);
        HuPrcVSleep();
    }

    /* The leap: up, slowing half way, over, and down onto the other half. */
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(MSM_SE_BRD00_40);
    ticks = mp6_quick_play_scale_ticks(FOLD_LEAP);
    for (i = 1; i <= ticks; i++) {
        float u = (float)i / (float)ticks, c = u - 0.5f;
        float up = 0.5f * u + 0.5f * (4.0f * c * c * c + 0.5f);
        float over = (u - 0.2f) / 0.6f;

        over = over < 0.0f ? 0.0f : over > 1.0f ? 1.0f : over * over * (3.0f - 2.0f * over);
        FoldFrom(&f, 1.0f, 0.0f);
        top = 2.0f * (f.from.y + r) - f.to.y - f.apart.y; /* the landing space, upside down */
        topZ = f.to.z + f.apart.z;
        FoldPose(&f, f.from.x, f.from.y + FOLD_BODY + (top - f.from.y - 2.0f * FOLD_BODY) * up,
            f.from.z + (topZ - f.from.z) * u, f.side * FOLD_PI * over);
        FoldLook(f.from.x, f.from.y + r, f.from.z + (topZ - f.from.z) * HappeningEase(i, ticks));
        if (i == ticks / 2) {
            mp6_event_post("board.fold", target, "air");
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(1053);
    mbCameraShakeSet(14, 40.0f);
    mp6_event_post("board.fold", target, "land");

    /* They stand there upside down a moment, then the world turns over. */
    ticks = mp6_quick_play_scale_ticks(FOLD_STAND + FOLD_TURN);
    for (i = 1; i <= ticks; i++) {
        int start = ticks * FOLD_STAND / (FOLD_STAND + FOLD_TURN);
        float t = i > start ? HappeningEase(i - start, ticks - start) : 0.0f;

        FoldFrom(&f, 1.0f, t);
        top = 2.0f * (f.from.y + r) - f.to.y - f.apart.y;
        topZ = f.to.z + f.apart.z;
        FoldPose(&f, f.from.x, top - FOLD_BODY, topZ, f.side * FOLD_PI); /* the turn carries them */
        FoldLook(f.from.x, f.from.y + r, topZ);
        if (i == start) {
            mbPlayerMotIdleSet(playerNo);
        }
        HuPrcVSleep();
    }
    mp6_event_post("board.fold", target, "turned");

    /* The half they left opens out again. */
    GwPlayer[playerNo].masuId = target;
    GwPlayer[playerNo].masuIdNext = target;
    mbPlayerPosSetV(playerNo, &f.to);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    ticks = mp6_quick_play_scale_ticks(FOLD_OPEN);
    for (i = 1; i <= ticks; i++) {
        float t = HappeningEase(i, ticks), late = i * 2 > ticks ? HappeningEase(i * 2 - ticks, ticks) : 0.0f;
        float high;

        f.fold.flatten = 1.0f - late;
        f.fold.camera = 1.0f - late;
        FoldTo(&f, 1.0f - t, 1.0f - t);
        high = f.fold.ground + r;
        FoldLook(f.to.x + f.fold.shift.x, high + (f.to.y + FOLD_EYE - high) * late + f.fold.shift.y,
            f.to.z + f.fold.shift.z);
        HuPrcVSleep();
    }
    StagesFoldSet(NULL);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbPlayerPosResetAll(); /* beside anyone already there */
    mbCameraFocusPlayerSet(playerNo);
    mbStatusDispRestore();
    mp6_event_post("board.fold", target, "done");
}

/* ---- Which space runs what ---- */

extern int mbev_Shop(int playerNo, int shopNo); /* board/shopevent.c */

/* A happening of the board's script has this space. */
static BOOL ScriptSpaceIs(int id)
{
    const HAPPENING *h;

    for (h = scriptTbl; h != NULL && h->name != NULL; h++) {
        if (h->space != NULL && h->space() == id) {
            return TRUE;
        }
    }
    return FALSE;
}

static s16 ShopTestSpace(void)
{
    int i, skip = getenv("MP6_MOD_TEST_SHOP") != NULL ? atoi(getenv("MP6_MOD_TEST_SHOP")) : 0; /* the first, second... */

    for (i = 1; i <= mbMasuRawNumGet(); i++) {
        if (mbMasuTypeGet((s16)i) == 9 && !ScriptSpaceIs(i) && skip-- <= 0) {
            return (s16)i;
        }
    }
    return 0;
}

static void ShopTest(int playerNo, s16 masuId)
{
    (void)masuId;
    if (mbPlayerCoinGet(playerNo) < 40) {
        mbPlayerCoinSet(playerNo, 40);
    }
    mbev_Shop(playerNo, ShopTestSpace());
}

static const HAPPENING eventTbl[] = {
    { "fold", FoldRun, NULL },
    { "boo", BooMeet, BooSpaceGet },
    { "shop", ShopTest, ShopTestSpace }, /* tests only: MP6's own shop, to compare */
};
#define EVENT_NUM ((int)(sizeof(eventTbl) / sizeof(eventTbl[0])))

static const HAPPENING *EventFind(const char *name)
{
    const HAPPENING *h;
    int i;

    for (i = 0; i < EVENT_NUM; i++) {
        if (strcmp(eventTbl[i].name, name) == 0) {
            return &eventTbl[i];
        }
    }
    for (h = scriptTbl; h != NULL && h->name != NULL; h++) {
        if (strcmp(h->name, name) == 0) {
            return h;
        }
    }
    return NULL;
}

BOOL HappeningUsed(const char *name)
{
    int i;

    if (testName != NULL && strcmp(testName, name) == 0) {
        return TRUE;
    }
    for (i = 0; i < info->happeningNum; i++) {
        if (strcmp(info->happening[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL HappeningPlace(const char *name, HuVecF *pos)
{
    int i;

    for (i = 0; i < info->placeNum; i++) {
        if (strcmp(info->place[i].name, name) == 0) {
            pos->x = info->place[i].at[0];
            pos->y = info->place[i].at[2];
            pos->z = -info->place[i].at[1];
            return TRUE;
        }
    }
    return FALSE;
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

void HappeningsCreate(const MODBOARDINFO *boardInfo, const HAPPENING *boardScriptTbl)
{
    int i, k;

    info = boardInfo;
    scriptTbl = boardScriptTbl;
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
static s16 TestSpace(const HAPPENING *event, int playerNo, s16 masuId)
{
    s16 to = event->space != NULL ? event->space() : 0;
    int i;

    for (i = 0; i < info->happeningNum && to == 0; i++) {
        const MODBOARDHAPPENING *h = &info->happening[i];

        if (strcmp(h->name, testName) == 0 && h->num > 0) {
            to = spaceId[i][testNext++ % h->num];
        }
    }
    if (to != 0) {
        HuVecF pos;

        masuId = to;
        GwPlayer[playerNo].masuId = GwPlayer[playerNo].masuIdNext = masuId;
        mbMasuPosGet(masuId, &pos);
        mbPlayerPosSetV(playerNo, &pos);
        mbCameraFocusPlayerSet(playerNo);
        HuPrcSleep(60);
    }
    return masuId;
}

BOOL HappeningRun(int playerNo, s16 masuId)
{
    const HAPPENING *event = NULL;
    int i, k;

    if (testName != NULL) {
        event = EventFind(testName);
        masuId = TestSpace(event, playerNo, masuId);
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
