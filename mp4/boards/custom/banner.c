/* The Extra Player's turn banner: "Go, ???!" with a crowned Shy Guy, in the manner of the players' own.
 * Drawn here from distances to lines and ovals, so the board needs no picture file. Plain C, nothing
 * of the game's: BannerDraw fills w x w pixels, four bytes each (red, green, blue, alpha). */
#include <math.h>

#include "banner.h"

#define MAX_SEG 220
#define UNIT 360.0f /* the drawing's own size */

typedef struct {
    float x0, y0, x1, y1;
} SEG;

static SEG seg[MAX_SEG];
static int segNum;
static float penX, penY, penSize; /* where the next letter's box starts, and its scale */

static void Line(float x0, float y0, float x1, float y1)
{
    /* the letters climb a little to the right */
    const float c = 0.985f, s = -0.174f;
    float ax = x0 * penSize, ay = y0 * penSize, bx = x1 * penSize, by = y1 * penSize;

    if (segNum < MAX_SEG) {
        seg[segNum].x0 = penX + ax * c - ay * s;
        seg[segNum].y0 = penY + ax * s + ay * c;
        seg[segNum].x1 = penX + bx * c - by * s;
        seg[segNum].y1 = penY + bx * s + by * c;
        segNum++;
    }
}

/* Angles in degrees, 0 to the right, 90 down. */
static void Arc(float cx, float cy, float rx, float ry, float from, float to)
{
    int n = 16, i;

    for (i = 0; i < n; i++) {
        float a = (from + (to - from) * (float)i / (float)n) * 0.01745329f;
        float b = (from + (to - from) * (float)(i + 1) / (float)n) * 0.01745329f;

        Line(cx + rx * cosf(a), cy + ry * sinf(a), cx + rx * cosf(b), cy + ry * sinf(b));
    }
}

/* A letter's box is 1 high, its foot at y = 0. */
static void Letter(char c, float x, float y, float size)
{
    penX = x;
    penY = y;
    penSize = size;
    switch (c) {
        case 'G':
            Arc(0.40f, -0.5f, 0.38f, 0.48f, -38.0f, -345.0f);
            Line(0.78f, -0.40f, 0.48f, -0.42f);
            Line(0.76f, -0.40f, 0.76f, -0.12f);
            break;
        case 'o':
            Arc(0.30f, -0.30f, 0.27f, 0.29f, 0.0f, 360.0f);
            break;
        case ',':
            Line(0.05f, -0.04f, 0.0f, 0.17f);
            break;
        case '?':
            Arc(0.27f, -0.70f, 0.25f, 0.27f, -185.0f, 60.0f);
            Line(0.395f, -0.466f, 0.27f, -0.27f);
            Line(0.26f, 0.0f, 0.27f, 0.0f);
            break;
        case '!':
            Line(0.07f, -0.96f, 0.05f, -0.30f);
            Line(0.04f, 0.0f, 0.05f, 0.0f);
            break;
    }
}

static float LetterDist(float x, float y)
{
    float best = 1.0e9f;
    int i;

    for (i = 0; i < segNum; i++) {
        float dx = seg[i].x1 - seg[i].x0, dy = seg[i].y1 - seg[i].y0, px = x - seg[i].x0, py = y - seg[i].y0;
        float t = (px * dx + py * dy) / (dx * dx + dy * dy + 1.0e-6f), d;

        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        px -= dx * t;
        py -= dy * t;
        d = px * px + py * py;
        best = d < best ? d : best;
    }
    return sqrtf(best);
}

/* Roughly the distance to an oval's edge, less than 0 inside. */
static float Oval(float x, float y, float cx, float cy, float rx, float ry)
{
    float u = (x - cx) / rx, v = (y - cy) / ry, k = sqrtf(u * u + v * v);
    float g = sqrtf(u * u / (rx * rx) + v * v / (ry * ry));

    return g < 1.0e-5f ? -(rx < ry ? rx : ry) : k * (k - 1.0f) / g;
}

static float Star(float x, float y, float cx, float cy, float r)
{
    float a = atan2f(x - cx, cy - y), d = sqrtf((x - cx) * (x - cx) + (y - cy) * (y - cy));
    float w = 6.2831853f / 5.0f, m = a - w * floorf(a / w + 0.5f), k;

    k = fabsf(m) / (w * 0.5f); /* 0 on a point, 1 between two */
    return (d - r * (1.0f - 0.52f * powf(k, 0.62f))) * 0.7f;
}

/* Five spikes with a flat foot. */
static float Crown(float x, float y, float cx, float cy, float half, float high)
{
    float u = (x - cx) / half, v = cy - y + 5.0f * u * u, k = fabsf(u) * 2.0f, top, side;

    k = fabsf(k - floorf(k + 0.5f)) * 2.0f; /* 0 at a spike, 1 in a gap */
    top = high * (1.0f - 0.55f * k) + 4.0f * fabsf(u);
    side = (fabsf(u) - 1.0f - v / high * 0.16f) * half;
    v = v > top ? (v - top) * 0.6f : v < 0.0f ? -v : -(top - v < v ? (top - v) * 0.6f : v);
    return side > v ? side : v;
}

/* A Santa hat's cloth: round a bent line, thinner towards the tip. */
static float Cloth(float x, float y)
{
    static const float at[7][3] = { { 184, 112, 55 }, { 188, 78, 47 }, { 203, 51, 34 }, { 224, 41, 23 }, { 243, 48, 14 }, { 254, 65, 9 }, { 258, 80, 6 } };
    float best = 1.0e9f;
    int i;

    for (i = 0; i < 6; i++) {
        float dx = at[i + 1][0] - at[i][0], dy = at[i + 1][1] - at[i][1], px = x - at[i][0], py = y - at[i][1], d;
        float t = (px * dx + py * dy) / (dx * dx + dy * dy);

        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        d = hypotf(px - dx * t, py - dy * t) - (at[i][2] + (at[i + 1][2] - at[i][2]) * t);
        best = d < best ? d : best;
    }
    return best;
}

typedef struct {
    float r, g, b, a;
} INK;

/* Lays a colour down wherever the distance is below 0. */
static void Over(INK *p, float dist, float soft, float r, float g, float b)
{
    float k = 0.5f - dist / soft;

    if (k <= 0.0f) {
        return;
    }
    k = k > 1.0f ? 1.0f : k;
    p->r = (p->r * p->a * (1.0f - k) + r * k);
    p->g = (p->g * p->a * (1.0f - k) + g * k);
    p->b = (p->b * p->a * (1.0f - k) + b * k);
    p->a = p->a * (1.0f - k) + k;
    p->r /= p->a;
    p->g /= p->a;
    p->b /= p->a;
}

void BannerDraw(unsigned char *out, int w)
{
    static const float stars[3][3] = { { 309, 62, 25 }, { 326, 104, 13 }, { 330, 196, 17 } };
    float soft = 1.3f * UNIT / (float)w;
    int ix, iy, i;

    segNum = 0;
    Letter('G', 28.0f, 258.0f, 74.0f);
    Letter('o', 98.0f, 246.0f, 74.0f);
    Letter(',', 158.0f, 236.0f, 74.0f);
    for (i = 0; i < 3; i++) {
        Letter('?', 108.0f + 62.0f * (float)i, 343.0f - 11.0f * (float)i, 72.0f);
    }
    Letter('!', 302.0f, 309.0f, 72.0f);
    for (iy = 0; iy < w; iy++) {
        for (ix = 0; ix < w; ix++, out += 4) {
            float x = ((float)ix + 0.5f) * UNIT / (float)w, y = ((float)iy + 0.5f) * UNIT / (float)w, d, shade;
            INK p = { 0.0f, 0.0f, 0.0f, 0.0f };

            /* the badge: night, with a paler sweep across it */
            d = Oval(x, y, 184.0f, 186.0f, 142.0f, 122.0f);
            Over(&p, d - 9.0f, soft, 255, 255, 255);
            Over(&p, d, soft, 66, 34, 112);
            Over(&p, d > -(y - 120.0f - 0.35f * x) ? d : -(y - 120.0f - 0.35f * x), soft, 104, 58, 158);
            Over(&p, d > Oval(x, y, 120.0f, 120.0f, 150.0f, 120.0f) ? d : Oval(x, y, 120.0f, 120.0f, 150.0f, 120.0f), 26.0f, 136, 84, 190);

            for (i = 0; i < 3; i++) {
                d = Star(x, y, stars[i][0], stars[i][1], stars[i][2]);
                Over(&p, d - 5.0f, soft, 255, 255, 255);
                Over(&p, d, soft, 255, 196, 32);
            }

            /* him: hood, Santa hat, crown, mask */
            d = Oval(x, y, 184.0f, 178.0f, 78.0f, 84.0f);
            Over(&p, d - 7.0f, soft, 255, 255, 255);
            Over(&p, d, soft, 176, 26, 34);
            Over(&p, Oval(x, y, 172.0f, 160.0f, 60.0f, 62.0f), 30.0f, 214, 44, 46);
            Over(&p, Cloth(x, y) - 7.0f, soft, 255, 255, 255);
            Over(&p, Oval(x, y, 259.0f, 92.0f, 14.0f, 14.0f) - 7.0f, soft, 255, 255, 255);
            Over(&p, Oval(x, y, 184.0f, 122.0f, 74.0f, 17.0f) - 7.0f, soft, 255, 255, 255);
            d = Crown(x, y, 184.0f, 104.0f, 57.0f, 58.0f);
            Over(&p, d - 7.0f, soft, 255, 255, 255);
            Over(&p, Cloth(x, y), soft, 150, 14, 24);
            Over(&p, Cloth(x + 3.0f, y + 2.0f) + 5.0f, 12.0f, 226, 34, 38);
            Over(&p, Oval(x, y, 259.0f, 92.0f, 14.0f, 14.0f), soft, 196, 200, 220);
            Over(&p, Oval(x, y, 257.0f, 89.0f, 10.0f, 10.0f), 7.0f, 255, 255, 255);
            Over(&p, d, soft, 178, 112, 8);
            shade = (x - 184.0f) / 57.0f;
            Over(&p, d + 3.5f, soft, 255.0f - 34.0f * shade * shade, 206.0f - 44.0f * fabsf(shade), 44);
            for (i = -1; i <= 1; i++) {
                Over(&p, Oval(x, y, 184.0f + 34.0f * (float)i, 90.0f + 2.0f * (float)(i * i), 6.0f, 7.0f), soft, i ? 60 : 226,
                    i ? 150 : 40, i ? 236 : 60);
            }
            d = Oval(x, y, 184.0f, 188.0f, 58.0f, 68.0f);
            Over(&p, d - 3.0f, soft, 60, 16, 22);
            Over(&p, d, soft, 214, 208, 214);
            Over(&p, Oval(x, y, 178.0f, 180.0f, 50.0f, 60.0f), 16.0f, 255, 253, 246);
            Over(&p, Oval(x, y, 161.0f, 172.0f, 13.0f, 23.0f), soft, 16, 10, 18);
            Over(&p, Oval(x, y, 207.0f, 172.0f, 13.0f, 23.0f), soft, 16, 10, 18);
            Over(&p, Oval(x, y, 184.0f, 222.0f, 9.0f, 10.0f), soft, 16, 10, 18);
            shade = 1.6f * sinf(x * 0.32f); /* the fur, over his forehead and the crown's foot */
            Over(&p, Oval(x, y, 184.0f, 123.0f, 74.0f, 17.0f) - shade, soft, 186, 190, 212);
            Over(&p, Oval(x, y, 183.0f, 120.0f, 70.0f, 12.0f) - shade, 7.0f, 255, 255, 255);

            d = LetterDist(x, y);
            Over(&p, d - 17.0f, soft, 255, 255, 255);
            Over(&p, d - 11.0f, soft, 92, 8, 20);
            shade = (y - 190.0f) / 140.0f;
            shade = shade < 0.0f ? 0.0f : shade > 1.0f ? 1.0f : shade;
            Over(&p, d - 8.5f, soft, 250.0f - 40.0f * shade, 70.0f - 50.0f * shade, 58.0f - 26.0f * shade);

            out[0] = (unsigned char)(p.r < 0.0f ? 0.0f : p.r > 255.0f ? 255.0f : p.r);
            out[1] = (unsigned char)(p.g < 0.0f ? 0.0f : p.g > 255.0f ? 255.0f : p.g);
            out[2] = (unsigned char)(p.b < 0.0f ? 0.0f : p.b > 255.0f ? 255.0f : p.b);
            out[3] = (unsigned char)(p.a * 255.0f);
        }
    }
}
