/* The rule card of the eight-player party in Party Mode's menu (compat/decomp/.../mdparty.c.patch), beside MP6's
 * Battle Royale and Team Match. It is drawn at run time: MP6's blue octagon and burst, and in it four of the pairs MP7
 * shows for its own four-team rule (mdparty7.bin 49), in the colours of MP6's players. */
#include "dolphin.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/memory.h"
#include "mp6_texture.h"
#include "mp7_board.h"
#include "mp7_data.h"

#include <math.h>
#include <string.h>

#define CARD_W 128
#define PAIRS_DATA MP7_DATANUM(182 << 16 | 49)
#define PAIRS_W 132
#define PAIRS_H 120
#define FIG_X 19 /* the red pair in MP7's picture, clear of its ring */
#define FIG_Y 24
#define FIG_W 44
#define FIG_H 34

typedef struct {
    float r, g, b;
} COLOR;

static u32 Be(const u8 *p, int n)
{
    u32 v = 0;

    while (n-- > 0) v = v << 8 | *p++;
    return v;
}

static COLOR Mix(COLOR a, COLOR b, float t)
{
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    a.r += (b.r - a.r) * t;
    a.g += (b.g - a.g) * t;
    a.b += (b.b - a.b) * t;
    return a;
}

/* MP6's card without its figures, `x` and `y` from the middle. */
static COLOR CardAt(float x, float y)
{
    static const COLOR white = { 255, 255, 255 }, line = { 24, 115, 189 }, mid = { 222, 240, 250 },
                       rim = { 122, 180, 218 }, glow = { 231, 165, 255 }, burst = { 165, 95, 247 },
                       edge = { 66, 74, 222 }, halo = { 214, 198, 255 };
    /* the burst's points: far and near ones in turn */
    static const float reach[16] = { 45, 15, 38, 14, 43, 15, 36, 14, 45, 15, 38, 14, 43, 15, 36, 14 };
    float side = 0.0f, r = sqrtf(x * x + y * y), turn = (atan2f(y, x) + 3.14159265f) / 6.2831853f * 16.0f, star, t;
    int i;

    for (i = 0; i < 8; i++) {
        float a = (22.5f + 45.0f * i) * 0.017453292f, d = x * cosf(a) + y * sinf(a);
        if (d > side) side = d;
    }
    if (side >= 44.7f) return (side < 47.3f || (side >= 54.3f && side < 56.5f)) ? line : white;
    i = (int)turn & 15;
    t = turn - floorf(turn);
    {   /* the straight edge between two points of the star */
        float a = reach[i], b = reach[(i + 1) & 15], w = 6.2831853f / 16.0f;
        star = a * b * sinf(w) / (a * sinf(t * w) + b * sinf((1.0f - t) * w));
    }
    if (r < star - 3.0f) return Mix(glow, burst, r / 26.0f);
    if (r < star - 1.2f) return edge;
    if (r < star) return halo;
    return Mix(mid, rim, r / 48.0f);
}

/* A texel of MP7's red pair in another colour: its alpha, and the colour in *out. */
static float FigureAt(const u8 *pic, int x, int y, COLOR body, COLOR *out)
{
    static const COLOR white = { 255, 255, 255 };
    int v = mp6_rgb5a3_get(pic, PAIRS_W, FIG_X + x, FIG_Y + y);
    float r, g, a = 1.0f;

    if (v & 0x8000) {
        r = (v >> 10 & 31) / 31.0f;
        g = (v >> 5 & 31) / 31.0f;
    } else {
        a = (v >> 12 & 7) / 7.0f;
        r = (v >> 8 & 15) / 15.0f;
        g = (v >> 4 & 15) / 15.0f;
    }
    if (a < 1.0f || r < 0.02f) { /* the drop shadow is only half there; the eyes are black */
        *out = (COLOR){ 0, 0, 0 };
        return a < 1.0f ? 0.0f : 1.0f;
    }
    /* red times a shade, on its way to white */
    *out = Mix(body, white, (g / r - 0.26f) / 0.74f);
    out->r *= r;
    out->g *= r;
    out->b *= r;
    return a;
}

ANIMDATA *mp7_menu_card(ANIMDATA *retail)
{
    static _Alignas(32) u8 texels[CARD_W * CARD_W * 2];
    static ANIMDATA card;
    static ANIMBMP bmp;
    static const COLOR body[4] = { { 250, 75, 102 }, { 123, 140, 239 }, { 41, 198, 82 }, { 247, 173, 74 } };
    u8 *disc = HuDataSelHeapReadNum(PAIRS_DATA, HU_MEMNUM_OVL, HEAP_MODEL), *head, *pic = NULL;
    int x, y, i;

    if (disc != NULL) {
        head = disc + Be(disc + 16, 4);
        if ((head[1] & 0xF) == ANIM_BMP_RGB5A3 && Be(head + 4, 2) == PAIRS_W && Be(head + 6, 2) == PAIRS_H) {
            pic = disc + Be(head + 16, 4);
        }
    }
    for (y = 0; y < CARD_W; y++) for (x = 0; x < CARD_W; x++) {
        COLOR sum = { 0, 0, 0 };

        for (i = 0; i < 9; i++) {
            COLOR c = CardAt(x - 63.5f + (i % 3 - 1) / 3.0f, y - 63.5f + (i / 3 - 1) / 3.0f);
            sum.r += c.r / 9.0f;
            sum.g += c.g / 9.0f;
            sum.b += c.b / 9.0f;
        }
        for (i = 0; i < 4 && pic != NULL; i++) {
            int u = x - (i & 1 ? 66 : 18), v = y - (i & 2 ? 65 : 30);
            COLOR c;
            float a;

            if (u < 0 || u >= FIG_W || v < 0 || v >= FIG_H) continue;
            a = FigureAt(pic, u, v, body[i], &c);
            sum = Mix(sum, c, a);
        }
        mp6_rgb5a3_put(texels, CARD_W, x, y,
            0x8000 | (int)(sum.r / 8.2258f + 0.5f) << 10 | (int)(sum.g / 8.2258f + 0.5f) << 5 | (int)(sum.b / 8.2258f + 0.5f));
    }
    if (disc != NULL) HuDataClose(disc);
    card = *retail;
    bmp = *retail->bmp;
    card.bmp = &bmp;
    card.useNum = 0x4000; /* the models that show it count down when they go */
    bmp.pixSize = 16;
    bmp.dataFmt = (u8)((bmp.dataFmt & ~ANIM_BMP_FMTMASK) | ANIM_BMP_RGB5A3);
    bmp.palNum = 0;
    bmp.palData = NULL;
    bmp.sizeX = bmp.sizeY = CARD_W;
    bmp.dataSize = sizeof(texels);
    bmp.data = texels;
    DCStoreRange(texels, sizeof(texels));
    GXInvalidateTexAll();
    return &card;
}
