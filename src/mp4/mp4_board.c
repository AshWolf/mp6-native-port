/* MP4: Mario Party 4 board data for boards rebuilt on MP6's board engine.
 *
 * Mp4MasuDataConvert turns an MP4 space file (board/space.c BoardSpaceRead) into the MP6 layout
 * mbMasuDataRead parses, so a rebuilt board reads its spaces straight from the MP4 disc. Called
 * from board/masu.c (compat/decomp/src/board/masu.c.patch) for MP4 data numbers.
 *
 *   MP4: u32 count; per space: pos, rot, scale (3 x 3 f32), u32 flag, u16 type, u16 nlink, u16 link[]
 *   MP6: u32 count; per space: pos, rot, scale,            u16 flag, u32 mAttr, u16 type, u16 nlink,
 *        u16 link[]
 * Both big-endian, links 0-based on disc in both. The mapping matches porting/mp4_space_to_mp6.py:
 * MP4 types become MP6 types; mushroom/star spaces are stored blue and warp spaces happening,
 * each tagged in mAttr (MP4_MASU_TAG_*) for the board module to turn into its real type at load.
 * The MP4 start flag (0x80000000) becomes MASU_FLAG_START; every other MP4 flag bit is copied
 * into mAttr (board-defined in MP6 too: the engine reads mAttr only through board-set masks). */
#include "dolphin.h"
#include "game/memory.h"
#include "game/data.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/main.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/gamework.h"
#include "game/process.h"
#include "messdir_enum.h"
#include "msm_se.h"
#include "mp4_board.h"

#include <stdlib.h>
#include <string.h>

static u32 rd32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static u16 rd16(const u8 *p) { return (u16)((p[0] << 8) | p[1]); }
static void wr32(u8 *p, u32 v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = (u8)v; }
static void wr16(u8 *p, u16 v) { p[0] = v >> 8; p[1] = (u8)v; }

/* MP4 type -> MP6 type (index = MP4 type 0-9). */
static const u16 mp4MasuTypeMap[10] = {
    0, /* path */
    1, /* blue */
    2, /* red */
    6, /* Bowser -> DK (day) / Bowser (night) */
    1, /* mushroom -> blue + MP4_MASU_TAG_MUSHROOM */
    5, /* battle -> duel */
    3, /* happening */
    4, /* fortune -> miracle */
    1, /* star -> blue + MP4_MASU_TAG_STAR (star candidate) */
    3, /* warp -> happening + MP4_MASU_TAG_WARP */
};

void *Mp4MasuDataConvert(void *mp4Data)
{
    const u8 *src = mp4Data;
    const u8 *p;
    u8 *out;
    u8 *q;
    u32 count;
    u32 i;
    u32 size;

    if (mp4Data == NULL) {
        return NULL;
    }
    count = rd32(src);
    /* Pass 1: output size (each space grows by 2 bytes: u32 flag -> u16 flag + u32 mAttr). */
    size = 4;
    p = src + 4;
    for (i = 0; i < count; i++) {
        u16 nlink = rd16(p + 36 + 4 + 2);
        size += 36 + 10 + nlink * 2;
        p += 36 + 8 + nlink * 2;
    }
    out = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    wr32(out, count);
    p = src + 4;
    q = out + 4;
    for (i = 0; i < count; i++) {
        u32 flag = rd32(p + 36);
        u16 type = rd16(p + 40);
        u16 nlink = rd16(p + 42);
        u32 mAttr = flag & ~MP4_MASU_FLAG_START;
        u16 mp6Type = type < 10 ? mp4MasuTypeMap[type] : 1;

        if (type == 4) {
            mAttr |= MP4_MASU_TAG_MUSHROOM;
        } else if (type == 8) {
            mAttr |= MP4_MASU_TAG_STAR;
        } else if (type == 9) {
            mAttr |= MP4_MASU_TAG_WARP;
        }
        memcpy(q, p, 36);                                   /* pos, rot, scale */
        wr16(q + 36, (flag & MP4_MASU_FLAG_START) ? 0x8000 : 0); /* MASU_FLAG_START */
        wr32(q + 38, mAttr);
        wr16(q + 42, mp6Type);
        wr16(q + 44, nlink);
        memcpy(q + 46, p + 44, nlink * 2);                  /* links */
        p += 36 + 8 + nlink * 2;
        q += 36 + 10 + nlink * 2;
    }
    HuDataClose(mp4Data);
    return out;
}

/* ---- Board helpers shared by rebuilt and custom boards ---- */

extern int mbCapMasuNextGet(int playerNo);
extern void mbCapCapsuleGet(int playerNo, int capsuleNo);
extern int mbCapDelete(int capsuleNo, BOOL repeatF);
extern void mbCapNumInc(int capsuleNo, int mode);
extern int mbCapUseMesGet(int capsuleNo);
extern void mbev_Scroll(int playerNo, BOOL mapF);

void Mp4TextEncode(char *out, const char *s)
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

/* ---- Orb gift space (MP4 Mushroom space): land on it to get an orb ----
 * A trimmed copy of board/capselect.c mbCapMasuExec (MP6's orb-space handler) without the orb
 * dispenser object: the same orb choice (mbCapMasuNextGet), "orb received" animation,
 * full-hand discard menu and messages. Like orb spaces, it does nothing on the last turn. */
int Mp4OrbGiftMasuExec(int playerNo, s16 masuId)
{
    int capsuleNo;

    if (GwSystem.turnNo >= GwSystem.turnMax) {
        return TRUE;
    }
    capsuleNo = mbCapMasuNextGet(playerNo);
    OSReport("[MP4-BOARD] orb gift space %d: player %d gets orb %d (holding %d)\n", masuId, playerNo,
        capsuleNo, mbPlayerCapsuleNumGet(playerNo));
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    Mp4OrbGive(playerNo, capsuleNo);
    mbMoveNumDispSet(playerNo, TRUE);
    return TRUE;
}

void Mp4OrbGive(int playerNo, int capsuleNo)
{
    int deleteCapsuleNo = -1;
    int deleteIndex = -1;
    int winId;
    int i;
    BOOL cameraChangedF = FALSE;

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
    if (cameraChangedF) {
        mbCameraPlayerViewSet(playerNo, 2);
    }
}

/* ---- MP4's own board text (mess/board_e.dat on the MP4 disc) ----
 * Layout: u32 groupCount, u32 groupOfs[]; each group: u32 count, u32 strOfs[] (relative to the
 * group). Strings are zero-terminated in MP6's character set and control codes. Mp4MessGet makes
 * a window-ready copy: it drops the leading 0x0B, MP4's speaker codes (0x1C n; MP6's speaker
 * table has one entry, so they would read out of bounds) and, because rebuilt boards show no
 * speaker portrait, the 4-space indent MP4 puts at the start of each line for the portrait. */

#define MP4_MESS_CACHE_MAX 48
#define MP4_MESS_TEXT_MAX 512

static u8 *mp4MessData;
static u32 mp4MessSize;
static BOOL mp4MessTriedF;
static struct {
    s16 group;
    s16 index;
    char text[MP4_MESS_TEXT_MAX];
} mp4MessCache[MP4_MESS_CACHE_MAX];
static int mp4MessCacheNum;

static BOOL Mp4MessLoad(void)
{
    DVDFileInfo fi;
    u32 size;

    if (mp4MessData != NULL) {
        return TRUE;
    }
    if (mp4MessTriedF) {
        return FALSE;
    }
    mp4MessTriedF = TRUE;
    if (!DVDOpen("mp4:/mess/board_e.dat", &fi)) {
        OSReport("[MP4-BOARD] mess/board_e.dat not found on the MP4 disc\n");
        return FALSE;
    }
    size = fi.length;
    mp4MessData = (u8 *)malloc(size + 1);
    /* Starlit's DVDReadPrio returns TRUE/FALSE (src/os/dll_bridge.c), the SDK's a byte count. */
    if (mp4MessData == NULL || DVDReadPrio(&fi, mp4MessData, (s32)size, 0, 2) <= 0) {
        OSReport("[MP4-BOARD] couldn't read mess/board_e.dat (%u bytes)\n", (unsigned)size);
        free(mp4MessData);
        mp4MessData = NULL;
        DVDClose(&fi);
        return FALSE;
    }
    DVDClose(&fi);
    mp4MessData[size] = 0;
    mp4MessSize = size;
    return TRUE;
}

static const u8 *Mp4MessRaw(int group, int index)
{
    u32 groupNum;
    u32 groupOfs;
    u32 num;
    u32 strOfs;

    if (!Mp4MessLoad() || mp4MessSize < 4) {
        return NULL;
    }
    groupNum = rd32(mp4MessData);
    if (group < 0 || (u32)group >= groupNum || 4 + 4 * (groupNum) > mp4MessSize) {
        return NULL;
    }
    groupOfs = rd32(mp4MessData + 4 + 4 * group);
    if (groupOfs + 4 > mp4MessSize) {
        return NULL;
    }
    num = rd32(mp4MessData + groupOfs);
    if (index < 0 || (u32)index >= num || groupOfs + 4 + 4 * num > mp4MessSize) {
        return NULL;
    }
    strOfs = groupOfs + rd32(mp4MessData + groupOfs + 4 + 4 * index);
    if (strOfs >= mp4MessSize) {
        return NULL;
    }
    return mp4MessData + strOfs;
}

const u8 *Mp4MessRawGet(int group, int index)
{
    return Mp4MessRaw(group, index);
}

u32 Mp4MessGet(int group, int index)
{
    const u8 *src;
    char *dst;
    char *end;
    BOOL lineStartF = TRUE;
    int i;

    for (i = 0; i < mp4MessCacheNum; i++) {
        if (mp4MessCache[i].group == group && mp4MessCache[i].index == index) {
            return (u32)(uintptr_t)mp4MessCache[i].text;
        }
    }
    if (mp4MessCacheNum >= MP4_MESS_CACHE_MAX) {
        mp4MessCacheNum = 0; /* recycle; callers re-fetch per window */
    }
    i = mp4MessCacheNum++;
    mp4MessCache[i].group = (s16)group;
    mp4MessCache[i].index = (s16)index;
    dst = mp4MessCache[i].text;
    end = dst + MP4_MESS_TEXT_MAX - 1;
    src = Mp4MessRaw(group, index);
    if (src == NULL) {
        Mp4TextEncode(dst, "...");
        OSReport("[MP4-BOARD] missing MP4 message %d/%d\n", group, index);
        return (u32)(uintptr_t)dst;
    }
    if (*src == 0x0B) {
        src++;
    }
    while (*src != 0 && dst < end) {
        u8 c = *src;

        if (c == 0x1C) { /* speaker code + speaker number */
            src += (src[1] != 0) ? 2 : 1;
            continue;
        }
        if (lineStartF && src[0] == ' ' && src[1] == ' ' && src[2] == ' ' && src[3] == ' ') {
            src += 4;
            lineStartF = FALSE;
            continue;
        }
        lineStartF = (c == '\n' || c == 0xFF);
        *dst++ = (char)c;
        src++;
    }
    *dst = 0;
    return (u32)(uintptr_t)mp4MessCache[i].text;
}

