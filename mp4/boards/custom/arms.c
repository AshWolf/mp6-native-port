/* Arms out of the water, from the "arm" lines of a board's settings file (mod_board.h, MODBOARDARM).
 * They come by night only. A stage's arms= says how far they have come: at 0 those wound round a post
 * are still the ropes that the day model shows there; later they thicken, their ends lift and feel
 * about, and the others rise. Near the player whose turn it is, they lean that way. Nothing else: no
 * rule, no message.
 *
 * Pose() is porting/village/docks.py's pose() in the MP4 project, which models the ropes by day, and
 * the web viewer has it too (porting/board_overview/stages.js): keep the three in step. Everything is
 * worked out on the flat board; the world bend folds it with the rest.
 *
 * Console: "arms <0..1>" holds them at a point of the month, "arms off" lets go. */
#include "dolphin.h"
#include "game/board/main.h"
#include "game/board/player.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "arms.h"
#include "beam.h"
#include "mp6_console.h"
#include "mp6_world_bend.h"
#include "stages.h"

#define ARM_PI 3.14159265f
#define STEPS 52
#define LEAD 9        /* of them, from the deep to the surface */
#define COIL 29       /* and round the post */
#define SIDES 10
#define ROPE 6.5f     /* a rope's radius */
#define DOWN 5200.0f  /* adrift they come from this far below, out of the dark */
#define REACH 1000.0f /* how near a player must be */

typedef struct {
    HuVecF pos, up, side; /* up: the back; the suckers are on the other side */
    float r;
    float lit[3];         /* the lighthouse's beam on this ring, and where that comes from */
    HuVecF toLamp;
    float alpha, deep;
} RING;

extern BOOL shadowModelDrawF;

static const MODBOARDINFO *info;
static s16 mdl = -1;
static float grown, adrift, seconds, heldAt;
static BOOL heldF;
static HuVecF player;

static float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static float Smooth(float t)
{
    t = Clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static float Wrap(float a)
{
    while (a > ARM_PI) a -= 2.0f * ARM_PI;
    while (a < -ARM_PI) a += 2.0f * ARM_PI;
    return a;
}

static float Dot(const HuVecF *a, const HuVecF *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static void Cross(const HuVecF *a, const HuVecF *b, HuVecF *out)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static void Normalize(HuVecF *v)
{
    float l = sqrtf(Dot(v, v));

    if (l > 1e-4f) {
        v->x /= l;
        v->y /= l;
        v->z /= l;
    }
}

static void Go(HuVecF *to, const HuVecF *from, float az, float el, float len)
{
    to->x = from->x + sinf(az) * cosf(el) * len;
    to->y = from->y + sinf(el) * len;
    to->z = from->z + cosf(az) * cosf(el) * len;
}

/* The middle line and the radii. k: how far this one has come, 0 a rope. */
static void Pose(const MODBOARDARM *arm, float k, float phase, HuVecF *p, float *r)
{
    float rx = arm->root[0], water = arm->root[2], rz = -arm->root[1];
    float tx = arm->top[0], ty = arm->top[2], tz = -arm->top[1];
    float thick = ROPE + (arm->size - ROPE) * powf(k, 1.2f), t = seconds, deep = 140.0f + DOWN * adrift;
    float toX = player.x - tx, toZ = player.z - tz, notice, aim = atan2f(toX, toZ);
    int i, j;

    notice = grown * Clamp((REACH - hypotf(toX, toZ)) / (0.5f * REACH), 0.0f, 1.0f);
    if (arm->hold > 0.0f) { /* wound round a post, the end free */
        float rho = arm->hold + thick * 0.9f, low = water + 20.0f + thick, high = ty - 18.0f;
        float a0 = atan2f(rx - tx, rz - tz), az, step, alive = Smooth(k * 5.0f);
        int n = STEPS - LEAD - COIL;

        for (i = 0; i < COIL; i++) {
            float u = (float)i / (COIL - 1), a = a0 + 2.4f * 2.0f * ARM_PI * u + 0.25f * k * sinf(0.9f * t - 3.0f * u + phase);

            p[LEAD + i].x = tx + sinf(a) * rho;
            p[LEAD + i].y = low + (high - low) * u;
            p[LEAD + i].z = tz + cosf(a) * rho;
        }
        for (i = 0; i < LEAD; i++) {
            float u = (float)i / LEAD, a = (1.0f - u) * (1.0f - u), b = 2.0f * u * (1.0f - u), c = u * u;

            p[i].x = rx * (a + b) + p[LEAD].x * c;
            p[i].y = (water - deep) * a + (low + 14.0f) * b + p[LEAD].y * c;
            p[i].z = rz * (a + b) + p[LEAD].z * c;
        }
        step = (18.0f + arm->size * 13.0f * k) / (float)n;
        az = a0 + 2.4f * 2.0f * ARM_PI + 0.25f * k * sinf(0.9f * t - 3.0f + phase) + ARM_PI / 2.0f;
        aim = Wrap(aim - az) * notice;
        for (i = 0; i < n; i++) {
            float s = (float)(i + 1) / (float)n;
            float el = 1.5f * Smooth(s * 3.0f) - 3.3f * s * s * s + 0.35f * sinf(1.3f * t - 4.0f * s + phase) * s;

            Go(&p[LEAD + COIL + i], &p[LEAD + COIL + i - 1], az + (0.7f * sinf(0.7f * t - 2.0f * s + phase) + aim) * s,
                -1.1f + (el + 1.1f) * alive, step);
        }
    } else if (arm->hold == 0.0f) { /* stands in the water */
        float az = atan2f(tx - rx, tz - rz), tall = (ty - water) * 1.35f * k;
        int n = STEPS - LEAD;

        aim = Wrap(aim - az) * notice;
        for (i = 0; i <= LEAD; i++) {
            p[i].x = rx;
            p[i].y = water - deep * (1.0f - (float)i / LEAD);
            p[i].z = rz;
        }
        for (i = 1; i < n; i++) {
            float s = (float)i / (float)(n - 1);
            float el = 1.6f - 0.75f * s - 3.6f * s * s * s * s * s + 0.3f * sinf(0.8f * t - 3.0f * s + phase) * s;

            Go(&p[LEAD + i], &p[LEAD + i - 1], az + (0.6f * sinf(0.55f * t - 2.0f * s + phase) + aim) * s, el, tall / (float)n);
        }
    } else { /* lies over something */
        float down = Smooth(k * 1.6f), far = 1.15f * down;

        for (i = 0; i < STEPS; i++) {
            float s = (float)i / (STEPS - 1), u = far * s;
            float sway = 26.0f * s * s * sinf(0.8f * t - 3.0f * s + phase) * (1.4f - down);

            p[i].x = rx + (tx - rx) * u + sway;
            p[i].y = water - 60.0f + (ty - water + 60.0f) * u - arm->hold * 4.0f * u * (1.0f - u) * (u < 1.0f ? 1.0f : 0.4f) + sway * 0.5f;
            p[i].z = rz + (tz - rz) * u;
        }
        p[0].y -= deep;
    }
    for (j = 0; j < 2; j++) { /* no kinks where the pieces meet */
        HuVecF last = p[0];

        for (i = 1; i < STEPS - 1; i++) {
            HuVecF was = p[i];

            p[i].x = (last.x + was.x * 2.0f + p[i + 1].x) / 4.0f;
            p[i].y = (last.y + was.y * 2.0f + p[i + 1].y) / 4.0f;
            p[i].z = (last.z + was.z * 2.0f + p[i + 1].z) / 4.0f;
            last = was;
        }
    }
    for (i = 0; i < STEPS; i++) {
        float s = (float)i / (STEPS - 1);
        float w = thick * (1.0f - 0.9f * powf(s, 1.6f)) * (1.0f + 0.1f * k * sinf(2.2f * t - 14.0f * s + phase));

        r[i] = arm->hold > 0.0f ? ROPE + (w - ROPE) * Clamp(k * 3.0f, 0.0f, 1.0f) : w;
    }
}

static void Rings(const MODBOARDARM *arm, float k, float phase, RING *ring)
{
    static HuVecF p[STEPS];
    static float r[STEPS];
    HuVecF back, d;
    int i;

    Pose(arm, k, phase, p, r);
    back.x = arm->root[0] - arm->top[0]; /* the suckers face what it leans to */
    back.y = 0.0f;
    back.z = arm->top[1] - arm->root[1];
    for (i = 0; i < STEPS; i++) {
        const HuVecF *a = &p[i > 0 ? i - 1 : 0], *b = &p[i < STEPS - 1 ? i + 1 : i];
        float under = arm->root[2] - p[i].y, x;

        d.x = b->x - a->x;
        d.y = b->y - a->y;
        d.z = b->z - a->z;
        Normalize(&d);
        x = Dot(&back, &d);
        back.x -= d.x * x;
        back.y -= d.y * x;
        back.z -= d.z * x;
        Normalize(&back);
        ring[i].pos = p[i];
        ring[i].r = r[i];
        ring[i].up = back;
        Cross(&d, &back, &ring[i].side);
        /* Under water it goes dim; adrift there is no water, only the long way down. */
        x = under <= 0.0f ? 1.0f : 0.6f * Clamp(1.0f - under / 110.0f, 0.0f, 1.0f);
        ring[i].alpha = x + (Clamp((DOWN - under) / 1500.0f, 0.0f, 1.0f) - x) * adrift;
        ring[i].deep = under <= 0.0f ? 0.0f : Clamp(0.4f + under / 150.0f, 0.0f, 1.0f) * (1.0f - adrift) + Clamp((under - 150.0f) / 3200.0f, 0.0f, 1.0f) * adrift;
        BeamOn(&p[i], ring[i].lit, &ring[i].toLamp);
    }
}

static void Vertex(const RING *g, const HuVecF *n, const HuVecF *at, const float *base, float k)
{
    static const float water[2][3] = { { 8.0f, 26.0f, 48.0f }, { 14.0f, 7.0f, 34.0f } }, edge[3] = { 74.0f, 176.0f, 150.0f };
    float sun, wet, rim, spot = Clamp(Dot(n, &g->toLamp), 0.0f, 1.0f);
    HuVecF s;
    u8 c[3];
    int i;

    s.x = -info->sunDir[0];
    s.y = -info->sunDir[1];
    s.z = -info->sunDir[2];
    Normalize(&s);
    sun = Clamp(Dot(n, &s), 0.0f, 1.0f);
    s.y += 0.57f; /* halfway to the camera */
    s.z += 0.82f;
    Normalize(&s);
    wet = Clamp(Dot(n, &s), 0.0f, 1.0f);
    wet *= wet;
    wet *= wet;
    wet *= wet * wet * 70.0f * k;
    rim = 1.0f - Clamp(n->y * 0.64f + n->z * 0.77f, 0.0f, 1.0f); /* the glow of the deep along their outline, or they are lost against the piers */
    rim *= rim * rim * k;
    for (i = 0; i < 3; i++) {
        float v = base[i] * Clamp(0.55f + sun * (float)info->sun[1][i] / 255.0f + spot * g->lit[i], 0.0f, 1.15f) + wet + edge[i] * rim;

        v += (water[0][i] + (water[1][i] - water[0][i]) * adrift - v) * g->deep;
        c[i] = (u8)Clamp(v, 0.0f, 255.0f);
    }
    GXPosition3f32(at->x, at->y, at->z);
    GXColor4u8(c[0], c[1], c[2], (u8)(g->alpha * 255.0f));
}

static void Around(const RING *g, float a, float r, HuVecF *n, HuVecF *at)
{
    float c = cosf(a), s = sinf(a);

    n->x = g->up.x * c + g->side.x * s;
    n->y = g->up.y * c + g->side.y * s;
    n->z = g->up.z * c + g->side.z * s;
    at->x = g->pos.x + n->x * r;
    at->y = g->pos.y + n->y * r;
    at->z = g->pos.z + n->z * r;
}

static void ArmDraw(const RING *ring, float k)
{
    static const float hemp[3] = { 150.0f, 112.0f, 72.0f }, skin[3] = { 150.0f, 62.0f, 186.0f }, pale[3] = { 214.0f, 138.0f, 196.0f };
    static const float cup[3] = { 246.0f, 196.0f, 226.0f }, pit[3] = { 104.0f, 40.0f, 110.0f };
    float turned = Smooth(k * 4.0f);
    int i, j, e, c;

    for (i = 0; i < STEPS - 1; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (SIDES + 1) * 2);
        for (j = 0; j <= SIDES; j++) {
            float a = 2.0f * ARM_PI * (float)j / SIDES, belly = Smooth((-cosf(a) - 0.2f) * 1.6f);

            for (e = 0; e < 2; e++) {
                HuVecF n, at;
                float base[3], band = (i + e) % 4 < 2 ? 1.0f : 0.86f;

                Around(&ring[i + e], a, ring[i + e].r, &n, &at);
                for (c = 0; c < 3; c++) {
                    base[c] = (skin[c] + (pale[c] - skin[c]) * belly) * band;
                    base[c] = hemp[c] * ((i + j) % 2 ? 0.8f : 1.0f) + (base[c] - hemp[c] * ((i + j) % 2 ? 0.8f : 1.0f)) * turned;
                }
                Vertex(&ring[i + e], &n, &at, base, 0.3f + 0.7f * turned);
            }
        }
        GXEnd();
    }
    if (turned < 0.5f) {
        return;
    }
    for (i = LEAD; i < STEPS - 3; i++) { /* two rows of suckers */
        int row;

        if (ring[i].r < 5.0f || ring[i].alpha < 0.99f) {
            continue;
        }
        for (row = 0; row < 2; row++) {
            float a = ARM_PI + (row ? 0.42f : -0.42f), size = ring[i].r * 0.3f;
            HuVecF n, at, d, u, v, in;

            if ((i + row) % 2) {
                continue;
            }
            Around(&ring[i], a, ring[i].r + 1.5f, &n, &at);
            Cross(&ring[i].up, &ring[i].side, &d);
            Cross(&n, &d, &u);
            in = at;
            in.x += n.x * 0.5f;
            in.y += n.y * 0.5f;
            in.z += n.z * 0.5f;
            for (e = 0; e < 2; e++) { /* the pale cup, then its dark middle */
                const HuVecF *mid = e ? &in : &at;
                float q = e ? size * 0.5f : size;

                GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8 * 3);
                for (j = 0; j < 8; j++) {
                    int h;

                    Vertex(&ring[i], &n, mid, e ? pit : cup, 0.0f);
                    for (h = 0; h < 2; h++) {
                        float b = 2.0f * ARM_PI * (float)(j + h) / 8.0f;

                        v.x = mid->x + (d.x * cosf(b) + u.x * sinf(b)) * q;
                        v.y = mid->y + (d.y * cosf(b) + u.y * sinf(b)) * q;
                        v.z = mid->z + (d.z * cosf(b) + u.z * sinf(b)) * q;
                        Vertex(&ring[i], &n, &v, e ? pit : cup, 0.0f);
                    }
                }
                GXEnd();
            }
        }
    }
}

static void ArmsDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static RING ring[STEPS];
    int i;

    (void)modelP;
    if (shadowModelDrawF || grown < 0.0f) {
        return;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_GREATER, 2, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < info->armNum; i++) {
        const MODBOARDARM *arm = &info->arm[i];
        float k = (grown - arm->from) / (1.0f - arm->from);

        if (k > 0.02f || (k >= 0.0f && arm->hold > 0.0f)) {
            Rings(arm, k, (float)i * 1.7f, ring);
            ArmDraw(ring, arm->hold > 0.0f ? k : 1.0f);
        }
    }
}

static void ArmsExec(OMOBJ *obj)
{
    HuVecF to;

    (void)obj;
    grown = heldF ? heldAt : StagesArms(&adrift);
    if (heldF) {
        StagesArms(&adrift);
    }
    seconds += 1.0f / 60.0f;
    mbPlayerPosGet(GwSystem.turnPlayerNo, &to); /* their attention wanders over, rather than jumps */
    player.x += (to.x - player.x) * 0.02f;
    player.y += (to.y - player.y) * 0.02f;
    player.z += (to.z - player.z) * 0.02f;
}

static void ArmsCmd(int argc, const char *const *argv)
{
    heldF = argc > 1 && strcmp(argv[1], "off") != 0;
    if (heldF) {
        heldAt = Clamp((float)atof(argv[1]), 0.0f, 1.0f);
    }
}

void ArmsCreate(const MODBOARDINFO *boardInfo)
{
    info = boardInfo;
    heldF = FALSE;
    mdl = -1;
    grown = -1.0f;
    if (info->armNum == 0) {
        return;
    }
    player.x = player.y = player.z = 0.0f;
    mdl = Hu3DHookFuncCreate(ArmsDraw);
    Hu3DModelCameraSet(mdl, HU3D_CAM0);
    Hu3DModelLayerSet(mdl, 2);
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, ArmsExec);
    mp6_console_register("arms", "arms <0..1> | off -- hold the arms at a point of the month", ArmsCmd);
}
