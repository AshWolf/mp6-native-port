/* The awakening: what happens when the party's last night falls (the "when = last_night" stage), once,
 * right after the night has been announced.
 *
 *   The altar. Its stones whirl faster and faster, the ground trembles. He is already there: the mask below the ice is his.
 *   He presses against it: it cracks, further and further, and his light is in the cracks (ice.c).
 *   The lights of the town stammer and go out. In the dark he comes up through the ice: it breaks into plates that tip,
 *   come free and fall away from his face.
 *   Two eyes open where the ice was. They are far too big, and they come closer.
 *   The lighthouse comes back on, finds his face and climbs it.
 *   The town breaks into islands: one after another gives way, the altar's first, and falls; what was between them is gone.
 *   His arms come up round it, and one after another the pieces are caught and hang still.
 *   He looks the town over, tilts his head, blinks slowly, and smiles; the light in his eyes turns warm.
 *
 * No message, no rule, nothing to save. stages.c holds the board as it was until then (StagesSceneLine)
 * and goes over to the new stage when it ends. Quick Party's shorter events shorten it.
 *
 * It is on for boards whose settings say where he is ("place = god | x y z", the middle of his mask). The rest
 * comes from the stages: he is the level model that the last night's stage and the one after it
 * both show, the sky the level model that only the last night shows, the islands the other model it shows,
 * and what falls for good is what it hides: first what sinks for the Fold (fold_sinks) and the night's own models
 * (night_models), then, when the town breaks, the rest: the ground between the islands. His model is
 * porting/village/awaken.py in the MP4 project: its first object is the mask, those called "arm" move on their own.
 *
 * Afterwards he breathes a little, for as long as he is there.
 *
 * Test lever: MP6_MOD_TEST_AWAKEN=1 with MP6_MOD_TEST_TURN=22 and MP6_MOD_TEST_NIGHT=1 plays it at once. */
#include "dolphin.h"
#include "game/audio.h"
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
#include "ice.h"
#include "mp6_events.h"
#include "mp6_world_bend.h"
#include "stages.h"
#include "../../../src/mp4/god_face.h"

#define AWAKEN_PI 3.14159265f
#define TICKS 1140      /* 19 seconds */
#define PARTS 8
#define DEEP 6400.0f    /* he comes from this far down */
#define FALL 7000.0f    /* gone */

/* The scene's moments, in ticks. */
#define T_CRACK 50.0f   /* the ice cracks */
#define T_DARK 176.0f   /* the lights are out; ICE_LOOSE after the first crack: the ice comes apart */
#define T_DROP 188.0f   /* the mountains go */
#define T_EYES 290.0f   /* they open */
#define T_RISE 392.0f   /* he comes out of the dark */
#define T_BREAK 550.0f  /* the first piece gives way */
#define T_CATCH 768.0f  /* the first is caught */
#define T_LOOK 902.0f   /* he looks round */
#define T_SMILE 1034.0f
#define GIVE_STEP 11.5f /* from one piece to the next */
#define HELD_STEP 8.5f

#define BREATH 10.0f    /* afterwards, for as long as he is there: his chest, his arms */
#define ARM_SWAY 6.0f

/* MP6's own board sounds, by what they are used for here. Most play far slower than recorded, so they are lower and
 * longer, and swell instead of striking: he floats and has no feet, so nothing in this scene may sound like a step. */
#define SE_ZAP 1053     /* the Zap orb's shock, a crackle; slowed down it creaks */
#define SE_BLAST 1072   /* the Bob-omb, a burst of noise; its start is always faded in */
#define SE_GUST 1079    /* a whirlwind passes, 2.5 s; slowed down a breath */
#define SE_CHIME 1096   /* a Star is there, 1 s */
#define SE_ROAR 1117    /* a rush that swells up and away, 1 s */
#define SE_SIGH 1126    /* air going out, 1 s */
#define SE_GUST2 1130   /* the whirlwind's twin */
#define SE_SPLIT 1136   /* something breaks, bright and dry, 1 s */

/* From the middle of his mask, which is place "god" and GOD_FACE_X, _Y, _Z. His eyes: src/mp4/god_face.c. */
#define EYE_Z 640.0f    /* towards the town, just before the mask */
#define MASK_W 1750.0f  /* half its width and height */
#define MASK_H 2150.0f

extern int mp6_quick_play_scale_ticks(int ticks);
extern void mp6_se_speed_set(int seNo, float speed);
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
static s16 eyeMdl = -1, darkMdl = -1, mistMdl = -1, iceMdl = -1;
static float iceT;                       /* ticks since the first crack */
static BOOL iceF;                        /* it has been cut to plates */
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

/* The mask that shows through the night's ice: a sheet below it, in a picture that is his (build_board.py, deep_mask).
 * While the scene plays the sheet is a window: the picture on it stays where he is behind it (SheetSlide). */
#define SHEET_MAX 1024
static HSF_BUFFER *sheetSt;
static HuVecF sheetAt[SHEET_MAX];         /* the point of the sheet each of its texture coordinates belongs to */
static HuVec2f sheetWas[SHEET_MAX];
static HSF_BUFFER *sheetVtx;
static HuVecF sheetVtxWas[SHEET_MAX];
static float sheetUp, sheetRight;         /* which way the picture runs: 1 or -1 */
static int sheetMdl;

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

static void SheetSlide(Mtx view);

static void EyesDraw(HU3D_MODEL *modelP, Mtx *mtx)
{
    static Mtx at;
    GODFACE eyes;
    int i;

    (void)modelP;
    if (shadowModelDrawF || !sceneF) {
        return;
    }
    SheetSlide(*mtx);
    if (glow <= 0.01f && spotK <= 0.01f) {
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
    eyes.glow = glow;
    eyes.lid = lid;
    eyes.smile = smile;
    eyes.warm = warm;
    eyes.lookX = lookX;
    eyes.lookY = lookY;
    GodEyesDraw(at, &eyes);
    mp6_world_bend_model(eyeMdl, 0);
}

/* As it is it ends below his forehead: for the scene it reaches further, to both sides and up the wall. */
static void SheetGrow(BOOL onF)
{
    HuVecF *v, lo, hi;
    int i;

    if (sheetSt == NULL) {
        return;
    }
    v = sheetVtx->data;
    memcpy(v, sheetVtxWas, sheetVtx->count * sizeof(HuVecF));
    if (!onF) {
        memcpy(sheetSt->data, sheetWas, sheetSt->count * sizeof(HuVec2f));
        DCStoreRangeNoSync(sheetSt->data, sheetSt->count * sizeof(HuVec2f));
    } else {
        lo = hi = v[0];
        for (i = 1; i < sheetVtx->count; i++) {
            lo.x = v[i].x < lo.x ? v[i].x : lo.x;
            hi.x = v[i].x > hi.x ? v[i].x : hi.x;
            hi.z = v[i].z > hi.z ? v[i].z : hi.z;
        }
        for (i = 0; i < sheetVtx->count; i++) {
            v[i].x += 0.5f * (v[i].x - 0.5f * (lo.x + hi.x));
            v[i].z += 0.8f * (v[i].z - hi.z);
        }
        for (i = 0; i < sheetSt->count; i++) {
            sheetAt[i].x += 0.5f * (sheetAt[i].x - 0.5f * (lo.x + hi.x));
            sheetAt[i].z += 0.8f * (sheetAt[i].z - hi.z);
        }
    }
    DCStoreRangeNoSync(v, sheetVtx->count * sizeof(HuVecF));
}

static void SheetFind(void)
{
    int m, i, k, c, num;

    sheetSt = NULL;
    for (m = 0; m < modelMax && m < 64; m++) {
        HSF_DATA *hsf = info->nightModels & (1ULL << m) ? Hu3DData[mbObjModelIDGet(models[m])].hsf : NULL;

        for (i = 0; hsf != NULL && i < hsf->objectNum; i++) {
            HSF_OBJECT *o = &hsf->object[i];
            HSF_FACE *f;
            HSF_MATERIAL *mat;
            HuVecF *v;
            HuVec2f *st;
            float up = 0.0f, right = 0.0f;

            if (o->type != HSF_OBJ_MESH || o->mesh.face == NULL || o->mesh.st == NULL || o->mesh.st->count > SHEET_MAX || o->mesh.vertex->count > SHEET_MAX || o->mesh.face->count < 1) {
                continue;
            }
            f = o->mesh.face->data;
            mat = &o->mesh.material[f->mat & 0xFFF];
            if (mat->attrNum == 0 || o->mesh.attribute[mat->attr[0]].bitmap == NULL || strstr(o->mesh.attribute[mat->attr[0]].bitmap->name, "deep_mask") == NULL) {
                continue;
            }
            v = o->mesh.vertex->data;
            st = o->mesh.st->data;
            memcpy(sheetWas, st, o->mesh.st->count * sizeof(HuVec2f));
            for (k = 0; k < o->mesh.face->count; k++, f++) {
                int type = f->type & HSF_FACE_MASK;

                for (c = 0, num = type == HSF_FACE_QUAD ? 4 : 3; c < num; c++) {
                    sheetAt[f->index[c].st] = v[f->index[c].vertex];
                }
                for (c = 0; type == HSF_FACE_TRISTRIP && c < (int)f->strip.count; c++) {
                    sheetAt[f->strip.data[c].st] = v[f->strip.data[c].vertex];
                }
            }
            for (k = 0; k < o->mesh.st->count; k++) {
                right += (sheetAt[k].x - sheetAt[0].x) * (st[k].x - st[0].x);
                up -= (sheetAt[k].z - sheetAt[0].z) * (st[k].y - st[0].y);
            }
            sheetRight = right < 0.0f ? -1.0f : 1.0f;
            sheetUp = up < 0.0f ? -1.0f : 1.0f;
            sheetSt = o->mesh.st;
            sheetVtx = o->mesh.vertex;
            memcpy(sheetVtxWas, v, sheetVtx->count * sizeof(HuVecF));
            sheetMdl = models[m];
            OSReport("[AWAKEN] the mask in the ice: model %d, object %d, %d points\n", m, i, sheetSt->count);
            return;
        }
    }
}

/* From the camera through each point of the sheet, as bent: where that line meets his face is what the point shows. */
static void SheetSlide(Mtx view)
{
    static Mtx at, back;
    HuVecF from, v, pos;
    HuVec2f *st;
    int i;

    if (sheetSt == NULL || iceT >= ICE_LOOSE) {
        return;
    }
    PSMTXTrans(at, 0.0f, -rise, lean);
    PSMTXConcat(at, stance, at);
    PSMTXConcat(view, at, at);
    if (!PSMTXInverse(at, back)) {
        return;
    }
    mbObjPosGet(sheetMdl, &pos);
    from.x = back[0][3];
    from.y = back[1][3];
    from.z = back[2][3];
    st = sheetSt->data;
    for (i = 0; i < sheetSt->count; i++) {
        float k;

        PSVECAdd(&sheetAt[i], &pos, &v);
        PSMTXMultVec(view, &v, &v);
        mp6_world_bend_view(&v.x, &v.y, &v.z);
        PSMTXMultVec(back, &v, &v);
        k = v.z - from.z;
        k = k < -1.0f ? (face.z + EYE_Z - 70.0f - from.z) / k : 0.0f;
        st[i].x = 0.5f + 0.5f * sheetRight * Clamp((from.x + (v.x - from.x) * k - face.x) / MASK_W, -3.0f, 3.0f);
        st[i].y = 0.5f + 0.5f * sheetUp * Clamp((from.y + (v.y - from.y) * k - face.y) / MASK_H, -3.0f, 3.0f);
    }
    DCStoreRangeNoSync(st, sheetSt->count * sizeof(HuVec2f));
}

/* Where on the ice he presses: before his brow, as the camera will see it when the ice comes apart. */
static void PressFind(Mtx view, float *x, float *z)
{
    static Mtx at, back;
    HuVecF from, v;
    float best = 1e30f, i, k;

    *x = face.x;
    *z = face.z * 0.5f;
    PSMTXTrans(at, 0.0f, -rise, lean);
    PSMTXConcat(at, stance, at);
    PSMTXConcat(view, at, at);
    if (!PSMTXInverse(at, back)) {
        return;
    }
    from.x = back[0][3];
    from.y = back[1][3];
    from.z = back[2][3];
    for (i = -1500.0f; i <= 1900.0f; i += 50.0f) {
        for (k = -5200.0f; k <= -1500.0f; k += 50.0f) {
            float u, d;

            v.x = i;
            v.y = -90.0f;
            v.z = k;
            PSMTXMultVec(view, &v, &v);
            mp6_world_bend_view(&v.x, &v.y, &v.z);
            PSMTXMultVec(back, &v, &v);
            u = v.z - from.z;
            u = u < -1.0f ? (face.z + EYE_Z - from.z) / u : 0.0f;
            d = hypotf(from.x + (v.x - from.x) * u - face.x, from.y + (v.y - from.y) * u - face.y - 150.0f);
            if (d < best) {
                best = d;
                *x = i;
                *z = k;
            }
        }
    }
}

static void IceHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    (void)modelP;
    if (shadowModelDrawF || !sceneF) {
        return;
    }
    if (!iceF) {
        float x, z;

        PressFind(*mtx, &x, &z);
        IceMake(info, models, modelMax, x, z);
        iceF = TRUE;
    }
    IceDraw(iceMdl, *mtx, iceT, dark);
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
        { 0.0f, 345.0f, 2350.0f, -5.0f },
        { T_DARK, 330.0f, 2060.0f, -5.0f },      /* closer and closer to the altar */
        { T_EYES - 20.0f, 640.0f, 4300.0f, -4.0f }, /* back, while it is dark */
        { T_RISE + 10.0f, 640.0f, 4300.0f, -4.0f }, /* quite still */
        { T_BREAK + 40.0f, 760.0f, 6300.0f, -7.0f },
        { T_CATCH, 420.0f, 7500.0f, -5.0f },     /* after what falls, low enough to see under the islands */
        { T_LOOK, 520.0f, 7300.0f, -5.0f },
        { (float)TICKS, 640.0f, 6500.0f, -5.5f }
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
        u = Clamp(u / c, 0.0f, 1.0f); /* it falls, is slowed and held, then lifted into its place: once, and it is still */
        drop = u < 0.7f ? u * u / 0.7f : 1.0f - (1.0f - u) * (1.0f - u) / 0.3f;
        drop *= 1.0f - Step(w, 12.0f, 150.0f);
        s->isle[i].apart = out;
        s->isle[i].sag = 520.0f * near * drop;
        s->isle[i].rock = 7.0f * near * (sinf((float)i * 4.1f + 0.6f) > 0.0f ? 1.0f : -1.0f) * drop;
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

/* The islands' own ground, cut from the same snow and rock. It is there from the moment the ice goes (the altar and the
 * lighthouse stand on ice), a little below the ground it was cut from until that goes too. */
static void SlabsPut(float t)
{
    ModelsDisp(isles, t > T_DROP + 11.0f);
    ModelsY(isles, t > T_BREAK + 10.0f ? 0.0f : -4.0f);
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

/* What happens at a moment: the picture's shake, the event for the test harness. */
static const struct {
    float t, jolt;
    const char *event;
} cue[] = {
    { T_CRACK, 10.0f, "crack" },
    { T_CRACK + 45.0f, 14.0f, NULL },
    { T_CRACK + 95.0f, 18.0f, NULL },
    { T_DARK, 0.0f, "dark" },
    { T_DROP, 40.0f, "fall" },
    { T_EYES, 0.0f, "eyes" },
    { T_RISE + 44.0f, 24.0f, "rise" }, /* the beam finds him */
    { T_BREAK, 150.0f, "break" },
    { T_CATCH, 30.0f, "catch" },
    { T_SMILE, 0.0f, "smile" },
};

/* What is heard: from `t`, louder for `in` ticks, gone at `end` (0: it ends by itself); side: -1 left .. 1 right.
 * While the ice is gone and his eyes are shut there is nothing. Nothing low starts hard or comes at an even pace. */
static const struct {
    float t, in, end;
    s16 se, vol;
    float speed, side;
} heard[] = {
    { 2.0f, 170.0f, 284.0f, SE_ROAR, 100, 0.18f, 0.0f },            /* the deep, rising */
    { 14.0f, 20.0f, 214.0f, SE_GUST, 100, 0.36f, 0.0f },           /* he breathes */
    { T_CRACK - 6.0f, 9.0f, 0.0f, SE_ZAP, 62, 0.30f, -0.5f },      /* the ice groans, and cracks: ice.c, Reach */
    { T_CRACK + 1.0f, 0.0f, 0.0f, SE_SPLIT, 46, 1.0f, -0.2f },
    { T_CRACK + 41.0f, 14.0f, 0.0f, SE_ZAP, 78, 0.22f, 0.5f },
    { T_CRACK + 47.0f, 2.0f, 0.0f, SE_SPLIT, 58, 0.86f, 0.5f },
    { T_CRACK + 94.0f, 2.0f, 0.0f, SE_SPLIT, 54, 0.94f, -0.7f },
    { 118.0f, 0.0f, 0.0f, SE_ZAP, 72, 1.0f, 0.4f },                /* the lights: Stammer */
    { 146.0f, 0.0f, 0.0f, SE_ZAP, 60, 1.0f, -0.5f },
    { T_DARK, 0.0f, 0.0f, SE_ZAP, 88, 0.8f, 0.0f },
    { T_DARK + 6.0f, 2.0f, 0.0f, SE_SPLIT, 74, 0.72f, 0.1f },      /* he breaks through */
    { T_DARK + 25.0f, 2.0f, 0.0f, SE_SPLIT, 52, 1.0f, -0.6f },
    { T_DARK + 34.0f, 3.0f, 0.0f, SE_SPLIT, 70, 0.60f, 0.6f },
    { T_DARK + 63.0f, 3.0f, 0.0f, SE_SPLIT, 56, 0.80f, -0.3f },
    { T_DARK + 82.0f, 4.0f, 0.0f, SE_SPLIT, 58, 0.52f, 0.8f },
    { T_DROP, 16.0f, 288.0f, SE_ROAR, 116, 0.40f, -0.3f },         /* the mountains and the plates slide away */
    { T_DROP + 9.0f, 34.0f, 286.0f, SE_BLAST, 74, 0.24f, 0.3f },
    { T_EYES + 26.0f, 44.0f, 476.0f, SE_GUST2, 127, 0.27f, 0.0f }, /* they are open: one long breath */
    { T_EYES + 30.0f, 60.0f, 452.0f, SE_ROAR, 80, 0.20f, 0.0f },
    { T_RISE + 30.0f, 50.0f, 566.0f, SE_ROAR, 112, 0.29f, 0.0f },  /* the beam finds him */
    { T_BREAK - 26.0f, 30.0f, 0.0f, SE_ZAP, 92, 0.26f, 0.2f },     /* the ground strains, and gives */
    { T_BREAK, 10.0f, 690.0f, SE_ROAR, 118, 0.55f, 0.0f },
    { T_BREAK + 2.0f, 22.0f, 800.0f, SE_BLAST, 88, 0.17f, 0.0f },
    { T_BREAK + 4.0f, 2.0f, 0.0f, SE_SPLIT, 76, 0.80f, 0.1f },     /* wood and stone */
    { T_BREAK + 21.0f, 3.0f, 0.0f, SE_SPLIT, 58, 1.0f, -0.6f },
    { T_BREAK + 55.0f, 3.0f, 0.0f, SE_SPLIT, 72, 0.66f, 0.7f },
    { T_BREAK + 68.0f, 2.0f, 0.0f, SE_SPLIT, 50, 0.92f, -0.3f },
    { T_BREAK + 119.0f, 4.0f, 0.0f, SE_SPLIT, 60, 0.58f, -0.8f },
    { T_BREAK + 60.0f, 90.0f, 832.0f, SE_GUST, 104, 0.52f, 0.0f }, /* everything falls */
    { T_CATCH - 8.0f, 14.0f, 0.0f, SE_SIGH, 92, 0.50f, -0.6f },    /* his arms take the weight */
    { T_CATCH + 23.0f, 10.0f, 0.0f, SE_SIGH, 72, 0.64f, 0.7f },
    { T_CATCH + 71.0f, 16.0f, 0.0f, SE_SIGH, 82, 0.42f, 0.1f },
    { T_LOOK + 40.0f, 40.0f, T_SMILE + 40.0f, SE_GUST2, 72, 0.44f, 0.0f }, /* at ease */
    { T_SMILE, 0.0f, 0.0f, SE_CHIME, 100, 1.0f, 0.0f },
};
#define HEARD_NUM ((int)(sizeof(heard) / sizeof(heard[0])))
#define FADE_OUT 60.0f

static int voice[HEARD_NUM];   /* -1: not begun, -2: over */
static s16 voiceVol[HEARD_NUM];

static void SoundStop(void)
{
    int i;

    for (i = 0; i < HEARD_NUM; i++) {
        if (voice[i] >= 0 && heard[i].end > 0.0f) {
            HuAudFXStop(voice[i]);
        }
        voice[i] = -2;
    }
}

static void SoundRun(float t)
{
    int i;

    for (i = 0; i < HEARD_NUM; i++) {
        float k = heard[i].in > 0.0f ? Step(t, heard[i].t - 1.0f, heard[i].t + heard[i].in) : 1.0f;
        s16 vol;

        if (voice[i] == -2 || t < heard[i].t) {
            continue;
        }
        if (heard[i].end > 0.0f) {
            k *= 1.0f - Step(t, heard[i].end - FADE_OUT, heard[i].end);
        }
        vol = (s16)(heard[i].vol * k);
        if (voice[i] == -1) {
            voice[i] = HuAudFXPlayVolPan(heard[i].se, vol, (s16)(64.0f + 40.0f * heard[i].side));
            voiceVol[i] = vol;
            if (voice[i] < 0) {
                voice[i] = -2;
            } else {
                mp6_se_speed_set(voice[i], heard[i].speed);
            }
        } else if (heard[i].end > 0.0f && t >= heard[i].end) {
            HuAudFXStop(voice[i]);
            voice[i] = -2;
        } else if (abs(vol - voiceVol[i]) >= 2) {
            HuAudFXVolSet(voice[i], vol);
            voiceVol[i] = vol;
        } else if (heard[i].end <= 0.0f && t > heard[i].t + heard[i].in) {
            voice[i] = -2; /* it goes on by itself */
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
    iceT = -T_CRACK;
    iceF = FALSE;
    Dim(0.0f);
    GodPut();
    PiecesSet();
    for (i = 0; i < HEARD_NUM; i++) {
        voice[i] = -1;
    }
    ModelsDisp((1ULL << god) | (sky >= 0 ? 1ULL << sky : 0), TRUE);
    SheetGrow(TRUE);
    CameraPut(0.0f);
    memset(&s, 0, sizeof(s));
    s.lamp = 1.0f;
    for (i = 0; i <= ticks; i++) {
        float t = (float)i * TICKS / (float)ticks, up, lit, shown;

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

        s.wake = Mix(0.82f, 1.7f, Step(t, 10.0f, T_DARK)) - 1.15f * Step(t, T_DARK, T_EYES); /* then it is smaller: it stays below his eyes */
        s.lamp = t < T_DARK ? 1.0f - dark : lit;
        s.fold = Step(t, T_DARK, T_BREAK);
        PiecesPut(&s, t);
        StagesSceneSet(&s);

        iceT = t - T_CRACK;
        ModelsDisp(falls & info->nightModels, iceT < ICE_LOOSE); /* from then on its plates are drawn instead: ice.c */
        Drop(falls & info->foldSinks, t, T_DROP, 0.85f); /* gone before his eyes open: they would shine through it */
        Drop(ground, t, T_BREAK, 0.34f);
        SlabsPut(t);

        /* He: only his eyes at first, over the altar. */
        rise = Mix(90.0f, 0.0f, up) - 130.0f * (Step(t, T_RISE + 120.0f, T_RISE + 235.0f) - Step(t, T_RISE + 235.0f, T_RISE + 340.0f));
        lean = -3000.0f * (1.0f - Step(t, T_EYES + 60.0f, T_RISE + 235.0f)) + 500.0f * Step(t, T_LOOK - 40.0f, T_LOOK + 110.0f);
        nod = 5.0f * Step(t, T_LOOK - 40.0f, T_LOOK + 60.0f);
        tip = -7.0f * Step(t, T_LOOK + 74.0f, T_LOOK + 124.0f);
        GodPut();
        for (k = 0; k < armNum; k++) {
            float a = T_BREAK + 50.0f + 16.0f * (float)k, side = k % 2 ? 1.0f : -1.0f, b = T_CATCH + 9.0f * (float)k;
            float under = 1.0f - Step(t, b + 20.0f, b + 150.0f), load = 60.0f * sinf(AWAKEN_PI * Clamp((t - b) / 60.0f, 0.0f, 1.0f));

            /* up from the deep to below the town; they give a little as the islands land on them, then lift them */
            arm[k]->mesh.base.pos.x = -side * 520.0f * under;
            arm[k]->mesh.base.pos.z = 900.0f * under;
            arm[k]->mesh.base.pos.y = -5200.0f * (1.0f - Step(t, a, b)) - 520.0f * under - load;
        }
        /* How bright his face is in the end, whatever the dark over the picture takes away: just there as he breaks through. */
        shown = 0.095f + 0.21f * Step(t, T_RISE + 60.0f, T_BREAK + 40.0f) + 0.43f * Step(t, T_CATCH, T_LOOK);
        Dim(Clamp(shown / Mix(1.0f, 0.11f, dark), 0.0f, 1.0f));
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
            Jolt(cue[done].jolt);
            if (cue[done].event != NULL) {
                mp6_event_post("board.awaken", GwSystem.turnNo, cue[done].event);
            }
            done++;
        }
        SoundRun(t);
        if (t < T_DARK) {
            Jolt(9.0f * Step(t, 20.0f, T_DARK)); /* a tremble that grows */
        } else if (t > T_BREAK && t < T_CATCH) {
            Jolt(46.0f * (1.0f - Step(t, T_BREAK + 60.0f, T_CATCH)));
        }
        if (jolt > 1.0f) {
            mbCameraShakeSet(2, jolt);
        }
        jolt *= 0.91f;
        HuPrcVSleep();
    }
    SoundStop();
    mbWipeDissolveFadeOut(); /* the turn fades in from this picture */
    ModelsY(falls | isles, 0.0f);
    SheetGrow(FALSE);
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
    mbObjPosSet(models[god], 0.0f, BREATH * sinf(0.45f * seconds), 0.0f);
    for (k = 0; k < armNum; k++) {
        arm[k]->mesh.base.pos.y = ARM_SWAY * sinf(0.4f * seconds + 1.7f * (float)k);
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
    eyeMdl = darkMdl = mistMdl = iceMdl = -1;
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
        iceMdl = Hook(IceHook, 6);
        eyeMdl = Hook(EyesDraw, 7);
        SheetFind();
        if (AwakenTest()) {
            mbev_TurnStartSet(AwakenTestTurn);
        } else {
            mbev_NextTimeSet(AwakenNight);
        }
    }
}
