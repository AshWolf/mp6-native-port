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
 * The change to the last night can be left to a scene (awaken.c): StagesSceneLine, StagesSceneSet.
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

#include "loose.h"
#include "mp4_data.h" /* mod_file_read */
#include "mp6_console.h"
#include "mp6_events.h"
#include "mp6_world_bend.h"
#include "stages.h"

extern void mbev_NextTimeSet(void (*hook)(void));
extern void mbev_TurnStartSet(void (*hook)(void));
extern void mbTelopTimeChangeCreate(void);
extern void mbTelopTimeChangeKill(void);
extern BOOL mbTelopTimeChangeCheck(void);
extern void mbWipeFadeIn(void);
extern void mbWipeDissolveFadeIn(void);
extern void mbWipeDissolveFadeOut(void);

#define EASE_TICKS 300.0f   /* one stage to the next: 5 seconds */
#define PHASE_TURNS 3       /* MP6: day and night change every three turns */
#define FOLD_ANGLE 1.65f    /* a wall just past upright: the far side of the board towers over the players */
#define BOB 1.6f            /* how far the islands rise and sink by themselves: barely */
#define SINK_DEPTH 4500.0f /* fold_sinks */
#define STAGE_HELD_NONE -1
#define LOOK_AROUND_ZOOM 3.5f /* a stage 10% further away: look-around 35% further away */

typedef struct {
    float curl;   /* 1000 / bowl radius; 0 = level */
    float level;  /* level zone round the camera's target */
    float islands;
    float pitch;
    float zoom;
    float eye;
    float lamp, beam;
    float arms;   /* below 0: none */
    float wake;
    float wobble;
    float sky[3];
} LOOK;

static const MODBOARDINFO *info;
static const s16 *mdl;
static int mdlNum;
static LOOK from, to, now, foldLook;
static STAGEFOLD page; /* an event's fold (StagesFoldSet) */
static BOOL pageF;
#define PIECE_CELL_MAX 40000
static struct {
    int num; /* 0 none: every point goes with the nearest island */
    float x, z, size;
    int w, h;
    unsigned int cell[PIECE_CELL_MAX];
} pieces;
static float ease; /* 0..1 from -> to */
static int lineNow; /* timeline line, -1 none */
static int nightNow;
static int lineHeld;
static BOOL foldHeldF, bendF, cameraF, skyF, lookAroundF, changeF;
static u32 tick;
static int sceneLine; /* the stage a scene is about to bring in, -1 none */
static STAGESCENE scene;
static int turnMade;  /* the turn the board was built in */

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
    out->pitch = 0.0f;
    out->zoom = 1.0f;
    out->eye = 0.0f;
    out->lamp = out->beam = 0.0f;
    out->arms = -1.0f;
    out->wake = 0.0f;
    out->wobble = 0.0f;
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
        if ((s->set & MOD_STAGE_SET_WOBBLE) && night) {
            out->wobble = s->wobble;
        }
        if (s->set & MOD_STAGE_SET_SKY) {
            for (k = 0; k < 3; k++) {
                out->sky[k] = s->sky[k];
            }
        }
    }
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

static const STAGENIGHT *night; /* the script's scene for the last night, or NULL */

static BOOL NightHas(void)
{
    return night != NULL && night->has(info);
}

static BOOL NightTest(void)
{
    return night != NULL && night->test();
}

/* The night that is starting is the party's last. curTime and nextTime only differ until the change of
 * time has been shown (board/board.c mbMain), so a loaded game does not see it again. */
static int SceneLineGet(int was)
{
    int line = LineNow(0);

    if (line < 0 || info->stage[line].when != MOD_STAGE_LAST_NIGHT || !NightHas()) {
        return -1;
    }
    if (NightTest()) {
        return line;
    }
    return line != was && GwSystem.curTime != FALSE && GwSystem.curTime != GwSystem.nextTime ? line : -1;
}

static void SceneLook(void)
{
    int k;

    now.curl = Mix(from.curl, to.curl, scene.fold);
    now.level = Mix(from.level, to.level, scene.fold);
    now.wobble = 0.0f;
    now.islands = scene.islands;
    now.wake = scene.wake;
    now.lamp = scene.lamp;
    now.eye = Mix(from.eye, to.eye, scene.fold);
    for (k = 0; k < 3; k++) {
        now.sky[k] = Mix(from.sky[k], to.sky[k], scene.fold);
    }
}

static float levelled;

/* The look in force: the stage's, or the console's, with an event's fold mixed in. */
static LOOK LookNow(void)
{
    LOOK s = foldHeldF ? foldLook : now;

    s.curl *= 1.0f - levelled;
    s.wobble *= 1.0f - levelled;
    if (pageF) {
        s.curl *= 1.0f - page.flatten;
        s.wobble *= 1.0f - page.flatten;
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
    float breath = 0.03f;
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
    bend.fixed = info->bowlF;
    if (bend.fixed) { /* it only comes along on the nights whose stage says so */
        bend.centre[0] = info->bowl[0];
        bend.centre[2] = -info->bowl[1];
        bend.follow = s->wobble;
        breath = 0.0f;
    }
    bend.radius = s->curl > 0.01f ? 1000.0f / (s->curl * (1.0f + breath * sinf(tick * 0.012f))) : 0.0f; /* it breathes */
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
    bend.amount = sceneLine >= 0 ? 0.0f : s->islands;
    bend.gap = info->islandGap;
    bend.islandNum = info->islandNum;
    if (pieces.num > 0) {
        bend.grid = pieces.cell;
        bend.gridX = pieces.x;
        bend.gridZ = pieces.z;
        bend.gridCell = pieces.size;
        bend.gridW = pieces.w;
        bend.gridH = pieces.h;
    }
    for (i = 0; i < bend.islandNum; i++) {
        const float *v = info->island[i];
        MP6_BEND_ISLAND *o = &bend.island[i];

        o->x = v[0]; /* Blender x y z = game x, -z, y */
        o->z = -v[1];
        o->dx = v[2];
        o->dz = -v[3];
        o->dy = v[4] + BOB * sinf(tick * 0.010f + i * 1.7f);
        o->tilt = v[5];
        if (sceneLine >= 0) { /* each has its own moment */
            float k = scene.isle[i].apart;

            o->dx *= k;
            o->dz *= k;
            o->dy = -scene.isle[i].sag;
            o->tilt = scene.isle[i].rock;
            if (k > 0.0f || scene.isle[i].sag != 0.0f || scene.isle[i].rock != 0.0f) {
                bend.amount = 1.0f;
            }
        }
    }
    mp6_world_bend_set(&bend);
}

static void ChangeTestTurn(void);

static void StagesExec(OMOBJ *obj)
{
    int line = LineNow(0);
    int night = GwSystem.curTime != FALSE;

    (void)obj;
    tick++;
    if (sceneLine >= 0) {
        SceneLook();
        LookApply();
        return;
    }
    if (line != lineNow && lineHeld == STAGE_HELD_NONE && GwSystem.turnNo != turnMade && GwSystem.timeTurn >= GwSystem.timeTurnMax) {
        /* The turn number goes up before the round's minigame. Day or night is about to change, for which the
         * board is built again: the new stage comes with that. */
        line = lineNow;
    }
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
        now.wobble = Mix(from.wobble, to.wobble, t);
        now.arms = from.arms < 0.0f || to.arms < 0.0f ? to.arms : Mix(from.arms, to.arms, t); /* ropes by day: the models change at once too */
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

static u32 Big32(const u8 *p)
{
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

/* data/<board>_pieces.bin (porting/village/island_pieces.py): which island the ground goes with, cell by cell, so that
 * what stands on it stays whole. */
static void PiecesRead(void)
{
    static u8 file[20 + 4 * PIECE_CELL_MAX];
    char path[48];
    union { u32 u; float f; } v[3];
    int len, i;

    pieces.num = 0;
    if (info->islandNum == 0) {
        return;
    }
    sprintf(path, "data/%s_pieces.bin", info->id);
    len = mod_file_read(path, file, sizeof(file));
    if (len < 20 || memcmp(file, "PIEC", 4) != 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        v[i].u = Big32(&file[4 + 4 * i]);
    }
    pieces.x = v[0].f;
    pieces.z = v[1].f;
    pieces.size = v[2].f;
    pieces.w = file[16] << 8 | file[17];
    pieces.h = file[18] << 8 | file[19];
    if (pieces.w * pieces.h > PIECE_CELL_MAX || len < 20 + 4 * pieces.w * pieces.h || !(pieces.size > 1.0f)) {
        return;
    }
    for (i = 0; i < pieces.w * pieces.h; i++) {
        pieces.cell[i] = Big32(&file[20 + 4 * i]);
    }
    pieces.num = pieces.w * pieces.h;
}

void StagesCreate(const MODBOARDINFO *boardInfo, const s16 *modelMdl, int modelNum, const STAGENIGHT *scriptNight)
{
    int i, start;

    info = boardInfo;
    night = scriptNight;
    mdl = modelMdl;
    mdlNum = modelNum;
    tick = 0;
    lineHeld = STAGE_HELD_NONE;
    pageF = FALSE;
    foldHeldF = bendF = cameraF = skyF = lookAroundF = changeF = FALSE;
    for (i = 0; i < info->stageNum; i++) {
        const MODBOARDSTAGE *s = &info->stage[i];

        bendF = bendF || (s->set & (MOD_STAGE_SET_FOLD | MOD_STAGE_SET_ISLANDS));
        cameraF = cameraF || (s->set & MOD_STAGE_SET_CAMERA);
        skyF = skyF || (s->set & MOD_STAGE_SET_SKY);
    }
    /* The board is rebuilt after every minigame: start from last turn's stage and ease into this one. */
    nightNow = GwSystem.curTime != FALSE;
    start = LineNow(GwSystem.turnNo > 1 ? 1 : 0);
    turnMade = GwSystem.turnNo;
    memset(&scene, 0, sizeof(scene));
    sceneLine = SceneLineGet(start);
    PiecesRead();
    if (sceneLine >= 0 && NightTest()) {
        start = LineGet(21, 25);
        nightNow = TRUE;
    } else if (sceneLine < 0 && NightHas() && LineNow(0) >= 0 && info->stage[LineNow(0)].when == MOD_STAGE_LAST_NIGHT) {
        start = LineNow(0); /* it has been seen: back from a duel, or a loaded game */
    } else if (sceneLine < 0 && GwSystem.curTime != GwSystem.nextTime) {
        start = LineNow(0); /* "Nighttime!" comes next: the new shape is there when the picture comes up, it does not bend into place under it */
    }
    lineNow = start;
    LookGet(start, nightNow, &now);
    from = to = now;
    if (sceneLine >= 0) {
        LookGet(sceneLine, TRUE, &to);
        scene.wake = now.wake;
        scene.lamp = now.lamp;
    }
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
        LookApply();
    }
    if (bendF) {
        mbev_NextTimeSet(StagesChangeTime);
        if (getenv("MP6_MOD_TEST_CHANGE") != NULL) mbev_TurnStartSet(ChangeTestTurn);
    }
    if (night != NULL) {
        night->create(info, mdl, mdlNum); /* its hook takes that one's place on the last night */
    }
}

int StagesSceneLine(void)
{
    return sceneLine;
}

void StagesSceneSet(const STAGESCENE *s)
{
    if (s != NULL) {
        scene = *s;
        return;
    }
    memset(&scene, 0, sizeof(scene));
    lineNow = sceneLine;
    nightNow = GwSystem.curTime != FALSE;
    sceneLine = -1;
    LookGet(lineNow, nightNow, &now);
    from = to = now;
    ease = 1.0f;
    ModelsShow(lineNow, nightNow);
    LookApply();
}

void StagesKill(void)
{
    if (info != NULL && (info->stageNum > 0 || info->happeningNum > 0)) {
        mp6_world_bend_set(NULL); /* minigames are level */
    }
    if (info != NULL && info->looseNum > 0) {
        LooseKill();
    }
    foldHeldF = FALSE;
}

/* MP6's evdef_ChangeTime looks at the whole board from 10000 away. A folded board shows its edges and the empty sky from
 * there, so here the camera stands over the town's middle, close enough that the town fills the picture. */
#define CHANGE_Z 150.0f
#define CHANGE_PITCH -52.0f
#define CHANGE_ZOOM 4400.0f

void StagesChangeTime(void)
{
    changeF = TRUE;
    mbCameraZoomSet(CHANGE_ZOOM);
    mbCameraRotSet(CHANGE_PITCH, 0.0f, 0.0f);
    mbCameraCenterSet(0.0f, 0.0f, CHANGE_Z);
    mbCameraMoveOnSet(FALSE);
    mbWipeFadeIn();
    mp6_event_post("board.time", GwSystem.turnNo, GwSystem.curTime ? "night" : "day");
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut();
    changeF = FALSE;
}

static void ChangeTestTurn(void)
{
    mbWipeDissolveFadeOut();
    StagesChangeTime();
    mbTelopTimeChangeKill();
    mbCameraMoveOnSet(TRUE);
    mbev_TurnStartSet(NULL);
    mbWipeDissolveFadeIn();
}

BOOL StagesCameraUsed(void)
{
    return cameraF || info->happeningNum > 0;
}

void StagesCamera(float *pitch, float *zoom)
{
    LOOK s = LookNow();

    if (changeF || (night != NULL && night->camera())) {
        return; /* the scene's own */
    }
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

void StagesLevelSet(float level)
{
    levelled = level;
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
