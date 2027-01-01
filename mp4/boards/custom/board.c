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
 *     candidate of a shuffled list, which is shuffled anew when used up. Inactive candidates are blue spaces.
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
#include "mp6_console.h"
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
#include "board_script.h"
#include "arms.h"
#include "loose.h"
#include "beam.h"
#include "stages.h"
#include "boo.h"
#include "present.h"
#include "happenings.h"
#include "lines.h"
#include "mp6_vtx_light.h"

#define CUSTOM_BOARD_ID (boardInfo->id)
#define CUSTOM_DIR MOD_DATANUM(boardIndex, 0) /* data/w3n.bin in the mod folder */
#define CUSTOM_FILE(i) MOD_DATANUM(boardIndex, (i))
#define CUSTOM_FILE_MAX 96
#define CUSTOM_MODEL_MAX 64 /* room templates are one model each */
#define CUSTOM_STAR_MAX 12

extern void mbStarMoveHookSet(void (*hook)(void));
extern void mbStarMasuNextSet(int masuId);
extern void mbStarMasuObjKill(int masuId); /* star.c patch */
extern void mbev_MasuMp4CustomSet(MASUEVENTHOOK hook); /* board/masu.c MP4 patch */
extern void mbCapListInit(void *list);                /* board/capsule.c: a CAPSULE_LIST array */
extern void mbCapMasuCapsuleSet(int masuId, int capsuleNo, int playerNo); /* board/capsule.c: a trap on a space */
extern int mbCapMasuNextGet(int playerNo);            /* board/capsule.c: an orb space's orb */
static void OrbOddsTest(void);
extern void mbev_ShopInit(int dataNum);               /* board/shopevent.c */
extern void mbev_ShopScaleSet(float scale);           /* board/shopevent.c, Starlit patch */
extern BOOL mbSaveNewF;                               /* board/board.c */
extern void mbMusBoardOverrideSet(int dayMusId, int nightMusId); /* board/audio.c MOD patch */
extern void mbOpeningWelcomeSet(u32 mess);                       /* board/opening.c MOD patch */
extern void mbScrollWrapSet(float periodX, float periodZ, float centreX, float centreZ); /* board/scroll.c MOD patch */
extern void mbMapCameraSet(const HuVecF *rot, const HuVecF *pos, float zoom);           /* board/scroll.c */
extern BOOL mbExitCheck(void);
extern void mbMapSprAdd(int type, s16 id);                                                /* board/scroll.c */
extern void mbMapHookSet(void (*hook)(BOOL enterF));                                    /* board/scroll.c */
extern void mbScrollInit(int dataNum);                                                  /* board/scroll.c */
extern int mbCapThrowColCreate(int dataNum);                                            /* board/capsule.c */
extern void mbObjectSetup(s32 boardNo, void (*boardInit)(void), void (*boardClose)(void)); /* board/board.c */
extern void mbScrollHookSet(void (*hook)(BOOL enterF));                                 /* board/scroll.c */
extern void mbScrollWrapFarSet(float periodX, float periodZ, float farX, float farZ, float centreX,
    float centreZ);                                                                        /* board/scroll.c */
typedef void (*VoidFunc)(void);

/* Saved across overlays (minigames) in GwSystem.boardWork, after the active-board tag. */
typedef struct {
    u8 starIndex;
    u8 starCount;
    u8 starOrder[CUSTOM_STAR_MAX];
    u8 script[BOARD_SCRIPT_SAVE_SIZE]; /* the board script's own bytes */
    u8 booMet;                         /* boo.c: bit per player, met tonight */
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
static HuVecF boardMin, boardMax; /* the spaces' extent */
static HuVecF openingRot = { -45.0f, 0.0f, 0.0f };
static char hatenaMes[2][160];
static char welcomeMes[MOD_BOARD_WELCOME_MAX + MOD_BOARD_NAME_MAX + 32];
static MBCAMERALOOKATFUNC cameraLookAtOrig;
static float orbitCentre[2]; /* game x, z */
static float orbitRadius[2];
static float orbitYaw;
static BOOL orbitYawSet;
/* Wrap (settings "wrap"): the repeat period in game x and z, 0 = none. */
static float wrapX, wrapZ;
/* Ghost spaces: unlinked copies of real spaces, placed one period past an edge so the board looks
 * continuous there. ghostTwin[id] is the real space a ghost copies, 0 for real spaces. */
static s16 ghostTwin[MASU_MAX + 1];
static int ghostNum;
static HuVecF wrapStepDest[GW_PLAYER_MAX]; /* where this step walks to: past the edge */
static HuVecF wrapStepShift[GW_PLAYER_MAX]; /* then player and camera move back by this */
/* Free-look padding (settings "freelook_pad"): while free-look is open the seam model is hidden and
 * padding blocks are drawn all round the board, tiled in a repeating pattern. Once the view is far
 * enough out that the board can't be seen, it is held inside that pattern (scroll.c far wrap), so
 * the padding goes on forever and never leads back to the board. */
#define PAD_VIEW 6000.0f /* padding blocks further than this from the view centre are not drawn */
static BOOL freeLookF;
static float padX, padZ;     /* pattern period */
static BOOL padBoardHiddenF; /* the board models are hidden: the view is far out in the padding */
/* Room lighting (settings "light_grid"): materials named L<i>_<j>_... light with their room. */
#define LIGHT_MAT_MAX 2048 /* a 16x16 board's room materials plus padding */
#define LIGHT_ROOM_MAX MOD_BOARD_ROOM_MAX /* 16x16 */
#define LIGHT_ROOM_PAD -1
typedef struct {
    HSF_MATERIAL *mat;
    s16 room;           /* room number j * rooms east + i, or LIGHT_ROOM_PAD */
    s8 padLevel;        /* LIGHT_ROOM_PAD: P<level>_... (P_... is dark) */
    u8 color[3];
    u8 litColor[3];
} LIGHTMAT;
static LIGHTMAT lightMat[LIGHT_MAT_MAX];
static int lightMatNum;
static float roomLight[LIGHT_ROOM_MAX];
static s8 roomLevel[LIGHT_ROOM_MAX];
static OMOBJ *lightObj;
/* Spaces in dark rooms are hidden, and so is anything standing on them (orbs). */
#define MASU_MATTR_DARK 0x40000000
static s16 masuRoom[MASU_MAX + 1]; /* room numbers pass 127 on boards over 11x11 */
static u8 darkModelHid[HU3D_MODEL_MAX];
/* Per-room state that outlives the board overlay: minigames reload it, and modw30_reset leaves this
 * alone. Cleared when a party starts or the board changes. Not in the save file (the board's saved
 * bytes, GwSystem.boardWork, are 28). */
#define TRAIL_MAX 16 /* two_way: spaces remembered behind each player (orb range behind is 5 shown) */
typedef struct {
    int board;                   /* boardIndex it belongs to, -1 = none yet */
    u8 seen[LIGHT_ROOM_MAX / 8]; /* rooms a player has been in, one bit each */
    u8 tmpl[LIGHT_ROOM_MAX];     /* room_templates boards: each room's template */
    u8 rot[LIGHT_ROOM_MAX];      /* and its quarter turns, anticlockwise from above */
    s16 trail[GW_PLAYER_MAX][TRAIL_MAX]; /* two_way: spaces each player walked, most recent first
                                          * ([0] = the one they came from), 0 = none */
    s16 last[GW_PLAYER_MAX];     /* two_way: where that player was last seen */
} ROOMSTORE;
static ROOMSTORE roomStore = { -1 };
/* Room templates (settings "room_templates" + "room_cells"): every room is a template model built at
 * the origin, drawn by the board itself at its place and turn, with that room's light. */
#define ROOM_VIEW 6000.0f   /* rooms further than this from the view centre are not drawn */
#define ROOM_DRAW_MIN 0.02f /* rooms darker than this are not drawn at all */
#define TMPL_MAT_MAX 2048
typedef struct {
    HSF_MATERIAL *mat;
    u8 color[3];
    u8 litColor[3];
} TMPLMAT;
static BOOL roomTmplF;
static BOOL twoWayF;       /* settings "two_way": see TwoWaySetup */
static OMOBJ *twoWayObj;
static TMPLMAT tmplMat[TMPL_MAT_MAX];
static int tmplMatTotal;
static s16 tmplMatFirst[CUSTOM_MODEL_MAX];
static s16 tmplMatNum[CUSTOM_MODEL_MAX];

void modw30_reset(void)
{
    int i;

    wrapX = wrapZ = 0.0f;
    freeLookF = FALSE;
    padX = padZ = 0.0f;
    padBoardHiddenF = FALSE;
    lightMatNum = 0;
    lightObj = NULL;
    memset(darkModelHid, 0, sizeof(darkModelHid));
    roomTmplF = FALSE;
    tmplMatTotal = 0;
    twoWayF = FALSE;
    twoWayObj = NULL;
    ghostNum = 0;
    memset(ghostTwin, 0, sizeof(ghostTwin));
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
        if (boardInfo != NULL && i == boardInfo->shyGuyFile) {
            continue; /* village.c loads it when an event needs it */
        }
        if (boardInfo != NULL && i >= boardInfo->presentFile && i < boardInfo->presentFile + boardInfo->presentFileNum) {
            continue; /* and present.c these */
        }
        if (boardInfo != NULL && i >= boardInfo->itemFile && i < boardInfo->itemFile + boardInfo->itemFileNum) {
            continue; /* and the board script these */
        }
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
            if (starListNum < CUSTOM_STAR_MAX && ghostTwin[i] == 0) {
                starList[starListNum++] = i;
            }
            mbMasuTypeSet(i, 1);
        }
        if (ghostTwin[i] != 0) {
            continue; /* ghosts lie outside the board proper */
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
    boardMin = minPos;
    boardMax = maxPos;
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

/* ---- Wrap ----
 * With "wrap = W D" the board repeats every W in x and D in z, like a torus. A link between two
 * spaces that lie about a period apart (the last space on one edge and the first on the opposite
 * edge) is walked as one ordinary step across the edge: the board takes over that step
 * (mbPlayerMoveHookSet), walks the player to where the far space would be if the board continued
 * past the edge, then moves the player and the camera back by one period in the same frame.
 * The board model repeats its edge rooms past every edge, and unlinked "ghost" spaces there copy
 * the real spaces' types, so the view after the shift is the same as before it. */

/* The period vector that best explains the step a -> b; zero when the step doesn't wrap. */
static void WrapShiftCalc(const HuVecF *a, const HuVecF *b, HuVecF *shift)
{
    shift->x = wrapX > 0.0f ? roundf((b->x - a->x) / wrapX) * wrapX : 0.0f;
    shift->y = 0.0f;
    shift->z = wrapZ > 0.0f ? roundf((b->z - a->z) / wrapZ) * wrapZ : 0.0f;
}

/* Finds the ghost spaces (no links in or out, not the start) and the real space each one copies. */
static void WrapSetup(void)
{
    static u8 linkedF[MASU_MAX + 1];
    int num = mbMasuRawNumGet();
    int i, j, l;

    wrapX = boardInfo->wrap[0];
    wrapZ = boardInfo->wrap[1]; /* Blender y is game -z; the period's sign doesn't matter */
    ghostNum = 0;
    memset(ghostTwin, 0, sizeof(ghostTwin));
    if (wrapX <= 0.0f && wrapZ <= 0.0f) {
        return;
    }
    if (num > MASU_MAX) {
        num = MASU_MAX;
    }
    memset(linkedF, 0, sizeof(linkedF));
    for (i = 1; i <= num; i++) {
        MASU *masu = mbMasuGet(i);

        if (masu->linkNum > 0) {
            linkedF[i] = TRUE;
        }
        for (l = 0; l < masu->linkNum && l < MASU_LINK_MAX; l++) {
            if (masu->linkTbl[l] >= 1 && masu->linkTbl[l] <= num) {
                linkedF[masu->linkTbl[l]] = TRUE;
            }
        }
    }
    for (i = 1; i <= num; i++) {
        HuVecF gpos;

        if (linkedF[i] || (mbMasuGet(i)->flag & MASU_FLAG_START)) {
            continue;
        }
        mbMasuPosGet(i, &gpos);
        for (j = 1; j <= num; j++) {
            HuVecF rpos;
            HuVecF shift;

            if (!linkedF[j]) {
                continue;
            }
            mbMasuPosGet(j, &rpos);
            WrapShiftCalc(&rpos, &gpos, &shift);
            if ((shift.x != 0.0f || shift.z != 0.0f) && fabsf(gpos.x - shift.x - rpos.x) < 4.0f &&
                fabsf(gpos.z - shift.z - rpos.z) < 4.0f && fabsf(gpos.y - rpos.y) < 4.0f) {
                ghostTwin[i] = (s16)j;
                ghostNum++;
                break;
            }
        }
        if (ghostTwin[i] == 0) {
            OSReport("[CUSTOM] wrap: unlinked space %d copies no space\n", i);
        }
    }
    OSReport("[CUSTOM] wrap %.0f x %.0f: %d ghost spaces\n", wrapX, wrapZ, ghostNum);
}

/* Ghost spaces show their real space's current type. */
static void GhostSync(void)
{
    int num = mbMasuRawNumGet();
    int i;

    for (i = 1; i <= num && i <= MASU_MAX; i++) {
        if (ghostTwin[i] != 0) {
            mbMasuTypeSet(i, mbMasuTypeGet(ghostTwin[i]));
        }
    }
}

/* mbPlayerMoveHookSet: walks the wrapping step past the edge, then moves player and camera by
 * the period (wrapStepShift = real space - the spot past the edge). */
static void WrapStep(int playerNo)
{
    MBCAMERA *cameraP = mbCameraGet();
    HuVecF pos;

    mbPlayerWorkGet(playerNo)->masuMoveF = TRUE;
    mbPlayerMasuMovePos(playerNo, &wrapStepDest[playerNo], TRUE);
    mbPlayerWorkGet(playerNo)->masuMoveF = FALSE;
    mbPlayerPosGet(playerNo, &pos);
    pos.x += wrapStepShift[playerNo].x; /* from past the edge to the real space */
    pos.z += wrapStepShift[playerNo].z;
    mbPlayerPosSetV(playerNo, &pos);
    cameraP->center.x += wrapStepShift[playerNo].x;
    cameraP->center.z += wrapStepShift[playerNo].z;
    OSReport("[CUSTOM] wrap: player %d crossed to space %d (shift %.0f, %.0f)\n", playerNo,
        GwPlayer[playerNo].masuIdNext, wrapStepShift[playerNo].x, wrapStepShift[playerNo].z);
}

/* Edge copies: after each draw layer, every model near an edge (players, the Star, effects,
 * anything but the board model itself) is drawn again one period over, so it also shows past
 * the opposite edge, where a player about to cross can see it. The board model already contains
 * its own copies. */
#define WRAP_COPY_MARGIN 1500.0f

static BOOL EdgeCopySkip(HU3D_MODELID modelId)
{
    int i;

    for (i = 0; i < modelNum; i++) {
        if (mbObjModelIDGet(modelMdl[i]) == modelId) {
            return TRUE;
        }
    }
    return FALSE;
}

#define WRAP_COPY_VIEW 4200.0f /* copies further than this from the view centre are not drawn */

static BOOL BoardModelIs(HU3D_MODELID modelId)
{
    return EdgeCopySkip(modelId);
}

static void EdgeCopyDraw(HU3D_MODEL *modelP, float x, float z, BOOL *drawnF)
{
    Mtx temp, final;

    if (!*drawnF) {
        Hu3DDrawPreInit();
        *drawnF = TRUE;
    }
    mtxRot(temp, modelP->rot.x, modelP->rot.y, modelP->rot.z);
    mtxScaleCat(temp, modelP->scale.x, modelP->scale.y, modelP->scale.z);
    mtxTransCat(temp, x, modelP->pos.y, z);
    PSMTXConcat(Hu3DCameraMtx, temp, final);
    PSMTXConcat(final, modelP->mtx, final);
    Hu3DDraw(modelP, final, &modelP->scale);
}

static BOOL PadModelIs(int i)
{
    int first = boardInfo->freelookModel[1];

    return first >= 0 && i >= first && i < first + boardInfo->freelookPadVariants && i < modelNum;
}

/* Free-look: the board models other than the seam copies and the padding blocks */
static void PadBoardDispSet(BOOL dispF)
{
    int i;

    padBoardHiddenF = !dispF;
    for (i = 0; i < modelNum; i++) {
        if (i != boardInfo->freelookModel[0] && !PadModelIs(i)) {
            mbObjDispSet(modelMdl[i], dispF);
        }
    }
}

static int PadMod(int a, int n)
{
    a %= n;
    return a < 0 ? a + n : a;
}

/* Free-look: padding blocks on every block square outside the board near the view. Squares are
 * counted from the board's north-west corner (light grid order: east and south). */
static void PadDraw(s16 layer, HuVecF *view, BOOL *drawnF)
{
    float block = boardInfo->freelookPad;
    int tile = boardInfo->freelookPadTile;
    int variants = boardInfo->freelookPadVariants;
    int first = boardInfo->freelookModel[1];
    float x0 = boardCenter.x - wrapX * 0.5f; /* west edge */
    float z0 = boardCenter.z + wrapZ * 0.5f; /* blocks are built going north from z0 */
    int nx = (int)(wrapX / block + 0.5f), nz = (int)(wrapZ / block + 0.5f);
    int bx0 = (int)floorf((view->x - PAD_VIEW - x0) / block), bx1 = (int)floorf((view->x + PAD_VIEW - x0) / block);
    int bz0 = (int)floorf((z0 - view->z - PAD_VIEW) / block), bz1 = (int)floorf((z0 - view->z + PAD_VIEW) / block);
    int bx, bz;
    for (bx = bx0; bx <= bx1; bx++) {
        for (bz = bz0; bz <= bz1; bz++) {
            int mx = PadMod(bx, tile), mz = PadMod(bz, tile);
            int dx = bx < 0 ? -bx : bx >= nx ? bx - nx + 1 : 0;
            int dz = bz < 0 ? -bz : bz >= nz ? bz - nz + 1 : 0;
            int v;
            HU3D_MODEL *modelP;

            if (dx == 0 && dz == 0) {
                continue; /* the board */
            }
            if (boardInfo->freelookPattern[0] != '\0') {
                char c = mz * tile + mx < (int)strlen(boardInfo->freelookPattern)
                    ? boardInfo->freelookPattern[mz * tile + mx] : '.';

                if (c == '.' || (dx > dz ? dx : dz) <= boardInfo->freelookNear) {
                    continue; /* darkness */
                }
                v = c - '0';
                if (v >= variants) {
                    continue;
                }
            } else {
                v = PadMod(mx * 3 + mz * 5 + mx * mz * 7 + (mx ^ mz), variants);
            }
            modelP = &Hu3DData[mbObjModelIDGet(modelMdl[first + v])];
            if (!modelP->hsf || modelP->layerNo != layer) {
                continue;
            }
            EdgeCopyDraw(modelP, x0 + bx * block, z0 - bz * block, drawnF);
        }
    }
}

static void RoomTmplDraw(s16 layer, const HuVecF *view, BOOL *drawnF);

/* Normal play: models near an edge (not the board models, which have their own seam copies) are
 * drawn again one period over. Free-look: only the padding blocks. Room-template boards draw their
 * rooms here too (RoomTmplDraw). */
static void EdgeCopyLayerHook(s16 layerNo)
{
    s16 layer = layerNo - HU3D_LAYER_HOOK_POST;
    float halfX = wrapX * 0.5f + WRAP_COPY_MARGIN;
    float halfZ = wrapZ * 0.5f + WRAP_COPY_MARGIN;
    HuVecF view = mbCameraGet()->center;
    HU3D_MODEL *modelP;
    BOOL drawnF = FALSE;
    int i, ox, oz;

    if (freeLookF) {
        if (roomTmplF) {
            RoomTmplDraw(layer, &view, &drawnF);
        } else {
            /* out of sight of the board: hide it, it may otherwise show at the edge of the fog */
            BOOL farF = fabsf(view.x - boardCenter.x) > wrapX * 0.5f + PAD_VIEW ||
                        fabsf(view.z - boardCenter.z) > wrapZ * 0.5f + PAD_VIEW;

            if (layer == 0 && farF != padBoardHiddenF) {
                PadBoardDispSet(!farF);
            }
            PadDraw(layer, &view, &drawnF);
        }
        if (drawnF) {
            Hu3DDrawPost();
        }
        return;
    }
    if (roomTmplF) {
        RoomTmplDraw(layer, &view, &drawnF);
    }
    if (wrapX <= 0.0f && wrapZ <= 0.0f) {
        if (drawnF) {
            Hu3DDrawPost();
        }
        return;
    }
    for (modelP = &Hu3DData[0], i = 0; i < HU3D_MODEL_MAX; i++, modelP++) {
        if (!modelP->hsf || modelP->layerNo != layer || (modelP->cameraBit & Hu3DCameraBit) == 0) {
            continue;
        }
        if (modelP->attr & (HU3D_ATTR_DISPOFF | HU3D_ATTR_MOTION_OFF | HU3D_ATTR_REFLECT_MODEL | HU3D_ATTR_HOOK | HU3D_ATTR_CAMERA)) {
            continue;
        }
        if (modelP->scale.x == 0.0f && modelP->scale.y == 0.0f && modelP->scale.z == 0.0f) {
            continue;
        }
        if (BoardModelIs(i)) {
            continue;
        }
        for (ox = -1; ox <= 1; ox++) {
            for (oz = -1; oz <= 1; oz++) {
                float x = modelP->pos.x + ox * wrapX;
                float z = modelP->pos.z + oz * wrapZ;

                if ((ox == 0 && oz == 0) || (ox != 0 && wrapX <= 0.0f) || (oz != 0 && wrapZ <= 0.0f)) {
                    continue;
                }
                if (fabsf(x - boardCenter.x) > halfX || fabsf(z - boardCenter.z) > halfZ) {
                    continue;
                }
                if (fabsf(x - view.x) > WRAP_COPY_VIEW || fabsf(z - view.z) > WRAP_COPY_VIEW) {
                    continue;
                }
                EdgeCopyDraw(modelP, x, z, &drawnF);
            }
        }
    }
    if (drawnF) {
        Hu3DDrawPost();
    }
}

/* mbScrollHookSet: free-look opens / closes (the screen is faded out both times). */
static void FreeLookHook(BOOL enterF)
{
    int hide = boardInfo->freelookModel[0];
    int num = mbMasuRawNumGet();
    int i;

    StagesLookAround(enterF);
    freeLookF = enterF;
    if (hide >= 0 && hide < modelNum) {
        mbObjDispSet(modelMdl[hide], !enterF);
    }
    if (enterF) {
        for (i = 1; i <= num && i <= MASU_MAX; i++) {
            if (ghostTwin[i] != 0) {
                mbMasuTypeSet(i, 0); /* ghosts would float in the padding */
            }
        }
        /* held at least this far out once it is out of sight of the board */
        float far = PAD_VIEW + (boardInfo->freelookNear + 1) * boardInfo->freelookPad;
        float farX = wrapX * 0.5f + far, farZ = wrapZ * 0.5f + far;

        if (roomTmplF) {
            /* past the Star-light ring (one board-width out) there is only darkness */
            farX = wrapX * 1.5f + ROOM_VIEW;
            farZ = wrapZ * 1.5f + ROOM_VIEW;
        }
        mbScrollWrapFarSet(padX, padZ, farX, farZ, boardCenter.x, boardCenter.z);
    } else {
        if (padBoardHiddenF) {
            PadBoardDispSet(TRUE);
        }
        GhostSync();
        mbScrollWrapSet(wrapX, wrapZ, boardCenter.x, boardCenter.z);
    }
}

static void FreeLookSetup(void)
{
    int i;

    freeLookF = FALSE;
    padBoardHiddenF = FALSE;
    if (roomTmplF && wrapX > 0.0f && wrapZ > 0.0f) {
        padX = wrapX; /* far out, the view moves back by whole boards */
        padZ = wrapZ;
        mbScrollHookSet(FreeLookHook);
        OSReport("[CUSTOM] free-look: the board, Star light one board out, darkness beyond\n");
        return;
    }
    if (boardInfo->freelookPad <= 0.0f || boardInfo->freelookModel[1] < 0 || wrapX <= 0.0f || wrapZ <= 0.0f) {
        return;
    }
    padX = boardInfo->freelookPad * boardInfo->freelookPadTile;
    padZ = padX;
    for (i = 0; i < modelNum; i++) {
        if (PadModelIs(i)) {
            mbObjDispSet(modelMdl[i], FALSE); /* only drawn as copies */
        }
    }
    mbScrollHookSet(FreeLookHook);
    OSReport("[CUSTOM] free-look padding: %d blocks of %.0f from model %d, pattern repeats every %.0f\n",
        boardInfo->freelookPadVariants, boardInfo->freelookPad, boardInfo->freelookModel[1], padX);
}

/* ---- Room lighting ---- */

static BOOL TemplateModelIs(int m)
{
    return roomTmplF && m >= boardInfo->roomTemplateFirst &&
           m < boardInfo->roomTemplateFirst + boardInfo->roomTemplateNum && m < modelNum;
}

/* A new party (or another board): no room found yet, every room as the settings place it. */
static void RoomStoreReset(void)
{
    int rooms = boardInfo->lightGridNum[0] * boardInfo->lightGridNum[1];

    memset(&roomStore, 0, sizeof(roomStore));
    roomStore.board = boardIndex;
    if (boardInfo->roomCellsSet && rooms <= LIGHT_ROOM_MAX) {
        memcpy(roomStore.tmpl, boardInfo->roomTemplate, rooms);
        memcpy(roomStore.rot, boardInfo->roomRot, rooms);
    }
}

/* The light_grid room a game position is in (wrapping), or -1 off the grid. */
static int RoomAt(const HuVecF *pos)
{
    float size = boardInfo->lightGrid[0];
    int nx = boardInfo->lightGridNum[0];
    int ny = boardInfo->lightGridNum[1];
    int i = (int)floorf((pos->x - boardInfo->lightGrid[1]) / size);
    int j = (int)floorf((-pos->z - boardInfo->lightGrid[2]) / size); /* Blender y is game -z */

    if (wrapX > 0.0f) {
        i = ((i % nx) + nx) % nx;
    }
    if (wrapZ > 0.0f) {
        j = ((j % ny) + ny) % ny;
    }
    if (i < 0 || i >= nx || j < 0 || j >= ny) {
        return -1;
    }
    return j * nx + i;
}

static int RoomNeighbour(int room, int di, int dj)
{
    int nx = boardInfo->lightGridNum[0];
    int ny = boardInfo->lightGridNum[1];
    int i = room % nx + di;
    int j = room / nx + dj;

    i = ((i % nx) + nx) % nx;
    j = ((j % ny) + ny) % ny;
    return j * nx + i;
}

/* 0 bright (a Star's room), 1 lit (next to one), 2 dim (visited), 3 dark. */
static void RoomLevelsCalc(void)
{
    int rooms = boardInfo->lightGridNum[0] * boardInfo->lightGridNum[1];
    int r, d;

    for (r = 0; r < rooms; r++) {
        roomLevel[r] = (roomStore.seen[r >> 3] & (1 << (r & 7))) ? 2 : 3;
    }
    if (starMasuId > 0) {
        HuVecF pos;
        int star;

        mbMasuPosGet(starMasuId, &pos);
        star = RoomAt(&pos);
        if (star >= 0) {
            static const s8 nb[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };

            for (d = 0; d < 4; d++) {
                r = RoomNeighbour(star, nb[d][0], nb[d][1]);
                if (roomLevel[r] > 1) {
                    roomLevel[r] = 1;
                }
            }
            roomLevel[star] = 0;
        }
    }
}

static void RoomSeenUpdate(void)
{
    int i;

    for (i = 0; i < GW_PLAYER_MAX; i++) {
        HuVecF pos;
        int r;

        if (GwPlayer[i].masuId <= 0) {
            continue;
        }
        mbMasuPosGet(GwPlayer[i].masuId, &pos);
        r = RoomAt(&pos);
        if (r >= 0 && !(roomStore.seen[r >> 3] & (1 << (r & 7)))) {
            roomStore.seen[r >> 3] |= (u8)(1 << (r & 7));
            OSReport("[CUSTOM] light: player %d found room %d,%d\n", i, r % boardInfo->lightGridNum[0],
                r / boardInfo->lightGridNum[0]);
        }
    }
}

static void LightApply(void)
{
    int k;

    for (k = 0; k < lightMatNum; k++) {
        LIGHTMAT *lm = &lightMat[k];
        float f = lm->room == LIGHT_ROOM_PAD ? boardInfo->lightLevels[(int)lm->padLevel] : roomLight[lm->room];
        float fc = f > 1.0f ? 1.0f : f;
        int c;

        for (c = 0; c < 3; c++) {
            float col = lm->color[c] * fc;
            float lit = lm->litColor[c] * f;

            lm->mat->color[c] = (u8)(col > 255.0f ? 255.0f : col);
            lm->mat->litColor[c] = (u8)(lit > 255.0f ? 255.0f : lit);
        }
    }
}

static BOOL RoomDarkIs(int r)
{
    float threshold = (boardInfo->lightLevels[2] + boardInfo->lightLevels[3]) * 0.5f;

    return r >= 0 && boardInfo->lightLevels[2] > boardInfo->lightLevels[3] && roomLight[r] < threshold;
}

static BOOL DarkModelIs(int i)
{
    HU3D_MODEL *modelP = &Hu3DData[i];
    int r, id, p, num = mbMasuRawNumGet();

    if (BoardModelIs(i)) {
        return FALSE;
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (mbPlayerModelIDGet(p) == i) {
            return FALSE;
        }
    }
    r = RoomAt(&modelP->pos);
    if (!RoomDarkIs(r)) {
        return FALSE;
    }
    for (id = 1; id <= num && id <= MASU_MAX; id++) {
        HuVecF pos;

        if (masuRoom[id] != r) {
            continue;
        }
        mbMasuPosGet(id, &pos);
        if (fabsf(pos.x - modelP->pos.x) < 80.0f && fabsf(pos.z - modelP->pos.z) < 80.0f) {
            return TRUE;
        }
    }
    return FALSE;
}

static void DarkHideUpdate(void)
{
    int num = mbMasuRawNumGet();
    int id, i;

    for (id = 1; id <= num && id <= MASU_MAX; id++) {
        u32 attr = mbMasuMAttrGet(id);
        u32 want = RoomDarkIs(masuRoom[id]) ? (attr | MASU_MATTR_DARK) : (attr & ~MASU_MATTR_DARK);

        if (want != attr) {
            mbMasuMAttrSet(id, want);
        }
    }
    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        HU3D_MODEL *modelP = &Hu3DData[i];

        if (!modelP->hsf) {
            darkModelHid[i] = FALSE;
            continue;
        }
        if (darkModelHid[i]) {
            if (!DarkModelIs(i)) {
                modelP->attr &= ~HU3D_ATTR_DISPOFF;
                darkModelHid[i] = FALSE;
            }
        } else if (!(modelP->attr & HU3D_ATTR_DISPOFF) && DarkModelIs(i)) {
            modelP->attr |= HU3D_ATTR_DISPOFF;
            darkModelHid[i] = TRUE;
        }
    }
}

static void LightExec(OMOBJ *obj)
{
    int rooms = boardInfo->lightGridNum[0] * boardInfo->lightGridNum[1];
    int r;

    RoomSeenUpdate();
    RoomLevelsCalc();
    for (r = 0; r < rooms; r++) {
        roomLight[r] += (boardInfo->lightLevels[(int)roomLevel[r]] - roomLight[r]) * 0.06f;
    }
    LightApply();
    DarkHideUpdate();
}

static void LightSetup(void)
{
    int rooms = boardInfo->lightGridNum[0] * boardInfo->lightGridNum[1];
    int m, k, r;

    lightMatNum = 0;
    if (boardInfo->lightGrid[0] <= 0.0f || rooms <= 0) {
        return;
    }
    if (rooms > LIGHT_ROOM_MAX) {
        OSReport("[CUSTOM] light: %d rooms, more than %d; lighting off\n", rooms, LIGHT_ROOM_MAX);
        return;
    }
    for (m = 0; m < modelNum; m++) {
        HSF_DATA *hsf = Hu3DData[mbObjModelIDGet(modelMdl[m])].hsf;

        if (hsf == NULL) {
            continue;
        }
        if (TemplateModelIs(m)) {
            tmplMatFirst[m] = (s16)tmplMatTotal;
            tmplMatNum[m] = 0;
            for (k = 0; k < hsf->materialNum && tmplMatTotal < TMPL_MAT_MAX; k++) {
                tmplMat[tmplMatTotal].mat = &hsf->material[k];
                memcpy(tmplMat[tmplMatTotal].color, hsf->material[k].color, 3);
                memcpy(tmplMat[tmplMatTotal].litColor, hsf->material[k].litColor, 3);
                tmplMatTotal++;
                tmplMatNum[m]++;
            }
            mbObjDispSet(modelMdl[m], FALSE); /* drawn per room by RoomTmplDraw */
            continue;
        }
        OSReport("[CUSTOM] light: model %d has %d materials, the first \"%s\"\n", m, hsf->materialNum,
            hsf->materialNum > 0 && hsf->material[0].name ? hsf->material[0].name : "");
        for (k = 0; k < hsf->materialNum && lightMatNum < LIGHT_MAT_MAX; k++) {
            HSF_MATERIAL *mat = &hsf->material[k];
            int i, j, room;

            if (mat->name == NULL) {
                continue;
            }
            if (mat->name[0] == 'L' && sscanf(mat->name + 1, "%d_%d", &i, &j) == 2 && i >= 0 &&
                i < boardInfo->lightGridNum[0] && j >= 0 && j < boardInfo->lightGridNum[1]) {
                room = j * boardInfo->lightGridNum[0] + i;
            } else if (mat->name[0] == 'P' && mat->name[1] == '_') {
                room = LIGHT_ROOM_PAD;
                lightMat[lightMatNum].padLevel = 3;
            } else if (mat->name[0] == 'P' && mat->name[1] >= '0' && mat->name[1] <= '3' && mat->name[2] == '_') {
                room = LIGHT_ROOM_PAD;
                lightMat[lightMatNum].padLevel = (s8)(mat->name[1] - '0');
            } else {
                continue;
            }
            lightMat[lightMatNum].mat = mat;
            lightMat[lightMatNum].room = (s16)room;
            memcpy(lightMat[lightMatNum].color, mat->color, 3);
            memcpy(lightMat[lightMatNum].litColor, mat->litColor, 3);
            lightMatNum++;
        }
    }
    for (k = 1; k <= mbMasuRawNumGet() && k <= MASU_MAX; k++) {
        HuVecF pos;

        mbMasuPosGet(k, &pos);
        masuRoom[k] = (s16)RoomAt(&pos);
    }
    mbMasuDispMAttrSet(MASU_MATTR_DARK);
    memset(darkModelHid, 0, sizeof(darkModelHid));
    RoomSeenUpdate();
    RoomLevelsCalc();
    for (r = 0; r < rooms; r++) {
        roomLight[r] = boardInfo->lightLevels[(int)roomLevel[r]];
    }
    LightApply();
    DarkHideUpdate();
    lightObj = omAddObjEx(mbObjMan, 0x100, 0, 0, -1, LightExec);
    OSReport("[CUSTOM] light: %d materials in %d rooms\n", lightMatNum, rooms);
    if (roomTmplF) {
        OSReport("[CUSTOM] rooms: %d templates (models %d..%d), %d materials\n", boardInfo->roomTemplateNum,
            boardInfo->roomTemplateFirst, boardInfo->roomTemplateFirst + boardInfo->roomTemplateNum - 1,
            tmplMatTotal);
    }
}

/* Draws the rooms near the view from their templates, each with its own light; rooms too dark to
 * see are not drawn. Normal play: the grid repeats at the wrap, so the seam never shows. Free-look:
 * the board itself, plus the rooms a Star lights (bright and lit) one board-width out all round;
 * beyond that, darkness. */
static void RoomTmplDraw(s16 layer, const HuVecF *view, BOOL *drawnF)
{
    float size = boardInfo->lightGrid[0];
    float ox = boardInfo->lightGrid[1]; /* Blender x y of the grid's south-west corner */
    float oy = boardInfo->lightGrid[2];
    int nx = boardInfo->lightGridNum[0];
    int ny = boardInfo->lightGridNum[1];
    int ci0 = (int)floorf((view->x - ROOM_VIEW - ox) / size);
    int ci1 = (int)floorf((view->x + ROOM_VIEW - ox) / size);
    int cj0 = (int)floorf((-view->z - ROOM_VIEW - oy) / size); /* Blender y is game -z */
    int cj1 = (int)floorf((-view->z + ROOM_VIEW - oy) / size);
    int ci, cj, k;

    for (ci = ci0; ci <= ci1; ci++) {
        for (cj = cj0; cj <= cj1; cj++) {
            BOOL homeF = ci >= 0 && ci < nx && cj >= 0 && cj < ny;
            int r = PadMod(cj, ny) * nx + PadMod(ci, nx);
            int t = roomStore.tmpl[r];
            int m = boardInfo->roomTemplateFirst + t;
            float f = roomLight[r];
            float fc = f > 1.0f ? 1.0f : f;
            HU3D_MODEL *modelP;
            Mtx temp, final;

            if (((ci < 0 || ci >= nx) && wrapX <= 0.0f) || ((cj < 0 || cj >= ny) && wrapZ <= 0.0f)) {
                continue;
            }
            if (freeLookF && !homeF &&
                (ci < -nx || ci >= 2 * nx || cj < -ny || cj >= 2 * ny || roomLevel[r] > 1)) {
                continue;
            }
            if (f < ROOM_DRAW_MIN || t >= boardInfo->roomTemplateNum || m >= modelNum) {
                continue;
            }
            modelP = &Hu3DData[mbObjModelIDGet(modelMdl[m])];
            if (!modelP->hsf || modelP->layerNo != layer || (modelP->cameraBit & Hu3DCameraBit) == 0) {
                continue;
            }
            /* opaque meshes draw now, with the colours set here (translucent ones would be drawn
             * later, in Hu3DDrawPost, with the last room's colours: templates have none) */
            for (k = tmplMatFirst[m]; k < tmplMatFirst[m] + tmplMatNum[m]; k++) {
                TMPLMAT *tm = &tmplMat[k];
                int c;

                for (c = 0; c < 3; c++) {
                    float col = tm->color[c] * fc;
                    float lit = tm->litColor[c] * f;

                    tm->mat->color[c] = (u8)(col > 255.0f ? 255.0f : col);
                    tm->mat->litColor[c] = (u8)(lit > 255.0f ? 255.0f : lit);
                }
            }
            if (!*drawnF) {
                Hu3DDrawPreInit();
                *drawnF = TRUE;
            }
            mtxRot(temp, 0.0f, roomStore.rot[r] * 90.0f, 0.0f);
            mtxTransCat(temp, ox + (ci + 0.5f) * size, modelP->pos.y, -(oy + (cj + 0.5f) * size));
            PSMTXConcat(Hu3DCameraMtx, temp, final);
            PSMTXConcat(final, modelP->mtx, final);
            Hu3DDraw(modelP, final, &modelP->scale);
        }
    }
}

static void EdgeCopySetup(BOOL onF)
{
    s16 layer;

    for (layer = 0; layer < HU3D_LAYER_MAX; layer++) {
        if (onF) {
            Hu3DLayerHookSet(layer + HU3D_LAYER_HOOK_POST, EdgeCopyLayerHook);
        } else {
            Hu3DLayerHookReset(layer + HU3D_LAYER_HOOK_POST);
        }
    }
}

/* mbev_MasuMoveStartSet: runs before each step, with the space being walked to. */
/* ---- Two-way paths (settings "two_way") ----
 * Spaces link both ways in the space file, and a player never turns back. MP6's movement and
 * searches (CPU orb targets, Star routes, orb range) expect links that only lead forward, and
 * several searches loop forever on two-way links. So the board points every link away from the
 * turn player: a breadth-first search from the player's space, and each space links only to spaces
 * one step further on. That has no cycles, the player's own space offers exactly the no-U-turn
 * choices, and searches from it see shortest routes. All this board's cycles are even (room to
 * room is 5 steps), so no link joins two spaces at the same distance and none is lost.
 *
 * "Behind" is the player's own trail (user's call): before they move, the spaces they last walked
 * are left out of the search and each links to the next one towards the player, the last to the
 * player's space, like the way in on an MP6 board. MP6's orb range behind (it walks links
 * backwards) then follows the trail. Once the player sets off (walkF) only the step back is left
 * out, so loops (a dead end's turnaround) can come back through trail spaces.
 * Redone as each step starts (mbev_Branch picks at once on arrival) and when the turn passes. */
static s16 adjNum[MASU_MAX + 1];
static u16 adjTbl[MASU_MAX + 1][MASU_LINK_MAX];
static int dagDist[MASU_MAX + 1];
static u8 dagOut[MASU_MAX + 1];      /* behind the player: not in the forward search */
static s16 dagQueue[MASU_MAX + 1];
static s16 dagRoot;
static s16 dagKey[TRAIL_MAX];        /* the trail the links were last pointed with */
static BOOL dagWalkF;
static BOOL dagValidF;
static BOOL twoWayWalkF;             /* the turn player has set off */
static int twoWayTurnPlayer = -1;
static s8 orbSeen[MASU_MAX + 1];       /* test log: orbs already reported */

static BOOL AdjIs(s16 a, s16 b)
{
    int k;

    if (a <= 0 || a > MASU_MAX) {
        return FALSE;
    }
    for (k = 0; k < adjNum[a]; k++) {
        if (adjTbl[a][k] == (u16)b) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Breadth-first from seed (skipping the step seed -> skip and spaces behind), distances from base. */
static void DagSearch(s16 seed, s16 skip, int base)
{
    int head = 0, tail = 0, k;

    dagDist[seed] = base;
    dagQueue[tail++] = seed;
    while (head < tail) {
        s16 id = dagQueue[head++];

        for (k = 0; k < adjNum[id]; k++) {
            s16 n = (s16)adjTbl[id][k];

            if ((id == seed && n == skip) || n <= 0 || n > MASU_MAX || dagOut[n]) {
                continue;
            }
            if (dagDist[n] < 0) {
                dagDist[n] = dagDist[id] + 1;
                dagQueue[tail++] = n;
            }
        }
    }
}

/* The part of a trail that counts as behind root: consecutive, no repeats, and none of it (past
 * the first) next to root, which would be a way forward too (a loop back). */
static int TrailBehind(s16 root, const s16 *trail, s16 *chain)
{
    int i, k, n = 0;

    for (i = 0; i < TRAIL_MAX; i++) {
        s16 t = trail[i];

        if (t <= 0 || t == root || !AdjIs(n == 0 ? root : chain[n - 1], t) || (n > 0 && AdjIs(root, t))) {
            break;
        }
        for (k = 0; k < n && chain[k] != t; k++) {
        }
        if (k < n) {
            break;
        }
        chain[n++] = t;
    }
    return n;
}

/* Points every link away from root; walkF: only the step back to trail[0] is left out, else the
 * trail behind root links towards it. */
static void TwoWayOrient(s16 root, const s16 *trail, BOOL walkF)
{
    int num = mbMasuRawNumGet();
    s16 chain[TRAIL_MAX];
    int chainNum = 0;
    int id, k, base = 0;
    s16 from = trail[0];

    if (root <= 0 || root > num || num > MASU_MAX || adjNum[root] <= 0) {
        return;
    }
    if (dagValidF && root == dagRoot && walkF == dagWalkF && memcmp(trail, dagKey, sizeof(dagKey)) == 0) {
        return;
    }
    memset(dagOut, 0, num + 1);
    for (id = 0; id <= num; id++) {
        dagDist[id] = -1;
    }
    if (!walkF) {
        chainNum = TrailBehind(root, trail, chain);
        for (k = 0; k < chainNum; k++) {
            dagOut[chain[k]] = TRUE;
        }
    }
    DagSearch(root, from, 0);
    if (walkF && from > 0 && from <= num && dagDist[from] < 0) {
        DagSearch(from, root, base += 100000);
    }
    for (id = 1; id <= num; id++) {
        if (adjNum[id] > 0 && dagDist[id] < 0 && !dagOut[id]) {
            DagSearch(id, 0, base += 100000);
        }
    }
    for (id = 1; id <= num; id++) {
        MASU *masuP;
        int n = 0;

        if (adjNum[id] <= 0 || dagOut[id]) {
            continue;
        }
        masuP = mbMasuGet(id);
        for (k = 0; k < adjNum[id]; k++) {
            s16 l = (s16)adjTbl[id][k];

            if (!dagOut[l] && dagDist[l] == dagDist[id] + 1 && !(id == root && l == from)) {
                masuP->linkTbl[n++] = (u16)l;
            }
        }
        masuP->linkNum = (u16)n;
    }
    for (k = 0; k < chainNum; k++) { /* the trail leads in to the player */
        MASU *masuP = mbMasuGet(chain[k]);

        masuP->linkTbl[0] = (u16)(k == 0 ? root : chain[k - 1]);
        masuP->linkNum = 1;
    }
    if (!walkF) {
        /* check: MP6's backward walk (orb range behind) follows the trail */
        s16 parents[MASU_LINK_MAX * 4];
        s16 at = root;
        int match = 0;

        while (match < chainNum && mbMasuLinkParentGet(at, parents) == 1 && parents[0] == chain[match]) {
            at = parents[0];
            match++;
        }
        OSReport("[CUSTOM] two-way: space %d, %d trail spaces behind, backward walk follows %d\n", root,
            chainNum, match);
    }
    dagRoot = root;
    memcpy(dagKey, trail, sizeof(dagKey));
    dagWalkF = walkF;
    dagValidF = TRUE;
}

/* Remembers a step to id: from goes on the front of the trail, which never holds id itself. */
static void TrailPush(int p, s16 from, s16 id)
{
    s16 *trail = roomStore.trail[p];
    int k;

    memmove(&trail[1], &trail[0], sizeof(s16) * (TRAIL_MAX - 1));
    trail[0] = from;
    for (k = 0; k < TRAIL_MAX; k++) {
        if (trail[k] == id) {
            memset(&trail[k], 0, sizeof(s16) * (TRAIL_MAX - k));
            break;
        }
    }
    roomStore.last[p] = id;
}

/* A step from the player's space to id. */
static void TwoWayStep(int playerNo, s16 id)
{
    TrailPush(playerNo, GwPlayer[playerNo].masuId, id);
    if (playerNo == GwSystem.turnPlayerNo) {
        twoWayWalkF = TRUE;
    }
    TwoWayOrient(id, roomStore.trail[playerNo], TRUE);
}

static void TwoWayExec(OMOBJ *obj)
{
    int p;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        s16 cur = GwPlayer[p].masuId;

        /* mid-step the player is still on trail[0]; anything else new was a jump (warp, event)
         * unless it is next door */
        if (cur != roomStore.last[p] && cur != roomStore.trail[p][0]) {
            if (AdjIs(roomStore.last[p], cur)) {
                TrailPush(p, roomStore.last[p], cur);
            } else {
                memset(roomStore.trail[p], 0, sizeof(roomStore.trail[p]));
                roomStore.last[p] = cur;
            }
        }
    }
    p = GwSystem.turnPlayerNo;
    { /* test log: a newly placed orb, and whether it is on the placer's trail */
        int id, num = mbMasuRawNumGet(), k;

        for (id = 1; id <= num && id <= MASU_MAX; id++) {
            BOOL orbF = mbMasuCapsuleGet((s16)id) != -1;

            if (orbF && !orbSeen[id] && p >= 0 && p < GW_PLAYER_MAX) {
                for (k = 0; k < TRAIL_MAX && roomStore.trail[p][k] != id; k++) {
                }
                OSReport("[CUSTOM] two-way: orb %d on space %d by player %d: %s (player on %d)\n",
                    mbMasuCapsuleGet((s16)id), id, p, k < TRAIL_MAX ? "behind" : "not behind",
                    GwPlayer[p].masuId);
            }
            orbSeen[id] = orbF;
        }
    }
    if (p != twoWayTurnPlayer) {
        twoWayTurnPlayer = p;
        twoWayWalkF = FALSE; /* a new turn: not set off yet */
    }
    if (p >= 0 && p < GW_PLAYER_MAX && GwPlayer[p].masuId == roomStore.last[p]) {
        TwoWayOrient(GwPlayer[p].masuId, roomStore.trail[p], twoWayWalkF);
    }
}

static void TwoWaySetup(void)
{
    int num = mbMasuRawNumGet();
    int id, k, pairs = 0;

    twoWayF = boardInfo->twoWay;
    twoWayObj = NULL;
    if (!twoWayF) {
        return;
    }
    for (id = 1; id <= num && id <= MASU_MAX; id++) {
        MASU *masuP = mbMasuGet(id);

        adjNum[id] = (s16)masuP->linkNum;
        for (k = 0; k < masuP->linkNum && k < MASU_LINK_MAX; k++) {
            adjTbl[id][k] = masuP->linkTbl[k];
        }
    }
    for (id = 1; id <= num && id <= MASU_MAX; id++) {
        for (k = 0; k < adjNum[id]; k++) {
            pairs += AdjIs((s16)adjTbl[id][k], (s16)id);
        }
    }
    dagValidF = FALSE;
    twoWayWalkF = FALSE;
    twoWayTurnPlayer = -1;
    memset(orbSeen, 0, sizeof(orbSeen));
    for (k = 1; k <= num && k <= MASU_MAX; k++) {
        orbSeen[k] = mbMasuCapsuleGet((s16)k) != -1;
    }
    twoWayObj = omAddObjEx(mbObjMan, 0x100, 0, 0, -1, TwoWayExec);
    OSReport("[CUSTOM] two-way paths: %d spaces, %d two-way links\n", num, pairs / 2);
}

static int WrapMoveStart(int playerNo, s16 id)
{
    HuVecF from;
    HuVecF to;
    HuVecF shift;

    mbMasuPosGet(GwPlayer[playerNo].masuId, &from);
    mbMasuPosGet(id, &to);
    WrapShiftCalc(&from, &to, &shift);
    if (shift.x != 0.0f || shift.z != 0.0f) {
        wrapStepShift[playerNo] = shift;
        wrapStepDest[playerNo].x = to.x - shift.x;
        wrapStepDest[playerNo].y = to.y;
        wrapStepDest[playerNo].z = to.z - shift.z;
        mbPlayerMoveHookSet(playerNo, WrapStep);
    }
    return 0;
}

/* Every step: two-way links, then the wrap. */
static int MoveStart(int playerNo, s16 id)
{
    if (twoWayF) {
        TwoWayStep(playerNo, id);
    }
    if (wrapX > 0.0f || wrapZ > 0.0f) {
        return WrapMoveStart(playerNo, id);
    }
    return 0;
}

/* ---- Star ---- */

/* The Star goes through a shuffled list of its candidates, as on MP6's Towering Treetop and in E. Gadd's Garage:
 * each comes up once before any comes again. MP6 then goes through the same list again; here a used-up list is
 * shuffled anew. */
static BoardStarGroupFunc starGroup; /* a board script's: which group (area) a candidate is in; NULL: no groups */

void BoardStarGroupSet(BoardStarGroupFunc func)
{
    starGroup = func;
}

/* Is the list fit to follow a Star at prev (0: the party's first)? Not the same space again, and never two of one
 * group in a row. */
static BOOL StarOrderOk(s16 prev)
{
    int i;

    for (i = 0; i < work->starCount; i++) {
        s16 id = starList[work->starOrder[i] % starListNum];

        if (prev > 0 && (id == prev || (starGroup != NULL && starGroup(id) == starGroup(prev)))) {
            return FALSE;
        }
        prev = starGroup != NULL ? id : 0;
    }
    return TRUE;
}

static void StarOrderShuffle(s16 prev)
{
    int i, pass;

    work->starIndex = 0;
    work->starCount = (u8)starListNum;
    for (i = 0; i < work->starCount; i++) {
        work->starOrder[i] = (u8)i;
    }
    if (work->starCount < 2) {
        return;
    }
    for (pass = 0; pass < 200; pass++) { /* Aurora Lane Galaxy's groups need about four; a board that can't have it gets the last */
        for (i = 0; i < 100; i++) {
            int a = mbRandMod(work->starCount);
            int b = mbRandMod(work->starCount);
            u8 t = work->starOrder[a];

            work->starOrder[a] = work->starOrder[b];
            work->starOrder[b] = t;
        }
        if (StarOrderOk(prev)) {
            return;
        }
    }
}

/* The space the list is at. */
static s16 StarListMasu(void)
{
    return starListNum > 0 && work->starCount > 0
        ? starList[work->starOrder[work->starIndex % work->starCount] % starListNum] : 0;
}

/* On to the list's next space, which it returns; past the end, to a new list's first. */
static s16 StarListNext(void)
{
    if (work->starIndex + 1 < work->starCount) {
        work->starIndex++;
    } else {
        StarOrderShuffle(StarListMasu());
    }
    return StarListMasu();
}

s16 BoardStarListMasu(void)
{
    return StarListMasu();
}

s16 BoardStarListNext(void)
{
    return StarListNext();
}

/* Tests: MP6_MOD_TEST_STARLIST=1 goes through 500 lists, logs the first three and counts the breaks of the rules. */
static void StarListTest(void)
{
    static BOOL doneF;
    CUSTOMWORK keep = *work;
    int bad = 0, i, k;
    s16 prev = 0;

    if (doneF || getenv("MP6_MOD_TEST_STARLIST") == NULL || starListNum <= 0) {
        return;
    }
    doneF = TRUE;
    StarOrderShuffle(0);
    for (i = 0; i < 500; i++) {
        u32 seen = 0;

        for (k = 0; k < starListNum; k++) {
            s16 id = i + k == 0 ? StarListMasu() : StarListNext();
            u32 bit = 1u << work->starOrder[work->starIndex];

            if ((seen & bit) || id == prev || (starGroup != NULL && prev > 0 && starGroup(id) == starGroup(prev))) {
                bad++;
            }
            seen |= bit;
            prev = id;
            if (i < 3) {
                OSReport("[CUSTOM] star list %d: space %d\n", i + 1, id);
            }
        }
    }
    OSReport("[CUSTOM] star list: 500 lists of %d, %d rule breaks\n", starListNum, bad);
    *work = keep;
}

static void StarMasuActivate(void)
{
    if (starListNum <= 0 || work->starCount == 0) {
        starMasuId = 0;
        OSReport("[CUSTOM] no Star spaces on this board\n");
        return;
    }
    starMasuId = StarListMasu();
    if (getenv("MP6_MOD_TEST_STAR") != NULL) { /* test lever: the Star's space */
        starMasuId = (s16)atoi(getenv("MP6_MOD_TEST_STAR"));
    }
    OSReport("[CUSTOM] star at space %d (candidate %d of %d)\n", starMasuId,
        work->starIndex % work->starCount + 1, work->starCount);
    mbMasuTypeSet(starMasuId, 7);
    mbStarMasuNextSet(starMasuId);
    GhostSync();
}

static BOOL scriptF; /* a board script (settings "script") runs this board's rules */

/* mbStarMoveHookSet: after a star purchase the old space reverts and the next candidate is used. */
static void StarMove(void)
{
    if (scriptF) {
        starMasuId = (s16)SpaceScriptStarMove();
        return;
    }
    if (starMasuId > 0) {
        mbMasuTypeSet(starMasuId, 1);
    }
    StarListNext();
    StarMasuActivate();
}

/* For an event (happenings.h): the Star goes to its next candidate that nobody stands on. */
s16 BoardStarMove(void)
{
    s16 was = starMasuId;
    CUSTOMWORK keep = *work;
    int pass, k, p;

    if (scriptF || starMasuId <= 0) {
        return 0;
    }
    for (pass = 0; pass < 2; pass++) { /* what is left of this list, then a new one */
        int at = work->starIndex + 1;

        if (pass > 0) {
            StarOrderShuffle(was);
            at = 0;
        }
        for (k = at; k < work->starCount; k++) {
            u8 pick = work->starOrder[k];
            s16 id = starList[pick % starListNum];
            BOOL takenF = id == was;

            for (p = 0; p < GW_PLAYER_MAX; p++) {
                takenF |= GwPlayer[p].masuId == id;
            }
            if (takenF) {
                continue;
            }
            work->starOrder[k] = work->starOrder[at];
            work->starOrder[at] = pick;
            work->starIndex = (u8)at;
            mbStarMasuObjKill(was);
            mbMasuTypeSet(was, 1);
            StarMasuActivate();
            return starMasuId;
        }
    }
    *work = keep; /* the Star stays, so the list does too */
    return 0;
}

/* ---- Happening space: the board's own event (happenings.c), else coins found or lost ---- */

static int CustomMasuHatena(int playerNo, s16 masuId)
{
    int coins;
    BOOL gainF;

    if (HappeningRun(playerNo, masuId)) {
        return TRUE;
    }
    gainF = mbRandMod(3) != 0;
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
    if (boardInfo->fogSet) {
        Hu3DFogSet(boardInfo->fog[0], boardInfo->fog[1], boardInfo->fogColor[0], boardInfo->fogColor[1],
            boardInfo->fogColor[2]);
    }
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
    if (boardInfo != NULL && boardInfo->fogSet) {
        Hu3DFogClear();
    }
}

/* ---- Shop ----
 * The shop model comes from an MP6 board that sets its shop up with plain mbev_ShopInit (Faire
 * Square, Castaway Bay, Clockwork Castle) or Towering Treetop's day model. E. Gadd's Garage and
 * Snowflake Lake attach extra display objects to theirs, so they fall back to Faire Square. */

static int ShopDataNumGet(int board)
{
    switch (board) {
    case MOD_SHOP_NONE:
        return 0; /* mbev_ShopCreate: no model */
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

    if (StagesMapViewIs()) {
        cameraLookAtOrig(cameraP); /* the whole-board map has its own view */
        return;
    }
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
    {
        float pitch = boardInfo->cameraPitch;
        float scale = boardInfo->cameraZoom;

        StagesCamera(&pitch, &scale);
        cameraP->rot.x = rotX + pitch;
        cameraP->zoom = zoom * scale;
    }
    if (cameraP->rot.x < -85.0f) cameraP->rot.x = -85.0f;
    cameraLookAtOrig(cameraP);
    cameraP->rot.x = rotX;
    cameraP->rot.y = rotY;
    cameraP->zoom = zoom;
}

/* Test aid: console "wrapcam <x> <z> [zoom] [height]" holds the view on a point (game
 * x, z), "wrapcam off" lets go. The board's own camera keeps running underneath. */
static BOOL camHoldF;
static float camHold[4]; /* x, z, zoom (0 = the board's), height */
static BOOL camHeightF;
static MBCAMERALOOKATFUNC wrapLookAtNext;

static void WrapCameraLookAt(MBCAMERA *cameraP)
{
    if (camHoldF) {
        /* The view's target is read from center after this, so it stays moved; the board camera
         * pulls back towards its focus once the hold is let go. */
        cameraP->center.x = camHold[0];
        cameraP->center.z = camHold[1];
        if (camHold[2] > 0.0f) {
            cameraP->zoom = camHold[2];
        }
        if (camHeightF) {
            cameraP->center.y = camHold[3];
        }
    }
    wrapLookAtNext(cameraP);
}

static void OrbCmd(int argc, const char *const *argv)
{
    int player, number, i;

    if (argc == 4 && strcmp(argv[1], "give") == 0 && (player = atoi(argv[2])) >= 0 && player < 4) {
        mbPlayerCapsuleAdd(player, atoi(argv[3]));
    } else if (argc == 3 && strcmp(argv[1], "lay") == 0) {
        number = atoi(argv[2]);
        for (i = 1; i <= mbMasuRawNumGet(); i++) {
            if (mbMasuTypeGet((s16)i) == 1 || mbMasuTypeGet((s16)i) == 2) {
                mbCapMasuCapsuleSet(i, number, i % 4);
            }
        }
    } else {
        OSReport("[CUSTOM] orb give <player 0-3> <number> | lay <number>\n");
    }
}

static void WrapCamCmd(int argc, const char *const *argv)
{
    if (argc >= 3) {
        camHold[0] = (float)atof(argv[1]);
        camHold[1] = (float)atof(argv[2]);
        camHold[2] = argc >= 4 ? (float)atof(argv[3]) : 0.0f;
        camHeightF = argc >= 5;
        camHold[3] = camHeightF ? (float)atof(argv[4]) : 0.0f;
        camHoldF = TRUE;
    } else {
        camHoldF = FALSE;
    }
    OSReport("[CUSTOM] wrapcam %s (%.0f, %.0f)\n", camHoldF ? "hold" : "off", camHold[0], camHold[1]);
}

static void WrapCameraSetup(void)
{
    camHoldF = FALSE;
    wrapLookAtNext = mbCameraGet()->lookAtFunc;
    mbCameraLookAtFuncSet(WrapCameraLookAt);
    mp6_console_register("orb", "orb give <player 0-3> <number> | lay <number> -- hand out an orb, or put that trap on every blue and red space", OrbCmd);
    mp6_console_register("wrapcam", "wrapcam <x> <z> [zoom] [height] | off -- hold the board view on a point", WrapCamCmd);
}

static void CameraSetup(float size)
{
    if (!StagesCameraUsed() && !boardInfo->cameraOrbit && boardInfo->cameraZoom == 1.0f && boardInfo->cameraPitch == 0.0f) {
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

/* ---- Star icons: a little see-through Star by every space the Star can still come to (user, 2027-01-01, after Mario Party
 * Jamboree). The map is the board itself from above, so there they lie flat and grow. ---- */

#define ICON_SCALE 0.45f
#define ICON_ALPHA 210
/* The Star model lies flat, face up; -90 stands it upright. This faces the play camera. */
#define ICON_PITCH -45.0f

static s16 iconMdl[CUSTOM_STAR_MAX];
static BOOL iconMapF; /* the map is open */

/* Can the Star still come to candidate i from this list? It has been to those before starIndex. On the list's last, the
 * next move shuffles it anew: then all of them count again. */
static BOOL StarIconF(int i)
{
    int k;

    if (mbMasuTypeGet(starList[i]) == 7) { /* the Star (or Ztar) is there now */
        return FALSE;
    }
    if (work->starIndex + 1 >= work->starCount) {
        return TRUE;
    }
    for (k = 0; k <= work->starIndex; k++) {
        if (work->starOrder[k] % starListNum == i) {
            return FALSE;
        }
    }
    return TRUE;
}

static void StarIconsLog(void)
{
    static u32 was;
    char line[CUSTOM_STAR_MAX * 5 + 1];
    u32 now = 0;
    int i, n = 0;

    line[0] = '\0';
    for (i = 0; i < starListNum; i++) {
        if (StarIconF(i)) {
            now |= 1u << i;
            n += sprintf(line + n, " %d", starList[i]);
        }
    }
    if (now != was) {
        OSReport("[CUSTOM] star icons at%s (Star %d of %d in the list)\n", line, work->starIndex + 1, work->starCount);
        was = now;
    }
}

static void StarIconsPose(void)
{
    int i;

    for (i = 0; i < starListNum; i++) {
        HuVecF pos;

        if (iconMdl[i] < 0) {
            continue;
        }
        mbMasuPosGet(starList[i], &pos);
        /* the far corner, clear of whoever stands there */
        mbObjPosSet(iconMdl[i], pos.x + 62.0f, pos.y + 34.0f, pos.z - 52.0f);
        mbObjRotSet(iconMdl[i], ICON_PITCH, 0.0f, 0.0f);
        mbObjScaleSet(iconMdl[i], ICON_SCALE, ICON_SCALE, ICON_SCALE);
        mbObjDispSet(iconMdl[i], !iconMapF && StarIconF(i));
    }
    StarIconsLog();
}

static void StarIconsExec(OMOBJ *obj)
{
    if (mbExitCheck()) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    StarIconsPose();
}

static void StarIconsMap(BOOL enterF)
{
    int i;

    iconMapF = enterF;
    for (i = 0; enterF && i < starListNum; i++) { /* the map has markers of its own, over the board */
        if (StarIconF(i)) {
            mbMapSprAdd(21, (s16)starList[i]);
        }
    }
    StarIconsPose();
}

static void StarIconsCreate(void)
{
    int i;

    iconMapF = FALSE;
    for (i = 0; i < starListNum; i++) {
        /* A copy of its own: the linked Star's materials are set to its shine hook, and draw nothing without it. */
        iconMdl[i] = mbObjCreate(mbBoardDataNumGet(DATANUM(0x50000, 5)), NULL, FALSE);
        if (iconMdl[i] >= 0) {
            mbObjAlphaSet(iconMdl[i], ICON_ALPHA);
            mbObjLayerSet(iconMdl[i], 3);
        }
    }
    StarIconsPose();
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, StarIconsExec);
    mbMapHookSet(StarIconsMap);
}

/* The whole-board map (Y): far enough back for every space to fit above the button hints. MP6 looks
 * down at 78 degrees with a 30 degree lens (half the picture: 0.268 of the distance up, 0.322 across). */
static void MapCameraFit(void)
{
    float halfX = (boardMax.x - boardMin.x) * 0.5f;
    float halfZ = (boardMax.z - boardMin.z) * 0.5f;
    float height = boardMax.y - boardMin.y;
    float distX = halfX / (0.322f * 0.86f);
    float distZ = halfZ / (0.268f * 0.68f);
    float dist = (distX > distZ ? distX : distZ) + height;
    HuVecF centre = boardCenter;

    if (dist < 4000.0f) dist = 4000.0f;
    if (dist > 25000.0f) dist = 25000.0f; /* the map draws up to 30000 away */
    centre.z += dist * 0.268f * 0.14f; /* the board sits a little above the middle */
    mbMapCameraSet(NULL, &centre, dist);
}

u8 *BoardSaveGet(void)
{
    return work != NULL && boardInfo->script[0] == '\0' ? work->script : NULL;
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
        if (getenv("MP6_MOD_TEST_NIGHT") != NULL && atoi(getenv("MP6_MOD_TEST_NIGHT")) != 0) {
            GwSystem.curTime = GwSystem.nextTime = 1; /* test lever: the party starts at night */
            OSReport("[CUSTOM] test: the party starts at night\n");
        }
        if (getenv("MP6_MOD_TEST_START") != NULL && atoi(getenv("MP6_MOD_TEST_START")) > 0) {
            int phase; /* test lever: the party starts at this turn of 25 */

            GwSystem.turnMax = 25;
            GwSystem.turnNo = atoi(getenv("MP6_MOD_TEST_START"));
            phase = (GwSystem.turnNo - 1) / 3;
            GwSystem.timeTurn = (GwSystem.turnNo - 1) % 3;
            GwSystem.curTime = GwSystem.nextTime = phase & 1;
            OSReport("[CUSTOM] test: the party starts at turn %d\n", GwSystem.turnNo);
        }
    }
    if (mbSaveNewF || roomStore.board != boardIndex) {
        RoomStoreReset();
    }
    {
        int rooms = boardInfo->lightGridNum[0] * boardInfo->lightGridNum[1];

        roomTmplF = boardInfo->roomTemplateFirst >= 0 && boardInfo->roomCellsSet &&
                    boardInfo->lightGrid[0] > 0.0f && rooms > 0 && rooms <= LIGHT_ROOM_MAX;
    }
    mbObjDirSet(CUSTOM_DIR, CUSTOM_DIR); /* one model set for day and night */
    spaceNum = ArchiveScan();
    if (spaceNum < 0) {
        OSPanic(__FILE__, __LINE__, "custom board: no space file in data/%s.bin", CUSTOM_BOARD_ID);
    }
    StagesCreate(boardInfo, modelMdl, modelNum);
    if (boardInfo->vertexLight) {
        int m;

        for (m = 0; m < modelNum; m++) {
            mp6_vtx_light_set(mbObjModelIDGet(modelMdl[m]), TRUE);
        }
    }
    mbMasuInit(spaceNum);
    WrapSetup();
    size = SpacesPrepare();
    HappeningsCreate(boardInfo);
    BeamCreate();
    ArmsCreate(boardInfo);
    LooseCreate(boardInfo, modelMdl, modelNum);
    scriptF = FALSE;
    BoardStarGroupSet(NULL);
    if (strcmp(boardInfo->script, "space") == 0) {
        BOARDSCRIPTCTX ctx;

        ctx.boardIndex = boardIndex;
        ctx.info = boardInfo;
        ctx.modelMdl = modelMdl;
        ctx.modelNum = modelNum;
        ctx.save = work->script;
        ctx.newF = mbSaveNewF;
        scriptF = SpaceScriptCreate(&ctx);
    } else if (boardInfo->script[0] != '\0') {
        OSReport("[CUSTOM] %s.ini: unknown board script \"%s\"\n", CUSTOM_BOARD_ID, boardInfo->script);
    }

    if (boardInfo->orbNum > 0) {
        mbCapListInit((void *)boardInfo->orb); /* orb lines, in place of the base board's list */
        OSReport("[CUSTOM] the board's own orbs: %d\n", boardInfo->orbNum);
    }
    mbScrollInit(0);                    /* free camera without collision bounds */
    if (wrapX > 0.0f || wrapZ > 0.0f) {
        mbScrollWrapSet(wrapX, wrapZ, boardCenter.x, boardCenter.z); /* free-look loops too */
    }
    mbCapThrowColCreate(MB_MODEL_NONE); /* orb throws skip the collision test */
    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    WelcomeSet();
    LinesCreate(); /* before the shops: it says who minds them */
    if (MasuTypeExists(9)) {
        mbev_ShopScaleSet(boardInfo->shopScale); /* shop_scale */
        mbev_ShopInit(ShopDataNumGet(boardInfo->shop));
    }

    StarListTest();
    if (mbSaveNewF) {
        StarOrderShuffle(0);
    }
    if (scriptF) {
        starMasuId = (s16)SpaceScriptStarActivate();
    } else {
        StarMasuActivate();
    }
    mbStarMoveHookSet(StarMove);
    TwoWaySetup();
    if (wrapX > 0.0f || wrapZ > 0.0f || twoWayF) {
        mbev_MasuMoveStartSet(MoveStart);
    }
    if (wrapX > 0.0f || wrapZ > 0.0f || roomTmplF) {
        EdgeCopySetup(TRUE);
    }
    mbev_MasuMp4CustomSet(Mp4OrbGiftMasuExec);
    if (!scriptF) {
        mbev_MasuHatenaSet(CustomMasuHatena); /* a script sets its own */
    }
    BooCreate(boardInfo, !scriptF, &work->booMet);
    PresentCreate(boardInfo);
    if (getenv("MP6_MOD_TEST_ORBS") != NULL) {
        OrbOddsTest();
    }
    mbLightFuncSet(CustomLightSet, CustomLightReset);
    mbMusBoardOverrideSet(boardInfo->music[0], boardInfo->music[1]);

    dist = size * 1.1f;
    if (dist < 4000.0f) dist = 4000.0f;
    if (dist > 16000.0f) dist = 16000.0f;
    mbOpeningViewSet(&openingRot, &boardCenter, dist);
    MapCameraFit();
    StarIconsCreate();
    CameraSetup(size);
    mbScrollHookSet(StagesLookAround); /* FreeLookSetup replaces it */
    WrapCameraSetup();
    if (wrapX > 0.0f || wrapZ > 0.0f) {
        FreeLookSetup();
    }
    LightSetup();
    HuDataDirClose(CUSTOM_DIR);
}

/* MP6_MOD_TEST_ORBS=1: rolls the board's orb spaces and shops many times for each place and logs
 * how often every orb comes up (percent of orb spaces, percent of shop visits). */
static void OrbOddsTest(void)
{
    static int hit[3][4][64];
    MODBOARDORB offer[4];
    signed char held[3];
    int part, rank, i, j, num, oldRank = GwPlayer[0].rank, oldTurn = GwSystem.turnNo;
    const int rolls = 4000;

    memset(hit, 0, sizeof(hit));
    memcpy(held, GwPlayer[0].capsule, sizeof(held));
    memset(GwPlayer[0].capsule, -1, sizeof(held)); /* no orbs held: those come up half as often */
    for (part = 0; part < 3; part++) {
        GwSystem.turnNo = part == 0 ? 1 : GwSystem.turnMax;
        for (rank = 0; rank < 4; rank++) {
            GwPlayer[0].rank = rank;
            for (i = 0; i < rolls; i++) {
                if (part < 2) {
                    hit[part][rank][mbCapMasuNextGet(0) & 63]++;
                    continue;
                }
                num = mbCapShopListGet(0, offer);
                for (j = 0; j < num; j++) {
                    hit[part][rank][offer[j].id & 63]++;
                }
            }
        }
    }
    memcpy(GwPlayer[0].capsule, held, sizeof(held));
    GwPlayer[0].rank = oldRank;
    GwSystem.turnNo = oldTurn;
    for (i = 0; i < 64; i++) {
        for (part = 0, num = 0; part < 12; part++) {
            num += hit[part / 4][part % 4][i];
        }
        if (num > 0) {
#define ORB_PCT(p, r) (100.0f * hit[p][r][i] / rolls)
            OSReport("[ORBS] %2d | %4.1f %4.1f %4.1f %4.1f | %4.1f %4.1f %4.1f %4.1f | %4.1f %4.1f %4.1f %4.1f\n", i,
                ORB_PCT(0, 0), ORB_PCT(0, 1), ORB_PCT(0, 2), ORB_PCT(0, 3), ORB_PCT(1, 0), ORB_PCT(1, 1),
                ORB_PCT(1, 2), ORB_PCT(1, 3), ORB_PCT(2, 0), ORB_PCT(2, 1), ORB_PCT(2, 2), ORB_PCT(2, 3));
#undef ORB_PCT
        }
    }
}

static void CustomKill(void)
{
    ExtraKill();
    LinesKill();
    mp6_vtx_light_clear();
    if (scriptF) {
        SpaceScriptKill();
        scriptF = FALSE;
    }
    StagesKill();
    freeLookF = FALSE;
    lightMatNum = 0;
    lightObj = NULL;
    if (wrapX > 0.0f || wrapZ > 0.0f || roomTmplF) {
        EdgeCopySetup(FALSE);
    }
    if (boardInfo != NULL && boardInfo->fogSet) {
        Hu3DFogClear(); /* minigames start without the board's fog */
    }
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
    ExtraSetup();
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
