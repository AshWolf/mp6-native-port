/* A lighthouse's beam: by night a shaft of light turns over the board from the lamp at place "beam",
 * and where it lands the snow, the houses and the players are really lit.
 *
 * A stage's beam= says how much it knows (stages.h). At 0 it is an ordinary lamp, going round. Above
 * that it slows down when it comes to the player whose turn it is and rests on them, longer and longer;
 * at 1 it never lets them go.
 *
 * The shaft is a straight line between two points of the board as it is drawn: folded land and floating
 * islands bend the way there, not the light. The light on the ground is a second lamp of the engine's
 * hung over the spot, as the shaft itself comes in too flat to light anything but the walls that face it.
 *
 * Console: "beam <x> <z>" (game coordinates) holds it on a point, "beam off" lets go.
 *
 * The web viewer draws the same (porting/board_overview/stages.js): keep the two in step. */
#include "dolphin.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include <math.h>
#include <stdlib.h>

#include "beam.h"
#include "happenings.h"
#include "mp6_console.h"
#include "mp6_world_bend.h"
#include "stages.h"

#define BEAM_PI 3.14159265f
#define TURN_TICKS 960.0f   /* once round at the speed it crosses the town: 16 seconds */
#define SEA_SPEED 3.0f      /* it hurries where there is nobody */
#define REST_TICKS 780.0f   /* how long it rests on a player just before beam=1 */
#define SECTORS 48
#define SEA_REACH 1500.0f   /* how far out it lands where there is no town */
#define POOL 330.0f         /* radius of the lit spot */
#define LAMP_UP 900.0f      /* the second lamp's height over it */
#define POOL_EDGE 0.9091f   /* cos(atan(POOL * 1.25 / LAMP_UP)): its cone */
#define CONE_SEGS 28
#define CONE_STEPS 10

extern BOOL shadowModelDrawF;

static s16 mdl = -1;
static int light = -1;
static HuVecF lamp;            /* on the flat board */
static float reach[SECTORS];   /* the farthest space each way */
static float angle, dist, height;
static float power, knows;
static int laps, rest, away;
static HuVecF lampAt, spotAt;  /* as drawn */
static HuVecF overAt, overWay; /* the second lamp, and the way up to it */
static float color[3];
static BOOL heldF;
static HuVecF held;
static HuVecF sceneAt; /* BeamPoint */
static float sceneK;

static float Wrap(float a)
{
    while (a > BEAM_PI) a -= 2.0f * BEAM_PI;
    while (a < -BEAM_PI) a += 2.0f * BEAM_PI;
    return a;
}

static float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static void Normalize(HuVecF *v)
{
    float l = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    if (l > 1e-4f) {
        v->x /= l;
        v->y /= l;
        v->z /= l;
    }
}

static float Dot(const HuVecF *a, const HuVecF *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* How far away the town ends in each direction. */
static void ReachSet(void)
{
    int num = mbMasuNumGet(), i, k;

    for (k = 0; k < SECTORS; k++) {
        reach[k] = 0.0f;
    }
    for (i = 1; i <= num; i++) {
        HuVecF p;
        float a, d;

        mbMasuPosGet((s16)i, &p);
        a = atan2f(p.x - lamp.x, p.z - lamp.z);
        d = hypotf(p.x - lamp.x, p.z - lamp.z);
        for (k = 0; k < SECTORS; k++) {
            if (fabsf(Wrap(a - 2.0f * BEAM_PI * (float)k / SECTORS)) < 0.2f && d > reach[k]) {
                reach[k] = d;
            }
        }
    }
}

static int Sector(void)
{
    return (int)floorf((angle < 0.0f ? angle + 2.0f * BEAM_PI : angle) * SECTORS / (2.0f * BEAM_PI) + 0.5f) % SECTORS;
}

/* Where it lands when it is only going round: each lap at another distance, so all of the town gets its turn. */
static float SweepDist(void)
{
    static const float part[3] = { 0.62f, 0.92f, 0.38f };
    int k = Sector();

    return reach[k] > 0.0f ? Clamp(reach[k] * part[laps % 3], 700.0f, 4000.0f) : SEA_REACH;
}

/* The ground's height there: the nearest space's will do. */
static float GroundGet(float x, float z)
{
    int num = mbMasuNumGet(), i;
    float best = 1e30f, y = 0.0f;

    for (i = 1; i <= num; i++) {
        HuVecF p;
        float d;

        mbMasuPosGet((s16)i, &p);
        d = (p.x - x) * (p.x - x) + (p.z - z) * (p.z - z);
        if (d < best) {
            best = d;
            y = p.y;
        }
    }
    return y;
}

static void Sweep(void)
{
    HuVecF player;
    float speed = 2.0f * BEAM_PI / TURN_TICKS * (1.0f - 0.4f * knows), bearing, off, far, near, want, y;

    mbPlayerPosGet(GwSystem.turnPlayerNo, &player);
    bearing = atan2f(player.x - lamp.x, player.z - lamp.z);
    far = hypotf(player.x - lamp.x, player.z - lamp.z);
    off = Wrap(bearing - angle);
    if (knows >= 0.99f) {
        rest = 2;
    } else if (rest == 0 && away == 0 && knows > 0.01f && fabsf(off) < 0.05f) {
        rest = (int)(REST_TICKS * knows);
        away = 300;
    }
    if (rest > 0) {
        rest--;
        angle += Clamp(off * 0.06f, -0.03f, 0.03f);
        near = Clamp(1.4f - fabsf(off) * 4.0f, 0.0f, 1.0f);
    } else {
        near = Clamp(1.0f - fabsf(off) / 0.45f, 0.0f, 1.0f) * Clamp(knows * 2.5f, 0.0f, 1.0f);
        if (away > 0) {
            away--;
        } else if (off > 0.0f) {
            speed *= 1.0f - 0.6f * near; /* it has noticed something */
        }
        angle += reach[Sector()] > 0.0f ? speed : speed * SEA_SPEED;
    }
    if (angle > BEAM_PI) {
        angle -= 2.0f * BEAM_PI;
        laps++;
    } else if (angle < -BEAM_PI) {
        angle += 2.0f * BEAM_PI;
    }
    want = SweepDist();
    want += (far - want) * near;
    dist += Clamp((want - dist) * 0.05f, -45.0f, 45.0f);
    y = GroundGet(lamp.x + sinf(angle) * dist, lamp.z + cosf(angle) * dist);
    y += (player.y - y) * near;
    height += (y - height) * 0.08f;
}

static void LightAim(void)
{
    HuVecF at, up, toLamp;
    float lit = StagesMapViewIs() ? 0.0f : power;

    lampAt = lamp;
    mp6_world_bend_point(&lampAt.x, &lampAt.y, &lampAt.z);
    spotAt.x = lamp.x + sinf(angle) * dist;
    spotAt.y = height;
    spotAt.z = lamp.z + cosf(angle) * dist;
    up = spotAt;
    up.y += 100.0f;
    mp6_world_bend_point(&spotAt.x, &spotAt.y, &spotAt.z);
    mp6_world_bend_point(&up.x, &up.y, &up.z);
    up.x -= spotAt.x;
    up.y -= spotAt.y;
    up.z -= spotAt.z;
    Normalize(&up);
    toLamp.x = lampAt.x - spotAt.x;
    toLamp.y = lampAt.y - spotAt.y;
    toLamp.z = lampAt.z - spotAt.z;
    Normalize(&toLamp);
    /* Over the spot, a little towards the lamp and the camera: the sides of things that we see get some too.
     * Folded land keeps its upright normals, hence the straight up in it. */
    up.x += 0.35f * toLamp.x;
    up.y += 0.35f * toLamp.y + 0.8f;
    up.z += 0.35f * toLamp.z + 0.45f;
    Normalize(&up);
    at.x = spotAt.x + up.x * LAMP_UP;
    at.y = spotAt.y + up.y * LAMP_UP;
    at.z = spotAt.z + up.z * LAMP_UP;
    overAt = at;
    overWay = up;
    if (sceneK > 0.0f) {
        spotAt.x += (sceneAt.x - spotAt.x) * sceneK;
        spotAt.y += (sceneAt.y - spotAt.y) * sceneK;
        spotAt.z += (sceneAt.z - spotAt.z) * sceneK;
    }
    /* From a warm lamp to something else's light. */
    color[0] = 255.0f + (150.0f - 255.0f) * knows;
    color[1] = 224.0f + (255.0f - 224.0f) * knows;
    color[2] = 158.0f + (206.0f - 158.0f) * knows;
    if (light < 0) {
        light = Hu3DGLightCreate(at.x, at.y, at.z, 0.0f, -1.0f, 0.0f, 0, 0, 0);
        if (light < 0) {
            return;
        }
        Hu3DGLightSpotSet(light, atan2f(POOL * 1.25f, LAMP_UP) * 180.0f / BEAM_PI, GX_SP_COS);
        Hu3DGLightStaticSet(light, TRUE);
    }
    Hu3DGLightPosAimSetV(light, &at, &spotAt);
    Hu3DGLightColorSet(light, (u8)(color[0] * lit), (u8)(color[1] * lit), (u8)(color[2] * lit), 255);
}

void BeamPoint(const HuVecF *at, float k)
{
    sceneAt = *at;
    sceneK = k;
}

void BeamOn(const HuVecF *at, float *rgb, HuVecF *toLamp)
{
    float in;
    HuVecF p = *at;

    rgb[0] = rgb[1] = rgb[2] = 0.0f;
    toLamp->x = toLamp->z = 0.0f;
    toLamp->y = 1.0f;
    if (light < 0 || power <= 0.01f || StagesMapViewIs()) {
        return;
    }
    mp6_world_bend_point(&p.x, &p.y, &p.z);
    toLamp->x = overAt.x - p.x;
    toLamp->y = overAt.y - p.y;
    toLamp->z = overAt.z - p.z;
    Normalize(toLamp);
    in = Clamp((Dot(toLamp, &overWay) - POOL_EDGE) / (1.0f - POOL_EDGE), 0.0f, 1.0f) * power;
    rgb[0] = in * color[0] / 255.0f;
    rgb[1] = in * color[1] / 255.0f;
    rgb[2] = in * color[2] / 255.0f;
}

static void BeamExec(OMOBJ *obj)
{
    (void)obj;
    power = StagesBeam(&knows);
    if (heldF) {
        power = 1.0f;
        angle = atan2f(held.x - lamp.x, held.z - lamp.z);
        dist = hypotf(held.x - lamp.x, held.z - lamp.z);
        height = GroundGet(held.x, held.z);
    } else if (power > 0.0f) {
        Sweep();
    } else {
        rest = away = 0;
    }
    LightAim();
    mp6_world_bend_level(mdl); /* both ends are bent already */
}

/* ---- Drawing ---- */

static void Vertex(const HuVecF *p, float k)
{
    k = Clamp(k, 0.0f, 1.0f);
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8((u8)(color[0] * k), (u8)(color[1] * k), (u8)(color[2] * k), 255);
}

/* One shell of the shaft, brightest where it is seen face on, so that its edges are soft. */
static void Shell(const HuVecF *u, const HuVecF *p, const HuVecF *q, float len, float r0, float r1, float k)
{
    const Vec *eye = &Hu3DCamera[0].pos;
    int i, j, e;

    for (j = 0; j < CONE_STEPS; j++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (CONE_SEGS + 1) * 2);
        for (i = 0; i <= CONE_SEGS; i++) {
            float a = 2.0f * BEAM_PI * (float)i / CONE_SEGS, c = cosf(a), s = sinf(a);
            HuVecF n = { p->x * c + q->x * s, p->y * c + q->y * s, p->z * c + q->z * s };

            for (e = 0; e < 2; e++) {
                float t = (float)(j + e) / CONE_STEPS, r, close;
                HuVecF v, w;

                t *= t; /* shorter steps by the lamp, where it fades fastest */
                r = r0 + (r1 - r0) * t;
                v.x = lampAt.x + u->x * len * t + n.x * r;
                v.y = lampAt.y + u->y * len * t + n.y * r;
                v.z = lampAt.z + u->z * len * t + n.z * r;
                w.x = eye->x - v.x;
                w.y = eye->y - v.y;
                w.z = eye->z - v.z;
                close = Clamp((sqrtf(Dot(&w, &w)) - 500.0f) / 900.0f, 0.0f, 1.0f); /* never a fog before the camera */
                Normalize(&w);
                r = Dot(&n, &w);
                Vertex(&v, k * close * r * r * (0.28f + 0.72f / (1.0f + 6.0f * t)));
            }
        }
        GXEnd();
    }
}

/* The lamp's glare, turned to the camera. */
static void Glare(const HuVecF *u)
{
    const HU3D_CAMERA *cam = &Hu3DCamera[0];
    HuVecF f, side, up, at, v;
    float facing, r, k;
    int i;

    f.x = cam->pos.x - lampAt.x;
    f.y = cam->pos.y - lampAt.y;
    f.z = cam->pos.z - lampAt.z;
    Normalize(&f);
    side.x = f.z;
    side.y = 0.0f;
    side.z = -f.x;
    Normalize(&side);
    up.x = f.y * side.z - f.z * side.y;
    up.y = f.z * side.x - f.x * side.z;
    up.z = f.x * side.y - f.y * side.x;
    facing = Clamp(Dot(&f, u), 0.0f, 1.0f);
    facing = facing * facing * facing * facing;
    r = 210.0f + 420.0f * facing;
    k = power * (0.5f + 0.4f * facing);
    at.x = lampAt.x + f.x * 135.0f;
    at.y = lampAt.y + f.y * 135.0f;
    at.z = lampAt.z + f.z * 135.0f;
    for (i = 0; i < 24; i++) {
        int e, ring;

        for (ring = 0; ring < 2; ring++) { /* a small bright middle in a wide faint one */
            float size = ring ? r : r * 0.4f, share = ring ? k * 0.5f : k * 0.5f;

            GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
            Vertex(&at, share);
            for (e = 0; e < 2; e++) {
                float a = 2.0f * BEAM_PI * (float)(i + e) / 24.0f, c = cosf(a) * size, s = sinf(a) * size;

                v.x = at.x + side.x * c + up.x * s;
                v.y = at.y + side.y * c + up.y * s;
                v.z = at.z + side.z * c + up.z * s;
                Vertex(&v, 0.0f);
            }
            GXEnd();
        }
    }
}

static void BeamDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    HuVecF u, p, q;
    float len;

    (void)modelP;
    if (shadowModelDrawF || power <= 0.01f || StagesMapViewIs()) {
        return;
    }
    u.x = spotAt.x - lampAt.x;
    u.y = spotAt.y - lampAt.y;
    u.z = spotAt.z - lampAt.z;
    len = sqrtf(Dot(&u, &u)) * 1.06f; /* into the ground */
    Normalize(&u);
    p.x = u.z;
    p.y = 0.0f;
    p.z = -u.x;
    Normalize(&p);
    q.x = u.y * p.z - u.z * p.y;
    q.y = u.z * p.x - u.x * p.z;
    q.z = u.x * p.y - u.y * p.x;

    mp6_world_bend_model(mdl, 1); /* here: hooks are drawn after their models' turn */
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    Shell(&u, &p, &q, len, 46.0f, POOL * 0.8f, 0.34f * power);
    Shell(&u, &p, &q, len, 24.0f, POOL * 0.42f, 0.3f * power);
    Glare(&u);
    mp6_world_bend_model(mdl, 0);
}

static void BeamCmd(int argc, const char *const *argv)
{
    heldF = argc > 2;
    if (heldF) {
        held.x = (float)atof(argv[1]);
        held.z = (float)atof(argv[2]);
    }
}

void BeamCreate(void)
{
    heldF = FALSE;
    sceneK = 0.0f;
    mdl = -1;
    light = -1; /* the last board's went with it */
    if (!HappeningPlace("beam", &lamp)) {
        return;
    }
    ReachSet();
    angle = -2.6f;
    dist = SweepDist();
    height = lamp.y - 400.0f;
    laps = rest = away = 0;
    mdl = Hu3DHookFuncCreate(BeamDraw);
    Hu3DModelCameraSet(mdl, HU3D_CAM0);
    Hu3DModelLayerSet(mdl, 4);
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, BeamExec);
    mp6_console_register("beam", "beam <x> <z> | off -- hold the lighthouse's beam on a point", BeamCmd);
}
