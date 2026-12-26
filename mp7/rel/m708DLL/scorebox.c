#include "REL/m708DLL.h"

/* scorebox.cpp: a score box (MgScoreBox) with optional character icons, kept inside bounds. */

void *lbl_1_data_1450[4] = { NULL, NULL, fn_1_21B00, NULL };

static inline s32 M708_IconsWidth(s32 chars)
{
    return chars <= 0 ? 0 : chars * 34 + 5;
}

static inline u32 M708_BoxSize(u32 size)
{
    return size < 0x30 ? 0x30 : size;
}

M708_SCOREBOX *fn_1_21814(M708_SCOREBOX *box, s32 w, s32 h)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreate(w + 16, h);
    box->chars = 0;
    box->w = M708_BoxSize((w + 0x1F) & ~0xF);
    box->h = M708_BoxSize((h + 0xF) & ~0xF);
    fn_1_21A68(box);
    return box;
}

M708_SCOREBOX *fn_1_218D0(M708_SCOREBOX *box, s32 w, s32 unused, s32 charNo)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreateChar(w + 0x2F, 0x30, charNo);
    box->chars = 1;
    box->w = M708_BoxSize((w + 0x3E) & ~0xF);
    box->h = 0x30;
    fn_1_21A68(box);
    return box;
}

M708_SCOREBOX *fn_1_21984(M708_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreateCharMulti(w + M708_IconsWidth(num) + 8, 0x30, num, charTbl);
    box->chars = num;
    box->w = M708_BoxSize((w + M708_IconsWidth(num) + 0x17) & ~0xF);
    box->h = 0x30;
    fn_1_21A68(box);
    return box;
}

void fn_1_21A68(M708_SCOREBOX *box)
{
    fn_1_220F8(box, 0.0f);
    fn_1_21F54(box, 16, 560, 40, 440);
    box->x = 0.0f;
    box->y = 0.0f;
    MgScoreBoxPosSet(box->gid, 0.0f, 0.0f);
}

M708_SCOREBOX *fn_1_21B00(M708_SCOREBOX *box, s16 del)
{
    if (box) {
        box->vtbl = lbl_1_data_1450;
        MgScoreBoxKill(box->gid);
        if (del > 0) {
            fn_1_C444(box);
        }
    }
    return box;
}

float fn_1_21B64(M708_SCOREBOX *box)
{
    return box->y;
}

/* Left edge of the text, after the icons. */
float fn_1_21B6C(M708_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 8 : M708_IconsWidth(box->chars);
    return box->x - box->w / 2 + ofs;
}

/* Right edge of the text. */
float fn_1_21C38(M708_SCOREBOX *box)
{
    return box->x + box->w / 2 - 8.0f;
}

/* Width left for the text. */
s32 fn_1_21C90(M708_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 16 : M708_IconsWidth(box->chars) + 8;
    return box->w - ofs;
}

void fn_1_21D00(M708_SCOREBOX *box, float x, float y)
{
    float xmin = box->xmin < 0 ? x : box->xmin;
    float xmax = box->xmax < 0 ? x : box->xmax;
    float ymin = box->ymin < 0 ? y : box->ymin;
    float ymax = box->ymax < 0 ? y : box->ymax;

    box->x = x < xmin ? xmin : (x > xmax ? xmax : x);
    box->y = y < ymin ? ymin : (y > ymax ? ymax : y);
    MgScoreBoxPosSet(box->gid, box->x, box->y);
}

void fn_1_21F54(M708_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1)
{
    fn_1_21FBC(box, x0);
    fn_1_21FF8(box, x1);
    fn_1_22038(box, y0);
    fn_1_22078(box, y1);
}

void fn_1_21FBC(M708_SCOREBOX *box, s32 x)
{
    box->xmin = x < 0 ? -1 : x + box->w / 2;
}

void fn_1_21FF8(M708_SCOREBOX *box, s32 x)
{
    box->xmax = x < 0 ? -1 : x - box->w / 2 + 2;
}

void fn_1_22038(M708_SCOREBOX *box, s32 y)
{
    box->ymin = y < 0 ? -1 : y + (box->h / 2 - 4);
}

void fn_1_22078(M708_SCOREBOX *box, s32 y)
{
    box->ymax = y < 0 ? -1 : y - box->h / 2 + 5;
}

void fn_1_220B8(M708_SCOREBOX *box, s32 charNo)
{
    MgScoreBoxCharColorSet(box->gid, charNo);
}

void fn_1_220F8(M708_SCOREBOX *box, float tpLvl)
{
    MgScoreBoxTPLvlSet(box->gid, tpLvl);
    MgScoreBoxDispSet(box->gid, tpLvl > 0.0f);
}
