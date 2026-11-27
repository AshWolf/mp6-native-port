/* Custom boards w30-w39: boards built in Blender with the Blender GCN Mario Party plugin, played on
 * MP6's board engine.
 *
 * The plugin's Build writes data/w3n.bin (a HuData archive) into the mod folder; Starlit reads it
 * through the "mod:" disc source (src/mp4/mp4_dvd.c) as data directory MOD_DIR_BASE + n. This one
 * overlay (modw30dll) plays whichever board is active (src/mp4/mod_board.h: picked from Party
 * Mode's board picker with Y, else MP6_MOD_BOARD=n, else the first board found). Its settings
 * file data/w3n.ini gives the name, music, sky and sun, shop model and the MP6 board whose engine
 * tables are used (src/mp4/mod_board.c lists the keys). It needs no per-board code: it scans the
 * archive and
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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"
#include "../../../src/mp4/mod_board.h"

#define CUSTOM_BOARD_ID (boardInfo->id)
#define CUSTOM_DIR MOD_DATANUM(boardIndex, 0) /* data/w3n.bin in the mod folder */
#define CUSTOM_FILE(i) MOD_DATANUM(boardIndex, (i))
#define CUSTOM_FILE_MAX 64
#define CUSTOM_MODEL_MAX 16
#define CUSTOM_STAR_MAX 12

extern void mbStarMoveHookSet(void (*hook)(void));
extern void mbStarMasuNextSet(int masuId);
extern void mbev_MasuMp4CustomSet(MASUEVENTHOOK hook); /* board/masu.c MP4 patch */
extern void mbev_ShopInit(int dataNum);               /* board/shopevent.c */
extern BOOL mbSaveNewF;                               /* board/board.c */
extern void mbMusBoardOverrideSet(int dayMusId, int nightMusId); /* board/audio.c MOD patch */
extern void mbOpeningWelcomeSet(u32 mess);                       /* board/opening.c MOD patch */
typedef void (*VoidFunc)(void);

/* Saved across overlays (minigames) in GwSystem.boardWork, after the active-board tag. */
typedef struct {
    u8 starIndex;
    u8 starCount;
    u8 starOrder[CUSTOM_STAR_MAX];
} CUSTOMWORK;
typedef char CustomWorkSizeCheck[sizeof(CUSTOMWORK) <= GW_BOARD_WORK_SIZE - MOD_BOARD_WORK_OFS ? 1 : -1];

static int boardIndex;                  /* n of data/w3n.bin */
static const MODBOARDINFO *boardInfo;   /* its settings */
static CUSTOMWORK *work;
static s16 modelMdl[CUSTOM_MODEL_MAX];
static int modelNum;
static s16 starList[CUSTOM_STAR_MAX]; /* star candidate spaces, in space order */
static int starListNum;
static s16 starMasuId;
static HuVecF boardCenter;
static HuVecF openingRot = { -45.0f, 0.0f, 0.0f };
static char hatenaMes[2][160];
static char welcomeMes[MOD_BOARD_WELCOME_MAX + MOD_BOARD_NAME_MAX + 32];
static MBCAMERALOOKATFUNC cameraLookAtOrig;
static float orbitCentre[2]; /* game x, z */
static float orbitRadius[2];
static float orbitYaw;
static BOOL orbitYawSet;

void modw30_reset(void)
{
    int i;

    cameraLookAtOrig = NULL;
    orbitYaw = 0.0f;
    orbitYawSet = FALSE;
    work = NULL;
    boardIndex = 0;
    boardInfo = NULL;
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
        int num = CUSTOM_FILE(i);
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
        sprintf(hatenaMes[0], "A lucky breeze!\nYou found %d coins!#", coins);
        Mp4TextEncode(hatenaMes[1], hatenaMes[0]);
        mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
        mbPlayerWinLoseVoicePlay(playerNo, 12, MSM_SE_CHARVOICE_MARIO + 6);
    } else {
        coins = mbPlayerCoinGet(playerNo);
        if (coins > 5) {
            coins = 5;
        }
        sprintf(hatenaMes[0], "Oh no, a hole in your pocket!\nYou dropped %d coins.#", coins);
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
    int night = GwSystem.curTime != FALSE;
    const u8 *sky = boardInfo->sky[night];
    const u8 *sun = boardInfo->sun[night];

    Hu3DBGColorSet(sky[0], sky[1], sky[2]);
    if (modelNum > 0 && Hu3DModelLightInfoSet(mbObjModelIDGet(modelMdl[0]), TRUE) > 0) {
        return;
    }
    lightId = Hu3DGLightCreate(0.0f, 5000.0f, 3000.0f, boardInfo->sunDir[0], boardInfo->sunDir[1],
        boardInfo->sunDir[2], sun[0], sun[1], sun[2]);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

static void CustomLightReset(void)
{
}

/* ---- Shop ----
 * The shop model comes from an MP6 board that sets its shop up with plain mbev_ShopInit (Faire
 * Square, Castaway Bay, Clockwork Castle) or Towering Treetop's day model. E. Gadd's Garage and
 * Snowflake Lake attach extra display objects to theirs, so they fall back to Faire Square. */

static int ShopDataNumGet(int board)
{
    switch (board) {
    case MOD_MP6_TREETOP:
        return DATANUM(DATA_w01, 22);
    case MOD_MP6_CASTAWAY:
        return DATANUM(DATA_w05, 14);
    case MOD_MP6_CLOCKWORK:
        return DATANUM(DATA_w06, 2);
    default:
        return DATANUM(DATA_w03, 2);
    }
}

/* ---- Opening greeting ---- */

/* Laid out like MP6's own greeting (messdata BOARD_OPENING): the guide's portrait covers the start
 * of each line, so every line begins with four fixed spaces, the board name is in colour 5, and
 * the message ends by waiting for a button. */
static void WelcomeSet(void)
{
    char plain[sizeof(welcomeMes)];
    char *out = welcomeMes;

    if (boardInfo->welcome[0] != '\0') {
        const char *src = boardInfo->welcome;
        size_t n = 0;

        memcpy(plain, "____", 4);
        n = 4;
        for (; *src && n + 6 < sizeof(plain); src++) {
            plain[n++] = *src;
            if (*src == '\n') {
                memcpy(plain + n, "____", 4);
                n += 4;
            }
        }
        plain[n++] = '#';
        plain[n] = '\0';
        Mp4TextEncode(welcomeMes, plain);
    } else {
        Mp4TextEncode(out, "____Welcome to ");
        out += strlen(out);
        *out++ = 0x1E; /* colour */
        *out++ = 0x05;
        Mp4TextEncode(out, boardInfo->name);
        out += strlen(out);
        *out++ = 0x1E;
        *out++ = 0x08; /* back to the normal colour */
        Mp4TextEncode(out, "!#");
    }
    mbOpeningWelcomeSet((u32)(uintptr_t)welcomeMes);
}

/* ---- Camera ----
 * MP6's board camera always looks from the front (+z) at a fixed tilt and distance, so on a board
 * with something tall in the middle players behind it are hidden. With "camera = orbit" the camera
 * swings round the orbit centre to look at its focus from outside: its yaw follows the focus's
 * direction from the centre, fading back to MP6's front view near the centre. camera_zoom and
 * camera_pitch scale the distance and add tilt. The hook wraps the engine's own look-at (which
 * builds the eye from rot and zoom) and puts rot and zoom back afterwards, so the camera's own
 * motion code never sees the change. */

static float AngleWrap(float a)
{
    while (a > 180.0f) a -= 360.0f;
    while (a < -180.0f) a += 360.0f;
    return a;
}

static void CustomCameraLookAt(MBCAMERA *cameraP)
{
    float rotX = cameraP->rot.x;
    float rotY = cameraP->rot.y;
    float zoom = cameraP->zoom;

    if (boardInfo->cameraOrbit) {
        float dx = cameraP->center.x - orbitCentre[0];
        float dz = cameraP->center.z - orbitCentre[1];
        float r = sqrtf(dx * dx + dz * dz);
        float w = (r - orbitRadius[0]) / (orbitRadius[1] - orbitRadius[0]);
        float target;

        if (w < 0.0f) w = 0.0f;
        if (w > 1.0f) w = 1.0f;
        w = w * w * (3.0f - 2.0f * w);
        target = w > 0.0f ? AngleWrap(atan2f(dx, dz) * 57.29578f) * w : 0.0f;
        if (!orbitYawSet) {
            orbitYaw = target;
            orbitYawSet = TRUE;
        } else {
            orbitYaw = AngleWrap(orbitYaw + AngleWrap(target - orbitYaw) * 0.12f);
        }
        cameraP->rot.y = rotY + orbitYaw;
    }
    cameraP->rot.x = rotX + boardInfo->cameraPitch;
    if (cameraP->rot.x < -85.0f) cameraP->rot.x = -85.0f;
    cameraP->zoom = zoom * boardInfo->cameraZoom;
    cameraLookAtOrig(cameraP);
    cameraP->rot.x = rotX;
    cameraP->rot.y = rotY;
    cameraP->zoom = zoom;
}

static void CameraSetup(float size)
{
    if (!boardInfo->cameraOrbit && boardInfo->cameraZoom == 1.0f && boardInfo->cameraPitch == 0.0f) {
        return;
    }
    if (boardInfo->orbitCentreSet) {
        orbitCentre[0] = boardInfo->orbitCentre[0];
        orbitCentre[1] = -boardInfo->orbitCentre[1]; /* Blender y is game -z */
    } else {
        orbitCentre[0] = boardCenter.x;
        orbitCentre[1] = boardCenter.z;
    }
    if (boardInfo->orbitRadius[1] > 0.0f) {
        orbitRadius[0] = boardInfo->orbitRadius[0];
        orbitRadius[1] = boardInfo->orbitRadius[1];
    } else {
        orbitRadius[0] = size * 0.2f;
        orbitRadius[1] = size * 0.4f;
    }
    orbitYawSet = FALSE;
    cameraLookAtOrig = mbCameraGet()->lookAtFunc;
    mbCameraLookAtFuncSet(CustomCameraLookAt);
    OSReport("[CUSTOM] camera %s: centre (%.0f, %.0f), orbit radius %.0f-%.0f, zoom x%.2f, pitch %+.0f\n",
        boardInfo->cameraOrbit ? "orbit" : "fixed", orbitCentre[0], orbitCentre[1], orbitRadius[0],
        orbitRadius[1], boardInfo->cameraZoom, boardInfo->cameraPitch);
}

/* ---- Board setup ---- */

static void CustomCreate(void)
{
    int spaceNum;
    float size;
    float dist;

    HuAudSndGrpSetSet(MSM_GRP_BRD01);
    work = (CUSTOMWORK *)((u8 *)GwSystem.boardWork + MOD_BOARD_WORK_OFS);
    if (mbSaveNewF) {
        memset(work, 0, sizeof(CUSTOMWORK));
    }
    mbObjDirSet(CUSTOM_DIR, CUSTOM_DIR); /* one model set for day and night */
    spaceNum = ArchiveScan();
    if (spaceNum < 0) {
        OSPanic(__FILE__, __LINE__, "custom board: no space file in data/%s.bin", CUSTOM_BOARD_ID);
    }
    mbMasuInit(spaceNum);
    size = SpacesPrepare();

    mbScrollInit(0);                    /* free camera without collision bounds */
    mbCapThrowColCreate(MB_MODEL_NONE); /* orb throws skip the collision test */
    if (MasuTypeExists(9)) {
        mbev_ShopInit(ShopDataNumGet(boardInfo->shop));
    }

    if (mbSaveNewF) {
        StarOrderShuffle();
    }
    StarMasuActivate();
    mbStarMoveHookSet(StarMove);
    mbev_MasuMp4CustomSet(Mp4OrbGiftMasuExec);
    mbev_MasuHatenaSet(CustomMasuHatena);
    mbLightFuncSet(CustomLightSet, CustomLightReset);
    mbMusBoardOverrideSet(boardInfo->music[0], boardInfo->music[1]);
    WelcomeSet();

    dist = size * 1.1f;
    if (dist < 4000.0f) dist = 4000.0f;
    if (dist > 16000.0f) dist = 16000.0f;
    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    mbOpeningViewSet(&openingRot, &boardCenter, dist);
    mbMapCameraSet(NULL, &boardCenter, dist * 1.3f);
    CameraSetup(size);
    HuDataDirClose(CUSTOM_DIR);
}

static void CustomKill(void)
{
}

/* Picks the board to play: the party's active board, else MP6_MOD_BOARD=n, else the first one
 * in the mod folder. It becomes the active board, so it stays the same after minigames. */
static void BoardSelect(void)
{
    const char *env = getenv("MP6_MOD_BOARD");
    int n = ModBoardActiveGet();

    if (n < 0 && env != NULL && env[0] != '\0') {
        n = atoi(env);
        if (n >= 30) {
            n -= 30; /* MP6_MOD_BOARD=31 means w31 */
        }
    }
    if (ModBoardInfoGet(n) == NULL) {
        int first = ModBoardListBoard(0);

        if (n >= 0) {
            OSReport("[CUSTOM] board w3%d not found in the mod folder\n", n);
        }
        n = first;
    }
    if (n < 0) {
        OSPanic(__FILE__, __LINE__, "custom board: no data/w3n.bin boards in the mod folder");
    }
    boardIndex = n;
    boardInfo = ModBoardInfoGet(n);
    ModBoardActiveSet(n);
    OSReport("[CUSTOM] playing %s \"%s\" (MP6 tables of board %d)\n", boardInfo->id, boardInfo->name,
        boardInfo->base);
}

static void ObjectSetup(void)
{
    GWPartySet(TRUE);
    BoardSelect();
    mbObjectSetup(boardInfo->base, CustomCreate, CustomKill);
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
