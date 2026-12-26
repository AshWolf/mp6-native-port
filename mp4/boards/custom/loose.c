/* Things that come loose, from the "loose" lines of a board's settings file (mod_board.h, MODBOARDLOOSE).
 * Each is a model of its own, built round its middle. By day it lies where it belongs. A stage's wake=
 * says how far its nights lift it: it drifts from its place, tilts and bobs, and those that orbit turn
 * together round the place "heart". Round there the snow falls upwards. Nothing else: no rule, no message.
 *
 * LoosePose() is porting/village/altar.py's pose() in the MP4 project, and the web viewer has it too
 * (porting/board_overview/stages.js): keep the three in step. Everything is worked out on the flat board;
 * the world bend only says where the ground under it has gone and which way is up there. Bent point by point like
 * the rest, tall things are squeezed up the walls: on the late nights the wreath was pressed flat at the top.
 *
 * "alive" lines stay where they are: they breathe, or look at whoever's turn it is. Those bend with the ground
 * like any other part of the board.
 *
 * Console: "wake <0..1>" holds them at a point of the month, "wake off" lets go. */
#include "dolphin.h"
#include "game/board/camera.h"
#include "game/board/main.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "happenings.h"
#include "loose.h"
#include "mp6_console.h"
#include "mp6_world_bend.h"
#include "stages.h"

#define LOOSE_PI 3.14159265f
#define TURN_SPEED 0.14f /* radians a second at wake 1: once round in 45 seconds */
#define FLAKES 90
#define FARTHEST 1.0f
#define FOOT -60.0f      /* the height at which the ground under a thing is felt: low, where nothing is squeezed */

extern BOOL shadowModelDrawF;

static const MODBOARDINFO *info;
static const s16 *models;
static int modelMax;
static HuVecF heart;
static BOOL heartF, heldF;
static float wake, heldAt, seconds, spin;
static Mtx heartAt;  /* how the ground under the heart lies */
static s16 flakeMdl;
static HuVecF posNow[MOD_BOARD_LOOSE_MAX], rotNow[MOD_BOARD_LOOSE_MAX], sizeNow[MOD_BOARD_LOOSE_MAX];

/* How the ground at a point of the flat board lies: takes flat places there to where they are drawn, without
 * bending or squeezing anything. */
static void Ground(float x, float y, float z, Mtx out)
{
    static Mtx back;
    HuVecF o, e, u, n;

    o.x = e.x = u.x = x;
    o.y = e.y = u.y = y;
    o.z = e.z = u.z = z;
    e.x += 20.0f;
    u.y += 20.0f;
    mp6_world_bend_point(&o.x, &o.y, &o.z);
    mp6_world_bend_point(&e.x, &e.y, &e.z);
    mp6_world_bend_point(&u.x, &u.y, &u.z);
    PSVECSubtract(&u, &o, &u);
    PSVECSubtract(&e, &o, &e);
    PSVECNormalize(&u, &u);
    PSVECCrossProduct(&e, &u, &n);
    PSVECNormalize(&n, &n);
    PSVECCrossProduct(&u, &n, &e);
    out[0][0] = e.x; out[0][1] = u.x; out[0][2] = n.x; out[0][3] = o.x;
    out[1][0] = e.y; out[1][1] = u.y; out[1][2] = n.y; out[1][3] = o.y;
    out[2][0] = e.z; out[2][1] = u.z; out[2][2] = n.z; out[2][3] = o.z;
    PSMTXTrans(back, -x, -y, -z);
    PSMTXConcat(out, back, out);
}

static void LoosePose(int i, HuVecF *pos, HuVecF *rot)
{
    const MODBOARDLOOSE *l = &info->loose[i];
    float k = wake > l->from ? powf((wake - l->from) / (1.0f - l->from), 1.25f) : 0.0f, t = seconds;
    float deg = 180.0f / LOOSE_PI, free = k * 3.0f < 1.0f ? k * 3.0f : 1.0f;

    if (k > FARTHEST) {
        k = FARTHEST; /* awaken.c wakes them further than any night: they whirl faster, not wider */
    }
    pos->x = l->at[0] + l->to[0] * k;
    pos->y = l->at[2] + l->to[2] * k;
    pos->z = -(l->at[1] + l->to[1] * k);
    if (l->orbit != 0.0f && heartF) {
        float x = pos->x - heart.x, y = pos->y - heart.y, a = spin * l->orbit;

        pos->x = heart.x + x * cosf(a) - y * sinf(a);
        pos->y = heart.y + x * sinf(a) + y * cosf(a) + l->lift * k;
    }
    pos->y += 11.0f * k * sinf(0.8f * t + 1.9f * (float)i);
    rot->x = l->turn[0] * k + deg * 0.1f * k * sinf(0.5f * t + 2.3f * (float)i);
    rot->y = l->turn[1] * k + deg * (0.1f * k * sinf(0.43f * t + 1.1f * (float)i) + (l->orbit != 0.0f ? 0.0f : spin * free));
    rot->z = l->turn[2] * k + deg * spin * l->orbit;
}

/* Whether the camera could have a thing in the picture: well inside of what it cannot see counts as unseen. */
static BOOL Seen(const HuVecF *at)
{
    HuVecF eye, center, to = *at;
    float d;

    mp6_world_bend_point(&to.x, &to.y, &to.z);
    mbCameraEyeGet(&eye);
    mbCameraCenterGet(&center);
    PSVECSubtract(&center, &eye, &center);
    PSVECSubtract(&to, &eye, &to);
    d = PSVECMag(&center) * PSVECMag(&to);
    return d < 1.0f || PSVECDotProduct(&center, &to) / d > 0.62f; /* 52 degrees off the middle: beyond the corners of a wide picture */
}

static void AlivePose(int i)
{
    const MODBOARDLOOSE *l = &info->loose[i];
    float k = wake < 1.0f ? wake : 1.0f, want, off;
    HuVecF to;

    posNow[i].x = l->at[0];
    posNow[i].y = l->at[2];
    posNow[i].z = -l->at[1];
    if (l->life == MOD_LIFE_BREATHE) {
        /* In a little faster than out, and it rests before the next. */
        float t = fmodf(seconds / 5.2f, 1.0f), b = t < 0.36f ? t / 0.36f : t < 0.86f ? 1.0f - (t - 0.36f) / 0.5f : 0.0f;

        b = k > 0.0f ? b * b * (3.0f - 2.0f * b) * l->much * (0.35f + 0.65f * k) : 0.0f;
        sizeNow[i].x = sizeNow[i].z = 1.0f + b;
        sizeNow[i].y = 1.0f + 0.3f * b;
        return;
    }
    if (k <= 0.0f || GwSystem.turnPlayerNo < 0 || GwSystem.turnPlayerNo >= GW_PLAYER_MAX) {
        rotNow[i].y = k <= 0.0f ? 0.0f : rotNow[i].y;
        return;
    }
    mbPlayerPosGet(GwSystem.turnPlayerNo, &to);
    want = atan2f(to.x - posNow[i].x, to.z - posNow[i].z) * 180.0f / LOOSE_PI - l->much;
    want -= 360.0f * floorf(want / 360.0f + 0.5f);
    if (l->life == MOD_LIFE_STARE) {
        if (!Seen(&posNow[i])) {
            rotNow[i].y = want;
        }
        return;
    }
    want = want < -55.0f ? -55.0f : want > 55.0f ? 55.0f : want; /* they hang on a wall */
    off = (want * (k < 0.5f ? 0.4f + 1.2f * k : 1.0f) - rotNow[i].y) * 0.03f;
    rotNow[i].y += off < -0.9f ? -0.9f : off > 0.9f ? 0.9f : off;
}

/* Snow going up: narrower the higher it is, until it is gone over the heart. */
static void FlakesDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static Mtx at;
    int i, num = (int)((wake < 1.0f ? wake : 1.0f) * FLAKES);

    (void)modelP;
    if (shadowModelDrawF || num <= 0) {
        return;
    }
    mp6_world_bend_model(flakeMdl, 1); /* here: hooks are drawn after their models' turn */
    PSMTXConcat(*mtx, heartAt, at);
    GXLoadPosMtxImm(at, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, (u16)(num * 4));
    for (i = 0; i < num; i++) {
        float u = fmodf((float)i * 0.618034f, 1.0f), v = fmodf((float)i * 0.754878f + 0.3f, 1.0f), w = fmodf((float)i * 0.569840f + 0.7f, 1.0f);
        float q = fmodf(seconds * (0.05f + 0.06f * w) + v, 1.0f), a = 2.0f * LOOSE_PI * u + 1.4f * q;
        float r = (120.0f + 520.0f * v) * (1.0f - 0.85f * q), size = 6.5f * sinf(LOOSE_PI * q) * (0.6f + 0.6f * w);
        float x = heart.x + cosf(a) * r, z = heart.z + sinf(a) * r * 0.8f, y = heart.y - 390.0f + (450.0f + 260.0f * wake) * q;
        static const float side[4] = { -1.0f, 0.0f, 1.0f, 0.0f }, up[4] = { 0.0f, -1.0f, 0.0f, 1.0f };
        int c;

        for (c = 0; c < 4; c++) { /* a small diamond that faces the camera */
            GXPosition3f32(x + side[c] * size, y + up[c] * size * 0.82f, z - up[c] * size * 0.57f);
            GXColor4u8(206, 255, 236, 255);
        }
    }
    GXEnd();
    mp6_world_bend_model(flakeMdl, 0);
}

/* Before anything is drawn, with the bend this very picture is drawn with: else they lag behind their altar. */
static void LoosePlace(void)
{
    static Mtx at, m;
    int i;

    if (heartF) {
        Ground(heart.x, FOOT, heart.z, heartAt);
    }
    for (i = 0; i < info->looseNum; i++) {
        const MODBOARDLOOSE *l = &info->loose[i];

        if (l->model < 0 || l->model >= modelMax || l->life != 0) {
            continue;
        }
        if (l->orbit != 0.0f && heartF) {
            PSMTXCopy(heartAt, at);
        } else {
            Ground(l->at[0], FOOT, -l->at[1], at);
        }
        mtxRot(m, rotNow[i].x, rotNow[i].y, rotNow[i].z);
        mtxTransCat(m, posNow[i].x, posNow[i].y, posNow[i].z);
        PSMTXConcat(at, m, m);
        Hu3DModelMtxSet(mbObjModelIDGet(models[l->model]), &m);
    }
}

static void LooseExec(OMOBJ *obj)
{
    int i;

    (void)obj;
    wake = heldF ? heldAt : StagesWake();
    seconds += 1.0f / 60.0f;
    spin = wake > 0.0f ? spin + wake * wake * TURN_SPEED / 60.0f : 0.0f;
    if (spin > 2.0f * LOOSE_PI) {
        spin -= 2.0f * LOOSE_PI;
    }
    for (i = 0; i < info->looseNum; i++) {
        int m = info->loose[i].model;

        if (m >= 0 && m < modelMax) {
            HuVecF pos, rot;

            if (info->loose[i].life != 0) {
                AlivePose(i);
                mbObjPosSetV(models[m], &posNow[i]);
                mbObjRotSet(models[m], 0.0f, rotNow[i].y, 0.0f);
                mbObjScaleSet(models[m], sizeNow[i].x, sizeNow[i].y, sizeNow[i].z);
                continue;
            }
            LoosePose(i, &pos, &rot);
            posNow[i] = pos;
            rotNow[i] = rot;
        }
    }
}

static void WakeCmd(int argc, const char *const *argv)
{
    heldF = argc > 1 && strcmp(argv[1], "off") != 0;
    if (heldF) {
        float v = (float)atof(argv[1]);

        heldAt = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    }
}

void LooseKill(void)
{
    mp6_world_bend_place(NULL);
}

void LooseCreate(const MODBOARDINFO *boardInfo, const s16 *modelMdl, int modelNum)
{
    int i;

    info = boardInfo;
    models = modelMdl;
    modelMax = modelNum;
    heldF = FALSE;
    wake = spin = 0.0f;
    memset(rotNow, 0, sizeof(rotNow));
    if (info->looseNum == 0) {
        return;
    }
    heartF = HappeningPlace("heart", &heart);
    if (heartF) {
        flakeMdl = Hu3DHookFuncCreate(FlakesDraw);
        Hu3DModelCameraSet(flakeMdl, HU3D_CAM0);
        Hu3DModelLayerSet(flakeMdl, 2);
        mp6_world_bend_level(flakeMdl);
        PSMTXIdentity(heartAt);
    }
    for (i = 0; i < info->looseNum; i++) {
        sizeNow[i].x = sizeNow[i].y = sizeNow[i].z = 1.0f;
        if (info->loose[i].model >= 0 && info->loose[i].model < modelMax && info->loose[i].life == 0) {
            mp6_world_bend_level(mbObjModelIDGet(models[info->loose[i].model]));
        }
    }
    LooseExec(NULL); /* in place from the first frame */
    mp6_world_bend_place(LoosePlace);
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, LooseExec);
    mp6_console_register("wake", "wake <0..1> | off -- hold the loose things at a point of the month", WakeCmd);
}
