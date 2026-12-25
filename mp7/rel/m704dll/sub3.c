#include "REL/m704dll.h"
#include "game/charman.h"
#include "game/pad.h"

/* The players: each runs along their own lane of track pieces, jumping, sliding and riding
   the lifts, with a computer player that steers by the pieces ahead. */

/* Character motions (MgPlayerCreate's table), then the extra motions. */
unsigned int lbl_1_data_1A8[17] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00001), MP7_DATANUM(0xB00002), MP7_DATANUM(0xB00003), MP7_DATANUM(0xAA006D), MP7_DATANUM(0xB00005), MP7_DATANUM(0xAA003B), MP7_DATANUM(0xB00008), MP7_DATANUM(0xB0000A), MP7_DATANUM(0xB00009), MP7_DATANUM(0xB0000D),
    MP7_DATANUM(0xB0000E), MP7_DATANUM(0xB00010), MP7_DATANUM(0xB00011), MP7_DATANUM(0xB00015), MP7_DATANUM(0xB00015), 0 };
u32 lbl_1_data_1EC[4] = { MP7_DATANUM(0xB0001A), MP7_DATANUM(0xB00022), MP7_DATANUM(0xB00006), MP7_DATANUM(0xB00007) };
float lbl_1_data_1FC = 980.665f;
/* Whether each of the two hit sounds has played this frame. */
u8 lbl_1_data_200[2] = { 0, 0 };
/* The walk and run frames that make a footstep sound, by character (-1 unused). */
s8 lbl_1_data_202[15][4] = { { 10, 32, -1, -1 }, { 20, 40, -1, -1 }, { 12, 37, -1, -1 }, { 4, 25, -1, -1 }, { 5, 30, -1, -1 },
    { 23, 50, -1, -1 }, { 19, 39, -1, -1 }, { 17, 38, -1, -1 }, { 10, 32, -1, -1 }, { 17, 38, -1, -1 }, { 6, 27, -1, -1 },
    { 9, 32, -1, -1 }, { 21, 44, -1, -1 }, { 21, 44, -1, -1 }, { 21, 44, -1, -1 } };
s8 lbl_1_data_23E[15][4] = { { 15, 29, -1, -1 }, { 5, 19, -1, -1 }, { 5, 22, -1, -1 }, { 12, 28, -1, -1 }, { 18, 35, -1, -1 },
    { 0, 16, -1, -1 }, { 12, 28, -1, -1 }, { 14, 30, -1, -1 }, { 10, 32, -1, -1 }, { 14, 30, -1, -1 }, { 6, 23, -1, -1 },
    { 4, 20, -1, -1 }, { 16, 32, -1, -1 }, { 16, 32, -1, -1 }, { 16, 32, -1, -1 } };

M704_PTMF lbl_1_data_27C = { 0, -1, fn_1_7DE0 };
M704_PTMF lbl_1_data_288 = { 0, -1, fn_1_8144 };
M704_PTMF lbl_1_data_294 = { 0, -1, fn_1_92F4 };
M704_PTMF lbl_1_data_2A0 = { 0, -1, fn_1_92F4 };
M704_PTMF lbl_1_data_2AC = { 0, -1, fn_1_8144 };
M704_PTMF lbl_1_data_2B8 = { 0, -1, fn_1_92F4 };
M704_PTMF lbl_1_data_2C4 = { 0, -1, fn_1_8144 };


extern M704_VTBL lbl_1_data_334;

/* Hit sound of each player, and which of the two sound flags it uses. */
const s32 lbl_1_rodata_B48[4] = { 0x500, 0x501, 0x500, 0x501 };
const s32 lbl_1_rodata_B58[4] = { 0, 1, 0, 1 };
const float lbl_1_rodata_B68[4] = { 50.0f, 70.0f, 85.0f, 90.0f };
const float lbl_1_rodata_B78[4] = { 50.0f, 80.0f, 85.0f, 95.0f };
const float lbl_1_rodata_B88[4] = { 5.0f, 60.0f, 87.0f, 100.0f };
const float lbl_1_rodata_B98[4] = { 5.0f, 60.0f, 87.0f, 100.0f };
const float lbl_1_rodata_BA8[4] = { 0.6666667f, 0.5833334f, 0.5f, 0.5f };

static inline void M704_PlayerStateSet(M704_PLAYER *this, M704_PTMF state)
{
    this->state = state;
}

static inline void M704_PlayerMotSet(M704_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

static inline void M704_ColDtor(M704_COLOBJ *member, s16 del)
{
    if (member) {
        if (del > 0) {
            fn_1_47CC(member);
        }
    }
}

static inline void M704_ComDtor(M704_PLAYERCOM *com, s16 del)
{
    if (com) {
        M704_ColDtor(&com->col, 0);
        if (del > 0) {
            fn_1_47CC(com);
        }
    }
}

M704_PLAYER *fn_1_7380(M704_PLAYER *this, s32 no, s32 team)
{
    fn_1_4F8(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_334;
    {
        M704_PLAYERCOM *com = &this->com;

        memset(&com->col, 0, 4);
    }
    memset(&this->mgPlayer, 0, 0xE8);
    memset(&this->com, 0, 0x88);
    this->no = no;
    this->team = team;
    this->padNo = GwPlayerConf[no].padNo;
    this->curMot = 4;
    fn_1_756C(this);
    return this;
}

M704_PLAYERCOM *fn_1_744C(M704_PLAYERCOM *this, s16 del)
{
    if (this) {
        M704_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

M704_PLAYER *fn_1_74A4(M704_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_334;
        fn_1_19758(this->obj100, 1);
        fn_1_1186C(this->objFC, 1);
        fn_1_12280(this->objF8, 1);
        Hu3DLLightKill(this->mdl, this->lightId);
        Hu3DModelKill(this->mdl2);
        Hu3DModelKill(this->mdl);
        MgPlayerColDisable(this->mgPlayer->actor);
        M704_ComDtor(&this->com, 0);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

void fn_1_756C(M704_PLAYER *this)
{
    s32 i;
    M704_OBJF8 *objF8;
    M704_OBJFC *objFC;
    M704_OBJ100 *obj100;

    {
        MGACTOR_PARAM param;
        MGPLAYER_MODE_FUNC modeFunc[18] = { NULL, fn_1_D37C, fn_1_E2EC, NULL, NULL, NULL, NULL, NULL, NULL, NULL, fn_1_E9D4, NULL, NULL, NULL, NULL,
            NULL, NULL, NULL };

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = this->no;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = (COL_NARROW_HOOK)fn_1_7A68;
        param.correctHookParam = (int)this;
        param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_7B98;
        this->mgPlayer = MgPlayerCreate(this->no, &param, 16, 1 << this->no, 0xFFFFFFE3, lbl_1_data_1A8);
        this->mdl = this->mgPlayer->actor->mdlId;
        this->charNo = this->mgPlayer->charNo;
        this->model = &Hu3DData[this->mdl];
        MgActorColAttrSet(this->mgPlayer->actor, 0x100);
        CharModelStepSet(this->charNo, 0);
        CharMotionUpdateSet(this->charNo, MP7_DATANUM(0xB00001), 0);
        CharMotionUpdateSet(this->charNo, MP7_DATANUM(0xB00002), 0);
        CharMotionUpdateSet(this->charNo, MP7_DATANUM(0xAA006D), 0);
        this->cE1 = TRUE;
        objF8 = fn_1_476C(2 * 0x20);
        if (objF8) {
            objF8 = fn_1_1211C(objF8, this->no);
        }
        this->objF8 = objF8;
        objFC = fn_1_476C(2 * 0x20);
        if (objFC) {
            objFC = fn_1_11734(objFC, this->no);
        }
        this->objFC = objFC;
        MgPlayerModeFuncSet(this->mgPlayer, modeFunc);
    }
    MgPlayerVibrateCreate(this->mgPlayer);
    Hu3DModelCameraSet(this->mdl, 1 << this->no);
    MgActorColMaskSet(this->mgPlayer->actor, 1 << this->no);
    this->pos.x = 1020.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    MgActorPosSet(this->mgPlayer->actor, &this->pos);
    this->prevPos.x = this->pos.x;
    this->prevPos.y = this->pos.y;
    this->prevPos.z = this->pos.z;
    this->mgPlayer->actor->rotY = 180.0f;
    Hu3DModelLayerSet(this->mdl, 3);
    Hu3DModelShadowSet(this->mdl);
    Hu3DModelAmbSet(this->mdl, 0.5f, 0.5f, 0.5f);
    this->lightId = Hu3DLLightCreate(this->mdl, 2000.0f, 1000.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(this->mdl, this->lightId);
    Hu3DLLightStaticSet(this->mdl, this->lightId, 1);
    CharEffectLayerSet(4);
    for (i = 0; i < 4; i++) {
        this->motId[i] = (s16)CharMotionCreate(this->charNo, lbl_1_data_1EC[i]);
    }
    CharMotionDataClose(this->charNo);
    this->com.comF = FALSE;
    this->com.col.end.x = 300.0f;
    this->com.col.pos.x = this->pos.x;
    this->com.col.pos.y = this->pos.y;
    this->com.col.pos.z = this->pos.z;
    obj100 = fn_1_476C(2 * 0x64);
    if (obj100) {
        obj100 = fn_1_196AC(obj100, this->no);
    }
    this->obj100 = obj100;
    M704_PlayerStateSet(this, lbl_1_data_27C);
}

void fn_1_79B0(M704_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

/* Collision with another body: the kinds 5 and 6 are hits from the side and from above. */
s32 fn_1_7A68(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 no;

    if (b->type == 0) {
        return FALSE;
    }
    no = a->paramB;
    switch (b->type) {
        case 5: {
            M704_PLAYER *player = lbl_1_bss_0.player[no];

            player->flags |= 0x10;
            {
                HuVecF point = b->point;
                M704_PLAYER *hitPlayer = lbl_1_bss_0.player[no];

                hitPlayer->hitPoint.x = point.x;
                hitPlayer->hitPoint.y = point.y;
                hitPlayer->hitPoint.z = point.z;
            }
            break;
        }
        case 6: {
            M704_PLAYER *player = lbl_1_bss_0.player[no];

            player->flags |= 0x20;
            {
                HuVecF point = b->point;
                M704_PLAYER *hitPlayer = lbl_1_bss_0.player[no];

                hitPlayer->hitPoint.x = point.x;
                hitPlayer->hitPoint.y = point.y;
                hitPlayer->hitPoint.z = point.z;
            }
            break;
        }
    }
    return TRUE;
}

/* Landing on the track: a lift piece slows the race pieces of this player's lane. */
void fn_1_7B98(MGACTOR *actor, int param)
{
    M704_PLAYER *this = (M704_PLAYER *)(uintptr_t)(u32)param;

    if (!this->cE0 && actor->colMesh >= 0x20 && actor->colMesh < 0x30) {
        s32 mode = this->mgPlayer->mode;

        if (mode != 1 && mode != 2) {
            s32 no = this->no;
            M704_OBJ68 *obj68 = lbl_1_bss_0.obj68;
            M704_OBJ38 *obj38 = lbl_1_bss_0.obj38[no];
            M704_OBJ48 *obj48 = lbl_1_bss_0.obj48[no];
            M704_OBJ58 *obj58 = lbl_1_bss_0.obj58[no];
            float speed = this->speed;

            speed += (-1.25f * actor->colNorm.z) / 10.0f;
            fn_1_136A0(obj68, this->no, speed);
            fn_1_1001C(obj38, speed);
            fn_1_10E70(obj58, speed);
            fn_1_11380(obj48, speed);
        }
        {
            M704_LIFT *lift = fn_1_13600(lbl_1_bss_0.obj68, this->no, actor->colMesh);

            this->flags |= 0x40;
            this->lift = lift;
        }
        {
            HuVecF ofs = actor->colNorm;

            this->colOfs.x = ofs.x;
            this->colOfs.y = ofs.y;
            this->colOfs.z = ofs.z;
        }
        this->speed = 0.0f;
        this->cE0 = TRUE;
    }
}

void fn_1_7D60(M704_PLAYER *this)
{
    this->com.comF = TRUE;
}

/* The player's frame: run the state, then follow the lane. */
void fn_1_7D6C(M704_PLAYER *this)
{
    lbl_1_data_200[0] = lbl_1_data_200[1] = 0;
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_PLAYER *))this->state.func)(this);
    }
    this->flags = 0;
    fn_1_A21C(this);
}

/* The start: walk in, then run to the line. */
void fn_1_7DE0(M704_PLAYER *this)
{
    s32 frame;

    fn_1_98C8(this);
    memset(&this->stkX, 0, 0xC);
    fn_1_D098(this);
    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            switch (this->mode) {
                case 0:
                    if (frame >= 30) {
                        this->mode++;
                    }
                    break;
                case 1: {
                    HuVecF stk = { 0.0f, 0.0f, 1.0f };

                    fn_1_3FFC(&stk, 1 << this->no);
                    this->stkX = 56.0f * stk.x;
                    this->stkY = 56.0f * stk.z;
                    this->speed = (-1.25f * this->stkY) / 56.0f;
                    frame -= 30;
                    if (frame >= 105) {
                        this->mode++;
                    }
                    break;
                }
                case 2: {
                    HuVecF stk = { 0.0f, 0.0f, 1.0f };

                    fn_1_3FFC(&stk, 1 << this->no);
                    this->stkX = 56.0f * stk.x;
                    this->stkY = 56.0f * stk.z;
                    this->btnDown |= 0x100;
                    this->speed = (-1.25f * this->stkY) / 56.0f;
                    this->mode++;
                    break;
                }
                case 3: {
                    HuVecF stk = { 0.0f, 0.0f, 1.0f };

                    fn_1_3FFC(&stk, 1 << this->no);
                    this->stkX = 56.0f * stk.x;
                    this->stkY = 56.0f * stk.z;
                    this->speed = (-1.25f * this->stkY) / 56.0f;
                    frame -= 135;
                    if (frame >= 45) {
                        this->speed = 0.0f;
                        this->mode++;
                    }
                    break;
                }
            }
            break;
        case 5:
            this->mode = 0;
            M704_PlayerStateSet(this, lbl_1_data_288);
            break;
    }
    fn_1_AACC(this);
    if (this->com.btnMask & 0x10) {
        this->btn |= 0x100;
    }
    fn_1_9B40(this);
}

/* The race. */
void fn_1_8144(M704_PLAYER *this)
{
    u8 aliveF = FALSE;

    fn_1_98C8(this);
    if (this->com.comF == TRUE) {
        fn_1_B254(this);
    }
    else {
        fn_1_99D4(this);
    }
    aliveF = fn_1_9BF0(this);
    fn_1_AACC(this);
    fn_1_AF14(this);
    fn_1_9B40(this);
    if (!this->cC0) {
        float speed = (-1.25f * this->stkY) / 56.0f;

        this->speed = speed;
    }
    else {
        this->speed = this->fCC;
        this->fCC = 0.0f;
    }
    if (!aliveF && MgSeqModeGet() != 5) {
        this->speed = 0.0f;
        this->mode = 0;
        this->time = 0.0f;
        M704_PlayerStateSet(this, lbl_1_data_294);
    }
}

/* Knocked down: slide back, then get up. */
void fn_1_829C(M704_PLAYER *this)
{
    fn_1_98C8(this);
    memset(&this->stkX, 0, 0xC);
    switch (this->mode) {
        case 0:
            if ((this->time -= 0.01666666753590107f) < 0.0f) {
                this->time = 0.0f;
                this->speed2 = 0.0f;
                this->mode++;
            }
            break;
        case 1:
            if ((this->time += 0.01666666753590107f) > 0.5f) {
                this->time = 0.0f;
                this->mode++;
            }
            break;
        case 2:
            if (this->mgPlayer->stunType == 5) {
                this->mode = 0;
                if (MgSeqModeGet() != 5) {
                    this->speed = 0.0f;
                    this->time = 0.0f;
                    M704_PlayerStateSet(this, lbl_1_data_2A0);
                    return;
                }
                M704_PlayerStateSet(this, lbl_1_data_2AC);
            }
            break;
    }
    this->speed = this->speed2;
    fn_1_AACC(this);
    fn_1_9FB4(this);
    if (this->pos.y < -10.0f) {
        Hu3DModelShadowReset(this->mdl);
    }
    else {
        Hu3DModelShadowSet(this->mdl);
    }
    fn_1_9B40(this);
}

static inline HuVecF M704_Obj100Pos(M704_OBJ100 *obj)
{
    return obj->hookPos;
}

static inline s32 M704_Obj100State(M704_OBJ100 *obj)
{
    return obj->phase;
}

/* Fallen off the track: wait, put the player back on the next lane piece, and spawn them. */
void fn_1_84B4(M704_PLAYER *this)
{
    M704_PARTREF *ref;
    u32 mot;
    float t;
    float d;

    fn_1_98C8(this);
    memset(&this->stkX, 0, 0xC);
    switch (this->mode) {
        case 0:
            fn_1_ACA8(this);
            if (this->pos.y < -500.0f) {
                this->mode++;
            }
            if ((this->time += 0.01666666753590107f) > 2.0f) {
                this->mode++;
            }
            break;
        case 1:
            ref = fn_1_BAC4(this, -100.0f);
            this->speed2 = 0.0f;
            MgPlayerDespawn(this->mgPlayer);
            this->pos.y = -1000.0f;
            mot = this->motId[1];
            M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
            if (ref) {
                s32 unused = 0;
                HuVecF pos = this->pos;

                switch (ref->kind) {
                    case 5: {
                        float laneX[2] = { 860.0f, 1020.0f };

                        t = fn_1_B92C(this, ref);
                        if (t <= -119.0f && t >= -136.0f) {
                            this->fA0 = -0.41666666f;
                        }
                        else {
                            this->fA0 = 0.0f;
                        }
                        if (this->pos.x >= 760.0f && this->pos.x <= 1330.0f) {
                            if (t >= -106.0f) {
                                d = -95.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                pos.x = laneX[0];
                            }
                            else if (t >= -136.0f) {
                                d = -125.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                pos.x = laneX[1];
                            }
                            else if (t >= -166.0f) {
                                d = -155.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                pos.x = laneX[0];
                            }
                        }
                        break;
                    }
                    case 6: {
                        float laneX[3] = { 860.0f, 1020.0f, 1240.0f };

                        t = fn_1_B92C(this, ref);
                        if (t <= -135.0f && t >= -150.0f) {
                            this->fA0 = -0.41666666f;
                        }
                        else {
                            this->fA0 = 0.0f;
                        }
                        if (this->pos.x >= 760.0f && this->pos.x <= 1330.0f) {
                            if (t >= -106.0f) {
                                d = -95.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                if (pos.x < laneX[1]) {
                                    pos.x = laneX[0];
                                }
                                else {
                                    pos.x = laneX[2];
                                }
                            }
                            else if (t >= -135.0f) {
                                d = -125.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                pos.x = laneX[2];
                            }
                            else if (t >= -150.0f) {
                                d = -140.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                pos.x = laneX[1];
                            }
                            else if (t >= -166.0f) {
                                d = -155.0f - t;
                                this->speed2 = d / 60.0f;
                                this->i90 = this->i90 - d;
                                if (pos.x < laneX[1]) {
                                    pos.x = laneX[0];
                                }
                                else {
                                    pos.x = laneX[2];
                                }
                            }
                        }
                        else if (pos.x < 1400.0f) {
                            pos.x = 1400.0f;
                        }
                        break;
                    }
                    default:
                        t = fn_1_B92C(this, ref);
                        if (t < -80.0f) {
                            this->speed2 = -0.41666666f;
                        }
                        else {
                            this->speed2 = 0.0f;
                        }
                        if (pos.x < 1400.0f) {
                            pos.x = 1400.0f;
                        }
                        this->fA0 = 0.0f;
                        break;
                }
                fn_1_19894(this->obj100, pos);
            }
            else {
                HuVecF pos = this->pos;

                this->fA0 = 0.0f;
                if (pos.x < 1400.0f) {
                    pos.x = 1400.0f;
                }
                fn_1_19894(this->obj100, pos);
                if ((this->lap >= 2 && this->laneT < -72.0f) || this->lap >= 3) {
                    this->speed2 = (-72.0f - this->laneT) / 60.0f;
                }
            }
            if (this->mgPlayer->stunType != 0) {
                this->mgPlayer->stunType = 0;
                this->mgPlayer->stunAngle = 180.0f;
                this->mgPlayer->stunTime = 0.0f;
            }
            Hu3DModelAttrReset(this->mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelTPLvlSet(this->mdl, 1.0f);
            this->time = 1.0f;
            this->mode++;
            break;
        case 2:
            if ((this->time -= 0.01666666753590107f) < 0.0f) {
                this->speed2 = 0.0f;
                this->time = 2.0f;
                this->mode++;
            }
            break;
        case 3:
            if ((this->time -= 0.01666666753590107f) < 0.0f) {
                this->time = 1.0f;
                this->speed2 = this->fA0;
                this->mode++;
            }
            break;
        case 4:
            if ((this->time -= 0.01666666753590107f) < 0.0f) {
                this->speed2 = 0.0f;
                this->mode++;
            }
            break;
        case 5:
            if (M704_Obj100State(this->obj100) == 2) {
                Hu3DMotionSet(this->mdl, this->mgPlayer->omObj->mtnId[0]);
                MgPlayerModeSet(this->mgPlayer, 2);
                this->mgPlayer->actor->rotY = 180.0f;
                this->mgPlayer->actor->velY = 0.0f;
                this->mgPlayer->actor->colGroundAttr &= ~0x407F;
                this->mgPlayer->motNo = 3;
                MgPlayerSpawn(this->mgPlayer, &this->pos);
                MgPlayerAttrSet(this->mgPlayer, 1);
                this->mode++;
            }
            break;
        case 6:
            if (this->mgPlayer->mode == 0) {
                MgPlayerAttrReset(this->mgPlayer, 1);
                this->mode = 0;
                this->cC8 = FALSE;
                if (MgSeqModeGet() != 5) {
                    this->speed = 0.0f;
                    this->time = 0.0f;
                    M704_PlayerStateSet(this, lbl_1_data_2B8);
                    return;
                }
                M704_PlayerStateSet(this, lbl_1_data_2C4);
            }
            break;
    }
    if (M704_Obj100State(this->obj100) == 1) {
        HuVecF pos = M704_Obj100Pos(this->obj100);

        pos.y -= 120.0f;
        this->pos.x = pos.x;
        this->pos.y = pos.y;
        this->pos.z = pos.z;
    }
    this->speed = this->speed2;
    MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
    fn_1_AACC(this);
    Hu3DModelPosSetV(this->mdl, &this->pos);
    Hu3DModelRotSet(this->mdl, 0.0f, 180.0f, 0.0f);
    if (this->pos.y < -30.0f) {
        Hu3DModelShadowReset(this->mdl);
    }
    else {
        Hu3DModelShadowSet(this->mdl);
    }
    fn_1_9B40(this);
}

char lbl_1_data_2EC[] = "dmg704-null-bou2";
char lbl_1_data_2FD[] = "dmg704-null-bou1";
M704_PTMF lbl_1_data_310 = { 0, -1, fn_1_829C };
M704_PTMF lbl_1_data_31C = { 0, -1, fn_1_84B4 };
M704_PTMF lbl_1_data_328 = { 0, -1, fn_1_917C };
M704_VTBL lbl_1_data_334 = { NULL, NULL, { fn_1_7D6C } };

/* Riding a lift: stay on it until its top, then step off ahead. */
static inline s16 M704_PartMdl(M704_LIFT *part)
{
    return part->mdl;
}

void fn_1_917C(M704_PLAYER *this)
{
    M704_LIFT *lift = this->lift;
    s16 mdl = M704_PartMdl(lift);
    HuVecF pos;
    float d;

    fn_1_98C8(this);
    memset(&this->stkX, 0, 0xC);
    Hu3DModelObjPosGet(mdl, lbl_1_data_2EC, &pos);
    if (this->pos.x < pos.x) {
        this->pos.x = pos.x;
    }
    Hu3DModelObjPosGet(mdl, lbl_1_data_2FD, &pos);
    d = (500.0f + pos.x) - this->pos.x;
    if (d > 0.0f) {
        this->pos.x += 0.2f * d;
    }
    this->speed = 0.0f;
    this->fCC = 0.0f;
    this->cC0 = FALSE;
    MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
    fn_1_9FB4(this);
    if (this->pos.y < -10.0f) {
        Hu3DModelShadowReset(this->mdl);
    }
    else {
        Hu3DModelShadowSet(this->mdl);
    }
    fn_1_9B40(this);
}

void fn_1_92F0(void) { }

static inline s16 M704_GameWinner(M704_GAME *game)
{
    return game->winner;
}

/* The end: turn to the camera and celebrate or lose. */
void fn_1_92F4(M704_PLAYER *this)
{
    u32 mot;
    M704_GAME *game;

    fn_1_98C8(this);
    MgPlayerPadSet(this->mgPlayer, 0, 0, HuPadBtnDown[this->mgPlayer->padNo] & ~0x300, HuPadBtn[this->mgPlayer->padNo] & ~0x300);
    game = lbl_1_bss_0.game;
    if (game->multiF) {
        fn_1_AF14(this);
        return;
    }
    switch (MgSeqModeGet()) {
        case 6:
        case 7:
            switch (this->mode) {
                case 0:
                    if (M704_GameWinner(lbl_1_bss_0.game) == -1) {
                        this->mode++;
                    }
                    else {
                        this->mode = 0xFF;
                    }
                    break;
                case 1:
                    if ((this->time += 0.01666666753590107f) > 1.0f) {
                        this->mode++;
                    }
                    else {
                        fn_1_9BF0(this);
                    }
                    break;
                case 2:
                    if (this->mgPlayer->mode == 0) {
                        MgPlayerDespawn(this->mgPlayer);
                        Hu3DModelAttrReset(this->mdl, HU3D_ATTR_DISPOFF);
                        mot = this->mgPlayer->omObj->mtnId[1];
                        M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                        this->mode++;
                    }
                    break;
                case 3: {
                    float speed = 3.0f;

                    if (this->mgPlayer->actor->rotY > 0.0f) {
                        if ((this->mgPlayer->actor->rotY -= speed) <= 0.0f) {
                            this->mgPlayer->actor->rotY = 0.0f;
                            this->mode++;
                            mot = this->mgPlayer->omObj->mtnId[0];
                            M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                        }
                    }
                    else if ((this->mgPlayer->actor->rotY += speed) >= 0.0f) {
                        this->mgPlayer->actor->rotY = 0.0f;
                        this->mode++;
                        mot = this->mgPlayer->omObj->mtnId[0];
                        M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                    }
                    Hu3DModelRotSet(this->mdl, 0.0f, this->mgPlayer->actor->rotY, 0.0f);
                    break;
                }
                case 0xFF:
                    game = lbl_1_bss_0.game;
                    if (game->endF) {
                        MgPlayerDespawn(this->mgPlayer);
                        Hu3DModelPosSet(this->mdl, 0.0f, 340.0f, 100.0f);
                        Hu3DModelRotSet(this->mdl, 0.0f, 0.0f, 0.0f);
                        mot = this->mgPlayer->omObj->mtnId[0];
                        M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                        this->mode++;
                    }
                    else {
                        fn_1_9BF0(this);
                    }
                    break;
            }
            break;
        case 8:
            if (this->no == MgSeqFrameNoGet()) {
                MgPlayerDespawn(this->mgPlayer);
                if (this->no == M704_GameWinner(lbl_1_bss_0.game)) {
                    mot = this->motId[2];
                    M704_PlayerMotSet(this, mot, TRUE, TRUE, 4.0f);
                }
                else {
                    mot = this->motId[3];
                    M704_PlayerMotSet(this, mot, TRUE, TRUE, 4.0f);
                }
            }
            break;
    }
}

static inline s32 M704_Obj38Lane(M704_OBJ38 *obj)
{
    return obj->lane;
}

static inline s32 M704_Obj38Lap(M704_OBJ38 *obj)
{
    return obj->lap;
}

static inline float M704_Obj38LaneT(M704_OBJ38 *obj)
{
    return obj->laneT;
}

/* Start of a frame: keep the last position and read where the lane is. */
void fn_1_98C8(M704_PLAYER *this)
{
    this->prevPos.x = this->pos.x;
    this->prevPos.y = this->pos.y;
    this->prevPos.z = this->pos.z;
    MgActorPosGet(this->mgPlayer->actor, &this->pos);
    this->lane = M704_Obj38Lane(lbl_1_bss_0.obj38[this->no]);
    this->lap = M704_Obj38Lap(lbl_1_bss_0.obj38[this->no]);
    this->prevLaneT = this->laneT;
    this->laneT = M704_Obj38LaneT(lbl_1_bss_0.obj38[this->no]);
    this->speed = 0.0f;
    this->cE0 = FALSE;
    this->cC0 = FALSE;
}

/* Reads the pad; the stick can only push forward. */
void fn_1_99D4(M704_PLAYER *this)
{
    memset(&this->stkX, 0, 0xC);
    this->btnDown = HuPadBtnDown[this->padNo];
    this->btn = HuPadBtn[this->padNo];
    this->stkX = HuPadStkX[this->padNo];
    this->stkY = HuPadStkY[this->padNo];
    this->stkY = this->stkY > 56.0f ? 56.0f : (this->stkY < 0.0f ? 0.0f : this->stkY);
}

/* Hands the stick and buttons to the player. */
void fn_1_9B40(M704_PLAYER *this)
{
    MgPlayerPadSet(this->mgPlayer, (s8)this->stkX, (s8)this->stkY, this->btnDown | (HuPadBtnDown[this->mgPlayer->padNo] & ~0x300),
        this->btn | (HuPadBtn[this->mgPlayer->padNo] & ~0x300));
}

/* Hit by another player: be knocked down away from them. Returns whether the player is still
   running. */
u8 fn_1_9BF0(M704_PLAYER *this)
{
    u8 ret = FALSE;

    if ((this->flags & 0x10) || (this->flags & 0x20)) {
        if (this->mgPlayer->stunType != 5) {
            HuVecF point = this->hitPoint;
            HuVecF dir;
            float angle;

            PSVECSubtract(&this->pos, &point, &dir);
            angle = 57.29578f * (float)atan2(dir.x, dir.z);
            if (angle > 60.0f && angle < 120.0f) {
                if (angle < 90.0f) {
                    angle = 60.0f;
                }
                else {
                    angle = 120.0f;
                }
            }
            else if (angle > -120.0f && angle < -60.0f) {
                if (angle > -90.0f) {
                    angle = -60.0f;
                }
                else {
                    angle = -120.0f;
                }
            }
            MgPlayerStunSet(this->mgPlayer, 2, angle, 120);
            this->time = 0.7500000596046448f;
            this->speed2 = 0.3333333432674408 * cos(M_PI * angle / 180.0);
            this->mode = 0;
            omVibrate(this->no, 45, 7, 3);
            if (!lbl_1_data_200[lbl_1_rodata_B58[this->no]]) {
                HuAudFXPlay(lbl_1_rodata_B48[this->no]);
                lbl_1_data_200[lbl_1_rodata_B58[this->no]] = TRUE;
            }
            M704_PlayerStateSet(this, lbl_1_data_310);
            ret = TRUE;
        }
        else if (this->stkY > 0.0f && this->pos.y < 80.0f && this->pos.z > this->hitPoint.z) {
            this->fCC = 0.0f;
            this->cC0 = TRUE;
        }
        return ret;
    }
    if (fn_1_A070(this)) {
        return TRUE;
    }
    if (this->pos.y < -10.0f) {
        memset(&this->stkX, 0, 0xC);
        fn_1_ACA8(this);
        if (fn_1_9FB4(this)) {
            return TRUE;
        }
    }
    return ret;
}

/* Fallen below the track: start the fall. */
u8 fn_1_9FB4(M704_PLAYER *this)
{
    if (this->pos.y < -100.0f) {
        this->mode = 0;
        this->time = 0.0f;
        this->cC8 = TRUE;
        omVibrate(this->no, 20, 20, 0);
        M704_PlayerStateSet(this, lbl_1_data_31C);
        return TRUE;
    }
    return FALSE;
}

/* On a lift: once past its step, ride it; while it moves, go with it. */
u8 fn_1_A070(M704_PLAYER *this)
{
    if (this->flags & 0x40) {
        M704_LIFT *lift = this->lift;
        s16 mdl = lift->mdl;
        float time = Hu3DMotionTimeGet(mdl);
        s32 mode = this->mgPlayer->mode;
        HuVecF pos;

        Hu3DModelObjPosGet(mdl, lbl_1_data_2EC, &pos);
        if (this->pos.x >= pos.x && time < 18.0f) {
            memset(&this->stkX, 0, 0xC);
            this->mode = 0;
            this->time = 0.0f;
            this->cC8 = TRUE;
            M704_PlayerStateSet(this, lbl_1_data_328);
            return TRUE;
        }
        if (mode == 1 || mode == 2) {
            HuVecF ofs = this->colOfs;
            float t = M704_PartCallF(lift, 0);

            this->fCC = -1.25f * -ofs.z;
            this->fCC *= 2.0f;
            this->cC0 = TRUE;
        }
    }
    return FALSE;
}

/* Keeps the character's sounds in step with its motion. */
void fn_1_A21C(M704_PLAYER *this)
{
    s16 mot1;
    s16 mot2;
    s32 i;
    s32 j;
    s16 no1;
    s16 no2;

    if (this->cE1) {
        mot1 = -1;
        mot2 = -1;
        if (this->model->motId != -1) {
            for (i = 0; i < 32; i++) {
                if (this->model->motId == this->mgPlayer->omObj->mtnId[i]) {
                    mot1 = lbl_1_data_1A8[i];
                    no1 = i;
                    break;
                }
            }
        }
        if (this->model->motIdShift != -1) {
            for (j = 0; j < 32; j++) {
                if (this->model->motIdShift == this->mgPlayer->omObj->mtnId[j]) {
                    mot2 = lbl_1_data_1A8[j];
                    no2 = j;
                    break;
                }
            }
        }
        if (mot1 != -1 && mot1 != -1) {
            fn_1_A3BC(this, mot1, this->model->motWork.time, 0);
        }
        if (this->model->motIdShift != -1 && mot2 != -1) {
            fn_1_A3BC(this, mot2, this->model->motShiftWork.time, 1);
        }
    }
}

/* Dust and footstep sounds for the walk, run and landing motions. */
void fn_1_A3BC(M704_PLAYER *this, s16 mot, s16 frame, u8 shiftF)
{
    s32 i;
    s32 j;
    HuVecF vel;
    HuVecF pos;

    switch (mot) {
        case 1:
            if (!shiftF && this->model->motWork.speed <= 0.5) {
                break;
            }
            if (shiftF && this->model->motShiftWork.speed <= 0.5) {
                break;
            }
            if ((frame & 0xF) == 1) {
                vel.x = 2.0 * -sin(M_PI * this->model->rot.y / 180.0);
                vel.y = 1.0 + 0.1 * frandmod(10);
                vel.z = 2.0 * -cos(M_PI * this->model->rot.y / 180.0);
                pos.x = this->model->pos.x + this->model->scale.x * (-25.0f + 50.0f * frandf());
                pos.y = this->model->pos.y;
                pos.z = this->model->pos.z + this->model->scale.x * (-25.0f + 50.0f * frandf());
                if (this->charNo == 11) {
                    pos.x += 40.0 * -sin(M_PI * this->model->rot.y / 180.0);
                    pos.z += 40.0 * -cos(M_PI * this->model->rot.y / 180.0);
                }
                fn_1_122F8(this->objF8, pos, vel);
            }
            for (i = 0; i < 4; i++) {
                if (frame == lbl_1_data_202[this->charNo][i]) {
                    fn_1_D1B4(this->no, this->charNo, 0xAB, 0);
                    break;
                }
            }
            break;
        case 2:
            if (!shiftF && this->model->motWork.speed <= 0.5) {
                break;
            }
            if (shiftF && this->model->motShiftWork.speed <= 0.5) {
                break;
            }
            if ((frame & 7) == 1) {
                vel.x = 4.0 * -sin(M_PI * this->model->rot.y / 180.0);
                vel.y = 2.0 + 0.1 * frandmod(10);
                vel.z = 4.0 * -cos(M_PI * this->model->rot.y / 180.0);
                pos.x = this->model->pos.x + this->model->scale.x * (-25.0f + 50.0f * frandf());
                pos.y = this->model->pos.y;
                pos.z = this->model->pos.z + this->model->scale.x * (-25.0f + 50.0f * frandf());
                if (this->charNo == 11) {
                    pos.x += 40.0 * -sin(M_PI * this->model->rot.y / 180.0);
                    pos.z += 40.0 * -cos(M_PI * this->model->rot.y / 180.0);
                }
                fn_1_122F8(this->objF8, pos, vel);
            }
            for (j = 0; j < 4; j++) {
                if (frame == lbl_1_data_23E[this->charNo][j]) {
                    fn_1_D1B4(this->no, this->charNo, 0xAF, 0);
                    break;
                }
            }
            break;
        case 0x6D:
            if (frame == 1) {
                fn_1_118E4(this->objFC, this->model->pos);
                fn_1_D1B4(this->no, this->charNo, 0xB3, 0);
            }
            break;
    }
}

static inline float M704_Fabs(float x)
{
    return fabs(x);
}

/* Keeps the player on the track: inside its ends, in its lane, and not jumping sideways. */
void fn_1_AACC(M704_PLAYER *this)
{
    float d;

    MgActorPosGet(this->mgPlayer->actor, &this->pos);
    this->pos.z = 0.0f;
    if (this->pos.x < 860.0f) {
        this->pos.x = 860.0f;
    }
    else if (this->pos.x > 1200.0f) {
        if (this->lane < 5) {
            this->pos.x = 1200.0f;
        }
        else if (this->lane >= 8) {
            if ((this->lap >= 2 && this->laneT <= -82.0f) || this->lap >= 3) {
                this->cC0 = TRUE;
                this->fCC = 0.0f;
                if (this->prevLaneT <= -84.0f || this->lap >= 3) {
                    this->pos.x = this->prevPos.x;
                }
            }
        }
    }
    if (!this->cC8) {
        d = M704_Fabs(this->pos.x - this->prevPos.x);
        if (d >= 100.0f) {
            this->pos.x = this->prevPos.x;
        }
    }
    MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
}

/* Falling: drift toward the nearest lane. */
void fn_1_ACA8(M704_PLAYER *this)
{
    float laneX[3] = { 860.0f, 1020.0f, 1240.0f };
    M704_PARTREF *ref;
    float t;
    float d;

    if (this->pos.x <= 1330.0f) {
        ref = fn_1_BAC4(this, -100.0f);
        t = fn_1_B92C(this, ref);
        {
            HuVecF pos = this->pos;

            if (t >= -106.0f) {
                if (pos.x < laneX[1]) {
                    pos.x = laneX[0];
                }
                else {
                    pos.x = laneX[2];
                }
            }
            else if (t >= -135.0f) {
                pos.x = laneX[2];
            }
            else if (t >= -150.0f) {
                pos.x = laneX[1];
            }
            else if (t >= -166.0f) {
                if (pos.x < laneX[1]) {
                    pos.x = laneX[0];
                }
                else {
                    pos.x = laneX[2];
                }
            }
            d = pos.x - this->pos.x;
        }
        if (d < -45.0f) {
            this->pos.x -= 7.0f;
        }
        else if (d > 45.0f) {
            this->pos.x += 7.0f;
        }
        MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
    }
    else {
        d = 1400.0f - this->pos.x;
        if (d > 0.0f) {
            this->pos.x += 0.1f;
        }
        MgActorPosSetRaw(this->mgPlayer->actor, &this->pos);
    }
}

/* In the multi-timer mode: once at the goal, turn to the camera and wait. */
void fn_1_AF14(M704_PLAYER *this)
{
    s32 no = this->no;
    M704_GAME *game = lbl_1_bss_0.game;
    u32 mot;

    if (game->doneF[no]) {
        switch (this->mode2) {
            case 0:
                if ((this->time += 0.01666666753590107f) > 1.0f) {
                    this->mode++;
                }
                else {
                    fn_1_9BF0(this);
                }
                break;
            case 1:
                if (this->mgPlayer->mode == 0) {
                    MgPlayerDespawn(this->mgPlayer);
                    Hu3DModelAttrReset(this->mdl, HU3D_ATTR_DISPOFF);
                    mot = this->mgPlayer->omObj->mtnId[1];
                    M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                    this->mode2++;
                }
                break;
            case 2: {
                float speed = 3.0f;

                if (this->mgPlayer->actor->rotY > 0.0f) {
                    if ((this->mgPlayer->actor->rotY -= speed) <= 0.0f) {
                        this->mgPlayer->actor->rotY = 0.0f;
                        this->mode2++;
                        mot = this->mgPlayer->omObj->mtnId[0];
                        M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                    }
                }
                else if ((this->mgPlayer->actor->rotY += speed) >= 0.0f) {
                    this->mgPlayer->actor->rotY = 0.0f;
                    this->mode2++;
                    mot = this->mgPlayer->omObj->mtnId[0];
                    M704_PlayerMotSet(this, mot, TRUE, FALSE, 4.0f);
                }
                Hu3DModelRotSet(this->mdl, 0.0f, this->mgPlayer->actor->rotY, 0.0f);
                break;
            }
        }
        memset(&this->stkX, 0, 0xC);
    }
}

/* The computer: look at the piece ahead, steer, and jump with a chance of a late press. */
void fn_1_B254(M704_PLAYER *this)
{
    fn_1_D098(this);
    this->com.kind = 0;
    this->com.col.pos.x = this->pos.x;
    this->com.col.pos.y = this->pos.y;
    this->com.col.pos.z = this->pos.z;
    if (this->com.jumpTimer > 0.0f) {
        this->com.jumpTimer -= 0.01666666753590107f;
        fn_1_B3E4(this);
        this->com.btnDown &= ~0x100;
        this->com.btn &= ~0x100;
    }
    else {
        this->com.jumpTimer = 0.0f;
        if (!fn_1_BCB4(this)) {
            fn_1_B3E4(this);
            this->com.i18 = 0;
            this->com.i1C = 0;
        }
    }
    if ((this->com.btnDown & 0x100) && this->com.kind != 4 && this->com.kind != 6
        && 100.0f * frandf() >= lbl_1_rodata_B78[this->com.comDif]) {
        this->com.btnDown &= ~0x100;
        this->com.jumpTimer = 0.5f;
    }
    if (this->com.btnMask & 0x10) {
        this->com.btn |= 0x100;
    }
    fn_1_D0E4(this);
}

/* The computer's steering when nothing is ahead: go straight, or weave to one side. */
void fn_1_B3E4(M704_PLAYER *this)
{
    HuVecF stk;
    float r;
    float d;

    stk.x = stk.y = stk.z = 0.0f;
    if (this->pos.x <= 910.0f) {
        this->com.timer = 0.0f;
    }
    else if (this->pos.x >= 1150.0f) {
        this->com.timer = 0.0f;
    }
    if ((this->com.timer -= 0.01666666753590107f) < 0.0f) {
        r = 100.0f * frandf();
        if (r < lbl_1_rodata_B68[this->com.comDif]) {
            this->com.mode = 1;
        }
        else {
            s32 mode[2] = { 2, 3 };

            this->com.mode = mode[frand() & 1];
        }
        this->com.timer = 5.0f;
    }
    switch (this->com.mode) {
        case 1:
            fn_1_B6C8(this);
            return;
        case 2:
            if (135.0f != this->com.angle) {
                d = 135.0f - this->com.angle;
                this->com.angle += 0.1f * d;
            }
            break;
        case 3:
            if (45.0f != this->com.angle) {
                d = 45.0f - this->com.angle;
                this->com.angle += 0.1f * d;
            }
            break;
    }
    stk.x = cos(M_PI * this->com.angle / 180.0);
    stk.z = sin(M_PI * this->com.angle / 180.0);
    fn_1_3FFC(&stk, 1 << this->no);
    this->com.stkX = 56.0f * stk.x;
    this->com.stkY = 56.0f * stk.z;
}

/* The computer's steering back to the middle lane. */
void fn_1_B6C8(M704_PLAYER *this)
{
    float dx = 1020.0f - this->pos.x;
    HuVecF stk;
    float target;

    stk.x = stk.y = stk.z = 0.0f;
    if (M704_Fabs(dx) < 30.0f) {
        target = 90.0f;
    }
    else if (dx >= 0.0f) {
        target = 90.0f - (45.0f * M704_Fabs(dx)) / 340.0f;
    }
    else {
        target = 90.0f + (45.0f * M704_Fabs(dx)) / 340.0f;
    }
    this->com.angle += 0.1f * (target - this->com.angle);
    stk.x = cos(M_PI * this->com.angle / 180.0);
    stk.z = sin(M_PI * this->com.angle / 180.0);
    fn_1_3FFC(&stk, 1 << this->no);
    this->com.stkX = 56.0f * stk.x;
    this->com.stkY = 56.0f * stk.z;
}

/* How far the player is from a piece (negative: it is ahead). */
float fn_1_B92C(M704_PLAYER *this, M704_PARTREF *ref)
{
    if (!ref) {
        return 0.0f;
    }
    switch (ref->kind) {
        case 2:
            return M704_PartCallF(ref->part, 0);
        case 3:
            return M704_PartCallF(ref->part, 0);
        case 4:
            return M704_PartCallF(ref->part, 0);
        case 5:
        case 6:
            return M704_PartCallF(ref->part, 0);
        default:
            return 0.0f;
    }
}

float fn_1_BA14(M704_PLAYER *this, M704_PARTREF *ref)
{
    switch (ref->kind) {
        case 2:
            return M704_PartCallF(ref->part, 3);
        case 3:
            return M704_PartCallF(ref->part, 3);
        case 4:
            return M704_PartCallF(ref->part, 3);
        default:
            return 0.0f;
    }
}

static inline M704_PARTREF *M704_LanePart(s32 no, s32 i)
{
    M704_OBJ68 *obj68 = lbl_1_bss_0.obj68;

    return &obj68->lane[no].part[i];
}

static inline float M704_PartDist(M704_PARTREF *ref)
{
    if (!ref) {
        return 0.0f;
    }
    switch (ref->kind) {
        case 2:
            return M704_PartCallF(ref->part, 0);
        case 3:
            return M704_PartCallF(ref->part, 0);
        case 4:
            return M704_PartCallF(ref->part, 0);
        case 5:
        case 6:
            return M704_PartCallF(ref->part, 0);
        default:
            return 0.0f;
    }
}

/* The nearest piece in the player's lane that is no more than ofs behind. */
M704_PARTREF *fn_1_BAC4(M704_PLAYER *this, float ofs)
{
    s32 i;
    M704_PARTREF *best = NULL;
    float bestDist;

    for (i = 0; i < 16; i++) {
        M704_PARTREF *ref = M704_LanePart(this->no, i);

        if (ref->part) {
            float dist = M704_PartDist(ref);
            float limit = ofs;

            switch (ref->kind) {
                case 2:
                    break;
                case 5:
                case 6:
                    limit -= 90.0f;
                    break;
            }
            if (dist >= limit && (!best || bestDist > dist)) {
                best = ref;
                bestDist = dist;
            }
        }
    }
    return best;
}

/* The computer's look at the next piece: each kind has its own way over it. */
u8 fn_1_BCB4(M704_PLAYER *this)
{
    s32 i;
    M704_PARTREF *best = NULL;
    float bestDist;
    float dist;

    for (i = 0; i < 16; i++) {
        M704_PARTREF *ref = M704_LanePart(this->no, i);

        if (ref->part) {
            float d = M704_PartDist(ref);
            float limit = -90.0f;

            switch (ref->kind) {
                case 2:
                    break;
                case 5:
                case 6:
                    limit -= 90.0f;
                    break;
            }
            if (d >= limit && (!best || bestDist > d)) {
                best = ref;
                bestDist = d;
            }
        }
    }
    {
        M704_PARTREF *ref = best;

        dist = M704_PartDist(ref);
        if (!ref) {
            return FALSE;
        }
        if (dist >= 0.0f) {
            return FALSE;
        }
        this->com.kind = ref->kind;
        switch (ref->kind) {
            case 2:
                return fn_1_C0F4(this, ref, M704_Fabs(dist));
            case 3:
                return fn_1_C444(this, ref, M704_Fabs(dist));
            case 4:
                return fn_1_C83C(this, ref, M704_Fabs(dist));
            case 5:
                return fn_1_C9C0(this, ref, dist);
            case 6:
                return fn_1_CCF0(this, ref, dist);
        }
    }
    return FALSE;
}

static inline float M704_PartCenter(M704_PARTREF *ref)
{
    switch (ref->kind) {
        case 2:
            return M704_PartCallF(ref->part, 3);
        case 3:
            return M704_PartCallF(ref->part, 3);
        case 4:
            return M704_PartCallF(ref->part, 3);
        default:
            return 0.0f;
    }
}

/* A gap (kind 2): steer to its middle and jump close to it. */
u8 fn_1_C0F4(M704_PLAYER *this, M704_PARTREF *ref, float dist)
{
    M704_PART *part = ref->part;
    M704_COLOBJ *col = (M704_COLOBJ *)((u8 *)part + 0x58);
    float center;
    float ofs;
    float d;
    HuVecF stk;

    if (!fn_1_182F0(&this->com.col, col)) {
        return FALSE;
    }
    center = M704_PartCenter(ref);
    ofs = (45.0f * dist) / 90.0f;
    d = M704_Fabs(center - this->pos.x);
    stk.x = stk.y = stk.z = 0.0f;
    if (center < this->pos.x) {
        this->com.angle += 0.2f * ((90.0f - ofs) - this->com.angle);
    }
    else {
        this->com.angle += 0.2f * ((90.0f + ofs) - this->com.angle);
    }
    stk.x = cos(M_PI * this->com.angle / 180.0);
    stk.z = sin(M_PI * this->com.angle / 180.0);
    fn_1_3FFC(&stk, 1 << this->no);
    this->com.stkX = 56.0f * stk.x;
    this->com.stkY = 56.0f * stk.z;
    if (d < 150.0 && !(this->com.btnMask & 0x10)) {
        this->com.btnDown |= 0x100;
    }
    return TRUE;
}

static inline HuVecF M704_PartPos(M704_PART *part)
{
    return *(HuVecF *)((u8 *)part + 0x3C);
}

/* A wall (kind 3): steer around it and jump when it is near. */
u8 fn_1_C444(M704_PLAYER *this, M704_PARTREF *ref, float dist)
{
    M704_PART *part = ref->part;
    M704_COLOBJ *col = (M704_COLOBJ *)((u8 *)part + 0x6C);
    float center;
    s16 side;
    float ofs;
    float d;
    float target;
    HuVecF stk;

    if (!fn_1_182F0(&this->com.col, col)) {
        return FALSE;
    }
    center = M704_PartCenter(ref);
    side = *(s16 *)((u8 *)part + 0x4C);
    ofs = (45.0f * dist) / 90.0f;
    d = M704_Fabs(center - this->pos.x);
    if (d < 50.0f) {
        if (side == 0) {
            target = 90.0f - ofs;
        }
        else {
            target = 90.0f + ofs;
        }
    }
    else if (center < this->pos.x) {
        target = 90.0f - ofs;
    }
    else {
        target = 90.0f + ofs;
    }
    this->com.angle += 0.2f * (target - this->com.angle);
    stk.x = cos(M_PI * this->com.angle / 180.0);
    stk.z = sin(M_PI * this->com.angle / 180.0);
    fn_1_3FFC(&stk, 1 << this->no);
    this->com.stkX = 56.0f * stk.x;
    this->com.stkY = 56.0f * stk.z;
    {
        HuVecF pos;
        HuVecF partPos;
        HuVecF dir;

        pos.x = this->pos.x;
        pos.y = this->pos.y;
        pos.z = this->pos.z;
        {
            HuVecF tmp = M704_PartPos(part);

            partPos.x = tmp.x;
            partPos.y = tmp.y;
            partPos.z = tmp.z;
        }
        pos.y = 0.0f;
        partPos.y = 0.0f;
        PSVECSubtract(&pos, &partPos, &dir);
        if (PSVECMag(&dir) < 600.0f && dist >= 70.0f && !(this->com.btnMask & 0x10)) {
            this->com.btnDown |= 0x100;
        }
    }
    return TRUE;
}

/* A hurdle (kind 4): jump at a time set by the computer's level. */
u8 fn_1_C83C(M704_PLAYER *this, M704_PARTREF *ref, float dist)
{
    M704_PART *part = ref->part;
    float r;

    if (dist <= 80.0f) {
        return FALSE;
    }
    switch (this->com.i18) {
        case 0:
            r = 100.0f * frandf();
            if (r >= lbl_1_rodata_B88[this->com.comDif]) {
                this->com.i18 = 2;
            }
            else {
                this->com.i18++;
                this->com.wait = lbl_1_rodata_BA8[this->com.comDif];
            }
            break;
        case 1:
            if ((this->com.wait -= 0.01666666753590107f) < 0.0f) {
                this->com.wait = 0.0f;
                this->com.i18++;
            }
            break;
        case 2:
            if (!(this->com.btnMask & 0x10)) {
                this->com.btnDown |= 0x100;
            }
            fn_1_B3E4(this);
            break;
    }
    return TRUE;
}

static inline void M704_ComSteerMiddle(M704_PLAYER *this)
{
    float dx = 1020.0f - this->pos.x;
    HuVecF stk;
    float target;

    stk.x = stk.y = stk.z = 0.0f;
    if (M704_Fabs(dx) < 30.0f) {
        target = 90.0f;
    }
    else if (dx >= 0.0f) {
        target = 90.0f - (45.0f * M704_Fabs(dx)) / 340.0f;
    }
    else {
        target = 90.0f + (45.0f * M704_Fabs(dx)) / 340.0f;
    }
    this->com.angle += 0.1f * (target - this->com.angle);
    stk.x = cos(M_PI * this->com.angle / 180.0);
    stk.z = sin(M_PI * this->com.angle / 180.0);
    fn_1_3FFC(&stk, 1 << this->no);
    this->com.stkX = 56.0f * stk.x;
    this->com.stkY = 56.0f * stk.z;
}

/* A lift (kind 5): jump on it at the right distance and stay in the middle. */
u8 fn_1_C9C0(M704_PLAYER *this, M704_PARTREF *ref, float dist)
{
    if (dist <= -115.0f && dist >= -135.0f && !(this->com.btnMask & 0x10)) {
        this->com.btnDown |= 0x100;
    }
    M704_ComSteerMiddle(this);
    return TRUE;
}

/* A high lift (kind 6): decide once whether to jump for it. */
u8 fn_1_CCF0(M704_PLAYER *this, M704_PARTREF *ref, float dist)
{
    float r;

    switch (this->com.i1C) {
        case 0:
            r = 100.0f * frandf();
            if (r >= lbl_1_rodata_B98[this->com.comDif]) {
                this->com.i1C = 2;
            }
            else {
                this->com.i1C++;
            }
            break;
        case 1:
            if (dist <= -130.0f && dist >= -150.0f && !(this->com.btnMask & 0x10)) {
                this->com.btnDown |= 0x100;
            }
            break;
    }
    M704_ComSteerMiddle(this);
    return TRUE;
}

void fn_1_D098(M704_PLAYER *this)
{
    memset(&this->com.stkX, 0, 0xC);
    this->com.btnMask = MgPlayerModeAttrCheck(this->mgPlayer, 0x13);
}

/* Hands the computer's stick and buttons to the player. */
void fn_1_D0E4(M704_PLAYER *this)
{
    MgPlayerPadSet(this->mgPlayer, (s8)this->com.stkX, (s8)this->com.stkY, this->com.btnDown | (HuPadBtnDown[this->mgPlayer->padNo] & ~0x300),
        this->com.btn | (HuPadBtn[this->mgPlayer->padNo] & ~0x300));
    this->stkX = this->com.stkX;
    this->stkY = this->com.stkY;
    this->btnDown = this->com.btnDown;
    this->btn = this->com.btn;
}

s32 fn_1_D1B4(s16 no, s16 charNo, s16 seNo, u8 flag)
{
    if (flag & 1) {
        return -1;
    }
    if (!(seNo & 0x8000)) {
        return _CharFXPlay(charNo, seNo, flag);
    }
    seNo &= 0x7FFF;
    if (flag & 1) {
        return -1;
    }
    return (s16)HuAudFXPlay(seNo);
}

static inline u8 M704_PlayerE1(M704_PLAYER *player)
{
    return player->cE1;
}

static inline s32 M704_CharFX(s16 charNo, s16 seNo)
{
    if (!(seNo & 0x8000)) {
        return _CharFXPlay(charNo, seNo, 0);
    }
    seNo &= 0x7FFF;
    return (s16)HuAudFXPlay(seNo);
}

static inline void M704_Land(MGPLAYER *mgPlayer)
{
    s16 no = mgPlayer->playerNo;
    HuVecF pos;

    MgActorPosGet(mgPlayer->actor, &pos);
    Hu3DModelPosSet(mgPlayer->actor->mdlId, pos.x, pos.y, pos.z);
    if (M704_PlayerE1(lbl_1_bss_0.player[no]) == TRUE) {
        HuVecF dustPos = pos;

        fn_1_118E4(lbl_1_bss_0.player[no]->objFC, dustPos);
        M704_CharFX(mgPlayer->charNo, 0xB3);
    }
    else {
        CharModelLandDustCreateStep(mgPlayer->charNo, &pos);
    }
}

/* Landing: the dust and the sound. */
void fn_1_D254(MGPLAYER *mgPlayer)
{
    s16 no = mgPlayer->playerNo;
    HuVecF pos;

    MgActorPosGet(mgPlayer->actor, &pos);
    Hu3DModelPosSet(mgPlayer->actor->mdlId, pos.x, pos.y, pos.z);
    if (M704_PlayerE1(lbl_1_bss_0.player[no]) == TRUE) {
        HuVecF dustPos = pos;

        fn_1_118E4(lbl_1_bss_0.player[no]->objFC, dustPos);
        M704_CharFX(mgPlayer->charNo, 0xB3);
    }
    else {
        CharModelLandDustCreateStep(mgPlayer->charNo, &pos);
    }
}

static inline float M704_JumpVel(MGACTOR *actor, float height)
{
    if (actor->gravity != 0.0f) {
        return actor->gravity + actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (height / actor->gravity))) * 0.5f);
    }
    return 0.0f;
}

static inline void M704_ModeMotSet(MGPLAYER *player, u16 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[motNo], 0.0f, shift, attr);
        player->motNo = motNo;
    }
}

static inline float M704_StkMag2(MGPLAYER *player)
{
    HuVecF stk;

    stk.x = HuPadStkX[player->padNo] / 5.6f;
    stk.y = 0.0f;
    stk.z = HuPadStkY[player->padNo] / 5.6f;
    return stk.z * stk.z + (stk.x * stk.x + stk.y * stk.y);
}

/* The jump: hold A to jump higher; land into a squat or straight into the walk. */
void fn_1_D37C(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            M704_ModeMotSet(player, 3, 1.0f, 0);
            player->actor->velY = M704_JumpVel(player->actor, 25000.0f);
            MgPlayerModeAttrSet(player, 0x10);
            player->timer = 1.0f;
            player->subMode = 1;
            break;
        case 1:
            player->actor->velY = M704_JumpVel(player->actor, 25000.0f) - player->timer * player->actor->gravity;
            if (player->timer >= 10.0f) {
                player->timer = 0.0f;
                player->subMode = 2;
            }
            else if (((player->actor->colGroundAttr & 0x7F) && player->actor->colNorm.y > 0.0f || (player->actor->colGroundAttr & 0x4000))
                && player->actor->velY < 0.001) {
                if (M704_StkMag2(player) < 25.0f) {
                    M704_ModeMotSet(player, 4, 5.0f, 0);
                    MgPlayerAttrSet(player, 0x300);
                    player->timer = 10.0f;
                    player->subMode = 3;
                }
                else {
                    MgPlayerModeSet(player, 0);
                    M704_ModeMotSet(player, 0, 5.0f, 0x40000001);
                }
            }
            else if (!MgPlayerAttrCheck(player, 1) && !(HuPadBtn[player->padNo] & 0x100)) {
                player->actor->velY = M704_JumpVel(player->actor, 4000.0f);
                player->timer = 0.0f;
                player->subMode = 2;
            }
            player->timer += 1.0f;
            break;
        case 2:
            M704_ModeMotSet(player, 3, 1.0f, 0);
            if (((player->actor->colGroundAttr & 0x7F) && player->actor->colNorm.y > 0.0f || (player->actor->colGroundAttr & 0x4000))
                && player->actor->velY < 0.001) {
                if (M704_StkMag2(player) < 25.0f) {
                    M704_ModeMotSet(player, 4, 5.0f, 0);
                    MgPlayerAttrSet(player, 0x300);
                    player->timer = 10.0f;
                    player->subMode = 3;
                    break;
                }
                MgPlayerModeSet(player, 0);
                M704_ModeMotSet(player, 0, 5.0f, 0x40000001);
                if (!(CharAttrGet(player->charNo) & 0x10)) {
                    M704_Land(player);
                }
                break;
            }
            if (player->motNo == 3) {
                if (!MgPlayerAttrCheck(player, 1) && !MgPlayerModeAttrCheck(player, 0xC)
                    && ((HuPadBtnDown[player->padNo] & 0x100) || (HuPadBtnDown[player->padNo] & 0x4000))) {
                    if (player->actionFlag & 0x10) {
                        MgPlayerModeSet(player, 5);
                    }
                    break;
                }
                if (!MgPlayerAttrCheck(player, 1) && (HuPadBtnDown[player->padNo] & 0x200) && (player->actionFlag & 8)) {
                    MgPlayerModeSet(player, 4);
                }
            }
            break;
        case 3:
            if (player->timer <= 9.0f && !MgPlayerModeAttrCheck(player, 2)) {
                MgPlayerAttrReset(player, 0x300);
            }
            if (player->timer > 0.0f) {
                if (!MgPlayerAttrCheck(player, 1) && (HuPadBtnDown[player->padNo] & 0x100)) {
                    player->subMode = 0;
                    if (!MgPlayerModeAttrCheck(player, 2)) {
                        MgPlayerAttrReset(player, 0x300);
                    }
                    if (player->timer >= 6.0f && !(CharAttrGet(player->charNo) & 0x10)) {
                        M704_Land(player);
                    }
                }
                player->timer -= 1.0f;
            }
            else {
                MgPlayerModeSet(player, 0);
                M704_ModeMotSet(player, 0, 5.0f, 0x40000001);
            }
            break;
    }
}

/* The fall: land into a squat or the walk, then jump again from the squat. */
void fn_1_E2EC(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            M704_ModeMotSet(player, 3, 1.0f, 0);
            MgPlayerModeAttrSet(player, 0x10);
            if (player->actor->colGroundAttr & 0x407F) {
                if (M704_StkMag2(player) < 25.0f) {
                    M704_ModeMotSet(player, 4, 5.0f, 0);
                    MgPlayerAttrSet(player, 0x300);
                    player->timer = 10.0f;
                    player->subMode = 1;
                    break;
                }
                MgPlayerModeSet(player, 0);
                M704_ModeMotSet(player, 0, 5.0f, 0x40000001);
                if (!(CharAttrGet(player->charNo) & 0x10)) {
                    M704_Land(player);
                }
                break;
            }
            if (player->motNo == 3) {
                if (!MgPlayerAttrCheck(player, 1) && ((HuPadBtnDown[player->padNo] & 0x100) || (HuPadBtnDown[player->padNo] & 0x4000))) {
                    if (player->actionFlag & 0x10) {
                        MgPlayerModeSet(player, 5);
                    }
                    break;
                }
                if (!MgPlayerAttrCheck(player, 1) && (HuPadBtnDown[player->padNo] & 0x200) && (player->actionFlag & 8)) {
                    MgPlayerModeSet(player, 4);
                }
            }
            break;
        case 1:
            if (player->timer <= 9.0f && !MgPlayerModeAttrCheck(player, 2)) {
                MgPlayerAttrReset(player, 0x300);
            }
            if (player->timer > 0.0f) {
                if (!MgPlayerAttrCheck(player, 1) && (HuPadBtnDown[player->padNo] & 0x100)) {
                    if (!MgPlayerModeAttrCheck(player, 2)) {
                        MgPlayerAttrReset(player, 0x300);
                    }
                    if (player->timer >= 6.0f && !(CharAttrGet(player->charNo) & 0x10)) {
                        M704_Land(player);
                    }
                    MgPlayerModeSet(player, 1);
                }
                player->timer -= 1.0f;
            }
            else {
                MgPlayerModeSet(player, 0);
                M704_ModeMotSet(player, 0, 5.0f, 0x40000001);
            }
            break;
    }
}

void fn_1_E9D4(MGPLAYER *player) { }

float lbl_1_bss_260;

void fn_1_E9D8(void)
{
    lbl_1_bss_260 = 0.01666666753590107f * (0.01666666753590107f * lbl_1_data_1FC);
}


/* Type information that sub4.c's class table points at. */
const s32 lbl_1_rodata_E00[4] = { 0, 0, 0, 0 };
const s32 lbl_1_rodata_E10[4] = { 2, 2, 2, 3 };
const s32 lbl_1_rodata_E20[4] = { 4, 4, 4, 1 };
const s32 lbl_1_rodata_E30[4] = { 1, 1, 1, 1 };
const s32 lbl_1_rodata_E40[4] = { 1, 7, 6, 1 };
const s32 lbl_1_rodata_E50[4] = { 0, 0, 0, 0 };
const s32 lbl_1_rodata_E60[4] = { 0, 0, 0, 0 };
