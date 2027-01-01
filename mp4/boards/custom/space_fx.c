/* Effect animations for the space board: see space_fx.h. */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capevent.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "mp6_events.h"
#include "msm_se.h"
#include "string.h"
#include <math.h>
#include <stdlib.h>

#include "space_fx.h"

extern void mbev_CapEffGlowAnimSet(OMOBJ *obj, int dataNum);
extern void mbPlayerColSnapPlayerSet(int playerNo, BOOL snapF);
extern BOOL mbExitCheck(void);

/* MP6 disc files (archive << 16 | file) */
#define DATA_TORNADO 0x0C003F      /* capsule.bin: Tweester */
#define DATA_TORNADO_MOT_A 0x0C0040
#define DATA_TORNADO_MOT_B 0x0C0041
#define DATA_TORNADO_WHIRL 0x0C0042 /* the wind round its foot */
#define DATA_MUSHROOM 0x0C0044
#define DATA_BLOCK 0x050020        /* board.bin: the ? block */
#define DATA_ICE 0x550002          /* m626.bin: a lump of ice */
#define DATA_BOLT 0x710009         /* m654.bin: a lightning strike, 1210 tall */
#define DATA_CHOMP 0xDD0020        /* w04.bin: board 4's Chain Chomp */
#define DATA_CHOMP_MOT_A 0xDD0021
#define DATA_CHOMP_MOT_B 0xDD0022
#define DATA_LAKITU 0x600039       /* m637.bin: Lakitu with his fishing rod (it has no animation) */
#define DATA_TEX_BALL 0x0C002A     /* capsule.bin: a round ball, and a soft puff */
#define DATA_TEX_PUFF 0x0C0031
#define DATA_MOT_SHOCK 0x93001E    /* player: electric shock */
#define DATA_MOT_TUMBLE 0x930022   /* player: carried off by a tornado */

#define MOT_LOOP ((1 << 30) | (1 << 0))
#define PI_F 3.14159265f

/* ---- Random numbers of its own: the board's must not change because of a picture ---- */

static u32 fxSeed = 0x2545F491;

static float FxRand(void)
{
    fxSeed ^= fxSeed << 13;
    fxSeed ^= fxSeed >> 17;
    fxSeed ^= fxSeed << 5;
    return (float)(fxSeed & 0xFFFF) / 65536.0f;
}

static float FxRange(float a, float b)
{
    return a + (b - a) * FxRand();
}

static float Ease(float w)
{
    return w * w * (3.0f - 2.0f * w);
}

/* ---- Particles: glow objects of three kinds (light, hailstones, dust) ---- */

enum { LAYER_LIGHT, LAYER_BALL, LAYER_DUST, LAYER_NUM };
enum { EMIT_NONE, EMIT_SAND, EMIT_HAIL, EMIT_CRYSTAL, EMIT_TRAIL, EMIT_DUST, EMIT_BEAM };
#define EMIT_MAX 4
#define LAYER_IDLE 30 /* ticks with nothing left before a layer is freed (MP6 has 8 slots in all) */

typedef struct {
    int kind;
    int player; /* follow this one, or -1 */
    HuVecF pos;
    HuVecF dir;
    float radius;
    int tick;
} EMITTER;

static EMITTER emitter[EMIT_MAX];
static OMOBJ *layerObj[LAYER_NUM];
static int layerIdle[LAYER_NUM];
static s16 tornadoMdl = -1;
static HuVecF tornadoPos; /* its foot */
#define TORNADO_HIGH 144.0f /* the model is 207 tall; at scale 7 its foot stands just above the stars, 900 down */
#define TORNADO_RIM 130.0f  /* how far its rim stands above the deck */
static float tornadoScale;
static s16 whirlMdl = -1;

#define ICE_MAX 24
typedef struct {
    s16 mdl;
    HuVecF pos;
    float fall, turn, tilt;
} ICE;
static ICE ice[ICE_MAX]; /* hailstones; they come round again when they land */
static int iceNum;
static int tornadoSe = -1;
static float viewZoom;
static void TornadoFill(s16 mdl);
static HuVecF viewRot, viewOfs;

static OMOBJ *LayerGet(int layer)
{
    if (layerObj[layer] == NULL) {
        layerObj[layer] = mbev_CapEffGlowCreate();
        if (layer != LAYER_LIGHT) { /* seen against anything, not only added to it */
            mbev_CapEffGlowAnimSet(layerObj[layer], layer == LAYER_BALL ? DATA_TEX_BALL : DATA_TEX_PUFF);
            mbev_CapEffGlowPatSet(layerObj[layer], 0);
        }
    }
    layerIdle[layer] = 0;
    return layerObj[layer];
}

static void Puff(int layer, float x, float y, float z, float vx, float vy, float vz, int time, float scale,
    float gravity, u8 r, u8 g, u8 b, u8 a)
{
    HuVecF pos, vel;
    GXColor color;

    if (layerObj[layer] == NULL) {
        return;
    }
    pos.x = x;
    pos.y = y;
    pos.z = z;
    vel.x = vx;
    vel.y = vy;
    vel.z = vz;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    mbev_CapEffGlowAdd(layerObj[layer], &pos, &vel, time, scale, FxRange(-3.0f, 3.0f), gravity, &color);
}

/* A stone's next fall: somewhere over the emitter's circle. */
static void IceDrop(ICE *s, const HuVecF *c, float radius, float height)
{
    float a = FxRange(0.0f, 2.0f * PI_F), r = radius * sqrtf(FxRand());

    s->pos.x = c->x + r * cosf(a);
    s->pos.y = c->y + height;
    s->pos.z = c->z + r * sinf(a);
    s->turn = FxRange(0.0f, 360.0f);
    s->tilt = FxRange(-35.0f, 35.0f);
}

static void IceTick(const EMITTER *e, const HuVecF *c)
{
    BOOL crystalF = e->kind == EMIT_CRYSTAL;
    int i, k;

    for (i = 0; i < iceNum; i++) {
        ICE *s = &ice[i];

        s->pos.y -= s->fall;
        s->turn = fmodf(s->turn + (crystalF ? 5.0f : 17.0f), 360.0f);
        if (s->pos.y < c->y) { /* breaks up */
            for (k = 0; k < 5; k++) {
                float a = FxRange(0.0f, 2.0f * PI_F), v = FxRange(3.0f, 9.0f), size = e->radius > 600.0f ? 2.4f : 1.0f;

                Puff(crystalF ? LAYER_LIGHT : LAYER_BALL, s->pos.x, c->y + 12.0f, s->pos.z, v * cosf(a),
                    FxRange(5.0f, 11.0f), v * sinf(a), 16, size * FxRange(14.0f, 28.0f), 0.9f, 190, 225, 255, 240);
            }
            IceDrop(s, c, e->radius, FxRange(700.0f, 1000.0f));
        }
        mbObjPosSetV(s->mdl, &s->pos);
        mbObjRotSet(s->mdl, s->tilt, s->turn, s->tilt * 0.5f);
    }
}

static void EmitTick(EMITTER *e)
{
    HuVecF c = e->pos;
    int i;

    if (e->player >= 0) {
        mbPlayerPosGet(e->player, &c);
    }
    switch (e->kind) {
    case EMIT_SAND: { /* streaming past along dir */
        int n = 6 + (int)(e->radius / 90.0f);

        for (i = 0; i < n; i++) {
            float across = FxRange(-e->radius, e->radius), along = FxRange(-1.3f, 0.6f) * e->radius;
            float v = FxRange(26.0f, 44.0f);
            u8 shade = (u8)FxRange(0.0f, 40.0f);

            Puff(LAYER_DUST, c.x + e->dir.x * along - e->dir.z * across,
                c.y + FxRange(10.0f, 330.0f), c.z + e->dir.z * along + e->dir.x * across,
                e->dir.x * v, FxRange(-1.0f, 3.0f), e->dir.z * v, 22, FxRange(70.0f, 210.0f), 0.0f,
                (u8)(200 + shade), (u8)(150 + shade), (u8)(80 + shade), (u8)FxRange(70.0f, 150.0f));
        }
        break;
    }
    case EMIT_HAIL:
    case EMIT_CRYSTAL: {
        BOOL crystalF = e->kind == EMIT_CRYSTAL;
        int n = crystalF ? 3 : 2 + (int)(e->radius / 240.0f); /* small stuff between the stones */
        float big = e->radius > 600.0f ? 1.8f : 0.7f; /* the whole-planet view is further back */

        IceTick(e, &c);

        for (i = 0; i < n; i++) {
            float a = FxRange(0.0f, 2.0f * PI_F), r = e->radius * sqrtf(FxRand());
            float x = c.x + r * cosf(a), z = c.z + r * sinf(a);

            if (crystalF) {
                BOOL pinkF = FxRand() < 0.35f;

                Puff(LAYER_LIGHT, x, c.y + 560.0f, z, 0.0f, -11.0f, 0.0f, 48, FxRange(30.0f, 60.0f), 0.0f,
                    pinkF ? 255 : 110, pinkF ? 150 : 240, 255, 255);
            } else {
                Puff(LAYER_BALL, x + 120.0f, c.y + 800.0f, z, -6.0f, -38.0f, 0.0f, 21, big * FxRange(26.0f, 46.0f),
                    0.0f, 225, 240, 255, 255);
                if (e->tick > 20 && (i & 1)) { /* bouncing off the ground */
                    Puff(LAYER_BALL, x, c.y + 10.0f, z, FxRange(-5.0f, 5.0f), FxRange(6.0f, 11.0f),
                        FxRange(-5.0f, 5.0f), 14, big * FxRange(16.0f, 28.0f), 1.0f, 225, 240, 255, 230);
                }
            }
        }
        break;
    }
    case EMIT_TRAIL: { /* the road's colours, left behind a boosting player */
        static const u8 hue[6][3] = { { 255, 70, 60 }, { 255, 170, 40 }, { 255, 240, 70 }, { 80, 255, 110 },
            { 80, 170, 255 }, { 200, 100, 255 } };

        for (i = 0; i < 6; i++) {
            const u8 *h = hue[(e->tick + i) % 6];

            Puff(LAYER_LIGHT, c.x + FxRange(-35.0f, 35.0f), c.y + FxRange(15.0f, 130.0f),
                c.z + FxRange(-35.0f, 35.0f), 0.0f, FxRange(0.0f, 2.0f), 0.0f, 22, FxRange(50.0f, 95.0f), 0.0f,
                h[0], h[1], h[2], 220);
        }
        break;
    }
    case EMIT_DUST: /* carried round the rim of a tornado */
        for (i = 0; i < 9; i++) {
            float a = FxRange(0.0f, 2.0f * PI_F), r = e->radius * FxRange(0.85f, 1.05f), v = r * 0.07f;

            Puff(LAYER_DUST, c.x + r * cosf(a), c.y + FxRange(-120.0f, 60.0f), c.z + r * sinf(a), v * sinf(a),
                FxRange(1.0f, 5.0f), -v * cosf(a), 16, FxRange(70.0f, 150.0f), 0.0f, 215, 205, 195,
                (u8)FxRange(60.0f, 120.0f));
        }
        break;
    case EMIT_BEAM: /* the shuttle's light, down on to the player */
        for (i = 0; i < 5; i++) {
            float a = FxRange(0.0f, 2.0f * PI_F), r = e->radius * FxRand();

            Puff(LAYER_LIGHT, c.x + r * cosf(a), c.y + FxRange(0.0f, 40.0f), c.z + r * sinf(a), 0.0f,
                FxRange(8.0f, 14.0f), 0.0f, 24, FxRange(35.0f, 70.0f), 0.0f, 120, 255, 220, 200);
        }
        break;
    }
    e->tick++;
}

/* ---- The planets' own weather ----
 * Tornadoes wander over the green planet, lightning plays over the gas giant, sand rolls over the desert
 * planet and ice falls on the ice planet. Everything comes and goes at random and never stops for good. It
 * shares the dust and ball layers with the effects and loads its models once. */

#define AMB_TORNADO 3
#define AMB_BOLT 3
#define AMB_ICE 7
#define AMB_CLOUD 4
enum { AMB_S, AMB_R, AMB_A, AMB_M, AMB_NUM };
typedef struct {
    s16 mdl;
    int tick, life, rest;
    float lat, lon, dLat, dLon, size; /* on the planet: from its top, and round it; radians */
} AMBTHING;
static BOOL ambF;
static HuVecF ambC[AMB_NUM];
static float ambR[AMB_NUM], ambFace[AMB_NUM]; /* ambFace: the side the camera sees, from the south */
static AMBTHING ambTornado[AMB_TORNADO], ambBolt[AMB_BOLT], ambCloud[AMB_CLOUD];
static ICE ambIce[AMB_ICE];
static int ambGust, ambGustLong, ambGustRest;
static float ambGustDir;

static void AmbSpot(int area, float lat, float lon, float up, HuVecF *out)
{
    float r = ambR[area] + up;

    out->x = ambC[area].x + r * sinf(lat) * cosf(lon);
    out->y = ambC[area].y + r * cosf(lat);
    out->z = ambC[area].z + r * sinf(lat) * sinf(lon);
}

/* A place on the side of the planet the players see. */
static void AmbSpotPick(int area, float latMax, float *lat, float *lon)
{
    *lat = latMax * sqrtf(FxRand());
    *lon = ambFace[area] + FxRange(-1.5f, 1.5f);
}

static void AmbIceDrop(ICE *s)
{
    float lat, lon;

    AmbSpotPick(AMB_M, 0.95f, &lat, &lon);
    AmbSpot(AMB_M, lat, lon, 0.0f, &s->pos);
    s->tilt = s->pos.y; /* where it lands */
    s->pos.y += FxRange(500.0f, 1100.0f);
    s->fall = FxRange(13.0f, 20.0f);
    s->turn = FxRange(0.0f, 360.0f);
}

static void AmbTornadoTick(AMBTHING *t)
{
    HuVecF pos;
    float k;

    if (t->rest > 0) {
        if (--t->rest == 0) {
            t->tick = 0;
            t->life = (int)FxRange(420.0f, 1000.0f);
            t->size = FxRange(1.3f, 2.3f);
            AmbSpotPick(AMB_S, 0.55f, &t->lat, &t->lon);
            t->lat += 0.45f; /* clear of the house on top */
            t->lon = ambFace[AMB_S] + ((int)(t - ambTornado) - 1) * 1.0f + FxRange(-0.3f, 0.3f); /* each its own ground */
            t->dLat = FxRange(-0.0006f, 0.0006f);
            t->dLon = FxRange(0.0008f, 0.0020f) * (FxRand() < 0.5f ? -1.0f : 1.0f);
            mbObjDispSet(t->mdl, TRUE);
        } else {
            return;
        }
    }
    t->tick++;
    t->lat += t->dLat;
    t->lon += t->dLon;
    k = t->tick < 50 ? t->tick / 50.0f : t->life - t->tick < 50 ? (t->life - t->tick) / 50.0f : 1.0f;
    k = k < 0.02f ? 0.02f : Ease(k);
    AmbSpot(AMB_S, t->lat, t->lon, -20.0f, &pos);
    mbObjPosSetV(t->mdl, &pos);
    mbObjScaleSet(t->mdl, t->size * (0.4f + 0.6f * k), t->size * k, t->size * (0.4f + 0.6f * k));
    if (t->tick % 3 == 0) {
        float a = FxRange(0.0f, 2.0f * PI_F), r = 45.0f * t->size;

        Puff(LAYER_DUST, pos.x + r * cosf(a), pos.y + 14.0f, pos.z + r * sinf(a), 3.0f * sinf(a), FxRange(1.0f, 3.0f),
            -3.0f * cosf(a), 24, FxRange(45.0f, 85.0f), 0.0f, 205, 215, 180, (u8)(100.0f * k));
    }
    if (t->tick >= t->life) {
        mbObjDispSet(t->mdl, FALSE);
        t->rest = (int)FxRange(60.0f, 360.0f);
    }
}

/* A storm cloud drifts over the gas giant; the bolts come down out of the clouds. */
static void AmbCloudTick(AMBTHING *t)
{
    HuVecF pos;

    if (t->tick-- <= 0) {
        t->tick = (int)FxRange(500.0f, 1100.0f);
        AmbSpotPick(AMB_R, 0.85f, &t->lat, &t->lon);
        t->dLon = FxRange(-0.0006f, 0.0006f);
    }
    t->lon += t->dLon;
    if (t->tick % 5 != 0) {
        return;
    }
    AmbSpot(AMB_R, t->lat, t->lon, 620.0f, &pos);
    Puff(LAYER_DUST, pos.x + FxRange(-280.0f, 280.0f), pos.y + FxRange(-35.0f, 35.0f), pos.z + FxRange(-150.0f, 150.0f),
        FxRange(-0.4f, 0.4f), 0.0f, 0.0f, 90, FxRange(280.0f, 460.0f), 0.0f, 58, 48, 92, 165);
}

static void AmbBoltTick(AMBTHING *t)
{
    HuVecF pos;
    int i;

    if (t->tick > 0) {
        if (--t->tick == 0) {
            mbObjDispSet(t->mdl, FALSE);
        }
        return;
    }
    if (--t->rest > 0) {
        return;
    }
    {
        const AMBTHING *c = &ambCloud[(int)(FxRand() * AMB_CLOUD) % AMB_CLOUD];

        AmbSpot(AMB_R, c->lat + FxRange(-0.08f, 0.08f), c->lon + FxRange(-0.10f, 0.10f), -10.0f, &pos);
    }
    mbObjPosSetV(t->mdl, &pos);
    mbObjScaleSet(t->mdl, 1.3f, 0.62f, 1.3f);
    mbObjMotionTimeSet(t->mdl, 0.0f);
    mbObjMotionSpeedSet(t->mdl, 2.0f);
    mbObjDispSet(t->mdl, TRUE);
    Puff(LAYER_DUST, pos.x, pos.y + 640.0f, pos.z, 0.0f, 0.0f, 0.0f, 12, 900.0f, 0.0f, 235, 235, 255, 170);
    for (i = 0; i < 9; i++) { /* the bolt's top is cut off flat: the cloud it comes out of hides that */
        Puff(LAYER_DUST, pos.x + FxRange(-170.0f, 170.0f), pos.y + FxRange(690.0f, 790.0f), pos.z + FxRange(20.0f, 110.0f),
            0.0f, 0.0f, 0.0f, 70, FxRange(260.0f, 380.0f), 0.0f, 58, 48, 92, 230);
    }
    t->tick = 34;
    t->rest = FxRand() < 0.45f ? (int)FxRange(8.0f, 30.0f) : (int)FxRange(120.0f, 420.0f); /* often two or three together */
}

/* Gusts: a front of sand that rolls over the ball, then a lull. */
static void AmbSandTick(void)
{
    int i;

    if (ambGustRest > 0) {
        if (--ambGustRest == 0) {
            ambGust = ambGustLong = (int)FxRange(240.0f, 380.0f);
            ambGustDir = FxRange(0.0f, 2.0f * PI_F);
        }
        return;
    }
    if (--ambGust <= 0) {
        ambGustRest = (int)FxRange(50.0f, 200.0f);
        return;
    }
    for (i = 0; i < 4; i++) {
        HuVecF pos;
        float a, b, up, nx, ny, nz, dx = cosf(ambGustDir), dz = sinf(ambGustDir), v = FxRange(7.0f, 13.0f), d;
        u8 shade = (u8)FxRange(0.0f, 40.0f);

        /* the front is a line across the wind that goes over the ball from one side to the other */
        a = 1.4f - 2.8f * ambGust / ambGustLong - 0.45f * FxRand() * FxRand();
        b = FxRange(-1.35f, 1.35f);
        nx = dx * sinf(a) - dz * sinf(b) * cosf(a);
        ny = cosf(a) * cosf(b);
        nz = dz * sinf(a) + dx * sinf(b) * cosf(a);
        up = ambR[AMB_A] + FxRange(8.0f, 60.0f);
        pos.x = ambC[AMB_A].x + up * nx;
        pos.y = ambC[AMB_A].y + up * ny;
        pos.z = ambC[AMB_A].z + up * nz;
        d = dx * nx + dz * nz; /* along the ground: the wind less the part that points into or out of it */
        Puff(LAYER_DUST, pos.x, pos.y, pos.z, v * (dx - d * nx), v * (-d * ny), v * (dz - d * nz), 42,
            FxRange(120.0f, 260.0f), 0.0f, (u8)(214 + shade), (u8)(176 + shade), (u8)(112 + shade), (u8)FxRange(110.0f, 180.0f));
    }
}

static void AmbIceTick(int tick)
{
    int i, k;

    for (i = 0; i < AMB_ICE; i++) {
        ICE *s = &ambIce[i];

        s->pos.y -= s->fall;
        s->turn = fmodf(s->turn + 6.0f, 360.0f);
        if (s->pos.y < s->tilt) {
            for (k = 0; k < 4; k++) {
                float a = FxRange(0.0f, 2.0f * PI_F), v = FxRange(3.0f, 8.0f);

                Puff(LAYER_BALL, s->pos.x, s->tilt + 10.0f, s->pos.z, v * cosf(a), FxRange(5.0f, 10.0f), v * sinf(a), 20,
                    FxRange(16.0f, 32.0f), 0.8f, 200, 232, 255, 240);
            }
            AmbIceDrop(s);
        }
        mbObjPosSetV(s->mdl, &s->pos);
        mbObjRotSet(s->mdl, 20.0f, s->turn, 12.0f);
    }
    if (tick & 1) { /* snow between the lumps */
        HuVecF pos;
        float lat, lon;

        AmbSpotPick(AMB_M, 1.1f, &lat, &lon);
        AmbSpot(AMB_M, lat, lon, 420.0f, &pos);
        Puff(LAYER_BALL, pos.x + 60.0f, pos.y, pos.z, -1.0f, -6.0f, 0.0f, 68, FxRange(12.0f, 24.0f), 0.0f, 240, 248, 255, 230);
    }
}

static void AmbTick(void)
{
    static int tick;
    BOOL seenF[AMB_NUM];
    int i;

    for (i = 0; i < AMB_NUM; i++) { /* nothing is spent on a planet that is off the screen */
        seenF[i] = mbCameraCullCheck(&ambC[i], ambR[i] + 900.0f);
    }
    tick++;
    if (seenF[AMB_S]) {
        for (i = 0; i < AMB_TORNADO; i++) {
            AmbTornadoTick(&ambTornado[i]);
        }
    }
    if (seenF[AMB_R]) {
        for (i = 0; i < AMB_CLOUD; i++) {
            AmbCloudTick(&ambCloud[i]);
        }
        for (i = 0; i < AMB_BOLT; i++) {
            AmbBoltTick(&ambBolt[i]);
        }
    }
    if (seenF[AMB_A]) {
        AmbSandTick();
    }
    if (seenF[AMB_M]) {
        AmbIceTick(tick);
    }
}

static void FxExec(OMOBJ *obj)
{
    int i;
    BOOL busyF = FALSE;

    (void)obj;
    if (mbExitCheck()) { /* the glow objects free themselves now */
        memset(layerObj, 0, sizeof(layerObj));
        memset(emitter, 0, sizeof(emitter));
        iceNum = 0;
        ambF = FALSE;
        return;
    }
    if (ambF) {
        AmbTick();
    }
    for (i = 0; i < EMIT_MAX; i++) {
        if (emitter[i].kind != EMIT_NONE) {
            EmitTick(&emitter[i]);
            busyF = TRUE;
        }
    }
    for (i = 0; i < LAYER_NUM; i++) {
        if (layerObj[i] == NULL) {
            continue;
        }
        if (busyF || (ambF && i != LAYER_LIGHT) || mbev_CapEffGlowDispGet(layerObj[i]) > 0) {
            layerIdle[i] = 0;
        } else if (++layerIdle[i] > LAYER_IDLE) {
            mbev_CapEffGlowKill(layerObj[i]);
            layerObj[i] = NULL;
        }
    }
}

/* Called from the board's process, so the layers are made here and never inside FxExec. */
static EMITTER *EmitStart(int kind, int layer, int player, const HuVecF *pos, float radius)
{
    int i;

    LayerGet(layer);
    for (i = 0; i < EMIT_MAX - 1 && emitter[i].kind != EMIT_NONE; i++) {
    }
    memset(&emitter[i], 0, sizeof(emitter[i]));
    emitter[i].player = player;
    if (pos != NULL) {
        emitter[i].pos = *pos;
    }
    emitter[i].radius = radius;
    emitter[i].kind = kind;
    return &emitter[i];
}

/* The ice is a dark blue, half see-through, lost against space: lighter. The copies share one picture. */
static void IceLighten(s16 mdl)
{
    HSF_DATA *hsf = Hu3DData[mbObjModelIDGet(mdl)].hsf;
    HSF_BITMAP *bmp = hsf != NULL && hsf->bitmapNum > 0 ? hsf->bitmap : NULL;
    u8 *p;
    int i;

    if (bmp == NULL || bmp->data == NULL || bmp->pixSize != 16 || bmp->dataFmt != 5) {
        return;
    }
    p = bmp->data; /* big-endian RGB5A3 */
    for (i = 0; i < bmp->sizeX * bmp->sizeY; i++, p += 2) {
        int v = p[0] << 8 | p[1], bits = (v & 0x8000) ? 5 : 4, m = (1 << bits) - 1;
        int r = v >> (2 * bits) & m, g = v >> bits & m, b = v & m;

        r += (m - r) * 2 / 10;
        g += (m - g) * 7 / 10;
        b = m;
        v = (bits == 5 ? 0x8000 : 0x7000) | r << (2 * bits) | g << bits | b; /* and solid */
        p[0] = (u8)(v >> 8);
        p[1] = (u8)v;
    }
}

/* The stones for a hail emitter just started. Copies of one model. */
static void IceStart(const EMITTER *e, BOOL crystalF)
{
    HuVecF c = e->pos;
    BOOL wideF = e->radius > 600.0f;
    float scale = crystalF ? 0.34f : wideF ? 1.0f : 0.42f;
    int i, n = crystalF ? 6 : wideF ? ICE_MAX : 10;

    if (e->player >= 0) {
        mbPlayerPosGet(e->player, &c);
    }
    for (i = 0; i < n; i++) {
        ICE *s = &ice[iceNum];

        s->mdl = mbObjCreate(DATA_ICE, NULL, TRUE);
        if (s->mdl <= 0) {
            break;
        }
        if (iceNum == 0) {
            IceLighten(s->mdl);
        }
        mbObjMotionSpeedSet(s->mdl, 0.0f); /* its own animation belongs to a minigame */
        mbObjScaleSet(s->mdl, scale, scale, scale);
        s->fall = crystalF ? 12.0f : FxRange(30.0f, 40.0f);
        IceDrop(s, &c, e->radius, crystalF ? 250.0f + 90.0f * i : 500.0f + 900.0f * i / n);
        mbObjPosSetV(s->mdl, &s->pos);
        iceNum++;
    }
}

/* Tests: SPACE_TEST_SOUNDS=1 plays each sound the effects use, once, and says how long it lasts. One that is still
 * going after 6 seconds (by the clock: a fast test run does not hurry the sound) loops, and its effect must stop it. */
static void SoundTest(void)
{
    static const s16 id[] = { MSM_SE_BRD00_TUMUJI_SPIN_LOOP, MSM_SE_BRD00_TUMUJI_POWER_UP, MSM_SE_BRD00_ELECTRIC_SHOCK,
        MSM_SE_BRD00_PRIZE_SPARKLE, MSM_SE_BRD00_KILLER_FLY, MSM_SE_BRD00_IMPACT_THUMP, MSM_SE_BRD00_PAKKUN_GROWL,
        MSM_SE_BRD00_GUIDE_FADE_IN, MSM_SE_BRD00_PLAYER_LAND_BOUNCE, MSM_SE_BRD00_MIRACLE_SPACE_RISE };
    static BOOL doneF;
    int i;

    if (doneF || getenv("SPACE_TEST_SOUNDS") == NULL) {
        return;
    }
    doneF = TRUE;
    for (i = 0; i < (int)(sizeof(id) / sizeof(id[0])); i++) {
        int se = mbAudFXPlay(id[i]);
        OSTime from = OSGetTime();
        float sec = 0.0f;

        while (se != -1 && sec < 6.0f && HuAudFXStatusGet(se) != 0) {
            HuPrcVSleep();
            sec = OSTicksToMilliseconds(OSGetTime() - from) / 1000.0f;
        }
        OSReport("[SPACE] sound %d: %s, %.1f s\n", id[i], se == -1 ? "not played" : sec < 6.0f ? "over" : "LOOPS", sec);
        if (se != -1) {
            mbAudFXStop(se);
        }
    }
    mp6_event_post("space.fx", 0, "sounds");
}

/* Tests: a long look at one planet, once, on the first turn (the board is still black when it starts). */
static void AmbTestView(void)
{
    static BOOL doneF;
    static const char areas[] = "SRAM";
    const char *v = getenv("SPACE_TEST_VIEW"); /* S|R|A|M */
    const char *a = v != NULL && *v != 0 ? strchr(areas, *v) : NULL;

    if (a != NULL && !doneF) {
        doneF = TRUE;
        HuVecF pos = ambC[(int)(a - areas)];

        pos.y += ambR[(int)(a - areas)] * 0.8f;
        FxViewWide(&pos, -35.0f, 3600.0f, 1);
        mp6_event_post("space.fx", 0, "view");
        FxWait(900);
    }
}

void FxAmbientStart(s16 (*planet)[4])
{
    int mot[3] = { DATA_TORNADO_MOT_A, DATA_TORNADO_MOT_B, -1 };
    int i;

    if (ambF) {
        SoundTest();
        AmbTestView();
        return;
    }
    if (planet[0][3] <= 0) {
        return;
    }
    for (i = 0; i < AMB_NUM; i++) {
        ambC[i].x = planet[i][0];
        ambC[i].y = planet[i][1];
        ambC[i].z = planet[i][2];
        ambR[i] = planet[i][3];
        ambFace[i] = atan2f(1.0f, ambC[i].x < 0.0f ? 0.45f : -0.45f); /* a little towards the board */
    }
    memset(ambCloud, 0, sizeof(ambCloud));
    for (i = 0; i < AMB_TORNADO; i++) {
        ambTornado[i].mdl = mbObjCreate(DATA_TORNADO, mot, FALSE);
        if (ambTornado[i].mdl <= 0) {
            return;
        }
        TornadoFill(ambTornado[i].mdl);
        mbObjLayerSet(ambTornado[i].mdl, 3);
        mbObjMotionSet(ambTornado[i].mdl, 1, MOT_LOOP);
        mbObjDispSet(ambTornado[i].mdl, FALSE);
        ambTornado[i].rest = 1 + 70 * i;
    }
    for (i = 0; i < AMB_BOLT; i++) {
        ambBolt[i].mdl = mbObjCreate(DATA_BOLT, NULL, FALSE);
        if (ambBolt[i].mdl <= 0) {
            return;
        }
        mbObjLayerSet(ambBolt[i].mdl, 3);
        mbObjDispSet(ambBolt[i].mdl, FALSE);
        ambBolt[i].tick = 0;
        ambBolt[i].rest = 60 + 50 * i;
    }
    for (i = 0; i < AMB_ICE; i++) {
        ambIce[i].mdl = mbObjCreate(DATA_ICE, NULL, FALSE);
        if (ambIce[i].mdl <= 0) {
            return;
        }
        IceLighten(ambIce[i].mdl);
        mbObjMotionSpeedSet(ambIce[i].mdl, 0.0f);
        mbObjScaleSet(ambIce[i].mdl, 0.8f, 0.8f, 0.8f);
        AmbIceDrop(&ambIce[i]);
        ambIce[i].pos.y += 120.0f * i;
        mbObjPosSetV(ambIce[i].mdl, &ambIce[i].pos);
    }
    LayerGet(LAYER_DUST);
    LayerGet(LAYER_BALL);
    ambGust = 0;
    ambGustRest = 20;
    ambF = TRUE;
    mp6_event_post("space.fx", 0, "ambient");
}

void FxInit(void)
{
    ambF = FALSE;
    memset(layerObj, 0, sizeof(layerObj));
    memset(emitter, 0, sizeof(emitter));
    tornadoMdl = whirlMdl = -1;
    iceNum = 0;
    tornadoSe = -1;
    omAddObjEx(mbObjMan, 0x101, 0, 0, -1, FxExec);
}

void FxKill(void)
{
    ambF = FALSE;
    memset(layerObj, 0, sizeof(layerObj));
    memset(emitter, 0, sizeof(emitter));
    tornadoMdl = whirlMdl = -1;
    iceNum = 0; /* the board frees the models */
}

void FxStop(void)
{
    memset(emitter, 0, sizeof(emitter));
    while (iceNum > 0) {
        mbObjKill(ice[--iceNum].mdl);
    }
}

void FxWait(int ticks)
{
    while (ticks-- > 0) {
        HuPrcVSleep();
    }
}

/* ---- View ---- */

void FxViewSave(void)
{
    viewZoom = mbCameraZoomGet();
    mbCameraRotGet(&viewRot);
    mbCameraOffsetGet(&viewOfs);
}

void FxViewWide(HuVecF *pos, float pitch, float zoom, int time)
{
    HuVecF rot;

    rot.x = pitch;
    rot.y = rot.z = 0.0f;
    mbCameraMovePos(pos, &rot, NULL, zoom, -1.0f, (s16)time);
    mbCameraMoveWait();
}

void FxViewRestore(int playerNo)
{
    mbCameraMovePlayer((s16)playerNo, &viewRot, &viewOfs, viewZoom, -1.0f, 24);
    mbCameraMoveWait();
}

/* ---- Tornado ---- */

/* Tweester's funnel is thin streaks of wind with nothing between them, drawn to be seen close up. From
 * the view of a whole area they blur away, so the gaps get see-through bands. The streaks are the
 * picture's top 128 rows; his face is under them. Only this loaded copy changes. */
static void TornadoFill(s16 mdl)
{
    HSF_DATA *hsf = Hu3DData[mbObjModelIDGet(mdl)].hsf;
    HSF_BITMAP *bmp = hsf != NULL && hsf->bitmapNum == 1 ? hsf->bitmap : NULL;
    u8 *p;
    int i;

    if (bmp == NULL || bmp->data == NULL || bmp->pixSize != 16 || bmp->sizeX != 256 || bmp->sizeY != 192) {
        return;
    }
    for (i = 0; i < hsf->materialNum; i++) {
        hsf->material[i].vtxMode = 0; /* its own colours: the board's light turns it grey */
        hsf->material[i].flags |= 1 << 1; /* both sides: the inside of the far wall and the outside of the near one */
    }
    p = bmp->data; /* big-endian RGB5A3, in 4x4 tiles */
    for (i = 0; i < 256 * 128; i++, p += 2) {
        int x = i / 16 % 64 * 4 + i % 4, y = i / 1024 * 4 + i % 16 / 4;
        float w = 0.5f + 0.5f * sinf(2.0f * PI_F * (x / 256.0f + y / 32.0f)); /* bands that wind up it */
        int a = 1 + (int)(4.4f * w), c = 9 + (int)(6.4f * w);

        if (!(p[0] & 0x80) && (p[0] >> 4) < a) {
            p[0] = (u8)(a << 4 | c);
            p[1] = (u8)(c << 4 | c);
        }
    }
}

/* pos: the middle of what it takes hold of. It stands far below, and its rim comes up round that. */
void FxTornadoStart(const HuVecF *pos, float scale)
{
    int mot[3] = { DATA_TORNADO_MOT_A, DATA_TORNADO_MOT_B, -1 };

    mp6_event_post("space.fx", 0, "tornado");
    tornadoPos = *pos;
    tornadoPos.y += TORNADO_RIM - TORNADO_HIGH * scale;
    tornadoScale = scale;
    tornadoMdl = mbObjCreate(DATA_TORNADO, mot, FALSE);
    if (tornadoMdl > 0) {
        TornadoFill(tornadoMdl);
        mbObjLayerSet(tornadoMdl, 3);
        mbObjMotionSet(tornadoMdl, 1, MOT_LOOP);
    }
    whirlMdl = mbObjCreate(DATA_TORNADO_WHIRL, NULL, FALSE);
    if (whirlMdl > 0) {
        mbObjLayerSet(whirlMdl, 3);
        mbObjAttrSet(whirlMdl, MOT_LOOP);
    }
    FxTornadoPose(0.0f);
    EmitStart(EMIT_DUST, LAYER_DUST, -1, pos, scale * 100.0f);
    tornadoSe = mbAudFXPlay(MSM_SE_BRD00_TUMUJI_SPIN_LOOP);
}

void FxTornadoPose(float k)
{
    if (k < 0.02f) {
        k = 0.02f;
    }
    if (whirlMdl > 0) {
        mbObjPosSet(whirlMdl, tornadoPos.x, tornadoPos.y, tornadoPos.z);
        mbObjScaleSet(whirlMdl, tornadoScale * k, tornadoScale * k * 0.6f, tornadoScale * k);
    }
    if (tornadoMdl <= 0) {
        return;
    }
    mbObjPosSet(tornadoMdl, tornadoPos.x, tornadoPos.y, tornadoPos.z);
    mbObjScaleSet(tornadoMdl, tornadoScale * (0.4f + 0.6f * k),
        tornadoScale * k * TORNADO_HIGH / 207.0f, tornadoScale * (0.4f + 0.6f * k));
}

void FxTornadoEnd(void)
{
    if (tornadoMdl > 0) {
        mbObjKill(tornadoMdl);
    }
    if (whirlMdl > 0) {
        mbObjKill(whirlMdl);
    }
    tornadoMdl = whirlMdl = -1;
    if (tornadoSe != -1) {
        mbAudFXStop(tornadoSe);
        tornadoSe = -1;
    }
    FxStop();
}

void FxLift(u32 playerMask, int time)
{
    HuVecF from[GW_PLAYER_MAX];
    int mot[GW_PLAYER_MAX];
    int p, t;

    if (playerMask == 0) {
        FxWait(time);
        return;
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        mot[p] = -1;
        if (playerMask & (1 << p)) {
            mbPlayerPosGet(p, &from[p]);
            mot[p] = mbPlayerMotionCreate(p, DATA_MOT_TUMBLE);
            mbPlayerMotionShiftSet(p, mot[p], 0.0f, 8.0f, MOT_LOOP);
            mbPlayerColSnapPlayerSet(p, FALSE);
        }
    }
    mbAudFXPlay(MSM_SE_BRD00_TUMUJI_POWER_UP);
    for (t = 1; t <= time; t++) {
        float w = (float)t / time;

        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (playerMask & (1 << p)) {
                float a = w * w * 4.0f * PI_F + p * 1.5f, r = 90.0f * w;

                mbPlayerPosSet(p, from[p].x + r * cosf(a), from[p].y + 1500.0f * w * w, from[p].z + r * sinf(a));
                mbPlayerRotSet(p, 0.0f, fmodf(1440.0f * w * w, 360.0f), 0.0f);
            }
        }
        HuPrcVSleep();
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (playerMask & (1 << p)) {
            mbPlayerDispSet(p, FALSE);
            mbev_CapPlayerMotShiftWait(p, 1, MOT_LOOP, TRUE);
            mbPlayerMotionKill(p, mot[p]);
        }
    }
}

void FxLiftEnd(u32 playerMask)
{
    int p;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (playerMask & (1 << p)) {
            mbPlayerRotSet(p, 0.0f, 0.0f, 0.0f);
            mbPlayerColSnapPlayerSet(p, TRUE);
            mbPlayerDispSet(p, TRUE);
        }
    }
}

/* ---- Lightning ---- */

/* The strike's own colours are blue and white: turned to gold for good luck. */
static void BoltGold(s16 mdl)
{
    HSF_DATA *hsf = Hu3DData[mbObjModelIDGet(mdl)].hsf;
    int i, k;

    for (i = 0; hsf != NULL && i < hsf->paletteNum; i++) {
        u8 *p = (u8 *)hsf->palette[i].data; /* big-endian RGB5A3 */

        for (k = 0; p != NULL && k < (int)hsf->palette[i].palSize; k++, p += 2) {
            int v = p[0] << 8 | p[1], bits = (v & 0x8000) ? 5 : 4, m = (1 << bits) - 1;
            int r = v >> (2 * bits) & m, g = v >> bits & m, b = v & m;
            int hi = r > g ? r : g, lo = r < g ? r : g;

            hi = b > hi ? b : hi;
            lo = b < lo ? b : lo;
            v = (v & (bits == 5 ? 0x8000 : 0x7000)) | hi << (2 * bits) | ((hi * 5 + lo * 3) / 8) << bits | lo * 3 / 5;
            p[0] = (u8)(v >> 8);
            p[1] = (u8)v;
        }
    }
}

void FxBolt(int playerNo, BOOL goldF)
{
    static HuVecF arcOfs = { 0.0f, 100.0f, 0.0f };
    OMOBJ *arcs = NULL;
    HuVecF at;
    int mot = -1, i, t;
    s16 mdl;

    mp6_event_post("space.fx", playerNo, "bolt");
    mbPlayerPosGet(playerNo, &at);
    LayerGet(LAYER_LIGHT);
    mdl = mbObjCreate(DATA_BOLT, NULL, FALSE); /* flickers by itself for 88 frames */
    if (mdl > 0) {
        if (goldF) {
            BoltGold(mdl);
        }
        mbObjLayerSet(mdl, 3);
        mbObjPosSetV(mdl, &at);
        mbObjScaleSet(mdl, 1.1f, 1.0f, 1.1f);
        mbObjMotionTimeSet(mdl, 0.0f);
        mbObjMotionSpeedSet(mdl, 2.0f);
    }
    Puff(LAYER_LIGHT, at.x, at.y + 80.0f, at.z, 0.0f, 0.0f, 0.0f, 14, 620.0f, 0.0f, 255, 250, goldF ? 170 : 240, 210);
    for (i = 0; i < 46; i++) {
        float a = FxRange(0.0f, 2.0f * PI_F), v = FxRange(4.0f, 15.0f);

        Puff(LAYER_LIGHT, at.x, at.y + 70.0f, at.z, v * cosf(a), FxRange(3.0f, 16.0f), v * sinf(a),
            (int)FxRange(20.0f, 38.0f), FxRange(24.0f, 48.0f), 0.7f, goldF ? 255 : 130, goldF ? 200 : 180,
            goldF ? 60 : 255, 255);
    }
    mbAudFXPlay(MSM_SE_BRD00_ELECTRIC_SHOCK);
    if (goldF) {
        mbAudFXPlay(MSM_SE_BRD00_PRIZE_SPARKLE);
        FxWait(40);
        if (mdl > 0) {
            mbObjKill(mdl);
        }
        return;
    }
    mbCameraShakeSet(18, 50.0f);
    arcs = mbev_CapEffElectricCreate();
    at.y += arcOfs.y;
    for (i = 0; i < 3; i++) {
        int id = mbev_CapEffElectricAdd(arcs, &at, 12 + 3 * i, 1);

        mbev_CapEffElectricModelSet(arcs, mbPlayerObjIDGet(playerNo), id, &arcOfs);
    }
    mot = mbPlayerMotionCreate(playerNo, DATA_MOT_SHOCK);
    mbPlayerMotionShiftSet(playerNo, mot, 0.0f, 4.0f, 0);
    FxWait(10);
    for (t = 0; t < 80 && !mbPlayerMotionEndCheck(playerNo); t++) {
        if (t == 30 && mdl > 0) {
            mbObjKill(mdl);
            mdl = -1;
        }
        HuPrcVSleep();
    }
    if (mdl > 0) {
        mbObjKill(mdl);
    }
    mbev_CapEffElectricKill(arcs);
    mbev_CapPlayerMotShiftWait(playerNo, 1, MOT_LOOP, TRUE);
    mbPlayerMotionKill(playerNo, mot);
}

/* ---- Sand, hail, trail, bursts ---- */

void FxSandStart(int playerNo, const HuVecF *pos, const HuVecF *toward, float radius)
{
    EMITTER *e;
    HuVecF c = { 0.0f, 0.0f, 0.0f };
    float dx, dz, len;

    mp6_event_post("space.fx", playerNo, "sand");
    if (playerNo >= 0) {
        mbPlayerPosGet(playerNo, &c);
    } else {
        c = *pos;
    }
    dx = toward->x - c.x;
    dz = toward->z - c.z;
    len = sqrtf(dx * dx + dz * dz);
    e = EmitStart(EMIT_SAND, LAYER_DUST, playerNo, &c, radius);
    e->dir.x = len > 1.0f ? dx / len : -1.0f;
    e->dir.z = len > 1.0f ? dz / len : 0.0f;
    mbAudFXPlay(MSM_SE_BRD00_TUMUJI_POWER_UP);
}

void FxHailStart(int playerNo, const HuVecF *pos, float radius, BOOL crystalF)
{
    mp6_event_post("space.fx", playerNo, "hail");
    IceStart(EmitStart(crystalF ? EMIT_CRYSTAL : EMIT_HAIL, crystalF ? LAYER_LIGHT : LAYER_BALL, playerNo, pos, radius),
        crystalF);
}

void FxTrailStart(int playerNo)
{
    mp6_event_post("space.fx", playerNo, "trail");
    EmitStart(EMIT_TRAIL, LAYER_LIGHT, playerNo, NULL, 0.0f);
    mbAudFXPlay(MSM_SE_BRD00_KILLER_FLY);
}

void FxSparkle(int playerNo)
{
    HuVecF at;
    int i;

    mp6_event_post("space.fx", playerNo, "sparkle");
    mbPlayerPosGet(playerNo, &at);
    LayerGet(LAYER_LIGHT);
    for (i = 0; i < 60; i++) {
        float a = FxRange(0.0f, 2.0f * PI_F), v = FxRange(2.0f, 10.0f);
        int hue = i % 3;

        Puff(LAYER_LIGHT, at.x, at.y + 230.0f, at.z, v * cosf(a), FxRange(-2.0f, 10.0f), v * sinf(a),
            (int)FxRange(26.0f, 46.0f), FxRange(28.0f, 60.0f), 0.35f, hue == 1 ? 110 : 255, hue == 2 ? 130 : 230,
            hue == 0 ? 80 : 255, 255);
    }
    Puff(LAYER_LIGHT, at.x, at.y + 230.0f, at.z, 0.0f, 0.0f, 0.0f, 18, 330.0f, 0.0f, 255, 240, 170, 200);
    mbAudFXPlay(MSM_SE_BRD00_PRIZE_SPARKLE);
    FxWait(26);
}

static int Rainbow(float hue, int shift) /* one channel, 0-255; not full strength, so it glows */
{
    float v = fabsf(fmodf(hue * 6.0f + shift, 6.0f) - 3.0f) - 1.0f;

    v = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    return (int)(90.0f + 165.0f * v);
}

/* MP6's ? block made into a Mario Kart item box: a see-through rainbow cube with a white "?".
 * Only this loaded copy changes. */
static void BoxRainbow(s16 mdl)
{
    HSF_DATA *hsf = Hu3DData[mbObjModelIDGet(mdl)].hsf;
    int i, k;

    if (hsf == NULL || hsf->materialNum != 2 || hsf->bitmapNum != 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        HSF_BITMAP *bmp = &hsf->bitmap[i];
        u8 *p = bmp->data;

        hsf->material[i].vtxMode = 0; /* its own colours, unshaded */
        if (p != NULL && bmp->dataFmt == 7) { /* the cube, CMPR: one colour to each 4x4 block */
            hsf->material[i].pass = 1;
            hsf->material[i].invAlpha = 0.25f;
            for (k = 0; k < bmp->sizeX * bmp->sizeY / 16; k++, p += 8) {
                int tile = k / 4, wide = bmp->sizeX / 8;
                int x = tile % wide * 2 + k % 2, y = tile / wide * 2 + k % 4 / 2;
                float hue = 0.8f * x / (wide * 2) + 2.6f * y / bmp->sizeY;
                BOOL edgeF = x == 0 || y == 0 || y == bmp->sizeY / 4 - 1; /* the cube's edges shine */
                int lift = edgeF ? 150 : 0;
                int cr = Rainbow(hue, 0), cg = Rainbow(hue, 4), cb = Rainbow(hue, 2), c;

                cr += (255 - cr) * lift / 255;
                cg += (255 - cg) * lift / 255;
                cb += (255 - cb) * lift / 255;
                c = (cr >> 3) << 11 | (cg >> 2) << 5 | cb >> 3;

                p[0] = p[2] = (u8)(c >> 8);
                p[1] = p[3] = (u8)c;
                p[4] = p[5] = p[6] = p[7] = 0;
            }
        } else if (p != NULL && bmp->dataFmt == 5) { /* the "?", RGB5A3: white, its black edge gone */
            for (k = 0; k < bmp->sizeX * bmp->sizeY; k++, p += 2) {
                int v = p[0] << 8 | p[1], a = (v & 0x8000) ? 7 : v >> 12;
                int red = (v & 0x8000) ? (v >> 11 & 15) : (v >> 8 & 15);

                p[0] = (u8)((a * red / 15) << 4 | 0xF);
                p[1] = 0xFF;
            }
        }
    }
}

/* An item box drops in over the player, bounces, and bursts. */
void FxItemBox(int playerNo)
{
    s16 mdl = mbObjCreate(DATA_BLOCK, NULL, FALSE);
    HuVecF at;
    int t;

    if (mdl > 0) {
        BoxRainbow(mdl);
        mbObjLayerSet(mdl, 3);
    }
    mp6_event_post("space.fx", playerNo, "box");
    mbPlayerPosGet(playerNo, &at);
    for (t = 0; t <= 54 && mdl > 0; t++) {
        float w = t / 18.0f;
        float y = t <= 18 ? 700.0f * (1.0f - w * w) : 60.0f * fabsf(sinf((t - 18) * PI_F / 18.0f)) * (54 - t) / 36.0f;
        float s = t < 44 ? 1.3f : 1.3f + 0.035f * (t - 44); /* swells before it goes */

        mbObjPosSet(mdl, at.x, at.y + 350.0f + y, at.z);
        mbObjRotSet(mdl, -28.0f, t < 44 ? 360.0f * Ease(t / 44.0f) : 6.0f * ((t & 2) - 1), 0.0f);
        mbObjScaleSet(mdl, s, s, s);
        HuPrcVSleep();
    }
    if (mdl > 0) {
        mbObjKill(mdl);
    }
    FxSparkle(playerNo);
}

/* A Mushroom drops on to the player, who takes it in with a hop in size. */
void FxMushroom(int playerNo)
{
    s16 mdl = mbObjCreate(DATA_MUSHROOM, NULL, FALSE);
    HuVecF at;
    int t;

    mp6_event_post("space.fx", playerNo, "mushroom");
    mbPlayerPosGet(playerNo, &at);
    for (t = 0; t <= 50 && mdl > 0; t++) {
        float s = t < 10 ? 2.4f * t / 10.0f : t < 36 ? 2.4f : 2.4f * (1.0f - 0.8f * (t - 36) / 14.0f);
        float y = t < 36 ? 300.0f + 18.0f * sinf(t * 0.35f) : 300.0f - 210.0f * Ease((t - 36) / 14.0f);

        mbObjPosSet(mdl, at.x, at.y + y, at.z);
        mbObjRotSet(mdl, 0.0f, t * 9.0f, 0.0f);
        mbObjScaleSet(mdl, s, s, s);
        HuPrcVSleep();
    }
    if (mdl > 0) {
        mbObjKill(mdl);
    }
    mbAudFXPlay(MSM_SE_BRD00_PRIZE_SPARKLE);
    for (t = 1; t <= 14; t++) {
        float s = 1.0f + 0.3f * sinf(t * PI_F / 14.0f);

        mbPlayerScaleSet(playerNo, s, s, s);
        HuPrcVSleep();
    }
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
}

void FxHit(int playerNo)
{
    HuVecF at;
    int i;

    mbPlayerPosGet(playerNo, &at);
    LayerGet(LAYER_DUST);
    for (i = 0; i < 26; i++) {
        float a = FxRange(0.0f, 2.0f * PI_F), v = FxRange(3.0f, 11.0f);

        Puff(LAYER_DUST, at.x, at.y + 70.0f, at.z, v * cosf(a), FxRange(1.0f, 8.0f), v * sinf(a),
            (int)FxRange(16.0f, 28.0f), FxRange(40.0f, 90.0f), 0.3f, 240, 240, 250, 200);
    }
    mbCameraShakeSet(12, 40.0f);
    mbAudFXPlay(MSM_SE_BRD00_IMPACT_THUMP);
}

/* ---- Chain Chomp ---- */

/* It rolls up behind them along `road`, bouncing, knocks them off and rolls on; where the road ends short it grows
 * from nothing, and goes the same way. */
void FxChomp(int playerNo, FXPATH road)
{
    int file[3] = { DATA_CHOMP_MOT_A, DATA_CHOMP_MOT_B, -1 };
    s16 mdl;
    HuVecF at, on;
    float yaw = 90.0f, size = 0.0f;
    int mot = -1, t, se;
    const int hitT = 26, endT = 66;

    mp6_event_post("space.fx", playerNo, "chomp");
    mbPlayerPosGet(playerNo, &at);
    mdl = mbObjCreate(DATA_CHOMP, file, FALSE);
    if (mdl > 0) {
        mbObjMotionSet(mdl, 1, MOT_LOOP);
        mbObjScaleSet(mdl, 0.01f, 0.01f, 0.01f);
    }
    mbCameraFocusPosSet(&at); /* stay on the road while they fall */
    se = mbAudFXPlay(MSM_SE_BRD00_PAKKUN_GROWL); /* MP6 stops this one itself too */
    for (t = 0; t <= endT; t++) {
        size += road(playerNo, (t - hitT) * 34.0f, &on, &yaw) ? 0.2f : -0.2f;
        size = size < 0.01f ? 0.01f : size > 1.0f ? 1.0f : size;
        if (mdl > 0) {
            mbObjPosSet(mdl, on.x, on.y + 70.0f * fabsf(sinf(t * PI_F / 13.0f)), on.z);
            mbObjRotSet(mdl, 0.0f, yaw, 0.0f);
            mbObjScaleSet(mdl, size, size, size);
        }
        if (t == hitT) {
            FxHit(playerNo);
            mot = mbPlayerMotionCreate(playerNo, DATA_MOT_TUMBLE);
            mbPlayerMotionShiftSet(playerNo, mot, 0.0f, 4.0f, MOT_LOOP);
            mbPlayerColSnapPlayerSet(playerNo, FALSE);
        }
        if (t > hitT) { /* up, out and over the edge toward the camera's right */
            float s = (float)(t - hitT);

            mbPlayerPosSet(playerNo, at.x + 15.0f * s, at.y + 38.0f * s - 0.95f * s * s, at.z + 9.0f * s);
            mbPlayerRotSet(playerNo, 0.0f, fmodf(28.0f * s, 360.0f), 0.0f);
        }
        HuPrcVSleep();
    }
    if (se != -1) {
        mbAudFXStop(se);
    }
    mbPlayerDispSet(playerNo, FALSE);
    if (mot != -1) {
        mbev_CapPlayerMotShiftWait(playerNo, 1, MOT_LOOP, TRUE);
        mbPlayerMotionKill(playerNo, mot);
    }
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f); /* FxLakituDrop turns the ground snap on again */
    if (mdl > 0) {
        mbObjKill(mdl);
    }
}

/* ---- Lakitu ---- */

#define LAKITU_OVER 330.0f /* he floats this far above the player's feet */

void FxLakituDrop(int playerNo)
{
    s16 mdl = mbObjCreate(DATA_LAKITU, NULL, FALSE);
    HuVecF at;
    int t;

    mp6_event_post("space.fx", playerNo, "lakitu");
    mbMasuPosGet(GwPlayer[playerNo].masuId, &at);
    mbCameraFocusPosSet(&at);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerDispSet(playerNo, TRUE);
    mbAudFXPlay(MSM_SE_BRD00_GUIDE_FADE_IN);
    for (t = 0; t <= 60; t++) {
        float lift = 620.0f * (1.0f - Ease(t / 60.0f));
        float sway = 14.0f * sinf(t * 0.12f) * (1.0f - t / 60.0f);

        mbPlayerPosSet(playerNo, at.x + sway, at.y + lift, at.z);
        if (mdl > 0) {
            mbObjPosSet(mdl, at.x + sway, at.y + lift + LAKITU_OVER, at.z);
        }
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, &at);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbAudFXPlay(MSM_SE_BRD00_PLAYER_LAND_BOUNCE);
    for (t = 0; t <= 40 && mdl > 0; t++) {
        float w = t / 40.0f;

        mbObjPosSet(mdl, at.x + 500.0f * w * w, at.y + LAKITU_OVER + 700.0f * w * w, at.z);
        HuPrcVSleep();
    }
    if (mdl > 0) {
        mbObjKill(mdl);
    }
    mbCameraFocusPlayerSet(playerNo);
}

/* ---- Shuttle ---- */

#define UFO_HOVER 420.0f

static void UfoGlide(s16 ufo, const HuVecF *from, const HuVecF *to, int time)
{
    int t;

    for (t = 1; t <= time; t++) {
        float w = Ease((float)t / time);

        mbObjPosSet(ufo, from->x + (to->x - from->x) * w, from->y + (to->y - from->y) * w,
            from->z + (to->z - from->z) * w);
        HuPrcVSleep();
    }
}

void FxShuttleBoard(int playerNo, s16 ufo)
{
    HuVecF at, from, over, away;
    int t, se;

    mp6_event_post("space.fx", playerNo, "shuttle");
    mbPlayerPosGet(playerNo, &at);
    mbCameraFocusPosSet(&at);
    mbObjPosGet(ufo, &from);
    over = at;
    over.y += UFO_HOVER;
    away = over;
    away.x += 500.0f;
    away.y += 1500.0f;
    se = mbAudFXPlay(MSM_SE_BRD00_MIRACLE_SPACE_RISE); /* it loops */
    UfoGlide(ufo, &from, &over, 40);
    EmitStart(EMIT_BEAM, LAYER_LIGHT, -1, &at, 90.0f);
    FxWait(8);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    for (t = 1; t <= 36; t++) {
        float w = Ease(t / 36.0f);
        float s = 1.0f - 0.85f * w * w;

        mbPlayerPosSet(playerNo, at.x, at.y + (UFO_HOVER - 40.0f) * w, at.z);
        mbPlayerRotSet(playerNo, 0.0f, 360.0f * w, 0.0f);
        mbPlayerScaleSet(playerNo, s, s, s);
        HuPrcVSleep();
    }
    mbPlayerDispSet(playerNo, FALSE);
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    FxStop();
    if (se != -1) {
        mbAudFXStop(se);
    }
    mbAudFXPlay(MSM_SE_BRD00_KILLER_FLY);
    UfoGlide(ufo, &over, &away, 24);
}

void FxShuttleLand(int playerNo, s16 ufo)
{
    HuVecF at, over, away;
    int t;

    mbMasuPosGet(GwPlayer[playerNo].masuId, &at);
    over = at;
    over.y += UFO_HOVER;
    away = over;
    away.x -= 500.0f;
    away.y += 1500.0f;
    mbCameraFocusPosSet(&at);
    UfoGlide(ufo, &away, &over, 36);
    EmitStart(EMIT_BEAM, LAYER_LIGHT, -1, &at, 90.0f);
    mbPlayerDispSet(playerNo, TRUE);
    for (t = 1; t <= 30; t++) {
        float w = Ease(t / 30.0f);
        float s = 0.15f + 0.85f * w;

        mbPlayerPosSet(playerNo, at.x, at.y + (UFO_HOVER - 40.0f) * (1.0f - w), at.z);
        mbPlayerScaleSet(playerNo, s, s, s);
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, &at);
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    FxStop();
    mbAudFXPlay(MSM_SE_BRD00_PLAYER_LAND_BOUNCE);
    mbCameraFocusPlayerSet(playerNo);
    away.x = at.x + 500.0f;
    UfoGlide(ufo, &over, &away, 30);
}
