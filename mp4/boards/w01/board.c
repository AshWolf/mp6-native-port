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
#include "game/board/comchoice.h"
#include "game/board/effect.h"
#include "game/board/status.h" /* mbStatusDispSetAll */
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "messdir_enum.h"
#include "msm_grp.h"
#include "msm_se.h"
#include "string.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "mp4_data.h"
#include "mp6_events.h" /* test harness events: w01.rocket, w01.merrygo */
#include "../../../src/mp4/mp4_board.h"
#include "../../../src/mp4/mp4_music.h" /* MP4 MusyX songs as stream ids */
#include "../../../src/mp4/mp4_board_sfx.h" /* MP4's own sound effects for the events */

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
extern int mbCapObjCreate(int capsuleNo, BOOL flag);
extern void mbCapObjKill(int objId);
/* game/board/guide.h declares this but clashes with object.h. It returns float, so calling it
 * undeclared (implicit int) reads garbage: every arc and orbit used to get junk heights. */
extern float mbSinDeg(float deg);
extern void mbMusBoardOverrideSet(int dayMusId, int nightMusId); /* board/audio.c MOD patch */
typedef void (*MBHOOK)(void);
extern void mbObjectSetup(s32 boardNo, MBHOOK boardInit, MBHOOK boardClose); /* board/board.c */
extern int mbCapThrowColCreate(int dataNum);                                  /* board/capsule.c */
extern void mbScrollInit(int dataNum);                                        /* board/scroll.c */
extern void mbMapCameraSet(const HuVecF *rot, const HuVecF *pos, float zoom); /* board/scroll.c */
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
static HUPROCESS *w01SfxTestProc; /* MP4_W01_TEST_SFX sound check */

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
    w01SfxTestProc = NULL;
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

/* ---- Sound effects ---- */

/* MP4's own sound effects for the events: the ids MP4's w01Dll (main.c, mg_coin.c, mg_item.c)
 * passed to HuAudFXPlay, from the board's group set (MSM_GRPSET_BD1: group 19) and MP4's base
 * groups (coins, item get), played through MP4's sound manager (src/mp4/mp4_board_sfx.c). MP4
 * played them all non-positionally. Without MP4's sound bank the events fall back to MP6's
 * nearest sound (W01Se's mp6Id; -1 for none). */
#define W01_SE_COIN_GET 0x007        /* a coin caught: rocket coin rain, coaster coins */
#define W01_SE_COIN_PAY 0x00E        /* one coin of a fee (MP4's coaster fee) */
#define W01_SE_COIN_PAID 0x00F       /* after the fee */
#define W01_SE_COASTER_END 0x401     /* the ride is over (MP4 CoasterExit) */
#define W01_SE_COASTER_GO 0x402      /* fee paid, off to the car */
#define W01_SE_CUP_ARROW 0x403       /* a turntable's arrow turns (MP4 CupExec) */
#define W01_SE_ROCKET_LAUNCH_A 0x406 /* lift-off (two layers) */
#define W01_SE_ROCKET_LAUNCH_B 0x407
#define W01_SE_ROCKET_IDLE 0x408     /* rocket idling, from the timer to lift-off (loops) */
#define W01_SE_MERRYGO_HIT 0x40A     /* the ring stops: the winning panel lights */
#define W01_SE_COASTER_RIDE 0x40C    /* the car running with a rider (loops) */
#define W01_SE_MERRYGO_UP_A 0x40D    /* the prize panels rise (two layers) */
#define W01_SE_MERRYGO_UP_B 0x40E
#define W01_SE_MERRYGO_DOWN 0x40F    /* the prize panels go back down */
#define W01_SE_CUP_SPIN 0x410        /* a turntable carrying a rider (loops) */
#define W01_SE_COASTER_EMPTY 0x412   /* the empty car going round (loops) */
#define W01_SE_COASTER_START 0x413   /* the ride starts */
#define W01_SE_ROCKET_TOP 0x332      /* the rocket reaches its column (board common) */
#define W01_SE_ITEM_APPEAR 0x310     /* the prize appears over the panel (board common) */
#define W01_SE_ITEM_GLOW 0x35F       /* the prize hovering (loops) */
#define W01_SE_ITEM_TAKE 0x30D       /* the prize goes to the player */
#define W01_JINGLE_ITEM_GET 2        /* MP4's item-get jingle (HuAudSStreamPlay) */

static const int w01SfxGrp[] = { MP4_GRP_BD1_MUS, MP4_GRP_BD1_SE }; /* MSM_GRPSET_BD1, songs first */

static int W01Se(const char *tag, int mp4Id, int mp6Id)
{
    /* MP6's sound only without MP4 sound. An MP4 effect MusyX refuses (no free voice: MP4's bank
     * gives the fee's coin sound one voice) just doesn't play, as with MP4's own HuAudFXPlay. */
    if (!Mp4BoardSfxReady()) {
        if (mp6Id >= 0) {
            mbAudFXPlay(mp6Id);
        }
        return 0;
    }
    return Mp4BoardSfxPlay(tag, mp4Id);
}

/* Test lever MP4_W01_TEST_SFX: a sound check a few seconds after the board loads -- every effect
 * above in turn, about a second each, with MP6's own coin sounds after MP4's for comparison.
 * MP4_W01_TEST_SFX=quiet mutes the music meanwhile (stream master volume), to measure levels. */
static void W01SfxTestExec(void)
{
    /* Negative entries are MP6 sounds, -(id + 1): its coin get and coin loss, for comparison. The
     * two loudest effects come first and again last, away from MP6's own board-opening sounds. */
    static const int tbl[] = { W01_SE_COASTER_EMPTY, W01_SE_CUP_ARROW, W01_SE_COIN_GET, -(MSM_SE_CMN_08 + 1),
        W01_SE_COIN_PAY, -(MSM_SE_CMN_15 + 1), W01_SE_COIN_PAID, W01_SE_COASTER_GO, W01_SE_COASTER_START,
        W01_SE_COASTER_RIDE, W01_SE_COASTER_END, W01_SE_COASTER_EMPTY, W01_SE_CUP_ARROW, W01_SE_CUP_SPIN,
        W01_SE_ROCKET_IDLE, W01_SE_ROCKET_LAUNCH_A, W01_SE_ROCKET_LAUNCH_B, W01_SE_ROCKET_TOP,
        W01_SE_MERRYGO_UP_A, W01_SE_MERRYGO_UP_B, W01_SE_MERRYGO_HIT, W01_SE_ITEM_APPEAR, W01_SE_ITEM_GLOW,
        W01_SE_ITEM_TAKE, W01_SE_MERRYGO_DOWN, W01_SE_COASTER_EMPTY, W01_SE_CUP_ARROW };
    const char *mode = getenv("MP4_W01_TEST_SFX");
    BOOL quietF = mode != NULL && strcmp(mode, "quiet") == 0;
    int i;

    HuPrcSleep(4 * 60);
    if (quietF) {
        msmStreamSetMasterVolume(0);
    }
    for (i = 0; i < (int)(sizeof(tbl) / sizeof(tbl[0])); i++) {
        int seNo;

        if (tbl[i] < 0) {
            OSReport("[MP4SFX] w01 test: MP6 se=%d for comparison\n", -tbl[i] - 1);
            mbAudFXPlay(-tbl[i] - 1);
            HuPrcSleep(66);
            continue;
        }
        seNo = W01Se("test", tbl[i], -1);
        HuPrcSleep(60);
        Mp4BoardSfxStop(seNo, 0); /* the looping ones */
        HuPrcSleep(6);
    }
    if (quietF) {
        msmStreamSetMasterVolume(127);
    }
    OSReport("[MP4SFX] w01 test: done\n");
    w01SfxTestProc = NULL;
    HuPrcEnd();
}

/* ---- Mushroom space: land on it to get an orb (shared: Mp4OrbGiftMasuExec, src/mp4/mp4_board.c) ---- */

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
    W01Se("cup.arrow", W01_SE_CUP_ARROW, -1);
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
    int spinSe;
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
    spinSe = W01Se("cup.spin", W01_SE_CUP_SPIN, -1); /* MP4 CupObjJumpWait */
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
    Mp4BoardSfxStop(spinSe, 0); /* MP4 CupObjRotate */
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

/* ---- Text: MP4's own lines from the MP4 disc (Mp4MessGet, src/mp4/mp4_board.c). The group is
 * the file's group index, one more than the MAKE_MESSID directory in MP4's w01 code. ---- */

#define W01_MES_MERRYGO 11 /* MP4 MAKE_MESSID(10, n): Merry-Go-Round */
#define W01_MES_ROCKET 12  /* MP4 MAKE_MESSID(11, n): Space Rocket */
#define W01_MES_COASTER 14 /* MP4 MAKE_MESSID(13, n): Roller Coaster */

/* Lines MP4 never needed: the fee for the attractions MP4 reserved for Mini Mushroom players. */
#define W01_TEXT_MAX 160
enum { W01_MES_FEE_ROCKET, W01_MES_FEE_MERRYGO, W01_MES_FEE_SHORT, W01_MES_MAX };
static const char *w01MesAscii[W01_MES_MAX] = {
    "One go costs 5 coins.\n{Play___|Don't play",
    "One go costs 10 coins.\n{Play___|Don't play",
    "Sorry, you're short on coins.\nPlease come again!#",
};
static char w01MesBuf[W01_MES_MAX][W01_TEXT_MAX];

static u32 W01Mes(int no)
{
    if (w01MesBuf[no][0] == 0) {
        Mp4TextEncode(w01MesBuf[no], w01MesAscii[no]);
    }
    return (u32)(uintptr_t)w01MesBuf[no]; /* image address: above MP6_MESSNUM_ENCODED_MAX */
}

/* MP4's own music for this board, from sound/mpgcsnd.msm through MusyX (src/mp4/mp4_music.c):
 * the theme (MP4 boardMusTbl[0], song 0xD) and the event tunes MP4 started on board music channel
 * 1 (w01Dll mg_item.c 0xE, mg_coin.c 0xF, main.c 0x10). Set one to -1 to keep the board theme
 * playing through that event instead. */
#define W01_MUS_THEME (MP4_MUS_STREAM_BASE + 0x0D)
#define W01_MUS_MERRYGO (MP4_MUS_STREAM_BASE + 0x0E)
#define W01_MUS_ROCKET (MP4_MUS_STREAM_BASE + 0x0F)
#define W01_MUS_COASTER (MP4_MUS_STREAM_BASE + 0x10)

static void W01MusPlay(int chan, int musId)
{
    if (musId >= 0) {
        mbMusPauseFadeOut(0, TRUE, 1000);
        mbMusPlay(chan, musId, 127, 0);
    }
}

static void W01MusResume(int musId)
{
    if (musId >= 0) {
        mbMusPauseFadeOut(0, FALSE, 1000);
    }
}

static void W01MusFadeOut(int chan)
{
    if (mbMusCheck(chan)) {
        mbMusFadeOut(chan);
    }
}

/* Pays num coins one at a time, like MP4's coaster fee. */
static void W01CoinsPay(int playerNo, int num)
{
    int i;

    for (i = 0; i < num; i++) {
        mbPlayerCoinAdd(playerNo, -1);
        W01Se("fee", W01_SE_COIN_PAY, MSM_SE_CMN_15);
        HuPrcSleep(6);
    }
    W01Se("fee", W01_SE_COIN_PAID, -1);
}

/* 2-choice fee prompt for the attractions. Returns TRUE once the player has paid. */
static BOOL W01FeeAsk(int playerNo, int feeMes, int fee, int byeGroup, int byeNo, BOOL comWantsF)
{
    mbWinCreateChoice(2, W01Mes(feeMes), -1, 0);
    if (GwPlayer[playerNo].comF) {
        if (comWantsF && mbPlayerCoinGet(playerNo) >= fee) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        mbWinCreate(2, Mp4MessGet(byeGroup, byeNo), -1);
        mbWinTopWait();
        return FALSE;
    }
    if (mbPlayerCoinGet(playerNo) < fee) {
        mbWinCreate(2, W01Mes(W01_MES_FEE_SHORT), -1);
        mbWinTopWait();
        return FALSE;
    }
    W01CoinsPay(playerNo, fee);
    return TRUE;
}

/* The space linked from an event space that the player stands on during the event. */
static s16 W01StandSpotGet(s16 masuId)
{
    MASU *masuP = mbMasuGet(masuId);
    int i;

    for (i = 0; i < masuP->linkNum; i++) {
        if (mbMasuMAttrGet(masuP->linkTbl[i]) & 0x02000000) {
            return masuP->linkTbl[i];
        }
    }
    return 0;
}

/* MP4 SpaceAmidaAngleGet / RoundItemAngleGet: facing angle (degrees) of a direction. */
static float W01AngleGet(const HuVecF *dir)
{
    float angle;

    if (dir->x == 0.0f && dir->z == 0.0f) {
        return -1.0f;
    }
    angle = HuAtan(dir->x, dir->z);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

/* ---- Space Rocket (MP4 w01 SpaceAmidaEvent + mg_coin.c) ----
 * Walking past the rocket stand offers the game for 5 coins. Three rockets sit at the bottom of a
 * ladder ("amida") board with one of three random maps. Within 5 seconds the player picks a rocket
 * with left/right and A; it launches up the ladder and lands on 5 (left), 20 (centre) or 10 (right)
 * coins, which rain down on the player. In MP4 only Mini Mushroom players could reach it. */

#define W01_FLAG_ROCKET 0x00200000
#define W01_FLAG_MERRYGO 0x00400000
#define W01_ROCKET_FEE 5
#define W01_MERRYGO_FEE 10

typedef struct {
    HuVecF pos; /* relative to the rocket board model */
    float len;  /* length of the segment to the next point; 0 ends the path */
} W01ROCKETPT;

static const W01ROCKETPT rocketMap[3][3][15] = {
    { { { { -50.0f, -12.0f, 0.0f }, 75.0f }, { { -50.0f, 63.0f, 0.0f }, 50.0f }, { { 0.0f, 63.0f, 0.0f }, 25.0f },
          { { 0.0f, 88.0f, 0.0f }, 50.0f }, { { 50.0f, 88.0f, 0.0f }, 87.5f }, { { 50.0f, 175.5f, 0.0f }, 0.0f } },
        { { { 0.0f, -12.0f, 0.0f }, 75.0f }, { { 0.0f, 63.0f, 0.0f }, 50.0f }, { { -50.0f, 63.0f, 0.0f }, 50.0f },
            { { -50.0f, 113.0f, 0.0f }, 50.0f }, { { 0.0f, 113.0f, 0.0f }, 50.0f }, { { 0.0f, 163.0f, 0.0f }, 50.0f },
            { { -50.0f, 163.0f, 0.0f }, 12.5f }, { { -50.0f, 175.5f, 0.0f }, 0.0f } },
        { { { 50.0f, -12.0f, 0.0f }, 100.0f }, { { 50.0f, 88.0f, 0.0f }, 50.0f }, { { 0.0f, 88.0f, 0.0f }, 25.0f },
            { { 0.0f, 113.0f, 0.0f }, 50.0f }, { { -50.0f, 113.0f, 0.0f }, 50.0f }, { { -50.0f, 163.0f, 0.0f }, 50.0f },
            { { 0.0f, 163.0f, 0.0f }, 50.0f }, { { 0.0f, 213.0f, 0.0f }, 0.0f } } },
    { { { { -50.0f, -12.0f, 0.0f }, 125.0f }, { { -50.0f, 113.0f, 0.0f }, 50.0f }, { { 0.0f, 113.0f, 0.0f }, 25.0f },
          { { 0.0f, 138.0f, 0.0f }, 50.0f }, { { 50.0f, 138.0f, 0.0f }, 37.5f }, { { 50.0f, 175.5f, 0.0f }, 0.0f } },
        { { { 0.0f, -12.0f, 0.0f }, 75.0f }, { { 0.0f, 63.0f, 0.0f }, 50.0f }, { { 50.0f, 63.0f, 0.0f }, 75.0f },
            { { 50.0f, 138.0f, 0.0f }, 50.0f }, { { 0.0f, 138.0f, 0.0f }, 25.0f }, { { 0.0f, 163.0f, 0.0f }, 50.0f },
            { { -50.0f, 163.0f, 0.0f }, 12.5f }, { { -50.0f, 175.5f, 0.0f }, 0.0f } },
        { { { 50.0f, -12.0f, 0.0f }, 75.0f }, { { 50.0f, 63.0f, 0.0f }, 50.0f }, { { 0.0f, 63.0f, 0.0f }, 50.0f },
            { { 0.0f, 113.0f, 0.0f }, 50.0f }, { { -50.0f, 113.0f, 0.0f }, 50.0f }, { { -50.0f, 163.0f, 0.0f }, 50.0f },
            { { 0.0f, 163.0f, 0.0f }, 50.0f }, { { 0.0f, 213.0f, 0.0f }, 0.0f } } },
    { { { { -50.0f, -12.0f, 0.0f }, 100.0f }, { { -50.0f, 88.0f, 0.0f }, 50.0f }, { { 0.0f, 88.0f, 0.0f }, 50.0f },
          { { 0.0f, 138.0f, 0.0f }, 50.0f }, { { -50.0f, 138.0f, 0.0f }, 37.5f }, { { -50.0f, 175.5f, 0.0f }, 0.0f } },
        { { { 0.0f, -12.0f, 0.0f }, 75.0f }, { { 0.0f, 63.0f, 0.0f }, 50.0f }, { { 50.0f, 63.0f, 0.0f }, 100.0f },
            { { 50.0f, 163.0f, 0.0f }, 50.0f }, { { 0.0f, 163.0f, 0.0f }, 50.0f }, { { 0.0f, 213.0f, 0.0f }, 0.0f } },
        { { { 50.0f, -12.0f, 0.0f }, 75.0f }, { { 50.0f, 63.0f, 0.0f }, 50.0f }, { { 0.0f, 63.0f, 0.0f }, 25.0f },
            { { 0.0f, 88.0f, 0.0f }, 50.0f }, { { -50.0f, 88.0f, 0.0f }, 50.0f }, { { -50.0f, 138.0f, 0.0f }, 50.0f },
            { { 0.0f, 138.0f, 0.0f }, 25.0f }, { { 0.0f, 163.0f, 0.0f }, 50.0f }, { { 50.0f, 163.0f, 0.0f }, 12.5f },
            { { 50.0f, 175.5f, 0.0f }, 0.0f } } },
};
/* Coins at the top of each column, per map (MP4 spaceAmidaCoinNumTbl): the CPU aims for 20. */
static const u8 rocketCoinTbl[3][3] = { { 10, 5, 20 }, { 10, 5, 20 }, { 5, 20, 10 } };
static const HuVecF rocketEffPos[3] = { { -50.0f, 238.0f, 0.0f }, { 0.0f, 275.5f, 0.0f }, { 50.0f, 238.0f, 0.0f } };

static HuVecF rocketBoardPos;   /* rocket board model position */
static s16 rocketMdl[3];        /* the three rockets (map objects) */
static int rocketSel;           /* rocket under the cursor / chosen */
static float rocketFlameSize;   /* exhaust strength 0..1, read by the particle hook */
static float rocketGroundY;

static float RocketMapLenGet(const W01ROCKETPT *map)
{
    float len = 0.0f;
    int i;

    for (i = 0; i < 15 && map[i].len != 0.0f; i++) {
        len += map[i].len;
    }
    return len;
}

/* MP4 SpaceAmidaPlayerRotAdd: turn the player toward target by up to step degrees (0 = at once).
 * Returns TRUE once facing it. */
static BOOL RocketPlayerTurn(int playerNo, const HuVecF *target, float step)
{
    HuVecF pos;
    HuVecF dir;
    float want;
    float rotY;
    float diff;

    mbPlayerPosGet(playerNo, &pos);
    PSVECSubtract(target, &pos, &dir);
    dir.y = 0.0f;
    want = W01AngleGet(&dir);
    if (want < 0.0f) {
        return TRUE;
    }
    rotY = mbPlayerRotYGet(playerNo);
    diff = want - rotY;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (step == 0.0f || (diff <= step && diff >= -step)) {
        rotY = want;
    } else {
        rotY += diff > 0.0f ? step : -step;
    }
    mbPlayerRotYSet(playerNo, rotY);
    return rotY == want;
}

/* Exhaust particles (MP4 SpaceAmidaEffParticleHook): sparks shoot down from the chosen rocket,
 * bounce on the ground and fade from orange to black. */
static void RocketFlameHook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *dataP;
    HuVecF pos;
    int i;
    int j;

    mbObjPosGet(rocketMdl[rocketSel], &pos);
    if (particleP->work == NULL) {
        for (i = 0, dataP = particleP->data; i < particleP->maxCnt; i++, dataP++) {
            dataP->scale = 0.0f;
        }
        particleP->work = (void *)1;
    }
    if (rocketFlameSize > 0.0f) {
        for (i = 0; i < 80.0f * rocketFlameSize; i++) {
            for (j = 0, dataP = particleP->data; j < particleP->maxCnt; j++, dataP++) {
                if (dataP->scale == 0.0f) {
                    break;
                }
            }
            if (j == particleP->maxCnt) {
                break;
            }
            {
                float size = (-15.0f + 30.0f * mbParticleRandF()) * rocketFlameSize;

                dataP->vel.x = pos.x + size;
                dataP->vel.y = pos.y;
                dataP->vel.z = pos.z;
                dataP->accel.x = 255.0f;
                dataP->accel.y = 155.0f;
                dataP->accel.z = 55.0f;
                dataP->color.a = 0xFF;
                dataP->speedDecay = 0.0f;
                dataP->colorIdx = rocketFlameSize * (-3.0f + 2.0f * (fabsf(size) / 15.0f));
                dataP->scaleBase = 0.0f;
                dataP->scale = 7.3f;
            }
        }
    }
    for (i = 0, dataP = particleP->data; i < particleP->maxCnt; i++, dataP++) {
        if (dataP->scale == 0.0f) {
            continue;
        }
        dataP->pos = dataP->vel;
        dataP->vel.x += dataP->speedDecay;
        dataP->vel.y += dataP->colorIdx;
        dataP->vel.z += dataP->scaleBase;
        if (dataP->vel.y <= rocketGroundY) {
            float angle;

            dataP->vel.y = rocketGroundY;
            dataP->colorIdx = -dataP->colorIdx - 0.3f;
            if (dataP->colorIdx < 0.0f) {
                dataP->colorIdx = 0.0f;
            }
            angle = 80.0f * (2.0f * ((pos.x - dataP->vel.x) / 15.0f) - mbParticleRandF());
            dataP->speedDecay = 8.0f * mbSinDeg(angle);
            dataP->scaleBase = 8.0f * mbSinDeg(angle + 90.0f);
        }
        dataP->colorIdx -= 0.35f;
        dataP->accel.x = dataP->accel.x > 25.5f ? dataP->accel.x - 25.5f : 0.0f;
        dataP->accel.y = dataP->accel.y > 36.42857f ? dataP->accel.y - 36.42857f : 0.0f;
        dataP->accel.z = dataP->accel.z > 63.75f ? dataP->accel.z - 63.75f : 0.0f;
        dataP->color.r = (u8)dataP->accel.x;
        dataP->color.g = (u8)dataP->accel.y;
        dataP->color.b = (u8)dataP->accel.z;
        if (dataP->color.r == 0 && dataP->color.g == 0 && dataP->color.b == 0) {
            dataP->scale = 0.0f;
        }
    }
}

/* MP4 SpaceAmidaComChoiceSet / SpaceAmidaComInputGet. */
typedef struct {
    int choice;
    int delay;
    int moves;
} W01ROCKETCOM;

static void RocketComInit(W01ROCKETCOM *com, int playerNo, int mapNo)
{
    static const u16 chance[] = { 20, 60, 120, 190 };
    int diff = GwPlayer[playerNo].comDif;
    int i;

    if (diff < 0 || diff > 3) {
        diff = 1;
    }
    com->choice = mbRandMod(3);
    if (mbRandMod(256) < chance[diff]) {
        for (i = 0; i < 3; i++) {
            if (rocketCoinTbl[mapNo][i] == 20) {
                com->choice = i;
            }
        }
    }
    com->delay = mbRandMod(20) + 20;
    com->moves = 0;
}

static void RocketComInput(W01ROCKETCOM *com, u16 *stk, u16 *btn)
{
    *stk = *btn = 0;
    if (com->delay > 0) {
        com->delay--;
        return;
    }
    if (com->moves >= 4 || mbRandMod(2)) {
        if (com->choice == rocketSel) {
            *btn |= PAD_BUTTON_A;
        } else {
            *stk |= (com->choice < rocketSel) ? PAD_BUTTON_LEFT : PAD_BUTTON_RIGHT;
        }
        com->delay = mbRandMod(10) + 10;
    } else {
        com->moves++;
        com->delay = mbRandMod(10) + 20;
        if (rocketSel == 0) {
            *stk |= PAD_BUTTON_RIGHT;
        } else if (rocketSel == 2) {
            *stk |= PAD_BUTTON_LEFT;
        } else {
            *stk |= mbRandMod(2) ? PAD_BUTTON_LEFT : PAD_BUTTON_RIGHT;
        }
    }
}

static void RocketExec(int playerNo, s16 masuId)
{
    s16 boardMdl = mapObjMdl[MAPOBJ_SPACEAMIDA];
    s16 mapMdl[3] = { mapObjMdl[MAPOBJ_SPACEAMIDA_MAP1], mapObjMdl[MAPOBJ_SPACEAMIDA_MAP2],
        mapObjMdl[MAPOBJ_SPACEAMIDA_MAP3] };
    s16 spotId = W01StandSpotGet(masuId);
    s16 smokeMdl;
    s16 effMdl;
    s16 coinMdl[20];
    HU3D_MODELID flameMdl = HU3D_MODELID_NONE;
    ANIMDATA *flameAnim = NULL;
    HuVecF camRot = { 0.0f, 0.0f, 0.0f };
    HuVecF camOfs = { 0.0f, 170.0f, 0.0f };
    HuVecF pos;
    HuVecF rocketPos;
    HuVecF smokeScale;
    HuVecF smokeVel;
    float rocketScale[3] = { 1.0f, 1.0f, 1.0f };
    float rocketGrow[3] = { 0.0f, 0.0f, 0.0f };
    float smokeTp;
    const W01ROCKETPT *map;
    W01ROCKETCOM com;
    char coinStr[8];
    char coinMes[8];
    int mapNo;
    int coinNum;
    int timerId;
    int timer;
    int padNo = GwPlayer[playerNo].padNo;
    int idleSe;
    int i;
    int t;

    if (spotId <= 0 || mbPlayerCoinGet(playerNo) < W01_ROCKET_FEE) {
        return;
    }
    OSReport("[MP4-W01] space rocket offer: player %d at space %d\n", playerNo, masuId);
    fflush(stdout);
    mp6_event_post("w01.rocket", playerNo, "offer");
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotIdleSet(playerNo);
    mbCameraMoveObj(boardMdl, &camRot, &camOfs, 1200.0f, -1.0f, 21);
    mbCameraMoveWait();
    mbWinCreateChoice(2, Mp4MessGet(W01_MES_ROCKET, 0), -1, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceLeftSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        mbWinCreate(2, Mp4MessGet(W01_MES_ROCKET, 4), -1);
        mbWinTopWait();
        goto done;
    }
    if (!W01FeeAsk(playerNo, W01_MES_FEE_ROCKET, W01_ROCKET_FEE, W01_MES_ROCKET, 4, TRUE)) {
        goto done;
    }

    /* Open the board and step up to it (MP4 SpaceAmidaEvent). */
    mbObjMotionSet(boardMdl, 0, 0);
    mbObjMotionSpeedSet(boardMdl, 1.0f);
    /* MP4's rocket tune takes over from the board music (W01_MUS_ROCKET) */
    mbPlayerMasuMoveTo(playerNo, spotId, TRUE);
    mbPlayerMotIdleSet(playerNo);
    while (mbObjMotionTimeGet(boardMdl) < mbObjMotionMaxTimeGet(boardMdl)) {
        HuPrcVSleep();
    }

    /* MP4 SpaceAmidaExec: a random map and the three rockets at the bottom. */
    mbObjPosGet(boardMdl, &rocketBoardPos);
    mbPlayerPosGet(playerNo, &pos);
    rocketGroundY = pos.y;
    mapNo = mbRandMod(3);
    for (i = 0; i < 3; i++) {
        mbObjDispSet(mapMdl[i], i == mapNo);
    }
    mbObjMotionSet(mapMdl[mapNo], 0, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 3; i++) {
        rocketMdl[i] = mapObjMdl[MAPOBJ_SPACEAMIDA_ROCKET1 + i];
        mbObjPosSet(rocketMdl[i], rocketBoardPos.x + rocketMap[0][i][0].pos.x,
            rocketBoardPos.y + rocketMap[0][i][0].pos.y + 12.0f, rocketBoardPos.z + 30.0f);
        mbObjScaleSet(rocketMdl[i], 1.0f, 1.0f, 1.0f);
        mbObjRotSet(rocketMdl[i], 0.0f, 0.0f, 0.0f);
        mbObjDispSet(rocketMdl[i], TRUE);
    }
    rocketSel = 1;
    rocketFlameSize = 0.0f;
    mbObjPosGet(rocketMdl[rocketSel], &rocketPos);
    RocketPlayerTurn(playerNo, &rocketPos, 0.0f);
    RocketComInit(&com, playerNo, mapNo);
    smokeMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 19), NULL, FALSE);
    mbObjDispSet(smokeMdl, FALSE);
    effMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 17), NULL, FALSE);
    mbObjDispSet(effMdl, FALSE);
    for (i = 0; i < 20; i++) {
        coinMdl[i] = mbObjCreate(MP4_DATANUM(7 /* board.bin */, 9), NULL, FALSE);
        mbObjDispSet(coinMdl[i], FALSE);
    }
    flameAnim = HuSprAnimRead(HuDataReadNum(MP4_DATANUM(MP4_DIR_W01, 20), HU_MEMNUM_OVL));
    if (flameAnim != NULL) {
        flameMdl = Hu3DParticleCreate(flameAnim, 800);
        Hu3DParticleColSet(flameMdl, 255, 0, 0);
        Hu3DParticleScaleSet(flameMdl, 5.0f);
        Hu3DParticleHookSet(flameMdl, RocketFlameHook);
        Hu3DParticleBlendModeSet(flameMdl, 1);
        Hu3DModelScaleSet(flameMdl, 10.0f, 10.0f, 10.0f);
    }

    /* Pick a rocket: 5 seconds (MP4 SpaceAmidaGameUpdate). */
    W01MusPlay(1, W01_MUS_ROCKET);
    idleSe = W01Se("rocket.idle", W01_SE_ROCKET_IDLE, -1); /* MP4 SpaceAmidaGameOpen */
    timer = 5 * 60;
    timerId = GameMesTimerCreate(5);
    rocketGrow[rocketSel] = 0.08f;
    for (;;) {
        u16 stk;
        u16 btn;
        BOOL goF;

        if (GwPlayer[playerNo].comF) {
            RocketComInput(&com, &stk, &btn);
        } else {
            stk = HuPadDStkRep[padNo];
            btn = HuPadBtnDown[padNo];
        }
        if ((stk & PAD_BUTTON_LEFT) && rocketSel != 0) {
            rocketGrow[rocketSel] = -0.08f;
            rocketSel--;
            rocketGrow[rocketSel] = 0.08f;
            mbAudFXPlay(MSM_SE_CMN_01);
        }
        if ((stk & PAD_BUTTON_RIGHT) && rocketSel != 2) {
            rocketGrow[rocketSel] = -0.08f;
            rocketSel++;
            rocketGrow[rocketSel] = 0.08f;
            mbAudFXPlay(MSM_SE_CMN_01);
        }
        /* The selected rocket pulses between 1.0 and 1.5; the others shrink back to 1.0. */
        for (i = 0; i < 3; i++) {
            rocketScale[i] += rocketGrow[i];
            if (rocketScale[i] >= 1.5f) {
                rocketScale[i] = 1.5f;
                rocketGrow[i] = -0.08f;
            } else if (rocketScale[i] <= 1.0f) {
                rocketScale[i] = 1.0f;
                rocketGrow[i] = (i == rocketSel) ? 0.08f : 0.0f;
            }
            mbObjScaleSet(rocketMdl[i], rocketScale[i], rocketScale[i], 1.0f);
        }
        mbObjPosGet(rocketMdl[rocketSel], &rocketPos);
        RocketPlayerTurn(playerNo, &rocketPos, 0.0f);
        timer--;
        if (timer >= 0) {
            GameMesTimerValueSet(timerId, (timer + 59) / 60);
        }
        goF = (timer < 0) || (btn & PAD_BUTTON_A);
        HuPrcVSleep();
        if (goF) {
            break;
        }
    }
    GameMesTimerEnd(timerId);
    OSReport("[MP4-W01] space rocket: player %d picks rocket %d (map %d)\n", playerNo, rocketSel, mapNo);
    for (i = 0; i < 3; i++) {
        rocketGrow[i] = 0.0f;
    }
    while (rocketScale[rocketSel] > 1.0f) {
        for (i = 0; i < 3; i++) {
            rocketScale[i] = rocketScale[i] > 1.08f ? rocketScale[i] - 0.08f : 1.0f;
            mbObjScaleSet(rocketMdl[i], rocketScale[i], rocketScale[i], 1.0f);
        }
        HuPrcVSleep();
    }

    /* Jump onto it: 30 frames (MP4 SpaceAmidaRocketJump). */
    {
        HuVecF start;
        HuVecF step;

        mbPlayerPosGet(playerNo, &start);
        mbObjPosGet(rocketMdl[rocketSel], &rocketPos);
        step.x = (rocketPos.x - start.x) / 30.0f;
        step.z = (rocketPos.z - start.z) / 30.0f;
        mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 5.0f, 0);
        pos = start;
        for (t = 1; t <= 30; t++) {
            pos.x += step.x;
            pos.z += step.z;
            pos.y = rocketGroundY + 80.0f * mbSinDeg(6.0f * t);
            if (t == 30) {
                pos.y = rocketPos.y + 5.0f;
            }
            mbPlayerPosSetV(playerNo, &pos);
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 5.0f, 0);
    }
    /* Turn to face the camera (MP4 SpaceAmidaRocketKemuriExec). */
    mbPlayerPosGet(playerNo, &pos);
    {
        HuVecF front = pos;

        front.z += 100.0f;
        for (t = 0; t < 40 && !RocketPlayerTurn(playerNo, &front, 10.0f); t++) {
            HuPrcVSleep();
        }
    }
    mbPlayerMotIdleSet(playerNo);

    /* Ignition: smoke billows for 90 frames while the rocket shakes (MP4 RocketObjUpdate case 3). */
    map = rocketMap[mapNo][rocketSel];
    mbObjDispSet(smokeMdl, TRUE);
    mbObjPosSetV(smokeMdl, &pos);
    smokeScale.x = smokeScale.y = smokeScale.z = 1.4f;
    smokeVel.x = 0.056f;
    smokeVel.y = 0.08088889f;
    smokeVel.z = 0.056f;
    smokeTp = 1.0f;
    {
        float shake = 1.0f;

        for (t = 0; t < 90; t++) {
            mbObjPosGet(rocketMdl[rocketSel], &rocketPos);
            rocketPos.x = rocketBoardPos.x + map[0].pos.x + shake;
            shake = -shake;
            mbObjPosSetV(rocketMdl[rocketSel], &rocketPos);
            rocketPos.y += 5.0f;
            mbPlayerPosSetV(playerNo, &rocketPos);
            rocketFlameSize = rocketFlameSize + 0.022222223f > 1.0f ? 1.0f : rocketFlameSize + 0.022222223f;
            smokeTp = smokeTp > 0.011111111f ? smokeTp - 0.011111111f : 0.0f;
            Hu3DModelTPLvlSet(mbObjModelIDGet(smokeMdl), smokeTp);
            PSVECAdd(&smokeScale, &smokeVel, &smokeScale);
            if (smokeScale.y >= 4.0f) {
                smokeScale.y = 4.0f;
                smokeVel.y = -0.1f;
            }
            if (smokeScale.y < 1.0f) {
                smokeScale.y = 1.0f;
            }
            mbObjScaleSetV(smokeMdl, &smokeScale);
            HuPrcVSleep();
        }
    }
    mbObjDispSet(smokeMdl, FALSE);
    W01Se("rocket.launch", W01_SE_ROCKET_LAUNCH_A, -1);
    W01Se("rocket.launch", W01_SE_ROCKET_LAUNCH_B, -1);
    Mp4BoardSfxStop(idleSe, 0);

    /* Lift-off up the ladder (MP4 RocketObjUpdate cases 4-5). */
    {
        float len = 12.0f;
        float maxSpeed = (RocketMapLenGet(map) - len) / 90.0f;
        float speed = maxSpeed / 20.0f;
        int cursor = 0;
        BOOL endF = FALSE;
        HuVecF rot = { 0.0f, 0.0f, 0.0f };

        for (t = 0; t < 600 && !endF; t++) {
            HuVecF dir;

            len += speed;
            speed *= 1.04f;
            if (speed > maxSpeed) {
                speed = maxSpeed;
            }
            while (len >= map[cursor].len) {
                len -= map[cursor].len;
                cursor++;
                if (map[cursor].len == 0.0f) {
                    len = 0.0f;
                    endF = TRUE;
                    break;
                }
            }
            if (!endF) {
                PSVECSubtract(&map[cursor + 1].pos, &map[cursor].pos, &dir);
                PSVECNormalize(&dir, &dir);
                rocketPos.x = rocketBoardPos.x + dir.x * len + map[cursor].pos.x;
                rocketPos.y = rocketBoardPos.y + dir.y * len + map[cursor].pos.y;
            } else {
                rocketPos.x = rocketBoardPos.x + map[cursor].pos.x;
                rocketPos.y = rocketBoardPos.y + map[cursor].pos.y;
            }
            rocketPos.z = rocketBoardPos.z + 30.0f;
            mbObjPosSetV(rocketMdl[rocketSel], &rocketPos);
            mbObjRotSetV(rocketMdl[rocketSel], &rot);
            pos = rocketPos;
            pos.y += 5.0f;
            mbPlayerPosSetV(playerNo, &pos);
            HuPrcVSleep();
        }
    }
    /* Which column it topped out in. */
    {
        float dx = rocketPos.x - rocketBoardPos.x;
        int target = dx < -25.0f ? 0 : (dx > 25.0f ? 2 : 1);

        coinNum = (target == 0) ? 5 : (target == 2 ? 10 : 20);
        omVibrate(playerNo, 12, 6, 6);
        W01Se("rocket.top", W01_SE_ROCKET_TOP, -1);
        mbObjDispSet(effMdl, TRUE);
        mbObjMotionSet(effMdl, 0, HU3D_MOTATTR_LOOP);
        mbObjPosSet(effMdl, rocketBoardPos.x + rocketEffPos[target].x,
            rocketBoardPos.y + rocketEffPos[target].y, rocketBoardPos.z + rocketEffPos[target].z);
        OSReport("[MP4-W01] space rocket: player %d lands on %d coins\n", playerNo, coinNum);
        fflush(stdout);
        mp6_event_post("w01.rocket", coinNum, "coins");
    }
    for (t = 0; t < 30; t++) {
        rocketFlameSize = rocketFlameSize > 0.05f ? rocketFlameSize - 0.05f : 0.0f;
        HuPrcVSleep();
    }
    rocketFlameSize = 0.0f;
    W01MusFadeOut(1);

    /* "Congratulations! You got N coins!" (MP4 SpaceAmidaCoinWin) */
    sprintf(coinStr, "%d", coinNum);
    Mp4TextEncode(coinMes, coinStr);
    mbWinCreate(2, Mp4MessGet(W01_MES_ROCKET, 6), -1);
    mbWinTopInsertMesSet((u32)(uintptr_t)coinMes, 0);
    mbWinTopWait();

    /* Jump down (MP4 SpaceAmidaJumpDown). */
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 10.0f, 0);
    for (t = 0; t < 120; t++) {
        mbPlayerPosGet(playerNo, &pos);
        pos.y += 10.0f - 0.029166667f * t * t;
        pos.z += 3.0f;
        if (pos.y <= rocketGroundY) {
            pos.y = rocketGroundY;
            mbPlayerPosSetV(playerNo, &pos);
            break;
        }
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotIdleSet(playerNo);

    /* Coin rain (MP4 SpaceAmidaCoinRainMain). */
    {
        HuVecF coinPos[20];
        float coinRotY[20];
        float velY = -1.0f;
        int got = 0;

        mbPlayerPosGet(playerNo, &pos);
        for (i = 0; i < coinNum; i++) {
            coinPos[i] = pos;
            coinPos[i].y += 600.0f + i * 120;
            coinPos[i].x += -25.0f + 50.0f * mbParticleRandF();
            coinPos[i].z += -25.0f + 50.0f * mbParticleRandF();
            coinRotY[i] = 360.0f * mbParticleRandF();
            mbObjDispSet(coinMdl[i], TRUE);
            mbObjPosSetV(coinMdl[i], &coinPos[i]);
        }
        for (t = 0; t < 60 * 20 && got < coinNum; t++) {
            for (i = got; i < coinNum; i++) {
                coinPos[i].y += velY;
                coinRotY[i] += 45.0f;
                if (coinRotY[i] >= 360.0f) {
                    coinRotY[i] -= 360.0f;
                }
                mbObjPosSetV(coinMdl[i], &coinPos[i]);
                mbObjRotSet(coinMdl[i], 0.0f, coinRotY[i], 0.0f);
            }
            /* Coins are caught in order (each starts 120 above the last). */
            while (got < coinNum && coinPos[got].y <= pos.y + 80.0f) {
                mbObjDispSet(coinMdl[got], FALSE);
                mbPlayerCoinAdd(playerNo, 1);
                W01Se("rocket.coin", W01_SE_COIN_GET, MSM_SE_CMN_08);
                omVibrate(playerNo, 12, 6, 6);
                got++;
            }
            velY *= 1.05f;
            if (velY < -20.0f) {
                velY = -20.0f;
            }
            HuPrcVSleep();
        }
    }
    mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
    for (t = 0; t < 120 && !mbPlayerMotionEndCheck(playerNo); t++) {
        HuPrcVSleep();
    }
    mbPlayerMotIdleSet(playerNo);
    mbWinCreate(2, Mp4MessGet(W01_MES_ROCKET, 7), -1);
    mbWinTopWait();

    /* Close the board (MP4 SpaceAmidaStop/Kill): the open motion plays backwards. */
    /* The particle model owns its animation: killing both is a double free (MP4 SpaceAmidaEffKill
     * kills only the model too). */
    if (flameMdl != HU3D_MODELID_NONE) {
        Hu3DModelKill(flameMdl);
    } else if (flameAnim != NULL) {
        HuSprAnimKill(flameAnim);
    }
    mbObjKill(smokeMdl);
    mbObjKill(effMdl);
    for (i = 0; i < 20; i++) {
        mbObjKill(coinMdl[i]);
    }
    for (i = 0; i < 3; i++) {
        mbObjDispSet(mapMdl[i], FALSE);
        mbObjDispSet(rocketMdl[i], FALSE);
    }
    mbObjMotionSpeedSet(boardMdl, -1.0f);
    mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
    mbPlayerMotIdleSet(playerNo);
    for (t = 0; t < 300 && mbObjMotionTimeGet(boardMdl) > 0.0f; t++) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(boardMdl, 0.0f);
    mbObjMotionTimeSet(boardMdl, 0.0f);
    W01MusResume(W01_MUS_ROCKET);
done:
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
    mbMoveNumDispSet(playerNo, TRUE);
}

/* ---- Merry-Go-Round (MP4 w01 RoundItemEvent + mg_item.c) ----
 * Walking past the merry-go-round offers the game for 10 coins. The player hops onto the nearest
 * horse; the horses and the prize ring above them spin up, and within 5 seconds A stops the
 * horses. The ring slows to a halt and the prize panel above the player's horse wins. MP4 gave
 * one of 4 random items; here the 4 prizes are orbs from the board's orb-space list, shown as
 * orb models floating over the panels (the panels show MP4's mystery-bag art). */

#define W01_MERRYGO_PRIZES 4
#define W01_MERRYGO_BAG_ART 13 /* item01 texture bank in w01 file 28: MP4's Item Bag */

static char *merryGoUmaHook[4] = { "uma1", "uma2", "uma3", "uma4" };
static HuVecF merryGoPos;
static s16 merryGoPanel[W01_MERRYGO_PRIZES];
static HU3D_ANIMID merryGoPanelAnim[W01_MERRYGO_PRIZES];
static int merryGoOrbMdl[W01_MERRYGO_PRIZES];
static float merryGoOrbRise[W01_MERRYGO_PRIZES];
static int merryGoBob;

static float MerryGoBorderAngle(void)
{
    s16 border = mapObjMdl[MAPOBJ_ROUNDITEM_BORDER];

    return 360.0f - 360.0f * (mbObjMotionTimeGet(border) / mbObjMotionMaxTimeGet(border));
}

/* Prize panels and orbs follow the ring (MP4 RoundItemItemUpdate / ItemGetCreate). */
static void MerryGoPrizeUpdate(void)
{
    s16 border = mapObjMdl[MAPOBJ_ROUNDITEM_BORDER];
    float ringT = mbObjMotionTimeGet(border) / mbObjMotionMaxTimeGet(border);
    float borderAngle = MerryGoBorderAngle();
    int i;

    merryGoBob = (merryGoBob + 4) % 360;
    for (i = 0; i < W01_MERRYGO_PRIZES; i++) {
        float rotY = 90.0f - 90.0f * i + 360.0f * ringT;
        float angle = 45.0f + borderAngle + 90.0f * i;

        while (rotY >= 360.0f) {
            rotY -= 360.0f;
        }
        while (rotY < 0.0f) {
            rotY += 360.0f;
        }
        mbObjRotSet(merryGoPanel[i], 0.0f, rotY, 0.0f);
        if (merryGoOrbMdl[i] >= 0) {
            mbObjPosSet(merryGoOrbMdl[i], merryGoPos.x - 100.0f * mbSinDeg(angle + 90.0f),
                merryGoPos.y + 66.0f + 70.0f + merryGoOrbRise[i] + 6.0f * mbSinDeg((float)merryGoBob),
                merryGoPos.z - 100.0f * mbSinDeg(angle));
        }
    }
}

/* MP4 RoundItemUmaRotYGet */
static float MerryGoUmaRotY(int umaNo)
{
    s16 uma = mapObjMdl[MAPOBJ_ROUNDITEM_UMA];
    float maxTime = mbObjMotionMaxTimeGet(uma);
    float time = mbObjMotionTimeGet(uma) - (maxTime / 4) * umaNo;
    float rotY;

    if (time < 0.0f) {
        time += maxTime;
    }
    rotY = 180.0f - 360.0f * (time / maxTime);
    while (rotY >= 360.0f) {
        rotY -= 360.0f;
    }
    while (rotY < 0.0f) {
        rotY += 360.0f;
    }
    return rotY;
}

/* MP4 RoundItemUmaPlayerSet: the rider sits on the horse's hook. */
static void MerryGoRide(int playerNo, int umaNo)
{
    HuVecF pos;

    Hu3DModelObjPosGet(mbObjModelIDGet(mapObjMdl[MAPOBJ_ROUNDITEM_UMA]), merryGoUmaHook[umaNo], &pos);
    mbPlayerPosSetV(playerNo, &pos);
    mbPlayerRotSet(playerNo, 0.0f, MerryGoUmaRotY(umaNo), 0.0f);
}

/* MP4 RoundItemItemGet: the prize panel over horse umaNo. */
static int MerryGoPrizeGet(int umaNo)
{
    s16 uma = mapObjMdl[MAPOBJ_ROUNDITEM_UMA];
    float maxTime = mbObjMotionMaxTimeGet(uma);
    float time = mbObjMotionTimeGet(uma) - (maxTime / 4) * umaNo;
    float angle;

    if (time < 0.0f) {
        time += maxTime;
    }
    angle = 360.0f * (time / maxTime) - MerryGoBorderAngle();
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return ((int)(angle / 90.0f)) & 3;
}

/* 30-frame hop from the player's position to dest. */
static void MerryGoHop(int playerNo, const HuVecF *dest, float height)
{
    HuVecF start;
    HuVecF pos;
    int t;

    mbPlayerPosGet(playerNo, &start);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 5.0f, 0);
    for (t = 1; t <= 30; t++) {
        float w = t / 30.0f;

        pos.x = start.x + (dest->x - start.x) * w;
        pos.y = start.y + (dest->y - start.y) * w + height * mbSinDeg(180.0f * w);
        pos.z = start.z + (dest->z - start.z) * w;
        mbPlayerPosSetV(playerNo, &pos);
        MerryGoPrizeUpdate();
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, dest);
}

static void MerryGoExec(int playerNo, s16 masuId)
{
    s16 uma = mapObjMdl[MAPOBJ_ROUNDITEM_UMA];
    s16 border = mapObjMdl[MAPOBJ_ROUNDITEM_BORDER];
    s16 itemUp = mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_UP];
    s16 light = mapObjMdl[MAPOBJ_ROUNDITEM_ITEM_LIGHT];
    s16 spotId = W01StandSpotGet(masuId);
    int capsule[W01_MERRYGO_PRIZES];
    ANIMDATA *panelArt = NULL;
    HuVecF camRot = { -45.0f, 0.0f, 0.0f };
    HuVecF camOfs = { 150.0f, 0.0f, 0.0f };
    HuVecF spotPos;
    HuVecF pos;
    float umaSpeed;
    float borderSpeed;
    BOOL comWantsF;
    int umaNo = 0;
    int prize;
    int timerId;
    int timer;
    int startId;
    int comDelay;
    int padNo = GwPlayer[playerNo].padNo;
    int glowSe;
    int i;
    int t;

    if (spotId <= 0 || mbPlayerCoinGet(playerNo) < W01_MERRYGO_FEE) {
        return;
    }
    OSReport("[MP4-W01] merry-go-round offer: player %d at space %d\n", playerNo, masuId);
    fflush(stdout);
    mp6_event_post("w01.merrygo", playerNo, "offer");
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotIdleSet(playerNo);
    mbCameraMoveObj(mapObjMdl[MAPOBJ_HOST3], &camRot, &camOfs, 1880.0f, -1.0f, 21);
    mbCameraMoveWait();
    /* A computer plays when it can spare the coins and has room for an orb. */
    comWantsF = mbPlayerCoinGet(playerNo) >= W01_MERRYGO_FEE + 5
        && mbPlayerCapsuleNumGet(playerNo) < mbPlayerCapsuleMaxGet();
    if (getenv("MP4_W01_TEST_EVENTS") != NULL) { /* test lever: computers always play */
        comWantsF = TRUE;
    }
    mbWinCreateChoice(2, Mp4MessGet(W01_MES_MERRYGO, 0), -1, 0);
    if (GwPlayer[playerNo].comF) {
        if (comWantsF) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        mbWinCreate(2, Mp4MessGet(W01_MES_MERRYGO, 4), -1);
        mbWinTopWait();
        goto done;
    }
    if (!W01FeeAsk(playerNo, W01_MES_FEE_MERRYGO, W01_MERRYGO_FEE, W01_MES_MERRYGO, 4, comWantsF)) {
        goto done;
    }

    /* Four different orbs (MP4 RoundItemMain's item draw). */
    for (i = 0; i < W01_MERRYGO_PRIZES; i++) {
        int tries;

        capsule[i] = mbCapMasuNextGet(playerNo);
        for (tries = 0; tries < 40; tries++) {
            int j;

            for (j = 0; j < i && capsule[j] != capsule[i]; j++) {
            }
            if (j == i) {
                break;
            }
            capsule[i] = mbCapMasuNextGet(playerNo);
        }
    }
    OSReport("[MP4-W01] merry-go-round prizes: orbs %d %d %d %d\n", capsule[0], capsule[1], capsule[2],
        capsule[3]);

    /* Prize panels (MP4 RoundItemInit). */
    mbObjPosGet(mapObjMdl[MAPOBJ_ROUNDITEM], &merryGoPos);
    panelArt = HuSprAnimRead(HuDataReadNum(MP4_DATANUM(MP4_DIR_W01, 28), HU_MEMNUM_OVL));
    for (i = 0; i < W01_MERRYGO_PRIZES; i++) {
        merryGoPanel[i] = (i == 0) ? mapObjMdl[MAPOBJ_ROUNDITEM_ITEM]
                                   : mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 24), NULL, FALSE);
        mbObjDispSet(merryGoPanel[i], TRUE);
        mbObjPosSet(merryGoPanel[i], merryGoPos.x, merryGoPos.y + 66.0f, merryGoPos.z);
        merryGoPanelAnim[i] = -1;
        if (panelArt != NULL) {
            merryGoPanelAnim[i] = Hu3DAnimCreate(panelArt, mbObjModelIDGet(merryGoPanel[i]), "item01");
            Hu3DAnimAttrSet(merryGoPanelAnim[i], 1);
            Hu3DAnmNoSet(merryGoPanelAnim[i], W01_MERRYGO_BAG_ART);
        }
        merryGoOrbMdl[i] = mbCapObjCreate(capsule[i], FALSE);
        merryGoOrbRise[i] = 0.0f;
        /* As board/capselect.c shows its orb models: camera 1, layer 4, looping motion. */
        mbObjAttrSet(merryGoOrbMdl[i], HU3D_MOTATTR_LOOP);
        mbObjCameraSet(merryGoOrbMdl[i], HU3D_CAM1);
        mbObjLayerSet(merryGoOrbMdl[i], 4);
        mbObjDispSet(merryGoOrbMdl[i], TRUE);
        mbObjScaleSet(merryGoOrbMdl[i], 0.6f, 0.6f, 0.6f);
    }
    merryGoBob = 0;
    MerryGoPrizeUpdate();
    mbObjAttrReset(itemUp, HU3D_MOTATTR_REV);
    mbObjMotionSet(itemUp, 0, 0);
    mbObjMotionSpeedSet(itemUp, 1.0f);
    W01Se("merrygo.up", W01_SE_MERRYGO_UP_A, -1);
    W01Se("merrygo.up", W01_SE_MERRYGO_UP_B, -1);

    /* Step up and watch the ring (MP4 RoundItemMain). */
    mbPlayerMasuMoveTo(playerNo, spotId, TRUE);
    mbPlayerMotIdleSet(playerNo);
    mbPlayerPosGet(playerNo, &spotPos);
    camRot.x = -45.0f;
    camOfs.x = 0.0f;
    mbCameraMoveObj(itemUp, &camRot, &camOfs, 1200.0f, -1.0f, 21);
    mbCameraMoveWait();
    /* MP4's merry-go-round tune takes over from the board music (W01_MUS_MERRYGO) */

    /* The horses coast to a stop at a quarter turn (MP4 RoundItemUmaStop). */
    umaSpeed = 1.0f;
    {
        int stopTimer = -1;

        for (t = 0; t < 60 * 30; t++) {
            float maxTime = mbObjMotionMaxTimeGet(uma);
            float time = mbObjMotionTimeGet(uma);

            if (time >= maxTime) {
                time -= maxTime;
            }
            if (stopTimer < 0 && fmodf(time, maxTime / 4) >= maxTime / 4 - 30.0f) {
                stopTimer = 90;
            }
            if (stopTimer >= 0) {
                umaSpeed *= 0.97f;
                if (stopTimer-- == 0) {
                    break;
                }
            }
            mbObjMotionSpeedSet(uma, umaSpeed);
            MerryGoPrizeUpdate();
            HuPrcVSleep();
        }
    }
    umaSpeed = 0.0f;
    mbObjMotionSpeedSet(uma, 0.0f);

    /* Hop onto the nearest horse (MP4 RoundItemPlayerJump). */
    {
        float best = 1e12f;

        mbPlayerPosGet(playerNo, &pos);
        for (i = 0; i < 4; i++) {
            HuVecF hook;
            float d;

            Hu3DModelObjPosGet(mbObjModelIDGet(uma), merryGoUmaHook[i], &hook);
            d = PSVECSquareDistance(&hook, &pos);
            if (d < best) {
                best = d;
                umaNo = i;
            }
        }
        Hu3DModelObjPosGet(mbObjModelIDGet(uma), merryGoUmaHook[umaNo], &pos);
        MerryGoHop(playerNo, &pos, 60.0f);
        mbPlayerMotIdleSet(playerNo);
        MerryGoRide(playerNo, umaNo);
    }

    /* "Start!" while everything spins up (MP4 RoundItemStartWait). */
    umaSpeed = 0.05f;
    borderSpeed = 0.05f;
    mbObjAttrReset(border, HU3D_MOTATTR_PAUSE);
    mbObjAttrSet(border, HU3D_MOTATTR_LOOP);
    startId = GameMesMgStartCreate();
    W01MusPlay(1, W01_MUS_MERRYGO);
    for (t = 0; t < 60 * 5; t++) {
        umaSpeed = umaSpeed * 1.05f > 2.0f ? 2.0f : umaSpeed * 1.05f;
        borderSpeed = borderSpeed * 1.05f > 4.0f ? 4.0f : borderSpeed * 1.05f;
        mbObjMotionSpeedSet(uma, umaSpeed);
        mbObjMotionSpeedSet(border, borderSpeed);
        MerryGoRide(playerNo, umaNo);
        MerryGoPrizeUpdate();
        HuPrcVSleep();
        if (t > 30 && !(GameMesStatGet(startId) & GAMEMES_STAT_EXIST)) {
            break;
        }
    }
    umaSpeed = 2.0f;
    borderSpeed = 4.0f;
    mbObjMotionSpeedSet(uma, umaSpeed);
    mbObjMotionSpeedSet(border, borderSpeed);

    /* Stop the horses within 5 seconds (MP4 RoundItemInputWait). */
    timer = 5 * 60;
    timerId = GameMesTimerCreate(5);
    comDelay = mbRandMod(200) + 10;
    for (;;) {
        u16 btn;
        BOOL stopF;

        MerryGoRide(playerNo, umaNo);
        MerryGoPrizeUpdate();
        if (GwPlayer[playerNo].comF) {
            btn = (comDelay-- <= 0) ? PAD_BUTTON_A : 0;
        } else {
            btn = HuPadBtnDown[padNo];
        }
        timer--;
        if (timer >= 0) {
            GameMesTimerValueSet(timerId, (timer + 59) / 60);
        }
        stopF = (timer < 0) || (btn & PAD_BUTTON_A);
        HuPrcVSleep();
        if (stopF) {
            break;
        }
    }
    GameMesTimerEnd(timerId);
    mbObjMotionSpeedSet(uma, 0.0f);
    MerryGoRide(playerNo, umaNo);

    /* The ring slows to a halt (MP4 RoundItemStop). */
    {
        float maxTime = mbObjMotionMaxTimeGet(border);
        float acc = 0.0f;

        for (t = 0; t < 60 * 30; t++) {
            acc += borderSpeed;
            if (acc >= maxTime - 150.0f) {
                borderSpeed *= 0.9745f;
                if (borderSpeed < 0.08f) {
                    borderSpeed = 0.08f;
                }
            }
            mbObjMotionSpeedSet(border, borderSpeed);
            MerryGoPrizeUpdate();
            HuPrcVSleep();
            if (acc >= maxTime) {
                break;
            }
        }
        mbObjMotionSpeedSet(border, 0.0f);
    }
    W01MusFadeOut(1);
    prize = MerryGoPrizeGet(umaNo);
    OSReport("[MP4-W01] merry-go-round: player %d on horse %d wins prize %d (orb %d)\n", playerNo,
        umaNo, prize, capsule[prize]);
    fflush(stdout);
    mp6_event_post("w01.merrygo", capsule[prize], "prize");

    /* The winning panel flashes (MP4 RoundItemLightFlicker), then its orb rises. */
    {
        HuVecF lightRot;

        mbObjRotGet(merryGoPanel[prize], &lightRot);
        mbObjPosSet(light, merryGoPos.x, merryGoPos.y + 66.0f + 1.0f, merryGoPos.z);
        mbObjRotSet(light, lightRot.x, lightRot.y + 1.0f, lightRot.z);
        W01Se("merrygo.hit", W01_SE_MERRYGO_HIT, -1);
        for (t = 60; t > 0; t--) {
            mbObjDispSet(light, ((t / 4) & 1) == 0);
            MerryGoPrizeUpdate();
            HuPrcVSleep();
        }
        mbObjDispSet(light, FALSE);
    }
    /* MP4 ItemGetCreate */
    W01Se("merrygo.prize", W01_SE_ITEM_APPEAR, -1);
    glowSe = W01Se("merrygo.prize", W01_SE_ITEM_GLOW, -1);
    for (t = 0; t < 40; t++) {
        float s = 0.6f + 0.4f * (t / 40.0f);

        merryGoOrbRise[prize] += 2.0f;
        mbObjScaleSet(merryGoOrbMdl[prize], s, s, s);
        MerryGoPrizeUpdate();
        HuPrcVSleep();
    }

    /* Hop off back to the stand (MP4 RoundItemUmaJump) and collect the orb. */
    MerryGoHop(playerNo, &spotPos, 80.0f);
    mbPlayerMotIdleSet(playerNo);
    for (i = 0; i < W01_MERRYGO_PRIZES; i++) {
        mbCapObjKill(merryGoOrbMdl[i]);
        merryGoOrbMdl[i] = -1;
    }
    W01Se("merrygo.take", W01_SE_ITEM_TAKE, -1); /* MP4 ItemGetWinExec */
    Mp4BoardSfxStop(glowSe, 1000);
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_ZOOMIN);
    mbCameraMoveWait();
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    Mp4BoardSfxJingle("merrygo.get", W01_JINGLE_ITEM_GET); /* MP4 RoundItemStreamWait */
    Mp4OrbGive(playerNo, capsule[prize]);
    mbWinCreate(2, Mp4MessGet(W01_MES_MERRYGO, 7), -1);
    mbWinTopWait();

    /* Put everything back (MP4 RoundItemGameClose / RoundItemClose). */
    mbObjMotionSpeedSet(uma, 1.0f);
    mbObjAttrSet(itemUp, HU3D_MOTATTR_REV);
    mbObjMotionSet(itemUp, 0, HU3D_MOTATTR_REV);
    mbObjMotionSpeedSet(itemUp, 1.0f);
    W01Se("merrygo.down", W01_SE_MERRYGO_DOWN, -1);
    for (i = 0; i < W01_MERRYGO_PRIZES; i++) {
        if (merryGoPanelAnim[i] >= 0) {
            Hu3DAnimKill(merryGoPanelAnim[i]);
        }
        if (i == 0) {
            mbObjDispSet(merryGoPanel[i], FALSE);
        } else {
            mbObjKill(merryGoPanel[i]);
        }
    }
    if (panelArt != NULL) {
        HuSprAnimKill(panelArt);
    }
    mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
    mbPlayerMotIdleSet(playerNo);
    for (t = 0; t < 300 && !mbObjMotionEndCheck(itemUp); t++) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(itemUp, 0.0f);
    mbObjAttrReset(itemUp, HU3D_MOTATTR_REV);
    W01MusResume(W01_MUS_MERRYGO);
done:
    mbCameraPlayerViewSet(playerNo, MB_CAMERA_VIEW_WALK);
    mbCameraMoveWait();
    mbMoveNumDispSet(playerNo, TRUE);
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
            W01Se("coaster.coin", W01_SE_COIN_GET, MSM_SE_CMN_08);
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
    int rideSe;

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
        W01MusPlay(1, W01_MUS_COASTER);
        rideSe = W01Se("coaster.ride", W01_SE_COASTER_RIDE, -1); /* MP4 CoasterExec */
        W01Se("coaster.start", W01_SE_COASTER_START, -1);
    } else {
        rideSe = W01Se("coaster.empty", W01_SE_COASTER_EMPTY, -1); /* MP4 CoasterLandExec */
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
    Mp4BoardSfxStop(rideSe, 0);
    if (riderNo >= 0) {
        W01Se("coaster.end", W01_SE_COASTER_END, -1);
        CoasterCoinKill();
        if (W01_MUS_COASTER >= 0) {
            W01MusFadeOut(1);
            W01MusResume(W01_MUS_COASTER);
        }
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
    mbWinCreateChoice(2, Mp4MessGet(W01_MES_COASTER, 0), -1, 0);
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
    mbWinCreate(2, Mp4MessGet(W01_MES_COASTER, 6), -1);
    mbWinTopWait();
    if (spotId > 0) {
        mbPlayerMasuMoveTo(playerNo, spotId, TRUE);
        mbPlayerMotIdleSet(playerNo);
    }
    /* Ride (5 coins) / Don't Ride / View Map */
    for (;;) {
        mbWinCreateChoice(2, Mp4MessGet(W01_MES_COASTER, 1), -1, 0);
        if (GwPlayer[playerNo].comF) {
            if (mbPlayerCoinGet(playerNo) >= 5) {
                mbComChoiceUpSet();
            } else {
                mbComChoiceDownSet();
            }
        }
        mbWinTopWait();
        i = mbWinTopChoiceGet();
        if (i != 2) {
            break;
        }
        mbev_Scroll(playerNo, TRUE);
    }
    if (i != 0 || mbPlayerCoinGet(playerNo) < 5) {
        mbWinCreate(2, Mp4MessGet(W01_MES_COASTER, i != 0 ? 3 : 4), -1);
        mbWinTopWait();
        if (spotId > 0) {
            mbPlayerMasuMoveTo(playerNo, stationId, TRUE);
            mbPlayerMotIdleSet(playerNo);
        }
        return 0;
    }
    W01CoinsPay(playerNo, 5);
    mbWinCreate(2, Mp4MessGet(W01_MES_COASTER, 2), -1);
    mbWinTopWait();
    W01Se("coaster.go", W01_SE_COASTER_GO, -1);
    endId = CoasterRide(playerNo);
    return endId;
}

/* ---- Pipes (MP4 board/space.c ExecPipeSpace) ----
 * Two small pipes (spaces 6 and 15) lead to side routes; the Space Rocket is on the one through
 * space 15. In MP4 only Mini Mushroom players could use them, popping out of the pipe in an arc
 * onto the next space. MP6 has no Mini Mushroom, so here everyone may take them with the same
 * hop: the step out of a pipe space is replaced by the arc. */

#define W01_FLAG_PIPE 0x20000000
static s16 pipeDest;

/* Test lever MP4_W01_TEST_PIPE: computers take a pipe whenever a branch offers one, otherwise the
 * branch nearest the Star (MP6's default choice, board/branch.c BranchComChoiceGet). */
static int W01TestBranchHook(int playerNo, int linkNum, s16 *linkTbl, BOOL debugF)
{
    int best = 0;
    int bestLen = 0x7FFFFFFF;
    int i;

    (void)playerNo;
    (void)debugF;
    for (i = 0; i < linkNum; i++) {
        int len;

        if (mbMasuMAttrGet(linkTbl[i]) & W01_FLAG_PIPE) {
            return i;
        }
        len = mbMasuFind_TypeStepGet2(linkTbl[i], 7, TRUE, TRUE);
        if (len < bestLen) {
            bestLen = len;
            best = i;
        }
    }
    return best;
}

static void PipeHop(int playerNo)
{
    HuVecF start;
    HuVecF dest;
    HuVecF pos;
    int t;

    GwPlayer[playerNo].moveF = TRUE;
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerPosGet(playerNo, &start);
    mbMasuPosGet(pipeDest, &dest);
    mbPlayerRotYSet(playerNo, HuAtan(dest.x - start.x, dest.z - start.z));
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 5.0f, 0);
    for (t = 1; t <= 40; t++) {
        float w = t / 40.0f;

        if (t == 32) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 3.0f, 0);
        }
        pos.x = start.x + (dest.x - start.x) * w;
        pos.y = start.y + (dest.y - start.y) * w + 200.0f * mbSinDeg(180.0f * w);
        pos.z = start.z + (dest.z - start.z) * w;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, &dest);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    OSReport("[MP4-W01] pipe hop: player %d -> space %d\n", playerNo, pipeDest);
}

/* mbev_MasuMoveStartSet: called with the space about to be entered. */
static int W01MoveStart(int playerNo, s16 nextId)
{
    u32 attr = mbMasuMAttrGet(nextId);

    if (attr & (W01_FLAG_CUP_CENTER_R | W01_FLAG_CUP_CENTER_L)) {
        cupSide = (attr & W01_FLAG_CUP_CENTER_R) ? 0 : 1;
        cupCenter = nextId;
        mbPlayerMoveHookSet(playerNo, CupRide);
    } else if (mbMasuMAttrGet(GwPlayer[playerNo].masuId) & W01_FLAG_PIPE) {
        pipeDest = nextId;
        mbPlayerMoveHookSet(playerNo, PipeHop);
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
    /* The attractions MP4 kept for Mini Mushroom players (MP4 WalkMiniEvent, flags 0x600000). */
    if (attr & W01_FLAG_ROCKET) {
        RocketExec(playerNo, id);
        return 0;
    }
    if (attr & W01_FLAG_MERRYGO) {
        MerryGoExec(playerNo, id);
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
    /* MP4's group set for this board (MP4 sndGrpTable: w01dll -> MSM_GRPSET_BD1), for the events'
     * sound effects; the theme's songs are in it too. */
    Mp4BoardSfxBegin("w01", MP4_GRPSET_BD1, w01SfxGrp, sizeof(w01SfxGrp) / sizeof(w01SfxGrp[0]));
    if (getenv("MP4_W01_TEST_SFX") != NULL) {
        w01SfxTestProc = HuPrcCreate(W01SfxTestExec, 0x2000, 0x2000, 0);
    }
    mbMusBoardOverrideSet(W01_MUS_THEME, W01_MUS_THEME); /* MP4 had no night version */
    work = (W01WORK *)GwSystem.boardWork;
    mbObjDirSet(W01_DIR, W01_DIR); /* one model set for day and night */
    mbMasuInit(W01_DIR);           /* file 0: MP4 space file, converted at load */
    MasuTypesApply();
    /* MP4's junction mask (BoardJunctionMaskSet 0xC000 | 0x3000) kept walkers off the turntable
     * centres and coaster stations so its walk events could take over. Here walking enters them and
     * the move hooks take over instead (cup ride, coaster offer); it only skips MP4's non-walkable
     * spaces. */
    mbBranchMAttrSet(MP4_MASU_NOWALK_MASK & ~W01_FLAG_PIPE); /* pipes are open here: PipeHop */
    if (getenv("MP4_W01_TEST_PIPE") != NULL) {
        mbBranchComStarHookSet(W01TestBranchHook);
    }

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
    mbev_MasuMp4CustomSet(Mp4OrbGiftMasuExec);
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
    if (w01SfxTestProc != NULL) {
        HuPrcKill(w01SfxTestProc);
        w01SfxTestProc = NULL;
    }
    Mp4BoardSfxEnd(100); /* loops still running (cups, rocket, coaster) */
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
