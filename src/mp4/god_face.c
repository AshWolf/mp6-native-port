/* The god's eyes (god_face.h). The awakening scene (mp4/boards/custom/awaken.c) and the closing ceremony share them. */
#include "dolphin.h"
#include <math.h>

#include "god_face.h"

#define EYE_PI 3.14159265f
#define EYE_X 595.0f    /* from the middle of his mask to each side (awaken.py: SIZE, EYE) */
#define EYE_Y 430.0f    /* up */
#define EYE_Z 640.0f    /* and just before it */
#define EYE_W 350.0f    /* half a socket */
#define EYE_H 710.0f

static float Mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

static void Vertex(float x, float y, const float *rgb, float k)
{
    GXPosition3f32(x, y, GOD_FACE_Z + EYE_Z);
    GXColor4u8((u8)(rgb[0] * k), (u8)(rgb[1] * k), (u8)(rgb[2] * k), 255);
}

/* The light round an eye, brightest in the middle. */
static void Halo(float x, float y, float rx, float ry, const float *rgb, float k)
{
    int ring, i, e;

    for (ring = 0; ring < 6; ring++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
        for (i = 0; i <= 32; i++) {
            float a = 2.0f * EYE_PI * (float)i / 32.0f;

            for (e = 0; e < 2; e++) {
                float r = (float)(ring + e) / 6.0f;

                Vertex(x + cosf(a) * rx * r, y + sinf(a) * ry * r, rgb, k * (1.0f - r) * (1.0f - r));
            }
        }
        GXEnd();
    }
}

/* A disc, narrowed by its lids, or bent up into a smile. */
static void Eye(float x, float y, float rx, float ry, const GODFACE *f, const float *rgb, float k)
{
    float open = 0.03f + 0.97f * f->lid;
    int i, e;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
    for (i = 0; i <= 32; i++) {
        float u = -cosf(EYE_PI * (float)i / 32.0f), c = sqrtf(u * u < 1.0f ? 1.0f - u * u : 0.0f);
        float top = Mix(c * open, 1.02f * c - 0.5f, f->smile), bottom = Mix(-c * open, 0.60f * c - 0.5f, f->smile);

        for (e = 0; e < 2; e++) {
            Vertex(x + u * rx, y + (e ? bottom : top) * ry, rgb, k);
        }
    }
    GXEnd();
}

void GodEyesDraw(Mtx mtx, const GODFACE *f)
{
    static const float cold[2][3] = { { 60.0f, 150.0f, 140.0f }, { 196.0f, 255.0f, 238.0f } };
    static const float gold[2][3] = { { 190.0f, 104.0f, 34.0f }, { 255.0f, 214.0f, 128.0f } };
    float halo[3], core[3], glow = f->glow > 1.0f ? 1.0f : f->glow;
    int side, c, i;

    if (glow <= 0.01f) {
        return;
    }
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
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
    for (c = 0; c < 3; c++) {
        halo[c] = Mix(cold[0][c], gold[0][c], f->warm);
        core[c] = Mix(cold[1][c], gold[1][c], f->warm);
    }
    for (side = -1; side <= 1; side += 2) {
        float x = GOD_FACE_X + side * EYE_X + f->lookX * EYE_W * 0.30f, y = GOD_FACE_Y + EYE_Y + f->lookY * EYE_H * 0.32f;

        Halo(x, y, 620.0f, 680.0f * (0.45f + 0.55f * f->lid), halo, glow);
        for (i = 0; i < 4; i++) { /* the edge is soft */
            float r = (1.0f - 0.045f * (float)i) * (1.0f + 0.22f * f->smile);

            Eye(x, y, 196.0f * r, 330.0f * r, f, core, 0.32f * glow);
        }
    }
}
