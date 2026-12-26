/* The awakening: what happens when the party's last night falls (the "when = last_night" stage), once,
 * right after the night has been announced.
 *
 *   The altar's stones whirl and the lighthouse turns its beam out to sea.
 *   The ice, the mountains and the ground between the houses drop away into the deep.
 *   Behind the altar he comes up, dark; the beam climbs his face.
 *   The town breaks into islands, and they start to fall.
 *   His arms come up round them, and they hang still again.
 *   Two lights go on in his eyes. He looks the town over, blinks slowly, and that is all.
 *
 * No message, no rule, nothing to save. stages.c holds the board as it was until then (StagesSceneLine)
 * and goes over to the new stage when it ends. Quick Party's shorter events shorten it.
 *
 * It is on for boards whose settings say where he is ("place = god | x y z", the middle of his mask). The rest
 * comes from the stages: he is the level model that the last night's stage and the one after it
 * both show, the sky the level model that only the last night shows, the islands the other model it shows,
 * and what falls is what it hides. His model is porting/village/awaken.py in the MP4 project: its first object
 * is the mask, those called "arm" move on their own.
 *
 * Afterwards he breathes a little, for as long as he is there.
 *
 * Test lever: MP6_MOD_TEST_AWAKEN=1 with MP6_MOD_TEST_TURN=22 and MP6_MOD_TEST_NIGHT=1 plays it at once. */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/main.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "awaken.h"
#include "beam.h"
#include "happenings.h"
#include "mp6_events.h"
#include "mp6_world_bend.h"
#include "stages.h"

#define AWAKEN_PI 3.14159265f
#define TICKS 870       /* 14.5 seconds */
#define SE_RUMBLE 1053
#define PARTS 8
#define DEEP 6400.0f    /* he comes from this far down */
#define FALL 7000.0f    /* gone */

/* His eyes, from the middle of his mask, which is place "god" (awaken.py AT, SIZE, EYE). */
#define EYE_X 595.0f    /* to each side */
#define EYE_Y 430.0f    /* up */
#define EYE_Z 640.0f    /* towards the town, just before the mask */
#define EYE_W 350.0f
#define EYE_H 710.0f

extern int mp6_quick_play_scale_ticks(int ticks);
extern void evdef_ChangeTime(void);
extern void mbTelopTimeChangeKill(void);
extern void mbev_NextTimeSet(void (*hook)(void));
extern void mbev_TurnStartSet(void (*hook)(void));
extern void mbWipeDissolveFadeIn(void);
extern void mbWipeDissolveFadeOut(void);
extern BOOL shadowModelDrawF;

typedef struct {
    HSF_MATERIAL *mat;
    u8 color[3], lit[3];
} PART;

static const MODBOARDINFO *info;
static const s16 *models;
static int modelMax;
static int god, sky, line;
static unsigned long long isles, falls;
static PART part[PARTS];
static int partNum;
static HSF_OBJECT *arm[PARTS];
static int armNum;
static s16 eyeMdl = -1;
static BOOL sceneF, cameraF;
static HuVecF face;                      /* the middle of his mask */
static float rise, seconds;              /* how far below his place he is */
static float glow, lookX, lookY, lid;    /* his eyes */

static float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

/* 0..1 while t goes from a to b, slow at both ends. */
static float Step(float t, float a, float b)
{
    float u = Clamp((t - a) / (b - a), 0.0f, 1.0f);

    return u * u * (3.0f - 2.0f * u);
}

static float Mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* The last night's stage and who is in it; FALSE: nobody. */
static BOOL Cast(const MODBOARDINFO *b, int *godNo, int *skyNo, int *stageNo)
{
    unsigned long long night = 0, after = 0;
    int i;

    *godNo = *skyNo = *stageNo = -1;
    for (i = 0; i < b->placeNum && strcmp(b->place[i].name, "god") != 0; i++) {
    }
    if (i == b->placeNum) {
        return FALSE; /* only boards that ask for the scene, with a "place = god | x y z" line */
    }
    for (i = 0; i < b->stageNum; i++) {
        if (b->stage[i].when == MOD_STAGE_LAST_NIGHT) {
            night = b->stage[i].show;
            *stageNo = i;
        } else if (b->stage[i].when == MOD_STAGE_AFTER) {
            after = b->stage[i].show;
        }
    }
    for (i = 0; i < 64; i++) {
        if (night & b->levelModels & (1ULL << i)) {
            if (after & (1ULL << i)) {
                *godNo = i;
            } else {
                *skyNo = i;
            }
        }
    }
    return *godNo >= 0;
}

BOOL AwakenHas(const MODBOARDINFO *b)
{
    int a, c, d;

    return Cast(b, &a, &c, &d);
}

BOOL AwakenTest(void)
{
    const char *env = getenv("MP6_MOD_TEST_AWAKEN");

    return env != NULL && env[0] == '1' && GwSystem.turnNo == 1;
}

BOOL AwakenCamera(void)
{
    return cameraF;
}

static void Dim(float k)
{
    int i, c;

    for (i = 0; i < partNum; i++) {
        for (c = 0; c < 3; c++) {
            part[i].mat->color[c] = (u8)(part[i].color[c] * k);
            part[i].mat->litColor[c] = (u8)(part[i].lit[c] * k);
        }
    }
}

/* ---- His eyes ---- */

static void Glow(float x, float y, float rx, float ry, float inner, const float *rgb)
{
    int i, e;

    for (i = 0; i < 32; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
        for (e = 0; e < 4; e++) {
            float a = 2.0f * AWAKEN_PI * (float)(i + (e & 1)) / 32.0f, r = e < 2 ? inner : 1.0f, k = e < 2 ? 1.0f : 0.0f;

            GXPosition3f32(x + cosf(a) * rx * r, y + sinf(a) * ry * r, face.z + EYE_Z);
            GXColor4u8((u8)(rgb[0] * k), (u8)(rgb[1] * k), (u8)(rgb[2] * k), 255);
        }
        GXEnd();
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
        for (e = 0; e < 3; e++) {
            float a = 2.0f * AWAKEN_PI * (float)(i + (e == 2)) / 32.0f, r = e == 0 ? 0.0f : inner;

            GXPosition3f32(x + cosf(a) * rx * r, y + sinf(a) * ry * r, face.z + EYE_Z);
            GXColor4u8((u8)rgb[0], (u8)rgb[1], (u8)rgb[2], 255);
        }
        GXEnd();
    }
}

static void EyesDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    int side;

    (void)modelP;
    if (shadowModelDrawF || glow <= 0.01f) {
        return;
    }
    mp6_world_bend_model(eyeMdl, 1); /* here: hooks are drawn after their models' turn */
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (side = -1; side <= 1; side += 2) {
        float x = face.x + side * EYE_X + lookX * EYE_W * 0.42f, y = face.y + EYE_Y - rise + lookY * EYE_H * 0.4f;
        float halo[3] = { 150.0f * glow, 84.0f * glow, 26.0f * glow }, core[3] = { 255.0f * glow, 214.0f * glow, 130.0f * glow };

        Glow(x, y, 330.0f, 330.0f * (0.35f + 0.65f * lid), 0.12f, halo);
        Glow(x, y, 112.0f, 6.0f + 126.0f * lid, 0.62f, core);
    }
    mp6_world_bend_model(eyeMdl, 0);
}

/* ---- The scene ---- */

static void CameraPut(float t)
{
    static const float key[][4] = { /* tick, height, distance, tilt */
        { 0.0f, 260.0f, 1750.0f, -7.0f }, { 170.0f, 300.0f, 2050.0f, -5.0f }, { 420.0f, 520.0f, 4700.0f, -7.0f }, { 870.0f, 560.0f, 5300.0f, -10.0f }
    };
    HuVecF heart;
    int i = 0;
    float k, y, dist;

    while (i < 2 && t > key[i + 1][0]) {
        i++;
    }
    k = Step(t, key[i][0], key[i + 1][0]);
    y = Mix(key[i][1], key[i + 1][1], k);
    dist = Mix(key[i][2], key[i + 1][2], k);
    HappeningPlace("altar", &heart);
    mbCameraRotSet(Mix(key[i][3], key[i + 1][3], k), 0.0f, 0.0f);
    mbCameraZoomSet(dist);
    mbCameraCenterSet(heart.x, y, heart.z);
}

static void ModelsY(unsigned long long set, float y)
{
    int i;

    for (i = 0; i < modelMax && i < 64; i++) {
        if (set & (1ULL << i)) {
            mbObjPosSet(models[i], 0.0f, y, 0.0f);
        }
    }
}

static void ModelsDisp(unsigned long long set, BOOL on)
{
    int i;

    for (i = 0; i < modelMax && i < 64; i++) {
        if (set & (1ULL << i)) {
            mbObjDispSet(models[i], on);
        }
    }
}

static void GodPut(void)
{
    mbObjPosSet(models[god], 0.0f, -rise, 0.0f);
}

static void AwakenRun(void)
{
    static STAGESCENE s; /* static: small stacks */
    static HuVecF at;
    int ticks = mp6_quick_play_scale_ticks(TICKS), i, k, p, done = 0;

    HappeningPlace("god", &face);
    OSReport("[AWAKEN] turn %d\n", GwSystem.turnNo);
    mp6_event_post("board.awaken", GwSystem.turnNo, "start");
    mbStatusDispBackup();
    mbStatusDispSetAll(FALSE);
    mbMusFadeOutSpeed(MB_MUS_CHAN_BG, 1500);
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        mbPlayerRotYSet(p, 180.0f);
    }
    mbCameraMoveStop();
    mbCameraFocusReset();
    mbCameraMoveOnSet(FALSE);
    cameraF = sceneF = TRUE;
    rise = DEEP;
    glow = lookX = lookY = 0.0f;
    lid = 0.0f;
    Dim(0.12f);
    GodPut();
    ModelsDisp((1ULL << god) | (sky >= 0 ? 1ULL << sky : 0), TRUE);
    CameraPut(0.0f);
    memset(&s, 0, sizeof(s));
    for (i = 0; i <= ticks; i++) {
        float t = (float)i * TICKS / (float)ticks, fall;

        if (i == 1) {
            mbWipeDissolveFadeIn(); /* half a second */
        }
        CameraPut(t);
        s.wake = Mix(0.82f, 1.55f, Step(t, 20.0f, 170.0f)) - 0.55f * Step(t, 470.0f, 640.0f);
        s.fold = Step(t, 170.0f, 420.0f);
        s.islands = 1.14f * Step(t, 320.0f, 480.0f) - 0.14f * Step(t, 480.0f, 640.0f);
        s.sag = 330.0f * Step(t, 330.0f, 470.0f) * (1.0f - Step(t, 480.0f, 610.0f));
        s.rock = 9.0f * Step(t, 330.0f, 470.0f) * (1.0f - Step(t, 490.0f, 640.0f));
        StagesSceneSet(&s);

        /* What there was falls: the ice first. */
        fall = t - 175.0f;
        for (k = 0; k < modelMax && k < 64; k++) {
            if (falls & (1ULL << k)) {
                float f = fall - 11.0f * (float)(k % 4);

                mbObjPosSet(models[k], 0.0f, f > 0.0f ? -0.32f * f * f : 0.0f, 0.0f);
                if (f > 0.0f && 0.32f * f * f > FALL) {
                    mbObjDispSet(models[k], FALSE);
                }
            }
        }
        rise = DEEP * (1.0f - Step(t, 175.0f, 500.0f));
        GodPut();
        mp6_world_bend_level(eyeMdl);
        for (k = 0; k < armNum; k++) {
            arm[k]->mesh.curr.pos.y = -5200.0f * (1.0f - Step(t, 400.0f + 22.0f * k, 590.0f + 18.0f * k));
        }
        Dim(Mix(0.12f, 1.0f, Step(t, 330.0f, 520.0f)));

        at.x = face.x;
        at.y = Mix(700.0f, face.y + 200.0f - rise, Step(t, 260.0f, 420.0f));
        if (at.y < 500.0f) at.y = 500.0f;
        at.z = Mix(-3600.0f, face.z + EYE_Z, Step(t, 170.0f, 330.0f));
        BeamPoint(&at, Step(t, 30.0f, 150.0f));

        glow = Step(t, 600.0f, 650.0f);
        lid = Step(t, 600.0f, 665.0f) * (1.0f - Step(t, 785.0f, 800.0f) + Step(t, 812.0f, 832.0f));
        lookX = -Step(t, 670.0f, 690.0f) + 2.0f * Step(t, 710.0f, 735.0f) - Step(t, 755.0f, 775.0f);
        lookY = -0.55f * Step(t, 670.0f, 690.0f);

        if (done == 0 && t >= 60.0f) {
            mbAudFXPlay(SE_RUMBLE);
            mbCameraShakeSet((s16)mp6_quick_play_scale_ticks(110), 8.0f);
            done = 1;
        } else if (done == 1 && t >= 175.0f) {
            ModelsDisp(isles, TRUE);
            mbAudFXPlay(SE_RUMBLE);
            mbCameraShakeSet((s16)mp6_quick_play_scale_ticks(70), 45.0f);
            mp6_event_post("board.awaken", GwSystem.turnNo, "fall");
            done = 2;
        } else if (done == 2 && t >= 330.0f) {
            mbAudFXPlay(SE_RUMBLE);
            mbCameraShakeSet((s16)mp6_quick_play_scale_ticks(90), 40.0f);
            mp6_event_post("board.awaken", GwSystem.turnNo, "break");
            done = 3;
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut(); /* the turn fades in from this picture */
    ModelsY(falls, 0.0f);
    rise = 0.0f;
    glow = 0.0f;
    Dim(1.0f);
    GodPut();
    BeamPoint(&at, 0.0f);
    StagesSceneSet(NULL);
    cameraF = sceneF = FALSE;
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        mbPlayerRotYSet(p, 0.0f);
    }
    mbCameraMoveOnSet(TRUE);
    mbCameraPlayerViewSetFast(GwSystem.turnPlayerNo < 0 ? 0 : GwSystem.turnPlayerNo, MB_CAMERA_VIEW_WALK);
    mbStatusDispRestore();
    mp6_event_post("board.awaken", GwSystem.turnNo, "done");
}

static void AwakenNight(void)
{
    evdef_ChangeTime();
    mbTelopTimeChangeKill(); /* its sign would stay up through the scene */
    AwakenRun();
}

static void AwakenTestTurn(void)
{
    if (StagesSceneLine() >= 0) {
        mbWipeDissolveFadeOut();
        AwakenRun();
        mbWipeDissolveFadeIn();
    }
}

/* He breathes. */
static void AwakenExec(OMOBJ *obj)
{
    int k;

    (void)obj;
    if (sceneF) {
        return;
    }
    seconds += 1.0f / 60.0f;
    mbObjPosSet(models[god], 0.0f, 26.0f * sinf(0.55f * seconds), 0.0f);
    for (k = 0; k < armNum; k++) {
        arm[k]->mesh.curr.pos.y = 55.0f * sinf(0.5f * seconds + 1.7f * (float)k);
    }
}

void AwakenCreate(const MODBOARDINFO *boardInfo, const s16 *modelMdl, int modelNum)
{
    HSF_DATA *hsf;
    int i, stage;

    info = boardInfo;
    models = modelMdl;
    modelMax = modelNum;
    cameraF = sceneF = FALSE;
    partNum = armNum = 0;
    eyeMdl = -1;
    if (!Cast(info, &god, &sky, &stage) || god >= modelNum || (hsf = Hu3DData[mbObjModelIDGet(modelMdl[god])].hsf) == NULL) {
        return;
    }
    isles = info->stage[stage].show & ~info->levelModels;
    falls = info->stage[stage].hide & ~info->dayModels;
    for (i = 0; i < hsf->materialNum && partNum < PARTS; i++) {
        HSF_MATERIAL *m = &hsf->material[i];

        part[partNum].mat = m;
        memcpy(part[partNum].color, m->color, 3);
        memcpy(part[partNum].lit, m->litColor, 3);
        partNum++;
    }
    for (i = 0; i < hsf->objectNum && armNum < PARTS; i++) { /* mask, hood, robe, arms: in that order */
        HSF_OBJECT *o = &hsf->object[i];

        if (o->type == HSF_OBJ_MESH && o->name != NULL && atoi(o->name + strcspn(o->name, "0123456789")) > 3) {
            arm[armNum++] = o;
        }
    }
    seconds = 0.0f;
    omAddObjEx(mbObjMan, 0x101, 0, 0, -1, AwakenExec);
    if (StagesSceneLine() >= 0) {
        eyeMdl = Hu3DHookFuncCreate(EyesDraw);
        Hu3DModelCameraSet(eyeMdl, HU3D_CAM0);
        Hu3DModelLayerSet(eyeMdl, 4);
        mp6_world_bend_level(eyeMdl);
        if (AwakenTest()) {
            mbev_TurnStartSet(AwakenTestTurn);
        } else {
            mbev_NextTimeSet(AwakenNight);
        }
    }
}
