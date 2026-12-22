/* math.h is kept out: its sqrtf static doubles are not in sub.c's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/m780Dll.h"
#include "humath.h"

M780_RAIN lbl_1_bss_37C[5];
s32 lbl_1_bss_378;

HU3D_MODEL_HOOK lbl_1_data_780 = fn_1_7274;

static inline float RandRange(float range)
{
    return range * (frandf() - 0.5);
}

void fn_1_60D4(M780_BOX *box)
{
    float minX = box->min.x;
    float maxX = box->max.x;
    float minY = box->min.y;
    float maxY = box->max.y;
    float minZ = box->min.z;
    float maxZ = box->max.z;
    s32 face[6][4] = {
        { 3, 2, 1, 0 },
        { 0, 1, 5, 4 },
        { 1, 2, 6, 5 },
        { 2, 3, 7, 6 },
        { 3, 0, 4, 7 },
        { 4, 5, 6, 7 },
    };
    HuVecF vtx[8];
    s32 i;
    s32 j;

    vtx[0].x = minX;
    vtx[0].y = minY;
    vtx[0].z = minZ;
    vtx[1].x = maxX;
    vtx[1].y = minY;
    vtx[1].z = minZ;
    vtx[2].x = maxX;
    vtx[2].y = minY;
    vtx[2].z = maxZ;
    vtx[3].x = minX;
    vtx[3].y = minY;
    vtx[3].z = maxZ;
    vtx[4].x = minX;
    vtx[4].y = maxY;
    vtx[4].z = minZ;
    vtx[5].x = maxX;
    vtx[5].y = maxY;
    vtx[5].z = minZ;
    vtx[6].x = maxX;
    vtx[6].y = maxY;
    vtx[6].z = maxZ;
    vtx[7].x = minX;
    vtx[7].y = maxY;
    vtx[7].z = maxZ;
    for (i = 0; i < 6; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32(vtx[face[i][j]].x, vtx[face[i][j]].y, vtx[face[i][j]].z);
            GXColor4u8(0, 0, 255, 32);
        }
    }
}

void fn_1_6328(s16 no, M780_RAINDROP *drop)
{
    float speed = (1.0f / 60.0f) * lbl_1_bss_37C[no].speed;
    HuVecF size;
    HuVecF center;

    size.x = lbl_1_bss_37C[no].max.x - lbl_1_bss_37C[no].min.x;
    size.y = lbl_1_bss_37C[no].max.y - lbl_1_bss_37C[no].min.y;
    size.z = lbl_1_bss_37C[no].max.z - lbl_1_bss_37C[no].min.z;
    center.x = (lbl_1_bss_37C[no].max.x + lbl_1_bss_37C[no].min.x) / 2.0;
    center.y = (lbl_1_bss_37C[no].max.y + lbl_1_bss_37C[no].min.y) / 2.0;
    center.z = (lbl_1_bss_37C[no].max.z + lbl_1_bss_37C[no].min.z) / 2.0;
    drop->pos.x = center.x + RandRange(size.x);
    drop->pos.y = center.y + RandRange(size.y);
    drop->pos.z = center.z + RandRange(size.z);
    drop->vel.x = speed * lbl_1_bss_37C[no].windX * frandf();
    drop->vel.y = -speed;
    drop->vel.z = speed * lbl_1_bss_37C[no].windZ * frandf();
}

s32 fn_1_6674(s16 no, HuVecF *pos)
{
    return (lbl_1_bss_37C[no].min.x <= pos->x && pos->x <= lbl_1_bss_37C[no].max.x)
        && (lbl_1_bss_37C[no].min.y <= pos->y && pos->y <= lbl_1_bss_37C[no].max.y)
        && (lbl_1_bss_37C[no].min.z <= pos->z && pos->z <= lbl_1_bss_37C[no].max.z);
}

s16 fn_1_67DC(M780_RAIN *param)
{
    s32 i;

    if (lbl_1_bss_378 == 5) {
        OSReport("RainEffect_Init error : raineffect_disp == M780_RAINEFFECT_DISP_MAX\n");
        return -1;
    }
    lbl_1_bss_37C[lbl_1_bss_378] = *param;
    lbl_1_bss_37C[lbl_1_bss_378].drop = HuMemDirectMallocNum(HEAP_HEAP, lbl_1_bss_37C[lbl_1_bss_378].num * sizeof(M780_RAINDROP), HU_MEMNUM_OVL);
    for (i = 0; i < lbl_1_bss_37C[lbl_1_bss_378].num; i++) {
        fn_1_6328(lbl_1_bss_378, &lbl_1_bss_37C[lbl_1_bss_378].drop[i]);
    }
    return lbl_1_bss_378++;
}

void fn_1_6CF4(s16 no)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_37C[no].num; i++) {
        PSVECAdd(&lbl_1_bss_37C[no].drop[i].pos, &lbl_1_bss_37C[no].drop[i].vel, &lbl_1_bss_37C[no].drop[i].pos);
        if (!fn_1_6674(no, &lbl_1_bss_37C[no].drop[i].pos)) {
            fn_1_6328(no, &lbl_1_bss_37C[no].drop[i]);
        }
    }
}

void fn_1_7274(HU3D_MODEL *model, Mtx *mtx)
{
    s32 i;
    s32 j;
    HuVecF start;
    HuVecF pos;
    float x;
    float y;
    float z;
    float ofs;
    float ofs2;

    for (i = 0; i < 5; i++) {
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetLineWidth(lbl_1_bss_37C[i].width * 0.16666666666666666, GX_TO_ZERO);
        for (j = 0; j < lbl_1_bss_37C[i].num; j++) {
            pos = lbl_1_bss_37C[i].drop[j].pos;
            start = pos;
            PSVECAdd(&pos, &lbl_1_bss_37C[i].drop[j].vel, &pos);
            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            GXPosition3f32(start.x, start.y, start.z);
            GXColor4u8(255, 255, 255, 0);
            GXPosition3f32(pos.x, pos.y, pos.z);
            GXColor4u8(255, 255, 255, 127);
            if (lbl_1_bss_37C[i].splash && pos.y <= lbl_1_bss_37C[i].min.y) {
                x = (start.x + pos.x) / 2.0f;
                y = lbl_1_bss_37C[i].min.y + 1.0;
                z = (start.z + pos.z) / 2.0f;
                ofs = 20.0f;
                ofs2 = 14.142136f;
                GXBegin(GX_LINESTRIP, GX_VTXFMT0, 8);
                GXPosition3f32(x + ofs, y, z);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x + ofs2, y, z - ofs2);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x, y, z - ofs);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x - ofs2, y, z - ofs2);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x - ofs, y, z);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x - ofs2, y, z + ofs2);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x, y, z + ofs);
                GXColor4u8(255, 255, 255, 128);
                GXPosition3f32(x + ofs2, y, z + ofs2);
                GXColor4u8(255, 255, 255, 128);
            }
        }
    }
}

HU3D_PARMAN_PARAM lbl_1_data_7D0[3] __attribute__((aligned(8))) = {
    { 60, 0, 0.5f, 0.0f, 15.0f, { 0.0f, -0.05f, 0.0f }, 10.0f, 1.0f, 200.0f, 1.02f, 1,
        { { 64, 64, 64, 192 } }, { { 64, 64, 64, 0 } } },
    { 60, 0, 5.0f, 0.0f, 20.0f, { 0.0f, -0.5f, 0.0f }, 50.0f, 0.8f, 20.0f, 0.95f, 1,
        { { 128, 128, 128, 128 } }, { { 128, 128, 128, 0 } } },
    { 30, 0, 5.0f, 10.0f, 30.0f, { 0.0f, -0.3f, 0.0f }, 10.0f, 1.0f, 75.0f, 1.0f, 4,
        { { 255, 255, 255, 128 }, { 192, 192, 192, 128 }, { 128, 128, 128, 128 }, { 64, 64, 64, 128 } },
        { { 255, 255, 255, 0 }, { 192, 192, 192, 0 }, { 128, 128, 128, 0 }, { 64, 64, 64, 0 } } },
};

HU3D_PARMANID fn_1_7910(s32 type)
{
    HU3D_PARMANID parManId = 0;

    switch (type) {
        case 0:
            parManId = Hu3DParManCreate(HuSprAnimDataRead(DATA_MAKE_NUM(0x9E, 0x2D)), 300, &lbl_1_data_7D0[0]);
            break;
        case 1:
            parManId = Hu3DParManCreate(HuSprAnimDataRead(DATA_MAKE_NUM(0x9E, 0x2F)), 300, &lbl_1_data_7D0[1]);
            break;
        case 2:
            parManId = Hu3DParManCreate(HuSprAnimDataRead(DATA_MAKE_NUM(0x9E, 0x2E)), 300, &lbl_1_data_7D0[2]);
            break;
    }
    Hu3DParManAttrSet(parManId, 0x109);
    if (type == 2) {
        Hu3DParManAttrSet(parManId, 0x60);
    }
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
    Hu3DParManLayerSet(parManId, 4);
    switch (type) {
        case 0:
            Hu3DParManVecSet(parManId, 0.0f, 1.0f, -6.0f);
            break;
        case 1:
            Hu3DParManVecSet(parManId, 0.0f, 1.0f, -1.0f);
            break;
        case 2:
            Hu3DParManVecSet(parManId, 0.0f, 1.0f, -6.0f);
            break;
    }
    return parManId;
}

void fn_1_7B18(HU3D_PARMANID parManId, float x, float y, float z)
{
    Hu3DParManPosSet(parManId, x, y, z);
    Hu3DParManAttrReset(parManId, 1);
}

void fn_1_7B6C(HU3D_PARMANID parManId)
{
    Hu3DParManAttrSet(parManId, 1);
}
