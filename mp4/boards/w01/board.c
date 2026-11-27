/* Toad's Midway Madness (Mario Party 4 w01) rebuilt on Mario Party 6's board engine.
 *
 * MP6-side code: compiled with Starlit's normal decomp flags and MP6 headers (not the MP4
 * compatibility layer). The board's assets come straight from the MP4 disc (MP4 data numbers,
 * include/mp4_data.h); its space file is converted at load by src/mp4/mp4_board.c.
 *
 * Milestone 1: the map, its props, the converted space graph, star candidates that move through
 * a shuffled order like Towering Treetop's, and Mushroom spaces as a landable space type that
 * gives an orb. MP4's board events (coaster, cup ride, lottery, ...) are not ported yet, and
 * Happening/Warp spaces do nothing yet. */
#include "dolphin.h"
#include "humath.h"
#include "game/board/audio.h"
#include "game/board/branch.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "messdir_enum.h"
#include "msm_grp.h"
#include "msm_se.h"
#include "string.h"
#include <stdlib.h>
#include <stdio.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"

/* MP4 data directories (index in include/mp4_datadir_table.h). */
#define MP4_DIR_BGUEST 2
#define MP4_DIR_W01 117
#define W01_DIR MP4_DATANUM(MP4_DIR_W01, 0)

/* Not declared in the board headers. */
extern void mbStarMoveHookSet(void (*hook)(void));
extern void mbStarMasuNextSet(int masuId);
extern int mbCapMasuNextGet(int playerNo);
extern void mbCapCapsuleGet(int playerNo, int capsuleNo);
extern int mbCapDelete(int capsuleNo, BOOL repeatF);
extern void mbCapNumInc(int capsuleNo, int mode);
extern int mbCapUseMesGet(int capsuleNo);
extern void mbev_Scroll(int playerNo, BOOL mapF);
extern void mbev_MasuMp4CustomSet(MASUEVENTHOOK hook); /* board/masu.c MP4 patch */
extern BOOL mbSaveNewF; /* board/board.c */
typedef void (*VoidFunc)(void);

enum {
    MAPOBJ_COASTER, MAPOBJ_COASTER_RAIL,
    MAPOBJ_HOST1, MAPOBJ_HOST2, MAPOBJ_HOST3, MAPOBJ_HOST4,
    MAPOBJ_SPACEAMIDA, MAPOBJ_SPACEAMIDA_MAP1, MAPOBJ_SPACEAMIDA_MAP2, MAPOBJ_SPACEAMIDA_MAP3,
    MAPOBJ_SPACEAMIDA_ROCKET1, MAPOBJ_SPACEAMIDA_ROCKET2, MAPOBJ_SPACEAMIDA_ROCKET3,
    MAPOBJ_SPACEAMIDA_LIGHTEFF, MAPOBJ_SPACEAMIDA_LAMP1, MAPOBJ_SPACEAMIDA_LAMP2,
    MAPOBJ_ROUNDITEM, MAPOBJ_ROUNDITEM_UMA, MAPOBJ_ROUNDITEM_BORDER, MAPOBJ_ROUNDITEM_ITEM,
    MAPOBJ_ROUNDITEM_ITEM_LIGHT, MAPOBJ_ROUNDITEM_ITEM_UP, MAPOBJ_ROUNDITEM_ITEM_DENSYOKU,
    MAPOBJ_CUPR_DISH, MAPOBJ_CUPR1, MAPOBJ_CUPR2, MAPOBJ_CUPR3, MAPOBJ_CUPR_ARROW,
    MAPOBJ_CUPL_DISH, MAPOBJ_CUPL1, MAPOBJ_CUPL2, MAPOBJ_CUPL3, MAPOBJ_CUPL_ARROW,
    MAPOBJ_MAX
};

typedef struct {
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;
    s32 dataNum;
} W01MAPOBJ;

static const W01MAPOBJ mapObjTbl[MAPOBJ_MAX] = {
#include "mapobj_table.inc"
};

static const s16 hostMapObj[] = { MAPOBJ_HOST1, MAPOBJ_HOST2, MAPOBJ_HOST3, MAPOBJ_HOST4 };
static const s16 cupMapObj[2][4] = {
    { MAPOBJ_CUPR1, MAPOBJ_CUPR2, MAPOBJ_CUPR3, MAPOBJ_CUPR_ARROW },
    { MAPOBJ_CUPL1, MAPOBJ_CUPL2, MAPOBJ_CUPL3, MAPOBJ_CUPL_ARROW },
};
static char *cupHookName[] = { "cup1", "cup2", "cup3", "ya1" };

/* Saved across overlays (minigames) in GwSystem.boardWork. */
typedef struct {
    u8 starIndex;
    u8 starCount;
    u8 starOrder[8];
    u8 cupDir[2]; /* MP4 boardWork->cupDir: which exit each turntable's arrow selects */
    u8 hostSide;  /* MP4 boardWork->hostSide: which coaster station has the car and host */
} W01WORK;

/* MP4 w01 space flags (kept in mAttr by the space converter). */
#define W01_FLAG_CUP_EXIT_A 0x0100   /* turntable exit taken when the direction is 1 */
#define W01_FLAG_CUP_EXIT_B 0x0200   /* turntable exit taken when the direction is 0 */
#define W01_FLAG_CUP_SWITCH 0x0400   /* happening space that turns the nearest turntable's arrow */
#define W01_FLAG_CUP_CENTER_L 0x4000 /* centre of the left turntable (side 1) */
#define W01_FLAG_CUP_CENTER_R 0x8000 /* centre of the right turntable (side 0) */

static W01WORK *work;
static s16 bgMdl;
static s16 fgMdl;
static s16 mapObjMdl[MAPOBJ_MAX];
static s16 starMasuId;
static int hostMotTbl[] = { MP4_DATANUM(MP4_DIR_BGUEST, 1), -1 };
static s8 cupSide;                     /* turntable being ridden: 0 right, 1 left */
static s16 cupCenter;                  /* its centre space */
static s16 cupExitPending[GW_PLAYER_MAX]; /* exit to place the rider on after the ride step */

static HuVecF openingRot = { -40.0f, 0.0f, 0.0f };
static HuVecF boardCenter = { -311.0f, 0.0f, -98.0f };

static void CoasterReset(void);

void mp4w01_reset(void)
{
    int i;

    work = NULL;
    bgMdl = fgMdl = MB_MODEL_NONE;
    for (i = 0; i < MAPOBJ_MAX; i++) {
        mapObjMdl[i] = MB_MODEL_NONE;
    }
    starMasuId = 0;
    cupSide = 0;
    cupCenter = 0;
    CoasterReset();
    for (i = 0; i < GW_PLAYER_MAX; i++) {
        cupExitPending[i] = 0;
    }
}

/* ---- Star: candidates are the MP4 star spaces (blue + MP4_MASU_TAG_STAR), shuffled ---- */

static void StarOrderShuffle(void)
{
    int i;

    work->starIndex = 0;
    work->starCount = (u8)mbMasuMAttrListGet(MP4_MASU_TAG_STAR, NULL);
    if (work->starCount > 8) {
        work->starCount = 8;
    }
    for (i = 0; i < work->starCount; i++) {
        work->starOrder[i] = (u8)i;
    }
    for (i = 0; i < 100 && work->starCount > 1; i++) {
        int a = mbRandMod(work->starCount);
        int b = mbRandMod(work->starCount);
        u8 t = work->starOrder[a];
        work->starOrder[a] = work->starOrder[b];
        work->starOrder[b] = t;
    }
}

static void StarMasuActivate(void)
{
    s16 list[8];
    int count = mbMasuMAttrListGet(MP4_MASU_TAG_STAR, list);

    if (count <= 0 || work->starCount == 0) {
        starMasuId = 0;
        return;
    }
    starMasuId = list[work->starOrder[work->starIndex % work->starCount] % count];
    OSReport("[MP4-W01] star at space %d (candidate %d of %d)\n", starMasuId,
        work->starIndex % work->starCount + 1, work->starCount);
    mbMasuTypeSet(starMasuId, 7);
    mbStarMasuNextSet(starMasuId);
}

/* mbStarMoveHookSet: after a star purchase, the old space reverts and the next candidate is used. */
static void StarMove(void)
{
    if (starMasuId > 0) {
        mbMasuTypeSet(starMasuId, 1);
    }
    work->starIndex = (u8)((work->starIndex + 1) % (work->starCount ? work->starCount : 1));
    StarMasuActivate();
}

/* ---- Mushroom space: land on it to get an orb ----
 * A trimmed copy of board/capselect.c mbCapMasuExec (MP6's orb-space handler) without the orb
 * dispenser object: the same orb choice (mbCapMasuNextGet), "orb received" animation,
 * full-hand discard menu and messages. Like orb spaces, it does nothing on the last turn. */
static int MushroomMasuExec(int playerNo, s16 masuId)
{
    int capsuleNo;
    int deleteCapsuleNo = -1;
    int deleteIndex = -1;
    int winId;
    int i;
    BOOL cameraChangedF = FALSE;

    if (GwSystem.turnNo >= GwSystem.turnMax) {
        return TRUE;
    }
    capsuleNo = mbCapMasuNextGet(playerNo);
    OSReport("[MP4-W01] mushroom space %d: player %d gets orb %d (holding %d)\n", masuId, playerNo,
        capsuleNo, mbPlayerCapsuleNumGet(playerNo));
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbCapCapsuleGet(playerNo, capsuleNo);
    if (mbPlayerCapsuleNumGet(playerNo) >= mbPlayerCapsuleMaxGet()) {
        winId = mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 0), -1);
        mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 0);
        mbWinWait(winId);
        mbCameraPlayerViewSet(playerNo, 0);
        cameraChangedF = TRUE;
        winId = mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 1), -1);
        mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 0);
        mbWinWait(winId);
        do {
            deleteCapsuleNo = mbCapDelete(capsuleNo, TRUE);
            switch (deleteCapsuleNo) {
            default:
                if (deleteCapsuleNo != capsuleNo) {
                    for (i = 0; i < mbPlayerCapsuleMaxGet(); i++) {
                        if (deleteCapsuleNo == mbPlayerCapsuleGet(playerNo, i)) {
                            deleteIndex = i;
                        }
                    }
                    if (deleteIndex != -1) {
                        mbPlayerCapsuleRemove(playerNo, deleteIndex);
                    }
                } else {
                    deleteCapsuleNo = -1;
                    deleteIndex = -2;
                }
                break;
            case -3:
                mbev_Scroll(playerNo, FALSE);
                deleteIndex = -1;
                break;
            case -4:
                mbev_Scroll(playerNo, TRUE);
                deleteIndex = -1;
                break;
            case -7:
                deleteIndex = -2;
                break;
            }
        } while (deleteIndex == -1);
        if (deleteIndex >= 0) {
            mbPlayerCapsuleAdd(playerNo, capsuleNo);
            mbCapNumInc(capsuleNo, FALSE);
            mbPlayerWinLoseVoicePlay(playerNo, 12, MSM_SE_CHARVOICE_MARIO + 6);
            mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
            winId = mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 3), -1);
            mbWinTopInsertMesSet(mbCapUseMesGet(deleteCapsuleNo), 0);
            mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 1);
            mbWinWait(winId);
        } else {
            winId = mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 4), -1);
            mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 0);
            mbWinWait(winId);
        }
    } else {
        mbPlayerCapsuleAdd(playerNo, capsuleNo);
        mbCapNumInc(capsuleNo, FALSE);
        mbPlayerWinLoseVoicePlay(playerNo, 12, MSM_SE_CHARVOICE_MARIO + 6);
        mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
        winId = mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 0), -1);
        mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 0);
        mbWinWait(winId);
        while (!mbPlayerMotionEndCheck(playerNo)
            || mbObjMotionShiftIDGet(mbPlayerObjIDGet(playerNo)) != -1) {
            HuPrcVSleep();
        }
    }
    mbMoveNumDispSet(playerNo, TRUE);
    if (cameraChangedF) {
        mbCameraPlayerViewSet(playerNo, 2);
    }
    return TRUE;
}

/* ---- Teacup turntables (MP4 w01 CupEvent / CupLandEvent) ----
 * A player about to step onto a turntable centre jumps into the nearest cup instead; the dish
 * spins until that cup is near the exit the arrow selects, the player hops off there and the
 * arrow turns for the next rider. Landing on the happening space next to a turntable also turns
 * its arrow. MP6 side: the move-start hook installs CupRide as this step's movement, and the
 * move-end hook moves the player from the centre to the exit. */

static char *cupSeatName[] = { "chara1", "chara2", "chara3" };
static const float cupArrowRot[2][2] = { { 90.0f, 0.0f }, { 0.0f, 270.0f } };

static s16 CupDishMdl(int side)
{
    return mapObjMdl[side == 0 ? MAPOBJ_CUPR_DISH : MAPOBJ_CUPL_DISH];
}

static s16 CupArrowMdl(int side)
{
    return mapObjMdl[side == 0 ? MAPOBJ_CUPR_ARROW : MAPOBJ_CUPL_ARROW];
}

/* MP4 CupMotOnSet: run or pause one turntable's dish and cups at the given speed. */
static void CupMotSpeedSet(int side, float speed)
{
    int i;
    s16 dish = CupDishMdl(side);

    mbObjMotionSpeedSet(dish, speed);
    if (speed > 0.0f) {
        mbObjAttrReset(dish, HU3D_MOTATTR_PAUSE);
    } else {
        mbObjAttrSet(dish, HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < 3; i++) {
        s16 cup = mapObjMdl[cupMapObj[side][i]];

        mbObjMotionSpeedSet(cup, speed);
        if (speed > 0.0f) {
            mbObjAttrReset(cup, HU3D_MOTATTR_PAUSE);
        } else {
            mbObjAttrSet(cup, HU3D_MOTATTR_PAUSE);
        }
    }
}

static void CupArrowSet(int side)
{
    mbObjRotSet(CupArrowMdl(side), 0.0f, cupArrowRot[side][work->cupDir[side] & 1], 0.0f);
}

/* MP4 CupExec: flip the turntable's direction and turn its arrow 3 degrees per frame. */
static void CupArrowTurn(int side)
{
    int dir = work->cupDir[side] & 1;
    float rotY = cupArrowRot[side][dir];
    float rotYNew = cupArrowRot[side][dir ^ 1];
    float diff;

    work->cupDir[side] = (u8)(dir ^ 1);
    diff = rotYNew - rotY;
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    while (diff != 0.0f) {
        float step = diff > 3.0f ? 3.0f : (diff < -3.0f ? -3.0f : diff);

        rotY += step;
        diff -= step;
        mbObjRotSet(CupArrowMdl(side), 0.0f, rotY, 0.0f);
        HuPrcVSleep();
    }
    CupArrowSet(side);
}

/* The exit the arrow currently selects (MP4 CupObjRotate). */
static s16 CupExitGet(int side, s16 center)
{
    MASU *masuP = mbMasuGet(center);
    int dir = (side == 0) ? (work->cupDir[side] ^ 1) : work->cupDir[side];
    s16 exitId = 0;
    int i;

    for (i = 0; i < masuP->linkNum; i++) {
        u32 attr = mbMasuMAttrGet(masuP->linkTbl[i]);

        if ((attr & W01_FLAG_CUP_EXIT_B) && dir == 0) {
            exitId = masuP->linkTbl[i];
        }
        if ((attr & W01_FLAG_CUP_EXIT_A) && dir != 0) {
            exitId = masuP->linkTbl[i];
        }
    }
    return exitId;
}

/* 25-frame hop from the player's position to dest (MP4 CupObjJumpWait/CupObjStop arc). */
static void CupHop(int playerNo, const HuVecF *dest, BOOL faceF)
{
    HuVecF start;
    HuVecF pos;
    int t;

    mbPlayerPosGet(playerNo, &start);
    if (faceF) {
        mbPlayerRotYSet(playerNo, HuAtan(dest->x - start.x, dest->z - start.z));
    }
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    for (t = 1; t <= 25; t++) {
        float w = t / 25.0f;

        if (t == 18) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 2.0f, 0);
        }
        pos.x = start.x + (dest->x - start.x) * w;
        pos.y = start.y + (dest->y - start.y) * w + 120.0f * mbSinDeg(180.0f * w);
        pos.z = start.z + (dest->z - start.z) * w;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, dest);
}

static void CupRide(int playerNo)
{
    int side = cupSide;
    s16 dish = CupDishMdl(side);
    s16 exitId = CupExitGet(side, cupCenter);
    HuVecF playerPos;
    HuVecF seatPos;
    HuVecF exitPos;
    HuVecF camRot;
    HuVecF camOfs = { 0.0f, 0.0f, 0.0f };
    float best = 1e12f;
    float speed;
    int seat = 0;
    int i;

    GwPlayer[playerNo].moveF = TRUE;
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    OSReport("[MP4-W01] cup ride on turntable %d: player %d -> space %d\n", side, playerNo, exitId);
    if (exitId <= 0) {
        /* No exit flagged for this direction: walk onto the centre as a normal step. */
        mbPlayerMasuMove(playerNo, TRUE);
        return;
    }
    mbCameraRotGet(&camRot);
    mbCameraMoveObj(dish, &camRot, &camOfs, 2600.0f, -1.0f, 30);
    /* Wait for a stop point of the dish's spin, then slow it to a halt (MP4 CupObjCreate). */
    for (i = 0; i < 400; i++) {
        float time = mbObjMotionTimeGet(dish);

        if ((time >= 209.0f && time <= 211.0f) || (time >= 129.0f && time <= 131.0f)
            || (time >= 49.0f && time <= 51.0f)) {
            break;
        }
        HuPrcVSleep();
    }
    for (speed = 1.0f; speed > 0.01f;) {
        speed *= 0.9f;
        CupMotSpeedSet(side, speed > 0.01f ? speed : 0.0f);
        HuPrcVSleep();
    }
    CupMotSpeedSet(side, 0.0f);
    mbCameraMoveWait();
    /* Hop into the nearest cup and ride it. */
    mbPlayerPosGet(playerNo, &playerPos);
    for (i = 0; i < 3; i++) {
        HuVecF pos;
        float d;

        Hu3DModelObjPosGet(mbObjModelIDGet(dish), cupSeatName[i], &pos);
        d = PSVECSquareDistance(&pos, &playerPos);
        if (d < best) {
            best = d;
            seat = i;
            seatPos = pos;
        }
    }
    CupHop(playerNo, &seatPos, TRUE);
    mbPlayerRotYSet(playerNo, 180.0f);
    mbPlayerMotIdleSet(playerNo);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbObjHookSet(dish, cupSeatName[seat], mbPlayerObjIDGet(playerNo));
    CupMotSpeedSet(side, 1.0f);
    /* Spin until the cup comes within 300 units of the exit, then slow to a stop. */
    mbMasuPosGet(exitId, &exitPos);
    for (i = 0; i < 1200; i++) {
        HuVecF pos;
        float dx;
        float dz;

        Hu3DModelObjPosGet(mbObjModelIDGet(dish), cupSeatName[seat], &pos);
        dx = pos.x - exitPos.x;
        dz = pos.z - exitPos.z;
        if (dx * dx + dz * dz <= 300.0f * 300.0f) {
            break;
        }
        HuPrcVSleep();
    }
    for (speed = 1.0f; speed > 0.01f;) {
        speed *= 0.9f;
        CupMotSpeedSet(side, speed > 0.01f ? speed : 0.0f);
        HuPrcVSleep();
    }
    CupMotSpeedSet(side, 0.0f);
    /* Hop off onto the exit. */
    mbObjHookObjReset(dish, cupSeatName[seat]);
    Hu3DModelObjPosGet(mbObjModelIDGet(dish), cupSeatName[seat], &seatPos);
    mbPlayerPosSetV(playerNo, &seatPos);
    CupHop(playerNo, &exitPos, TRUE);
    mbPlayerMotIdleSet(playerNo);
    CupArrowTurn(side);
    CupMotSpeedSet(side, 1.0f);
    cupExitPending[playerNo] = exitId;
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
}

/* MP4 CupLandEvent: the happening space beside a turntable turns that turntable's arrow. */
static void CupSwitchExec(int playerNo, s16 masuId)
{
    HuVecF masuPos;
    HuVecF dishPos[2];
    HuVecF camRot;
    HuVecF camOfs = { 0.0f, 0.0f, 0.0f };
    int side;

    mbMasuPosGet(masuId, &masuPos);
    mbObjPosGet(CupDishMdl(0), &dishPos[0]);
    mbObjPosGet(CupDishMdl(1), &dishPos[1]);
    side = PSVECSquareDistance(&dishPos[0], &masuPos) < PSVECSquareDistance(&dishPos[1], &masuPos)
        ? 0 : 1;
    mbPlayerMotIdleSet(playerNo);
    mbCameraRotGet(&camRot);
    mbCameraMoveObj(CupDishMdl(side), &camRot, &camOfs, 2600.0f, -1.0f, 30);
    mbCameraMoveWait();
    HuPrcSleep(42);
    CupArrowTurn(side);
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
    HuPrcSleep(12);
}

/* ---- Text: MP6 windows accept a pointer to message text (src/game/window.c,
 * MP6_MESSNUM_ENCODED_MAX). MP6's English text is ASCII with these substitutions. ---- */

#define W01_TEXT_MAX 160

static void W01TextEncode(char *out, const char *s)
{
    for (; *s; s++) {
        char c = *s;

        switch (c) {
        case ' ': c = 0x10; break;         /* word space */
        case '_': c = ' '; break;          /* fixed space (choice padding) */
        case '.': c = (char)0x85; break;
        case ',': c = (char)0x82; break;
        case '!': c = (char)0xC2; break;
        case '?': c = (char)0xC3; break;
        case '\'': c = '\\'; break;
        case '-': c = '='; break;
        case '{': c = 13; break;           /* default choice */
        case '|': c = 15; break;           /* choice */
        case '#': c = (char)0xFF; break;   /* wait for a button, then continue */
        default: break;
        }
        *out++ = c;
    }
    *out = 0;
}

enum { W01_MES_COASTER_ASK, W01_MES_COASTER_PAY, W01_MES_COASTER_THANKS, W01_MES_COASTER_NOCOINS,
    W01_MES_COASTER_BYE, W01_MES_MAX };

static const char *w01MesAscii[W01_MES_MAX] = {
    "Welcome to the Midway Coaster!\nWant to take a ride?\n{Yes___|No",
    "One ride costs 5 coins.\nHop on?\n{Yes___|No",
    "Thanks! Hold on tight!",
    "Sorry, a ride costs 5 coins.\nCome back when you have them!",
    "Come back anytime!",
};
static char w01MesBuf[W01_MES_MAX][W01_TEXT_MAX];

static u32 W01Mes(int no)
{
    if (w01MesBuf[no][0] == 0) {
        W01TextEncode(w01MesBuf[no], w01MesAscii[no]);
    }
    return (u32)(uintptr_t)w01MesBuf[no]; /* image address: above MP6_MESSNUM_ENCODED_MAX */
}

/* ---- Roller coaster (MP4 w01 Coaster*) ----
 * The host stands at one station (work->hostSide). A player who walks onto that station is offered
 * a ride for 5 coins; the car runs the track (layer-1 spaces from w01 file 6, driven by the path
 * model's "looppath-cube1" node, file 10) to the other station while the rider leans to collect
 * coins, then the host moves to the other end. Not ported yet: players on the track being chased
 * by the car, and the empty car run when landing on the coaster spaces (MP4 CoasterLandEvent). */

#define W01_FLAG_COASTER_ON_TRACK 0x0001 /* layer 0: spaces beside the track */
#define W01_FLAG_COASTER_LAND 0x0800     /* layer 0: landing sends the empty car around */
#define W01_FLAG_STATION_1 0x1000        /* station used when hostSide == 1 */
#define W01_FLAG_STATION_0 0x2000        /* station used when hostSide == 0 */
#define W01_FLAG_STAND_SPOT 0x02000000   /* where the rider stands to board */
#define W01_FLAG_TRACK_LOOP 0x0008       /* layer 1: loop section */
#define W01_FLAG_TRACK_COIN 0x0080       /* layer 1: coin positions */
#define W01_COASTER_COINS 24
#define W01_COASTER_SPEED 0.18f

static s16 coasterPathMdl = MB_MODEL_NONE;
static float coasterMaxTime;
static float coasterTime;
static float coasterSpeed;
static float coasterAccel;
static HuVecF coasterPos;
static HuVecF coasterPosOld;
static HuVecF coasterRot;
static HuVecF coasterCamPos;
static HuVecF coasterCamTarget;
static float coasterCamSpeed;
static s16 coasterCoinMdl[W01_COASTER_COINS];
static u8 coasterCoinF[W01_COASTER_COINS];
static int coasterPlayer;

static void CoasterReset(void)
{
    int i;

    coasterPathMdl = MB_MODEL_NONE;
    for (i = 0; i < W01_COASTER_COINS; i++) {
        coasterCoinMdl[i] = MB_MODEL_NONE;
        coasterCoinF[i] = 1;
    }
    coasterPlayer = 0;
}

/* First space in a layer whose mAttr has flag; optionally its position. */
static s16 MasuFlagFind(int layer, u32 flag, HuVecF *pos)
{
    int prev = mbMasuLayerGet();
    s16 found = 0;
    int i;
    int num;

    mbMasuLayerSet(layer);
    num = mbMasuRawNumGet();
    for (i = 1; i <= num; i++) {
        if (mbMasuMAttrGet(i) & flag) {
            found = (s16)i;
            if (pos) {
                mbMasuPosGet(found, pos);
            }
            break;
        }
    }
    mbMasuLayerSet(prev);
    return found;
}

static void CoasterHostDispUpdate(void)
{
    mbObjDispSet(mapObjMdl[MAPOBJ_HOST1], work->hostSide == 0);
    mbObjDispSet(mapObjMdl[MAPOBJ_HOST2], work->hostSide != 0);
}

static void CoasterCarRest(void)
{
    HuVecF pos;

    MasuFlagFind(1, work->hostSide == 0 ? W01_FLAG_STATION_0 : W01_FLAG_STATION_1, &pos);
    mbObjPosSetV(mapObjMdl[MAPOBJ_COASTER], &pos);
    mbObjRotSet(mapObjMdl[MAPOBJ_COASTER], 0.0f, work->hostSide == 0 ? -90.0f : 90.0f, 0.0f);
}

/* MP4 CoasterInit */
static void CoasterInit(void)
{
    int prev = mbMasuLayerGet();

    mbMasuLayerSet(1);
    mbMasuDataRead(MP4_DATANUM(MP4_DIR_W01, 6)); /* track spaces, converted at load */
    mbMasuLayerSet(prev);
    coasterPathMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 10), NULL, FALSE);
    mbObjDispSet(coasterPathMdl, FALSE);
    mbObjMotionSpeedSet(coasterPathMdl, 0.0f);
    coasterMaxTime = mbObjMotionMaxTimeGet(coasterPathMdl);
    CoasterCarRest();
    CoasterHostDispUpdate();
}

/* Car position at a path-motion time (MP4 CoasterPathMotUpdate). */
static void CoasterPathPosGet(float time, HuVecF *pos)
{
    HU3D_MODELID modelId = mbObjModelIDGet(coasterPathMdl);

    Hu3DMotionExec(modelId, Hu3DData[modelId].motId, time, FALSE);
    Hu3DModelObjPosGet(modelId, "looppath-cube1", pos);
}

/* MP4 CoasterCoinCreate: coins beside the track's coin points, switching sides every 3. */
static void CoasterCoinCreate(void)
{
    HuVecF prevPos = { 0.0f, 0.0f, 0.0f };
    int prevLayer = mbMasuLayerGet();
    s16 id;
    int side = mbRandMod(2);
    int run = 0;
    int i = 0;
    int guard;

    for (i = 0; i < W01_COASTER_COINS; i++) {
        coasterCoinMdl[i] = mbObjCreate(MP4_DATANUM(7 /* board.bin */, 9), NULL, FALSE);
        mbObjDispSet(coasterCoinMdl[i], FALSE);
        mbObjMotionSet(coasterCoinMdl[i], 0, HU3D_MOTATTR_LOOP);
        coasterCoinF[i] = 1; /* nothing to collect until placed */
    }
    id = MasuFlagFind(1, W01_FLAG_STATION_0, &prevPos);
    mbMasuLayerSet(1);
    for (i = 0, guard = 0; i < W01_COASTER_COINS && id > 0 && guard < 256; guard++) {
        MASU *masuP = mbMasuGet(id);

        if (masuP->linkNum == 0) {
            break;
        }
        id = masuP->linkTbl[0];
        if (!(masuP->mAttr & W01_FLAG_TRACK_COIN)) {
            prevPos = masuP->pos;
            continue;
        }
        {
            HuVecF dir;
            HuVecF pos;
            float angle;

            if (run >= 3) {
                side = mbRandMod(2);
                run = 0;
            }
            PSVECSubtract(&prevPos, &masuP->pos, &dir);
            angle = HuAtan(dir.z, dir.x) + (side ? 180.0f : 0.0f);
            pos.x = masuP->pos.x + 180.0f * mbSinDeg(angle);
            pos.y = masuP->pos.y + 80.0f;
            pos.z = masuP->pos.z + 180.0f * mbSinDeg(angle + 90.0f);
            mbObjPosSetV(coasterCoinMdl[i], &pos);
            mbObjDispSet(coasterCoinMdl[i], TRUE);
            coasterCoinF[i] = 0;
            prevPos = masuP->pos;
            i++;
            run++;
        }
    }
    mbMasuLayerSet(prevLayer);
}

static void CoasterCoinKill(void)
{
    int i;

    for (i = 0; i < W01_COASTER_COINS; i++) {
        if (coasterCoinMdl[i] != MB_MODEL_NONE) {
            mbObjKill(coasterCoinMdl[i]);
            coasterCoinMdl[i] = MB_MODEL_NONE;
        }
    }
}

/* Lean target: CPU leans toward the next coin within 400 units, a person steers with the stick
 * (MP4 CoasterStickRotGet). */
static float CoasterLeanTarget(void)
{
    int i;

    if (GwPlayer[coasterPlayer].comF) {
        for (i = 0; i < W01_COASTER_COINS; i++) {
            HuVecF coinPos;
            HuVecF d;

            if (coasterCoinF[i]) {
                continue;
            }
            mbObjPosGet(coasterCoinMdl[i], &coinPos);
            PSVECSubtract(&coinPos, &coasterPos, &d);
            if (PSVECMag(&d) <= 400.0f) {
                /* Which side of the car's heading the coin is on. */
                HuVecF fwd;
                float cross;

                PSVECSubtract(&coasterPos, &coasterPosOld, &fwd);
                cross = fwd.x * d.z - fwd.z * d.x;
                return cross > 0.0f ? -45.0f : 45.0f;
            }
        }
        return 0.0f;
    }
    return HuPadStkX[GwPlayer[coasterPlayer].padNo] * 0.625f;
}

/* MP4 CoasterCoinCheck: leaning past 27 degrees grabs a coin within 180 units of the rider's hand. */
static void CoasterCoinCheck(void)
{
    HuVecF hand;
    float lean = coasterRot.z;
    float side;
    int i;

    if (lean < 27.0f && lean > -27.0f) {
        return;
    }
    side = lean > 0.0f ? -1.0f : 1.0f;
    hand.x = coasterPos.x + side * 180.0f * mbSinDeg(coasterRot.y + 90.0f);
    hand.y = coasterPos.y + 120.0f;
    hand.z = coasterPos.z + side * 180.0f * mbSinDeg(coasterRot.y + 180.0f);
    for (i = 0; i < W01_COASTER_COINS; i++) {
        HuVecF coinPos;
        float dx;
        float dz;

        if (coasterCoinF[i]) {
            continue;
        }
        mbObjPosGet(coasterCoinMdl[i], &coinPos);
        dx = coinPos.x - hand.x;
        dz = coinPos.z - hand.z;
        if (dx * dx + dz * dz <= 180.0f * 180.0f) {
            coasterCoinF[i] = 1;
            mbObjDispSet(coasterCoinMdl[i], FALSE);
            mbPlayerCoinAdd(coasterPlayer, 1);
            break;
        }
    }
}

/* Chase camera (MP4 CoasterCameraObjUpdate, non-loop branch). */
static void CoasterCameraLookAt(MBCAMERA *cameraP)
{
    cameraP->eye = coasterCamPos;
    cameraP->center = coasterCamTarget;
    cameraP->up.x = 0.0f;
    cameraP->up.y = 1.0f;
    cameraP->up.z = 0.0f;
}

static void CoasterCameraUpdate(void)
{
    HuVecF d;
    HuVecF want;

    want.x = coasterPosOld.x;
    want.y = coasterPosOld.y + 200.0f;
    want.z = coasterPosOld.z;
    coasterCamTarget.x += (want.x - coasterCamTarget.x) * 0.08f;
    coasterCamTarget.y += (want.y - coasterCamTarget.y) * 0.08f;
    coasterCamTarget.z += (want.z - coasterCamTarget.z) * 0.08f;
    PSVECSubtract(&coasterPos, &coasterPosOld, &d);
    if (d.x != 0.0f || d.z != 0.0f) {
        float ay = atan2f(-d.x, -d.z);
        float ax = atan2f(d.y, sqrtf(d.x * d.x + d.z * d.z)) - 0.27925268f;

        if (coasterCamSpeed < 0.08f) {
            coasterCamSpeed += 0.00066666666f;
        }
        want.x = coasterCamTarget.x + 400.0f * sinf(ay) * cosf(ax);
        want.y = coasterCamTarget.y - 400.0f * sinf(ax);
        want.z = coasterCamTarget.z + 400.0f * cosf(ay) * cosf(ax);
        coasterCamPos.x += (want.x - coasterCamPos.x) * coasterCamSpeed;
        coasterCamPos.y += (want.y - coasterCamPos.y) * coasterCamSpeed;
        coasterCamPos.z += (want.z - coasterCamPos.z) * coasterCamSpeed;
    }
}

/* ---- Players on the track run ahead of the car (MP4 CoasterPlayerMan*) ----
 * Players standing beside the track (layer-0 flag 0x0001) when a run starts get their position
 * along the track. Once the car is within 900 units of track distance behind them they run
 * ahead of it along the rails and hop off at the exit space (flag 0x0040) at the far end. */

#define W01_FLAG_TRACK_EXIT 0x0040
#define W01_CHASE_NONE 0
#define W01_CHASE_WAIT 1
#define W01_CHASE_RUN 2
#define W01_CHASE_HOP 3
#define W01_CHASE_DONE 4

typedef struct {
    u8 mode;
    u8 hopTime;
    float trackDist; /* distance along the track from the start of the run */
    float time;      /* path-motion time of the player's position */
    HuVecF hopFrom;
} W01CHASE;

static W01CHASE coasterChase[GW_PLAYER_MAX];
static s16 coasterExitMasu;

/* The track exit (flag 0x40) nearest the station the run ends at. */
static s16 CoasterExitFind(s16 endStation)
{
    HuVecF endPos;
    float best = 1e12f;
    s16 found = 0;
    int i;
    int num = mbMasuRawNumGet();

    if (endStation <= 0) {
        return 0;
    }
    mbMasuPosGet(endStation, &endPos);
    for (i = 1; i <= num; i++) {
        if (mbMasuMAttrGet(i) & W01_FLAG_TRACK_EXIT) {
            HuVecF pos;
            float d;

            mbMasuPosGet(i, &pos);
            d = PSVECSquareDistance(&pos, &endPos);
            if (d < best) {
                best = d;
                found = (s16)i;
            }
        }
    }
    return found;
}

/* MP4 CoasterPlayerTimeInit: walk the path from the start until it passes within 150 units. */
static void CoasterChaseInit(int riderNo, BOOL reverse, s16 endStation)
{
    int playerNo;

    coasterExitMasu = CoasterExitFind(endStation);
    for (playerNo = 0; playerNo < GW_PLAYER_MAX; playerNo++) {
        W01CHASE *chase = &coasterChase[playerNo];
        HuVecF playerPos;
        HuVecF pos;
        HuVecF prev;
        float time = reverse ? coasterMaxTime : 0.0f;
        float dist = 0.0f;
        int guard;

        chase->mode = W01_CHASE_NONE;
        if (playerNo == riderNo || coasterExitMasu <= 0
            || !(mbMasuMAttrGet(GwPlayer[playerNo].masuId) & W01_FLAG_COASTER_ON_TRACK)) {
            continue;
        }
        mbPlayerPosGet(playerNo, &playerPos);
        CoasterPathPosGet(time, &prev);
        for (guard = 0; guard < 20000; guard++) {
            float dx;
            float dz;

            time += reverse ? -W01_COASTER_SPEED : W01_COASTER_SPEED;
            if (time < 0.0f || time > coasterMaxTime) {
                break;
            }
            CoasterPathPosGet(time, &pos);
            dist += PSVECDistance(&pos, &prev);
            prev = pos;
            dx = pos.x - playerPos.x;
            dz = pos.z - playerPos.z;
            if (dx * dx + dz * dz <= 150.0f * 150.0f) {
                chase->mode = W01_CHASE_WAIT;
                chase->trackDist = dist;
                chase->time = time;
                break;
            }
        }
        if (chase->mode == W01_CHASE_WAIT) {
            OSReport("[MP4-W01] coaster: player %d is on the track (%.0f units in)\n", playerNo, dist);
        }
    }
}

/* One frame of every chased player. Returns TRUE while any is still running. */
static BOOL CoasterChaseUpdate(BOOL reverse, BOOL carDoneF)
{
    BOOL busy = FALSE;
    HuVecF exitPos;
    int playerNo;

    if (coasterExitMasu > 0) {
        mbMasuPosGet(coasterExitMasu, &exitPos);
    }
    for (playerNo = 0; playerNo < GW_PLAYER_MAX; playerNo++) {
        W01CHASE *chase = &coasterChase[playerNo];

        switch (chase->mode) {
        case W01_CHASE_WAIT:
            busy = TRUE;
            if (carDoneF || chase->trackDist - coasterTime <= 900.0f) {
                HuVecF pos;

                mbPlayerPosGet(playerNo, &pos);
                mbPlayerRotYSet(playerNo, HuAtan(coasterPos.x - pos.x, coasterPos.z - pos.z));
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                omVibrate(playerNo, 12, 4, 2);
                chase->mode = W01_CHASE_RUN;
            }
            break;
        case W01_CHASE_RUN: {
            HuVecF prev;
            HuVecF pos;
            float dx;
            float dz;

            busy = TRUE;
            mbPlayerPosGet(playerNo, &prev);
            chase->time += reverse ? -W01_COASTER_SPEED : W01_COASTER_SPEED;
            if (chase->time < 0.0f) {
                chase->time = 0.0f;
            }
            if (chase->time > coasterMaxTime) {
                chase->time = coasterMaxTime;
            }
            CoasterPathPosGet(chase->time, &pos);
            if (pos.x != prev.x || pos.z != prev.z) {
                mbPlayerRotYSet(playerNo, HuAtan(pos.x - prev.x, pos.z - prev.z));
            }
            mbPlayerPosSetV(playerNo, &pos);
            dx = pos.x - exitPos.x;
            dz = pos.z - exitPos.z;
            if (dx * dx + dz * dz <= 400.0f * 400.0f || chase->time <= 0.0f
                || chase->time >= coasterMaxTime) {
                chase->hopFrom = pos;
                chase->hopTime = 0;
                mbPlayerRotYSet(playerNo, HuAtan(exitPos.x - pos.x, exitPos.z - pos.z));
                mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
                chase->mode = W01_CHASE_HOP;
            }
            break;
        }
        case W01_CHASE_HOP: {
            HuVecF pos;
            float w;

            busy = TRUE;
            chase->hopTime++;
            w = chase->hopTime / 20.0f;
            if (w > 1.0f) {
                w = 1.0f;
            }
            pos.x = chase->hopFrom.x + (exitPos.x - chase->hopFrom.x) * w;
            pos.y = chase->hopFrom.y + (exitPos.y - chase->hopFrom.y) * w + 120.0f * mbSinDeg(180.0f * w);
            pos.z = chase->hopFrom.z + (exitPos.z - chase->hopFrom.z) * w;
            mbPlayerPosSetV(playerNo, &pos);
            if (w >= 1.0f) {
                GwPlayer[playerNo].masuId = coasterExitMasu;
                mbPlayerMotIdleSet(playerNo);
                chase->mode = W01_CHASE_DONE;
                OSReport("[MP4-W01] coaster: player %d chased to space %d\n", playerNo, coasterExitMasu);
            }
            break;
        }
        default:
            break;
        }
    }
    return busy;
}

/* MP4 CoasterExec / CoasterLandExec: run the car from the host's station to the other one, with
 * riderNo on board (the paid ride: accelerates, coins, leaning) or empty (riderNo < 0: constant
 * speed). Returns the station the car arrives at. */
static s16 CoasterRun(int riderNo)
{
    BOOL reverse = (work->hostSide == 0); /* hostSide 0 runs the path motion backwards */
    s16 endMasu = MasuFlagFind(0, reverse ? W01_FLAG_STATION_1 : W01_FLAG_STATION_0, NULL);
    float time;
    int guard;
    BOOL carDoneF = FALSE;

    coasterPlayer = riderNo >= 0 ? riderNo : 0;
    OSReport("[MP4-W01] coaster ride start: %s %d\n", riderNo >= 0 ? "player" : "empty car, landed by",
        riderNo >= 0 ? riderNo : GwSystem.turnPlayerNo);
    coasterSpeed = (riderNo >= 0) ? 0.0f : W01_COASTER_SPEED;
    coasterAccel = (riderNo >= 0) ? 0.0f : W01_COASTER_SPEED;
    coasterTime = 0.0f;
    coasterRot.x = coasterRot.y = coasterRot.z = 0.0f;
    coasterCamSpeed = 0.0f;
    time = reverse ? coasterMaxTime : 0.0f;
    CoasterPathPosGet(time, &coasterPos);
    coasterPosOld = coasterPos;
    coasterCamTarget = coasterPos;
    mbCameraEyeGet(&coasterCamPos);
    CoasterChaseInit(riderNo, reverse, endMasu);
    if (riderNo >= 0) {
        CoasterCoinCreate();
        mbPlayerMotIdleSet(riderNo);
    }
    mbStatusDispSetAll(FALSE);
    mbCameraLookAtFuncSet(CoasterCameraLookAt);
    for (guard = 0; guard < 60 * 180; guard++) {
        HuVecF d;

        if (!carDoneF) {
            /* MP4 CoasterPathMotUpdate: accelerate to the cruising speed. */
            coasterAccel += 0.002f;
            if (coasterSpeed < W01_COASTER_SPEED) {
                coasterSpeed += coasterAccel;
            }
            if (coasterSpeed > W01_COASTER_SPEED) {
                coasterSpeed = W01_COASTER_SPEED;
            }
            time += reverse ? -coasterSpeed : coasterSpeed;
            if (time < 0.0f) {
                time = 0.0f;
            }
            if (time > coasterMaxTime) {
                time = coasterMaxTime;
            }
            coasterPosOld = coasterPos;
            CoasterPathPosGet(time, &coasterPos);
            PSVECSubtract(&coasterPos, &coasterPosOld, &d);
            coasterTime += PSVECMag(&d);
            if (d.x != 0.0f || d.z != 0.0f) {
                coasterRot.y = HuAtan(d.x, d.z);
                coasterRot.x = -HuAtan(d.y, sqrtf(d.x * d.x + d.z * d.z));
            }
            if (riderNo >= 0) {
                /* Lean toward the target at 5 degrees per frame. */
                float lean = CoasterLeanTarget() - coasterRot.z;

                coasterRot.z += lean > 5.0f ? 5.0f : (lean < -5.0f ? -5.0f : lean);
            }
            mbObjPosSetV(mapObjMdl[MAPOBJ_COASTER], &coasterPos);
            mbObjRotSetV(mapObjMdl[MAPOBJ_COASTER], &coasterRot);
            if (riderNo >= 0) {
                HuVecF seat = coasterPos;

                seat.y += 30.0f;
                mbPlayerPosSetV(riderNo, &seat);
                mbPlayerRotSetV(riderNo, &coasterRot);
                CoasterCoinCheck();
            }
            CoasterCameraUpdate();
            if ((reverse && time <= 0.0f) || (!reverse && time >= coasterMaxTime)) {
                carDoneF = TRUE;
            }
        }
        if (!CoasterChaseUpdate(reverse, carDoneF) && carDoneF) {
            break;
        }
        HuPrcVSleep();
    }
    OSReport("[MP4-W01] coaster run: %d frames, path max time %.1f, %.0f units\n", guard,
        coasterMaxTime, coasterTime);
    mbCameraLookAtFuncSet(NULL);
    if (riderNo >= 0) {
        CoasterCoinKill();
    }
    /* Arrive: the host moves to the other end and the car rests there. */
    work->hostSide ^= 1;
    CoasterCarRest();
    CoasterHostDispUpdate();
    mbStatusDispSetAll(TRUE);
    return endMasu;
}

/* The paid ride. Returns the station the rider gets off at. */
static s16 CoasterRide(int playerNo)
{
    s16 endMasu = CoasterRun(playerNo);
    HuVecF endPos;

    mbPlayerRotSet(playerNo, 0.0f, work->hostSide == 0 ? 90.0f : -90.0f, 0.0f);
    if (endMasu > 0) {
        mbMasuPosGet(endMasu, &endPos);
        mbPlayerPosSetV(playerNo, &endPos);
    }
    mbPlayerMotIdleSet(playerNo);
    mbCameraPlayerViewSetFast(playerNo, MB_CAMERA_VIEW_WALK);
    OSReport("[MP4-W01] coaster ride: player %d arrives at space %d (%d coins now)\n", playerNo,
        endMasu, mbPlayerCoinGet(playerNo));
    return endMasu;
}

/* MP4 CoasterLandEvent: landing on a coaster happening space sends the empty car around. */
static void CoasterLandRun(int playerNo)
{
    CoasterRun(-1);
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
}

/* MP4 CoasterHostComKeySet: ride toward the side the star is on, with at least 5 coins. */
static BOOL CoasterComWantsRide(int playerNo)
{
    int slot = starMasuId > 0 ? (int)MP4_MASU_STAR_SLOT(mbMasuMAttrGet(starMasuId)) : 0;
    BOOL nearSlot = (slot == 0 || slot == 1 || slot == 7);
    BOOL yes = (work->hostSide != 0) ? !nearSlot : nearSlot;

    if (getenv("MP4_W01_TEST_COASTER") != NULL) { /* test lever: computers always ride */
        yes = TRUE;
    }
    return yes && mbPlayerCoinGet(playerNo) >= 5;
}

/* MP4 CoasterHostExec + CoasterExec: the host's offer at the station. Returns the station the
 * rider ends at, or 0 when the player does not ride. */
static s16 CoasterStationExec(int playerNo, s16 stationId)
{
    s16 spotId = 0;
    MASU *masuP = mbMasuGet(stationId);
    s16 endId;
    int i;

    OSReport("[MP4-W01] coaster offer: player %d at station %d\n", playerNo, stationId);
    fflush(stdout); /* test tooling watches the log for this line */
    for (i = 0; i < masuP->linkNum; i++) {
        if (mbMasuMAttrGet(masuP->linkTbl[i]) & W01_FLAG_STAND_SPOT) {
            spotId = masuP->linkTbl[i];
        }
    }
    mbPlayerMotIdleSet(playerNo);
    mbWinCreateChoice(2, W01Mes(W01_MES_COASTER_ASK), -1, 0);
    if (GwPlayer[playerNo].comF) {
        if (CoasterComWantsRide(playerNo)) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        return 0;
    }
    if (spotId > 0) {
        mbPlayerMasuMoveTo(playerNo, spotId, TRUE);
        mbPlayerMotIdleSet(playerNo);
    }
    mbWinCreateChoice(2, W01Mes(W01_MES_COASTER_PAY), -1, 0);
    if (GwPlayer[playerNo].comF) {
        if (mbPlayerCoinGet(playerNo) >= 5) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    i = mbWinTopChoiceGet();
    if (i != 0 || mbPlayerCoinGet(playerNo) < 5) {
        mbWinCreate(2, W01Mes(i != 0 ? W01_MES_COASTER_BYE : W01_MES_COASTER_NOCOINS), -1);
        mbWinTopWait();
        if (spotId > 0) {
            mbPlayerMasuMoveTo(playerNo, stationId, TRUE);
            mbPlayerMotIdleSet(playerNo);
        }
        return 0;
    }
    for (i = 0; i < 5; i++) {
        mbPlayerCoinAdd(playerNo, -1);
        HuPrcSleep(6);
    }
    mbWinCreate(2, W01Mes(W01_MES_COASTER_THANKS), -1);
    mbWinTopWait();
    endId = CoasterRide(playerNo);
    return endId;
}

/* mbev_MasuMoveStartSet: called with the space about to be entered. */
static int W01MoveStart(int playerNo, s16 nextId)
{
    u32 attr = mbMasuMAttrGet(nextId);

    if (attr & (W01_FLAG_CUP_CENTER_R | W01_FLAG_CUP_CENTER_L)) {
        cupSide = (attr & W01_FLAG_CUP_CENTER_R) ? 0 : 1;
        cupCenter = nextId;
        mbPlayerMoveHookSet(playerNo, CupRide);
    }
    return 0;
}

/* mbev_MasuMoveEndSet: called with the space just entered. After a cup ride the player stands
 * on the exit, so continue from there instead of the turntable centre. */
static int W01MoveEnd(int playerNo, s16 id)
{
    u32 attr = mbMasuMAttrGet(id);

    /* The coaster station where the host stands (MP4 WalkEvent, flags 0x3000). */
    if ((work->hostSide == 0 && (attr & W01_FLAG_STATION_0))
        || (work->hostSide != 0 && (attr & W01_FLAG_STATION_1))) {
        s16 endId = CoasterStationExec(playerNo, id);

        if (endId > 0) {
            GwPlayer[playerNo].masuId = endId;
        }
        return 0;
    }
    if (cupExitPending[playerNo] > 0
        && (mbMasuMAttrGet(id) & (W01_FLAG_CUP_CENTER_R | W01_FLAG_CUP_CENTER_L))) {
        GwPlayer[playerNo].masuId = cupExitPending[playerNo];
        cupExitPending[playerNo] = 0;
    }
    return 0;
}

/* mbev_MasuHatenaSet: happening spaces. */
static int W01MasuHatena(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);

    if (attr & W01_FLAG_CUP_SWITCH) {
        OSReport("[MP4-W01] cup switch at space %d by player %d\n", masuId, playerNo);
        CupSwitchExec(playerNo, masuId);
    } else if (attr & W01_FLAG_COASTER_LAND) {
        CoasterLandRun(playerNo);
    }
    return TRUE;
}

/* ---- Board setup ---- */

static void MapObjCreate(void)
{
    int i;
    int j;

    for (i = 0; i < MAPOBJ_MAX; i++) {
        const W01MAPOBJ *obj = &mapObjTbl[i];
        BOOL hostF = (i >= MAPOBJ_HOST1 && i <= MAPOBJ_HOST4);
        HuVecF pos = obj->pos;
        HuVecF rot = obj->rot;
        HuVecF scale = obj->scale;

        mapObjMdl[i] = mbObjCreate(obj->dataNum, hostF ? hostMotTbl : NULL, FALSE);
        mbObjPosSetV(mapObjMdl[i], &pos);
        mbObjRotSetV(mapObjMdl[i], &rot);
        mbObjScaleSetV(mapObjMdl[i], &scale);
    }
    for (i = 0; i < 4; i++) {
        mbObjMotionSet(mapObjMdl[hostMapObj[i]], 1, HU3D_MOTATTR_LOOP);
    }
    /* MP4 MapObjDispSet */
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_MAP1], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_MAP2], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_MAP3], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_ROCKET1], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_ROCKET2], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_ROCKET3], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_SPACEAMIDA_LIGHTEFF], FALSE);
    mbObjMotionSet(mapObjMdl[MAPOBJ_SPACEAMIDA], 0, 0);
    mbObjMotionSpeedSet(mapObjMdl[MAPOBJ_SPACEAMIDA], 0.0f);
    mbObjMotionSet(mapObjMdl[MAPOBJ_SPACEAMIDA_LAMP1], 0, HU3D_MOTATTR_LOOP);
    mbObjMotionSet(mapObjMdl[MAPOBJ_SPACEAMIDA_LAMP2], 0, HU3D_MOTATTR_LOOP);
    mbObjHookSet(mapObjMdl[MAPOBJ_SPACEAMIDA], "amida_ban_07-sirenr", mapObjMdl[MAPOBJ_SPACEAMIDA_LAMP1]);
    mbObjHookSet(mapObjMdl[MAPOBJ_SPACEAMIDA], "amida_ban_07-sirenl", mapObjMdl[MAPOBJ_SPACEAMIDA_LAMP2]);
    mbObjDispSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM], FALSE);
    mbObjDispSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_LIGHT], FALSE);
    mbObjMotionSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_UP], 0, 0);
    mbObjMotionSpeedSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_UP], 0.0f);
    mbObjMotionSet(mapObjMdl[MAPOBJ_ROUNDITEM_BORDER], 0, 0);
    mbObjMotionSpeedSet(mapObjMdl[MAPOBJ_ROUNDITEM_BORDER], 0.0f);
    mbObjMotionSet(mapObjMdl[MAPOBJ_ROUNDITEM], 0, HU3D_MOTATTR_LOOP);
    mbObjMotionSet(mapObjMdl[MAPOBJ_ROUNDITEM_UMA], 0, HU3D_MOTATTR_LOOP);
    mbObjMotionSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_DENSYOKU], 0, HU3D_MOTATTR_LOOP);
    mbObjHookSet(mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_UP], "m_goraund_01-flag1",
        mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_DENSYOKU]);
    /* MP4 CupInit: cups and arrows ride the two turntables. */
    for (i = 0; i < 2; i++) {
        s16 dish = mapObjMdl[i == 0 ? MAPOBJ_CUPR_DISH : MAPOBJ_CUPL_DISH];

        mbObjMotionSet(dish, 0, HU3D_MOTATTR_LOOP);
        for (j = 0; j < 4; j++) {
            s16 cup = mapObjMdl[cupMapObj[i][j]];

            mbObjHookSet(dish, cupHookName[j], cup);
            mbObjMotionSet(cup, 0, HU3D_MOTATTR_LOOP);
            mbObjRotSet(cup, 0.0f, (float)mbRandMod(360), 0.0f);
        }
    }
}

static void MasuTypesApply(void)
{
    int i;
    int num = mbMasuRawNumGet();

    for (i = 1; i <= num; i++) {
        if (mbMasuMAttrGet(i) & MP4_MASU_TAG_MUSHROOM) {
            mbMasuTypeSet(i, MASU_TYPE_MP4_CUSTOM);
        }
    }
}

static void W01Create(void)
{
    HuAudSndGrpSetSet(MSM_GRP_BRD01);
    work = (W01WORK *)GwSystem.boardWork;
    mbObjDirSet(W01_DIR, W01_DIR); /* one model set for day and night */
    mbMasuInit(W01_DIR);           /* file 0: MP4 space file, converted at load */
    MasuTypesApply();
    /* MP4's junction mask (BoardJunctionMaskSet 0xC000 | 0x3000) kept walkers off the turntable
     * centres and coaster stations so its walk events could take over. Here walking enters them and
     * the move hooks take over instead (cup ride, coaster offer); it only skips MP4's non-walkable
     * spaces. */
    mbBranchMAttrSet(MP4_MASU_NOWALK_MASK);

    bgMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 1), NULL, FALSE);
    mbObjAttrSet(bgMdl, HU3D_MOTATTR_LOOP);
    fgMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 2), NULL, FALSE);
    mbObjAttrSet(fgMdl, HU3D_MOTATTR_LOOP);
    if (mbSaveNewF) {
        memset(work, 0, sizeof(W01WORK));
    }
    MapObjCreate();
    CoasterInit();

    mbScrollInit(0);                    /* free camera without collision bounds (no MP4 data) */
    mbCapThrowColCreate(MB_MODEL_NONE); /* orb throws skip the collision test (no MP4 data) */

    if (mbSaveNewF) {
        StarOrderShuffle();
    }
    StarMasuActivate();
    mbStarMoveHookSet(StarMove);
    mbev_MasuMp4CustomSet(MushroomMasuExec);
    CupArrowSet(0);
    CupArrowSet(1);
    mbev_MasuMoveStartSet(W01MoveStart);
    mbev_MasuMoveEndSet(W01MoveEnd);
    mbev_MasuHatenaSet(W01MasuHatena);

    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    mbOpeningViewSet(&openingRot, &boardCenter, 9000.0f);
    mbMapCameraSet(NULL, &boardCenter, 12000.0f);
    HuDataDirClose(W01_DIR);
}

static void W01Kill(void)
{
}

static void ObjectSetup(void)
{
    GWPartySet(TRUE);
    mbObjectSetup(0, W01Create, W01Kill); /* board slot 0's engine tables for now */
}

/* Overlay entry points (src/os/dll_bridge.c MP4_MODULE_DLLS); the bridge defines mp4w01_ctors. */
extern const VoidFunc mp4w01_ctors[];

int mp4w01_prolog(void)
{
    const VoidFunc *ctors = mp4w01_ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void mp4w01_epilog(void)
{
}
