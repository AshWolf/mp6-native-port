/* Board script "chrismouth": Chrismouth (w39), the fishing village whose world folds up.
 *
 * Design: "Eldritch Christmas village board handoff.md" in the MP4 project; art and layout in
 * porting/village. A party is 25 turns, one a day from December 1st. Every three turns day and night
 * change over, and each night the town folds tighter round whoever the camera is following; the days
 * relax it, but never all the way. At turn 22 the god wakes: the town breaks into islands hanging
 * along the fold, in a void. Turn 25 is Christmas morning, still adrift.
 *
 * The fold and the islands are the world bend (include/mp6_world_bend.h): only the picture changes.
 * This file decides how much of it there is. Rules stay the generic custom board's for now.
 *
 * Settings (w39.ini): islands, island_gap, land_models (shown until the islands), void_models (shown
 * with them), level_models (never bent), day_models, night_models. Other lengths share out the same stages: StageGet().
 *
 * Test levers: CHRIS_TEST_TURN=n plays every turn as day n (add MP6_MOD_TEST_NIGHT=1 for a night);
 * console "fold <radius> [islands 0-1] [level zone] [pitch] [zoom]", "fold off" gives it back. */
#include "dolphin.h"
#include "game/board/camera.h"
#include "game/board/main.h"
#include "game/board/object.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "mp6_console.h"
#include "mp6_world_bend.h"
#include "board_script.h"

#define EASE_TICKS 300.0f /* one stage to the next: 5 seconds */

typedef struct {
    float curl;  /* 1000 / bowl radius; 0 = level */
    float flat;  /* level zone round the camera's target */
    float adrift;
    float pitch; /* degrees added to the camera: the fold only shows from a lower angle */
    float zoom;
} STAGE;

/* Three turns each: day, night, day, night, day, night, day, the void, Christmas. */
static const STAGE stageTbl[] = {
    { 0.00f, 900.0f, 0.0f, 0.0f, 1.00f },
    { 0.25f, 800.0f, 0.0f, 4.0f, 1.05f },
    { 0.15f, 800.0f, 0.0f, 2.0f, 1.00f },
    { 0.42f, 700.0f, 0.0f, 7.0f, 1.10f },
    { 0.33f, 700.0f, 0.0f, 5.0f, 1.10f },
    { 0.62f, 600.0f, 0.0f, 10.0f, 1.20f },
    { 0.55f, 600.0f, 0.0f, 8.0f, 1.20f },
    { 0.48f, 650.0f, 1.0f, 10.0f, 1.30f },
    { 0.36f, 700.0f, 1.0f, 9.0f, 1.30f },
};
#define STAGE_NUM ((int)(sizeof(stageTbl) / sizeof(stageTbl[0])))

static BOARDSCRIPTCTX ctx;
static OMOBJ *execObj;
static STAGE from, to, now, held;
static BOOL heldF;
static float ease; /* 0..1 from -> to */
static int stageNo;
static int islandShown; /* bit 0 islands, bit 1 night; -1 not set yet */
static u32 tick;

/* Day and night change every three turns whatever the party's length, so stages go by those phases:
 * the void is the party's last night, Christmas the day after it (a party that ends at night has
 * none), and the phases before share out the first seven stages, days on even ones. */
static int StageGet(int turn)
{
    int max = GwSystem.turnMax > 0 ? GwSystem.turnMax : 25;
    const char *env = getenv("CHRIS_TEST_TURN");
    int phase, last;

    if (env != NULL && env[0] != '\0') {
        turn = atoi(env);
        max = 25;
    }
    phase = turn > 1 ? (turn - 1) / 3 : 0;
    last = (max - 1) / 3;
    if ((last & 1) == 0) {
        last--;
    }
    if (last < 1) {
        return phase & 1; /* too short for a void */
    }
    if (phase >= last) {
        return phase == last ? 7 : 8;
    }
    if (last > 1) {
        int odd = phase & 1;
        float at = phase * 6.0f / (last - 1);
        int stage = 2 * (int)((at - odd) * 0.5f + 0.5f) + odd;

        return stage > 6 - odd ? 6 - odd : stage;
    }
    return 0;
}

static float Mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* Every model by day or night (day_models, night_models) and whole or adrift (land_models,
 * void_models); a model may be in one list of each pair. */
static void ModelsShow(BOOL islandF)
{
    BOOL nightF = GwSystem.curTime != FALSE;
    int state = (islandF ? 1 : 0) | (nightF ? 2 : 0);
    int i;

    if (islandShown == state) {
        return;
    }
    islandShown = state;
    for (i = 0; i < ctx.modelNum && i < 64; i++) {
        unsigned long long bit = 1ULL << i;

        mbObjDispSet(ctx.modelMdl[i], !(ctx.info->dayModels & bit && nightF) && !(ctx.info->nightModels & bit && !nightF) &&
            !(ctx.info->landModels & bit && islandF) && !(ctx.info->voidModels & bit && !islandF));
    }
    OSReport("[CHRIS] the town is %s, by %s\n", islandF ? "adrift" : "whole", nightF ? "night" : "day");
}

static void BendApply(void)
{
    static MP6_WORLD_BEND bend; /* static: small stacks */
    const STAGE *s = heldF ? &held : &now;
    float breath = 1.0f + 0.03f * sinf(tick * 0.012f);
    int i;

    memset(&bend, 0, sizeof(bend));
    bend.radius = s->curl > 0.01f ? 1000.0f / (s->curl * breath) : 0.0f;
    bend.flat = s->flat;
    bend.maxAngle = 1.65f; /* a wall just past upright: the far side of town towers over the players */
    bend.amount = s->adrift;
    bend.gap = ctx.info->islandGap;
    bend.islandNum = ctx.info->islandNum;
    for (i = 0; i < bend.islandNum; i++) {
        const float *v = ctx.info->island[i];
        MP6_BEND_ISLAND *o = &bend.island[i];

        o->x = v[0]; /* Blender x y z = game x, -z, y */
        o->z = -v[1];
        o->dx = v[2];
        o->dz = -v[3];
        o->dy = v[4] + 14.0f * sinf(tick * 0.017f + i * 1.7f);
        o->tilt = v[5];
    }
    ModelsShow(s->adrift > 0.0f);
    mp6_world_bend_set(&bend);
}

static void ChrisExec(OMOBJ *obj)
{
    int stage = StageGet(GwSystem.turnNo);

    (void)obj;
    tick++;
    if (stage != stageNo) {
        from = now;
        to = stageTbl[stage];
        stageNo = stage;
        ease = 0.0f;
        OSReport("[CHRIS] turn %d: stage %d\n", GwSystem.turnNo, stage);
    }
    if (ease < 1.0f) {
        float t;

        ease += 1.0f / EASE_TICKS;
        if (ease > 1.0f) {
            ease = 1.0f;
        }
        t = ease * ease * (3.0f - 2.0f * ease);
        now.curl = Mix(from.curl, to.curl, t);
        now.flat = Mix(from.flat, to.flat, t);
        now.adrift = Mix(from.adrift, to.adrift, t);
        now.pitch = Mix(from.pitch, to.pitch, t);
        now.zoom = Mix(from.zoom, to.zoom, t);
    }
    BendApply();
}

static void FoldCmd(int argc, const char *const *argv)
{
    float radius = argc > 1 ? (float)atof(argv[1]) : 0.0f;

    heldF = argc > 1 && strcmp(argv[1], "off") != 0;
    if (heldF) {
        held = now;
        held.curl = radius > 0.0f ? 1000.0f / radius : 0.0f;
        held.adrift = argc > 2 ? (float)atof(argv[2]) : 0.0f;
        if (argc > 3) held.flat = (float)atof(argv[3]);
        if (argc > 4) held.pitch = (float)atof(argv[4]);
        if (argc > 5) held.zoom = (float)atof(argv[5]);
    }
    OSReport("[CHRIS] fold %s: radius %.0f, islands %.2f\n", heldF ? "held" : "off", radius, held.adrift);
}

BOOL ChrismouthCreate(const BOARDSCRIPTCTX *c)
{
    int stage;

    ctx = *c;
    tick = 0;
    heldF = FALSE;
    islandShown = -1;
    /* The board is rebuilt after every minigame: start from last turn's stage and ease into this one. */
    stageNo = StageGet(GwSystem.turnNo > 1 ? GwSystem.turnNo - 1 : 1);
    now = from = to = stageTbl[stageNo];
    ease = 1.0f;
    for (stage = 0; stage < ctx.modelNum && stage < 64; stage++) {
        if (ctx.info->levelModels & (1ULL << stage)) {
            mp6_world_bend_level(mbObjModelIDGet(ctx.modelMdl[stage]));
        }
    }
    execObj = omAddObjEx(mbObjMan, 0x100, 0, 0, -1, ChrisExec);
    mp6_console_register("fold", "fold <radius> [islands 0-1] [level] [pitch] [zoom] | off -- hold Chrismouth's fold", FoldCmd);
    BendApply();
    OSReport("[CHRIS] turn %d of %d: stage %d, %d islands\n", GwSystem.turnNo, GwSystem.turnMax, stageNo,
        ctx.info->islandNum);
    return TRUE;
}

void ChrismouthCamera(float *pitch, float *zoom)
{
    const STAGE *s = heldF ? &held : &now;

    *pitch += s->pitch;
    *zoom *= s->zoom;
}

void ChrismouthKill(void)
{
    execObj = NULL;
    heldF = FALSE;
    mp6_world_bend_set(NULL); /* minigames are level */
}
