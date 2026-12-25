#include "REL/m713dll.h"

/* Players: the class at lbl_1_data_134, with a computer brain (M713_COM). */

u32 lbl_1_data_E0[2] = { MP7_DATANUM(0x00B00013), MP7_DATANUM(0x00B00006) };
float lbl_1_data_E8 = 980.665f;
extern const s16 lbl_1_rodata_478[3];
extern const s16 lbl_1_rodata_47E[3];
extern const s16 lbl_1_rodata_484[3];
const s16 *lbl_1_data_EC[3] = { lbl_1_rodata_478, lbl_1_rodata_47E, lbl_1_rodata_484 };
M713_PTMF lbl_1_data_F8 = { 0, -1, fn_1_32CC };
M713_PTMF lbl_1_data_104 = { 0, -1, fn_1_3448 };
M713_PTMF lbl_1_data_110 = { 0, -1, fn_1_372C };
M713_PTMF lbl_1_data_11C = { 0, -1, fn_1_38EC };
M713_PTMF lbl_1_data_128 = { 0, -1, fn_1_38E8 };
void *lbl_1_data_134[3] = { NULL, NULL, fn_1_2B70 };

float lbl_1_bss_120;

/* Wander targets for the easier computers: a 7 by 7 grid. */
const float lbl_1_rodata_278[49][2] = {
    { 300.0f, 300.0f }, { 200.0f, 300.0f }, { 100.0f, 300.0f }, { 0.0f, 300.0f }, { -100.0f, 300.0f }, { -200.0f, 300.0f }, { -300.0f, 300.0f },
    { 300.0f, 200.0f }, { 200.0f, 200.0f }, { 100.0f, 200.0f }, { 0.0f, 200.0f }, { -100.0f, 200.0f }, { -200.0f, 200.0f }, { -300.0f, 200.0f },
    { 300.0f, 100.0f }, { 200.0f, 100.0f }, { 100.0f, 100.0f }, { 0.0f, 100.0f }, { -100.0f, 100.0f }, { -200.0f, 100.0f }, { -300.0f, 100.0f },
    { 300.0f, 0.0f }, { 200.0f, 0.0f }, { 100.0f, 0.0f }, { 0.0f, 0.0f }, { -100.0f, 0.0f }, { -200.0f, 0.0f }, { -300.0f, 0.0f },
    { 300.0f, -100.0f }, { 200.0f, -100.0f }, { 100.0f, -100.0f }, { 0.0f, -100.0f }, { -100.0f, -100.0f }, { -200.0f, -100.0f }, { -300.0f, -100.0f },
    { 300.0f, -200.0f }, { 200.0f, -200.0f }, { 100.0f, -200.0f }, { 0.0f, -200.0f }, { -100.0f, -200.0f }, { -200.0f, -200.0f }, { -300.0f, -200.0f },
    { 300.0f, -300.0f }, { 200.0f, -300.0f }, { 100.0f, -300.0f }, { 0.0f, -300.0f }, { -100.0f, -300.0f }, { -200.0f, -300.0f }, { -300.0f, -300.0f },
};
/* Wander targets for the harder computers: a 5 by 3 grid at the back. */
const float lbl_1_rodata_400[15][2] = {
    { 200.0f, 400.0f }, { 100.0f, 400.0f }, { 0.0f, 400.0f }, { -100.0f, 400.0f }, { -200.0f, 400.0f },
    { 200.0f, 300.0f }, { 100.0f, 300.0f }, { 0.0f, 300.0f }, { -100.0f, 300.0f }, { -200.0f, 300.0f },
    { 200.0f, 200.0f }, { 100.0f, 200.0f }, { 0.0f, 200.0f }, { -100.0f, 200.0f }, { -200.0f, 200.0f },
};
const s16 lbl_1_rodata_478[3] = { 30, 80, 100 };
const s16 lbl_1_rodata_47E[3] = { 20, 50, 100 };
const s16 lbl_1_rodata_484[3] = { 50, 70, 100 };
/* Per difficulty: radius of the area a computer watches (min, max). */
const float lbl_1_rodata_48C[8] = { 100.0f, 200.0f, 120.0f, 180.0f, 130.0f, 130.0f, 150.0f, 150.0f };
/* Per difficulty: chance in percent to dodge smoke, and to chase a player. */
const float lbl_1_rodata_4AC[8] = { 80.0f, 50.0f, 87.0f, 75.0f, 94.5f, 80.0f, 100.0f, 100.0f };
const s32 lbl_1_rodata_4CC[4] = { 10, 7, 4, 2 };
/* Per difficulty: frames to wait at a target (min, range). */
const s32 lbl_1_rodata_4DC[8] = { 60, 120, 50, 100, 40, 80, 30, 60 };
const u32 lbl_1_rodata_4FC[4] = { 1, 2, 4, 8 };
const u32 lbl_1_rodata_50C[5] = { 16, 32, 64, 128, 256 };

static inline float M713_Fabs(float x)
{
    return fabs(x);
}

static inline HuVecF M713_Sub2Pos(M713_SUB2OBJ *obj)
{
    return obj->pos;
}

static inline HuVecF M713_PlayerPos(M713_PLAYER *player)
{
    return player->pos;
}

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

static inline void M713_StateSet(M713_PLAYER *this, M713_PTMF func)
{
    this->state = func;
}

static inline void M713_MotSet(M713_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->curMot != motNo || forceF) {
        CharModelAttrSet(this->charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->curMot = motNo;
    }
}

static inline void M713_PadSet(M713_PLAYER *this)
{
    MgPlayerPadSet(this->mgPlayer, 0, 0, HuPadBtnDown[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B),
        HuPadBtn[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B));
}

M713_PLAYER *fn_1_29B4(M713_PLAYER *this, s32 no, s32 grpIdx, s16 comDif)
{
    fn_1_4F4(&this->base);
    M713_ColObjCtor(&this->col);
    this->vtbl = (M713_VTBL *)lbl_1_data_134;
    this->no = no;
    this->grpIdx = grpIdx;
    this->outF = 0;
    this->doneF = 0;
    this->curMot = 2;
    {
        M713_COM *com = &this->com;

        M713_ColObjCtor(&com->col);
    }
    memset(&this->com, 0, sizeof(M713_COM));
    this->com.comDif = (s16)comDif;
    ((void (*)(M713_PLAYER *))this->vtbl->func[0])(this);
    return this;
}

M713_COM *fn_1_2A84(M713_COM *this, s16 del)
{
    if (this) {
        M713_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

static inline void M713_ComDtor(M713_COM *this, s16 del)
{
    if (this) {
        M713_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
}

M713_PLAYER *fn_1_2ADC(M713_PLAYER *this, s16 del)
{
    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_134;
        Hu3DLLightKill(this->mdlId, this->lightId);
        M713_ComDtor(&this->com, 0);
        M713_ColObjDtor(&this->col, 0);
        fn_1_53C(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

static inline M713_COLOBJ *M713_PlayerCol(M713_PLAYER *this)
{
    return this ? &this->col : NULL;
}

static inline void M713_ColmanAdd(M713_COLMAN *colman, M713_COLOBJ *col)
{
    M713_COLOBJ *obj = col;

    if (colman->num < 50) {
        colman->col[colman->num++] = obj;
    }
}

void fn_1_2B70(M713_PLAYER *this)
{
    s32 i;

    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x6A, 0, 0, -1, fn_1_3248);
    this->base.obj->work[0] = (u32)this;
    {
        MGACTOR_PARAM param;

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = this->grpIdx;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = (COL_NARROW_HOOK)fn_1_4134;
        param.correctHook = NULL;
        this->mgPlayer = MgPlayerCreate(this->no, &param, 0x10, 1, 0xFFFFFFE3, NULL);
    }
    this->mdlId = this->mgPlayer->actor->mdlId;
    this->charNo = this->mgPlayer->charNo;
    MgPlayerVibrateCreate(this->mgPlayer);
    {
        float posX[4] = { -300.0f, 300.0f, -300.0f, 300.0f };
        float posZ[4] = { -300.0f, -300.0f, 300.0f, 300.0f };

        this->pos.x = posX[this->no];
        this->pos.y = 1500.0f;
        this->pos.z = posZ[this->no];
    }
    MgActorPosSet(this->mgPlayer->actor, &this->pos);
    this->prevPos.x = this->pos.x;
    this->prevPos.y = this->pos.y;
    this->prevPos.z = this->pos.z;
    Hu3DModelLayerSet(this->mdlId, 0);
    Hu3DModelShadowSet(this->mdlId);
    Hu3DModelAmbSet(this->mdlId, 0.5f, 0.5f, 0.5f);
    this->lightId = Hu3DLLightCreate(this->mdlId, 0.0f, 1000.0f, 100.0f, 0.0f, 0.0f, 1.0f, 0x88, 0x88, 0x88);
    Hu3DLLightInfinitytSet(this->mdlId, this->lightId);
    Hu3DLLightStaticSet(this->mdlId, this->lightId, 1);
    CharEffectLayerSet(2);
    MgPlayerDespawn(this->mgPlayer);
    {
        float posZ[4] = { 4800.0f, 4900.0f, 5000.0f, 5100.0f };
        HuVecF pos;

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = posZ[this->no];
        Hu3DModelPosSetV(this->mdlId, &pos);
    }
    Hu3DModelRotSet(this->mdlId, 0.0f, 180.0f, 0.0f);
    this->col.active = 1;
    this->col.group = lbl_1_rodata_4FC[this->no];
    this->col.type = 0;
    this->col.mask = 0x3F0;
    this->col.hit = 0;
    this->col.end.x = 40.0f;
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
    this->hitNo = -1;
    for (i = 0; i < 2; i++) {
        this->motId[i] = CharMotionCreate(this->charNo, lbl_1_data_E0[i]);
    }
    CharMotionDataClose(this->charNo);
    this->com.comF = 0;
    this->com.mood = frand() & 1;
    this->com.stkX = this->com.stkY = 0.0f;
    this->com.btnA = this->com.btnA = 0;
    this->com.modeAttr = 0;
    this->com.edgeF = 0;
    this->com.arriveF = 0;
    this->com.dirF = 0;
    this->com.lockF = 0;
    this->com.dirTime = 0;
    this->com.targetIdx = frand() % 49;
    this->com.target.x = lbl_1_rodata_278[this->com.targetIdx][0];
    this->com.target.y = 0.0f;
    this->com.target.z = lbl_1_rodata_278[this->com.targetIdx][1];
    this->com.wait = frand() % lbl_1_rodata_4DC[1] + lbl_1_rodata_4DC[0];
    this->com.chaseNo = -1;
    this->com.chaseTime = 0;
    this->com.angleOfs = 120.0f;
    this->com.seenMask = this->com.avoidMask = 0;
    this->com.col.end.x = lbl_1_rodata_48C[this->com.comDif * 2]
        + frandf() * (lbl_1_rodata_48C[this->com.comDif * 2 + 1] - lbl_1_rodata_48C[this->com.comDif * 2]);
    this->com.col.pos.x = this->pos.x;
    this->com.col.pos.y = this->pos.y;
    this->com.col.pos.z = this->pos.z;
    this->com.dist = 11.2f + 2.0f * this->com.col.end.x;
    M713_StateSet(this, lbl_1_data_F8);
}

void fn_1_3190(M713_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->curMot != motNo || forceF) {
        CharModelAttrSet(this->charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->curMot = motNo;
    }
}

void fn_1_3248(OMOBJ *obj)
{
    M713_PLAYER *this = (M713_PLAYER *)obj->work[0];

    fn_1_3284(this);
}

void fn_1_3284(M713_PLAYER *this)
{
    if (fn_1_FD40(&this->state)) {
        ((void (*)(M713_PLAYER *))this->state.func)((M713_PLAYER *)((u8 *)this + this->state.thisOfs));
    }
}

/* Before the start: spawn the player at mode 3, then start playing at mode 5. */
void fn_1_32CC(M713_PLAYER *this)
{
    switch (MgSeqModeGet()) {
        case 3:
            if (MgSeqFrameNoGet() == 0) {
                MgPlayerSpawn(this->mgPlayer, &this->pos);
                MgPlayerModeSet(this->mgPlayer, 1);
                {
                    HuVecF pos;
                    HuVecF dir;

                    pos.x = 0.0f;
                    pos.y = 1000.0f;
                    pos.z = 100.0f;
                    dir.x = 0.0f;
                    dir.y = 0.0f;
                    dir.z = -1.0f;

                    Hu3DLLightPosSetV(this->mdlId, this->lightId, &pos, &dir);
                }
            }
            break;
        case 4:
            break;
        case 5:
            M713_StateSet(this, lbl_1_data_104);
            break;
    }
    M713_PadSet(this);
}

/* Playing: knocked off by smoke, or moving. */
void fn_1_3448(M713_PLAYER *this)
{
    if (this->com.comF == 1) {
        fn_1_41D8(this);
    }
    if (this->col.hit & 0x3F0) {
        this->col.active = 0;
        this->outF = 1;
        this->time = 0;
        this->vel.x = 0.0f;
        this->vel.y = 70.0f * lbl_1_bss_120;
        this->vel.z = 0.0f;
        if (M713_Fabs(this->pos.x) > 400.0f) {
            this->vel.x = (400.0f - M713_Fabs(this->pos.x)) / 45.0f;
            if (this->pos.x < 0.0f) {
                this->vel.x *= -1.0f;
            }
        }
        MgPlayerDespawn(this->mgPlayer);
        MgPlayerVibrateKill(this->mgPlayer);
        Hu3DModelAttrReset(this->mdlId, 1);
        MgActorColAttrSet(this->mgPlayer->actor, 0x10);
        MgPlayerAttrSet(this->mgPlayer, 1);
        MgPlayerAttrSet(this->mgPlayer, 0x300);
        M713_MotSet(this, this->motId[0], FALSE, FALSE, 4.0f);
        M713_StateSet(this, lbl_1_data_110);
    } else {
        fn_1_3DEC(this);
        if (MgSeqModeGet() != 5) {
            M713_StateSet(this, lbl_1_data_11C);
        }
        this->hitNo = -1;
    }
}

/* Knocked off: fly away for two seconds. */
void fn_1_372C(M713_PLAYER *this)
{
    float velY = this->vel.y;

    this->vel.y += -lbl_1_bss_120;
    velY = 0.5f * (velY + this->vel.y);
    this->pos.x += this->vel.x;
    this->pos.z += 20.0f;
    this->pos.y += velY;
    Hu3DModelPosSetV(this->mdlId, &this->pos);
    MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
    MgActorColAttrSet(this->mgPlayer->actor, 0x10);
    if (this->time == 0) {
        omVibrate(this->no, 90, 4, 4);
    }
    if (++this->time >= 120) {
        Hu3DModelAttrSet(this->mdlId, 1);
        M713_MotSet(this, this->mgPlayer->omObj->mtnId[0], FALSE, FALSE, 4.0f);
        M713_StateSet(this, lbl_1_data_128);
    }
}

void fn_1_38E8(M713_PLAYER *this) { }

/* After the game: walk to the winner spots, then cheer. */
void fn_1_38EC(M713_PLAYER *this)
{
    M713_GAME *game;

    M713_PadSet(this);
    game = lbl_1_bss_0.game;
    if (game->coopF) {
        return;
    }
    switch (MgSeqModeGet()) {
        case 7:
            fn_1_3DEC(this);
            if (MgSeqFrameNoGet() == 0) {
                this->com.arriveF = 1;
                return;
            }
            fn_1_5AEC(this);
            {
                float spot[10][2] = { { 0.0f, 175.0f }, { -100.0f, 175.0f }, { 100.0f, 175.0f }, { -200.0f, 175.0f }, { 0.0f, 175.0f },
                    { 200.0f, 175.0f }, { -300.0f, 100.0f }, { -100.0f, 100.0f }, { 100.0f, 100.0f }, { 300.0f, 100.0f } };
                HuVecF dir;
                float dist2;

                dir.x = spot[this->rank][0] - this->pos.x;
                dir.y = 0.0f;
                dir.z = spot[this->rank][1] - this->pos.z;
                dist2 = dir.x * dir.x + dir.z * dir.z;
                if (this->doneF == 1 && this->com.arriveF == 1 && sqrtf(dist2) < 10.0f) {
                    return;
                }
                this->doneF = 0;
                if (this->com.arriveF == 1 && sqrtf(dist2) > 10.0f) {
                    dir.x = spot[this->rank][0];
                    dir.y = 0.0f;
                    dir.z = spot[this->rank][1];
                    this->com.target.x = dir.x;
                    this->com.target.y = dir.y;
                    this->com.target.z = dir.z;
                    this->com.arriveF = 0;
                    this->com.dirF = 0;
                    this->com.lockF = 1;
                    this->com.dist = 89.6f;
                    this->com.col.end.x = 42.0f;
                    this->com.angleOfs = 100.0f;
                } else if (this->com.arriveF == 1) {
                    this->doneF = 1;
                    this->mgPlayer->actor->rotY = 0.0f;
                }
                fn_1_515C(this);
                fn_1_56F8(this);
                fn_1_5B54(this);
                fn_1_5FD8(this);
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == this->no) {
                MgPlayerDespawn(this->mgPlayer);
                M713_MotSet(this, this->motId[1], TRUE, TRUE, 4.0f);
            }
            break;
    }
    this->hitNo = -1;
}

/* Reads the actor's position and keeps the player on the roof. */
void fn_1_3DEC(M713_PLAYER *this)
{
    MgActorPosGet(this->mgPlayer->actor, &this->pos);
    if (this->pos.x * this->pos.x + this->pos.z * this->pos.z > 409600.0f) {
        float stkX = M713_Fabs(HuPadStkX[this->mgPlayer->padNo]);
        float stkY = M713_Fabs(HuPadStkY[this->mgPlayer->padNo]);

        if (stkX > stkY) {
            if (this->prevPos.z > 0.0f) {
                this->prevPos.z -= 5.0;
            } else if (this->prevPos.z < 0.0f) {
                this->prevPos.z += 5.0;
            }
        } else if (stkX < stkY) {
            if (this->prevPos.x > 0.0f) {
                this->prevPos.x -= 5.0;
            } else if (this->prevPos.x < 0.0f) {
                this->prevPos.x += 5.0;
            }
        }
        this->prevPos.y = this->pos.y;
        MgActorPosSetRaw(this->mgPlayer->actor, &this->prevPos);
        this->pos.x = this->prevPos.x;
        this->pos.y = this->prevPos.y;
        this->pos.z = this->prevPos.z;
        this->com.edgeF = 1;
    } else {
        this->prevPos.x = this->pos.x;
        this->prevPos.y = this->pos.y;
        this->prevPos.z = this->pos.z;
        this->com.edgeF = 0;
    }
    this->col.pos.x = this->pos.x;
    this->col.pos.y = this->pos.y;
    this->col.pos.z = this->pos.z;
    this->col.pos.y += this->col.end.x;
    this->com.col.pos.x = this->pos.x;
    this->com.col.pos.y = this->pos.y;
    this->com.col.pos.z = this->pos.z;
    this->com.col.pos.y += this->com.col.end.x;
}

/* Actor collision hook: remember who bumped whom; players at the winner spots stop. */
s32 fn_1_4134(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 other;
    M713_PLAYER *player;

    if (b->type != 0) {
        return 0;
    }
    other = b->paramB;
    player = lbl_1_bss_0.player[a->paramB];
    player->hitNo = other;
    switch (MgSeqModeGet()) {
        case 7:
            if ((s32)player->doneF != 0) {
                return 0;
            }
    }
    return 1;
}

void fn_1_41D8(M713_PLAYER *this)
{
    u8 dodgeF;

    fn_1_5AEC(this);
    dodgeF = fn_1_47FC(this);
    if (dodgeF == 0) {
        fn_1_4CD4(this);
        fn_1_515C(this);
    }
    fn_1_5B54(this);
    fn_1_5FD8(this);
}

void fn_1_4248(M713_PLAYER *this)
{
    u8 dodgeF;

    fn_1_43C4(this);
    dodgeF = fn_1_47FC(this);
    if (dodgeF == 0) {
        fn_1_4CD4(this);
        fn_1_515C(this);
    }
}

void fn_1_42A8(M713_PLAYER *this)
{
    u8 avoidF;
    u8 dodgeF;

    avoidF = fn_1_43C4(this);
    dodgeF = fn_1_47FC(this);
    if (dodgeF == 0) {
        fn_1_4CD4(this);
        if (this->hitNo != -1) {
            float chance = 100.0f * frandf();

            if (chance < 10.0f) {
                if (avoidF == 0 && dodgeF == 0) {
                    fn_1_55B4(this);
                }
            } else {
                fn_1_515C(this);
            }
        }
    }
}

void fn_1_437C(M713_PLAYER *this)
{
    fn_1_4E58(this);
    fn_1_43C4(this);
    fn_1_47FC(this);
    fn_1_55B4(this);
}

/* Steers away from the object at lbl_1_bss_0.sub2Obj when it is close. */
u8 fn_1_43C4(M713_PLAYER *this)
{
    M713_SUB2OBJ *obj;
    u8 ret;
    float dx;
    float dz;
    float dist;
    float x;
    float z;
    float angle;

    if (!lbl_1_bss_0.sub2Obj) {
        return 0;
    }
    ret = 0;
    obj = lbl_1_bss_0.sub2Obj;
    {
        HuVecF pos = M713_Sub2Pos(obj);

        dx = pos.x - this->pos.x;
        dz = pos.z - this->pos.z;
        dist = fn_1_9A24(dx, dz);
        if (dist < 300.0f) {
            if (fn_1_9A24(this->pos.x, this->pos.z) > 440.0f) {
                if (M713_Fabs(this->pos.x) < M713_Fabs(this->pos.z)) {
                    if (this->pos.x < 0.0f) {
                        if (this->pos.z < pos.z) {
                            angle = 315.0f;
                        } else {
                            angle = 45.0f;
                        }
                    } else {
                        if (this->pos.z < pos.z) {
                            angle = 225.0f;
                        } else {
                            angle = 135.0f;
                        }
                    }
                } else {
                    if (this->pos.z < 0.0f) {
                        if (this->pos.x < pos.x) {
                            angle = 135.0f;
                        } else {
                            angle = 45.0f;
                        }
                    } else {
                        if (this->pos.x < pos.x) {
                            angle = 225.0f;
                        } else {
                            angle = 315.0f;
                        }
                    }
                }
            } else {
                float rad = atan2(dz, dx);

                angle = 90.0f + 57.29578f * rad;
                fn_1_9984(&angle);
            }
            x = 100.0 * cos(M_PI * angle / 180.0);
            z = 100.0 * sin(M_PI * angle / 180.0);
            {
                HuVecF target;

                target.x = this->pos.x + x;
                target.y = 0.0f;
                target.z = this->pos.z + z;
                if (this->com.arriveF == 1) {
                    this->com.target.x = target.x;
                    this->com.target.y = target.y;
                    this->com.target.z = target.z;
                    this->com.arriveF = 0;
                }
            }
            if (dist < 200.0f) {
                if (!(this->com.modeAttr & 0x10)) {
                    this->com.btnA2 = 1;
                }
                this->com.btnA = 1;
            }
            ret = 1;
        }
    }
    return ret;
}

/* Jumps over smoke puffs that the computer decided to dodge. */
u8 fn_1_47FC(M713_PLAYER *this)
{
    s32 hitNum;
    s32 num;
    u8 ret;
    s32 i;
    s32 j;
    s32 last;
    s32 list[5];
    float angle;
    float x;
    float z;
    M713_COLOBJ col;

    hitNum = 0;
    num = 0;
    ret = 0;
    col = this->com.col;
    col.end.x = 600.0f;
    for (i = 0; i < 5; i++) {
        M713_CHIMNEY *chimney = lbl_1_bss_0.chimney[i];
        M713_SMOKE *smoke = chimney->smoke;
        M713_PUFF *puff = smoke->puff;
        u8 active = puff->active;

        if (active == 1) {
            if (fn_1_A8B0(&col, puff ? &puff->col : NULL)) {
                if (fn_1_A8B0(&this->com.col, puff ? &puff->col : NULL)) {
                    if (!(this->com.seenMask & lbl_1_rodata_50C[i])) {
                        this->com.seenMask |= lbl_1_rodata_50C[i];
                        if (100.0f * frandf() < lbl_1_rodata_4AC[this->com.comDif * 2]) {
                            this->com.avoidMask |= lbl_1_rodata_50C[i];
                        }
                    }
                    if (this->com.avoidMask & lbl_1_rodata_50C[i]) {
                        last = i;
                        hitNum++;
                    }
                }
                list[num++] = i;
            }
        } else {
            this->com.seenMask &= ~lbl_1_rodata_50C[i];
            this->com.avoidMask &= ~lbl_1_rodata_50C[i];
        }
    }
    if (hitNum == 0) {
        return ret;
    }
    if (!(this->com.modeAttr & 0x10)) {
        this->com.btnA2 = 1;
        this->com.jumpTime = 0;
        this->com.jumpMax = lbl_1_rodata_4CC[this->com.comDif];
    } else if (this->com.jumpTime < this->com.jumpMax) {
        if (num > 1) {
            this->com.jumpMax = lbl_1_rodata_4CC[0];
        }
        this->com.btnA = 1;
        this->com.jumpTime++;
    }
    if (this->mgPlayer->actor->velY < 0.0f) {
        float angles[5] = { 374.0f, 317.0f, 270.0f, 228.0f, 176.0f };

        angle = 0.0f;
        if (num > 1) {
            for (j = 0; j < num; j++) {
                angle += angles[list[j]];
            }
            angle /= num;
        } else {
            angle = angles[last];
        }
        x = 100.0 * cos(M_PI * angle / 180.0);
        z = 100.0 * sin(M_PI * angle / 180.0);
        {
            HuVecF target;

            target.x = this->pos.x + x;
            target.y = 0.0f;
            target.z = this->pos.z + z;
            this->com.target.x = target.x;
            this->com.target.y = target.y;
            this->com.target.z = target.z;
        }
        this->com.arriveF = 0;
    } else {
        this->com.arriveF = 1;
    }
    ret = 1;
    return ret;
}

/* Picks a new wander target after waiting at the last one. */
void fn_1_4CD4(M713_PLAYER *this)
{
    s16 idx;
    s16 idx2;

    if (this->com.arriveF == 1) {
        this->com.wait--;
        if (this->com.wait <= 0) {
            switch (this->com.comDif) {
                case 0:
                case 1:
                    do {
                        idx = frand() % 49;
                    } while (idx == this->com.targetIdx);
                    this->com.targetIdx = idx;
                    this->com.target.x = lbl_1_rodata_278[this->com.targetIdx][0];
                    this->com.target.y = 0.0f;
                    this->com.target.z = lbl_1_rodata_278[this->com.targetIdx][1];
                    this->com.arriveF = 0;
                    break;
                case 2:
                case 3:
                    do {
                        idx2 = frand() % 15;
                    } while (idx2 == this->com.targetIdx);
                    this->com.targetIdx = idx2;
                    this->com.target.x = lbl_1_rodata_400[this->com.targetIdx][0];
                    this->com.target.y = 0.0f;
                    this->com.target.z = lbl_1_rodata_400[this->com.targetIdx][1];
                    this->com.arriveF = 0;
                    break;
            }
        }
    }
}

static inline void M713_Wander(M713_PLAYER *this)
{
    s16 idx;
    s16 idx2;

    if (this->com.arriveF == 1) {
        this->com.wait--;
        if (this->com.wait <= 0) {
            switch (this->com.comDif) {
                case 0:
                case 1:
                    do {
                        idx = frand() % 49;
                    } while (idx == this->com.targetIdx);
                    this->com.targetIdx = idx;
                    this->com.target.x = lbl_1_rodata_278[this->com.targetIdx][0];
                    this->com.target.y = 0.0f;
                    this->com.target.z = lbl_1_rodata_278[this->com.targetIdx][1];
                    this->com.arriveF = 0;
                    break;
                case 2:
                case 3:
                    do {
                        idx2 = frand() % 15;
                    } while (idx2 == this->com.targetIdx);
                    this->com.targetIdx = idx2;
                    this->com.target.x = lbl_1_rodata_400[this->com.targetIdx][0];
                    this->com.target.y = 0.0f;
                    this->com.target.z = lbl_1_rodata_400[this->com.targetIdx][1];
                    this->com.arriveF = 0;
                    break;
            }
        }
    }
}

/* Chases a random player still in, picking a new one every 5 to 8 seconds. */
void fn_1_4E58(M713_PLAYER *this)
{
    s32 i;
    s16 num;
    M713_PLAYER *player;
    s32 state;
    s16 list[4];

    if (this->com.chaseNo != -1) {
        player = lbl_1_bss_0.player[this->com.chaseNo];
        state = player->outF;
        if (state == 1) {
            this->com.chaseTime = 0;
        }
    }
    if (--this->com.chaseTime < 0) {
        num = 0;
        for (i = 0; i < 4; i++) {
            if (this->no != i) {
                player = lbl_1_bss_0.player[i];
                state = player->outF;
                if (state == 0) {
                    list[num++] = i;
                }
            }
        }
        if (num > 0) {
            this->com.chaseNo = list[frand() % num];
        } else {
            this->com.chaseNo = -1;
        }
        this->com.chaseTime = frand() % 180 + 300;
    } else if (this->com.arriveF == 1) {
        if (this->com.chaseNo != -1) {
            HuVecF pos;

            player = lbl_1_bss_0.player[this->com.chaseNo];
            pos = M713_PlayerPos(player);
            this->com.target.x = pos.x;
            this->com.target.y = pos.y;
            this->com.target.z = pos.z;
            this->com.arriveF = 0;
        } else {
            M713_Wander(this);
        }
    }
}

/* Heads for a spot beside the nearest player the computer wants to push. */
void fn_1_515C(M713_PLAYER *this)
{
    s32 i;
    M713_PLAYER *player;
    s16 best;
    s32 state;
    float bestDist;
    float dist;
    float dx;
    float dz;
    float angle;
    float d;
    HuVecF myPos;

    best = -1;
    bestDist = 100000.0f;
    myPos.x = this->pos.x;
    myPos.y = this->pos.y;
    myPos.z = this->pos.z;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_0.player[i];
        if (i == this->no) {
            continue;
        }
        state = player->outF;
        if (state == 1) {
            continue;
        }
        if (fn_1_A59C(&this->com.col, &player->com.col) == 1) {
            if (!(this->com.seenMask & lbl_1_rodata_4FC[i])) {
                this->com.seenMask |= lbl_1_rodata_4FC[i];
                if (100.0f * frandf() < lbl_1_rodata_4AC[this->com.comDif * 2 + 1]) {
                    this->com.avoidMask |= lbl_1_rodata_50C[i];
                }
            }
            if ((this->com.avoidMask & lbl_1_rodata_4FC[i]) || this->hitNo == i) {
                HuVecF pos;
                HuVecF dir;
                {
                    HuVecF tmp = M713_PlayerPos(lbl_1_bss_0.player[i]);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                PSVECSubtract(&pos, &myPos, &dir);
                dist = PSVECMag(&dir);
                if (bestDist > dist) {
                    best = i;
                    bestDist = dist;
                }
            }
        } else {
            this->com.seenMask &= ~lbl_1_rodata_4FC[i];
            this->com.avoidMask &= ~lbl_1_rodata_4FC[i];
        }
    }
    if (best != -1) {
        HuVecF pos;

        player = lbl_1_bss_0.player[best];
        pos = M713_PlayerPos(player);
        dx = pos.x - this->pos.x;
        dz = pos.z - this->pos.z;
        {
            float rad = atan2(dz, dx);

            angle = 57.29578f * rad;
        }
        if (this->com.edgeF == 1 || (this->hitNo != -1 && MgSeqModeGet() == 5)) {
            if (++this->com.dirTime > 5 && this->com.lockF == 0) {
                this->com.dirF ^= 1;
                this->com.dirTime = 0;
            }
        }
        if (this->com.dirF == 0) {
            angle -= this->com.angleOfs;
        } else {
            angle += this->com.angleOfs;
        }
        fn_1_9984(&angle);
        d = this->com.dist;
        dx = d * cos(M_PI * angle / 180.0);
        dz = d * sin(M_PI * angle / 180.0);
        this->com.target.x = pos.x + dx;
        this->com.target.z = pos.z + dz;
        this->com.arriveF = 0;
    }
}

/* Turns to face the player that just bumped this one, and pushes. */
void fn_1_55B4(M713_PLAYER *this)
{
    float dx;
    float dz;
    float angle;

    if (this->hitNo != -1) {
        HuVecF pos;
        M713_PLAYER *player = lbl_1_bss_0.player[this->hitNo];

        pos = M713_PlayerPos(player);
        dx = pos.x - this->pos.x;
        dz = pos.z - this->pos.z;
        {
            float rad = atan2(dz, dx);

            angle = 360.0f - (57.29578f * rad - 90.0f);
        }
        fn_1_9984(&angle);
        this->mgPlayer->actor->rotY = angle;
        this->com.btnB2 = 1;
        this->hitNo = -1;
    }
}

/* Keeps the player beside the nearest player it is pushing. */
void fn_1_56F8(M713_PLAYER *this)
{
    s32 i;
    M713_PLAYER *player;
    s16 best;
    s32 state;
    float bestDist;
    float dist;
    float dx;
    float dz;
    float angle;
    float d;
    HuVecF myPos;

    best = -1;
    bestDist = 100000.0f;
    myPos.x = this->pos.x;
    myPos.y = this->pos.y;
    myPos.z = this->pos.z;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_0.player[i];
        if (i == this->no) {
            continue;
        }
        state = player->outF;
        if (state == 1) {
            continue;
        }
        if (fn_1_A59C(&this->com.col, &player->com.col) == 1) {
            if (!(this->com.seenMask & lbl_1_rodata_4FC[i])) {
                this->com.seenMask |= lbl_1_rodata_4FC[i];
                if (100.0f * frandf() < lbl_1_rodata_4AC[this->com.comDif * 2 + 1]) {
                    this->com.avoidMask |= lbl_1_rodata_50C[i];
                }
            }
            if ((this->com.avoidMask & lbl_1_rodata_4FC[i]) || this->hitNo == i) {
                HuVecF pos;
                HuVecF dir;
                {
                    HuVecF tmp = M713_PlayerPos(lbl_1_bss_0.player[i]);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                PSVECSubtract(&pos, &myPos, &dir);
                dist = PSVECMag(&dir);
                if (bestDist > dist) {
                    best = i;
                    bestDist = dist;
                }
            }
        } else {
            this->com.seenMask &= ~lbl_1_rodata_4FC[i];
            this->com.avoidMask &= ~lbl_1_rodata_4FC[i];
        }
    }
    if (best != -1) {
        HuVecF pos;
        HuVecF newPos;

        player = lbl_1_bss_0.player[best];
        pos = M713_PlayerPos(player);
        dx = pos.x - this->pos.x;
        dz = pos.z - this->pos.z;
        {
            float rad = atan2(dz, dx);

            angle = 57.29578f * rad;
        }
        angle += 180.0f;
        fn_1_9984(&angle);
        d = this->com.dist;
        dx = d * cos(M_PI * angle / 180.0);
        dz = d * sin(M_PI * angle / 180.0);
        newPos.x = pos.x + dx;
        newPos.y = 0.0f;
        newPos.z = pos.z + dz;
        MgActorPosSetRaw(this->mgPlayer->actor, &newPos);
    }
}

void fn_1_5AEC(M713_PLAYER *this)
{
    this->com.stkX = this->com.stkY = 0.0f;
    this->com.btnA = this->com.btnB = 0;
    this->com.btnA2 = this->com.btnB2 = 0;
    this->com.modeAttr = MgPlayerModeAttrCheck(this->mgPlayer, 0x13);
}

/* Walks the computer toward its target. */
void fn_1_5B54(M713_PLAYER *this)
{
    HuVecF dir;
    float dist2;

    if (this->com.arriveF == 1) {
        return;
    }
    dir.x = this->com.target.x - this->pos.x;
    dir.y = 0.0f;
    dir.z = this->com.target.z - this->pos.z;
    dist2 = dir.x * dir.x + dir.z * dir.z;
    this->com.stkX = 5.6f * dir.x;
    this->com.stkY = -(5.6f * dir.z);
    fn_1_9B58(&this->com.stkX, &this->com.stkY, 56.0f);
    fn_1_5DAC(this);
    if (sqrtf(dist2) < 40.0f) {
        this->com.wait = frand() % lbl_1_rodata_4DC[this->com.comDif * 2 + 1] + lbl_1_rodata_4DC[this->com.comDif * 2];
        this->com.arriveF = 1;
    }
    if (fn_1_9A24(this->com.target.x, this->com.target.z) > 590.0f) {
        this->com.wait = 1;
        this->com.arriveF = 1;
    }
}

/* Turns the stick direction at most halfway toward the new direction each frame. */
void fn_1_5DAC(M713_PLAYER *this)
{
    float diff;
    float absDiff;
    float mag;
    float newAngle;
    float angle;
    HuVecF stk = { 0.0f, 0.0f, 0.0f };

    stk.x = this->com.stkX;
    stk.z = this->com.stkY;
    angle = this->com.angle;
    {
        float rad = atan2(stk.z, stk.x);

        newAngle = 57.29578f * rad;
    }
    diff = newAngle - angle;
    absDiff = M713_Fabs(diff);
    mag = PSVECMag(&stk);
    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    diff *= 0.5f;
    angle += diff;
    fn_1_9984(&angle);
    this->com.angle = angle;
    this->com.stkX = mag * cos(M_PI * angle / 180.0);
    this->com.stkY = mag * sin(M_PI * angle / 180.0);
}

/* Sends the computer's stick and buttons. */
void fn_1_5FD8(M713_PLAYER *this)
{
    s32 btnA;
    s32 btnB;
    s32 btnA2;
    s32 btnB2;

    btnA = this->com.btnA ? PAD_BUTTON_A : 0;
    btnB = this->com.btnB ? PAD_BUTTON_B : 0;
    btnA2 = this->com.btnA2 ? PAD_BUTTON_A : 0;
    btnB2 = this->com.btnB2 ? PAD_BUTTON_B : 0;
    MgPlayerPadSet(this->mgPlayer, this->com.stkX, this->com.stkY,
        (HuPadBtnDown[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)) | (btnA2 | btnB2),
        (HuPadBtn[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)) | (btnA | btnB));
}

void fn_1_60F8(M713_PLAYER *this)
{
    s32 chance = frand() % 100;

    if (chance < lbl_1_data_EC[this->com.mood][0]) {
        this->com.mood = 0;
    } else if (chance < lbl_1_data_EC[this->com.mood][1]) {
        this->com.mood = 1;
    } else if (chance < lbl_1_data_EC[this->com.mood][2]) {
        this->com.mood = 2;
    }
}

void fn_1_61D0(void)
{
    lbl_1_bss_120 = 0.016666668f * (0.016666668f * lbl_1_data_E8);
}

