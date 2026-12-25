#include "REL/m704dll.h"

/* The item that flies in at the start of the race: it follows five steps of a path, then
   hides. */

/* The path: each step's time, start and end position, how it moves and how it turns. */
const M704_FLYSTEP lbl_1_rodata_1628[5] = {
    { 60, { 1200.0f, 300.0f, 1000.0f }, { 1700.0f, 200.0f, -150.0f }, 0x103, { 0.0f, 180.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1, 0 },
    { 60, { 1700.0f, 200.0f, -150.0f }, { 1700.0f, -1000.0f, -150.0f }, 0x301, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, 1 },
    { 60, { 1700.0f, -1000.0f, -150.0f }, { 1400.0f, 300.0f, -150.0f }, 0x303, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, 1 },
    { 60, { 1400.0f, 300.0f, -150.0f }, { 1020.0f, 300.0f, -150.0f }, 0x202, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, 2 },
    { 60, { 1020.0f, 300.0f, -150.0f }, { 3020.0f, 500.0f, -150.0f }, 0x001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, 2 },
};

extern void *lbl_1_data_600[3];

static inline void M704_Obj100StateSet(M704_OBJ100 *this, M704_PTMF state)
{
    this->state = state;
}

static inline s16 M704_GameObjMdl(M704_GAME *game, s32 i)
{
    s16 mdl = game->base.obj->mdlId[i];
    return mdl;
}

M704_OBJ100 *fn_1_196AC(M704_OBJ100 *this, s16 no)
{
    M704_GAME *game;

    fn_1_4F8(&this->base, 0x67, 0, 0);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_600;
    memset(&this->no, 0, 0x48);
    this->no = (s16)no;
    game = lbl_1_bss_0.game;
    this->srcMdl = M704_GameObjMdl(game, 31);
    fn_1_197C4(this);
    return this;
}

M704_OBJ100 *fn_1_19758(M704_OBJ100 *this, s16 del)
{
    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_600;
        Hu3DModelKill(this->mdl);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

M704_PTMF lbl_1_data_5B8 = { 0, -1, fn_1_1A028 };

void fn_1_197C4(M704_OBJ100 *this)
{
    this->mdl = Hu3DModelLink(this->srcMdl);
    Hu3DModelAttrSet(this->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->mdl, 0x40000002);
    Hu3DMotionTimeSet(this->mdl, 0.0f);
    Hu3DModelShadowReset(this->mdl);
    Hu3DModelLayerSet(this->mdl, 3);
    Hu3DModelCameraSet(this->mdl, 1 << this->no);
    this->activeF = FALSE;
    M704_Obj100StateSet(this, lbl_1_data_5B8);
}

M704_PTMF lbl_1_data_5C4 = { 0, -1, fn_1_1999C };

/* Starts the flight from pos. */
void fn_1_19894(M704_OBJ100 *this, HuVecF pos)
{
    this->startPos.x = pos.x;
    this->startPos.y = pos.y;
    this->startPos.z = pos.z;
    M704_Obj100StateSet(this, lbl_1_data_5C4);
}

void fn_1_198F0(M704_OBJ100 *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_OBJ100 *))this->state.func)(this);
    }
    if (this->activeF) {
        Hu3DModelObjPosGet(this->mdl, "itemhook_I", &this->hookPos);
        Hu3DModelPosSetV(this->mdl, &this->pos);
        Hu3DModelRotSetV(this->mdl, &this->rot);
        if (this->pos.y < 0.0f) {
            Hu3DModelShadowReset(this->mdl);
        }
        else {
            Hu3DModelShadowSet(this->mdl);
        }
    }
}

M704_PTMF lbl_1_data_5DC = { 0, -1, fn_1_19A94 };

void fn_1_1999C(M704_OBJ100 *this)
{
    Hu3DModelAttrReset(this->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(this->mdl, 0x40000002);
    Hu3DModelAttrSet(this->mdl, 0x40000001);
    Hu3DModelShadowSet(this->mdl);
    Hu3DMotionTimeSet(this->mdl, 0.0f);
    this->rot.x = lbl_1_rodata_1628[0].rotFrom.x;
    this->rot.y = lbl_1_rodata_1628[0].rotFrom.y;
    this->rot.z = lbl_1_rodata_1628[0].rotFrom.z;
    this->step = 0;
    this->timer = 0;
    this->phase = 0;
    this->activeF = TRUE;
    M704_Obj100StateSet(this, lbl_1_data_5DC);
}

M704_PTMF lbl_1_data_5E8 = { 0, -1, fn_1_19F9C };

/* Flies one frame along the current step of the path. */
void fn_1_19A94(M704_OBJ100 *this)
{
    s32 step;
    s32 time;
    HuVecF from;
    HuVecF to;
    HuVecF rotFrom;
    HuVecF rotTo;

    step = this->step;
    from = lbl_1_rodata_1628[step].from;
    to = lbl_1_rodata_1628[step].to;
    rotFrom = lbl_1_rodata_1628[step].rotFrom;
    rotTo = lbl_1_rodata_1628[step].rotTo;
    time = lbl_1_rodata_1628[step].time;
    this->timer++;
    if (lbl_1_rodata_1628[step].flag & 0x100) {
        to.x = this->startPos.x;
    }
    if (lbl_1_rodata_1628[step].flag & 0x200) {
        from.x = this->startPos.x;
    }
    switch (lbl_1_rodata_1628[step].flag & 0xFF) {
        case 0:
            {
                HuVecF v;

                v = fn_1_2B5C(from, to, this->timer, time);
                this->pos.x = v.x;
                this->pos.y = v.y;
                this->pos.z = v.z;
            }
            break;
        case 1:
            {
                HuVecF v;

                v = fn_1_2D78(from, to, this->timer, time);
                this->pos.x = v.x;
                this->pos.y = v.y;
                this->pos.z = v.z;
            }
            break;
        case 2:
            {
                HuVecF v;

                v = fn_1_2FDC(from, to, this->timer, time);
                this->pos.x = v.x;
                this->pos.y = v.y;
                this->pos.z = v.z;
            }
            break;
        case 3:
            this->pos.x = fn_1_29A4(from.x, to.x, this->timer, time);
            this->pos.y = fn_1_2A20(from.y, to.y, this->timer, time);
            this->pos.z = fn_1_2A20(from.z, to.z, this->timer, time);
            break;
    }
    switch (lbl_1_rodata_1628[step].rotMode) {
        case 0:
            {
                HuVecF v;

                v = fn_1_2B5C(rotFrom, rotTo, this->timer, time);
                this->rot.x = v.x;
                this->rot.y = v.y;
                this->rot.z = v.z;
            }
            break;
        case 1:
            {
                HuVecF v;

                v = fn_1_2D78(rotFrom, rotTo, this->timer, time);
                this->rot.x = v.x;
                this->rot.y = v.y;
                this->rot.z = v.z;
            }
            break;
        case 2:
            {
                HuVecF v;

                v = fn_1_2FDC(rotFrom, rotTo, this->timer, time);
                this->rot.x = v.x;
                this->rot.y = v.y;
                this->rot.z = v.z;
            }
            break;
    }
    if (this->timer >= time) {
        this->timer = 0;
        this->phase = lbl_1_rodata_1628[step].phase;
        if (++this->step >= 5) {
            this->step = 0;
            M704_Obj100StateSet(this, lbl_1_data_5E8);
        }
    }
}

M704_PTMF lbl_1_data_5F4 = { 0, -1, fn_1_1A028 };

void fn_1_19F9C(M704_OBJ100 *this)
{
    Hu3DModelAttrSet(this->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->mdl, 0x40000002);
    Hu3DModelShadowReset(this->mdl);
    this->activeF = FALSE;
    M704_Obj100StateSet(this, lbl_1_data_5F4);
}

void fn_1_1A028(M704_OBJ100 *this)
{
}

void *lbl_1_data_600[3] = { NULL, NULL, (void *)fn_1_198F0 };

const float lbl_1_rodata_176C[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
