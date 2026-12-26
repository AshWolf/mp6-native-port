/* The ice over the deep, breaking because somebody comes up through it (awaken.c).
 *
 * He presses from below at one point. Cracks run out from there in three bursts, his cold light in them. Then the sheet
 * is no longer whole: near him its plates are pushed up and tip outwards, come free one after another and fall, and
 * further and further out the rest follows.
 *
 * The plates are cut here: points strewn round the place where he presses, close together there and far apart further
 * out, each with the ice that is nearest to it, their edges bent out of the straight. They lie on the flat board like
 * all the rest and are bent with it, but point by point here rather than by the graphics card: so a plate that has come
 * free keeps its shape, and falls down the picture rather than along the board.
 *
 * Until ICE_LOOSE the board's own ice is still there and only the cracks are drawn on it; from then on it must be hidden. */
#include "dolphin.h"
#include "game/board/object.h"
#include "game/hu3d.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "ice.h"
#include "mp6_world_bend.h"

#define ICE_PI 3.14159265f
#define ICE_Y -90.0f                      /* chrismouth: WATER */
#define BOX_X -3600.0f                    /* the sheet and its picture: build_board.py, ICE_BOX */
#define BOX_Z -5400.0f
#define BOX_SIZE 9000.0f
#define PLATES 128
#define RIM 72                            /* points round a plate */
#define THICK 58.0f
#define FALLEN 170.0f                     /* ticks from coming free to out of sight */

typedef struct {
    float x, z;                           /* its middle */
    float away;                           /* from where he presses */
    float loose;                          /* the tick it comes free */
    BOOL sinksF;                          /* on this side of the altar, under the town: it only sinks */
    float luck[4];                        /* 0..1 */
    int num;
    float rim[RIM][2];
    float seen[RIM];                      /* the tick a crack gets to that point of its edge */
} PLATE;

typedef struct {
    HuVecF p;
    float light;
} SPOT;

static PLATE plate[PLATES];
static int plateNum;
static HuVec2f press;
static GXTexObj pictureObj;
static BOOL pictureF;

static float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

static float Step(float t, float a, float b)
{
    float u = Clamp((t - a) / (b - a), 0.0f, 1.0f);

    return u * u * (3.0f - 2.0f * u);
}

/* The same number for the same place, 0..1. */
static float Luck(float x, float z)
{
    float v = sinf(x * 12.9898f + z * 78.233f) * 43758.547f;

    return v - floorf(v);
}

/* Ice does not break along straight lines. Both plates at an edge get the same bends. */
static void Crooked(float x, float z, float *out)
{
    float k = Clamp((BOX_SIZE * 0.5f - fabsf(x - BOX_X - BOX_SIZE * 0.5f)) / 200.0f, 0.0f, 1.0f);

    out[0] = x + k * (30.0f * sinf(0.0137f * z + 2.1f * sinf(0.0071f * x)) + 13.0f * sinf(0.047f * z + 0.021f * x));
    out[1] = z + k * (30.0f * sinf(0.0121f * x + 1.7f * sinf(0.0083f * z) + 1.0f) + 13.0f * sinf(0.043f * x - 0.019f * z + 2.0f));
}

/* When a crack gets that far. Three bursts, each with a groan (awaken.c, heard); some edges wait for a later one. */
static float Reach(float away, float luck)
{
    static const float key[][2] = { { 0.0f, 0.0f }, { 14.0f, 420.0f }, { 45.0f, 480.0f }, { 62.0f, 1050.0f }, { 95.0f, 1150.0f }, { 112.0f, 1900.0f }, { ICE_LOOSE, 2100.0f }, { ICE_LOOSE + 44.0f, 6500.0f }, { ICE_LOOSE + 60.0f, 12000.0f } };
    int i;

    away = away * (1.0f + 0.5f * luck) + (luck > 0.55f ? 500.0f * luck : 0.0f);
    for (i = 1; i < (int)(sizeof(key) / sizeof(key[0])) - 1 && away > key[i][1]; i++) {
    }
    return key[i - 1][0] + (key[i][0] - key[i - 1][0]) * (away - key[i - 1][1]) / (key[i][1] - key[i - 1][1]);
}

/* What is nearer to a than to b, of the polygon. */
static int Cut(float (*p)[2], int n, const float *a, const float *b)
{
    static float q[RIM][2];
    float nx = b[0] - a[0], nz = b[1] - a[1], c = 0.5f * (nx * (a[0] + b[0]) + nz * (a[1] + b[1]));
    int i, m = 0;

    for (i = 0; i < n && m < RIM - 2; i++) {
        const float *u = p[i], *v = p[(i + 1) % n];
        float du = nx * u[0] + nz * u[1] - c, dv = nx * v[0] + nz * v[1] - c;

        if (du <= 0.0f) {
            q[m][0] = u[0];
            q[m++][1] = u[1];
        }
        if ((du < 0.0f && dv > 0.0f) || (du > 0.0f && dv < 0.0f)) {
            float k = du / (du - dv);

            q[m][0] = u[0] + (v[0] - u[0]) * k;
            q[m++][1] = u[1] + (v[1] - u[1]) * k;
        }
    }
    memcpy(p, q, m * sizeof(q[0]));
    return m;
}

static void PlatesCut(void)
{
    static const float ring[][2] = { { 0.0f, 1.0f }, { 230.0f, 5.0f }, { 470.0f, 8.0f }, { 760.0f, 11.0f }, { 1120.0f, 13.0f }, { 1580.0f, 14.0f }, { 2200.0f, 14.0f }, { 3000.0f, 14.0f }, { 4000.0f, 14.0f }, { 5300.0f, 14.0f }, { 6800.0f, 14.0f } };
    static float seed[PLATES][2], p[RIM][2];
    int num = 0, i, k, n;

    for (i = 0; i < (int)(sizeof(ring) / sizeof(ring[0])); i++) {
        for (k = 0; k < (int)ring[i][1] && num < PLATES; k++) {
            float u = Luck((float)i, (float)k), v = Luck((float)k + 7.0f, (float)i);
            float a = 2.0f * ICE_PI * ((float)k + 0.75f * u + 0.37f * (float)i) / ring[i][1], r = ring[i][0] * (0.86f + 0.3f * v);

            seed[num][0] = press.x + cosf(a) * r + (i == 0 ? 40.0f : 0.0f);
            seed[num][1] = press.y + sinf(a) * r;
            if (seed[num][0] > BOX_X && seed[num][0] < BOX_X + BOX_SIZE && seed[num][1] > BOX_Z && seed[num][1] < BOX_Z + BOX_SIZE) {
                num++;
            }
        }
    }
    plateNum = 0;
    for (i = 0; i < num; i++) {
        PLATE *o = &plate[plateNum];
        float area = 0.0f, longest;
        int e;

        p[0][0] = p[3][0] = BOX_X;
        p[1][0] = p[2][0] = BOX_X + BOX_SIZE;
        p[0][1] = p[1][1] = BOX_Z;
        p[2][1] = p[3][1] = BOX_Z + BOX_SIZE;
        for (n = 4, k = 0; k < num && n > 2; k++) {
            if (k != i) {
                n = Cut(p, n, seed[i], seed[k]);
            }
        }
        if (n < 3) {
            continue;
        }
        o->x = o->z = 0.0f;
        for (k = 0; k < n; k++) {
            const float *a = p[k], *b = p[(k + 1) % n];
            float c = a[0] * b[1] - a[1] * b[0];

            area += c;
            o->x += (a[0] + b[0]) * c / 3.0f;
            o->z += (a[1] + b[1]) * c / 3.0f;
        }
        if (fabsf(area) < 200.0f) {
            continue;
        }
        o->x /= area;
        o->z /= area;
        o->away = hypotf(o->x - press.x, o->z - press.y);
        longest = o->away < 1500.0f ? 85.0f : 190.0f;
        o->sinksF = o->z > press.y + 1000.0f;
        o->num = 0;
        for (k = 0; k < n; k++) { /* the edges in short pieces; an edge is cut alike from both sides, as only its length and ends count */
            const float *a = p[k], *b = p[(k + 1) % n];
            float len = hypotf(b[0] - a[0], b[1] - a[1]), mx = floorf(0.05f * (a[0] + b[0]) + 0.5f), mz = floorf(0.05f * (a[1] + b[1]) + 0.5f);
            int parts = (int)(len / longest) + 1;

            for (e = 0; e < parts && o->num < RIM; e++) {
                float u = (float)e / (float)parts, x = a[0] + (b[0] - a[0]) * u, z = a[1] + (b[1] - a[1]) * u;

                Crooked(x, z, o->rim[o->num]);
                o->seen[o->num] = Reach(hypotf(x - press.x, z - press.y), Luck(mx, mz));
                o->num++;
            }
        }
        for (k = 0; k < 4; k++) {
            o->luck[k] = Luck((float)i + 0.5f, (float)k + 3.0f);
        }
        o->loose = ICE_LOOSE + 20.0f + 44.0f * Clamp(o->away / 1300.0f, 0.0f, 1.0f) + 60.0f * Clamp((o->away - 1300.0f) / 3500.0f, 0.0f, 1.0f) + 26.0f * o->luck[0];
        plateNum++;
    }
}

/* The picture on the sheet, from the night's own model. */
static void PictureFind(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum)
{
    int m, i;

    pictureF = FALSE;
    for (m = 0; m < modelNum && m < 64 && !pictureF; m++) {
        HSF_DATA *hsf = info->nightModels & (1ULL << m) ? Hu3DData[mbObjModelIDGet(modelMdl[m])].hsf : NULL;

        for (i = 0; hsf != NULL && i < hsf->bitmapNum; i++) {
            HSF_BITMAP *b = &hsf->bitmap[i];
            int fmt = b->dataFmt == HSF_BMPFMT_CMPR ? GX_TF_CMPR : b->dataFmt == HSF_BMPFMT_RGB565 ? GX_TF_RGB565 : b->dataFmt == HSF_BMPFMT_RGB5A3 ? GX_TF_RGB5A3 : b->dataFmt == HSF_BMPFMT_RGBA8 ? GX_TF_RGBA8 : -1;

            if (fmt >= 0 && strncmp(b->name, "ice", 3) == 0) {
                GXInitTexObj(&pictureObj, b->data, b->sizeX, b->sizeY, fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
                pictureF = TRUE;
                break;
            }
        }
    }
}

void IceMake(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum, float x, float z)
{
    press.x = x;
    press.y = z;
    PlatesCut();
    PictureFind(info, modelMdl, modelNum);
    OSReport("[AWAKEN] the ice: pressed at %.0f %.0f, %d plates, picture %d\n", x, z, plateNum, pictureF);
}

static void Begin(Mtx view, BOOL picture, BOOL addF)
{
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    if (picture) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXLoadTexObj(&pictureObj, GX_TEXMAP0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    } else {
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, addF ? GX_BL_ONE : GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, !addF);
    GXSetCullMode(GX_CULL_NONE);
}

static void Put(const HuVecF *p, const float *rgb, float k, float a)
{
    GXPosition3f32(p->x, p->y, p->z);
    GXColor4u8((u8)Clamp(rgb[0] * k, 0.0f, 255.0f), (u8)Clamp(rgb[1] * k, 0.0f, 255.0f), (u8)Clamp(rgb[2] * k, 0.0f, 255.0f), (u8)(255.0f * Clamp(a, 0.0f, 1.0f)));
}

static void PutPicture(const HuVecF *p, const float *rgb, float k, float a, float x, float z)
{
    Put(p, rgb, k, a);
    if (pictureF) {
        GXTexCoord2f32((x - BOX_X) / BOX_SIZE, (z - BOX_Z) / BOX_SIZE);
    }
}

static void Bent(float x, float y, float z, HuVecF *out)
{
    out->x = x;
    out->y = y;
    out->z = z;
    mp6_world_bend_point(&out->x, &out->y, &out->z);
}

/* Where a plate is by now: what turns about its middle, and where that is. */
static BOOL PlatePose(const PLATE *o, float t, HuVecF *mid, HuVecF *up, Mtx out)
{
    HuVecF out1, axis, to;
    float near = o->sinksF ? 0.0f : Clamp(1.0f - o->away / 1500.0f, 0.0f, 1.0f), u = t - o->loose, push, tip;

    Bent(o->x, ICE_Y, o->z, mid);
    Bent(o->x, ICE_Y + 20.0f, o->z, up);
    PSVECSubtract(up, mid, up);
    PSVECNormalize(up, up);
    Bent(o->x + (o->x - press.x) * 20.0f / (o->away + 1.0f), ICE_Y, o->z + (o->z - press.y) * 20.0f / (o->away + 1.0f), &out1);
    PSVECSubtract(&out1, mid, &out1); /* away from him */
    PSVECNormalize(&out1, &out1);
    PSVECCrossProduct(up, &out1, &axis);
    axis.x += 0.5f * (o->luck[1] - 0.5f) * up->x + 0.6f * (o->luck[2] - 0.5f) * out1.x;
    axis.y += 0.5f * (o->luck[1] - 0.5f) * up->y + 0.6f * (o->luck[2] - 0.5f) * out1.y;
    axis.z += 0.5f * (o->luck[1] - 0.5f) * up->z + 0.6f * (o->luck[2] - 0.5f) * out1.z;
    PSVECNormalize(&axis, &axis);
    if (u > FALLEN) {
        return FALSE;
    }
    push = Step(t, ICE_LOOSE - 4.0f, o->loose + 6.0f); /* he comes up under it: it rises and tips outwards */
    push *= push;
    tip = (0.10f + 0.40f * near * (0.7f + 0.6f * o->luck[3])) * push;
    push *= 30.0f + 250.0f * near;
    to = *mid;
    if (o->sinksF) {
        tip *= 0.4f;
        push = u > 0.0f ? -0.34f * u * u : 0.0f;
    } else if (u > 0.0f) {
        float glide = 1.0f - expf(-u / 34.0f);

        push += (90.0f + 380.0f * near) * glide;
        tip += (0.012f + 0.016f * o->luck[3]) * u;
        to.x += out1.x * (120.0f + 260.0f * near) * glide;
        to.y += out1.y * (60.0f + 140.0f * near) * glide;
        to.z += out1.z * (120.0f + 260.0f * near) * glide;
        to.y -= 0.24f * u * u * (0.8f + 0.4f * o->luck[1]);
    }
    to.x += up->x * push;
    to.y += up->y * push;
    to.z += up->z * push;
    PSMTXRotAxisRad(out, &axis, tip);
    out[0][3] = to.x;
    out[1][3] = to.y;
    out[2][3] = to.z;
    return TRUE;
}

BOOL IceDraw(s16 hook, Mtx view, float t, float dark)
{
    static const float ice[3] = { 206.0f, 232.0f, 255.0f }, light[3] = { 92.0f, 226.0f, 204.0f };
    static const float level[3] = { 1.0f, 0.62f, 0.26f };
    static SPOT rim[2][RIM + 1];
    static Mtx pose;
    static HuVecF flat[RIM + 1][3];
    static struct { float far; int no; } order[PLATES];
    BOOL anyF = FALSE;
    int i, k, r, num = 0;

    if (t < 0.0f || plateNum == 0) {
        return FALSE;
    }
    mp6_world_bend_model(hook, 1); /* the bending is done here */
    if (t < ICE_LOOSE) { /* cracks on the board's own ice */
        float bright = 0.5f + 0.35f * Step(t, 40.0f, ICE_LOOSE);

        Begin(view, FALSE, TRUE);
        for (i = 0; i < plateNum; i++) {
            const PLATE *o = &plate[i];

            for (k = 0; k < o->num; k++) {
                int n = (k + 1) % o->num, e;
                HuVecF v;

                if (t < o->seen[k] && t < o->seen[n]) {
                    continue;
                }
                anyF = TRUE;
                GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 6);
                for (r = 0; r < 3; r++) { /* the light in the gap, and what of it gets into the ice beside it */
                    for (e = 0; e < 2; e++) {
                        const float *q = o->rim[e ? n : k];
                        float in = (r == 0 ? 0.0f : r == 1 ? 5.0f : 34.0f) / (hypotf(q[0] - o->x, q[1] - o->z) + 1.0f), age = t - o->seen[e ? n : k];

                        Bent(q[0] + (o->x - q[0]) * in, ICE_Y + 3.0f, q[1] + (o->z - q[1]) * in, &v);
                        Put(&v, light, 1.0f, (r == 0 ? 1.0f : r == 1 ? 0.42f : 0.0f) * bright * Step(age, 0.0f, 9.0f));
                    }
                }
                GXEnd();
            }
        }
        mp6_world_bend_model(hook, 0);
        return anyF;
    }
    for (i = 0; i < plateNum; i++) { /* the furthest first: one sees into them */
        HuVecF v;

        if (t - plate[i].loose > FALLEN) {
            continue;
        }
        Bent(plate[i].x, ICE_Y, plate[i].z, &v);
        PSMTXMultVec(view, &v, &v);
        for (k = num++; k > 0 && order[k - 1].far > v.z; k--) {
            order[k] = order[k - 1];
        }
        order[k].far = v.z;
        order[k].no = i;
    }
    for (i = 0; i < num; i++) {
        const PLATE *o = &plate[order[i].no];
        HuVecF mid, up, sun, top, v;
        float u = t - o->loose, near = Clamp(1.0f - o->away / 2600.0f, 0.0f, 1.0f), lit, solid, shine;

        if (!PlatePose(o, t, &mid, &up, pose)) {
            continue;
        }
        anyF = TRUE;
        for (k = 0; k <= o->num; k++) {
            const float *q = o->rim[k % o->num];

            for (r = 0; r < 3; r++) {
                Bent(o->x + (q[0] - o->x) * level[r], ICE_Y, o->z + (q[1] - o->z) * level[r], &v);
                PSVECSubtract(&v, &mid, &v);
                PSMTXMultVec(pose, &v, &flat[k][r]);
                if (r == 0) {
                    v.x -= up.x * THICK;
                    v.y -= up.y * THICK;
                    v.z -= up.z * THICK;
                    PSMTXMultVec(pose, &v, &rim[1][k].p);
                }
            }
        }
        PSMTXMultVecSR(pose, &up, &top);
        sun.x = -0.42f;
        sun.y = 0.55f;
        sun.z = 0.72f;
        lit = Clamp(top.x * sun.x + top.y * sun.y + top.z * sun.z, 0.0f, 1.0f);
        lit = (0.30f + 0.75f * lit) * (1.0f - 0.52f * dark); /* the night's last light on it: enough to see every piece fall */
        solid = 0.56f + 0.40f * Step(t, ICE_LOOSE, o->loose);
        solid *= 1.0f - Step(u, FALLEN - 60.0f, FALLEN);
        shine = 0.35f + 0.65f * near;
        shine = (shine + (0.9f - shine) * (1.0f - Step(t, ICE_LOOSE, ICE_LOOSE + 34.0f))) * (1.0f - 0.8f * Step(u, 50.0f, 150.0f)); /* his light, on the broken edges and from under it */

        Begin(view, pictureF, FALSE);
        for (r = 0; r < 2; r++) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)((o->num + 1) * 2));
            for (k = 0; k <= o->num; k++) {
                const float *q = o->rim[k % o->num];

                PutPicture(&flat[k][r], ice, lit, solid, o->x + (q[0] - o->x) * level[r], o->z + (q[1] - o->z) * level[r]);
                PutPicture(&flat[k][r + 1], ice, lit, solid, o->x + (q[0] - o->x) * level[r + 1], o->z + (q[1] - o->z) * level[r + 1]);
            }
            GXEnd();
        }
        v.x = v.y = v.z = 0.0f;
        PSMTXMultVec(pose, &v, &v);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)((o->num + 1) * 2));
        for (k = 0; k <= o->num; k++) {
            const float *q = o->rim[k % o->num];

            PutPicture(&flat[k][2], ice, lit, solid, o->x + (q[0] - o->x) * level[2], o->z + (q[1] - o->z) * level[2]);
            PutPicture(&v, ice, lit, solid, o->x, o->z);
        }
        GXEnd();

        Begin(view, FALSE, FALSE); /* its broken edge */
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)((o->num + 1) * 2));
        for (k = 0; k <= o->num; k++) {
            float g = Step(t, o->seen[k % o->num], o->seen[k % o->num] + 10.0f);

            Put(&flat[k][0], light, 0.16f + 0.55f * shine * g, solid);
            Put(&rim[1][k].p, light, 0.10f + 0.95f * shine * g, solid);
        }
        GXEnd();

        Begin(view, FALSE, TRUE); /* the light in the cracks beside it */
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)((o->num + 1) * 2));
        for (k = 0; k <= o->num; k++) {
            float g = Step(t, o->seen[k % o->num], o->seen[k % o->num] + 9.0f) * shine;
            HuVecF in;

            r = 0;
            PSVECSubtract(&flat[k][1], &flat[k][0], &in);
            PSVECScale(&in, &in, 34.0f / (PSVECMag(&in) + 1.0f));
            PSVECAdd(&flat[k][0], &in, &in);
            Put(&flat[k][0], light, 1.0f, 0.75f * g);
            Put(&in, light, 1.0f, 0.0f);
        }
        GXEnd();
    }
    mp6_world_bend_model(hook, 0);
    return anyF;
}
