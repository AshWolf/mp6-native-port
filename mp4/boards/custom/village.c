/* Chrismouth's happenings (happenings.h names them).
 *
 *   blink  The eye in the chapel window looks round, then at you. It blinks, and with it the screen.
 *          When it opens again something is different: the players have changed places, the Star is
 *          somewhere else, everyone wears a Shy Guy's mask until the end of the next turn, or nothing
 *          you can find.
 *   pull   Something is on the line at the fishing hole. Every pull brings more coins up onto the ice, and
 *          the shape under it nearer; stop and keep them, or pull once too often and go under with the catch.
 *   extra  A Shy Guy in a paper crown pops up beside you. After the round's last turn he takes one of his
 *          own: he rolls, walks, takes 3 coins from everyone he passes, and is gone.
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
#include "game/board/coin.h"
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
#include "game/sprite.h"
#include "mp4_data.h"
#include "mp6_events.h"
#include "msm_se.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../src/mp4/mp4_board.h"
#include "banner.h"
#include "happenings.h"
#include "stages.h"
#include "village.h"

#define VILLAGE_PI 3.14159265f
#define DIR_W03 119                  /* MP4's w03.bin: Shy Guy's Jungle Jam */
#define MASU_FLAG_SHOP_STAND 0x0020  /* MP6's shop path link */
#define SE_RUMBLE 1053               /* stand-in sounds, all of them */
#define SE_HOP MSM_SE_BRD00_40
#define SE_COIN MSM_SE_CMN_08
#define SE_BANNER_ON 1011            /* the players' own banners use these two */
#define SE_BANNER_OFF 1012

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

/* Things in the world belong to camera 0. Camera 1 draws over its finished picture, whatever is in front. */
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

#define PULL_HEAP 33 /* every coin there is */
#define PULL_ARMS 7
#define PULL_ARM_STEPS 10
#define PULL_RINGS 4
/* Where the player and the coins go, from the hole's middle. */
#define PULL_STAND_X 128.0f
#define PULL_STAND_Z 62.0f
#define PULL_HEAP_X 26.0f
#define PULL_HEAP_Z 150.0f

static s16 pullMdl = -1;
static HuVecF pullHole;
static int pullWho;           /* the player at the line */
static BOOL pullLineF;
static float pullTaut;        /* 0 slack .. 1 */
static float pullAngle, pullFar, pullSize, pullDark; /* the shape under the ice */
static float pullTime;
static float pullRing[PULL_RINGS]; /* age, 0..1; 1 is gone */
static s16 pullCoin[PULL_HEAP];
static int pullCoinNum;

static void Vtx(float x, float y, float z, int r, int g, int b, float a)
{
    GXPosition3f32(x, y, z);
    GXColor4u8((u8)r, (u8)g, (u8)b, (u8)(a < 0.0f ? 0.0f : a > 1.0f ? 255.0f : a * 255.0f));
}

/* Something long with arms, seen through the ice: dark in the middle, no edge to speak of. */
static void ShapeDraw(void)
{
    float y = pullHole.y + 5.0f, x = pullHole.x + cosf(pullAngle) * pullFar, z = pullHole.z + sinf(pullAngle) * pullFar;
    float hx = -sinf(pullAngle), hz = cosf(pullAngle); /* the way it swims, round the hole */
    float a = pullDark;
    int k, i, side;

    if (a <= 0.01f) {
        return;
    }
    for (k = 0; k < PULL_ARMS; k++) {
        float fan = ((float)k / (PULL_ARMS - 1) - 0.5f) * 2.0f;

        for (side = -1; side <= 1; side += 2) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (PULL_ARM_STEPS + 1) * 2);
            for (i = 0; i <= PULL_ARM_STEPS; i++) {
                float t = (float)i / PULL_ARM_STEPS, back = pullSize * (0.1f + 2.35f * t * (1.0f - 0.25f * fabsf(fan)));
                float out = pullSize * (0.34f * fan + 0.7f * fan * t +
                    0.26f * t * sinf(pullTime * 0.07f - t * 5.0f + (float)k * 1.9f));
                float half = pullSize * 0.19f * (1.0f - 0.9f * t) * (float)side;

                Vtx(x - hx * back + hz * out, y, z - hz * back - hx * out, 6, 8, 34, i == 0 ? 0.0f : a * (1.0f - 0.35f * t));
                Vtx(x - hx * back + hz * (out + half), y, z - hz * back - hx * (out + half), 6, 8, 34, 0.0f);
            }
            GXEnd();
        }
    }
    for (k = 0; k < 2; k++) { /* the body, solid and then fading out */
        float in = k == 0 ? 0.0f : 0.62f, out = k == 0 ? 0.62f : 1.0f;

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (EYE_STEPS + 1) * 2);
        for (i = 0; i <= EYE_STEPS; i++) {
            float b = 2.0f * VILLAGE_PI * (float)i / EYE_STEPS, u = cosf(b) * pullSize * 1.05f, v = sinf(b) * pullSize * 0.68f;

            Vtx(x + (hx * u + hz * v) * in, y, z + (hz * u - hx * v) * in, 6, 8, 34, a);
            Vtx(x + (hx * u + hz * v) * out, y, z + (hz * u - hx * v) * out, 6, 8, 34, k == 0 ? a : 0.0f);
        }
        GXEnd();
    }
}

static void RingsDraw(void)
{
    int k, i;

    for (k = 0; k < PULL_RINGS; k++) {
        float r = 34.0f + 96.0f * pullRing[k], w = 9.0f * (1.0f - pullRing[k]) + 2.0f;

        if (pullRing[k] >= 1.0f) {
            continue;
        }
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (EYE_STEPS + 1) * 2);
        for (i = 0; i <= EYE_STEPS; i++) {
            float b = 2.0f * VILLAGE_PI * (float)i / EYE_STEPS;

            Vtx(pullHole.x + cosf(b) * r, pullHole.y + 7.0f, pullHole.z + sinf(b) * r, 235, 246, 255, 0.85f * (1.0f - pullRing[k]));
            Vtx(pullHole.x + cosf(b) * (r + w), pullHole.y + 7.0f, pullHole.z + sinf(b) * (r + w), 235, 246, 255, 0.0f);
        }
        GXEnd();
    }
}

/* From the player's hands into the hole; two crossed ribbons, light and dark by turns like rope. */
static void LineDraw(void)
{
    enum { STEPS = 14 };
    static HuVecF at[STEPS + 1];
    HuVecF from;
    float rot = mbPlayerRotYGet(pullWho) * VILLAGE_PI / 180.0f;
    int i, k;

    mbPlayerPosGet(pullWho, &from);
    from.x += sinf(rot) * 30.0f;
    from.y += 58.0f;
    from.z += cosf(rot) * 30.0f;
    for (i = 0; i <= STEPS; i++) {
        float t = (float)i / STEPS, sag = (1.0f - pullTaut) * 34.0f * sinf(t * VILLAGE_PI);

        at[i].x = from.x + (pullHole.x - from.x) * t;
        at[i].y = from.y + (pullHole.y - 6.0f - from.y) * t - sag + pullTaut * 2.5f * sinf(pullTime * 1.7f + t * 9.0f) * sinf(t * VILLAGE_PI);
        at[i].z = from.z + (pullHole.z - from.z) * t;
        at[i].y = at[i].y < pullHole.y - 6.0f ? pullHole.y - 6.0f : at[i].y;
    }
    for (k = 0; k < 2; k++) {
        float dy = k == 0 ? 4.5f : 0.0f, dz = k == 0 ? 0.0f : 4.5f;

        for (i = 0; i < STEPS; i++) {
            int c = i % 2 ? 40 : 0;

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
            Vtx(at[i].x, at[i].y + dy, at[i].z + dz, 214 - c, 176 - c, 112 - c, 1.0f);
            Vtx(at[i].x, at[i].y - dy, at[i].z - dz, 150 - c, 112 - c, 62 - c, 1.0f);
            Vtx(at[i + 1].x, at[i + 1].y + dy, at[i + 1].z + dz, 214 - c, 176 - c, 112 - c, 1.0f);
            Vtx(at[i + 1].x, at[i + 1].y - dy, at[i + 1].z - dz, 150 - c, 112 - c, 62 - c, 1.0f);
            GXEnd();
        }
    }
}

static void PullDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    if (shadowModelDrawF) {
        return;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    DrawSetup();
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    ShapeDraw();
    RingsDraw();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    if (pullLineF) {
        LineDraw();
    }
}

/* One tick of everything that moves by itself. */
static void PullTick(void)
{
    int k;

    pullTime += 1.0f;
    pullAngle += 1.7f / (pullFar + 90.0f) * 2.2f;
    for (k = 0; k < PULL_RINGS; k++) {
        pullRing[k] = pullRing[k] >= 1.0f ? 1.0f : pullRing[k] + 0.024f;
    }
    HuPrcVSleep();
}

static void PullWait(int ticks)
{
    int i;

    ticks = mp6_quick_play_scale_ticks(ticks);
    for (i = 0; i < ticks; i++) {
        PullTick();
    }
}

static void PullRing(void)
{
    int k, old = 0;

    for (k = 1; k < PULL_RINGS; k++) {
        old = pullRing[k] > pullRing[old] ? k : old;
    }
    pullRing[old] = 0.0f;
}

/* Where the nth coin of the heap lies: rounds of 15, 10, 6 and 2. */
static void HeapSpot(int n, HuVecF *pos)
{
    static const int num[4] = { 15, 10, 6, 2 };
    static const float wide[4] = { 60.0f, 41.0f, 23.0f, 7.0f };
    int row = 0;
    float a, r;

    while (row < 3 && n >= num[row]) {
        n -= num[row++];
    }
    a = 2.4f * (float)n + (float)row;
    r = wide[row] * (row == 0 && n % 3 == 0 ? 0.45f : 1.0f);
    pos->x = pullHole.x + PULL_HEAP_X + cosf(a) * r;
    pos->y = pullHole.y + 9.0f + 11.0f * (float)row;
    pos->z = pullHole.z + PULL_HEAP_Z + sinf(a) * r * 0.8f;
}

/* Coins from..to-1 on their way, one after the other: 0 up out of the hole, 1 to the player, 2 back in. */
static void CoinsFly(int from, int to, int way)
{
    static HuVecF heap, who;
    int each = way == 0 ? 4 : 2, ticks = way == 0 ? 30 : 20, i, k;

    for (i = 0; i <= (to - from - 1) * each + ticks; i++) {
        mbPlayerPosGet(pullWho, &who);
        who.y += 60.0f;
        for (k = from; k < to; k++) {
            float t = (float)(i - (k - from) * each) / (float)ticks, up;
            const HuVecF *a = way == 0 ? &pullHole : &heap, *b = way == 0 ? &heap : way == 1 ? &who : &pullHole;

            if (t < 0.0f || t > 1.0f || pullCoin[k] < 0) {
                continue;
            }
            HeapSpot(k, &heap);
            up = (way == 0 ? 190.0f : way == 1 ? 70.0f : 14.0f) * sinf(t * VILLAGE_PI);
            mbCoinObjDispSet(pullCoin[k], TRUE);
            mbCoinObjPosSet(pullCoin[k], a->x + (b->x - a->x) * t, a->y + (b->y - a->y) * t + up, a->z + (b->z - a->z) * t);
            if (way == 0) { /* it ends up lying flat, more or less */
                mbCoinObjRotSet(pullCoin[k], t * 810.0f + (float)(k * 7 % 5 - 2) * 5.0f, (float)(k * 47 % 360), 0.0f);
                if (t == 1.0f) {
                    mbAudFXPlay(SE_COIN);
                }
            } else if (t == 1.0f) {
                mbCoinObjKill(pullCoin[k]);
                pullCoin[k] = -1;
            }
        }
        PullTick();
    }
}

static void PullOpen(int playerNo, const HuVecF *hole)
{
    int k;

    pullHole = *hole;
    pullWho = playerNo;
    pullLineF = FALSE;
    pullTaut = pullDark = pullTime = 0.0f;
    pullAngle = 2.6f;
    pullFar = 520.0f;
    pullSize = 60.0f;
    pullCoinNum = 0;
    for (k = 0; k < PULL_RINGS; k++) {
        pullRing[k] = 1.0f;
    }
    for (k = 0; k < PULL_HEAP; k++) {
        pullCoin[k] = -1;
    }
    pullMdl = Hu3DHookFuncCreate(PullDraw);
    Hu3DModelCameraSet(pullMdl, HU3D_CAM0);
    Hu3DModelLayerSet(pullMdl, 1);
}

static void PullClose(void)
{
    int k;

    for (k = 0; k < PULL_HEAP; k++) {
        if (pullCoin[k] >= 0) {
            mbCoinObjKill(pullCoin[k]);
            pullCoin[k] = -1;
        }
    }
    Hu3DModelKill(pullMdl);
    pullMdl = -1;
}

/* A jump from one place to another. */
static void PlayerHop(int p, const HuVecF *from, const HuVecF *to, float high)
{
    int ticks = mp6_quick_play_scale_ticks(26 + (int)(hypotf(to->x - from->x, to->z - from->z) * 0.03f)), i;

    PlayerFace(p, Facing(from, to));
    mbPlayerMotionShiftSet(p, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(SE_HOP);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks;

        mbPlayerPosSet(p, from->x + (to->x - from->x) * t, from->y + (to->y - from->y) * t + high * sinf(t * VILLAGE_PI),
            from->z + (to->z - from->z) * t);
        PullTick();
    }
    mbPlayerMotIdleSet(p);
}

/* The nth pull. The shape comes nearer each time, and there is more of it than there was. */
static void Heave(int p, const HuVecF *at, int n)
{
    int ticks = mp6_quick_play_scale_ticks(54), i;
    float dx = at->x - pullHole.x, dz = at->z - pullHole.z, len = hypotf(dx, dz) + 0.01f;
    float far = pullFar, size = pullSize, dark = pullDark;
    float toFar = 430.0f - 62.0f * (float)n, toSize = 52.0f + 17.0f * (float)n, toDark = 0.34f + 0.1f * (float)n;

    mbCameraShakeSet(ticks, 6.0f + 5.0f * (float)n);
    mbAudFXPlay(SE_RUMBLE);
    for (i = 1; i <= ticks; i++) {
        /* leaning back and being drawn forward again, three times */
        float t = (float)i / (float)ticks, swing = sinf(t * VILLAGE_PI * 6.0f), back = 26.0f * swing, e = HappeningEase(i, ticks);

        pullTaut = t < 0.12f ? t / 0.12f : 1.0f;
        pullFar = far + (toFar - far) * e;
        pullSize = size + (toSize - size) * e;
        pullDark = dark + (toDark - dark) * e;
        if (i % (ticks / 3) == ticks / 12) {
            PullRing();
        }
        mbPlayerPosSet(p, at->x + dx / len * back, at->y, at->z + dz / len * back);
        PullTick();
    }
    mbPlayerPosSetV(p, at);
}

/* The line wins: across the ice, in, and up again without the catch. */
static void Dragged(int p, const HuVecF *at, const HuVecF *home)
{
    int ticks = mp6_quick_play_scale_ticks(34), i;
    float far = pullFar, size = pullSize, dark = pullDark;

    mbPlayerMotionShiftSet(p, 4, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    mbAudFXPlay(SE_HOP);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks;

        t *= t;
        pullFar = far * (1.0f - t);
        pullSize = size + (190.0f - size) * t;
        pullDark = dark + (0.92f - dark) * t;
        mbPlayerPosSet(p, at->x + (pullHole.x - at->x) * t, at->y + (pullHole.y - at->y) * t, at->z + (pullHole.z - at->z) * t);
        PullTick();
    }
    mbCameraShakeSet(16, 40.0f);
    mbAudFXPlay(SE_RUMBLE);
    PullRing();
    pullLineF = FALSE;
    for (i = 1; i <= ticks / 2; i++) {
        mbPlayerPosSet(p, pullHole.x, pullHole.y - 400.0f * (float)i / (float)(ticks / 2), pullHole.z);
        if (i == ticks / 4) {
            PullRing();
        }
        PullTick();
    }
    mbPlayerDispSet(p, FALSE);
    CoinsFly(0, pullCoinNum, 2);
    for (i = 1; i <= 50; i++) { /* and away with it */
        pullFar = 9.0f * (float)i;
        pullDark = 0.92f * (1.0f - (float)i / 50.0f);
        PullTick();
    }
    mbWipeFadeOut();
    PullClose();
    mbPlayerPosSetV(p, home);
    mbPlayerDispSet(p, TRUE);
    mbPlayerMotIdleSet(p);
    mbPlayerRotYSet(p, 0.0f);
    mbCameraPlayerViewSetFast(p, MB_CAMERA_VIEW_WALK);
    mbWipeFadeIn();
}

/* CPUs stop at 7 to 18 coins, a different point each time; with a fixed test roll they never do. */
static BOOL ComPullsAgain(int haul)
{
    return getenv(ROLL_TEST) != NULL || haul < 7 || (haul < 18 && mbRandMod(100) < 45);
}

void PullRun(int playerNo, s16 masuId)
{
    static HuVecF home, at, hole, look, rot;
    static char text[100];
    int haul = 0, n, k;

    if (!HappeningPlace("hole", &hole)) {
        OSReport("[HAPPENING] pull: no \"hole\" place\n");
        return;
    }
    mp6_event_post("board.pull", playerNo, "start");
    mbCameraMoveWait();
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerPosGet(playerNo, &home);
    mbPlayerMotIdleSet(playerNo);
    PullOpen(playerNo, &hole);
    at = hole;
    at.x += PULL_STAND_X;
    at.y += 3.0f;
    at.z += PULL_STAND_Z;
    look = hole; /* a little south of it: the choices cover the lower part of the screen */
    look.x += 40.0f;
    look.y += 20.0f;
    look.z += 150.0f;
    rot.x = -53.0f; /* over the snow bank, which swells at night */
    rot.y = rot.z = 0.0f;
    mbCameraMovePos(&look, &rot, NULL, 1050.0f, -1.0f, (s16)mp6_quick_play_scale_ticks(40));
    PlayerHop(playerNo, &home, &at, 130.0f);
    PlayerFace(playerNo, Facing(&at, &hole));
    mbCameraMoveWait();
    pullLineF = TRUE;
    PullWait(20);
    for (n = 0; n < PULL_MAX; n++) {
        Heave(playerNo, &at, n);
        if (n > 0 && Roll() < pullRisk[n]) {
            OSReport("[HAPPENING] pull: player %d goes under on pull %d with %d coins\n", playerNo, n + 1, haul);
            haul = 0;
            mp6_event_post("board.pull", playerNo, "under");
            Dragged(playerNo, &at, &home);
            break;
        }
        haul += pullCoins[n];
        mp6_event_post("board.pull", haul, "coins");
        for (k = pullCoinNum; k < haul; k++) {
            pullCoin[k] = mbCoinCreate2();
            mbCoinObjDispSet(pullCoin[k], FALSE);
        }
        pullTaut = 0.35f;
        CoinsFly(pullCoinNum, haul, 0);
        pullCoinNum = haul;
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
    if (haul > 0) { /* the catch in their arms, and back to where they were */
        pullLineF = FALSE;
        PlayerFace(playerNo, 0.0f);
        CoinsFly(0, pullCoinNum, 1);
        mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
        PlayerHop(playerNo, &at, &home, 130.0f);
        PullClose();
        mbPlayerPosSetV(playerNo, &home);
        PlayerFace(playerNo, 0.0f);
        mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
        mbCameraMoveWait();
    }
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

/* What tells him from the villagers: a paper crown round his hat and, while he waits, a question mark
 * over it. Snow flies where he comes up or goes down. */
#define CROWN_SPIKES 7
#define CROWN_FOOT 111.0f /* over his feet: just above the brim */
#define PUFF_NUM 18

static s16 propMdl = -1;
static BOOL markF;
static Mtx crownRest; /* the neck's place, undone: taken while he stands straight */
static BOOL crownRestF;
static float propTime;
static struct {
    HuVecF pos, vel;
    float size;
} puff[PUFF_NUM];

static void ObjMtx(MBMODELID id, Mtx out)
{
    HuVecF pos;
    float a = mbObjRotYGet(id) * VILLAGE_PI / 180.0f;

    mbObjPosGet(id, &pos);
    MTXIdentity(out);
    out[0][0] = out[2][2] = cosf(a);
    out[0][2] = sinf(a);
    out[2][0] = -sinf(a);
    out[0][3] = pos.x;
    out[1][3] = pos.y;
    out[2][3] = pos.z;
}

static void CrownDraw(void)
{
    int i, inF, steps = CROWN_SPIKES * 2;

    for (inF = 1; inF >= 0; inF--) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (steps + 1) * 2);
        for (i = 0; i <= steps; i++) {
            float a = 2.0f * VILLAGE_PI * ((float)i + 0.5f) / (float)steps, c = sinf(a), d = cosf(a), k = inF ? 0.96f : 1.0f;
            float light = inF ? 0.55f : 0.78f + 0.22f * (d * 0.7f - c * 0.5f), high = i % 2 ? 31.0f : 14.0f;

            Vtx(c * 32.0f * k, 0.0f, d * 32.0f * k, (int)(236 * light), (int)(158 * light), (int)(20 * light), 1.0f);
            Vtx(c * (32.0f + high * 0.22f) * k, high, d * (32.0f + high * 0.22f) * k, (int)(255 * light), (int)(222 * light), (int)(80 * light), 1.0f);
        }
        GXEnd();
    }
    for (i = 0; i < CROWN_SPIKES; i++) { /* a stone under each spike */
        static const u8 stone[3][3] = { { 224, 40, 60 }, { 60, 150, 236 }, { 70, 200, 90 } };
        const u8 *s = stone[i % 3];
        float a = 2.0f * VILLAGE_PI * ((float)(i * 2 + 1) + 0.5f) / (float)steps, c = sinf(a), d = cosf(a), r = 34.6f;

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
        Vtx(c * r, 5.0f, d * r, s[0], s[1], s[2], 1.0f);
        Vtx(c * r + d * 3.6f, 10.0f, d * r - c * 3.6f, s[0], s[1], s[2], 1.0f);
        Vtx(c * r - d * 3.6f, 10.0f, d * r + c * 3.6f, s[0], s[1], s[2], 1.0f);
        Vtx(c * r, 15.0f, d * r, s[0], s[1], s[2], 1.0f);
        GXEnd();
    }
}

/* A flat stroke along a line of points, with round ends. */
static void Stroke(const float (*p)[2], int num, float half, float z, int r, int g, int b)
{
    int i, k;

    for (i = 0; i < num; i++) {
        if (i + 1 < num) {
            float dx = p[i + 1][0] - p[i][0], dy = p[i + 1][1] - p[i][1], len = hypotf(dx, dy) + 1.0e-4f;

            dx *= half / len;
            dy *= half / len;
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
            Vtx(p[i][0] - dy, p[i][1] + dx, z, r, g, b, 1.0f);
            Vtx(p[i][0] + dy, p[i][1] - dx, z, r, g, b, 1.0f);
            Vtx(p[i + 1][0] - dy, p[i + 1][1] + dx, z, r, g, b, 1.0f);
            Vtx(p[i + 1][0] + dy, p[i + 1][1] - dx, z, r, g, b, 1.0f);
            GXEnd();
        }
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 18);
        for (k = 0; k <= 8; k++) {
            float u = cosf(VILLAGE_PI * (float)k / 8.0f), v = sinf(VILLAGE_PI * (float)k / 8.0f);

            Vtx(p[i][0] + half * u, p[i][1] + half * v, z, r, g, b, 1.0f);
            Vtx(p[i][0] + half * u, p[i][1] - half * v, z, r, g, b, 1.0f);
        }
        GXEnd();
    }
}

static void MarkDraw(void)
{
    static const float bow[8][2] = { { -13, 34 }, { -10, 43 }, { 0, 48 }, { 10, 44 }, { 14, 35 }, { 10, 27 }, { 2, 21 }, { 0, 13 } };
    static const float dot[1][2] = { { 0, 0 } };
    static const u8 ink[3][3] = { { 255, 255, 255 }, { 120, 60, 10 }, { 255, 206, 44 } };
    static const float half[3] = { 11.0f, 8.0f, 6.0f };
    int i;

    for (i = 0; i < 3; i++) {
        Stroke(bow, 8, half[i], (float)i * 0.8f, ink[i][0], ink[i][1], ink[i][2]);
        Stroke(dot, 1, half[i] + 0.8f, (float)i * 0.8f, ink[i][0], ink[i][1], ink[i][2]);
    }
}

static void PropDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx place, neck;
    HuVecF pos;
    int i;

    if (shadowModelDrawF || extraMdl < 0) {
        return;
    }
    DrawSetup();
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    Hu3DModelObjMtxGet(mbObjModelIDGet(extraMdl), "neck", neck);
    if (!crownRestF) {
        ObjMtx(extraMdl, place);
        place[1][3] += CROWN_FOOT;
        crownRestF = MTXInverse(neck, crownRest);
        MTXConcat(crownRest, place, crownRest);
    }
    MTXConcat(neck, crownRest, place);
    MTXConcat(*mtx, place, place);
    GXLoadPosMtxImm(place, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    CrownDraw();
    mbObjPosGet(extraMdl, &pos);
    if (markF) {
        float a = 0.45f * sinf(propTime * 0.05f);

        MTXIdentity(place);
        place[0][0] = place[2][2] = 1.3f * cosf(a);
        place[0][2] = 1.3f * sinf(a);
        place[2][0] = -1.3f * sinf(a);
        place[1][1] = 1.3f;
        place[0][3] = pos.x;
        place[1][3] = pos.y + 170.0f + 7.0f * sinf(propTime * 0.08f);
        place[2][3] = pos.z;
        MTXConcat(*mtx, place, place);
        GXLoadPosMtxImm(place, GX_PNMTX0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE); /* its three layers all but touch */
        MarkDraw();
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    for (i = 0; i < PUFF_NUM; i++) {
        float c[1][2];

        if (puff[i].size > 0.5f) {
            c[0][0] = puff[i].pos.x;
            c[0][1] = puff[i].pos.y;
            Stroke((const float (*)[2])c, 1, puff[i].size, puff[i].pos.z, 238, 244, 255);
        }
    }
}

static void PropExec(OMOBJ *obj)
{
    int i;

    if (propMdl < 0) {
        omDelObjEx(HuPrcCurrentGet(), obj);
        return;
    }
    propTime += 1.0f;
    for (i = 0; i < PUFF_NUM; i++) {
        if (puff[i].size > 0.5f) {
            puff[i].pos.x += puff[i].vel.x;
            puff[i].pos.y += puff[i].vel.y;
            puff[i].pos.z += puff[i].vel.z;
            puff[i].vel.y -= 0.45f;
            puff[i].size *= 0.955f;
        }
    }
}

static void SnowPuff(const HuVecF *at)
{
    int i;

    for (i = 0; i < PUFF_NUM; i++) {
        float a = 2.0f * VILLAGE_PI * ((float)i + frandf()) / PUFF_NUM, out = 2.2f + 2.4f * frandf();

        puff[i].pos.x = at->x + cosf(a) * 34.0f;
        puff[i].pos.y = at->y + 8.0f;
        puff[i].pos.z = at->z + sinf(a) * 34.0f;
        puff[i].vel.x = cosf(a) * out;
        puff[i].vel.y = 5.0f + 5.0f * frandf();
        puff[i].vel.z = sinf(a) * out;
        puff[i].size = 9.0f + 9.0f * frandf();
    }
}

/* Up out of the snow with a spin and a hop, or down into it the same way. */
static void ExtraPop(const HuVecF *at, BOOL upF)
{
    int ticks = mp6_quick_play_scale_ticks(44), i;

    mbAudFXPlay(SE_HOP);
    if (upF) {
        SnowPuff(at);
    }
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks, u = upF ? t : 1.0f - t;
        float y = u < 0.55f ? -SHY_SINK + (SHY_SINK + 70.0f) * sinf(u / 0.55f * VILLAGE_PI * 0.5f)
                            : 70.0f * (1.0f - ((u - 0.55f) / 0.45f) * ((u - 0.55f) / 0.45f));

        mbObjPosSet(extraMdl, at->x, at->y + y, at->z);
        mbObjRotYSet(extraMdl, 720.0f * HappeningEase(i, ticks));
        if (!upF && i == ticks * 6 / 10) {
            SnowPuff(at);
        }
        HuPrcVSleep();
    }
    mbObjRotYSet(extraMdl, 0.0f);
}

/* "Go, ???!", as the players' own banners come and go. */
#define BANNER_SIZE 360

static void ExtraBanner(void)
{
    ANIMDATA *anim = HuSprAnimMake(BANNER_SIZE, BANNER_SIZE, ANIM_BMP_RGBA8);
    u8 *plain = HuMemDirectMalloc(HEAP_MODEL, BANNER_SIZE * BANNER_SIZE * 4);
    u8 *tile = HuMemDirectMalloc(HEAP_MODEL, BANNER_SIZE * BANNER_SIZE * 4);
    HUSPR_GROUPID grp;
    int x, y, i;

    if (anim == NULL || plain == NULL || tile == NULL) {
        OSReport("[HAPPENING] extra: no memory for his banner\n");
        return;
    }
    BannerDraw(plain, BANNER_SIZE);
    for (y = 0; y < BANNER_SIZE; y++) { /* the GameCube's 4 x 4 tiles: alpha and red, then green and blue */
        for (x = 0; x < BANNER_SIZE; x++) {
            u8 *to = tile + ((y / 4) * (BANNER_SIZE / 4) + x / 4) * 64 + ((y % 4) * 4 + x % 4) * 2;
            const u8 *from = plain + (y * BANNER_SIZE + x) * 4;

            to[0] = from[3];
            to[1] = from[0];
            to[32] = from[1];
            to[33] = from[2];
        }
    }
    HuMemDirectFree(plain);
    anim->bmp->data = tile;
    DCFlushRange(tile, BANNER_SIZE * BANNER_SIZE * 4);
    grp = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
    HuSprAttrSet(grp, 0, HUSPR_ATTR_LINEAR);
    HuSprGrpDrawNoSet(grp, 32);
    HuSprPosSet(grp, 0, 288.0f, 240.0f);
    mbAudFXPlay(SE_BANNER_ON);
    for (i = 1; i <= 15 + 45 + 15; i++) {
        float t = i < 15 ? (float)i / 15.0f : i < 60 ? 1.0f : (float)(i - 60) / 15.0f, k = i < 60 ? t : 1.0f + t;

        if (i == 60) {
            mbAudFXPlay(SE_BANNER_OFF);
        }
        HuSprTPLvlSet(grp, 0, i < 60 ? t : 1.0f - t);
        HuSprScaleSet(grp, 0, k * 0.62f, k * 0.62f);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
}

static void ExtraPosGet(HuVecF *pos)
{
    mbMasuPosGet(extraMasu, pos); /* in front of the space, where nothing hides him */
    pos->x -= 74.0f;
    pos->z += 104.0f;
}

static void ExtraStand(void)
{
    HuVecF pos;

    extraMdl = ShyCreate(FALSE);
    crownRestF = FALSE;
    markF = TRUE;
    memset(puff, 0, sizeof(puff));
    propMdl = Hu3DHookFuncCreate(PropDraw);
    Hu3DModelCameraSet(propMdl, HU3D_CAM0);
    Hu3DModelLayerSet(propMdl, 4);
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, PropExec);
    ExtraPosGet(&pos);
    mbObjPosSetV(extraMdl, &pos);
    mbPlayerEndTurnHookSet(GW_PLAYER_MAX - 1, ExtraTurn);
}

void VillageCreate(void)
{
    eyeMdl = lidMdl = maskMdl = pullMdl = propMdl = -1;
    eyeHeldF = FALSE;
    eyeOpen = 0.0f;
    extraMdl = -1;
    if (mbSaveNewF) {
        maskTurn = 0;
        memset(maskFace, 0, sizeof(maskFace)); /* costumes may have changed */
    }
    if (HappeningPlace("eye", &eyePos)) {
        eyeMdl = Hu3DHookFuncCreate(EyeDraw);
        Hu3DModelCameraSet(eyeMdl, HU3D_CAM0);
        Hu3DModelPosSet(eyeMdl, eyePos.x, eyePos.y, eyePos.z);
        omAddObjEx(mbObjMan, 0x100, 0, 0, -1, EyeExec);
        maskMdl = Hu3DHookFuncCreate(MaskDraw);
        Hu3DModelCameraSet(maskMdl, HU3D_CAM0);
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
        markF = FALSE;
        mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_ZOOMIN);
        mbCameraMoveWait();
        ExtraPop(&pos, TRUE);
        markF = TRUE;
    }
    PlayerFace(playerNo, Facing(&at, &pos));
    Wait(15);
    mbObjMotionShiftSet(extraMdl, SHY_MOT3, 0.0f, 6.0f, HU3D_MOTATTR_NONE); /* here! */
    Wait(60);
    mbObjMotionShiftSet(extraMdl, SHY_IDLE, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    PlayerFace(playerNo, 0.0f);
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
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
    ExtraBanner();

    left = 1 + (getenv(ROLL_TEST) != NULL ? Roll() : (int)mbRandMod(10));
    value[0] = (left - 1) % 10;
    mbObjPosGet(extraMdl, &pos);
    dice = pos;
    dice.y += 40.0f;
    markF = FALSE; /* the dice goes there */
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
    ExtraPop(&pos, FALSE);
    Wait(20); /* the snow settles */
    Hu3DModelKill(propMdl);
    propMdl = -1;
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
