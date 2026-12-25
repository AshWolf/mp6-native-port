/* World bend, game side: builds the parameter block for Aurora's GXSetWorldBend and does the same
 * sum on the CPU for visibility tests. The shader's half is third_party/aurora/lib/gx/world_bend.hpp;
 * keep the two in step. */
#include "dolphin.h"
#include "game/hu3d.h"
#include <math.h>
#include <string.h>

#include "mp6_world_bend.h"

/* third_party/aurora/include/dolphin/gx/GXAurora.h (game code sees the decomp's GX headers). */
#define GX_WORLD_BEND_HEADER 64
extern void GXSetWorldBend(const float *values, unsigned int count);

static MP6_WORLD_BEND bend;
static int bendOn;
static int bendSent;
static unsigned char levelF[HU3D_MODEL_MAX];
static float block[GX_WORLD_BEND_HEADER + 8 * MP6_BEND_ISLAND_MAX]; /* as last sent */
static int blockNum;
static float focus[3]; /* the board camera's target when it was last set */
static float level[3]; /* the creases' own turn (radians) and shift, x and y */

#define CREASE_EARLY 220.0f
#define CREASE_GLIDE 0.07f /* a tick */

static float Creases(float *p)
{
    float s = p[0], phi = 0.0f, end, x, y;
    int i;

    if (bend.creaseNum <= 0) {
        return 0.0f;
    }
    end = x = bend.crease[0].x - 0.5f * bend.crease[0].width;
    y = 0.0f;
    if (s > end) {
        for (i = 0; i < bend.creaseNum; i++) {
            const MP6_BEND_CREASE *c = &bend.crease[i];
            float from = c->x - 0.5f * c->width;
            float run = (s < from ? s : from) - end;
            float u, r;

            if (c->angle < 0.005f) {
                continue;
            }
            x += run * cosf(phi);
            y += run * sinf(phi);
            end += run;
            if (s <= from) {
                break;
            }
            u = (s - from) / c->width;
            u = (u > 1.0f ? 1.0f : u) * c->angle;
            r = c->width / c->angle + c->ground;
            x += r * (sinf(phi + u) - sinf(phi));
            y += r * (cosf(phi) - cosf(phi + u));
            phi += u;
            end = from + c->width;
            if (s < end) {
                end = s;
                break;
            }
        }
    }
    x += (s - end) * cosf(phi);
    y += (s - end) * sinf(phi);
    p[0] = x - p[1] * sinf(phi);
    p[1] = y + p[1] * cosf(phi);
    return phi;
}

/* How far the board has turned for whoever is at the target: it begins well short of a crease and ends
 * well past it, so that crossing one is a slow roll. */
static float TurnWanted(void)
{
    float turn = 0.0f;
    int i;

    for (i = 0; i < bend.creaseNum; i++) {
        float t = (focus[0] - bend.crease[i].x) / (bend.crease[i].width + 2.0f * CREASE_EARLY) + 0.5f;

        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        turn -= bend.crease[i].angle * t * t * (3.0f - 2.0f * t);
    }
    return turn;
}

/* The target stays where it is. */
static void LevelGet(void)
{
    float p[3] = { focus[0], focus[1], focus[2] };

    Creases(p);
    level[1] = focus[0] - (p[0] * cosf(level[0]) - p[1] * sinf(level[0]));
    level[2] = focus[1] - (p[0] * sinf(level[0]) + p[1] * cosf(level[0]));
}

static void Crease(float *p)
{
    float x, y;

    if (bend.creaseNum <= 0) {
        return;
    }
    Creases(p);
    x = p[0];
    y = p[1];
    p[0] = x * cosf(level[0]) - y * sinf(level[0]) + level[1];
    p[1] = x * sinf(level[0]) + y * cosf(level[0]) + level[2];
}

void mp6_world_bend_set(const MP6_WORLD_BEND *b)
{
    int wasOn = bendOn;

    bendOn = b != NULL && (b->radius > 0.0f || b->amount > 0.0f || b->creaseNum > 0 || b->pageAngle != 0.0f || b->turn != 0.0f || b->shift[0] != 0.0f);
    if (bendOn) {
        static float last;
        int glide = wasOn && bend.creaseNum > 0 && b->creaseNum > 0 && fabsf(focus[0] - last) < 200.0f; /* not over a cut */

        bend = *b;
        last = focus[0];
        level[0] += (TurnWanted() - level[0]) * (glide ? CREASE_GLIDE : 1.0f);
        LevelGet();
    }
    if (b == NULL) {
        memset(levelF, 0, sizeof(levelF));
    }
}

static void Carry(const MP6_BEND_ISLAND *i, const float *p, float *out)
{
    float a = i->tilt * 0.017453293f;
    float x = p[0] - i->x;

    out[0] = i->x + i->dx + x * cosf(a) - p[1] * sinf(a);
    out[1] = i->dy + x * sinf(a) + p[1] * cosf(a);
    out[2] = p[2] + i->dz;
}

static void Drift(const float *p, float *out)
{
    float d0 = 1e30f, d1 = 1e30f, u, t, a[3], b[3];
    int i0 = 0, i1 = 0, i;

    for (i = 0; i < bend.islandNum; i++) {
        float d = hypotf(p[0] - bend.island[i].x, p[2] - bend.island[i].z);

        if (d < d0) {
            d1 = d0; i1 = i0; d0 = d; i0 = i;
        } else if (d < d1) {
            d1 = d; i1 = i;
        }
    }
    u = 1.0f - (d1 - d0) / bend.gap;
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    t = 0.5f * u * u * (3.0f - 2.0f * u);
    Carry(&bend.island[i0], p, a);
    Carry(&bend.island[i1], p, b);
    for (i = 0; i < 3; i++) {
        out[i] = a[i] + (b[i] - a[i]) * t;
    }
}

static void HomeGet(float *home)
{
    int i;

    home[0] = home[1] = home[2] = 0.0f;
    if (bend.amount > 0.0f && bend.islandNum > 0) {
        Drift(focus, home);
        for (i = 0; i < 3; i++) {
            home[i] -= focus[i];
        }
    }
}

void mp6_world_bend_drift(const float *from, const float *to, float *out)
{
    float a[3], b[3];
    int i;

    out[0] = out[1] = out[2] = 0.0f;
    if (bend.amount > 0.0f && bend.islandNum > 0) {
        Drift(from, a);
        Drift(to, b);
        for (i = 0; i < 3; i++) {
            out[i] = ((b[i] - to[i]) - (a[i] - from[i])) * bend.amount;
        }
    }
}

static void Page(float *p)
{
    float side = bend.pageAngle > 0.0f ? 1.0f : -1.0f;
    float angle = fabsf(bend.pageAngle);
    float s = side * (p[0] - bend.pageX);

    if (angle > 0.005f && s > 0.0f) {
        float len = 3.14159265f * bend.pageRadius;
        float r = len / angle;
        float a = (s < len ? s : len) / r;
        float on = s > len ? s - len : 0.0f;
        float high = p[1] - bend.pageGround;
        float tall = (high - 0.5f * bend.pageRadius) / (0.4f * bend.pageRadius);

        if (tall > 0.0f) {
            high += (bend.pageRadius * (0.9f - 0.4f * expf(-tall)) - high) * (s < len ? s / len : 1.0f) * angle / 3.14159265f;
        }
        p[0] = bend.pageX + side * ((r - high) * sinf(a) + on * cosf(a));
        p[1] = bend.pageGround + r - (r - high) * cosf(a) + on * sinf(a);
    }
    {
        float x = p[0], y = p[1];

        p[0] = x * cosf(bend.turn) - y * sinf(bend.turn) + bend.shift[0];
        p[1] = x * sinf(bend.turn) + y * cosf(bend.turn) + bend.shift[1];
        p[2] += bend.shift[2];
    }
}

int mp6_world_bend_point(float *x, float *y, float *z)
{
    float p[3] = { *x, *y, *z };
    int i;

    if (!bendOn) {
        return 0;
    }
    if (bend.amount > 0.0f && bend.islandNum > 0) {
        float home[3], d[3];

        HomeGet(home);
        Drift(p, d);
        for (i = 0; i < 3; i++) {
            p[i] += (d[i] - home[i] - p[i]) * bend.amount;
        }
    }
    if (bend.radius > 0.0f) {
        float ax = p[0] - focus[0];
        float az = focus[2] - p[2] > 0.0f ? focus[2] - p[2] : 0.0f;
        float r = hypotf(ax, az);

        if (r > bend.flat) {
            float a = (r - bend.flat) / bend.radius;
            float high = p[1] - focus[1];
            float tall = (high - 0.3f * bend.radius) / (0.25f * bend.radius);
            float arm, reach, on;

            /* Up the wall, tall scenery is squeezed to stay short of the bowl's middle. */
            if (tall > 0.0f) {
                float s = (r - bend.flat) / (0.5f * bend.radius);

                s = s > 1.0f ? 1.0f : s;
                high += (bend.radius * (0.55f - 0.25f * expf(-tall)) - high) * s;
            }
            arm = bend.radius - high;
            if (a > bend.maxAngle) {
                a = bend.maxAngle;
            }
            on = r - bend.flat - a * bend.radius; /* past the largest angle the land runs straight on */
            reach = bend.flat + arm * sinf(a) + on * cosf(a);
            p[0] = focus[0] + ax / r * reach;
            p[1] = focus[1] + bend.radius - arm * cosf(a) + on * sinf(a);
            p[2] -= az / r * (reach - r);
        }
    }
    Crease(p);
    Page(p);
    *x = p[0];
    *y = p[1];
    *z = p[2];
    return 1;
}

void mp6_world_bend_camera(int camera, float (*view)[4])
{
    float *v = block;
    Mtx inv;
    int i, n;

    if (!bendOn || camera != 0) {
        return;
    }
    focus[0] = Hu3DCamera[camera].target.x;
    focus[1] = Hu3DCamera[camera].target.y;
    focus[2] = Hu3DCamera[camera].target.z;
    if (bend.anchorOn) {
        memcpy(focus, bend.anchor, sizeof(focus));
    }
    LevelGet();
    memset(block, 0, sizeof(block));
    PSMTXInverse(view, inv);
    memcpy(&v[0], inv, sizeof(Mtx));
    memcpy(&v[12], view, sizeof(Mtx));
    memcpy(&v[24], focus, sizeof(focus));
    v[27] = bend.radius;
    v[28] = bend.flat;
    v[29] = bend.islandNum > 0 ? bend.amount : 0.0f;
    v[30] = bend.gap > 1.0f ? bend.gap : 1.0f;
    v[31] = (float)bend.islandNum;
    HomeGet(&v[32]);
    v[35] = bend.maxAngle;
    v[36] = bend.pageX;
    v[37] = bend.pageAngle;
    v[38] = bend.pageRadius;
    v[39] = bend.pageGround;
    v[40] = bend.turn;
    memcpy(&v[41], bend.shift, sizeof(bend.shift));
    for (i = 0; i < bend.creaseNum && i < MP6_BEND_CREASE_MAX; i++) {
        memcpy(&v[44 + 4 * i], &bend.crease[i], 4 * sizeof(float));
    }
    memcpy(&v[60], level, sizeof(level));
    v[63] = (float)bend.creaseNum;
    n = v[29] > 0.0f ? bend.islandNum : 0;
    for (i = 0; i < n; i++) {
        const MP6_BEND_ISLAND *s = &bend.island[i];
        float *o = &v[GX_WORLD_BEND_HEADER + 8 * i];

        o[0] = s->x;
        o[1] = s->z;
        o[2] = s->dx;
        o[3] = s->dz;
        o[4] = s->dy;
        o[5] = cosf(s->tilt * 0.017453293f);
        o[6] = sinf(s->tilt * 0.017453293f);
    }
    blockNum = GX_WORLD_BEND_HEADER + 8 * n;
    GXSetWorldBend(v, blockNum);
    bendSent = 1;
}

int mp6_world_bend_view(float *x, float *y, float *z)
{
    const float *inv = &block[0], *view = &block[12];
    float w[3];
    int i;

    if (!bendSent) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        w[i] = inv[4 * i] * *x + inv[4 * i + 1] * *y + inv[4 * i + 2] * *z + inv[4 * i + 3];
    }
    mp6_world_bend_point(&w[0], &w[1], &w[2]);
    *x = view[0] * w[0] + view[1] * w[1] + view[2] * w[2] + view[3];
    *y = view[4] * w[0] + view[5] * w[1] + view[6] * w[2] + view[7];
    *z = view[8] * w[0] + view[9] * w[1] + view[10] * w[2] + view[11];
    return 1;
}

void mp6_world_bend_level(int model)
{
    if (model >= 0 && model < HU3D_MODEL_MAX) {
        levelF[model] = 1;
    }
}

void mp6_world_bend_model(int model, int begin)
{
    if (bendSent && levelF[model]) {
        /* Transparent parts are queued and drawn at the end of the layer: such models must be opaque. */
        GXSetWorldBend(begin ? NULL : block, begin ? 0 : blockNum);
    }
}

void mp6_world_bend_end(void)
{
    if (bendSent) {
        GXSetWorldBend(NULL, 0);
        bendSent = 0;
    }
}
