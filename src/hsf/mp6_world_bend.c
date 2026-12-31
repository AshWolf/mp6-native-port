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
#define GX_WORLD_BEND_OFF 0xFFFFFFFFu
#define DEFER_MAX 520 /* hsfdraw.c DRAW_OBJ_MAX and a little */
extern void GXSetWorldBend(const float *values, unsigned int count);
extern void GXSetWorldBendGrid(const unsigned int *cells, unsigned int count);
extern void GXSetWorldBendPlace(unsigned int place);

static MP6_WORLD_BEND bend;
static int bendOn;
static int bendSent;
static unsigned char levelF[HU3D_MODEL_MAX]; /* 1 level, 2 straight: neither is bent */
static float block[GX_WORLD_BEND_HEADER + 8 * MP6_BEND_ISLAND_MAX]; /* as last sent */
static int blockNum;
static int gridSent;
static unsigned int placeNow, placeOf[DEFER_MAX];
static float focus[3]; /* the board camera's target when it was last set */
static float lean[2];  /* a fixed bowl: how far the ground under the target leans, radians, east and north */
static float level[12]; /* the turn that levels it */

#define LEAN_GLIDE 0.07f /* a tick */
#define GLIDE_FAR 200.0f
#define LEAN_NORTH 0.5f  /* a slope that faces the camera only needs half of it taken out */

static void Bowl(float *p);
static void HomeGet(float *home);
static void Drift(const float *p, float *out);

static const float *Middle(void)
{
    static float mid[3];
    int i;

    if (!bend.fixed) {
        return focus;
    }
    for (i = 0; i < 3; i += 2) {
        mid[i] = bend.centre[i] + (focus[i] - bend.centre[i]) * bend.follow;
    }
    mid[1] = bend.centre[1];
    return mid;
}

/* The target as the islands carry it: a fixed bowl bends it from there. */
static void FocusDrift(float *p)
{
    float home[3];
    int i;

    HomeGet(home);
    for (i = 0; i < 3; i++) {
        p[i] = focus[i] + home[i] * bend.amount;
    }
}

static void LeanWanted(float *out)
{
    const float *middle = Middle();
    float p[3], ax, az, r, a;

    out[0] = out[1] = 0.0f;
    if (!bend.fixed || bend.radius <= 0.0f) {
        return;
    }
    FocusDrift(p);
    ax = p[0] - middle[0];
    az = middle[2] - p[2] > 0.0f ? middle[2] - p[2] : 0.0f;
    r = hypotf(ax, az);
    if (r > bend.flat) {
        a = (r - bend.flat) / bend.radius;
        a = a > bend.maxAngle ? bend.maxAngle : a;
        out[0] = ax / r * a;
        out[1] = az / r * a * LEAN_NORTH;
    }
}

/* The target stays where it is; the board turns about it. */
static void LevelGet(void)
{
    float *m = level, e = lean[0], n = lean[1], a = hypotf(e, n), p[3], x, z, co, si;
    int i;

    memset(m, 0, sizeof(level));
    m[0] = m[5] = m[10] = 1.0f;
    if (!bend.fixed) {
        return;
    }
    if (a > 1.0e-5f) {
        x = e / a;
        z = -n / a;
        co = cosf(a);
        si = sinf(a);
        m[0] = 1.0f + (co - 1.0f) * x * x;
        m[1] = si * x;
        m[2] = m[8] = (co - 1.0f) * x * z;
        m[4] = -si * x;
        m[5] = co;
        m[6] = -si * z;
        m[9] = si * z;
        m[10] = 1.0f + (co - 1.0f) * z * z;
    }
    FocusDrift(p);
    Bowl(p);
    for (i = 0; i < 3; i++) {
        m[4 * i + 3] = focus[i] - (m[4 * i] * p[0] + m[4 * i + 1] * p[1] + m[4 * i + 2] * p[2]);
    }
}

void mp6_world_bend_set(const MP6_WORLD_BEND *b)
{
    int wasOn = bendOn;

    bendOn = b != NULL && (b->radius > 0.0f || b->amount > 0.0f || b->pageAngle != 0.0f || b->turn != 0.0f || b->shift[0] != 0.0f);
    if (bendOn) {
        static float last[3];
        float want[2];
        int glide = wasOn && bend.fixed && b->fixed && hypotf(focus[0] - last[0], focus[2] - last[2]) < GLIDE_FAR; /* not over a cut */
        int i;

        bend = *b;
        memcpy(last, focus, sizeof(last));
        LeanWanted(want);
        for (i = 0; i < 2; i++) {
            lean[i] += (want[i] - lean[i]) * (glide ? LEAN_GLIDE : 1.0f);
        }
        LevelGet();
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

/* The grid, as the shader reads it: a mix of the four cells around. */
static void GridDrift(const float *p, float *out)
{
    float u = (p[0] - bend.gridX) / bend.gridCell - 0.5f, v = (p[2] - bend.gridZ) / bend.gridCell - 0.5f;
    int c, r, i, j, k;

    u = u < 0.0f ? 0.0f : u > bend.gridW - 1.001f ? bend.gridW - 1.001f : u;
    v = v < 0.0f ? 0.0f : v > bend.gridH - 1.001f ? bend.gridH - 1.001f : v;
    c = (int)u;
    r = (int)v;
    u -= c;
    v -= r;
    out[0] = out[1] = out[2] = 0.0f;
    for (i = 0; i < 4; i++) {
        unsigned int w = bend.grid[c + (i & 1) + (r + (i >> 1)) * bend.gridW];
        float much = (i & 1 ? u : 1.0f - u) * (i >> 1 ? v : 1.0f - v);
        float part[3];

        part[1] = (w >> 15 & 255) / 255.0f;
        part[2] = (w >> 23 & 255) / 255.0f;
        part[0] = 1.0f - part[1] - part[2];
        for (j = 0; j < 3; j++) {
            float a[3];

            Carry(&bend.island[w >> (5 * j) & 31], p, a);
            for (k = 0; k < 3; k++) {
                out[k] += a[k] * part[j] * much;
            }
        }
    }
}

static void Drift(const float *p, float *out)
{
    float d0 = 1e30f, d1 = 1e30f, u, t, a[3], b[3];
    int i0 = 0, i1 = 0, i;

    if (bend.grid != NULL) {
        GridDrift(p, out);
        return;
    }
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

static void Bowl(float *p)
{
    const float *middle = Middle();

    if (bend.radius > 0.0f) {
        float ax = p[0] - middle[0];
        float az = middle[2] - p[2] > 0.0f ? middle[2] - p[2] : 0.0f;
        float r = hypotf(ax, az);

        if (r > bend.flat) {
            float a = (r - bend.flat) / bend.radius;
            float high = p[1] - middle[1];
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
            p[0] = middle[0] + ax / r * reach;
            p[1] = middle[1] + bend.radius - arm * cosf(a) + on * sinf(a);
            p[2] -= az / r * (reach - r);
        }
    }
}

static void Level(float *p)
{
    float x = p[0], y = p[1], z = p[2];
    int i;

    for (i = 0; i < 3; i++) {
        p[i] = level[4 * i] * x + level[4 * i + 1] * y + level[4 * i + 2] * z + level[4 * i + 3];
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
        if (bend.fixed) { /* the turn brings the target's island back */
            home[0] = home[1] = home[2] = 0.0f;
        }
        Drift(p, d);
        for (i = 0; i < 3; i++) {
            p[i] += (d[i] - home[i] - p[i]) * bend.amount;
        }
    }
    Bowl(p);
    Level(p);
    Page(p);
    *x = p[0];
    *y = p[1];
    *z = p[2];
    return 1;
}

static void (*placeFunc)(void);
static int placed; /* for this picture */

void mp6_world_bend_place(void (*func)(void))
{
    placeFunc = func;
}

static void CameraSend(int camera, float (*view)[4])
{
    static float sent[2];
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
    if (hypotf(focus[0] - sent[0], focus[2] - sent[1]) > GLIDE_FAR) {
        LeanWanted(lean); /* a cut: the first picture is already right */
    }
    sent[0] = focus[0];
    sent[1] = focus[2];
    LevelGet();
    memset(block, 0, sizeof(block));
    PSMTXInverse(view, inv);
    memcpy(&v[0], inv, sizeof(Mtx));
    memcpy(&v[12], view, sizeof(Mtx));
    memcpy(&v[24], Middle(), sizeof(focus));
    v[27] = bend.radius;
    v[28] = bend.flat;
    v[29] = bend.islandNum > 0 ? bend.amount : 0.0f;
    v[30] = bend.gap > 1.0f ? bend.gap : 1.0f;
    v[31] = (float)bend.islandNum;
    if (!bend.fixed) {
        HomeGet(&v[32]);
    }
    v[35] = bend.maxAngle;
    v[36] = bend.pageX;
    v[37] = bend.pageAngle;
    v[38] = bend.pageRadius;
    v[39] = bend.pageGround;
    v[40] = bend.turn;
    memcpy(&v[41], bend.shift, sizeof(bend.shift));
    memcpy(&v[44], level, sizeof(level));
    n = v[29] > 0.0f ? bend.islandNum : 0;
    if (n > 0 && bend.grid != NULL) {
        if (!gridSent) {
            GXSetWorldBendGrid(bend.grid, (unsigned int)(bend.gridW * bend.gridH));
            gridSent = 1;
        }
        v[57] = bend.gridX;
        v[58] = bend.gridZ;
        v[59] = bend.gridCell;
        v[60] = (float)bend.gridW;
        v[61] = (float)bend.gridH;
    }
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
    placeNow = 0;
    bendSent = 1;
}

int mp6_world_bend_view(float *x, float *y, float *z)
{
    const float *inv = &block[0], *view = &block[12];
    float w[3];
    int i;

    if (!bendSent || placeNow == GX_WORLD_BEND_OFF) {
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
        levelF[model] |= 1;
    }
}

void mp6_world_bend_straight(int model, int on)
{
    if (model >= 0 && model < HU3D_MODEL_MAX) {
        levelF[model] = on ? levelF[model] | 2 : 0;
    }
}

/* What is drawn next: 0 = each vertex goes with the ground it stands on, else all of it is one piece (GXAurora.h). */
static void PlaceSet(unsigned int place)
{
    if (bendSent && place != placeNow) {
        placeNow = place;
        GXSetWorldBendPlace(place);
    }
}

static unsigned int PlaceOf(float x, float z)
{
    if (bend.amount <= 0.0f || bend.islandNum == 0 || fabsf(x) > 32000.0f || fabsf(z) > 32000.0f) {
        return 0;
    }
    return (unsigned int)(int)(x + 32768.5f) << 16 | (unsigned int)(int)(z + 32768.5f);
}

int mp6_world_bend_drawing(void)
{
    return bendSent && placeNow != GX_WORLD_BEND_OFF;
}

void mp6_world_bend_hold(int on)
{
    static unsigned int was;

    if (on && placeNow != GX_WORLD_BEND_OFF) {
        was = placeNow;
        PlaceSet(GX_WORLD_BEND_OFF);
    } else if (!on && placeNow == GX_WORLD_BEND_OFF) {
        PlaceSet(was);
    }
}

void mp6_world_bend_piece(float x, float z)
{
    if (placeNow != GX_WORLD_BEND_OFF) {
        PlaceSet(PlaceOf(x, z));
    }
}

void mp6_world_bend_model(int model, int begin)
{
    const HU3D_MODEL *m = &Hu3DData[model];
    unsigned int place = 0;

    if (begin && levelF[model]) {
        place = GX_WORLD_BEND_OFF;
    } else if (begin && !(m->attr & HU3D_ATTR_HOOKFUNC) && (m->pos.x != 0.0f || m->pos.z != 0.0f)) {
        place = PlaceOf(m->pos.x, m->pos.z);
    }
    PlaceSet(place);
}

void mp6_world_bend_defer(int slot)
{
    if (slot >= 0 && slot < DEFER_MAX) {
        placeOf[slot] = placeNow;
    }
}

void mp6_world_bend_deferred(int slot, int begin)
{
    PlaceSet(begin && slot >= 0 && slot < DEFER_MAX ? placeOf[slot] : 0);
}

void mp6_world_bend_camera(int camera, float (*view)[4])
{
    CameraSend(camera, view);
    if (camera == 0 && placeFunc != NULL && !placed) {
        placed = 1;
        placeFunc();
    }
}

void mp6_world_bend_end(void)
{
    placed = gridSent = 0;
    placeNow = 0;
    if (bendSent) {
        GXSetWorldBend(NULL, 0);
        bendSent = 0;
    }
}
