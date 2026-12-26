/* The battle minigame vote's cards for MP4's games.
 *
 * MP6 shows each battle game as a 128x128 picture in an octagon frame. MP4's games only have their square instruction
 * picture (320x320). Between mp6_battle_card_begin and _end, such a picture is turned into a card as it is read: one of
 * MP6's own cards with MP4's picture inside the frame. Both are CMPR; the card is written as RGB5A3 over the picture,
 * which is bigger. Also here: the CMPR reader that the pick screen (mp7_pick.c) shares. */
#include "dolphin.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/memory.h"
#include "mp6_texture.h"
#include <string.h>

#define CARD_W 128
#define PICTURE_W 320

static u8 *frame; /* an MP6 card as it is on disc */

static u32 Be(const u8 *p, int n)
{
    u32 v = 0;

    while (n-- > 0) {
        v = v << 8 | *p++;
    }
    return v;
}

void mp6_rgb5a3_put(u8 *pic, int w, int x, int y, int v)
{
    u8 *p = pic + 2 * ((y / 4 * (w / 4) + x / 4) * 16 + y % 4 * 4 + x % 4);

    p[0] = (u8)(v >> 8);
    p[1] = (u8)v;
}

int mp6_rgb5a3_get(const u8 *pic, int w, int x, int y)
{
    return (int)Be(pic + 2 * ((y / 4 * (w / 4) + x / 4) * 16 + y % 4 * 4 + x % 4), 2);
}

/* 8x8 tiles of four blocks: two colours and 16 choices between them. */
int mp6_cmpr_get(const u8 *pic, int w, int x, int y)
{
    const u8 *p = pic + 8 * ((y / 8 * (w / 8) + x / 8) * 4 + y % 8 / 4 * 2 + x % 8 / 4);
    int a = (int)Be(p, 2), b = (int)Be(p + 2, 2), k = p[4 + y % 4] >> (6 - 2 * (x % 4)) & 3, i, out = 0x8000;
    static const int shift[3] = { 11, 6, 0 };

    if (a <= b && k == 3) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        int c = a >> shift[i] & 31, d = b >> shift[i] & 31;

        c = k == 0 ? c : k == 1 ? d : a <= b ? (c + d) / 2 : k == 2 ? (2 * c + d) / 3 : (c + 2 * d) / 3;
        out |= c << (10 - 5 * i);
    }
    return out;
}

static u8 *Bitmap(u8 *anim, int w)
{
    u8 *bmp = anim + Be(anim + 16, 4);

    return bmp - anim < 0x1000 && (bmp[1] & 0xF) == ANIM_BMP_CMPR && Be(bmp + 4, 2) == (u32)w && Be(bmp + 6, 2) == (u32)w ? bmp : NULL;
}

void mp6_battle_card_begin(int frameDataNum)
{
    frame = HuDataReadNum(frameDataNum, HU_MEMNUM_OVL);
}

void mp6_battle_card_end(void)
{
    if (frame != NULL) {
        HuDataClose(frame);
        frame = NULL;
    }
}

/* Every file just unpacked comes by here (mg_faces.c). */
void mp6_battle_card_patch(u8 *anim)
{
    static u8 card[CARD_W * CARD_W * 2];
    u8 *from, *bmp;
    const u8 *picture, *own;
    u32 head;
    int x, y, i;

    if (frame == NULL || anim == NULL || anim == frame || (from = Bitmap(anim, PICTURE_W)) == NULL || (bmp = Bitmap(frame, CARD_W)) == NULL) {
        return;
    }
    head = Be(bmp + 16, 4);
    picture = anim + Be(from + 16, 4);
    own = frame + head;
    for (y = 0; y < CARD_W; y++) {
        for (x = 0; x < CARD_W; x++) {
            /* The frame's inside: an octagon with a corner at the top, 48 from its middle. */
            float dx = x + 0.5f - CARD_W / 2, dy = y + 0.5f - CARD_W / 2, ax = dx < 0.0f ? -dx : dx, ay = dy < 0.0f ? -dy : dy;
            float out = ax > ay ? 0.9239f * ax + 0.3827f * ay : 0.3827f * ax + 0.9239f * ay;

            if (out < 44.6f) {
                int sum[3] = { 16 / 2, 16 / 2, 16 / 2 };

                for (i = 0; i < 16; i++) {
                    int u = (int)((dx + (i % 4 - 1.5f) / 4.0f) * (PICTURE_W / 98.0f)) + PICTURE_W / 2;
                    int v = (int)((dy + (i / 4 - 1.5f) / 4.0f) * (PICTURE_W / 98.0f)) + PICTURE_W / 2, c = mp6_cmpr_get(picture, PICTURE_W, u, v);

                    sum[0] += c >> 10 & 31;
                    sum[1] += c >> 5 & 31;
                    sum[2] += c & 31;
                }
                mp6_rgb5a3_put(card, CARD_W, x, y, 0x8000 | sum[0] / 16 << 10 | sum[1] / 16 << 5 | sum[2] / 16);
            } else {
                mp6_rgb5a3_put(card, CARD_W, x, y, mp6_cmpr_get(own, CARD_W, x, y));
            }
        }
    }
    memcpy(anim, frame, head);
    memcpy(anim + head, card, sizeof(card));
    bmp = anim + (bmp - frame);
    bmp[0] = 16;
    bmp[1] = (u8)((bmp[1] & 0xF0) | ANIM_BMP_RGB5A3);
    for (i = 0; i < 4; i++) {
        bmp[8 + i] = (u8)(sizeof(card) >> (24 - 8 * i));
    }
}
