/* The awakening: what happens when the party's last night falls (the "when = last_night" stage), once,
 * right after the night has been announced.
 *
 *   The altar. Its stones whirl faster and faster, the ground trembles.
 *   The lights of the town stammer and go out. In the dark the mountains and the ice drop away.
 *   Two eyes open behind the town. They are far too big, and they come closer.
 *   The lighthouse comes back on, finds his face and climbs it.
 *   The town breaks: one piece after another gives way, the altar's first, and falls.
 *   His arms come up round it, and one after another the pieces are caught and hang still.
 *   He looks the town over, tilts his head, blinks slowly, and smiles; the light in his eyes turns warm.
 *
 * No message, no rule, nothing to save. stages.c holds the board as it was until then (StagesSceneLine)
 * and goes over to the new stage when it ends. Quick Party's shorter events shorten it.
 *
 * It is on for boards whose settings say where he is ("place = god | x y z", the middle of his mask). The rest
 * comes from the stages: he is the level model that the last night's stage and the one after it
 * both show, the sky the level model that only the last night shows, the islands the other model it shows,
 * and what falls is what it hides: first what sinks for the Fold (fold_sinks) and the night's own models
 * (night_models), then, when the town breaks, the rest: the ground between the islands. His model is
 * porting/village/awaken.py in the MP4 project: its first object is the mask, those called "arm" move on their own.
 *
 * Afterwards he breathes a little, for as long as he is there.
 *
 * Test lever: MP6_MOD_TEST_AWAKEN=1 with MP6_MOD_TEST_TURN=22 and MP6_MOD_TEST_NIGHT=1 plays it at once. */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/main.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "awaken.h"
#include "beam.h"
#include "happenings.h"
#include "mp6_events.h"
#include "mp6_world_bend.h"
#include "stages.h"

#define AWAKEN_PI 3.14159265f
#define TICKS 1140      /* 19 seconds */
#define PARTS 8
#define DEEP 6400.0f    /* he comes from this far down */
#define FALL 7000.0f    /* gone */

/* The scene's moments, in ticks. */
#define T_DARK 176.0f   /* the lights are out */
#define T_DROP 188.0f   /* the mountains and the ice go */
#define T_EYES 290.0f   /* they open */
#define T_RISE 392.0f   /* he comes out of the dark */
#define T_BREAK 550.0f  /* the first piece gives way */
#define T_CATCH 768.0f  /* the first is caught */
#define T_LOOK 902.0f   /* he looks round */
#define T_SMILE 1034.0f
#define GIVE_STEP 11.5f /* from one piece to the next */
#define HELD_STEP 8.5f

/* MP6's own board sounds, by what they do there. */
#define SE_BOOM 1063    /* deep, 0.7 s */
#define SE_ZAP 1053     /* the Zap orb's shock */
#define SE_COMES 1119   /* somebody big is here: the deepest, 0.7 s */
#define SE_BLAST 1072   /* the Bob-omb */
#define SE_CRASH 1067   /* a Thwomp lands */
#define SE_GROUND 1113  /* the ground is hit */
#define SE_THUD 1084    /* deep and dull, 0.4 s */
#define SE_CHIME 1096   /* a Star is there, 1 s */


/* His eyes, from the middle of his mask, which is place "god" (awaken.py AT, SIZE, EYE). */
#define EYE_X 595.0f    /* to each side */
#define EYE_Y 430.0f    /* up */
#define EYE_Z 640.0f    /* towards the town, just before the mask */
#define EYE_W 350.0f
#define EYE_H 710.0f

extern int mp6_quick_play_scale_ticks(int ticks);
extern void evdef_ChangeTime(void);
extern void mbTelopTimeChangeKill(void);
extern void mbev_NextTimeSet(void (*hook)(void));
extern void mbev_TurnStartSet(void (*hook)(void));
extern void mbWipeDissolveFadeIn(void);
extern void mbWipeDissolveFadeOut(void);
extern void mbStarObjDispSetAll(BOOL dispF);
extern BOOL shadowModelDrawF;

typedef struct {
    HSF_MATERIAL *mat;
    u8 color[3], lit[3];
} PART;

static const MODBOARDINFO *info;
static const s16 *models;
static int modelMax;
static int god, sky, line;
static unsigned long long isles, falls, ground; /* ground: of what falls, what goes when the town breaks */
static PART part[PARTS];
static int partNum;
static HSF_OBJECT *arm[PARTS];
static int armNum;
static s16 eyeMdl = -1, darkMdl = -1, mistMdl = -1;
static BOOL sceneF, cameraF;
static HuVecF face;                      /* the middle of his mask */
static float rise, lean, tip, nod;       /* how far below his place he is, how far towards the town; degrees */
static float seconds;
static float glow, lookX, lookY;         /* his eyes */
static float lid, smile, warm;           /* open 0..1; bent into a smile; from a cold light to a warm one */
static float dark, mist;                 /* over the picture; at his feet */
static float spotY, spotK;               /* the beam's light on his face */
static float jolt;                       /* the camera's shake */
static Mtx stance;                       /* he, turned about the middle of his mask */
static float gives[MP6_BEND_ISLAND_MAX], held[MP6_BEND_ISLAND_MAX], far[MP6_BEND_ISLAND_MAX]; /* each piece's moments */
static u8 heard[MP6_BEND_ISLAND_MAX];     /* 1: it gave way, 2: it was caught */

static float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

/* 0..1 while t goes from a to b, slow at both ends. */
static float Step(float t, float a, float b)
{
    float u = Clamp((t - a) / (b - a), 0.0f, 1.0f);

    return u * u * (3.0f - 2.0f * u);
}

static float Mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* The last night's stage and who is in it; FALSE: nobody. */
static BOOL Cast(const MODBOARDINFO *b, int *godNo, int *skyNo, int *stageNo)
{
    unsigned long long night = 0, after = 0;
    int i;

    *godNo = *skyNo = *stageNo = -1;
    for (i = 0; i < b->placeNum && strcmp(b->place[i].name, "god") != 0; i++) {
    }
    if (i == b->placeNum) {
        return FALSE; /* only boards that ask for the scene, with a "place = god | x y z" line */
    }
    for (i = 0; i < b->stageNum; i++) {
        if (b->stage[i].when == MOD_STAGE_LAST_NIGHT) {
            night = b->stage[i].show;
            *stageNo = i;
        } else if (b->stage[i].when == MOD_STAGE_AFTER) {
            after = b->stage[i].show;
        }
    }
    for (i = 0; i < 64; i++) {
        if (night & b->levelModels & (1ULL << i)) {
            if (after & (1ULL << i)) {
                *godNo = i;
            } else {
                *skyNo = i;
            }
        }
    }
    return *godNo >= 0;
}

BOOL AwakenHas(const MODBOARDINFO *b)
{
    int a, c, d;

    return Cast(b, &a, &c, &d);
}

BOOL AwakenTest(void)
{
    const char *env = getenv("MP6_MOD_TEST_AWAKEN");

    return env != NULL && env[0] == '1' && GwSystem.turnNo == 1;
}

BOOL AwakenCamera(void)
{
    return cameraF;
}

static void Dim(float k)
{
    int i, c;

    for (i = 0; i < partNum; i++) {
        for (c = 0; c < 3; c++) {
            part[i].mat->color[c] = (u8)(part[i].color[c] * k);
            part[i].mat->litColor[c] = (u8)(part[i].lit[c] * k);
        }
    }
}

/* ---- What is drawn by hand ---- */

/* Vertex colours only, no writing to the depth buffer. */
static void DrawBegin(Mtx mtx, GXBlendFactor src, GXBlendFactor dst, GXCompare depth)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, src, dst, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, depth, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

static void Vertex(float x, float y, float z, const float *rgb, float k, float a)
{
    GXPosition3f32(x, y, z);
    GXColor4u8((u8)(rgb[0] * k), (u8)(rgb[1] * k), (u8)(rgb[2] * k), (u8)(255.0f * a));
}

/* A round light, brightest in the middle; soft 1: a halo, 0: a broad pool. */
static void Glow(float x, float y, float rx, float ry, float soft, const float *rgb, float k)
{
    int ring, i, e;

    for (ring = 0; ring < 6; ring++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
        for (i = 0; i <= 32; i++) {
            float a = 2.0f * AWAKEN_PI * (float)i / 32.0f;

            for (e = 0; e < 2; e++) {
                float r = (float)(ring + e) / 6.0f, f = 1.0f - r * (2.0f - r) * soft - r * r * (1.0f - soft);

                Vertex(x + cosf(a) * rx * r, y + sinf(a) * ry * r, face.z + EYE_Z, rgb, k * f, 1.0f);
            }
        }
        GXEnd();
    }
}

/* An eye: a disc, narrowed by its lids, or bent up into a smile. */
static void Eye(float x, float y, float rx, float ry, const float *rgb, float k)
{
    int i, e;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
    for (i = 0; i <= 32; i++) {
        float u = -cosf(AWAKEN_PI * (float)i / 32.0f), c = sqrtf(1.0f - u * u);
        float top = Mix(c * (0.03f + 0.97f * lid), 1.02f * c - 0.5f, smile), bottom = Mix(-c * (0.03f + 0.97f * lid), 0.60f * c - 0.5f, smile);

        for (e = 0; e < 2; e++) {
            Vertex(x + u * rx, y + (e ? bottom : top) * ry, face.z + EYE_Z, rgb, k, 1.0f);
        }
    }
    GXEnd();
}

static void EyesDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static const float cold[2][3] = { { 60.0f, 150.0f, 140.0f }, { 196.0f, 255.0f, 238.0f } };
    static const float gold[2][3] = { { 190.0f, 104.0f, 34.0f }, { 255.0f, 214.0f, 128.0f } };
    static Mtx at;
    float halo[3], core[3];
    int side, c, i;

    (void)modelP;
    if (shadowModelDrawF || (glow <= 0.01f && spotK <= 0.01f)) {
        return;
    }
    mp6_world_bend_model(eyeMdl, 1); /* here: hooks are drawn after their models' turn */
    PSMTXTrans(at, 0.0f, -rise, lean);
    PSMTXConcat(at, stance, at);
    PSMTXConcat(*mtx, at, at);
    if (spotK > 0.01f) { /* the beam on his face: it brightens what is there, so the holes stay black */
        static const float white[3] = { 214.0f, 255.0f, 240.0f };

        DrawBegin(at, GX_BL_DSTCLR, GX_BL_ONE, GX_LEQUAL);
        for (i = 0; i < 2; i++) {
            Glow(face.x, spotY, 2300.0f, 2100.0f, 0.0f, white, 0.85f * spotK);
        }
    }
    if (glow > 0.01f) {
        DrawBegin(at, GX_BL_ONE, GX_BL_ONE, GX_LEQUAL);
        for (c = 0; c < 3; c++) {
            halo[c] = Mix(cold[0][c], gold[0][c], warm);
            core[c] = Mix(cold[1][c], gold[1][c], warm);
        }
        for (side = -1; side <= 1; side += 2) {
            float x = face.x + side * EYE_X + lookX * EYE_W * 0.30f, y = face.y + EYE_Y + lookY * EYE_H * 0.32f;

            Glow(x, y, 620.0f, 680.0f * (0.45f + 0.55f * lid), 1.0f, halo, glow);
            for (i = 0; i < 4; i++) { /* the edge is soft */
                float r = (1.0f - 0.045f * (float)i) * (1.0f + 0.22f * smile);

                Eye(x, y, 196.0f * r, 330.0f * r, core, 0.32f * glow);
            }
        }
    }
    mp6_world_bend_model(eyeMdl, 0);
}

/* The lights are out: everything but what shines by itself goes dark and blue. */
static void DarkDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static const float night[3] = { 0.085f, 0.11f, 0.23f };
    static Mtx eye;
    float rgb[3];
    int c;

    (void)modelP;
    (void)mtx;
    if (shadowModelDrawF || dark <= 0.004f) {
        return;
    }
    for (c = 0; c < 3; c++) {
        rgb[c] = 255.0f * Mix(1.0f, night[c], dark);
    }
    mp6_world_bend_model(darkMdl, 1);
    PSMTXIdentity(eye);
    DrawBegin(eye, GX_BL_ZERO, GX_BL_SRCCLR, GX_ALWAYS);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (c = 0; c < 4; c++) {
        Vertex(c == 0 || c == 3 ? -2000.0f : 2000.0f, c < 2 ? -2000.0f : 2000.0f, -1000.0f, rgb, 1.0f, 1.0f);
    }
    GXEnd();
    mp6_world_bend_model(darkMdl, 0);
}

/* The deep's haze between the town and him, thicker further down. */
static void MistDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static const float rgb[3] = { 34.0f, 18.0f, 74.0f };
    static const float band[4][2] = { { 900.0f, 0.0f }, { 100.0f, 0.34f }, { -900.0f, 0.78f }, { -6000.0f, 0.9f } };
    int i, e;

    (void)modelP;
    if (shadowModelDrawF || mist <= 0.004f) {
        return;
    }
    mp6_world_bend_model(mistMdl, 1);
    DrawBegin(*mtx, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LEQUAL);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 8);
    for (i = 0; i < 4; i++) {
        for (e = 0; e < 2; e++) {
            Vertex(e ? 14000.0f : -14000.0f, band[i][0], face.z + 1500.0f, rgb, 1.0f, band[i][1] * mist);
        }
    }
    GXEnd();
    mp6_world_bend_model(mistMdl, 0);
}

/* ---- The scene ---- */

static void CameraPut(float t)
{
    static const float key[][4] = { /* tick, height, distance, tilt */
        { 0.0f, 250.0f, 1900.0f, -5.0f },
        { T_DARK, 270.0f, 1640.0f, -5.0f },      /* closer and closer to the altar */
        { T_EYES - 20.0f, 640.0f, 4300.0f, -4.0f }, /* back, while it is dark */
        { T_RISE + 10.0f, 640.0f, 4300.0f, -4.0f }, /* quite still */
        { T_BREAK + 40.0f, 760.0f, 6300.0f, -7.0f },
        { T_CATCH, 560.0f, 6900.0f, -7.0f },     /* after what falls */
        { T_LOOK, 700.0f, 6500.0f, -7.0f },
        { (float)TICKS, 820.0f, 5700.0f, -7.0f }
    };
    static float v[4];
    HuVecF heart;
    int i = 0, c, num = sizeof(key) / sizeof(key[0]);
    float u, len;

    while (i < num - 2 && t > key[i + 1][0]) {
        i++;
    }
    len = key[i + 1][0] - key[i][0];
    u = Clamp((t - key[i][0]) / len, 0.0f, 1.0f);
    for (c = 1; c < 4; c++) { /* one flowing move through the keys, at rest only where two are alike or it turns back */
        float slope[2];
        int e;

        for (e = 0; e < 2; e++) {
            int n = i + e;

            slope[e] = 0.0f;
            if (n > 0 && n < num - 1) {
                float a = (key[n][c] - key[n - 1][c]) / (key[n][0] - key[n - 1][0]), b = (key[n + 1][c] - key[n][c]) / (key[n + 1][0] - key[n][0]);

                slope[e] = a * b > 0.0f ? 2.0f * a * b / (a + b) : 0.0f;
            }
        }
        v[c] = Mix(key[i][c], key[i + 1][c], u * u * (3.0f - 2.0f * u)) + len * u * (1.0f - u) * (slope[0] * (1.0f - u) - slope[1] * u);
    }
    HappeningPlace("altar", &heart);
    mbCameraRotSet(v[3], 0.0f, 0.0f);
    mbCameraZoomSet(v[2]);
    mbCameraCenterSet(heart.x, v[1], heart.z);
}

/* A blow that dies away; the engine's own shake is as strong at its end as at its start. */
static void Jolt(float power)
{
    jolt = power > jolt ? power : jolt;
}

static void ModelsY(unsigned long long set, float y)
{
    int i;

    for (i = 0; i < modelMax && i < 64; i++) {
        if (set & (1ULL << i)) {
            mbObjPosSet(models[i], 0.0f, y, 0.0f);
        }
    }
}

static void ModelsDisp(unsigned long long set, BOOL on)
{
    int i;

    for (i = 0; i < modelMax && i < 64; i++) {
        if (set & (1ULL << i)) {
            mbObjDispSet(models[i], on);
        }
    }
}

/* Everything of him but his arms' own movement: down in the deep, towards the town, his head on one side. */
static void GodPut(void)
{
    static Mtx a, b;

    PSMTXTrans(a, -face.x, -face.y, -face.z);
    PSMTXRotRad(b, 'x', nod * AWAKEN_PI / 180.0f);
    PSMTXConcat(b, a, a);
    PSMTXRotRad(b, 'z', tip * AWAKEN_PI / 180.0f);
    PSMTXConcat(b, a, a);
    PSMTXTrans(b, face.x, face.y, face.z);
    PSMTXConcat(b, a, stance);
    mbObjPosSet(models[god], 0.0f, -rise, lean);
    mbObjMtxSet(models[god], &stance);
}

/* When each piece of the town gives way and is caught: outwards from the altar. */
static void PiecesSet(void)
{
    HuVecF heart;
    int i, k, rank;

    HappeningPlace("altar", &heart);
    for (i = 0; i < info->islandNum && i < MP6_BEND_ISLAND_MAX; i++) {
        far[i] = hypotf(info->island[i][0] - heart.x, -info->island[i][1] - heart.z);
    }
    for (i = 0; i < info->islandNum && i < MP6_BEND_ISLAND_MAX; i++) {
        for (rank = k = 0; k < info->islandNum && k < MP6_BEND_ISLAND_MAX; k++) {
            rank += far[k] < far[i] || (far[k] == far[i] && k < i);
        }
        gives[i] = T_BREAK + GIVE_STEP * (float)rank;
        held[i] = T_CATCH + HELD_STEP * (float)rank;
        heard[i] = 0;
    }
}

static void PiecesPut(STAGESCENE *s, float t)
{
    int i;

    s->islands = 0.0f;
    for (i = 0; i < info->islandNum && i < MP6_BEND_ISLAND_MAX; i++) {
        float u = t - gives[i], w = t - held[i], c = held[i] - gives[i], out, drop, near;

        s->isle[i].apart = s->isle[i].sag = s->isle[i].rock = 0.0f;
        if (u <= 0.0f) {
            continue;
        }
        near = Clamp(far[i] / 1200.0f, 0.15f, 1.0f);
        out = 1.0f - powf(1.0f - Clamp(u / 230.0f, 0.0f, 1.0f), 2.4f); /* it tears off and glides out */
        drop = w < 0.0f ? u * u / (c * c) : 1.0f + 0.16f * sinf(AWAKEN_PI * Clamp(w / 26.0f, 0.0f, 1.0f)) - Step(w, 20.0f, 130.0f);
        s->isle[i].apart = out;
        s->isle[i].sag = 900.0f * near * drop;
        s->isle[i].rock = 15.0f * near * (sinf((float)i * 4.1f + 0.6f) > 0.0f ? 1.0f : -1.0f) * (w < 0.0f ? powf(u / c, 1.4f) : drop);
        s->islands += out / (float)info->islandNum;
    }
}

/* What there was, falling since `from`: the mountains a moment before the rest. */
static void Drop(unsigned long long set, float t, float from, float pull)
{
    int k;

    for (k = 0; k < modelMax && k < 64; k++) {
        if (set & (1ULL << k)) {
            float f = t - from - ((info->foldSinks & (1ULL << k)) ? 0.0f : 10.0f), y = f > 0.0f ? pull * f * f : 0.0f;

            mbObjPosSet(models[k], 0.0f, -y, 0.0f);
            if (y > FALL) {
                mbObjDispSet(models[k], FALSE);
            }
        }
    }
}

/* The town's lights, failing: how dark it is. No more than three times in a second: flashes can hurt people. */
static float Stammer(float t)
{
    static const float cut[][3] = { { 118.0f, 126.0f, 0.55f }, { 146.0f, 158.0f, 0.85f } };
    int i;

    for (i = 0; i < 2; i++) {
        if (t >= cut[i][0] && t < cut[i][1]) {
            return cut[i][2];
        }
    }
    return t >= T_DARK ? 1.0f : 0.0f;
}

/* What is heard, when. While his eyes open there is nothing to hear until they are wide. */
static const struct {
    float t;
    s16 se, vol;
    float jolt;
    const char *event;
} cue[] = {
    { 34.0f, SE_BOOM, 60, 12.0f, NULL }, /* three times, nearer each time */
    { 80.0f, SE_BOOM, 84, 17.0f, NULL },
    { 118.0f, SE_ZAP, 64, 0.0f, NULL }, /* the lights: Stammer */
    { 121.0f, SE_BOOM, 110, 24.0f, NULL },
    { 146.0f, SE_ZAP, 84, 0.0f, NULL },
    { T_DARK, SE_ZAP, 110, 0.0f, "dark" },
    { T_DROP, SE_BLAST, 84, 40.0f, "fall" },
    { T_EYES, 0, 0, 0.0f, "eyes" },
    { T_EYES + 32.0f, SE_COMES, 120, 20.0f, NULL },
    { T_RISE + 44.0f, SE_COMES, 100, 34.0f, "rise" }, /* the beam finds him */
    { T_BREAK, SE_BLAST, 100, 150.0f, "break" },
    { T_BREAK, SE_GROUND, 76, 0.0f, NULL },
    { T_CATCH, 0, 0, 0.0f, "catch" },
    { T_SMILE, SE_CHIME, 100, 0.0f, "smile" },
};

static void Sound(int se, int vol, float x)
{
    int no = mbAudFXPlay((s16)se);

    mbAudFXVolSet(no, (s16)vol);
    mbAudFXPanning(no, (s16)(64.0f + 40.0f * Clamp((x - face.x) / 1800.0f, -1.0f, 1.0f)));
}

/* The pieces, as they give way (crash after crash) and as they are caught. Every other one is heard. */
static void PiecesHear(float t)
{
    int i, rank;

    for (i = 0; i < info->islandNum && i < MP6_BEND_ISLAND_MAX; i++) {
        rank = (int)((gives[i] - T_BREAK) / GIVE_STEP + 0.5f);
        if (heard[i] == 0 && t >= gives[i]) {
            heard[i] = 1;
            Jolt(50.0f);
            if (rank > 0 && rank % 2 == 0) {
                Sound(rank % 4 ? SE_CRASH : SE_GROUND, 104 - 2 * rank, info->island[i][0]);
            }
        } else if (heard[i] == 1 && t >= held[i]) {
            heard[i] = 2;
            Jolt(18.0f);
            if (rank % 2 == 0) {
                Sound(SE_THUD, 90, info->island[i][0]);
            }
        }
    }
}

static void AwakenRun(void)
{
    static STAGESCENE s; /* static: small stacks */
    static HuVecF at;
    int ticks = mp6_quick_play_scale_ticks(TICKS), i, k, p, done = 0;

    HappeningPlace("god", &face);
    OSReport("[AWAKEN] turn %d\n", GwSystem.turnNo);
    mp6_event_post("board.awaken", GwSystem.turnNo, "start");
    mbStatusDispBackup();
    mbStatusDispSetAll(FALSE);
    mbStarObjDispSetAll(FALSE); /* it may stand before the altar */
    mbMusFadeOutSpeed(MB_MUS_CHAN_BG, 1500);
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        mbPlayerRotYSet(p, 180.0f);
    }
    mbCameraMoveStop();
    mbCameraFocusReset();
    mbCameraMoveOnSet(FALSE);
    cameraF = sceneF = TRUE;
    rise = DEEP;
    lean = tip = nod = 0.0f;
    glow = lookX = lookY = lid = smile = warm = 0.0f;
    dark = mist = spotK = jolt = 0.0f;
    Dim(0.0f);
    GodPut();
    PiecesSet();
    ModelsDisp((1ULL << god) | (sky >= 0 ? 1ULL << sky : 0), TRUE);
    CameraPut(0.0f);
    memset(&s, 0, sizeof(s));
    s.lamp = 1.0f;
    for (i = 0; i <= ticks; i++) {
        float t = (float)i * TICKS / (float)ticks, up, lit;

        if (i == 1) {
            mbWipeDissolveFadeIn(); /* half a second */
        }
        CameraPut(t);

        up = Step(t, T_RISE, T_RISE + 235.0f);
        lit = Step(t, T_RISE + 40.0f, T_RISE + 70.0f);
        dark = Stammer(t);
        if (t > T_DARK) {
            dark = 1.0f - 0.62f * Step(t, T_RISE + 10.0f, T_BREAK - 10.0f) - 0.26f * Step(t, T_CATCH, T_LOOK);
        }

        s.wake = Mix(0.82f, 1.7f, Step(t, 10.0f, T_DARK)) - 0.8f * Step(t, T_DARK, T_EYES) + 0.1f * Step(t, T_BREAK, T_LOOK);
        s.lamp = t < T_DARK ? 1.0f - dark : lit;
        s.fold = Step(t, T_DARK, T_BREAK);
        PiecesPut(&s, t);
        StagesSceneSet(&s);

        Drop(falls & ~ground, t, T_DROP, 0.85f); /* gone before his eyes open: they would shine through it */
        Drop(ground, t, T_BREAK, 0.34f);

        /* He: only his eyes at first, over the altar. */
        rise = Mix(90.0f, 0.0f, up) - 130.0f * (Step(t, T_RISE + 120.0f, T_RISE + 235.0f) - Step(t, T_RISE + 235.0f, T_RISE + 340.0f));
        lean = -3000.0f * (1.0f - Step(t, T_EYES + 60.0f, T_RISE + 235.0f)) + 500.0f * Step(t, T_LOOK - 40.0f, T_LOOK + 110.0f);
        nod = 5.0f * Step(t, T_LOOK - 40.0f, T_LOOK + 60.0f);
        tip = -7.0f * Step(t, T_LOOK + 74.0f, T_LOOK + 124.0f);
        GodPut();
        for (k = 0; k < armNum; k++) {
            float a = T_BREAK + 80.0f + 24.0f * (float)k;

            arm[k]->mesh.curr.pos.y = -5200.0f * (1.0f - Step(t, a, a + 170.0f)) + 210.0f * sinf(AWAKEN_PI * Clamp((t - a - 130.0f) / 110.0f, 0.0f, 1.0f));
        }
        Dim(0.10f * Step(t, T_EYES, T_RISE) + 0.36f * Step(t, T_RISE + 60.0f, T_BREAK + 40.0f) + 0.36f * Step(t, T_CATCH, T_LOOK));
        mist = Step(t, T_DROP + 60.0f, T_EYES);

        /* The lighthouse finds him, and climbs. */
        spotY = face.y - 900.0f + 1500.0f * Step(t, T_RISE + 60.0f, T_BREAK + 60.0f);
        spotK = lit * (1.0f - 0.8f * Step(t, T_CATCH, T_LOOK));
        at.x = face.x;
        at.y = spotY - rise;
        at.y = at.y < 500.0f ? 500.0f : at.y;
        at.z = face.z + EYE_Z;
        BeamPoint(&at, t < T_DARK ? 0.0f : 1.0f);

        glow = Step(t, T_EYES, T_EYES + 14.0f);
        lid = 0.10f * Step(t, T_EYES, T_EYES + 14.0f) + 0.90f * Step(t, T_EYES + 30.0f, T_EYES + 62.0f);
        lid *= 1.0f - Step(t, T_LOOK + 90.0f, T_LOOK + 102.0f) + Step(t, T_LOOK + 108.0f, T_LOOK + 124.0f);
        smile = Step(t, T_SMILE, T_SMILE + 16.0f);
        warm = Step(t, T_CATCH + 40.0f, T_LOOK + 80.0f);
        lookX = -Step(t, T_LOOK, T_LOOK + 18.0f) + 2.0f * Step(t, T_LOOK + 40.0f, T_LOOK + 62.0f) - Step(t, T_LOOK + 90.0f, T_LOOK + 110.0f);
        lookY = -0.75f * Step(t, T_BREAK, T_BREAK + 24.0f) + 0.75f * Step(t, T_LOOK + 90.0f, T_LOOK + 110.0f);

        while (done < (int)(sizeof(cue) / sizeof(cue[0])) && t >= cue[done].t) {
            if (cue[done].se != 0) {
                Sound(cue[done].se, cue[done].vol, face.x);
            }
            Jolt(cue[done].jolt);
            if (cue[done].event != NULL) {
                mp6_event_post("board.awaken", GwSystem.turnNo, cue[done].event);
            }
            done++;
        }
        PiecesHear(t);
        if (t < T_DARK) {
            Jolt(7.0f * Step(t, 60.0f, T_DARK)); /* it comes nearer */
        }
        if (jolt > 1.0f) {
            mbCameraShakeSet(2, jolt);
        }
        jolt *= 0.91f;
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut(); /* the turn fades in from this picture */
    ModelsY(falls, 0.0f);
    rise = lean = tip = nod = 0.0f;
    glow = dark = mist = spotK = 0.0f;
    Dim(1.0f);
    GodPut();
    BeamPoint(&at, 0.0f);
    StagesSceneSet(NULL);
    cameraF = sceneF = FALSE;
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        mbPlayerRotYSet(p, 0.0f);
    }
    mbStarObjDispSetAll(TRUE);
    mbCameraShakeReset();
    mbCameraMoveOnSet(TRUE);
    mbCameraPlayerViewSetFast(GwSystem.turnPlayerNo < 0 ? 0 : GwSystem.turnPlayerNo, MB_CAMERA_VIEW_WALK);
    mbStatusDispRestore();
    mp6_event_post("board.awaken", GwSystem.turnNo, "done");
}

static void AwakenNight(void)
{
    evdef_ChangeTime();
    mbTelopTimeChangeKill(); /* its sign would stay up through the scene */
    AwakenRun();
}

static void AwakenTestTurn(void)
{
    if (StagesSceneLine() >= 0) {
        mbWipeDissolveFadeOut();
        AwakenRun();
        mbWipeDissolveFadeIn();
    }
}

/* He breathes. */
static void AwakenExec(OMOBJ *obj)
{
    int k;

    (void)obj;
    if (sceneF) {
        return;
    }
    seconds += 1.0f / 60.0f;
    mbObjPosSet(models[god], 0.0f, 26.0f * sinf(0.55f * seconds), 0.0f);
    for (k = 0; k < armNum; k++) {
        arm[k]->mesh.curr.pos.y = 55.0f * sinf(0.5f * seconds + 1.7f * (float)k);
    }
}

static s16 Hook(void (*draw)(HU3D_MODEL *modelP, Mtx *mtx), int layer)
{
    s16 mdl = Hu3DHookFuncCreate(draw);

    Hu3DModelCameraSet(mdl, HU3D_CAM0);
    Hu3DModelLayerSet(mdl, layer);
    mp6_world_bend_level(mdl);
    return mdl;
}

void AwakenCreate(const MODBOARDINFO *boardInfo, const s16 *modelMdl, int modelNum)
{
    HSF_DATA *hsf;
    int i, stage;

    info = boardInfo;
    models = modelMdl;
    modelMax = modelNum;
    cameraF = sceneF = FALSE;
    partNum = armNum = 0;
    eyeMdl = darkMdl = mistMdl = -1;
    if (!Cast(info, &god, &sky, &stage) || god >= modelNum || (hsf = Hu3DData[mbObjModelIDGet(modelMdl[god])].hsf) == NULL) {
        return;
    }
    isles = info->stage[stage].show & ~info->levelModels;
    falls = info->stage[stage].hide & ~info->dayModels;
    ground = falls & ~(info->nightModels | info->foldSinks);
    for (i = 0; i < hsf->materialNum && partNum < PARTS; i++) {
        HSF_MATERIAL *m = &hsf->material[i];

        part[partNum].mat = m;
        memcpy(part[partNum].color, m->color, 3);
        memcpy(part[partNum].lit, m->litColor, 3);
        partNum++;
    }
    for (i = 0; i < hsf->objectNum && armNum < PARTS; i++) { /* mask, hood, robe, arms: in that order */
        HSF_OBJECT *o = &hsf->object[i];

        if (o->type == HSF_OBJ_MESH && o->name != NULL && atoi(o->name + strcspn(o->name, "0123456789")) > 3) {
            arm[armNum++] = o;
        }
    }
    seconds = 0.0f;
    omAddObjEx(mbObjMan, 0x101, 0, 0, -1, AwakenExec);
    if (StagesSceneLine() >= 0) {
        mistMdl = Hook(MistDraw, 1);
        darkMdl = Hook(DarkDraw, 6);
        eyeMdl = Hook(EyesDraw, 7);
        if (AwakenTest()) {
            mbev_TurnStartSet(AwakenTestTurn);
        } else {
            mbev_NextTimeSet(AwakenNight);
        }
    }
}
