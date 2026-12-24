/* Chrismouth's happenings (happenings.h names them).
 *
 *   blink  The eye in the chapel window looks round, then at you. It blinks, and with it the screen.
 *          When it opens again something is different: the players have changed places, the Star is
 *          somewhere else, everyone wears a Shy Guy's mask until the end of the next turn, or nothing
 *          you can find.
 *   pull   Something is on the line at the fishing hole. Every pull brings more coins; stop and keep them,
 *          or pull once too often and go under with the catch.
 *   extra  A Shy Guy comes up beside you. After the round's last turn he takes one of his own: he rolls,
 *          walks, takes 3 coins from everyone he passes, and is gone.
 *   guest  You name another player. The villagers carry them to the altar, and what they get there is a
 *          surprise: mostly good.
 *
 * Places come from the settings file ("place = eye | x y z", also altar and hole).
 * Test lever: MP6_MOD_TEST_HAPPENING_ROLL=<0-99> is the roll that decides what blink, pull and guest do;
 * the Extra Player walks that many spaces and one. MP6_MOD_TEST_MASKS=1: everyone wears a mask. */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/board/window.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/process.h"
#include "mp4_data.h"
#include "mp6_events.h"
#include "msm_se.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../src/mp4/mp4_board.h"
#include "happenings.h"
#include "stages.h"
#include "village.h"

#define VILLAGE_PI 3.14159265f
#define DIR_W03 119                  /* MP4's w03.bin: Shy Guy's Jungle Jam */
#define MASU_FLAG_SHOP_STAND 0x0020  /* MP6's shop path link */
#define SE_RUMBLE 1053               /* stand-in sounds, all of them */
#define SE_HOP MSM_SE_BRD00_40

extern int mp6_quick_play_scale_ticks(int ticks);
extern int mbCoinAddExec(int playerNo, int coinNum);
extern void mbComChoiceListDownSet(s32 num);
extern void mbWipeFadeOut(void);
extern void mbWipeFadeIn(void);
extern void mbWipeSpecialFadeOutCreate(int type, int time);
extern void mbWipeSpecialFadeInCreate(int type, int time);
extern void mbStarObjDispSetAll(BOOL dispF);
extern int mbCapMasuNextGet(int playerNo);
extern int mbDiceProcExec(int playerNo, int diceType, s8 *valueTbl, int *tutorialVal, BOOL padWinF, BOOL waitF,
    HuVecF *pos, int color);
extern void mbDiceObjHit(int playerNo);
extern void mbDicePadBtnHookSet(int playerNo, u16 (*hook)(int playerNo));
extern void mbDiceMotHookSet(int playerNo, void (*hook)(int playerNo));
extern BOOL mbDiceKillCheck(int playerNo);
extern OMOBJ *mbDiceSNpcNumCreate(int playerNo, HuVecF *pos);
extern void mbDiceSNpcNumPosSet(OMOBJ *obj, HuVecF *pos);
extern void mbDiceSNpcNumSet(OMOBJ *obj, u8 value);
extern void mbDiceSNpcNumKill(OMOBJ *obj);
extern BOOL shadowModelDrawF;
extern BOOL mbSaveNewF;

/* ---- Shared ---- */

static char mesBuf[4][200];
static int mesNo;

static u32 Mes(const char *ascii)
{
    char *out = mesBuf[mesNo];

    mesNo = (mesNo + 1) % 4;
    Mp4TextEncode(out, ascii);
    return (u32)(uintptr_t)out;
}

#define ROLL_TEST "MP6_MOD_TEST_HAPPENING_ROLL"

static int Roll(void)
{
    const char *test = getenv(ROLL_TEST);

    return test != NULL ? atoi(test) : (int)mbRandMod(100);
}

static void Wait(int ticks)
{
    HuPrcSleep(mp6_quick_play_scale_ticks(ticks));
}

/* Degrees about y to face from one point to another. */
static float Facing(const HuVecF *from, const HuVecF *to)
{
    return atan2f(to->x - from->x, to->z - from->z) * 180.0f / VILLAGE_PI;
}

static void PlayerFace(int p, float angle)
{
    mbPlayerRotateStart(p, (s16)angle, 15);
    while (!mbPlayerRotateCheck(p)) {
        HuPrcVSleep();
    }
}

static BOOL SpaceTaken(int id)
{
    int p;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (GwPlayer[p].masuId == id) {
            return TRUE;
        }
    }
    return FALSE;
}

static void PlayerPlace(int p, s16 id)
{
    HuVecF pos;

    GwPlayer[p].masuId = GwPlayer[p].masuIdNext = id;
    mbMasuPosGet(id, &pos);
    mbPlayerPosSetV(p, &pos);
}

/* ---- Shy Guys (MP4) ---- */

enum { SHY_IDLE = 1, SHY_WALK, SHY_MOT3, SHY_MOT4 };
#define SHY_SINK 170.0f /* this far under the snow they cannot be seen */

static const int shyMotTbl[] = { MP4_DATANUM(DIR_W03, 28), MP4_DATANUM(DIR_W03, 29), MP4_DATANUM(DIR_W03, 30),
    MP4_DATANUM(DIR_W03, 31), -1 };

static MBMODELID ShyCreate(BOOL linkF)
{
    MBMODELID id = mbObjCreate(MP4_DATANUM(DIR_W03, 27), shyMotTbl, linkF);

    mbObjMotionSet(id, SHY_IDLE, HU3D_MOTATTR_LOOP);
    return id;
}

/* Up out of the snow (or back into it): num of them at once. */
static void ShyRise(const MBMODELID *id, const HuVecF *at, int num, BOOL upF)
{
    int ticks = mp6_quick_play_scale_ticks(28), i, k;

    for (i = 1; i <= ticks; i++) {
        float t = HappeningEase(i, ticks);

        for (k = 0; k < num; k++) {
            mbObjPosSet(id[k], at[k].x, at[k].y - SHY_SINK * (upF ? 1.0f - t : t), at[k].z);
        }
        HuPrcVSleep();
    }
}

/* ---- Drawing: the eye in the window, the eyelids over the screen, the masks ---- */

#define EYE_STEPS 24
#define EYE_W 88.0f
#define EYE_H 60.0f
#define EYE_GLASS 95.0f /* the window's radius */

static s16 eyeMdl = -1, lidMdl = -1;
static HuVecF eyePos;
static BOOL eyeHeldF;       /* the Blink has it; otherwise it watches whose turn it is */
static float eyeOpen;       /* 0 shut .. 1 */
static float eyeX, eyeY;    /* where it looks, -1..1 */
static float lidOpen = 1.0f;

static void DrawSetup(void)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

/* An oval at (cx, cy), cut off by lids that meet at the corners of an eye w wide and lid high. */
static void EyeOval(float w, float lid, float cx, float cy, float rx, float ry, u8 r, u8 g, u8 b)
{
    int i;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (EYE_STEPS + 1) * 2);
    for (i = 0; i <= EYE_STEPS; i++) {
        float u = 2.0f * (float)i / EYE_STEPS - 1.0f, x = cx + rx * u;
        float half = ry * sqrtf(1.0f - u * u), edge = lid * (1.0f - (x / w) * (x / w));
        float top = cy + half, bottom = cy - half;

        edge = edge < 0.0f ? 0.0f : edge;
        top = top > edge ? edge : top < -edge ? -edge : top;
        bottom = bottom < -edge ? -edge : bottom > edge ? edge : bottom;
        GXPosition3f32(x, top, 0.0f);
        GXColor4u8(r, g, b, 255);
        GXPosition3f32(x, bottom, 0.0f);
        GXColor4u8(r, g, b, 255);
    }
    GXEnd();
}

static void EyeDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static const u8 iris[5][3] = { { 70, 14, 112 }, { 122, 34, 176 }, { 168, 60, 214 }, { 214, 110, 236 }, { 250, 176, 240 } };
    float x = eyeX * 40.0f, y = eyeY * 22.0f, lid = EYE_H * eyeOpen, show = eyeOpen * 8.0f;
    int i;

    if (shadowModelDrawF || eyeOpen <= 0.01f) {
        return;
    }
    show = show > 1.0f ? 1.0f : show;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    DrawSetup();
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    /* The lids fill the window; a paler rim, then the wet dark line round the eye. */
    EyeOval(EYE_GLASS, 1000.0f, 0.0f, 0.0f, EYE_GLASS, EYE_GLASS, (u8)(44 * show), (u8)(20 * show), (u8)(74 * show));
    EyeOval(EYE_W + 5.0f, lid + 20.0f, 0.0f, 0.0f, EYE_W + 5.0f, 1000.0f, (u8)(78 * show), (u8)(38 * show), (u8)(112 * show));
    EyeOval(EYE_W + 3.0f, lid + 8.0f, 0.0f, 0.0f, EYE_W + 3.0f, 1000.0f, 12, 5, 20);
    EyeOval(EYE_W, lid, 0.0f, 0.0f, EYE_W, 1000.0f, 176, 172, 150);
    EyeOval(EYE_W, lid, 0.0f, -7.0f, EYE_W * 0.93f, EYE_H * 0.9f, 232, 236, 204);
    EyeOval(EYE_W, lid, x, y, 47.0f, 47.0f, 30, 4, 48);
    for (i = 0; i < 5; i++) {
        EyeOval(EYE_W, lid, x, y - (float)i * 1.2f, 43.0f - 6.0f * (float)i, 43.0f - 6.0f * (float)i, iris[i][0], iris[i][1], iris[i][2]);
    }
    EyeOval(EYE_W, lid, x, y, 8.0f + 6.0f * eyeOpen, 36.0f, 6, 0, 10);
    EyeOval(EYE_W, lid, x * 0.8f - 16.0f, y * 0.8f + 18.0f, 8.0f, 8.0f, 255, 255, 255);
    /* Its depth, once: it is sorted by distance among the town's pieces, and the glass comes later. */
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_FALSE);
    EyeOval(EYE_GLASS, 1000.0f, 0.0f, 0.0f, EYE_GLASS, EYE_GLASS, 0, 0, 0);
    GXSetColorUpdate(GX_TRUE);
    /* Its light on the stones round it. */
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    for (i = 0; i < EYE_STEPS; i++) {
        float a = 2.0f * VILLAGE_PI * (float)i / EYE_STEPS, b = 2.0f * VILLAGE_PI * (float)(i + 1) / EYE_STEPS;

        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
        GXPosition3f32(0.0f, 0.0f, 24.0f);
        GXColor4u8((u8)(92 * eyeOpen), (u8)(26 * eyeOpen), (u8)(120 * eyeOpen), 255);
        GXPosition3f32(300.0f * cosf(a), 300.0f * sinf(a), 24.0f);
        GXColor4u8(0, 0, 0, 255);
        GXPosition3f32(300.0f * cosf(b), 300.0f * sinf(b), 24.0f);
        GXColor4u8(0, 0, 0, 255);
        GXEnd();
    }
}

static void LidDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx44 proj;
    Mtx id;
    int side, i;

    if (shadowModelDrawF || lidOpen >= 1.0f) {
        return;
    }
    C_MTXOrtho(proj, 1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 10.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC); /* Hu3D sets its own again after each hook */
    MTXIdentity(id);
    GXLoadPosMtxImm(id, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    DrawSetup();
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    for (side = 1; side >= -1; side -= 2) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (EYE_STEPS + 1) * 2);
        for (i = 0; i <= EYE_STEPS; i++) {
            float x = 2.0f * (float)i / EYE_STEPS - 1.0f;

            GXPosition3f32(x * 1.05f, 1.05f * (float)side, -1.0f);
            GXColor4u8(0, 0, 0, 255);
            GXPosition3f32(x * 1.05f, lidOpen * 1.8f * (1.0f - 0.4f * x * x) * (float)side, -1.0f);
            GXColor4u8(0, 0, 0, 255);
        }
        GXEnd();
    }
}

/* The chapel's eye by night: it follows whoever's turn it is, in jumps as eyes do, and blinks. */
static void EyeExec(OMOBJ *obj)
{
    static float wantX, wantY;
    static int blink;
    float open = StagesEye(), x, y, dist;
    HuVecF pos;

    (void)obj;
    if (eyeHeldF) {
        return;
    }
    if (open <= 0.0f) {
        eyeOpen = 0.0f;
        return;
    }
    mbPlayerPosGet(GwSystem.turnPlayerNo, &pos);
    dist = sqrtf((pos.x - eyePos.x) * (pos.x - eyePos.x) + (pos.y - eyePos.y) * (pos.y - eyePos.y) +
        (pos.z - eyePos.z) * (pos.z - eyePos.z)) + 1.0f;
    x = (pos.x - eyePos.x) / dist;
    y = (pos.y - eyePos.y) / dist;
    if (fabsf(x - wantX) > 0.1f || fabsf(y - wantY) > 0.1f) {
        wantX = x;
        wantY = y;
    }
    eyeX += (wantX - eyeX) * 0.22f;
    eyeY += (wantY - eyeY) * 0.22f;
    if (--blink < -14) {
        blink = 200 + (int)(frandf() * 320.0f);
    }
    eyeOpen = blink < 0 ? open * fabsf(1.0f + (float)blink / 7.0f) : open;
}

/* ---- Masks: for a while everyone wears a Shy Guy's face ---- */

#define MASK_STEPS 14
#define MASK_RINGS 4

extern char *CharHeadObjNameTbl[];

static s16 maskMdl = -1;
static int maskTurn; /* worn up to the end of this turn, 0 = not */
static Mtx maskMtx[GW_PLAYER_MAX];
static BOOL maskOnF[GW_PLAYER_MAX];
static struct {
    int charNo;    /* one more than the character it was measured on, 0 = not measured */
    int idle;      /* ticks it has stood still */
    BOOL bodyF;    /* on the body: a costume with nothing at the head joint */
    HuVecF at;     /* the mask's middle, standing still at the origin */
    float size;
    Mtx fromHead;  /* undoes the head joint's place at that moment */
} maskFace[GW_PLAYER_MAX];

/* From the head's joint to the face, by character: forward, up, and the mask's half width. */
static const float maskFit[15][3] = {
    { 30, 22, 27 },  /* Mario */
    { 30, 24, 27 },  /* Luigi */
    { 30, 4, 27 },   /* Peach */
    { 30, 22, 27 },  /* Yoshi */
    { 30, 22, 27 },  /* Wario */
    { 30, -10, 27 }, /* Daisy */
    { 30, -9, 27 },  /* Waluigi */
    { 30, 22, 27 },  /* Toad */
    { 34, 10, 38 },  /* Boo */
    { 32, 24, 29 },  /* Koopa Kid */
    { 30, 24, 27 },  /* Toadette */
    { 32, 24, 29 }, { 32, 24, 29 }, { 32, 24, 29 }, { 30, 22, 27 },
};

/* A round patch of the mask's bowl; everything in half widths. */
static void MaskPatch(float cx, float cy, float rx, float ry, float lift, int r, int g, int b)
{
    static const float dim[2] = { 1.0f, 0.62f };
    int ring, i, k;

    for (ring = 0; ring < MASK_RINGS; ring++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (MASK_STEPS + 1) * 2);
        for (i = 0; i <= MASK_STEPS; i++) {
            float a = 2.0f * VILLAGE_PI * (float)i / MASK_STEPS;

            for (k = 0; k < 2; k++) {
                float q = (float)(ring + k) / MASK_RINGS;
                float x = cx + rx * q * cosf(a), y = cy + ry * q * sinf(a);
                float deep = 1.0f - x * x - (y / 1.14f) * (y / 1.14f), z = 0.62f * sqrtf(deep > 0.0f ? deep : 0.0f);
                float light = 0.92f + 0.14f * y - 0.10f * x - 0.16f * (1.0f - z / 0.62f);

                light = (light > 1.0f ? 1.0f : light) * (GwSystem.curTime != FALSE ? dim[1] + 0.1f : dim[0]);
                GXPosition3f32(x, y, z + lift);
                GXColor4u8((u8)(r * light), (u8)(g * light), (u8)((float)b * (GwSystem.curTime != FALSE ? light * 1.2f : light)), 255);
            }
        }
        GXEnd();
    }
}

static void MaskDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx place;
    int p;

    if (shadowModelDrawF) {
        return;
    }
    DrawSetup();
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (!maskOnF[p]) {
            continue;
        }
        MTXConcat(*mtx, maskMtx[p], place);
        GXLoadPosMtxImm(place, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        MaskPatch(0.0f, 0.0f, 1.0f, 1.14f, 0.0f, 250, 246, 236);
        MaskPatch(-0.36f, 0.22f, 0.21f, 0.35f, 0.02f, 12, 8, 14);
        MaskPatch(0.36f, 0.22f, 0.21f, 0.35f, 0.02f, 12, 8, 14);
        MaskPatch(0.0f, -0.52f, 0.13f, 0.15f, 0.02f, 12, 8, 14);
    }
}

static void PlayerMtx(int p, Mtx out)
{
    HuVecF pos, scale;
    float a = mbPlayerRotYGet(p) * VILLAGE_PI / 180.0f;

    mbPlayerPosGet(p, &pos);
    mbPlayerScaleGet(p, &scale);
    MTXIdentity(out);
    out[0][0] = scale.x * cosf(a);
    out[0][2] = scale.z * sinf(a);
    out[1][1] = scale.y;
    out[2][0] = -scale.x * sinf(a);
    out[2][2] = scale.z * cosf(a);
    out[0][3] = pos.x;
    out[1][3] = pos.y;
    out[2][3] = pos.z;
}

/* Finds the face of a player who stands still, head up and looking straight ahead. */
static void MaskMeasure(int p)
{
    static Mtx stand, head, m;
    HU3D_MODELID id = mbPlayerModelIDGet(p);
    HSF_DATA *hsf = Hu3DData[id].hsf;
    const float *fit = maskFit[GwPlayer[p].charNo];
    HuVecF lo, hi, v;
    int i, k;

    PlayerMtx(p, m);
    if (!MTXInverse(m, stand)) {
        return;
    }
    Hu3DModelObjMtxGet(id, CharHeadObjNameTbl[GwPlayer[p].charNo], m);
    MTXConcat(stand, m, head);
    maskFace[p].at.x = head[0][3];
    maskFace[p].at.y = head[1][3] + fit[1];
    maskFace[p].at.z = head[2][3] + fit[0];
    maskFace[p].size = fit[2];
    maskFace[p].bodyF = !MTXInverse(head, maskFace[p].fromHead);

    lo.x = lo.y = lo.z = 1.0e6f;
    hi.x = hi.y = hi.z = -1.0e6f;
    for (i = 0; i < hsf->objectNum; i++) {
        HSF_OBJECT *o = &hsf->object[i];

        if (o->type != HSF_OBJ_MESH || o->mesh.vertex == NULL) {
            continue;
        }
        Hu3DModelObjMtxGet(id, o->name, m);
        MTXConcat(stand, m, m);
        for (k = 0; k < o->mesh.vertex->count; k++) {
            MTXMultVec(m, &((HuVecF *)o->mesh.vertex->data)[k], &v);
            lo.x = v.x < lo.x ? v.x : lo.x;
            lo.y = v.y < lo.y ? v.y : lo.y;
            hi.x = v.x > hi.x ? v.x : hi.x;
            hi.y = v.y > hi.y ? v.y : hi.y;
            hi.z = v.z > hi.z ? v.z : hi.z;
        }
    }
    if (hi.y > lo.y && maskFace[p].at.y > hi.y - 5.0f) {
        maskFace[p].bodyF = TRUE;
    }
    if (maskFace[p].bodyF) {
        float w = hi.x - lo.x;

        maskFace[p].size = 0.36f * w;
        maskFace[p].at.x = (hi.x + lo.x) * 0.5f;
        maskFace[p].at.y = lo.y + 0.7f * (hi.y - lo.y);
        maskFace[p].at.z = hi.z - 0.14f * w;
    }
    maskFace[p].charNo = GwPlayer[p].charNo + 1;
    OSReport("[HAPPENING] mask of player %d (character %d): %s, at %.0f %.0f %.0f, half width %.0f; model %.0f..%.0f high\n", p,
        GwPlayer[p].charNo, maskFace[p].bodyF ? "body" : "head", maskFace[p].at.x, maskFace[p].at.y, maskFace[p].at.z,
        maskFace[p].size, lo.y, hi.y);
}

static void MaskExec(OMOBJ *obj)
{
    static Mtx put, now;
    int p;

    (void)obj;
    if (maskTurn != 0 && GwSystem.turnNo > maskTurn) {
        maskTurn = 0;
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int c = GwPlayer[p].charNo;

        maskOnF[p] = FALSE;
        if (c < 0 || c >= 15 || !mbPlayerDispGet(p)) {
            continue;
        }
        if (maskFace[p].charNo != c + 1) {
            maskFace[p].idle = mbPlayerMotionGet(p) == 1 ? maskFace[p].idle + 1 : 0;
            if (maskFace[p].idle < 20) {
                continue;
            }
            MaskMeasure(p);
        }
        maskOnF[p] = maskFace[p].charNo == c + 1 && (maskTurn != 0 || getenv("MP6_MOD_TEST_MASKS") != NULL);
        if (!maskOnF[p]) {
            continue;
        }
        MTXIdentity(put);
        put[0][0] = put[1][1] = put[2][2] = maskFace[p].size;
        put[0][3] = maskFace[p].at.x;
        put[1][3] = maskFace[p].at.y;
        put[2][3] = maskFace[p].at.z;
        if (maskFace[p].bodyF) {
            PlayerMtx(p, now);
        } else {
            MTXConcat(maskFace[p].fromHead, put, put);
            Hu3DModelObjMtxGet(mbPlayerModelIDGet(p), CharHeadObjNameTbl[c], now);
        }
        MTXConcat(now, put, maskMtx[p]);
    }
}

/* ---- The Blink ---- */

static void EyeMove(float open, float x, float y, int ticks)
{
    float open0 = eyeOpen, x0 = eyeX, y0 = eyeY;
    int i;

    ticks = mp6_quick_play_scale_ticks(ticks);
    for (i = 1; i <= ticks; i++) {
        float t = HappeningEase(i, ticks);

        eyeOpen = open0 + (open - open0) * t;
        eyeX = x0 + (x - x0) * t;
        eyeY = y0 + (y - y0) * t;
        HuPrcVSleep();
    }
}

static void LidMove(float from, float to, int ticks)
{
    int i;

    ticks = mp6_quick_play_scale_ticks(ticks);
    for (i = 1; i <= ticks; i++) {
        lidOpen = from + (to - from) * HappeningEase(i, ticks);
        HuPrcVSleep();
    }
}

/* Everyone ends up where someone else stood; FALSE when they all share a space. */
static BOOL PlacesSwap(void)
{
    s16 at[GW_PLAYER_MAX];
    int shift = 1 + (int)mbRandMod(GW_PLAYER_MAX - 1), k, p;
    BOOL changedF = FALSE;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        at[p] = GwPlayer[p].masuId;
    }
    for (k = 0; k < GW_PLAYER_MAX - 1 && !changedF; k++, shift = shift % (GW_PLAYER_MAX - 1) + 1) {
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            changedF |= at[p] != at[(p + shift) % GW_PLAYER_MAX];
        }
        if (changedF) {
            for (p = 0; p < GW_PLAYER_MAX; p++) {
                PlayerPlace(p, at[(p + shift) % GW_PLAYER_MAX]);
            }
            mbPlayerPosResetAll();
        }
    }
    return changedF;
}

void BlinkRun(int playerNo, s16 masuId)
{
    static HuVecF rot;
    int roll = Roll(), was = GwPlayer[playerNo].masuId;
    const char *what = "nothing";
    BOOL masksF;

    if (eyeMdl < 0) {
        OSReport("[HAPPENING] blink: no \"eye\" place\n");
        return;
    }
    mp6_event_post("board.blink", playerNo, "start");
    mbPlayerMotIdleSet(playerNo);
    mbStatusDispBackup();
    mbStatusDispSetAll(FALSE);
    eyeHeldF = TRUE;
    lidOpen = 1.0f;
    mbStarObjDispSetAll(FALSE); /* it may stand at the chapel door, before the eye */
    lidMdl = Hu3DHookFuncCreate(LidDraw);
    Hu3DModelCameraSet(lidMdl, HU3D_CAM1);
    Hu3DModelLayerSet(lidMdl, 7);

    PlayerFace(playerNo, 180.0f);
    rot.x = -12.0f;
    rot.y = rot.z = 0.0f;
    mbCameraMovePos(&eyePos, &rot, NULL, 1100.0f, -1.0f, (s16)mp6_quick_play_scale_ticks(50));
    mbCameraMoveWait();
    mbAudFXPlay(SE_RUMBLE);
    EyeMove(1.0f, 0.0f, 0.0f, 40);
    EyeMove(1.0f, -1.0f, 0.0f, 14);
    Wait(20);
    EyeMove(1.0f, 1.0f, 0.2f, 16);
    Wait(22);
    EyeMove(1.0f, 0.0f, -0.15f, 12); /* straight at the camera */
    Wait(36);
    LidMove(1.0f, 0.0f, 9);

    mbCameraPlayerViewSetFast(playerNo, MB_CAMERA_VIEW_WALK);
    if (roll < 50 && PlacesSwap()) {
        what = "places";
    } else if (roll >= 50 && roll < 75 && BoardStarMove() > 0) {
        what = "star";
    } else if (roll >= 75 && roll < 85) {
        what = "masks";
        maskTurn = GwSystem.turnNo + 1;
    }
    mbStarObjDispSetAll(TRUE);
    masksF = maskTurn == GwSystem.turnNo + 1; /* closer, to see them */
    mbCameraPlayerViewSetFast(playerNo, masksF ? MB_CAMERA_VIEW_ZOOMIN : MB_CAMERA_VIEW_WALK);
    mbPlayerRotYSet(playerNo, 0.0f);
    OSReport("[HAPPENING] blink: %s (roll %d), player %d on space %d -> %d\n", what, roll, playerNo, was,
        GwPlayer[playerNo].masuId);
    mp6_event_post("board.blink", playerNo, what);
    eyeHeldF = FALSE;
    Wait(50);
    LidMove(0.0f, 1.0f, 14);
    Hu3DModelKill(lidMdl);
    lidMdl = -1;
    Wait(50);
    if (masksF) {
        Wait(40);
        mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
        mbCameraMoveWait();
    }
    mbStatusDispRestore();
    mp6_event_post("board.blink", playerNo, "done");
}

/* ---- One More Pull ---- */

#define PULL_MAX 6
static const s8 pullCoins[PULL_MAX] = { 3, 4, 5, 6, 7, 8 };
static const s8 pullRisk[PULL_MAX] = { 0, 15, 25, 35, 45, 55 }; /* in 100: it pulls back */

static void Heave(int p, const HuVecF *at, const HuVecF *hole, float power)
{
    int ticks = mp6_quick_play_scale_ticks(54), i;
    float dx = at->x - hole->x, dz = at->z - hole->z, len = hypotf(dx, dz) + 0.01f;

    mbCameraShakeSet(ticks, power);
    mbAudFXPlay(SE_RUMBLE);
    for (i = 1; i <= ticks; i++) {
        /* leaning back and being drawn forward again, three times */
        float back = 26.0f * sinf((float)i / (float)ticks * VILLAGE_PI * 6.0f);

        mbPlayerPosSet(p, at->x + dx / len * back, at->y, at->z + dz / len * back);
        HuPrcVSleep();
    }
    mbPlayerPosSetV(p, at);
}

/* The line wins: across the ice, in, and up again without the catch. */
static void Dragged(int p, const HuVecF *at, const HuVecF *hole)
{
    int ticks = mp6_quick_play_scale_ticks(34), i;

    mbPlayerMotionShiftSet(p, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(SE_HOP);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks;

        t *= t;
        mbPlayerPosSet(p, at->x + (hole->x - at->x) * t, at->y + (hole->y - at->y) * t, at->z + (hole->z - at->z) * t);
        HuPrcVSleep();
    }
    mbCameraShakeSet(16, 40.0f);
    mbAudFXPlay(SE_RUMBLE);
    for (i = 1; i <= ticks / 2; i++) {
        mbPlayerPosSet(p, hole->x, hole->y - 400.0f * (float)i / (float)(ticks / 2), hole->z);
        HuPrcVSleep();
    }
    mbPlayerDispSet(p, FALSE);
    Wait(40);
    mbWipeFadeOut();
    mbPlayerPosSetV(p, at);
    mbPlayerDispSet(p, TRUE);
    mbPlayerMotIdleSet(p);
    mbWipeFadeIn();
}

/* CPUs stop at 7 to 18 coins, a different point each time. */
static BOOL ComPullsAgain(int haul)
{
    return haul < 7 || (haul < 18 && mbRandMod(100) < 45);
}

void PullRun(int playerNo, s16 masuId)
{
    static HuVecF at, hole;
    static char text[100];
    int haul = 0, n;

    if (!HappeningPlace("hole", &hole)) {
        OSReport("[HAPPENING] pull: no \"hole\" place\n");
        return;
    }
    mp6_event_post("board.pull", playerNo, "start");
    mbCameraMoveWait();
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerPosGet(playerNo, &at);
    mbPlayerMotIdleSet(playerNo);
    PlayerFace(playerNo, Facing(&at, &hole));
    for (n = 0; n < PULL_MAX; n++) {
        Heave(playerNo, &at, &hole, 6.0f + 5.0f * (float)n);
        if (n > 0 && Roll() < pullRisk[n]) {
            OSReport("[HAPPENING] pull: player %d goes under on pull %d with %d coins\n", playerNo, n + 1, haul);
            haul = 0;
            mp6_event_post("board.pull", playerNo, "under");
            Dragged(playerNo, &at, &hole);
            break;
        }
        haul += pullCoins[n];
        mbAudFXPlay(SE_HOP);
        mp6_event_post("board.pull", haul, "coins");
        if (n == PULL_MAX - 1) {
            break;
        }
        sprintf(text, "%d coins on the line...\n{One more pull\n|That'll do", haul);
        mbWinCreateChoice(2, Mes(text), -1, 0);
        if (GwPlayer[playerNo].comF) {
            mbComChoiceListDownSet(ComPullsAgain(haul) ? 0 : 1);
        }
        mbWinTopWait();
        if (mbWinTopChoiceGet() != 0) {
            break;
        }
    }
    PlayerFace(playerNo, 0.0f);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    if (haul > 0) {
        OSReport("[HAPPENING] pull: player %d keeps %d coins\n", playerNo, haul);
        mbCoinAddExec(playerNo, haul);
    }
    mp6_event_post("board.pull", haul, "done");
}

/* ---- The Extra Player ---- */

#define EXTRA_COINS 3
#define EXTRA_DICE 16 /* the plain ten-sided one MP6's Donkey Kong throws */

static MBMODELID extraMdl = -1;
static s16 extraMasu;   /* where he stands, 0 = nobody is waiting */
static int extraTurnNo; /* the round he belongs to */

static BOOL ExtraTurn(void);

static void ExtraPosGet(HuVecF *pos)
{
    mbMasuPosGet(extraMasu, pos); /* beside the space, out of the players' way */
    pos->x += 120.0f;
    pos->z -= 40.0f;
}

static void ExtraStand(void)
{
    HuVecF pos;

    extraMdl = ShyCreate(FALSE);
    ExtraPosGet(&pos);
    mbObjPosSetV(extraMdl, &pos);
    mbPlayerEndTurnHookSet(GW_PLAYER_MAX - 1, ExtraTurn);
}

void VillageCreate(void)
{
    eyeMdl = lidMdl = maskMdl = -1;
    eyeHeldF = FALSE;
    eyeOpen = 0.0f;
    extraMdl = -1;
    if (mbSaveNewF) {
        maskTurn = 0;
        memset(maskFace, 0, sizeof(maskFace)); /* costumes may have changed */
    }
    if (HappeningPlace("eye", &eyePos)) {
        eyeMdl = Hu3DHookFuncCreate(EyeDraw);
        Hu3DModelCameraSet(eyeMdl, HU3D_CAM1);
        Hu3DModelPosSet(eyeMdl, eyePos.x, eyePos.y, eyePos.z);
        omAddObjEx(mbObjMan, 0x100, 0, 0, -1, EyeExec);
        maskMdl = Hu3DHookFuncCreate(MaskDraw);
        Hu3DModelCameraSet(maskMdl, HU3D_CAM1);
        Hu3DModelLayerSet(maskMdl, 4);
        omAddObjEx(mbObjMan, 0x100, 0, 0, -1, MaskExec);
    }
    if (extraMasu != 0 && !mbSaveNewF && extraTurnNo == GwSystem.turnNo) {
        ExtraStand(); /* the board was away for a duel */
    } else {
        extraMasu = 0;
    }
}

void ExtraRun(int playerNo, s16 masuId)
{
    HuVecF pos, at;
    BOOL newF = extraMasu == 0;

    mp6_event_post("board.extra", playerNo, "start");
    mbPlayerMotIdleSet(playerNo);
    if (newF) {
        extraMasu = masuId;
        extraTurnNo = GwSystem.turnNo;
        ExtraStand();
    }
    ExtraPosGet(&pos);
    mbMasuPosGet(masuId, &at);
    if (newF) {
        mbObjPosSet(extraMdl, pos.x, pos.y - SHY_SINK, pos.z);
        Wait(20);
        mbAudFXPlay(SE_HOP);
        ShyRise(&extraMdl, &pos, 1, TRUE);
    }
    PlayerFace(playerNo, Facing(&at, &pos));
    Wait(15);
    mbObjMotionShiftSet(extraMdl, SHY_MOT3, 0.0f, 6.0f, HU3D_MOTATTR_NONE); /* here! */
    Wait(60);
    mbObjMotionShiftSet(extraMdl, SHY_IDLE, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    PlayerFace(playerNo, 0.0f);
    mp6_event_post("board.extra", playerNo, "waiting");
}

static u16 ExtraDiceBtn(int playerNo)
{
    return PAD_BUTTON_A;
}

static void ExtraDiceHit(int playerNo)
{
    HuVecF pos;
    int i;

    mbObjPosGet(extraMdl, &pos);
    for (i = 1; i <= 24; i++) {
        mbObjPosSet(extraMdl, pos.x, pos.y + 80.0f * sinf((float)i / 24.0f * VILLAGE_PI), pos.z);
        if (i == 11) {
            mbDiceObjHit(-1);
        }
        HuPrcVSleep();
    }
    mbObjPosSetV(extraMdl, &pos);
}

/* Any road on, but not straight back. */
static s16 ExtraNext(s16 id, s16 from)
{
    s16 link[MASU_LINK_MAX], pick[MASU_LINK_MAX];
    int num = mbMasuLinkTblGet(id, link), n = 0, i;

    for (i = 0; i < num; i++) {
        if (link[i] > 0 && link[i] != from && !(mbMasuAttrGet(link[i]) & MASU_FLAG_SHOP_STAND)) {
            pick[n++] = link[i];
        }
    }
    return n > 0 ? pick[mbRandMod(n)] : num > 0 ? link[0] : 0;
}

static void ExtraWalkTo(const HuVecF *to, OMOBJ *num)
{
    HuVecF from, pos;
    float rot = mbObjRotYGet(extraMdl), want, turn;
    int ticks, i;

    mbObjPosGet(extraMdl, &from);
    want = Facing(&from, to);
    turn = fmodf(want - rot + 540.0f, 360.0f) - 180.0f;
    ticks = mp6_quick_play_scale_ticks((int)(sqrtf((to->x - from.x) * (to->x - from.x) +
        (to->z - from.z) * (to->z - from.z)) / 10.0f) + 1);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks, u = t * 3.0f > 1.0f ? 1.0f : t * 3.0f;

        pos.x = from.x + (to->x - from.x) * t;
        pos.y = from.y + (to->y - from.y) * t;
        pos.z = from.z + (to->z - from.z) * t;
        mbObjPosSetV(extraMdl, &pos);
        mbObjRotYSet(extraMdl, rot + turn * u);
        if (num != NULL) {
            mbDiceSNpcNumPosSet(num, &pos);
        }
        HuPrcVSleep();
    }
}

static void ExtraTake(void)
{
    int p;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int coins = mbPlayerCoinGet(p);

        if (GwPlayer[p].masuId == extraMasu && coins > 0) {
            coins = coins < EXTRA_COINS ? coins : EXTRA_COINS;
            OSReport("[HAPPENING] extra: takes %d coins from player %d on space %d\n", coins, p, extraMasu);
            mp6_event_post("board.extra", p, "takes");
            mbObjMotionShiftSet(extraMdl, SHY_IDLE, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            mbCoinAddExec(p, -coins);
            mbObjMotionShiftSet(extraMdl, SHY_WALK, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        }
    }
}

/* mbPlayerEndTurnHookSet, after the round's last player: his turn, as MP6 plays Donkey Kong's. */
static BOOL ExtraTurn(void)
{
    static HuVecF pos, dice;
    int value[3] = { 0, -1, -1 };
    s16 from = 0;
    OMOBJ *num;
    int left;

    if (extraMasu == 0 || extraMdl < 0) {
        return TRUE;
    }
    mp6_event_post("board.extra", extraMasu, "turn");
    mbWipeSpecialFadeInCreate(5, 1);
    mbCameraFocusObjSet(extraMdl);
    mbCameraOffsetSet(0.0f, 100.0f, 0.0f);
    mbCameraZoomSet(mbCameraPlayerViewZoomGet(MB_CAMERA_VIEW_ZOOMIN));
    mbCameraMoveOnSet(FALSE);
    mbWipeSpecialFadeOutCreate(5, 42);
    mbCameraMoveOnSet(TRUE);
    mbWinCreate(2, Mes("Go, ???!#"), -1);
    mbWinTopWait();

    left = 1 + (getenv(ROLL_TEST) != NULL ? Roll() : (int)mbRandMod(10));
    value[0] = (left - 1) % 10;
    mbObjPosGet(extraMdl, &pos);
    dice = pos;
    dice.y += 40.0f;
    mbDiceProcExec(-1, EXTRA_DICE, NULL, value, FALSE, FALSE, &dice, 1);
    mbDicePadBtnHookSet(-1, ExtraDiceBtn);
    mbDiceMotHookSet(-1, ExtraDiceHit);
    while (!mbDiceKillCheck(-1)) {
        HuPrcVSleep();
    }
    num = mbDiceSNpcNumCreate(-1, &pos);
    OSReport("[HAPPENING] extra: rolls %d on space %d\n", left, extraMasu);
    mp6_event_post("board.extra", left, "rolled");
    mbCameraZoomSet(mbCameraPlayerViewZoomGet(MB_CAMERA_VIEW_WALK));
    mbObjMotionShiftSet(extraMdl, SHY_WALK, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    while (left > 0) {
        s16 next = ExtraNext(extraMasu, from);

        if (next <= 0) {
            break;
        }
        mbev_PlayerColCircleAdd(-1, next, FALSE, 175.0f); /* they step aside */
        mbMasuPosGet(next, &pos);
        ExtraWalkTo(&pos, num);
        from = extraMasu;
        extraMasu = next;
        if (mbMasuDispCheck(next) && mbMasuTypeGet(next) != 7) {
            left--;
            if (num != NULL && left > 0) {
                mbDiceSNpcNumSet(num, (u8)left);
            } else if (num != NULL) {
                mbDiceSNpcNumKill(num);
                num = NULL;
            }
        }
        ExtraTake();
    }
    if (num != NULL) {
        mbDiceSNpcNumKill(num);
    }
    OSReport("[HAPPENING] extra: stops on space %d\n", extraMasu);
    mbObjMotionShiftSet(extraMdl, SHY_IDLE, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    Wait(50);
    mbObjPosGet(extraMdl, &pos);
    ShyRise(&extraMdl, &pos, 1, FALSE);
    mbObjKill(extraMdl);
    extraMdl = -1;
    extraMasu = 0;
    mbPlayerPosResetAll();
    Wait(30);
    mbCameraFocusPlayerSet(GwSystem.turnPlayerNo);
    mp6_event_post("board.extra", 0, "done");
    return TRUE;
}

/* ---- Guest of Honor ---- */

#define CHOIR 4
#define GUEST_COINS 10
#define GUEST_UP 105.0f /* carried over their heads */

static MBMODELID choirMdl[CHOIR];

static void ChoirAround(const HuVecF *mid, HuVecF *at)
{
    static const float ofs[CHOIR][2] = { { -75.0f, -45.0f }, { 75.0f, -45.0f }, { -75.0f, 60.0f }, { 75.0f, 60.0f } };
    int k;

    for (k = 0; k < CHOIR; k++) {
        at[k] = *mid;
        at[k].x += ofs[k][0];
        at[k].z += ofs[k][1];
    }
}

/* The procession: the villagers walk, the guest lies back over them. */
static void Carry(int guest, const HuVecF *from, const HuVecF *to, int ticks)
{
    static HuVecF at[CHOIR];
    HuVecF mid;
    float face = Facing(from, to);
    int i, k;

    ticks = mp6_quick_play_scale_ticks(ticks);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks, bob = 9.0f * fabsf(sinf((float)i * 0.16f));

        mid.x = from->x + (to->x - from->x) * t;
        mid.y = from->y + (to->y - from->y) * t;
        mid.z = from->z + (to->z - from->z) * t;
        ChoirAround(&mid, at);
        for (k = 0; k < CHOIR; k++) {
            mbObjPosSetV(choirMdl[k], &at[k]);
            mbObjRotYSet(choirMdl[k], face);
        }
        mbPlayerPosSet(guest, mid.x, mid.y + GUEST_UP + bob, mid.z);
        HuPrcVSleep();
    }
}

/* The space by the altar where the guest is left: the nearest blue or red one. */
static s16 AltarSpace(const HuVecF *altar)
{
    int num = mbMasuRawNumGet(), i;
    float best = 1.0e9f;
    s16 id = 0;

    for (i = 1; i <= num; i++) {
        int type = mbMasuTypeGet((s16)i);
        HuVecF pos;
        float d;

        if (type != 1 && type != 2 && !(type == 3 && getenv("MP6_MOD_TEST_HAPPENING") != NULL)) {
            continue;
        }
        mbMasuPosGet((s16)i, &pos);
        d = hypotf(pos.x - altar->x, pos.z - altar->z);
        if (d < best) {
            best = d;
            id = (s16)i;
        }
    }
    return id;
}

static int GuestChoose(int playerNo)
{
    int other[GW_PLAYER_MAX], n = 0, p, choice;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (p != playerNo) {
            other[n++] = p;
        }
    }
    do { /* B does not get out of it */
        /* bytes 1F 01-03: the inserted names */
        mbWinCreateChoice(2, Mes("Tonight's guest of honor?\n{\x1f\x01\n|\x1f\x02\n|\x1f\x03"), -1, 0);
        for (p = 0; p < n; p++) {
            mbWinTopInsertMesSet(mbPlayerNameMesGet(other[p]), p);
        }
        if (GwPlayer[playerNo].comF) {
            mbComChoiceListDownSet((s32)mbRandMod(n));
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
    } while (choice < 0 || choice >= n);
    return other[choice];
}

void GuestRun(int playerNo, s16 masuId)
{
    static HuVecF altar, from, to, at[CHOIR], start;
    int guest, roll, coins, k;
    s16 space;
    const char *what;

    if (!HappeningPlace("altar", &altar) || (space = AltarSpace(&altar)) == 0) {
        OSReport("[HAPPENING] guest: no \"altar\" place\n");
        return;
    }
    mp6_event_post("board.guest", playerNo, "start");
    mbPlayerMotIdleSet(playerNo);
    mbCameraMoveWait();
    guest = GuestChoose(playerNo);
    mp6_event_post("board.guest", guest, "named");

    /* The villagers come up round the guest, lift them and set off. */
    mbCameraPlayerViewSet(guest, MB_CAMERA_VIEW_ZOOMIN);
    mbCameraMoveWait();
    mbPlayerColSnapPlayerSet(guest, FALSE);
    mbPlayerPosGet(guest, &from);
    ChoirAround(&from, at);
    for (k = 0; k < CHOIR; k++) {
        choirMdl[k] = ShyCreate(TRUE);
        mbObjPosSet(choirMdl[k], at[k].x, at[k].y - SHY_SINK, at[k].z);
        mbObjRotYSet(choirMdl[k], Facing(&at[k], &from));
    }
    mbAudFXPlay(SE_HOP);
    ShyRise(choirMdl, at, CHOIR, TRUE);
    Wait(25);
    mbPlayerMotionShiftSet(guest, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    for (k = 1; k <= 14; k++) {
        mbPlayerPosSet(guest, from.x, from.y + GUEST_UP * HappeningEase(k, 14), from.z);
        HuPrcVSleep();
    }
    mbPlayerMotIdleSet(guest);
    for (k = 0; k < CHOIR; k++) {
        mbObjMotionShiftSet(choirMdl[k], SHY_WALK, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
    to = from;
    k = altar.x > from.x ? 1 : -1;
    to.x += 330.0f * (float)k;
    Carry(guest, &from, &to, 75);
    mbWipeFadeOut();

    /* Up to the altar, and there they wait. The Star would hide them. */
    mbStarObjDispSetAll(FALSE);
    start = altar;
    start.z += 420.0f;
    mbMasuPosGet(space, &to);
    start.y = to.y;
    to = altar;
    to.y = start.y;
    to.z += 230.0f; /* the foot of the steps */
    Carry(guest, &start, &start, 1);
    mbCameraPlayerViewSetFast(guest, MB_CAMERA_VIEW_WALK);
    mbWipeFadeIn();
    Carry(guest, &start, &to, 80);
    for (k = 0; k < CHOIR; k++) {
        mbObjMotionShiftSet(choirMdl[k], SHY_IDLE, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mbAudFXPlay(SE_HOP);
    for (k = 1; k <= 24; k++) { /* a throw onto the stone */
        float t = (float)k / 24.0f;

        mbPlayerPosSet(guest, to.x + (altar.x - to.x) * t,
            to.y + GUEST_UP + (altar.y - to.y - GUEST_UP) * t + 160.0f * sinf(t * VILLAGE_PI), to.z + (altar.z - to.z) * t);
        HuPrcVSleep();
    }
    mbPlayerRotYSet(guest, 0.0f);
    mp6_event_post("board.guest", guest, "altar");
    Wait(110); /* the same long pause whatever comes */

    roll = Roll();
    coins = mbPlayerCoinGet(guest) < GUEST_COINS ? mbPlayerCoinGet(guest) : GUEST_COINS;
    if (roll < 20 && GwSystem.turnNo < GwSystem.turnMax) {
        what = "orb";
        Mp4OrbGive(guest, mbCapMasuNextGet(guest));
    } else if (roll < 70) {
        what = "coins";
        mbCoinAddExec(guest, GUEST_COINS);
    } else if (roll < 85 || coins == 0) {
        what = "nothing";
        Wait(70);
    } else {
        what = "taken";
        mbCameraShakeSet(20, 30.0f);
        mbCoinAddExec(guest, -coins);
    }
    OSReport("[HAPPENING] guest: player %d names player %d: %s (roll %d), left on space %d\n", playerNo, guest, what,
        roll, space);
    mp6_event_post("board.guest", guest, what);
    ChoirAround(&to, at);
    ShyRise(choirMdl, at, CHOIR, FALSE);
    mbWipeFadeOut();
    for (k = 0; k < CHOIR; k++) {
        mbObjKill(choirMdl[k]);
    }
    mbStarObjDispSetAll(TRUE);
    PlayerPlace(guest, space);
    mbPlayerMotIdleSet(guest);
    mbPlayerColSnapPlayerSet(guest, TRUE);
    mbPlayerPosResetAll();
    mbCameraPlayerViewSetFast(playerNo, MB_CAMERA_VIEW_ZOOMIN);
    mbWipeFadeIn();
    mp6_event_post("board.guest", guest, "done");
}
