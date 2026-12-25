/* Stages of a party (stages.h): folding, floating islands, camera, sky and models that change as the
 * turns pass or as day and night change over.
 *
 * Day and night last three turns each, so a party is a row of phases. Two layers apply at once, in
 * the order of the settings file, later lines winning:
 *   - "when = day" / "when = night" lines, whenever it is day or night;
 *   - one line of the timeline: the lines without "when" are spread evenly over the party's phases,
 *     "last_night" is its last night, and "after" the day that follows (if there is one).
 * Numbers ease from one stage to the next; models switch at the start.
 *
 * The fold and the islands are the world bend (include/mp6_world_bend.h): only the picture changes.
 *
 * The whole-board map (Y) is always level, since its paths and icons are drawn flat. The look-around view
 * (X) is closer than the walking camera, so a stage's extra distance counts for more there.
 *
 * Test levers: MP6_MOD_TEST_TURN=n shows every turn as turn n of 25 (MP6_MOD_TEST_NIGHT=1 starts at
 * night); console "stage <number or name>" and "fold <radius> [islands 0-1] [level zone] [pitch]
 * [zoom]" hold one, "off" lets go. */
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
#include "stages.h"

#define EASE_TICKS 300.0f   /* one stage to the next: 5 seconds */
#define PHASE_TURNS 3       /* MP6: day and night change every three turns */
#define FOLD_ANGLE 1.65f    /* a wall just past upright: the far side of the board towers over the players */
#define SINK_DEPTH 4500.0f /* fold_sinks */
#define STAGE_HELD_NONE -1
#define LOOK_AROUND_ZOOM 3.5f /* a stage 10% further away: look-around 35% further away */

typedef struct {
    float curl;   /* 1000 / bowl radius; 0 = level */
    float level;  /* level zone round the camera's target */
    float islands;
    float crease[MP6_BEND_CREASE_MAX]; /* degrees */
    float pitch;
    float zoom;
    float eye;
    float lamp, beam;
    float arms;   /* below 0: none */
    float wake;
    float sky[3];
} LOOK;

static const MODBOARDINFO *info;
static const s16 *mdl;
static int mdlNum;
static LOOK from, to, now, foldLook;
static const float creaseAt[MP6_BEND_CREASE_MAX][3] = { /* trial: x, width, ground */
    { -1460.0f, 260.0f, 190.0f }, { -130.0f, 360.0f, 20.0f }, { 1150.0f, 260.0f, 10.0f }, { 2090.0f, 200.0f, -40.0f },
};
static STAGEFOLD page; /* an event's fold (StagesFoldSet) */
static BOOL pageF;
static float ease; /* 0..1 from -> to */
static int lineNow; /* timeline line, -1 none */
static int nightNow;
static int lineHeld;
static BOOL foldHeldF, bendF, cameraF, skyF, lookAroundF;
static u32 tick;

/* Trial: MP6_MOD_TEST_CREASES=1 folds the board along the creases instead of the bowl, as strongly as the
 * stage's bowl is: 70 degrees at the river on the last stage before the void, which keeps its bowl. */
static void CreasesTry(LOOK *s)
{
    static const float full[MP6_BEND_CREASE_MAX] = { 70.0f, 70.0f, 0.0f, 60.0f };
    const char *env = getenv("MP6_MOD_TEST_CREASES");
    int k;

    if (env == NULL || env[0] != '1' || s->islands > 0.0f) {
        return;
    }
    for (k = 0; k < MP6_BEND_CREASE_MAX; k++) {
        s->crease[k] = full[k] * s->curl / 1.25f;
    }
    s->curl = 0.0f;
    s->pitch *= 0.75f;
    s->zoom = 1.0f + (s->zoom - 1.0f) * 0.75f;
}

static BOOL TimelineLine(const MODBOARDSTAGE *s)
{
    return s->when != MOD_STAGE_DAY && s->when != MOD_STAGE_NIGHT;
}

/* The timeline's line for a turn, or -1. */
static int LineGet(int turn, int max)
{
    int phase = turn > 1 ? (turn - 1) / PHASE_TURNS : 0;
    int end = max > 1 ? (max - 1) / PHASE_TURNS : 0;
    int lastNight = (end & 1) ? end : end - 1; /* -1: the party has no night */
    int last = -1, after = -1, spread = 0, count, at, i;

    for (i = 0; i < info->stageNum; i++) {
        int when = info->stage[i].when;

        if (when == MOD_STAGE_LAST_NIGHT) last = i;
        if (when == MOD_STAGE_AFTER) after = i;
        if (when == MOD_STAGE_SPREAD) spread++;
    }
    if (lastNight >= 0) {
        if (after >= 0 && phase > lastNight) return after;
        if (last >= 0 && phase >= lastNight) return last;
    }
    if (spread == 0) {
        return -1;
    }
    count = last >= 0 && lastNight >= 0 ? lastNight : end + 1; /* phases they are spread over */
    at = count > 1 ? (phase * (spread - 1) + (count - 1) / 2) / (count - 1) : 0;
    if (at >= spread) at = spread - 1;
    for (i = 0; i < info->stageNum; i++) {
        if (info->stage[i].when == MOD_STAGE_SPREAD && at-- == 0) {
            return i;
        }
    }
    return -1;
}

static int LineNow(int back)
{
    const char *env = getenv("MP6_MOD_TEST_TURN");
    int turn = GwSystem.turnNo - back;

    if (lineHeld != STAGE_HELD_NONE) {
        return lineHeld;
    }
    if (env != NULL && env[0] != '\0') {
        return LineGet(atoi(env), 25);
    }
    return LineGet(turn, GwSystem.turnMax > 0 ? GwSystem.turnMax : 25);
}

static BOOL LineOn(int i, int line, int night)
{
    int when = info->stage[i].when;

    return i == line || (when == MOD_STAGE_NIGHT && night) || (when == MOD_STAGE_DAY && !night);
}

static void LookGet(int line, int night, LOOK *out)
{
    int i, k;

    out->curl = 0.0f;
    out->level = 900.0f;
    out->islands = 0.0f;
    memset(out->crease, 0, sizeof(out->crease));
    out->pitch = 0.0f;
    out->zoom = 1.0f;
    out->eye = 0.0f;
    out->lamp = out->beam = 0.0f;
    out->arms = -1.0f;
    out->wake = 0.0f;
    for (k = 0; k < 3; k++) {
        out->sky[k] = info->sky[night][k];
    }
    for (i = 0; i < info->stageNum; i++) {
        const MODBOARDSTAGE *s = &info->stage[i];

        if (!LineOn(i, line, night)) {
            continue;
        }
        if (s->set & MOD_STAGE_SET_FOLD) {
            out->curl = s->foldRadius > 1.0f ? 1000.0f / s->foldRadius : 0.0f;
            out->level = s->foldLevel;
        }
        if (s->set & MOD_STAGE_SET_CAMERA) {
            out->pitch = s->pitch;
            out->zoom = s->zoom;
        }
        if (s->set & MOD_STAGE_SET_ISLANDS) {
            out->islands = s->islands;
        }
        if ((s->set & MOD_STAGE_SET_EYE) && night) {
            out->eye = s->eye;
        }
        if ((s->set & MOD_STAGE_SET_BEAM) && night) {
            out->lamp = 1.0f;
            out->beam = s->beam;
        }
        if ((s->set & MOD_STAGE_SET_ARMS) && night) {
            out->arms = s->arms;
        }
        if ((s->set & MOD_STAGE_SET_WAKE) && night) {
            out->wake = s->wake;
        }
        if (s->set & MOD_STAGE_SET_SKY) {
            for (k = 0; k < 3; k++) {
                out->sky[k] = s->sky[k];
            }
        }
    }
    CreasesTry(out);
}

/* Models named by a day/night line or a timeline line only show while such a line shows them; "hide"
 * wins. Models no line names are left to the rest of the board. */
static void ModelsShow(int line, int night)
{
    unsigned long long named[2], shown[2], hidden = 0, touched;
    int i;

    named[0] = info->dayModels | info->nightModels;
    shown[0] = night ? info->nightModels : info->dayModels;
    named[1] = shown[1] = 0;
    touched = named[0];
    for (i = 0; i < info->stageNum; i++) {
        const MODBOARDSTAGE *s = &info->stage[i];
        int layer = TimelineLine(s);

        named[layer] |= s->show;
        touched |= s->show | s->hide;
        if (LineOn(i, line, night)) {
            shown[layer] |= s->show;
            hidden |= s->hide;
        }
    }
    hidden |= (named[0] & ~shown[0]) | (named[1] & ~shown[1]);
    for (i = 0; i < mdlNum && i < 64; i++) {
        if (touched & (1ULL << i)) {
            mbObjDispSet(mdl[i], !(hidden & (1ULL << i)));
        }
    }
    if (touched != 0 || info->stageNum > 0) {
        OSReport("[STAGE] turn %d of %d, %s: %s\n", GwSystem.turnNo, GwSystem.turnMax, night ? "night" : "day",
            line >= 0 ? info->stage[line].name : "no stage");
    }
}

static float Mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* The look in force: the stage's, or the console's, with an event's fold mixed in. */
static LOOK LookNow(void)
{
    LOOK s = foldHeldF ? foldLook : now;

    if (pageF) {
        s.curl *= 1.0f - page.flatten;
        s.pitch = Mix(s.pitch, page.pitch, page.camera);
        s.zoom = Mix(s.zoom, page.zoom, page.camera);
    }
    return s;
}

static void LookApply(void)
{
    static MP6_WORLD_BEND bend; /* static: small stacks */
    LOOK look = LookNow();
    const LOOK *s = &look;
    int i;

    if (skyF) {
        Hu3DBGColorSet((u8)now.sky[0], (u8)now.sky[1], (u8)now.sky[2]);
    }
    if (!bendF && !foldHeldF && info->happeningNum == 0) {
        return;
    }
    memset(&bend, 0, sizeof(bend));
    if (StagesMapViewIs()) {
        mp6_world_bend_set(&bend); /* level */
        return;
    }
    bend.radius = s->curl > 0.01f ? 1000.0f / (s->curl * (1.0f + 0.03f * sinf(tick * 0.012f))) : 0.0f; /* it breathes */
    bend.flat = s->level;
    bend.maxAngle = FOLD_ANGLE;
    if (pageF) {
        bend.anchorOn = 1;
        bend.anchor[0] = page.anchor.x;
        bend.anchor[1] = page.anchor.y;
        bend.anchor[2] = page.anchor.z;
        bend.pageX = page.edge;
        bend.pageAngle = page.angle;
        bend.pageRadius = page.radius;
        bend.pageGround = page.ground;
        bend.turn = page.turn;
        bend.shift[0] = page.shift.x;
        bend.shift[1] = page.shift.y;
        bend.shift[2] = page.shift.z;
    }
    for (i = 0; i < MP6_BEND_CREASE_MAX; i++) {
        bend.crease[i].x = creaseAt[i][0];
        bend.crease[i].width = creaseAt[i][1];
        bend.crease[i].ground = creaseAt[i][2];
        bend.crease[i].angle = s->crease[i] * 0.017453293f * (pageF ? 1.0f - page.flatten : 1.0f);
        if (s->crease[i] > 0.0f) {
            bend.creaseNum = MP6_BEND_CREASE_MAX;
        }
    }
    bend.amount = s->islands;
    bend.gap = info->islandGap;
    bend.islandNum = info->islandNum;
    for (i = 0; i < bend.islandNum; i++) {
        const float *v = info->island[i];
        MP6_BEND_ISLAND *o = &bend.island[i];

        o->x = v[0]; /* Blender x y z = game x, -z, y */
        o->z = -v[1];
        o->dx = v[2];
        o->dz = -v[3];
        o->dy = v[4] + 14.0f * sinf(tick * 0.017f + i * 1.7f);
        o->tilt = v[5];
    }
    mp6_world_bend_set(&bend);
}

static void StagesExec(OMOBJ *obj)
{
    int line = LineNow(0);
    int night = GwSystem.curTime != FALSE;

    (void)obj;
    tick++;
    if (line != lineNow || night != nightNow) {
        from = now;
        LookGet(line, night, &to);
        lineNow = line;
        nightNow = night;
        ease = 0.0f;
        ModelsShow(line, night);
    }
    if (ease < 1.0f) {
        float t;
        int k;

        ease += 1.0f / EASE_TICKS;
        if (ease > 1.0f) {
            ease = 1.0f;
        }
        t = ease * ease * (3.0f - 2.0f * ease);
        now.curl = Mix(from.curl, to.curl, t);
        now.level = Mix(from.level, to.level, t);
        now.islands = Mix(from.islands, to.islands, t);
        now.pitch = Mix(from.pitch, to.pitch, t);
        now.zoom = Mix(from.zoom, to.zoom, t);
        now.eye = Mix(from.eye, to.eye, t);
        now.lamp = Mix(from.lamp, to.lamp, t);
        now.beam = Mix(from.beam, to.beam, t);
        now.wake = Mix(from.wake, to.wake, t);
        now.arms = from.arms < 0.0f || to.arms < 0.0f ? to.arms : Mix(from.arms, to.arms, t); /* ropes by day: the models change at once too */
        for (k = 0; k < MP6_BEND_CREASE_MAX; k++) {
            now.crease[k] = Mix(from.crease[k], to.crease[k], t);
        }
        for (k = 0; k < 3; k++) {
            now.sky[k] = Mix(from.sky[k], to.sky[k], t);
        }
    }
    LookApply();
}

static void StageCmd(int argc, const char *const *argv)
{
    int i;

    lineHeld = STAGE_HELD_NONE;
    if (argc > 1 && strcmp(argv[1], "off") != 0) {
        int n = atoi(argv[1]);

        for (i = 0; i < info->stageNum; i++) {
            if (TimelineLine(&info->stage[i]) && (n == i + 1 || strcmp(argv[1], info->stage[i].name) == 0)) {
                lineHeld = i;
            }
        }
        if (lineHeld == STAGE_HELD_NONE) {
            OSReport("[STAGE] no stage \"%s\"\n", argv[1]);
        }
    }
}

static void FoldCmd(int argc, const char *const *argv)
{
    foldHeldF = argc > 1 && strcmp(argv[1], "off") != 0;
    if (foldHeldF) {
        float radius = (float)atof(argv[1]);

        foldLook = now;
        foldLook.curl = radius > 1.0f ? 1000.0f / radius : 0.0f;
        if (argc > 2) foldLook.islands = (float)atof(argv[2]);
        if (argc > 3) foldLook.level = (float)atof(argv[3]);
        if (argc > 4) foldLook.pitch = (float)atof(argv[4]);
        if (argc > 5) foldLook.zoom = (float)atof(argv[5]);
    } else if (!bendF) {
        mp6_world_bend_set(NULL);
    }
}

static void CreaseCmd(int argc, const char *const *argv)
{
    int i;

    foldHeldF = argc > 1 && strcmp(argv[1], "off") != 0;
    if (foldHeldF) {
        foldLook = now;
        foldLook.curl = 0.0f;
        if (argc > 1) foldLook.pitch = (float)atof(argv[1]);
        if (argc > 2) foldLook.zoom = (float)atof(argv[2]);
        for (i = 0; i < MP6_BEND_CREASE_MAX; i++) {
            foldLook.crease[i] = argc > 3 + i ? (float)atof(argv[3 + i]) : 0.0f;
        }
    } else if (!bendF) {
        mp6_world_bend_set(NULL);
    }
}

void StagesCreate(const MODBOARDINFO *boardInfo, const s16 *modelMdl, int modelNum)
{
    int i, start;

    info = boardInfo;
    mdl = modelMdl;
    mdlNum = modelNum;
    tick = 0;
    lineHeld = STAGE_HELD_NONE;
    pageF = FALSE;
    foldHeldF = bendF = cameraF = skyF = lookAroundF = FALSE;
    for (i = 0; i < info->stageNum; i++) {
        const MODBOARDSTAGE *s = &info->stage[i];

        bendF = bendF || (s->set & (MOD_STAGE_SET_FOLD | MOD_STAGE_SET_ISLANDS));
        cameraF = cameraF || (s->set & MOD_STAGE_SET_CAMERA);
        skyF = skyF || (s->set & MOD_STAGE_SET_SKY);
    }
    /* The board is rebuilt after every minigame: start from last turn's stage and ease into this one. */
    nightNow = GwSystem.curTime != FALSE;
    start = LineNow(GwSystem.turnNo > 1 ? 1 : 0);
    lineNow = start;
    LookGet(start, nightNow, &now);
    from = to = now;
    ease = 1.0f;
    ModelsShow(start, nightNow);
    for (i = 0; i < mdlNum && i < 64; i++) {
        if (info->levelModels & (1ULL << i)) {
            mp6_world_bend_level(mbObjModelIDGet(mdl[i]));
        }
    }
    if (info->stageNum > 0 || info->happeningNum > 0) {
        omAddObjEx(mbObjMan, 0x100, 0, 0, -1, StagesExec);
        mp6_console_register("stage", "stage <number or name> | off -- hold one of the board's stages", StageCmd);
        mp6_console_register("fold", "fold <radius> [islands 0-1] [level] [pitch] [zoom] | off -- hold the board's fold", FoldCmd);
        mp6_console_register("crease", "crease <pitch> <zoom> <degrees at each crease...> | off -- fold the board along fixed lines instead", CreaseCmd);
        LookApply();
    }
}

void StagesKill(void)
{
    if (info != NULL && (info->stageNum > 0 || info->happeningNum > 0)) {
        mp6_world_bend_set(NULL); /* minigames are level */
    }
    foldHeldF = FALSE;
}

BOOL StagesCameraUsed(void)
{
    return cameraF || info->happeningNum > 0;
}

void StagesCamera(float *pitch, float *zoom)
{
    LOOK s = LookNow();

    *pitch += s.pitch;
    *zoom *= lookAroundF && s.zoom > 1.0f && !foldHeldF ? 1.0f + (s.zoom - 1.0f) * LOOK_AROUND_ZOOM : s.zoom;
}

float StagesEye(void)
{
    return now.eye;
}

float StagesBeam(float *knows)
{
    *knows = now.beam;
    return now.lamp;
}

float StagesWake(void)
{
    return now.wake;
}

float StagesArms(float *adrift)
{
    *adrift = now.islands;
    return now.arms;
}

void StagesFoldSet(const STAGEFOLD *fold)
{
    int i;

    pageF = fold != NULL;
    if (pageF) {
        page = *fold;
    }
    for (i = 0; i < mdlNum && i < 64; i++) {
        if (info->foldSinks & (1ULL << i)) { /* they would hang before the half overhead */
            mbObjPosSet(mdl[i], 0.0f, pageF ? -SINK_DEPTH * page.camera : 0.0f, 0.0f);
        }
    }
}

BOOL StagesMapViewIs(void)
{
    float near, far;

    mbCameraNearFarGet(&near, &far);
    return near == 100.0f && far == 30000.0f; /* only the map (MapViewExec, board/scroll.c) sets these */
}

void StagesLookAround(BOOL enterF)
{
    lookAroundF = enterF;
}

const char *StageNameGet(void)
{
    return info != NULL && lineNow >= 0 ? info->stage[lineNow].name : "";
}
