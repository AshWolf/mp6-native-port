#include "REL/m713dll.h"

/* Shadows under the chimneys and the ball, puffs of smoke, and the smoke
   rings that players jump over (each ring has a bar, M713_PUFF, that
   collides with them). */

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

M713_PTMF lbl_1_data_220 = { 0, -1, fn_1_E77C };
M713_PTMF lbl_1_data_22C = { 0, -1, fn_1_E7CC };
M713_PTMF lbl_1_data_238 = { 0, -1, fn_1_E77C };
M713_PTMF lbl_1_data_244 = { 0, -1, fn_1_E918 };
M713_PTMF lbl_1_data_250 = { 0, -1, fn_1_E77C };
M713_PTMF lbl_1_data_25C = { 0, -1, fn_1_FC18 };
M713_PTMF lbl_1_data_288 = { 0, -1, fn_1_FCAC };
M713_PTMF lbl_1_data_294 = { 0, -1, fn_1_FC18 };
void *lbl_1_data_2A0[3] = { NULL, NULL, fn_1_F3D4 };
void *lbl_1_data_2AC[3] = { NULL, NULL, fn_1_E178 };

/* The shadow's color and the smoke ring's color. */
const GXColor lbl_1_rodata_90C = { 0, 0, 0x40, 0x80 };
const u8 lbl_1_rodata_944[4] = { 0x50, 0x50, 0xB4, 0xA0 };

static inline void M713_ShadowAnimSet(M713_SHADOW *this, ANIMDATA *anim)
{
    this->anim = anim;
}

static inline void M713_ColObjCtor(void *this)
{
    memset(this, 0, 4);
}

static inline void M713_ColObjDtor(void *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
}

static inline void M713_ColmanAdd(M713_COLOBJ *col)
{
    M713_COLOBJ *obj = col;
    M713_COLMAN *colman = lbl_1_bss_0.colman;

    if (colman->num < 50) {
        colman->col[colman->num++] = obj;
    }
}

static inline void M713_SmokeInit(M713_SMOKE *this)
{
    ((void (*)(M713_SMOKE *))this->vtbl->func[0])(this);
}

static inline void M713_SmokeStateSet(M713_SMOKE *this, M713_PTMF func)
{
    this->state = func;
}

static inline void M713_PuffStateSet(M713_PUFF *this, M713_PTMF func)
{
    this->state = func;
}

static inline void M713_PuffScaleSet(M713_PUFF *this, float scale)
{
    this->scale = scale;
}

static inline void M713_PuffLenSet(M713_PUFF *this, float len)
{
    this->len = len;
}

static inline void M713_PuffTpSet(M713_PUFF *this, float tpLvl)
{
    this->tpLvl = tpLvl;
}

static inline void M713_PuffActiveSet(M713_PUFF *this, u8 active)
{
    this->active = active;
}

static inline void M713_RingAnimSet(M713_RING *this, ANIMDATA *anim)
{
    this->anim = anim;
}

static inline M713_RING *M713_RingDtor(M713_RING *this, s16 del)
{
    if (this) {
        this->particle->work = NULL;
        Hu3DModelKill(this->mdlId);
        omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

M713_SHADOW *fn_1_D0C0(M713_SHADOW *this, ANIMDATA *anim, HuVecF *pos)
{
    fn_1_4F4(&this->base);
    M713_ShadowAnimSet(this, anim);
    this->mode = 0;
    this->pos = *pos;
    this->scale = 1.0f;
    this->tpLvl = 1.0f;
    this->mdlId = Hu3DHookFuncCreate(fn_1_D1F0);
    this->model = &Hu3DData[this->mdlId];
    this->model->hookData = this;
    Hu3DModelLayerSet(this->mdlId, 2);
    return this;
}

M713_SHADOW *fn_1_D18C(M713_SHADOW *this, s16 del)
{
    if (this) {
        Hu3DModelKill(this->mdlId);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

void fn_1_D1EC(M713_SHADOW *this) { }

void fn_1_D1F0(HU3D_MODEL *model, Mtx *mtx)
{
    M713_SHADOW *this = model->hookData;

    fn_1_D234(this, mtx);
}

void fn_1_D234(M713_SHADOW *this, Mtx *mtx)
{
    Mtx m;

    if (this->mode != 0) {
        PSMTXTrans(m, this->pos.x, this->pos.y, this->pos.z);
        mtxScaleCat(m, this->scale, this->scale, this->scale);
        mtxRotCat(m, this->rot.x, this->rot.y, this->rot.z);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
        HuSprTexLoad(this->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        switch (this->mode) {
            case 1:
                fn_1_D328(this);
                break;
            case 2:
                fn_1_D774(this);
                break;
        }
    }
}

/* A dark oval under the object. */
void fn_1_D328(M713_SHADOW *this)
{
    GXColor color;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    color = lbl_1_rodata_90C;
    color.a = color.a * this->tpLvl;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-this->size, 0.0f, 0.6f * -this->size);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(this->size, 0.0f, 0.6f * -this->size);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(this->size, 0.0f, 0.6f * this->size);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-this->size, 0.0f, 0.6f * this->size);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
}

/* A glow on the ground. */
void fn_1_D774(M713_SHADOW *this)
{
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-this->size, 0.0f, -this->size);
    GXColor4u8(0, 0, 0, 0xD0);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(this->size, 0.0f, -this->size);
    GXColor4u8(0, 0, 0, 0xD0);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(this->size, 0.0f, this->size);
    GXColor4u8(0, 0, 0, 0xD0);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-this->size, 0.0f, this->size);
    GXColor4u8(0, 0, 0, 0xD0);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

/* A burst of smoke from a chimney. */
M713_RING *fn_1_DBC4(M713_RING *this, ANIMDATA *anim, HuVecF pos)
{
    fn_1_4F4(&this->base);
    M713_RingAnimSet(this, anim);
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x67, 0, 0, -1, fn_1_DD50);
    this->base.obj->work[0] = (u32)this;
    this->mdlId = Hu3DParticleCreate(this->anim, 0x20);
    this->particle = Hu3DData[this->mdlId].hookData;
    this->particle->work = this;
    Hu3DParticleBlendModeSet(this->mdlId, 0);
    Hu3DModelPosSetV(this->mdlId, &pos);
    Hu3DModelLayerSet(this->mdlId, 5);
    Hu3DParticleScaleSet(this->mdlId, 0.0f);
    Hu3DParticleTPLvlSet(this->mdlId, 0.0f);
    Hu3DParticleHookSet(this->mdlId, fn_1_DE08);
    return this;
}

M713_RING *fn_1_DCD0(M713_RING *this, s16 del)
{
    return M713_RingDtor(this, del);
}

void fn_1_DD50(OMOBJ *obj)
{
    M713_RING *this = (M713_RING *)obj->work[0];

    fn_1_DD8C(this);
}

void fn_1_DD8C(M713_RING *this)
{
    if (this->particle->dataCnt < 0) {
        M713_RingDtor(this, 1);
    }
}

void fn_1_DE08(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *data2;
    s32 alpha;
    s32 num;
    float angle;

    end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            angle = -M_PI + 2 * M_PI * frandf();
            data->vel.x = cos(angle);
            data->vel.y = 0.0f;
            data->vel.z = sin(angle);
            data->pos.x = 100.0f * data->vel.x;
            data->pos.y = 50.0f;
            data->pos.z = 100.0f * data->vel.z;
            data->vel.x *= 10.0f;
            data->vel.z *= 10.0f;
            data->color.a = 0x40;
            data->scale = 100.0f;
        }
    }
    num = 0;
    for (data2 = particle->data; data2 != end; data2++) {
        if (data2->scale <= 0.0f) {
            continue;
        }
        PSVECAdd(&data2->vel, &data2->pos, &data2->pos);
        data2->vel.x *= 0.95f;
        data2->vel.y += 0.2f;
        data2->vel.z *= 0.95f;
        alpha = data2->color.a;
        alpha -= 2;
        if (alpha < 0) {
            alpha = 0;
            data2->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data2->color.a = alpha;
        num++;
    }
    particle->emitCnt = (s16)num;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

M713_SMOKE *fn_1_E034(M713_SMOKE *this, s16 no, s16 mdlId)
{
    M713_PUFF *puff;

    fn_1_4F4(&this->base);
    M713_ColObjCtor(&this->colActive);
    this->vtbl = (M713_VTBL *)lbl_1_data_2AC;
    this->no = no;
    this->puff = NULL;
    M713_SmokeInit(this);
    puff = fn_1_A4EC(sizeof(M713_PUFF));
    if (puff) {
        puff = fn_1_F284(puff, no, mdlId);
    }
    this->puff = puff;
    return this;
}

M713_SMOKE *fn_1_E0E8(M713_SMOKE *this, s16 del)
{
    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_2AC;
        fn_1_F338(this->puff, 1);
        Hu3DLLightKill(this->mdlId, this->lightId);
        Hu3DModelKill(this->mdlId);
        M713_ColObjDtor(&this->colActive, 0);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

void fn_1_E178(M713_SMOKE *this)
{
    s32 i;
    s32 j;
    HuVecF p;

    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x68, 0, 0, -1, fn_1_E620);
    this->base.obj->work[0] = (u32)this;
    this->mdlId = Hu3DHookFuncCreate(fn_1_EC80);
    this->model = &Hu3DData[this->mdlId];
    this->model->hookData = this;
    Hu3DModelLayerSet(this->mdlId, 3);
    this->lightId = Hu3DLLightCreate(this->mdlId, 0.0f, 0.0f, 500.0f, 0.0f, 1.0f, -0.4f, 0xFF, 0xFF, 0xFF);
    Hu3DLLightInfinitytSet(this->mdlId, this->lightId);
    Hu3DLLightStaticSet(this->mdlId, this->lightId, TRUE);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 16; j++) {
            p.x = -30.000002f + 60.000004f * frandf();
            p.y = -30.000002f + 60.000004f * frandf();
            p.z = 0.0f;
            if (j == 0 || j == 15) {
                p.y = 0.0f;
            }
            ((float *)&this->pts[i][j])[0] = p.x;
            ((float *)&this->pts[i][j])[1] = p.y;
            ((float *)&this->pts[i][j])[2] = p.z;
        }
    }
    this->basePos.x = 0.0f;
    this->basePos.y = 80.0f;
    this->basePos.z = 0.0f;
    this->rot.x = this->rot.y = this->rot.z = 0.0f;
    this->rotSpeed = 0.0f;
    this->time = 0;
    this->timer = 0;
    this->dur = 180;
    this->scale = 0.0f;
    this->ofs = 0.0f;
    this->color.r = lbl_1_rodata_944[0];
    this->color.g = lbl_1_rodata_944[1];
    this->color.b = lbl_1_rodata_944[2];
    this->color.a = lbl_1_rodata_944[3];
    this->unk450 = 0.0f;
    this->unk454 = 0;
    this->tpLvl = 1.0f;
    this->unk464 = 0;
    this->startF = this->drawF = 0;
    M713_SmokeStateSet(this, lbl_1_data_220);
}

/* Starts the ring growing out of its chimney. */
void fn_1_E4DC(M713_SMOKE *this)
{
    HuVecF p;
    float angle;
    float scale;
    float ofs;

    this->startF = 1;
    angle = 0.0f;
    this->scale = 2.0 * (7.2f * sin(angle));
    this->ofs = 100.0 * (-7.2f * cos(angle));
    p = this->basePos;
    p.x += this->ofs;
    p.y = 0.0f;
    this->pos.x = p.x;
    this->pos.y = p.y;
    this->pos.z = p.z;
    scale = this->scale;
    M713_PuffScaleSet(this->puff, scale);
    ofs = this->ofs;
    M713_PuffLenSet(this->puff, ofs);
}

void fn_1_E620(OMOBJ *obj)
{
    M713_SMOKE *this = (M713_SMOKE *)obj->work[0];

    fn_1_E65C(this);
}

void fn_1_E65C(M713_SMOKE *this)
{
    HuVecF p;
    Mtx trans;
    Mtx rot;
    float back;

    if (fn_1_FD40(&this->state)) {
        ((void (*)(M713_SMOKE *))this->state.func)((M713_SMOKE *)((u8 *)this + this->state.thisOfs));
    }
    this->rot.z += this->rotSpeed;
    back = 720.0f;
    PSMTXTrans(trans, this->basePos.x + this->ofs, this->basePos.y, this->basePos.z - back);
    PSMTXRotRad(rot, 'y', 0.017453292f * this->rot.y);
    PSMTXConcat(trans, rot, this->mtx);
    p = this->basePos;
    p.x += this->ofs;
    p.y = 0.0f;
    this->pos.x = p.x;
    this->pos.y = p.y;
    this->pos.z = p.z;
    this->time++;
}

void fn_1_E77C(M713_SMOKE *this)
{
    if (this->startF == 1) {
        M713_SmokeStateSet(this, lbl_1_data_22C);
    }
}

void fn_1_E7CC(M713_SMOKE *this)
{
    s32 sec;

    switch (MgSeqModeGet()) {
        default:
            this->startF = 0;
            M713_SmokeStateSet(this, lbl_1_data_238);
            break;
        case 2:
        case 5:
            if (++this->timer > 20) {
                sec = (u32)MgSeqTimerValueGet() / 60;
                if (sec >= 20) {
                    this->dur = 160;
                } else if (sec >= 10) {
                    this->dur = 140;
                } else if (sec >= 0) {
                    this->dur = 120;
                }
                this->timer = 0;
                M713_PuffActiveSet(this->puff, 1);
                this->colActive = 1;
                M713_SmokeStateSet(this, lbl_1_data_244);
            }
            break;
    }
}

/* The ring grows, moves out and fades. */
void fn_1_E918(M713_SMOKE *this)
{
    float angle;
    float scale;
    float ofs;

    angle = M_PI * ((180.0f * this->timer) / this->dur) / 180.0;
    this->scale = 2.0 * (7.2f * sin(angle));
    this->ofs = 100.0 * (-7.2f * cos(angle));
    this->drawF = 1;
    scale = this->scale;
    M713_PuffScaleSet(this->puff, scale);
    ofs = this->ofs;
    M713_PuffLenSet(this->puff, ofs);
    if (this->timer >= this->dur) {
        this->timer = 0;
        this->startF = 0;
        M713_PuffActiveSet(this->puff, 0);
        this->colActive = 0;
        M713_SmokeStateSet(this, lbl_1_data_250);
    } else {
        this->timer++;
        switch (MgSeqModeGet()) {
            case 2:
            case 3:
            case 5:
                break;
            default:
                fn_1_EB40(this);
                break;
        }
    }
}

void fn_1_EB3C(M713_SMOKE *this) { }

void fn_1_EB40(M713_SMOKE *this)
{
    this->tpLvl -= 0.02f;
    M713_PuffTpSet(this->puff, this->tpLvl);
    if (!(this->tpLvl > 0.0f)) {
        this->tpLvl = 0.0f;
        M713_PuffTpSet(this->puff, this->tpLvl);
    }
}

void fn_1_EBD4(M713_SMOKE *this, HuVecF *pos)
{
    this->basePos.x = pos->x;
    this->basePos.y = pos->y;
    this->basePos.z = pos->z;
}

void fn_1_EBF0(M713_SMOKE *this, float speed)
{
    this->rotSpeed = speed;
}

void fn_1_EBF8(M713_SMOKE *this, HuVecF *rot)
{
    this->rot.x = rot->x;
    this->rot.y = rot->y;
    this->rot.z = rot->z;
    if (this->puff) {
        fn_1_F5C8(this->puff, rot);
    }
}

void fn_1_EC5C(M713_SMOKE *this, GXColor *color)
{
    this->color = *color;
}

void fn_1_EC80(HU3D_MODEL *model, Mtx *mtx)
{
    M713_SMOKE *this = model->hookData;

    fn_1_ECC4(this, mtx);
}

/* Draws the ring as five wavy line strips that scroll. */
void fn_1_ECC4(M713_SMOKE *this, Mtx *mtx)
{
    Mtx rotY;
    Mtx rotZ;
    Mtx trans;
    GXColor color;
    HuVecF p;
    s32 n;
    s32 i;
    s32 j;
    u32 k;

    if (this->drawF == 1) {
        this->drawF = 0;
        PSMTXRotRad(rotZ, 'z', 0.017453292f * this->rot.z);
        PSMTXRotRad(rotY, 'y', 0.017453292f * this->rot.y);
        PSMTXTrans(trans, this->basePos.x, this->basePos.y, this->basePos.z);
        PSMTXConcat(*mtx, trans, trans);
        PSMTXConcat(trans, rotY, rotY);
        PSMTXConcat(rotY, rotZ, rotZ);
        GXLoadPosMtxImm(rotZ, GX_PNMTX0);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumTexGens(0);
        color = this->color;
        color.a = color.a * this->tpLvl;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetLineWidth(0x18, GX_TO_ZERO);
        n = (s32)(this->scale / 0.96f) + 1;
        n %= 17;
        if (n < 2) {
            n = 2;
        }
        for (i = 0; i < 5; i++) {
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, n);
            p.x = ((float *)&this->pts[i][0])[0];
            p.y = ((float *)&this->pts[i][0])[1];
            p.z = ((float *)&this->pts[i][0])[2];
            p.z = 100.0f * -this->scale / 2;
            GXPosition3f32(p.x + this->ofs, p.y, p.z);
            for (j = 0; j < n - 2; j++) {
                k = (j + (this->time >> 1)) % (n - 2) + 1;
                p.x = ((float *)&this->pts[i][k])[0];
            p.y = ((float *)&this->pts[i][k])[1];
            p.z = ((float *)&this->pts[i][k])[2];
                p.z = 100.0f * (0.96f * (j + 1)) - 100.0f * this->scale / 2;
                GXPosition3f32(p.x + this->ofs, p.y, p.z);
            }
            p.x = ((float *)&this->pts[i][15])[0];
            p.y = ((float *)&this->pts[i][15])[1];
            p.z = ((float *)&this->pts[i][15])[2];
            p.z = 100.0f * this->scale / 2;
            GXPosition3f32(p.x + this->ofs, p.y, p.z);
            GXEnd();
        }
    }
}

M713_PUFF *fn_1_F284(M713_PUFF *this, s16 no, s16 mdlId)
{
    fn_1_4F4(&this->base);
    M713_ColObjCtor(&this->col);
    this->vtbl = (M713_VTBL *)lbl_1_data_2A0;
    this->active = 0;
    this->scale = 0.0f;
    this->len = 0.0f;
    this->tpLvl = 1.0f;
    this->no = no;
    this->srcMdl = mdlId;
    ((void (*)(M713_PUFF *))this->vtbl->func[0])(this);
    return this;
}

M713_PUFF *fn_1_F338(M713_PUFF *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_2A0;
        for (i = 0; i < 2; i++) {
            Hu3DModelKill(this->mdlId[i]);
        }
        M713_ColObjDtor(&this->col, 0);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

void fn_1_F3D4(M713_PUFF *this)
{
    s32 i;
    M713_COLOBJ *col;

    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x69, 0, 0, -1, fn_1_FB64);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 2; i++) {
        this->mdlId[i] = Hu3DModelLink(this->srcMdl);
        Hu3DModelAttrSet(this->mdlId[i], 0x40000001);
        Hu3DModelAttrReset(this->mdlId[i], 1);
        Hu3DModelLayerSet(this->mdlId[i], 2);
    }
    this->rot.x = this->rot.y = this->rot.z = 0.0f;
    {
        s16 group[5] = { 0x10, 0x20, 0x40, 0x80, 0x100 };

        this->col.active = 0;
        this->col.group = (s16)group[this->no];
        this->col.type = 1;
        this->col.mask = 0;
        this->col.hit = 0;
        this->col.pos.x = this->col.pos.y = this->col.pos.z = 0.0f;
        this->col.end.x = this->col.end.y = this->col.end.z = 0.0f;
    }
    col = (M713_COLOBJ *)this;
    if (col) {
        col = (M713_COLOBJ *)((u8 *)col + 8);
    }
    M713_ColmanAdd(col);
    M713_PuffStateSet(this, lbl_1_data_25C);
}

void fn_1_F5C8(M713_PUFF *this, HuVecF *rot)
{
    this->rot.x = rot->x;
    this->rot.y = rot->y;
    this->rot.z = rot->z;
}

/* Puts the two ends of the bar where the ring meets the ground. */
void fn_1_F5E4(M713_PUFF *this)
{
    float dir[2] = { -1.0f, 1.0f };
    float r;
    float len;
    s32 seg;
    float sx;
    float cz;
    float ox;
    float oz;
    float x;
    float z;
    s32 i;

    r = 100.0f * this->scale / 2;
    len = 0.97f * this->len;
    seg = (s32)this->rot.y / 45;
    sx = r * sin(this->rot.y * M_PI / 180.0);
    cz = r * cos(this->rot.y * M_PI / 180.0);
    switch (seg) {
        case 0:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 1:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 2:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 3:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * -sin(this->rot.y * M_PI / 180.0);
            break;
        case 4:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 5:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 6:
            ox = len * cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
        case 7:
            ox = len * -cos(this->rot.y * M_PI / 180.0);
            oz = len * sin(this->rot.y * M_PI / 180.0);
            break;
    }
    for (i = 0; i < 2; i++) {
        x = sx * dir[i] - ox;
        z = cz * dir[i] - oz;
        Hu3DModelPosSet(this->mdlId[i], x, 80.0f, z);
        (&this->col.pos)[i].x = x;
        (&this->col.pos)[i].y = 60.000004f;
        (&this->col.pos)[i].z = z;
    }
}

void fn_1_FB64(OMOBJ *obj)
{
    M713_PUFF *this = (M713_PUFF *)obj->work[0];

    fn_1_FBA0(this);
}

void fn_1_FBA0(M713_PUFF *this)
{
    if (fn_1_FD40(&this->state)) {
        ((void (*)(M713_PUFF *))this->state.func)((M713_PUFF *)((u8 *)this + this->state.thisOfs));
    }
    if (1.0f != this->tpLvl) {
        Hu3DModelTPLvlSet(this->mdlId[0], this->tpLvl);
        Hu3DModelTPLvlSet(this->mdlId[1], this->tpLvl);
    }
}

/* The bar is off. */
void fn_1_FC18(M713_PUFF *this)
{
    if (this->active == 1) {
        fn_1_F5E4(this);
        M713_PuffStateSet(this, lbl_1_data_288);
    }
    this->col.active = 0;
    Hu3DModelAttrSet(this->mdlId[0], 1);
    Hu3DModelAttrSet(this->mdlId[1], 1);
}

/* The bar is on and follows the ring. */
void fn_1_FCAC(M713_PUFF *this)
{
    if (this->active == 0) {
        M713_PuffStateSet(this, lbl_1_data_294);
    }
    fn_1_F5E4(this);
    this->col.active = 1;
    Hu3DModelAttrReset(this->mdlId[0], 1);
    Hu3DModelAttrReset(this->mdlId[1], 1);
}
