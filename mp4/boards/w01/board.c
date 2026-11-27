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
#include "game/process.h"
#include "messdir_enum.h"
#include "msm_grp.h"
#include "msm_se.h"
#include "string.h"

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
} W01WORK;

static W01WORK *work;
static s16 bgMdl;
static s16 fgMdl;
static s16 mapObjMdl[MAPOBJ_MAX];
static s16 starMasuId;
static int hostMotTbl[] = { MP4_DATANUM(MP4_DIR_BGUEST, 1), -1 };

static HuVecF openingRot = { -40.0f, 0.0f, 0.0f };
static HuVecF boardCenter = { -311.0f, 0.0f, -98.0f };

void mp4w01_reset(void)
{
    int i;

    work = NULL;
    bgMdl = fgMdl = MB_MODEL_NONE;
    for (i = 0; i < MAPOBJ_MAX; i++) {
        mapObjMdl[i] = MB_MODEL_NONE;
    }
    starMasuId = 0;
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
    /* MP4's junction mask (BoardJunctionMaskSet 0xC000 | 0x3000) closes the exits of the two
     * teacup turntables (the only spaces with those bits); MP4's cup walk event then carries the
     * player out along the exit the arrow points to. Until that event is ported, no mask: the
     * turntables act as ordinary branches. Walking still skips MP4's non-walkable spaces. */
    mbBranchMAttrSet(MP4_MASU_NOWALK_MASK);

    bgMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 1), NULL, FALSE);
    mbObjAttrSet(bgMdl, HU3D_MOTATTR_LOOP);
    fgMdl = mbObjCreate(MP4_DATANUM(MP4_DIR_W01, 2), NULL, FALSE);
    mbObjAttrSet(fgMdl, HU3D_MOTATTR_LOOP);
    MapObjCreate();

    mbScrollInit(0);                    /* free camera without collision bounds (no MP4 data) */
    mbCapThrowColCreate(MB_MODEL_NONE); /* orb throws skip the collision test (no MP4 data) */

    if (mbSaveNewF) {
        memset(work, 0, sizeof(W01WORK));
        StarOrderShuffle();
    }
    StarMasuActivate();
    mbStarMoveHookSet(StarMove);
    mbev_MasuMp4CustomSet(MushroomMasuExec);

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
