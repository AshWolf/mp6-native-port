#include "REL/nomath.h"
#include "REL/m706Dll.h"

typedef struct M706ShadowWork_s {
    M706_SHADOW *list[40]; /* 0x00 */
    float sinT[12]; /* 0xA0 */
    float cosT[12]; /* 0xD0 */
} M706_SHADOWWORK;

typedef struct M706Trail_s {
    s32 head; /* 0x000 */
    float alpha[80]; /* 0x004 */
    HuVecF posA[80]; /* 0x144 */
    HuVecF posB[80]; /* 0x504 */
} M706_TRAIL;

void fn_1_D6AC(OMOBJMAN *objman);
void fn_1_D76C(void);
void fn_1_D770(OMOBJ *obj);
void fn_1_D7A8(OMOBJ *obj);
void fn_1_D8B4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_DA30(OMOBJ *obj);
void fn_1_DB6C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_DE40(OMOBJ *obj);
void fn_1_DEEC(OMOBJ *obj);
void fn_1_DFC4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E6A8(OMOBJ *obj);
void fn_1_E90C(OMOBJ *obj);
void fn_1_EF38(HU3D_MODEL *model, Mtx *mtx);
void fn_1_F4AC(HuVecF *pos, HuVecF *vel);
void fn_1_F570(s32 num, float range, HuVecF *center);
void fn_1_F890(M706_SHADOW *shadow);
void fn_1_F920(s32 no, HuVecF *pos, float angle, float alpha);

extern OMOBJ *lbl_1_bss_AA8;
extern OMOBJMAN *lbl_1_bss_AAC;

void fn_1_D6AC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;
    lbl_1_bss_AAC = objman;
    obj = omAddObjEx(lbl_1_bss_AAC, 16, 9, 0, -1, fn_1_D770);
    lbl_1_bss_AA8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_D7A8(obj);
    fn_1_DA30(obj);
    fn_1_DE40(obj);
    fn_1_E6A8(obj);
}

void fn_1_D76C(void)
{
}

void fn_1_D770(OMOBJ *obj)
{
    fn_1_DEEC(obj);
    fn_1_E90C(obj);
}

void fn_1_D7A8(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x55001F), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 240);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_D8B4);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_D8B4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 alpha;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 96;
                data->scale = 100.0 + 30.0 * M706_RANDF();
            case 1:
                VECAdd(&data->pos, &data->accel, &data->pos);
                VECScale(&data->accel, &data->accel, 0.99f);
                alpha = data->color.a;
                alpha -= 3;
                if (alpha <= 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_DA30(OMOBJ *obj)
{
    float angle;
    s32 i;
    M706_SHADOWWORK *work;
    HU3D_MODEL *model;
    s16 mdlId;
    mdlId = Hu3DHookFuncCreate(fn_1_DB6C);
    obj->mdlId[1] = mdlId;
    Hu3DModelLayerSet(mdlId, 1);
    model = &Hu3DData[mdlId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M706_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 12; i++, angle += 30.0f) {
        work->sinT[i] = sin(M_PI * angle / 180.0);
        work->cosT[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_DB6C(HU3D_MODEL *model, Mtx *mtx)
{
    M706_SHADOW *shadow;
    s32 j;
    M706_SHADOWWORK *work;
    float *sinT;
    float *cosT;
    s32 i;
    float radius;
    float x;
    float z;
    float x2;
    float z2;
    Mtx m;
    work = model->hookData;
    sinT = work->sinT;
    cosT = work->cosT;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 40; i++) {
        shadow = work->list[i];
        if (shadow != NULL && shadow->active) {
            radius = shadow->radius;
            MTXTrans(m, shadow->pos->x, shadow->pos->y, shadow->pos->z);
            MTXConcat(*mtx, m, m);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 14);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x8080);
            for (j = 0; j < 12; j++) {
                z = radius * cosT[j];
                x = radius * sinT[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x8008);
            }
            z2 = cosT[0] * radius;
            x2 = sinT[0] * radius;
            GXPosition3f32(x2, 0.0f, z2);
            GXColor1u32(0x8008);
        }
    }
}

void fn_1_DE40(OMOBJ *obj)
{
    s32 i;
    s32 mdlId;
    HU3D_MODEL *model;
    M706_TRAIL *trail;
    for (i = 0; i < 6; i++) {
        mdlId = Hu3DHookFuncCreate(fn_1_DFC4);
        obj->mdlId[i + 2] = mdlId;
        Hu3DModelLayerSet(mdlId, 1);
        model = &Hu3DData[mdlId];
        trail = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_TRAIL), HU_MEMNUM_OVL);
        model->hookData = trail;
        memset(trail, 0, sizeof(M706_TRAIL));
    }
}

void fn_1_DEEC(OMOBJ *obj)
{
    M706_TRAIL *trail;
    s32 j;
    s32 i;
    HU3D_MODEL *model;
    s32 mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = obj->mdlId[i + 2];
        model = &Hu3DData[mdlId];
        trail = model->hookData;
        for (j = 0; j < 80; j++) {
            trail->alpha[j] -= 1.0 / 79.0;
            if (trail->alpha[j] < 0.0) {
                trail->alpha[j] = 0.0f;
            }
        }
    }
}

void fn_1_DFC4(HU3D_MODEL *model, Mtx *mtx)
{
    HuVecF mid1;
    HuVecF mid2;
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    HuVecF *mid1p;
    HuVecF *mid2p;
    M706_TRAIL *trail;
    s32 j;
    HuVecF *p0;
    HuVecF *p0b;
    HuVecF *p1;
    HuVecF *p1b;
    s32 idx;
    s32 n;
    s32 i;
    s32 k;
    GXColor *c0p;
    GXColor *c1p;
    GXColor *c2p;
    GXColor *c3p;
    float a;
    float scaleA;
    float scaleB;
    trail = model->hookData;
    mid1p = &mid1;
    mid2p = &mid2;
    scaleA = 10.0f;
    scaleB = 50.0f;
    c0 = 0xFF00;
    c1 = 0xFF00;
    c2 = c0;
    c3 = c1;
    c0p = (GXColor *)&c0;
    c1p = (GXColor *)&c1;
    c2p = (GXColor *)&c2;
    c3p = (GXColor *)&c3;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    n = 0;
    idx = trail->head - 1;
    j = idx;
    trail->alpha[trail->head] = 0.0f;
    for (i = 0; i < 80; i++, idx--) {
        if (idx < 0) {
            idx = 79;
        }
        if (trail->alpha[idx] > 0.0) {
            n++;
        } else if (n >= 2) {
            GXBegin(GX_QUADS, GX_VTXFMT0, (u16)((n - 1) * 4 * 2));
            for (k = 0; k < n - 1; k++) {
                if (j < 0) {
                    j = 79;
                }
                a = trail->alpha[j];
                c0p->a = a * scaleA;
                c1p->a = a * scaleB;
                p0 = &trail->posA[j];
                p0b = &trail->posB[j];
                mid1p->x = 0.5 * (p0->x + p0b->x);
                mid1p->y = 0.5 * (p0->y + p0b->y);
                mid1p->z = 0.5 * (p0->z + p0b->z);
                j--;
                if (j < 0) {
                    j = 79;
                }
                a = trail->alpha[j];
                c2p->a = a * scaleA;
                c3p->a = a * scaleB;
                p1 = &trail->posA[j];
                p1b = &trail->posB[j];
                mid2p->x = 0.5 * (p1->x + p1b->x);
                mid2p->y = 0.5 * (p1->y + p1b->y);
                mid2p->z = 0.5 * (p1->z + p1b->z);
                GXPosition3f32(p0->x, p0->y, p0->z);
                GXColor1u32(c0);
                GXPosition3f32(mid1p->x, mid1p->y, mid1p->z);
                GXColor1u32(c1);
                GXPosition3f32(mid2p->x, mid2p->y, mid2p->z);
                GXColor1u32(c3);
                GXPosition3f32(p1->x, p1->y, p1->z);
                GXColor1u32(c2);
                GXPosition3f32(mid1p->x, mid1p->y, mid1p->z);
                GXColor1u32(c1);
                GXPosition3f32(p0b->x, p0b->y, p0b->z);
                GXColor1u32(c0);
                GXPosition3f32(p1b->x, p1b->y, p1b->z);
                GXColor1u32(c2);
                GXPosition3f32(mid2p->x, mid2p->y, mid2p->z);
                GXColor1u32(c3);
            }
            n = 0;
            j = idx - 1;
            break;
        }
    }
}

typedef struct M706SnowPart_s {
    s32 active; /* 0x00 */
    s32 timer; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF vel; /* 0x14 */
} M706_SNOWPART;

typedef struct M706SnowWork_s {
    M706_SNOWPART part[40]; /* 0x000 */
    float time; /* 0x500 */
    float rate; /* 0x504 */
} M706_SNOWWORK;

HuVecF lbl_1_data_1460 = { 0.0f, 0.0f, -1000.0f };
HuVecF lbl_1_data_146C[5] = {
    { 0.0f, 15.0f, 0.0f },
    { 14.265855f, 4.635255f, 0.0f },
    { 8.816775f, -12.135255f, 0.0f },
    { -8.816775f, -12.135255f, 0.0f },
    { -14.265855f, 4.635255f, 0.0f },
};

void fn_1_E6A8(OMOBJ *obj)
{
    M706_SNOWPART *p;
    HuVecF *pos;
    HuVecF *vel;
    M706_SNOWWORK *work;
    s32 i;
    s16 mdlId;
    HU3D_MODEL *model;
    mdlId = Hu3DHookFuncCreate(fn_1_EF38);
    obj->mdlId[8] = mdlId;
    Hu3DModelLayerSet(mdlId, 7);
    model = &Hu3DData[mdlId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_SNOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M706_SNOWWORK));
    work->rate = 0.35f;
    for (p = work->part, i = 0; i < 13; i++, p++) {
        p->active = 1;
        p->timer = 10;
        pos = &p->pos;
        vel = &p->vel;
        pos->x = 300.0 * M706_RANDS();
        pos->y = 100.0 + 1000.0 * M706_RANDF();
        pos->z = 300.0 * M706_RANDS();
        vel->x = 0.0f;
        vel->y = -(3.0 * M706_RANDF());
        vel->z = 0.0f;
    }
}

void fn_1_E90C(OMOBJ *obj)
{
    HuVecF *pos;
    M706_SNOWPART *p;
    HuVecF *vel;
    M706_SNOWWORK *work;
    s32 i;
    s32 num;
    s32 created;
    HU3D_MODEL *model;
    s32 alive;
    s16 mdlId;
    float ratio;
    mdlId = obj->mdlId[8];
    model = &Hu3DData[mdlId];
    work = model->hookData;
    p = work->part;
    num = 0;
    created = 0;
    alive = 0;
    if ((work->rate += 0.00025) > 1.0) {
        work->rate = 1.0f;
    }
    work->time += 3.0;
    for (i = 0; i < 40; i++, p++) {
        if (p->active) {
            num++;
        }
    }
    ratio = num / 40.0f;
    for (p = work->part, i = 0; i < 40; i++, p++) {
        pos = &p->pos;
        vel = &p->vel;
        if (!p->active) {
            if (created > 2 || ratio > work->rate) {
                continue;
            }
            p->active = 1;
            p->timer = 10;
            pos->x = 300.0 * M706_RANDS();
            pos->y = 1000.0f;
            pos->z = 300.0 * M706_RANDS();
            vel->x = 5.0 * M706_RANDS();
            vel->y = -(5.0 * M706_RANDF()) - 5.0;
            vel->z = 5.0 * M706_RANDS();
            created++;
        }
        if (pos->y < -200.0 || pos->y > 1110.0) {
            p->active = 0;
            continue;
        }
        if (--p->timer == 0) {
            p->timer = 4;
            if (pos->y > 500.0) {
                vel->x *= 0.99f;
                vel->y *= 0.999f;
                vel->z *= 0.99f;
            } else {
                vel->x += 0.1 * M706_RANDS();
                vel->y += 0.2 * M706_RANDS() - 0.1;
                vel->z += 0.1 * M706_RANDS();
            }
        }
        VECAdd(pos, vel, pos);
        if (pos->x > 300.0) {
            pos->x -= 600.0;
        }
        if (pos->x < -300.0) {
            pos->x += 600.0;
        }
        if (pos->z > 300.0) {
            pos->z -= 600.0;
        }
        if (pos->z < -300.0) {
            pos->z += 600.0;
        }
        alive++;
    }
}

void fn_1_EF38(HU3D_MODEL *model, Mtx *mtx)
{
    HuVecF *pos;
    u32 colEdge;
    M706_SNOWPART *p;
    M706_SNOWWORK *work;
    s32 i;
    u32 colCenter;
    float x;
    float y;
    float z;
    float ox;
    float oz;
    HuVecF star[5];
    Mtx rot;
    Mtx inv;
    HuVecF cam;
    work = model->hookData;
    colCenter = 0xFFFFFFFF;
    colEdge = 0xFFFFFF00;
    MTXInverse(*mtx, inv);
    MTXMultVec(inv, &lbl_1_data_1460, &cam);
    cam.x -= fmodf(cam.x, 600);
    cam.z -= fmodf(cam.z, 600);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    MTXRotRad(rot, 'z', 0.017453292f * work->time);
    MTXMultVecArray(rot, lbl_1_data_146C, star, 5);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (oz = -500.0f; oz < 500.0; oz += 600.0) {
        for (ox = -750.0f; ox < 750.0; ox += 600.0) {
            for (i = 0, p = work->part; i < 40; i++, p++) {
                if (!p->active) {
                    continue;
                }
                pos = &p->pos;
                x = ox + (pos->x + cam.x);
                y = pos->y;
                z = oz + (pos->z + cam.z);
                GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 7);
                GXPosition3f32(x, y, z);
                GXColor1u32(colCenter);
                GXPosition3f32(x + star[0].x, y + star[0].y, z + star[0].z);
                GXColor1u32(colEdge);
                GXPosition3f32(x + star[1].x, y + star[1].y, z + star[1].z);
                GXColor1u32(colEdge);
                GXPosition3f32(x + star[2].x, y + star[2].y, z + star[2].z);
                GXColor1u32(colEdge);
                GXPosition3f32(x + star[3].x, y + star[3].y, z + star[3].z);
                GXColor1u32(colEdge);
                GXPosition3f32(x + star[4].x, y + star[4].y, z + star[4].z);
                GXColor1u32(colEdge);
                GXPosition3f32(x + star[0].x, y + star[0].y, z + star[0].z);
                GXColor1u32(colEdge);
            }
        }
    }
}

static inline void M706EffAdd(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s16 mdlId;
    obj = lbl_1_bss_AA8;
    mdlId = obj->mdlId[0];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}

void fn_1_F4AC(HuVecF *pos, HuVecF *vel)
{
    M706EffAdd(pos, vel);
}

void fn_1_F570(s32 num, float range, HuVecF *center)
{
    s32 i;
    HuVecF pos;
    HuVecF vel;
    for (i = 0; i < num; i++) {
        pos.x = center->x + range * M706_RANDS();
        pos.y = 10.0 + (center->y + 20.0 * M706_RANDF());
        pos.z = center->z + range * M706_RANDS();
        vel.x = 3.0 * M706_RANDS();
        vel.y = 2.0 + 3.0 * M706_RANDF();
        vel.z = 3.0 * M706_RANDS();
        M706EffAdd(&pos, &vel);
    }
}

void fn_1_F890(M706_SHADOW *shadow)
{
    M706_SHADOW **list;
    s32 i;
    OMOBJ *obj;
    HU3D_MODEL *model;
    s16 mdlId;
    M706_SHADOWWORK *work;
    obj = lbl_1_bss_AA8;
    mdlId = obj->mdlId[1];
    model = &Hu3DData[mdlId];
    work = model->hookData;
    for (list = work->list, i = 0; i < 40; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}

void fn_1_F920(s32 no, HuVecF *pos, float angle, float alpha)
{
    M706_TRAIL *trail;
    HuVecF *p;
    OMOBJ *obj;
    HU3D_MODEL *model;
    s16 mdlId;
    float radius;
    float dx;
    float dz;
    obj = lbl_1_bss_AA8;
    mdlId = obj->mdlId[no + 2];
    model = &Hu3DData[mdlId];
    trail = model->hookData;
    radius = 40.0f;
    trail->alpha[trail->head] = alpha;
    angle += 90.0;
    dx = radius * sin(M_PI * angle / 180.0);
    dz = radius * cos(M_PI * angle / 180.0);
    p = &trail->posA[trail->head];
    p->x = pos->x + dx;
    p->y = pos->y;
    p->z = pos->z + dz;
    p = &trail->posB[trail->head];
    p->x = pos->x - dx;
    p->y = pos->y;
    p->z = pos->z - dz;
    trail->head++;
    if (trail->head >= 80) {
        trail->head = 0;
    }
}
