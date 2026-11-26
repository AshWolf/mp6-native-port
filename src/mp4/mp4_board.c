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
#include "mp4_board.h"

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
