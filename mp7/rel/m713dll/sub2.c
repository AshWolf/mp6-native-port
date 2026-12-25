#include "REL/m713dll.h"

/* Chimneys (lbl_1_data_210) that puff smoke rings, and the ball (lbl_1_data_204). */

#define M713_CLAMP(x, lo, hi) ((x) > (hi) ? (hi) : ((x) < (lo) ? (lo) : (x)))

float lbl_1_data_140 = 980.665f;
M713_PTMF lbl_1_data_144 = { 0, -1, fn_1_6A6C };
M713_PTMF lbl_1_data_150 = { 0, -1, fn_1_6C34 };
M713_PTMF lbl_1_data_15C = { 0, -1, fn_1_72E0 };
M713_PTMF lbl_1_data_168 = { 0, -1, fn_1_7494 };
M713_PTMF lbl_1_data_174 = { 0, -1, fn_1_6C34 };
M713_PTMF lbl_1_data_180 = { 0, -1, fn_1_6CD8 };
M713_PTMF lbl_1_data_18C = { 0, -1, fn_1_6E2C };
M713_PTMF lbl_1_data_198 = { 0, -1, fn_1_6F84 };
M713_PTMF lbl_1_data_1A4 = { 0, -1, fn_1_72E0 };
M713_PTMF lbl_1_data_1B0 = { 0, -1, fn_1_6B48 };
M713_PTMF lbl_1_data_1BC = { 0, -1, fn_1_6A6C };
M713_PTMF lbl_1_data_1C8 = { 0, -1, fn_1_7494 };
M713_PTMF lbl_1_data_1D4 = { 0, -1, fn_1_7A4C };
M713_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_7B24 };
M713_PTMF lbl_1_data_1EC = { 0, -1, fn_1_7CF0 };
M713_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_7EF0 };
void *lbl_1_data_204[3] = { NULL, NULL, fn_1_75B8 };
void *lbl_1_data_210[4] = { NULL, NULL, fn_1_6490, NULL };

float lbl_1_bss_128;

/* Sound when each chimney's lid lands, and when it puffs. */
const s32 lbl_1_rodata_690[5] = { 1374, 1375, 1376, 1377, 1378 };
const s32 lbl_1_rodata_6A4[5] = { 1379, 1380, 1381, 1382, 1383 };

static inline void M713_ColObjCtor(M713_COLOBJ *this)
{
    memset(this, 0, 4);
}

static inline void M713_ColObjDtor(M713_COLOBJ *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
}

static inline void M713_ColmanAdd(M713_COLMAN *colman, M713_COLOBJ *col)
{
    M713_COLOBJ *obj = col;

    if (colman->num < 50) {
        colman->col[colman->num++] = obj;
    }
}

static inline void M713_ShadowRotSet(M713_SHADOW *this, HuVecF rot)
{
    this->rot.x = rot.x;
    this->rot.y = rot.y;
    this->rot.z = rot.z;
}

static inline void M713_ShadowPosSet(M713_SHADOW *this, HuVecF pos)
{
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
}

static inline void M713_ShadowSizeSet(M713_SHADOW *this, float size)
{
    this->size = size;
}

static inline void M713_ShadowModeSet(M713_SHADOW *this, s16 mode)
{
    this->mode = mode;
}

static inline void M713_ShadowScaleSet(M713_SHADOW *this, float scale)
{
    this->scale = scale;
}

static inline void M713_ShadowTpSet(M713_SHADOW *this, float tpLvl)
{
    this->tpLvl = tpLvl;
}

static inline void M713_ChimneyStateSet(M713_CHIMNEY *this, M713_PTMF func)
{
    this->state = func;
}

static inline void M713_BallStateSet(M713_SUB2OBJ *this, M713_PTMF func)
{
    this->state = func;
}

M713_BASE *fn_1_620C(M713_BASE *this, s16 del)
{
    if (this && del > 0) {
        fn_1_A54C(this);
    }
    return this;
}

M713_CHIMNEY *fn_1_6258(M713_CHIMNEY *this, s16 no, s16 *mdl, s16 *mtnId, ANIMDATA **anim, HuVecF *pos)
{
    s32 i;
    s32 j;
    M713_SMOKE *smoke;

    fn_1_4F4(&this->base);
    this->vtbl = (M713_VTBL *)lbl_1_data_210;
    this->srcMdl[0] = mdl[0];
    this->srcMdl[1] = mdl[2];
    this->srcMdl[2] = mdl[3];
    this->no = no;
    this->pos = *pos;
    this->tpLvl = 1.0f;
    for (i = 0; i < 2; i++) {
        this->anim[i] = anim[i];
    }
    for (j = 0; j < 3; j++) {
        this->mtnId[j] = mtnId[j];
    }
    ((void (*)(M713_CHIMNEY *))this->vtbl->func[0])(this);
    {
        float angle[5] = { 126.0f, 198.0f, 270.0f, 342.0f, 54.0f };
        HuVecF rot;

        smoke = fn_1_A4EC(sizeof(M713_SMOKE));
        if (smoke) {
            smoke = fn_1_E034(smoke, no, mdl[1]);
        }
        this->smoke = smoke;
        rot.x = rot.y = rot.z = 0.0f;
        rot.y = angle[no];
        fn_1_EBF8(this->smoke, &rot);
    }
    return this;
}

M713_CHIMNEY *fn_1_63F0(M713_CHIMNEY *this, s16 del)
{
    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_210;
        fn_1_E0E8(this->smoke, 1);
        fn_1_D18C(this->shadow, 1);
        Hu3DLLightKill(this->mdlId[0], this->lightId);
        Hu3DModelKill(this->mdlId[0]);
        Hu3DModelKill(this->mdlId[1]);
        Hu3DModelKill(this->mdlId[2]);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

void fn_1_6490(M713_CHIMNEY *this)
{
    M713_SHADOW *shadow;

    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x66, 0, 0, -1, fn_1_6958);
    this->base.obj->work[0] = (u32)this;
    this->mdlId[0] = Hu3DModelLink(this->srcMdl[0]);
    Hu3DModelScaleSet(this->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelTPLvlSet(this->mdlId[0], this->tpLvl);
    {
        HuVecF amb = { 0.8f, 0.8f, 0.8f };

        Hu3DModelAmbSet(this->mdlId[0], amb.x, amb.y, amb.z);
    }
    Hu3DModelAttrSet(this->mdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(this->mdlId[0], 1);
    Hu3DMotionTimeSet(this->mdlId[0], 0.0f);
    Hu3DModelShadowMapSet(this->mdlId[0]);
    Hu3DModelLayerSet(this->mdlId[0], 0);
    Hu3DMotionSpeedSet(this->mdlId[0], 2.0f);
    Hu3DMotionSet(this->mdlId[0], this->mtnId[2]);
    this->time = 0.0f;
    {
        float wait[4] = { 0.0f, 2.0f, 2.0f, 4.0f };

        this->smokeSpeed = wait[this->no] + 0.5f * frandf();
    }
    this->pos.y += 100.0f;
    this->rot.x = this->rot.y = this->rot.z = 0.0f;
    this->vel.x = this->vel.y = this->vel.z = 0.0f;
    {
        float rotY[5] = { -144.0f, -72.0f, 0.0f, 72.0f, 144.0f };

        this->rot.y = rotY[this->no];
    }
    this->mdlId[1] = Hu3DModelLink(this->srcMdl[1]);
    Hu3DModelAttrSet(this->mdlId[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(this->mdlId[1], 1);
    Hu3DMotionTimeSet(this->mdlId[1], 0.0f);
    Hu3DModelRotSetV(this->mdlId[1], &this->rot);
    Hu3DModelLayerSet(this->mdlId[1], 2);
    this->mdlId[2] = Hu3DModelLink(this->srcMdl[2]);
    Hu3DModelAttrSet(this->mdlId[2], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(this->mdlId[2], 1);
    Hu3DMotionTimeSet(this->mdlId[2], 0.0f);
    Hu3DModelRotSetV(this->mdlId[2], &this->rot);
    Hu3DModelLayerSet(this->mdlId[2], 2);
    {
        HuVecF pos = { 0.0f, 1000.0f, 0.0f };
        HuVecF dir[5] = { { 0.0f, -1.0f, 1.0f }, { 1.0f, -1.0f, 0.0f }, { 0.0f, -1.0f, -1.0f }, { -1.0f, -1.0f, 0.0f }, { 0.0f, -1.0f, 1.0f } };
        GXColor color = { 0xC0, 0xC0, 0xC0, 0xFF };

        this->lightId = Hu3DLLightCreateV(this->mdlId[0], &pos, &dir[this->no], &color);
    }
    Hu3DLLightStaticSet(this->mdlId[0], this->lightId, 1);
    Hu3DLLightInfinitytSet(this->mdlId[0], this->lightId);
    {
        HuVecF pos;

        pos.x = 0.0f;
        pos.y = 110.0f;
        pos.z = -1050.0f;
        shadow = fn_1_A4EC(sizeof(M713_SHADOW));
        if (shadow) {
            shadow = fn_1_D0C0(shadow, this->anim[0], &pos);
        }
        this->shadow = shadow;
    }
    M713_ShadowRotSet(this->shadow, this->rot);
    M713_ShadowSizeSet(this->shadow, 100.0f);
    M713_ShadowModeSet(this->shadow, 1);
    M713_ChimneyStateSet(this, lbl_1_data_144);
}

void fn_1_6958(OMOBJ *obj)
{
    M713_CHIMNEY *this = (M713_CHIMNEY *)obj->work[0];

    fn_1_6994(this);
}

void fn_1_6994(M713_CHIMNEY *this)
{
    if (fn_1_FD40(&this->state)) {
        ((void (*)(M713_CHIMNEY *))this->state.func)((M713_CHIMNEY *)((u8 *)this + this->state.thisOfs));
    }
    Hu3DModelPosSetV(this->mdlId[0], &this->pos);
    Hu3DModelRotSetV(this->mdlId[0], &this->rot);
    M713_ShadowScaleSet(this->shadow, 1.0f + 0.15f * (this->pos.y / 500.0f));
    M713_ShadowTpSet(this->shadow, this->tpLvl);
}

/* Waits for the start; the first chimney opens its lid for the intro. */
void fn_1_6A6C(M713_CHIMNEY *this)
{
    if (this->no == 0 && MgSeqModeGet() == 2) {
        if (MgSeqFrameNoGet() == 245) {
            Hu3DModelAttrReset(this->mdlId[0], HU3D_MOTATTR_PAUSE);
            M713_ChimneyStateSet(this, lbl_1_data_150);
        }
    } else if (MgSeqModeGet() == 5) {
        M713_ChimneyStateSet(this, lbl_1_data_15C);
    }
}

/* Counts down to the next puff. */
void fn_1_6B48(M713_CHIMNEY *this)
{
    if (MgSeqModeGet() != 5) {
        M713_ChimneyStateSet(this, lbl_1_data_168);
    }
    if (!((this->time += 0.016666668f) < this->smokeSpeed)) {
        Hu3DMotionSpeedSet(this->mdlId[0], 2.0f);
        Hu3DModelAttrReset(this->mdlId[0], HU3D_MOTATTR_PAUSE);
        M713_ChimneyStateSet(this, lbl_1_data_174);
    }
}

/* The lid opens. */
void fn_1_6C34(M713_CHIMNEY *this)
{
    if (!(Hu3DMotionTimeGet(this->mdlId[0]) < 90.0f)) {
        float speed = 0.33333334f;

        Hu3DMotionSpeedSet(this->mdlId[0], speed);
        M713_ChimneyStateSet(this, lbl_1_data_180);
    }
}

/* The lid falls back down. */
void fn_1_6CD8(M713_CHIMNEY *this)
{
    float velY = this->vel.y;
    float dy;

    this->vel.y += 4.0f * -lbl_1_bss_128;
    dy = 0.5f * (velY + this->vel.y);
    this->pos.y += dy;
    if (!(this->pos.y > 100.0f)) {
        this->time = 0.0f;
        this->pos.y = 100.0f;
        this->vel.x = this->vel.y = this->vel.z = 0.0f;
        Hu3DMotionSpeedSet(this->mdlId[0], 1.0f);
        HuAudFXPlay(lbl_1_rodata_690[this->no]);
        M713_ChimneyStateSet(this, lbl_1_data_18C);
    }
}

/* Puffs a smoke ring. */
void fn_1_6E2C(M713_CHIMNEY *this)
{
    M713_RING *puff = fn_1_A4EC(sizeof(M713_RING));

    if (puff) {
        puff = fn_1_DBC4(puff, this->anim[1], this->pos);
    }
    fn_1_E4DC(this->smoke);
    Hu3DModelAttrReset(this->mdlId[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(this->mdlId[1], 1);
    Hu3DMotionTimeSet(this->mdlId[1], 0.0f);
    Hu3DModelAttrReset(this->mdlId[2], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(this->mdlId[2], 1);
    Hu3DMotionTimeSet(this->mdlId[2], 0.0f);
    this->time = 0.0f;
    Hu3DModelAttrReset(this->mdlId[0], HU3D_MOTATTR_PAUSE);
    HuAudFXPlay(lbl_1_rodata_6A4[this->no]);
    M713_ChimneyStateSet(this, lbl_1_data_198);
}

/* After a puff: pick the time to the next one; chimneys puff faster as time runs out. */
void fn_1_6F84(M713_CHIMNEY *this)
{
    s32 sec;
    M713_GAME *game;

    this->time += 0.016666668f;
    if (this->time > 1.0f && this->mtnId[0] != (s16)Hu3DMotionIDGet(this->mdlId[0])) {
        Hu3DMotionShiftSet(this->mdlId[0], this->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(this->mdlId[0], 0.0f);
        Hu3DMotionSpeedSet(this->mdlId[0], 1.0f);
    }
    if (!(this->time < 2.0f)) {
        sec = 0;
        if (lbl_1_bss_0.timer) {
            sec = MgTimerValueGet(lbl_1_bss_0.timer) / 60;
        }
        if (MgSeqModeGet() == 5) {
            game = lbl_1_bss_0.game;
            if (game->coopF == 0) {
                if (sec >= 20) {
                    this->smokeSpeed = 4.0f + 1.5f * frandf();
                } else if (sec >= 10) {
                    this->smokeSpeed = 2.0f + 0.5f * frandf();
                } else if (sec >= 5) {
                    this->smokeSpeed = 1.5f + 0.5f * frandf();
                }
            } else {
                if (sec >= 50) {
                    this->smokeSpeed = 5.0f + 2.0f * frandf();
                } else if (sec >= 40) {
                    this->smokeSpeed = 4.0f + 1.5f * frandf();
                } else if (sec >= 30) {
                    this->smokeSpeed = 2.5f + 0.5f * frandf();
                } else if (sec >= 25) {
                    this->smokeSpeed = 1.5f + 0.5f * frandf();
                } else if (sec >= 15) {
                    this->smokeSpeed = 0.5f + 0.5f * frandf();
                } else if (sec >= 0) {
                    this->smokeSpeed = 0.1f + 0.5f * frandf();
                }
            }
        }
        M713_ChimneyStateSet(this, lbl_1_data_1A4);
    }
}

/* The lid rises back up and closes. */
void fn_1_72E0(M713_CHIMNEY *this)
{
    this->pos.y += 15.000001f;
    if (!(this->pos.y < 600.0f)) {
        this->pos.y = 600.0f;
        this->time = 0.0f;
        Hu3DMotionShiftSet(this->mdlId[0], this->mtnId[2], 0.0f, 4.0f, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(this->mdlId[0], 0.0f);
        Hu3DModelAttrSet(this->mdlId[0], HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(this->mdlId[0], 2.0f);
        switch (MgSeqModeGet()) {
            case 5:
                M713_ChimneyStateSet(this, lbl_1_data_1B0);
                break;
            case 2:
            case 3:
                M713_ChimneyStateSet(this, lbl_1_data_1BC);
                break;
            case 4:
            default:
                M713_ChimneyStateSet(this, lbl_1_data_1C8);
                break;
        }
    }
}

void fn_1_7494(M713_CHIMNEY *this) { }

M713_SUB2OBJ *fn_1_7498(M713_SUB2OBJ *this, s16 mdl, ANIMDATA *anim)
{
    fn_1_4F4(&this->base);
    M713_ColObjCtor(&this->col);
    this->vtbl = (M713_VTBL *)lbl_1_data_204;
    this->speed = 7.0f;
    this->side = 0;
    this->srcMdl = mdl;
    this->unk96 = 0;
    this->anim = anim;
    ((void (*)(M713_SUB2OBJ *))this->vtbl->func[0])(this);
    return this;
}

M713_SUB2OBJ *fn_1_7534(M713_SUB2OBJ *this, s16 del)
{
    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_204;
        fn_1_D18C(this->shadow, 1);
        Hu3DModelKill(this->mdlId);
        M713_ColObjDtor(&this->col, 0);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

void fn_1_75B8(M713_SUB2OBJ *this)
{
    M713_SHADOW *shadow;

    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x66, 0, 0, -1, fn_1_78B4);
    this->base.obj->work[0] = (u32)this;
    this->mdlId = Hu3DModelLink(this->srcMdl);
    Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(this->mdlId, 1);
    Hu3DMotionTimeSet(this->mdlId, 0.0f);
    Hu3DModelLayerSet(this->mdlId, 2);
    this->rot.x = this->rot.y = this->rot.z = 0.0f;
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    Hu3DModelPosSetV(this->mdlId, &this->pos);
    Hu3DModelRotSetV(this->mdlId, &this->rot);
    {
        HuVecF pos;

        pos.x = 0.0f;
        pos.y = 5.0f;
        pos.z = 0.0f;
        shadow = fn_1_A4EC(sizeof(M713_SHADOW));
        if (shadow) {
            shadow = fn_1_D0C0(shadow, this->anim, &pos);
        }
        this->shadow = shadow;
    }
    M713_ShadowRotSet(this->shadow, this->rot);
    M713_ShadowSizeSet(this->shadow, 60.000004f);
    M713_ShadowPosSet(this->shadow, this->pos);
    M713_ShadowModeSet(this->shadow, 2);
    this->col.active = 1;
    this->col.group = 0x200;
    this->col.type = 0;
    this->col.mask = 0x1F0;
    this->col.hit = 0;
    this->col.end.x = 50.0f;
    this->col.pos.x = this->pos.x;
    this->col.pos.y = this->pos.y;
    this->col.pos.z = this->pos.z;
    {
        M713_COLOBJ *col = (M713_COLOBJ *)this;

        if (col) {
            col = (M713_COLOBJ *)((u8 *)col + 8);
        }
        M713_ColmanAdd(lbl_1_bss_0.colman, col);
    }
    M713_BallStateSet(this, lbl_1_data_1D4);
}

void fn_1_7870(M713_SUB2OBJ *this, s16 no)
{
    Hu3DMotionSet(this->mdlId, this->mtnId[no]);
}

void fn_1_78B4(OMOBJ *obj)
{
    M713_SUB2OBJ *this = (M713_SUB2OBJ *)obj->work[0];

    fn_1_78F0(this);
}

void fn_1_78F0(M713_SUB2OBJ *this)
{
    if (fn_1_FD40(&this->state)) {
        ((void (*)(M713_SUB2OBJ *))this->state.func)((M713_SUB2OBJ *)((u8 *)this + this->state.thisOfs));
    }
    Hu3DModelPosSet(this->mdlId, this->pos.x + 10.0f * frandf(), 75.0f + this->pos.y + 10.0f * frandf(), this->pos.z + 10.0f * frandf());
    Hu3DModelRotSetV(this->mdlId, &this->rot);
    this->col.pos.x = this->pos.x;
    this->col.pos.y = this->pos.y;
    this->col.pos.z = this->pos.z;
    {
        HuVecF pos;

        pos.x = this->pos.x;
        pos.y = 5.0f;
        pos.z = this->pos.z;
        M713_ShadowPosSet(this->shadow, pos);
    }
}

/* Waits for the game to start, then picks a random heading. */
void fn_1_7A4C(M713_SUB2OBJ *this)
{
    if (MgSeqModeGet() == 5) {
        this->move.x = 0.0f;
        this->move.y = 360.0f * frandf();
        this->move.z = 0.0f;
        this->rot.y = 360.0f - (this->move.y - 90.0f);
        fn_1_9984(&this->rot.y);
        M713_BallStateSet(this, lbl_1_data_1E0);
    }
}

void fn_1_7B20(M713_SUB2OBJ *this) { }

/* Rolls, bouncing off the edge of the roof. */
void fn_1_7B24(M713_SUB2OBJ *this)
{
    float x;
    float z;
    float dist2;

    if (MgSeqModeGet() != 5) {
        M713_BallStateSet(this, lbl_1_data_1EC);
        return;
    }
    x = this->pos.x + this->speed * cos(M_PI * this->move.y / 180.0);
    z = this->pos.z + this->speed * sin(M_PI * this->move.y / 180.0);
    dist2 = x * x + z * z;
    if (dist2 >= 476100.0f) {
        if (this->pos.x > 690.0f) {
            this->pos.x = 690.0f;
        }
        if (this->pos.z > 690.0f) {
            this->pos.z = 690.0f;
        }
        fn_1_7EF4(this);
        this->rot.y = 360.0f - (this->move.y - 90.0f);
        fn_1_9984(&this->rot.y);
    }
    this->pos.x = x;
    this->pos.z = z;
}

/* After the game: rolls back to its spot. */
void fn_1_7CF0(M713_SUB2OBJ *this)
{
    float dx;
    float dz;
    float angle;
    float dist;

    {
        float center[2] = { 0.0f, -350.0f };

        dx = center[0] - this->pos.x;
        dz = center[1] - this->pos.z;
    }
    dist = fn_1_9A24(dx, dz);
    if (dist < 10.0f) {
        this->rot.y = 0.0f;
        M713_BallStateSet(this, lbl_1_data_1F8);
    } else {
        angle = 360.0 - (180.0 * (atan2(dx, dz) / M_PI) - 90.0);
        this->pos.x += 100.0 * (0.1f * cos(M_PI * angle / 180.0));
        this->pos.z += 100.0 * (0.1f * sin(M_PI * angle / 180.0));
    }
}

void fn_1_7EF0(M713_SUB2OBJ *this) { }

/* Bounces the heading off the circular edge. */
void fn_1_7EF4(M713_SUB2OBJ *this)
{
    float angle;

    if (this->pos.x >= 0.0f) {
        if (this->pos.z >= 0.0f) {
            angle = fn_1_8C9C(180.0f, 90.0f, this->pos.x, 690);
        } else {
            angle = fn_1_8C9C(0.0f, 90.0f, this->pos.x, 690);
        }
    } else {
        if (this->pos.z >= 0.0f) {
            angle = fn_1_8C9C(0.0f, 90.0f, (float)fabs(this->pos.x), 690);
            angle = fabs(angle - 180.0f);
        } else {
            angle = fn_1_8C9C(180.0f, 90.0f, (float)fabs(this->pos.x), 690);
            angle = fabs(angle - 180.0f);
        }
    }
    if (this->pos.x >= 0.0f) {
        if (angle >= 45.0f) {
            if (this->pos.z >= 0.0f) {
                if (this->side == 1) {
                    return;
                }
            } else if (this->side == 5) {
                return;
            }
        } else {
            if (this->pos.z >= 0.0f) {
                if (this->side == 2) {
                    return;
                }
            } else if (this->side == 6) {
                return;
            }
        }
        if (this->move.y >= 0.0f && this->move.y < 90.0f) {
            this->move.y = (360.0f - this->move.y) + 2.0f * angle;
            if (this->pos.z >= 0.0f) {
                this->move.y = M713_CLAMP(this->move.y, 180.0f, 260.0f);
            } else {
                this->move.y = M713_CLAMP(this->move.y, 100.0f, 180.0f);
            }
        } else if (this->move.y >= 90.0f && this->move.y < 180.0f) {
            this->move.y = (360.0f - this->move.y) + 2.0f * angle;
            this->move.y = M713_CLAMP(this->move.y, 170.0f, 270.0f);
        } else if (this->move.y >= 180.0f && this->move.y < 270.0f) {
            this->move.y = (360.0f - this->move.y) + 2.0f * angle;
            this->move.y = M713_CLAMP(this->move.y, 90.0f, 170.0f);
        } else if (this->move.y >= 270.0f && this->move.y < 360.0f) {
            this->move.y = (360.0f - this->move.y) + 2.0f * angle;
            if (this->pos.z >= 0.0f) {
                this->move.y = M713_CLAMP(this->move.y, 180.0f, 270.0f);
            } else {
                this->move.y = M713_CLAMP(this->move.y, 60.0f, 180.0f);
            }
        }
        if (angle >= 45.0f) {
            if (this->pos.z >= 0.0f) {
                this->side = 1;
            } else {
                this->side = 5;
            }
        } else {
            if (this->pos.z >= 0.0f) {
                this->side = 2;
            } else {
                this->side = 6;
            }
        }
        fn_1_9984(&this->move.y);
    } else {
        if (angle >= 45.0f) {
            if (this->pos.z >= 0.0f) {
                if (this->side == 3) {
                    return;
                }
            } else if (this->side == 7) {
                return;
            }
        } else {
            if (this->pos.z >= 0.0f) {
                if (this->side == 4) {
                    return;
                }
            } else if (this->side == 8) {
                return;
            }
        }
        if (this->move.y >= 0.0f && this->move.y < 90.0f) {
            this->move.y = (360.0f - this->move.y) + 2.0f * angle;
            this->move.y = M713_CLAMP(this->move.y, 315.0f, 350.0f);
        } else if (this->move.y >= 90.0f && this->move.y < 180.0f) {
            this->move.y = (360.0f - this->move.y) - 2.0f * angle;
            if (this->pos.z >= 0.0f) {
                this->move.y = M713_CLAMP(this->move.y, 280.0f, 360.0f);
            } else {
                this->move.y = M713_CLAMP(this->move.y, 0.0f, 100.0f);
            }
        } else if (this->move.y >= 180.0f && this->move.y < 270.0f) {
            this->move.y = (360.0f - this->move.y) - 2.0f * angle;
            if (this->pos.z >= 0.0f) {
                this->move.y = M713_CLAMP(this->move.y, 280.0f, 360.0f);
            } else {
                this->move.y = M713_CLAMP(this->move.y, 0.0f, 120.0f);
            }
        } else if (this->move.y >= 270.0f && this->move.y < 360.0f) {
            this->move.y = (360.0f - this->move.y) - 2.0f * angle;
            this->move.y = M713_CLAMP(this->move.y, 10.0f, 90.0f);
        }
        if (angle >= 45.0f) {
            if (this->pos.z >= 0.0f) {
                this->side = 3;
            } else {
                this->side = 7;
            }
        } else {
            if (this->pos.z >= 0.0f) {
                this->side = 4;
            } else {
                this->side = 8;
            }
        }
        fn_1_9984(&this->move.y);
    }
}

void fn_1_8C60(void)
{
    lbl_1_bss_128 = 0.016666668f * (0.016666668f * lbl_1_data_140);
}

