#include "REL/m712dll.h"

/* The whole REL's .data and .bss sit in this file's sections, so the data that the
 * classes in sub1.c to sub4.c use is defined here too. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 1, fn_1_1E4, fn_1_204, fn_1_208, fn_1_20C, fn_1_210, fn_1_214, fn_1_218, fn_1_21C, fn_1_220 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_88[] = "mg712ef-kare";
M712_VTBL lbl_1_data_98 = { NULL, NULL, { fn_1_1214 } };
M712_VTBL lbl_1_data_A4 = { NULL, NULL, { NULL } };
float lbl_1_data_B0[2] = { 980.665f, 0.0f };
u32 lbl_1_data_B8[10] = { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00AA0087), MP7_DATANUM(0x00B00017), MP7_DATANUM(0x00B00018), MP7_DATANUM(0x00AA0088), MP7_DATANUM(0x00B00007), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0040), MP7_DATANUM(0x00AA0041), 0 };
float lbl_1_data_E0 = 980.665f;
M712_PTMF lbl_1_data_E4 = { 0, -1, fn_1_6BCC };
M712_PTMF lbl_1_data_F0 = { 0, -1, fn_1_6FF0 };
char lbl_1_data_FC[] = "f-itemhook-r";
M712_PTMF lbl_1_data_10C = { 0, -1, fn_1_751C };
void *lbl_1_data_118[4] = { NULL, NULL, fn_1_6B84, NULL };
float lbl_1_data_128 = 980.665f;
M712_PTMF lbl_1_data_12C = { 0, -1, fn_1_8C68 };
M712_PTMF lbl_1_data_138 = { 0, -1, fn_1_8FA4 };
M712_PTMF lbl_1_data_144 = { 0, -1, fn_1_8B14 };
M712_PTMF lbl_1_data_150 = { 0, -1, fn_1_8894 };
M712_PTMF lbl_1_data_15C = { 0, -1, fn_1_8894 };
M712_PTMF lbl_1_data_168 = { 0, -1, fn_1_8C68 };
M712_PTMF lbl_1_data_174 = { 0, -1, fn_1_8C68 };
M712_PTMF lbl_1_data_180 = { 0, -1, fn_1_921C };
M712_PTMF lbl_1_data_18C = { 0, -1, fn_1_9290 };
M712_PTMF lbl_1_data_198 = { 0, -1, fn_1_9438 };
M712_VTBL lbl_1_data_1A4 = { NULL, NULL, { fn_1_8CE4 } };

M712_WORK lbl_1_bss_0;
float lbl_1_bss_48[2];
s16 lbl_1_bss_50[16];
s16 lbl_1_bss_70[16];
s16 lbl_1_bss_90;
s16 lbl_1_bss_92;
s16 lbl_1_bss_94;
s32 lbl_1_bss_98;
float lbl_1_bss_9C;
float lbl_1_bss_A0;
float lbl_1_bss_A4;
HuVecF lbl_1_bss_A8;
HuVecF lbl_1_bss_B4;
float lbl_1_bss_C0;
u8 lbl_1_bss_C4;
HuVecF lbl_1_bss_C8;
HuVecF lbl_1_bss_D4;
float lbl_1_bss_E0[2];
float lbl_1_bss_E8;

const M712_CAMPATH lbl_1_rodata_18[4] = {
    { { 0.0f, 360.0f, 1520.0f }, { 125.0f, 350.0f, 0.0f }, { -479.0f, 181.0f, 971.0f }, { -400.0f, 175.0f, 0.0f } },
    { { 0.0f, 360.0f, 1520.0f }, { 125.0f, 350.0f, 0.0f }, { -179.0f, 181.0f, 971.0f }, { -100.0f, 175.0f, 0.0f } },
    { { 0.0f, 360.0f, 1520.0f }, { 125.0f, 350.0f, 0.0f }, { 120.0f, 181.0f, 971.0f }, { 200.0f, 175.0f, 0.0f } },
    { { 0.0f, 360.0f, 1520.0f }, { 125.0f, 350.0f, 0.0f }, { 420.0f, 181.0f, 971.0f }, { 500.0f, 175.0f, 0.0f } },
};
const float lbl_1_rodata_D8[3][2] = { { 0.0f, 350.0f }, { 0.0f, 500.0f }, { 30.0f, -200.0f } };
const float lbl_1_rodata_F0[4][2] = { { 64.0f, 384.0f }, { 202.0f, 384.0f }, { 340.0f, 384.0f }, { 478.0f, 384.0f } };

void ObjectSetup(void)
{
    M712_GAME *game;

    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M712_WORK));
    lbl_1_bss_0.objman = omInitObjMan(0x100, 0x2000);
    omGameSysInit(lbl_1_bss_0.objman);
    fn_1_1A0();
    game = lbl_1_bss_0.game;
    if (game->coopF == 0) {
        lbl_1_bss_0.timer = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_0.timer, 288.0f, 419.0f);
    }
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeHookAdd(4, fn_1_38C);
}

void fn_1_1A0(void)
{
    M712_GAME *game = fn_1_390C(sizeof(M712_GAME));

    if (game) {
        game = fn_1_650(game);
    }
}

void fn_1_1E4(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_204(s16 mode, s16 time) { }

void fn_1_208(s16 mode, s16 time) { }

void fn_1_20C(s16 mode, s16 time) { }

void fn_1_210(s16 mode, s16 time) { }

void fn_1_214(s16 mode, s16 time) { }

void fn_1_218(s16 mode, s16 time) { }

void fn_1_21C(s16 mode, s16 time) { }

static inline u8 M712_GameCoopF(M712_GAME *game)
{
    return game->coopF;
}

void fn_1_220(s16 mode, s16 time)
{
    s32 i;
    s32 j;
    s32 k;
    M712_GAME *game;
    u8 coopF;

    game = lbl_1_bss_0.game;
    {
        u8 tmp = M712_GameCoopF(game);

        coopF = tmp;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.player[i]) {
            fn_1_62F0(lbl_1_bss_0.player[i], 1);
        }
    }
    for (j = 0; j < 4; j++) {
        if (lbl_1_bss_0.actor[j]) {
            fn_1_7EC8(lbl_1_bss_0.actor[j], 1);
        }
    }
    fn_1_734(lbl_1_bss_0.game, 1);
    fn_1_3D58();
    if (coopF == 0) {
        MgTimerKill(lbl_1_bss_0.recTimer);
        if (lbl_1_bss_0.timer) {
            MgTimerKill(lbl_1_bss_0.timer);
        }
    }
    else {
        for (k = 0; k < 4; k++) {
            MgTimerKill(lbl_1_bss_0.playerTimer[k]);
        }
    }
    GMesClose();
    HuAudAllStop();
}

void fn_1_38C(s16 mode, s16 time)
{
    s32 i;
    M712_GAME *game;
    s32 frame = MgSeqFrameNoGet();

    if (frame == 0) {
        game = lbl_1_bss_0.game;
        if (game->coopF == 0) {
            MgTimerModeOnSet(lbl_1_bss_0.recTimer, 0);
        }
        else {
            for (i = 0; i < 4; i++) {
                MgTimerModeOnSet(lbl_1_bss_0.playerTimer[i], 2);
                MgScoreBoxDispSet(lbl_1_bss_0.scoreBox[i], TRUE);
            }
        }
    }
}

s32 fn_1_44C(s32 no)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i <= no; i++) {
        if (GwPlayerConf[i].grpNo != 0) {
            num++;
        }
    }
    return num;
}

M712_BASE *fn_1_4A4(M712_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = &lbl_1_data_A4;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_608);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M712_BASE *fn_1_55C(M712_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = &lbl_1_data_A4;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_396C(this);
        }
    }
    return this;
}

void fn_1_608(OMOBJ *obj)
{
    M712_BASE *this = (M712_BASE *)obj->work[0];

    ((void (*)(M712_BASE *))this->vtbl->func[0])(this);
}

M712_GAME *fn_1_650(M712_GAME *this)
{
    s32 i;

    this->base.vtbl = &lbl_1_data_A4;
    this->base.prio = 0x67;
    this->base.mdlNum = 12;
    this->base.mtnNum = 2;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x67, 12, 2, -1, fn_1_608);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 12; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_98;
    memset(&this->bgmNo, 0, 0x44);
    fn_1_7F4(this);
    lbl_1_bss_0.game = this;
    return this;
}

M712_GAME *fn_1_734(M712_GAME *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_98;
        if (this) {
            this->base.vtbl = &lbl_1_data_A4;
            for (i = 0; i < this->base.mdlNum; i++) {
                Hu3DModelKill(this->base.obj->mdlId[i]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_396C(this);
        }
    }
    return this;
}

static inline void M712_PlayerComSet(M712_PLAYER *player)
{
    player->comF = TRUE;
}

static inline M712_PLAYER *M712_PlayerNew(s32 no, s32 grpNum)
{
    M712_PLAYER *player = fn_1_390C(sizeof(M712_PLAYER));

    if (player) {
        player = fn_1_6234(player, no, grpNum);
    }
    return player;
}

void fn_1_7F4(M712_GAME *this)
{
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    s32 i;
    s32 timerNo;
    s32 mdlNo;
    s32 playerNo;
    MGTIMER *timer;
    s32 actorNo;
    HUSPR_GROUPID scoreBox;
    s32 j;
    M712_PLAYER *player;
    M712_ACTOR *actor;
    s32 grpNum;
    s32 r;
    s32 mtnNo;
    float y;
    float z;
    HU3D_LIGHTID light;

    this->bgmNo = -1;
    this->winner = -1;
    this->coopF = _CheckFlag(MP7_DATANUM(0x30002)) != 0;
    this->seNo = -1;
    if (this->coopF == 0) {
        lbl_1_bss_0.recTimer = MgTimerCreate(1);
        this->record = GWMgRecordGet(2);
        MgTimerParamSet(lbl_1_bss_0.recTimer, 0, 18000, this->record);
        MgTimerPosSet(lbl_1_bss_0.recTimer, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_0.recTimer);
    }
    else {
        for (timerNo = 0; timerNo < 4; timerNo++) {
            timer = MgTimerCreate(2);
            MgTimerPosSet(timer, 22.0f + (17.0f + ((const float *)lbl_1_rodata_F0)[timerNo * 2]), 8.0f + (36.0f + ((const float *)lbl_1_rodata_F0)[timerNo * 2 + 1]));
            MgTimerParamSet(timer, 0, 5400, 0);
            MgScoreBoxDispSet(timer->winGrpId, FALSE);
            timer->winDispF = FALSE;
            lbl_1_bss_0.playerTimer[timerNo] = timer;
            scoreBox = MgScoreBoxCreateChar(0x80, 0x30, GwPlayerConf[timerNo].charNo);
            MgScoreBoxPosSet(scoreBox, (s16)((const float *)lbl_1_rodata_F0)[timerNo * 2] + 17, (s16)((const float *)lbl_1_rodata_F0)[timerNo * 2 + 1] + 36);
            MgScoreBoxCharColorSet(scoreBox, timerNo);
            MgScoreBoxDispSet(scoreBox, FALSE);
            lbl_1_bss_0.scoreBox[timerNo] = scoreBox;
        }
    }
    fn_1_39F8();
    Hu3DLighInit();
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(light);
    shadowPos.x = -100.0f;
    shadowPos.y = 8000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = -0.1f;
    Hu3DShadowCreate(15.0f, 10.0f, 10000.0f);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    Hu3DShadowColSet(16, 16, 16);
    {
        s32 mdlFile[6] = { MP7_DATANUM(0x005B0000), MP7_DATANUM(0x005B0001), MP7_DATANUM(0x005B0002), MP7_DATANUM(0x005B0003), MP7_DATANUM(0x005B0004), MP7_DATANUM(0x005B0005) };

        for (i = 0; i < 6; i++) {
            mdlNo = i;
            this->base.obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(mdlFile[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrReset(this->base.obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 0);
        }
    }
    Hu3DModelShadowMapSet(this->base.obj->mdlId[0]);
    this->scrollSpeed[0] = -1.1805556f;
    Hu3DModelPosSet(this->base.obj->mdlId[2], 0.0f, 0.0f, 0.0f);
    this->scrollSpeed[1] = -0.6944444f;
    Hu3DModelPosSet(this->base.obj->mdlId[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(this->base.obj->mdlId[4], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(this->base.obj->mdlId[4], HU3D_MOTATTR_PAUSE);
    r = frand() % 3;
    y = ((const float *)lbl_1_rodata_D8)[r * 2];
    z = ((const float *)lbl_1_rodata_D8)[r * 2 + 1];
    Hu3DModelPosSet(this->base.obj->mdlId[4], 0.0f, y, z);
    Hu3DModelAttrReset(this->base.obj->mdlId[5], HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(this->base.obj->mdlId[5], 0.0f, 0.0f, 350.0f);
    {
        s32 subFile[6] = { MP7_DATANUM(0x005B0007), MP7_DATANUM(0x005B0008), MP7_DATANUM(0x005B0009), MP7_DATANUM(0x005B000A), MP7_DATANUM(0x005B000C), MP7_DATANUM(0x005B000E) };

        for (i = 0; i < 6; i++) {
            mdlNo = i + 6;
            this->base.obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(subFile[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        }
    }
    {
        s32 motFile[4] = { 9, MP7_DATANUM(0x005B000B), 10, MP7_DATANUM(0x005B000D) };

        for (i = 0; i < 2; i++) {
            mdlNo = motFile[i * 2];
            mtnNo = i;
            this->base.obj->mtnId[mtnNo] = Hu3DJointMotion(this->base.obj->mdlId[mdlNo], HuDataSelHeapReadNum(motFile[i * 2 + 1], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(this->base.obj->mdlId[mdlNo], this->base.obj->mtnId[mtnNo]);
        }
    }
    for (playerNo = 0; playerNo < 4; playerNo++) {
        grpNum = 0;
        for (j = 0; j <= playerNo; j++) {
            if (GwPlayerConf[j].grpNo != 0) {
                grpNum++;
            }
        }
        player = M712_PlayerNew(playerNo, grpNum);
        lbl_1_bss_0.player[playerNo] = player;
        if (GwPlayerConf[playerNo].type != 0) {
            M712_PlayerComSet(lbl_1_bss_0.player[playerNo]);
            fn_1_6564(lbl_1_bss_0.player[playerNo], GwPlayerConf[playerNo].comDif);
        }
    }
    {
        float actorX[4] = { -300.0f, -0.0f, 300.0f, 600.0f };
        s16 actorMdl[6] = { 0, 0, 0, 0, 0, 0 };
        HuVecF pos;

        actorMdl[0] = this->base.obj->mdlId[6];
        actorMdl[1] = this->base.obj->mdlId[7];
        actorMdl[2] = this->base.obj->mdlId[8];
        actorMdl[3] = this->base.obj->mdlId[9];
        actorMdl[4] = this->base.obj->mdlId[10];
        actorMdl[5] = this->base.obj->mdlId[11];

        for (actorNo = 0; actorNo < 4; actorNo++) {
            pos.x = actorX[actorNo];
            pos.y = 0.0f;
            pos.z = 0.0f;
            actor = fn_1_390C(sizeof(M712_ACTOR));
            if (actor) {
                actor = fn_1_7DF8(actor, actorNo, actorMdl, &pos);
            }
            lbl_1_bss_0.actor[actorNo] = actor;
        }
    }
    this->activeF = TRUE;
}

static inline s16 M712_PlayerCharNo(M712_PLAYER *player)
{
    return player->charNo;
}

void fn_1_1214(M712_GAME *this)
{
    HuVecF pos;
    HuVecF target;
    HuVecF tmp1;
    HuVecF tmp2;
    s32 i;
    s32 frame;
    s32 j;
    M712_PLAYER *player;
    s32 recordF;
    s32 frame6;
    s32 time;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->state) {
                case 0:
                    MgSeqModeChangeOff();
                    this->state++;
                    break;
                case 1:
                    if (this->readyF == TRUE) {
                        this->state = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 3) {
                this->bgmNo = HuAudBGMPlay(0x35);
                this->activeF = TRUE;
            }
            break;
        case 5:
            if (this->coopF == 0) {
                fn_1_1AC4(this);
            }
            else {
                fn_1_1CC8(this);
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            frame6 = MgSeqFrameNoGet();
            if (frame6 == 0) {
                if (this->coopF == 0) {
                    s16 winner[4];

                    for (i = 0; i < 4; i++) {
                        if (this->winner == i) {
                            player = lbl_1_bss_0.player[i];
                            winner[i] = (s16)M712_PlayerCharNo(player);
                            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                                GwPlayer[(i) & 3].mgCoinBonus = 10;
                            }
                        }
                        else {
                            winner[i] = -1;
                        }
                    }
                    MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
                    if (lbl_1_bss_0.timer && this->timeUpF && lbl_1_bss_0.timer->stopF == FALSE) {
                        lbl_1_bss_0.timer->stopF = TRUE;
                        lbl_1_bss_0.timer->mode = 1;
                    }
                    MgTimerModeOffSet(lbl_1_bss_0.recTimer);
                }
                else {
                    for (j = 0; j < 4; j++) {
                        time = MgTimerValueGet(lbl_1_bss_0.playerTimer[j]);
                        M712_GW_TIME(j) = time;
                    }
                }
            }
            break;
        case 7:
            recordF = FALSE;
            if (this->coopF) {
                MgSeqModeNext();
                break;
            }
            frame = MgSeqFrameNoGet();
            if (this->winner == -1) {
                if (frame >= 120) {
                    MgSeqModeNext();
                }
            }
            else if (frame >= 30 && frame <= 90) {
                frame -= 30;
                tmp1 = fn_1_20AC(lbl_1_rodata_18[this->winner].posStart, lbl_1_rodata_18[this->winner].posEnd, frame, 60);
                pos.x = tmp1.x;
                pos.y = tmp1.y;
                pos.z = tmp1.z;
                tmp2 = fn_1_20AC(lbl_1_rodata_18[this->winner].targetStart, lbl_1_rodata_18[this->winner].targetEnd, frame, 60);
                target.x = tmp2.x;
                target.y = tmp2.y;
                target.z = tmp2.z;
                fn_1_4BD0(pos, target);
                if (frame >= 60) {
                    if (this->recordF == TRUE) {
                        recordF = TRUE;
                    }
                    else {
                        MgSeqModeNext();
                    }
                }
            }
            if ((u8)recordF == TRUE && this->recordF == TRUE) {
                MgTimerRecordSet(lbl_1_bss_0.recTimer, -1);
            }
            break;
        case 8:
            if (this->coopF) {
                MgSeqModeNext();
            }
            break;
        case 9:
            break;
    }
    fn_1_16D8(this);
    frand();
}

void fn_1_16D8(M712_GAME *this)
{
    HuVecF pos;
    HuVecF objPos;
    HuVecF scrPos;
    s32 i;
    s32 no;
    s32 r;
    s32 frame;
    float y;
    float z;

    for (i = 0; i < 2; i++) {
        no = i + 2;
        Hu3DModelPosGet(this->base.obj->mdlId[no], &pos);
        pos.x += this->scrollSpeed[i];
        Hu3DModelPosSetV(this->base.obj->mdlId[no], &pos);
    }
    if (this->activeF == FALSE) {
        return;
    }
    this->seTimer -= 1.0f / 60.0f;
    if (this->seTimer < 0.0f) {
        r = frand() % 3;
        y = ((const float *)lbl_1_rodata_D8)[r * 2];
        z = ((const float *)lbl_1_rodata_D8)[r * 2 + 1];
        Hu3DModelPosSet(this->base.obj->mdlId[4], 0.0f, y, z);
        Hu3DMotionTimeSet(this->base.obj->mdlId[4], 0.0f);
        Hu3DModelAttrReset(this->base.obj->mdlId[4], HU3D_MOTATTR_PAUSE);
        Hu3DModelPosSet(this->base.obj->mdlId[5], 0.0f, 0.0f, 350.0f);
        Hu3DMotionTimeSet(this->base.obj->mdlId[5], 0.0f);
        this->seTimer = 20.0f + 10.0f * frandf();
        if (frand() % 20 == 0) {
            this->seTimer *= 2.0f;
        }
        HuAudFXPlay(0x54F);
    }
    if (Hu3DMotionEndCheck(this->base.obj->mdlId[4])) {
        Hu3DModelAttrSet(this->base.obj->mdlId[4], HU3D_MOTATTR_PAUSE);
        HuAudFXStop(this->seNo);
        this->seNo = -1;
    }
    if (Hu3DModelMotionAttrGet(this->base.obj->mdlId[4]) != HU3D_MOTATTR_PAUSE) {
        Hu3DMotionCalc(this->base.obj->mdlId[4]);
        Hu3DModelObjPosGet(this->base.obj->mdlId[4], lbl_1_data_88, &objPos);
        if (this->seNo == -1) {
            Hu3D3Dto2D(&objPos, 1, &scrPos);
            if (scrPos.x >= -5.0f) {
                this->seNo = HuAudFXPlay(0x550);
                fn_1_3644(this->seNo, objPos, 48.0f, 80.0f, 1);
            }
        }
        else {
            fn_1_3644(this->seNo, objPos, 48.0f, 80.0f, 1);
        }
    }
    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            switch (frame) {
                case 241:
                    HuAudFXPlay(0x559);
                    break;
                case 311:
                    HuAudFXPlay(0x55A);
                    break;
            }
            break;
    }
}

void fn_1_1AC4(M712_GAME *this)
{
    s32 out[4];
    s32 num = 0;
    s32 time;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (M712_ActorHp(lbl_1_bss_0.actor[i]) <= 0) {
            out[num++] = i;
        }
    }
    if (MgSeqFrameNoGet() == 0x3F48 && lbl_1_bss_0.timer) {
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
        this->timeUpF = TRUE;
    }
    if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        this->activeF = FALSE;
        MgSeqModeNext();
    }
    if (num > 0) {
        this->winner = out[frand() % num];
        MgTimerModeOffSet(lbl_1_bss_0.recTimer);
        if (!_CheckFlag(FLAG_MG_PRACTICE) && GwPlayerConf[this->winner].type == 0) {
            time = MgTimerValueGet(lbl_1_bss_0.recTimer);
            if (time < this->record) {
                this->record = time;
                this->recordF = TRUE;
                MgSeqRecordSet(time);
                GWMgRecordSet(2, time);
            }
        }
        this->activeF = FALSE;
        for (i = 0; i < 4; i++) {
            if (M712_ActorHp(lbl_1_bss_0.actor[i]) > 0) {
                break;
            }
        }
        /* The target evaluates i != 4 here and ignores it (a check that always passes). */
        if (i != 4 || TRUE) {
            MgSeqModeNext();
        }
    }
}

void fn_1_1CC8(M712_GAME *this)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (this->doneF[i]) {
            num++;
            continue;
        }
        if (M712_ActorHp(lbl_1_bss_0.actor[i]) <= 0) {
            if (lbl_1_bss_0.playerTimer[i]->stopF == FALSE) {
                lbl_1_bss_0.playerTimer[i]->stopF = TRUE;
                lbl_1_bss_0.playerTimer[i]->mode = 1;
            }
            this->doneF[i] = TRUE;
            num++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (MgTimerDoneCheck(lbl_1_bss_0.playerTimer[i])) {
            num = 4;
            break;
        }
    }
    if (num >= 4) {
        for (i = 0; i < 4; i++) {
            if (this->doneF[i] == FALSE) {
                if (lbl_1_bss_0.playerTimer[i]->stopF == FALSE) {
                    lbl_1_bss_0.playerTimer[i]->stopF = TRUE;
                    lbl_1_bss_0.playerTimer[i]->mode = 1;
                }
                this->doneF[i] = TRUE;
            }
        }
        this->activeF = FALSE;
        MgSeqModeNext();
    }
}
