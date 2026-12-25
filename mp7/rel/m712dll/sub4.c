#include "REL/m712dll.h"

/* Actor class (M712_ACTOR): one player's stack of 13 blocks. A press knocks loose a small hit effect;
   every fifth press knocks the bottom of the stack away and the rest fall down one place. */

extern float lbl_1_data_128;
extern M712_PTMF lbl_1_data_12C;
extern M712_PTMF lbl_1_data_138;
extern M712_PTMF lbl_1_data_144;
extern M712_PTMF lbl_1_data_150;
extern M712_PTMF lbl_1_data_15C;
extern M712_PTMF lbl_1_data_168;
extern M712_PTMF lbl_1_data_174;
extern M712_PTMF lbl_1_data_180;
extern M712_PTMF lbl_1_data_18C;
extern M712_PTMF lbl_1_data_198;
extern M712_VTBL lbl_1_data_1A4;
extern float lbl_1_bss_E8;

/* X offset of the hit effects per player. */
const float lbl_1_rodata_338[4] = { 0.0f, -3.5f, -7.0f, -10.5f };
/* Sound per player for a normal hit and for a strong hit. */
const s32 lbl_1_rodata_348[4] = { 0x551, 0x552, 0x553, 0x554 };
const s32 lbl_1_rodata_358[4] = { 0x555, 0x556, 0x557, 0x558 };

/* Calls every block's state method; inlined into fn_1_8CE4, so the inlined copy uses this macro. */
#define M712_ACTOR_BLOCKS_UPDATE(actor, i)                                              \
    for (i = 0; i < 13; i++) {                                                          \
        if (fn_1_9478(&(actor)->block[i].func)) {                                       \
            /* __ptmf_scall: every pointer here is non-virtual (vtblOfs -1, thisOfs 0). */ \
            ((void (*)(void *, s32))(actor)->block[i].func.func)(                       \
                (u8 *)(actor) + (actor)->block[i].func.thisOfs, i);                     \
        }                                                                               \
    }

M712_ACTOR *fn_1_7DF8(M712_ACTOR *this, s16 no, s16 *mdlId, HuVecF *pos)
{
    s32 i;

    fn_1_4A4(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_1A4;
    memset(this->srcMdl, 0, 0x3A0);
    this->no = no;
    for (i = 0; i < 6; i++) {
        this->srcMdl[i] = mdlId[i];
    }
    this->pos.x = pos->x;
    this->pos.y = pos->y;
    this->pos.z = pos->z;
    fn_1_7FB0(this);
    return this;
}

M712_ACTOR *fn_1_7EC8(M712_ACTOR *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;

    if (this) {
        this->base.vtbl = &lbl_1_data_1A4;
        for (i = 0; i < 13; i++) {
            Hu3DModelKill(this->blockMdl[i]);
        }
        for (j = 0; j < 3; j++) {
            Hu3DModelKill(this->effMdl[j]);
        }
        for (k = 0; k < 8; k++) {
            Hu3DModelKill(this->hitMdl[k]);
        }
        fn_1_55C(&this->base, 0);
        if (del > 0) {
            fn_1_396C(this);
        }
    }
    return this;
}

void fn_1_7FB0(M712_ACTOR *this)
{
    s32 i;
    s32 j;
    s32 k;
    float y;
    M712_PTMF func;
    M712_PTMF state;

    for (i = 0; i < 13; i++) {
        if (i == 0) {
            this->blockMdl[i] = Hu3DModelLink(this->srcMdl[0]);
        }
        else {
            this->blockMdl[i] = Hu3DModelLink(this->srcMdl[1]);
        }
        Hu3DModelAttrReset(this->blockMdl[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->blockMdl[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(this->blockMdl[i], 0);
        y = 90.0f * (12 - i);
        Hu3DModelPosSet(this->blockMdl[i], this->pos.x, this->pos.y + y, this->pos.z);
        this->block[i].pos.x = 0.0f;
        this->block[i].pos.y = y;
        this->block[i].pos.z = 0.0f;
        this->block[i].state = 0;
        func = lbl_1_data_12C;
        this->block[i].func = func;
    }
    for (j = 0; j < 3; j++) {
        this->effMdl[j] = Hu3DModelLink(this->srcMdl[j + 2]);
        Hu3DModelAttrSet(this->effMdl[j], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->effMdl[j], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(this->effMdl[j], HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(this->effMdl[j], 0.0f);
        Hu3DModelLayerSet(this->effMdl[j], 0);
    }
    for (k = 0; k < 8; k++) {
        this->hitMdl[k] = Hu3DModelLink(this->srcMdl[5]);
        Hu3DModelAttrSet(this->hitMdl[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->hitMdl[k], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(this->hitMdl[k], HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(this->hitMdl[k], 0.0f);
        Hu3DModelLayerSet(this->hitMdl[k], 0);
    }
    this->swayAngle = 0.0f;
    this->ofsY = -1260.0f;
    this->hp = 13;
    state = lbl_1_data_138;
    this->state = state;
}

/* Strong hit: the bottom block flies away and the ones above start to fall. */
static inline void M712_BlockFuncSet(M712_ACTOR *this, s32 no, M712_PTMF func)
{
    this->block[no].func = func;
}

void fn_1_8314(M712_ACTOR *this)
{
    s32 i;

    if (this->hp > 0) {
        float velX[4] = { -8.0f, 2.0f, 4.0f, 16.0f };

        this->hp--;
        this->block[this->hp].state = 2;
        this->block[this->hp].vel.x = 10.0f + velX[this->no] + 2.0f * frandf();
        this->block[this->hp].vel.y = lbl_1_bss_E8 * (150.0f + 30.0f * frandf());
        this->block[this->hp].vel.z = 50.000004f + (1.0f / 60.0f) * (100.0f * (-5.0f + 10.0f * frandf()));
        this->block[this->hp].time = 0.0f;
        M712_BlockFuncSet(this, this->hp, lbl_1_data_144);
        for (i = 0; i < this->hp; i++) {
            this->block[i].targetY = 90.0f * ((this->hp - 1) - i);
            if (i == 0) {
                this->block[i].targetY -= 1.0f;
            }
            if (this->block[this->hp - 1].state != 1) {
                this->block[i].vel.x = 0.0f;
                this->block[i].vel.y = 10.0f * -lbl_1_bss_E8;
                this->block[i].vel.z = 0.0f;
                this->block[i].time = 0.0f;
            }
        }
        if (this->hp > 0) {
            this->block[this->hp - 1].state = 1;
            M712_BlockFuncSet(this, this->hp - 1, lbl_1_data_150);
        }
        {
            HuVecF effPos = { 0.0f, 0.0f, 0.0f };

            effPos.x = this->pos.x + lbl_1_rodata_338[this->no];
            effPos.y = 80.0f + this->pos.y;
            effPos.z = 55.0f + this->pos.z;
            Hu3DModelAttrReset(this->effMdl[2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(this->effMdl[2], HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(this->effMdl[2], 0.0f);
            Hu3DModelPosSetV(this->effMdl[2], &effPos);
            HuAudFXPlay(lbl_1_rodata_358[this->no]);
        }
    }
}

/* Normal hit: shows the next of the 8 hit effects. */
void fn_1_8754(M712_ACTOR *this)
{
    HuVecF effPos = { 0.0f, 0.0f, 0.0f };

    effPos.x = this->pos.x + lbl_1_rodata_338[this->no];
    effPos.y = 70.0f + this->pos.y;
    effPos.z = 55.0f + this->pos.z;
    Hu3DModelAttrReset(this->hitMdl[this->hitMdlNo], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(this->hitMdl[this->hitMdlNo], HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(this->hitMdl[this->hitMdlNo], 0.0f);
    Hu3DModelPosSetV(this->hitMdl[this->hitMdlNo], &effPos);
    HuAudFXPlay(lbl_1_rodata_348[this->no]);
    this->hitMdlNo++;
    this->hitMdlNo &= 7;
}

/* Block state: falling until it lands on the block below or reaches its target height. */
void fn_1_8894(M712_ACTOR *this, s32 no)
{
    M712_PTMF func;
    M712_PTMF restFunc;
    s32 below;
    float dist;

    this->block[no].pos.y = fn_1_2058(this->block[no].pos.y, &this->block[no].vel.y);
    this->block[no].time += 1.0f / 60.0f;
    if (this->block[no].time >= 0.050000004f && no > 0) {
        this->block[no - 1].state = 1;
        func = lbl_1_data_15C;
        this->block[no - 1].func = func;
    }
    below = no + 1;
    if (below < 13 && this->block[below].state != 2) {
        dist = this->block[no].pos.y - this->block[below].pos.y;
        if (dist < 90.0f) {
            this->block[no].pos.y = 90.0f + this->block[below].pos.y;
            this->block[no].vel.x = 0.0f;
            this->block[no].vel.y = 10.0f * -lbl_1_bss_E8;
            this->block[no].vel.z = 0.0f;
        }
    }
    if (this->block[no].pos.y <= this->block[no].targetY) {
        this->block[no].pos.y = this->block[no].targetY;
        this->block[no].state = 0;
        restFunc = lbl_1_data_168;
        this->block[no].func = restFunc;
    }
}

/* Block state: knocked off, flying away until it is out of view. */
void fn_1_8B14(M712_ACTOR *this, s32 no)
{
    M712_PTMF func;

    this->block[no].pos.y = fn_1_2058(this->block[no].pos.y, &this->block[no].vel.y);
    this->block[no].pos.x += this->block[no].vel.x;
    this->block[no].pos.z -= this->block[no].vel.z;
    this->block[no].rot.y += 30.000002f;
    fn_1_2C6C(&this->block[no].rot);
    if (this->block[no].pos.y < -500.0f) {
        this->block[no].state = 3;
        Hu3DModelAttrSet(this->blockMdl[no], HU3D_ATTR_DISPOFF);
        func = lbl_1_data_174;
        this->block[no].func = func;
    }
}

void fn_1_8C68(M712_ACTOR *this, s32 no)
{
}

void fn_1_8C6C(M712_ACTOR *this)
{
    s32 i;

    M712_ACTOR_BLOCKS_UPDATE(this, i);
}

/* Virtual update: state method, block methods, sway and model positions. */
void fn_1_8CE4(M712_ACTOR *this)
{
    s32 i;
    s32 j;
    s32 k;
    float angle;

    if (fn_1_9478(&this->state)) {
        /* __ptmf_scall: every state pointer here is non-virtual (vtblOfs -1, thisOfs 0). */
        ((void (*)(void *))this->state.func)((u8 *)this + this->state.thisOfs);
    }
    this->swayF = TRUE;
    M712_ACTOR_BLOCKS_UPDATE(this, i);
    if (this->swayF == TRUE) {
        this->swayAngle += 3.0f;
    }
    else {
        this->swayAngle += 1.5f;
    }
    fn_1_2BCC(&this->swayAngle);
    for (j = 0; j < this->hp; j++) {
        if (j & 1) {
            angle = this->swayAngle;
        }
        else {
            angle = -this->swayAngle;
        }
        this->block[j].swayX = 10.0 * HuSin(angle);
    }
    for (k = 0; k < 13; k++) {
        switch (this->block[k].state) {
            case 0:
            case 1:
            case 3:
                Hu3DModelPosSet(this->blockMdl[k], this->block[k].swayX + (this->pos.x + this->block[k].pos.x),
                    this->ofsY + (this->pos.y + this->block[k].pos.y), this->pos.z + this->block[k].pos.z);
                Hu3DModelRotSetV(this->blockMdl[k], &this->block[k].rot);
                break;
            case 2:
                Hu3DModelPosSet(this->blockMdl[k], this->block[k].swayX + (this->pos.x + this->block[k].pos.x),
                    this->pos.y + this->block[k].pos.y, this->pos.z + this->block[k].pos.z);
                Hu3DModelRotSetV(this->blockMdl[k], &this->block[k].rot);
                break;
        }
    }
}

/* State: intro, the stack rises into view. */
void fn_1_8FA4(M712_ACTOR *this)
{
    s32 time;
    s32 time2;
    s32 i;
    M712_PTMF state;

    switch (this->timer) {
        case 0:
            if (MgSeqFrameNoGet() >= 240) {
                this->timer++;
            }
            break;
        case 1:
            time = MgSeqFrameNoGet() - 240;
            this->ofsY = fn_1_1F70(-1260.0f, -1110.0f, time, 5);
            if (time == 1) {
                Hu3DModelAttrReset(this->effMdl[1], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->effMdl[1], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(this->effMdl[1], 0.0f);
                Hu3DModelPosSet(this->effMdl[1], this->pos.x, this->pos.y, 55.0f + this->pos.z);
            }
            else if (time == 3) {
                for (i = 0; i < 13; i++) {
                    Hu3DModelShadowSet(this->blockMdl[i]);
                }
            }
            else if (time >= 5) {
                this->timer++;
            }
            break;
        case 2:
            if (MgSeqFrameNoGet() >= 310) {
                this->timer++;
            }
            break;
        case 3:
            time2 = MgSeqFrameNoGet() - 310;
            this->ofsY = fn_1_1F70(-1110.0f, 0.0f, time2, 60);
            if (time2 == 1) {
                Hu3DModelAttrReset(this->effMdl[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->effMdl[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(this->effMdl[0], 0.0f);
                Hu3DMotionSpeedSet(this->effMdl[0], 2.0f);
                Hu3DModelPosSet(this->effMdl[0], this->pos.x, this->pos.y, 55.0f + this->pos.z);
            }
            else if (time2 >= 60) {
                this->timer++;
            }
            break;
    }
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        state = lbl_1_data_180;
        this->state = state;
    }
}

/* State: play, until the game finishes. */
void fn_1_921C(M712_ACTOR *this)
{
    M712_PTMF state;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        this->timer = 0;
        state = lbl_1_data_18C;
        this->state = state;
    }
}

/* State: finish, the stack sinks out of view over 60 frames. */
void fn_1_9290(M712_ACTOR *this)
{
    s32 i;
    M712_PTMF state;

    this->timer++;
    if (this->hp > 0) {
        this->ofsY = fn_1_1EF4(0.0f, -1260.0f, this->timer, 60);
        if (this->timer == 1) {
            if (this->hp >= 5) {
                Hu3DModelAttrReset(this->effMdl[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->effMdl[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(this->effMdl[0], 0.0f);
                Hu3DModelPosSet(this->effMdl[0], this->pos.x, this->pos.y, 55.0f + this->pos.z);
            }
            else {
                Hu3DModelAttrReset(this->effMdl[1], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->effMdl[1], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(this->effMdl[1], 0.0f);
                Hu3DModelPosSet(this->effMdl[1], this->pos.x, this->pos.y, 55.0f + this->pos.z);
            }
            for (i = 0; i < this->hp; i++) {
                Hu3DModelShadowReset(this->blockMdl[i]);
            }
        }
    }
    if (this->timer >= 60) {
        this->timer = 0;
        state = lbl_1_data_198;
        this->state = state;
    }
}

void fn_1_9438(M712_ACTOR *this)
{
}

void fn_1_943C(void)
{
    lbl_1_bss_E8 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_128);
}

