/* Custom board w30: a board built in Blender with the Blender GCN Mario Party plugin, played on
 * MP6's board engine.
 *
 * The plugin's Build writes data/w30.bin (a HuData archive) into the mod folder; Starlit reads it
 * through the "mod:" disc source (src/mp4/mp4_dvd.c) as data directory MOD_DIR_BASE + 0. This module
 * needs no per-board code: it scans the archive and
 *   - creates every HSF model in it as a board model (the first one is the main board model);
 *   - reads the space file (the non-HSF file in MP6 space layout) as the board's spaces.
 *
 * Space types are MP6's (the plugin's "Starlit Party (custom board)" game), plus:
 *   - Star (7): star candidates. One is active at a time; buying the Star moves it to the next
 *     candidate in a shuffled order. Inactive candidates are blue spaces.
 *   - Orb Gift (11): landing gives an orb (Mp4OrbGiftMasuExec, like MP4's Mushroom space).
 *   - Shop (9): MP6 shops, drawn with Towering Treetop's shop model. Mark the space the shop is
 *     walked to with the Shop Path Link flag, as on MP6 boards.
 *   - Happening (3): a simple built-in event (coins found or lost).
 * Mark the start space with the Start Space flag. */
#include "dolphin.h"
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
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "msm_grp.h"
#include "msm_se.h"
#include "string.h"
#include <stdio.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"

#define CUSTOM_BOARD_ID "w30"
#define CUSTOM_DIR MOD_DATANUM(0, 0) /* data/w30.bin in the mod folder */
#define CUSTOM_FILE_MAX 64
#define CUSTOM_MODEL_MAX 16
#define CUSTOM_STAR_MAX 12

extern void mbStarMoveHookSet(void (*hook)(void));
extern void mbStarMasuNextSet(int masuId);
extern void mbev_MasuMp4CustomSet(MASUEVENTHOOK hook); /* board/masu.c MP4 patch */
extern void mbev_ShopInit(int dataNum);               /* board/shopevent.c */
extern BOOL mbSaveNewF;                               /* board/board.c */
typedef void (*VoidFunc)(void);

/* Saved across overlays (minigames) in GwSystem.boardWork. */
typedef struct {
    u8 starIndex;
    u8 starCount;
    u8 starOrder[CUSTOM_STAR_MAX];
} CUSTOMWORK;
typedef char CustomWorkSizeCheck[sizeof(CUSTOMWORK) <= GW_BOARD_WORK_SIZE ? 1 : -1];

static CUSTOMWORK *work;
static s16 modelMdl[CUSTOM_MODEL_MAX];
static int modelNum;
static s16 starList[CUSTOM_STAR_MAX]; /* star candidate spaces, in space order */
static int starListNum;
static s16 starMasuId;
static HuVecF boardCenter;
static HuVecF openingRot = { -45.0f, 0.0f, 0.0f };
static char hatenaMes[2][160];

void modw30_reset(void)
{
    int i;

    work = NULL;
    for (i = 0; i < CUSTOM_MODEL_MAX; i++) {
        modelMdl[i] = MB_MODEL_NONE;
    }
    modelNum = 0;
    starListNum = 0;
    starMasuId = 0;
    memset(&boardCenter, 0, sizeof(boardCenter));
}

static u32 be32(const u8 *p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

static u16 be16(const u8 *p)
{
    return (u16)((p[0] << 8) | p[1]);
}

/* 1 when data (size bytes) is a space file in MP6 layout, -1 when it is one in MP4 layout (the
 * plugin's MP4/MP5 games), else 0. */
static int SpaceFileCheck(const u8 *data, s32 size)
{
    int layout;

    if (size < 4) {
        return 0;
    }
    for (layout = 0; layout < 2; layout++) {
        u32 count = be32(data);
        u32 head = layout == 0 ? 46 : 44; /* pos/rot/scale + flags + type + nlink */
        u32 ofs = 4;
        u32 i;

        if (count == 0 || count > 2000) {
            return 0;
        }
        for (i = 0; i < count; i++) {
            u16 nlink;

            if (ofs + head > (u32)size) {
                break;
            }
            nlink = be16(data + ofs + head - 2);
            if (nlink > 8) {
                break;
            }
            ofs += head + nlink * 2;
        }
        if (i == count && ofs == (u32)size) {
            return layout == 0 ? 1 : -1;
        }
    }
    return 0;
}

/* Logs what the engine loaded for a board model (object tree, display attributes). */
static void ModelDump(s16 mdl)
{
    HU3D_MODELID modelId = mbObjModelIDGet(mdl);
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    int i;

    if (modelId < 0) {
        OSReport("[CUSTOM]   model: no Hu3D model (%d)\n", modelId);
        return;
    }
    modelP = &Hu3DData[modelId];
    hsf = modelP->hsf;
    OSReport("[CUSTOM]   model %d: attr %08x pos (%.0f %.0f %.0f) scale (%.2f %.2f %.2f) hsf %p\n", modelId,
        (unsigned)modelP->attr, modelP->pos.x, modelP->pos.y, modelP->pos.z, modelP->scale.x,
        modelP->scale.y, modelP->scale.z, (void *)hsf);
    if (hsf == NULL) {
        return;
    }
    OSReport("[CUSTOM]   %d objects, root %s type %u children %u\n", hsf->objectNum,
        hsf->root ? hsf->root->name : "(none)", hsf->root ? (unsigned)hsf->root->type : 0u,
        hsf->root ? (unsigned)hsf->root->mesh.childNum : 0u);
    for (i = 0; i < hsf->objectNum && i < 6; i++) {
        HSF_OBJECT *obj = &hsf->object[i];

        OSReport("[CUSTOM]   obj %d %s type %u flags %08x children %u base pos (%.0f %.0f %.0f) "
                 "scale (%.1f %.1f %.1f)\n", i, obj->name, (unsigned)obj->type, (unsigned)obj->flags,
            (unsigned)obj->mesh.childNum, obj->mesh.base.pos.x, obj->mesh.base.pos.y,
            obj->mesh.base.pos.z, obj->mesh.base.scale.x, obj->mesh.base.scale.y,
            obj->mesh.base.scale.z);
    }
}

/* Scans the archive: creates its HSF models and returns the space file's data number, or -1. */
static int ArchiveScan(void)
{
    HUDATASTAT *stat = HuDataDirRead(CUSTOM_DIR);
    int fileNum;
    int spaceNum = -1;
    int i;

    if (stat == NULL || stat->dirP == NULL) {
        OSReport("[CUSTOM] data/%s.bin not found in the mod folder\n", CUSTOM_BOARD_ID);
        return -1;
    }
    fileNum = (int)be32((const u8 *)stat->dirP);
    if (fileNum > CUSTOM_FILE_MAX) {
        fileNum = CUSTOM_FILE_MAX;
    }
    OSReport("[CUSTOM] data/%s.bin: %d files\n", CUSTOM_BOARD_ID, fileNum);
    for (i = 0; i < fileNum; i++) {
        int num = MOD_DATANUM(0, i);
        s32 size = HuDataGetSize(num);
        u8 *data = HuDataSelHeapReadNum(num, HU_MEMNUM_OVL, HEAP_MODEL);
        int check;

        if (data == NULL) {
            continue;
        }
        if (size >= 4 && memcmp(data, "HSFV", 4) == 0) {
            HuDataClose(data);
            if (modelNum < CUSTOM_MODEL_MAX) {
                modelMdl[modelNum] = mbObjCreate(num, NULL, FALSE);
                mbObjAttrSet(modelMdl[modelNum], HU3D_MOTATTR_LOOP);
                OSReport("[CUSTOM] file %d: model (%d bytes)\n", i, (int)size);
                ModelDump(modelMdl[modelNum]);
                modelNum++;
            }
            continue;
        }
        check = SpaceFileCheck(data, size);
        HuDataClose(data);
        if (check > 0 && spaceNum < 0) {
            OSReport("[CUSTOM] file %d: spaces (%d bytes)\n", i, (int)size);
            spaceNum = num;
        } else if (check < 0) {
            OSReport("[CUSTOM] file %d: space file in MP4/MP5 layout -- set the path's game to "
                     "\"Starlit Party (custom board)\" in Blender and build again\n", i);
        } else {
            OSReport("[CUSTOM] file %d: not used (%d bytes)\n", i, (int)size);
        }
    }
    return spaceNum;
}

/* Star candidates become blue spaces; also finds the board's centre and size for the cameras. */
static float SpacesPrepare(void)
{
    HuVecF pos;
    HuVecF minPos = { 1e9f, 1e9f, 1e9f };
    HuVecF maxPos = { -1e9f, -1e9f, -1e9f };
    int num = mbMasuRawNumGet();
    float size;
    int i;

    starListNum = 0;
    for (i = 1; i <= num; i++) {
        if (mbMasuTypeGet(i) == 7) {
            if (starListNum < CUSTOM_STAR_MAX) {
                starList[starListNum++] = i;
            }
            mbMasuTypeSet(i, 1);
        }
        mbMasuPosGet(i, &pos);
        if (pos.x < minPos.x) minPos.x = pos.x;
        if (pos.y < minPos.y) minPos.y = pos.y;
        if (pos.z < minPos.z) minPos.z = pos.z;
        if (pos.x > maxPos.x) maxPos.x = pos.x;
        if (pos.y > maxPos.y) maxPos.y = pos.y;
        if (pos.z > maxPos.z) maxPos.z = pos.z;
    }
    if (num <= 0) {
        return 3000.0f;
    }
    boardCenter.x = (minPos.x + maxPos.x) * 0.5f;
    boardCenter.y = minPos.y;
    boardCenter.z = (minPos.z + maxPos.z) * 0.5f;
    size = maxPos.x - minPos.x;
    if (maxPos.z - minPos.z > size) {
        size = maxPos.z - minPos.z;
    }
    OSReport("[CUSTOM] %d spaces, %d star candidates, size %.0f, centre (%.0f, %.0f, %.0f)\n", num,
        starListNum, size, boardCenter.x, boardCenter.y, boardCenter.z);
    return size;
}

static BOOL MasuTypeExists(int type)
{
    int num = mbMasuRawNumGet();
    int i;

    for (i = 1; i <= num; i++) {
        if (mbMasuTypeGet(i) == type) {
            return TRUE;
        }
    }
    return FALSE;
}

/* ---- Star ---- */

static void StarOrderShuffle(void)
{
    int i;

    work->starIndex = 0;
    work->starCount = (u8)starListNum;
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
    if (starListNum <= 0 || work->starCount == 0) {
        starMasuId = 0;
        OSReport("[CUSTOM] no Star spaces on this board\n");
        return;
    }
    starMasuId = starList[work->starOrder[work->starIndex % work->starCount] % starListNum];
    OSReport("[CUSTOM] star at space %d (candidate %d of %d)\n", starMasuId,
        work->starIndex % work->starCount + 1, work->starCount);
    mbMasuTypeSet(starMasuId, 7);
    mbStarMasuNextSet(starMasuId);
}

/* mbStarMoveHookSet: after a star purchase the old space reverts and the next candidate is used. */
static void StarMove(void)
{
    if (starMasuId > 0) {
        mbMasuTypeSet(starMasuId, 1);
    }
    work->starIndex = (u8)((work->starIndex + 1) % (work->starCount ? work->starCount : 1));
    StarMasuActivate();
}

/* ---- Happening space: coins found or lost ---- */

static int CustomMasuHatena(int playerNo, s16 masuId)
{
    int coins;
    BOOL gainF = mbRandMod(3) != 0;

    mbMoveNumDispSet(playerNo, FALSE);
    if (gainF) {
        coins = 5 + mbRandMod(11);
        sprintf(hatenaMes[0], "A lucky breeze!\nYou found %d coins!", coins);
        Mp4TextEncode(hatenaMes[1], hatenaMes[0]);
        mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
        mbPlayerWinLoseVoicePlay(playerNo, 12, MSM_SE_CHARVOICE_MARIO + 6);
    } else {
        coins = mbPlayerCoinGet(playerNo);
        if (coins > 5) {
            coins = 5;
        }
        sprintf(hatenaMes[0], "Oh no, a hole in your pocket!\nYou dropped %d coins.", coins);
        Mp4TextEncode(hatenaMes[1], hatenaMes[0]);
        coins = -coins;
    }
    OSReport("[CUSTOM] happening at space %d: player %d %+d coins\n", masuId, playerNo, coins);
    mbWinCreate(2, (u32)(uintptr_t)hatenaMes[1], -1);
    mbWinTopWait();
    mbPlayerCoinAdd(playerNo, coins);
    mbMoveNumDispSet(playerNo, TRUE);
    return TRUE;
}

/* ---- Lighting ----
 * MP6 boards light their scenery with static lights taken from light objects in the board model
 * (Hu3DModelLightInfoSet). Models from the Blender plugin have none, so a static sun is added instead; the
 * engine's own global light (mbLightSet) only lights characters. The background is a sky colour
 * (MP6 boards have sky models and leave it black). */

extern void mbLightFuncSet(void (*lightSetHook)(void), void (*lightResetHook)(void)); /* board.c */

static void CustomLightSet(void)
{
    HU3D_LIGHTID lightId;

    Hu3DBGColorSet(110, 170, 235);
    if (modelNum > 0 && Hu3DModelLightInfoSet(mbObjModelIDGet(modelMdl[0]), TRUE) > 0) {
        return;
    }
    lightId = Hu3DGLightCreate(0.0f, 5000.0f, 3000.0f, 0.35f, -1.0f, -0.55f, 255, 250, 235);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

static void CustomLightReset(void)
{
}

/* ---- Board setup ---- */

static void CustomCreate(void)
{
    int spaceNum;
    float size;
    float dist;

    HuAudSndGrpSetSet(MSM_GRP_BRD01);
    work = (CUSTOMWORK *)GwSystem.boardWork;
    if (mbSaveNewF) {
        memset(work, 0, sizeof(CUSTOMWORK));
    }
    mbObjDirSet(CUSTOM_DIR, CUSTOM_DIR); /* one model set for day and night */
    spaceNum = ArchiveScan();
    if (spaceNum < 0) {
        OSPanic(__FILE__, __LINE__, "custom board: no space file in data/" CUSTOM_BOARD_ID ".bin");
    }
    mbMasuInit(spaceNum);
    size = SpacesPrepare();

    mbScrollInit(0);                    /* free camera without collision bounds */
    mbCapThrowColCreate(MB_MODEL_NONE); /* orb throws skip the collision test */
    if (MasuTypeExists(9)) {
        mbev_ShopInit(DATANUM(DATA_w01, 22)); /* Towering Treetop's day shop model */
    }

    if (mbSaveNewF) {
        StarOrderShuffle();
    }
    StarMasuActivate();
    mbStarMoveHookSet(StarMove);
    mbev_MasuMp4CustomSet(Mp4OrbGiftMasuExec);
    mbev_MasuHatenaSet(CustomMasuHatena);
    mbLightFuncSet(CustomLightSet, CustomLightReset);

    dist = size * 1.1f;
    if (dist < 4000.0f) dist = 4000.0f;
    if (dist > 16000.0f) dist = 16000.0f;
    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    mbOpeningViewSet(&openingRot, &boardCenter, dist);
    mbMapCameraSet(NULL, &boardCenter, dist * 1.3f);
    HuDataDirClose(CUSTOM_DIR);
}

static void CustomKill(void)
{
}

static void ObjectSetup(void)
{
    GWPartySet(TRUE);
    mbObjectSetup(0, CustomCreate, CustomKill); /* board slot 0's engine tables for now */
}

/* Overlay entry points (src/os/dll_bridge.c MP4_MODULE_DLLS); the bridge defines modw30_ctors. */
extern const VoidFunc modw30_ctors[];

int modw30_prolog(void)
{
    const VoidFunc *ctors = modw30_ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void modw30_epilog(void)
{
}
