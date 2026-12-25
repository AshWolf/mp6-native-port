#include "REL/m713dll.h"

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_144, fn_1_164, fn_1_168, fn_1_16C, fn_1_170, fn_1_174, fn_1_178, fn_1_17C, fn_1_180 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "nentotu1_null";
char lbl_1_data_6E[] = "entotu2_null";
char lbl_1_data_7B[] = "entotu2B_null1";
char lbl_1_data_8A[] = "entotu2c_null";
char lbl_1_data_98[] = "entotu3_null";
void *lbl_1_data_D0[4] = { NULL, NULL, fn_1_6F4, NULL };

M713_WORK lbl_1_bss_0;

const double lbl_1_rodata_0[2] = { 0.5, 3.0 };
/* The camera path while the game starts. */
const M713_CAMSTEP lbl_1_rodata_10[2] = {
    { 300.0f, 0, { 0.0f, 1500.0f, 2000.0f }, { 0.0f, 1500.0f, -2000.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f } },
    { 1500.0f, 3, { 0.0f, 3000.0f, -2000.0f }, { -5000.0f, 100.0f, -5000.0f }, { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f },
        { -3000.0f, -4000.0f, 0.0f }, { 45.0f, 0.0f, 0.0f } },
};
/* Winner camera: eye from, target from, eye to, target to. */
const HuVecF lbl_1_rodata_B0[4] = {
    { 0.0f, 1372.22144f, 1960.0459f },
    { 4.88896084f, 202.666702f, 22.2223816f },
    { 0.0f, 492.0f, 939.0f },
    { 0.0f, 150.0f, 0.0f },
};
/* Score box corners for the four players. */
const float lbl_1_rodata_E0[4][2] = { { 70.0f, 24.0f }, { 472.0f, 24.0f }, { 70.0f, 384.0f }, { 472.0f, 384.0f } };

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, 0x11C);
    fn_1_100();
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeHookAdd(4, fn_1_31C);
}

void fn_1_100(void)
{
    M713_GAME *game = fn_1_A4EC(sizeof(M713_GAME));

    if (game) {
        game = fn_1_588(game);
    }
}

void fn_1_144(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_164(s16 mode, s16 time) { }

void fn_1_168(s16 mode, s16 time) { }

void fn_1_16C(s16 mode, s16 time) { }

void fn_1_170(s16 mode, s16 time) { }

void fn_1_174(s16 mode, s16 time) { }

void fn_1_178(s16 mode, s16 time) { }

void fn_1_17C(s16 mode, s16 time) { }

static inline u8 M713_GameCoopF(M713_GAME *game)
{
    u8 coopF = game->coopF;

    return coopF;
}

void fn_1_180(s16 mode, s16 time)
{
    s32 i;
    s32 j;
    s32 k;
    M713_GAME *game;
    M713_COLMAN *colman;
    u8 coopF;

    game = lbl_1_bss_0.game;
    coopF = M713_GameCoopF(game);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.player[i]) {
            fn_1_2ADC(lbl_1_bss_0.player[i], 1);
        }
    }
    for (j = 0; j < 5; j++) {
        if (lbl_1_bss_0.chimney[j]) {
            fn_1_63F0(lbl_1_bss_0.chimney[j], 1);
        }
    }
    if (lbl_1_bss_0.sub2Obj) {
        fn_1_7534(lbl_1_bss_0.sub2Obj, 1);
    }
    colman = lbl_1_bss_0.colman;
    if (colman) {
        fn_1_A54C(colman);
    }
    fn_1_628(lbl_1_bss_0.game, 1);
    fn_1_B3C4();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    if (coopF) {
        for (k = 0; k < 4; k++) {
            MgTimerKill(lbl_1_bss_0.playerTimer[k]);
        }
    }
    GMesClose();
    HuAudAllStop();
}

void fn_1_31C(s16 mode, s16 time)
{
    s32 i;
    M713_GAME *game;
    s32 frame;

    frame = MgSeqFrameNoGet();
    if (frame == 0) {
        if (lbl_1_bss_0.timer) {
            MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
        }
        game = lbl_1_bss_0.game;
        if (game->coopF) {
            for (i = 0; i < 4; i++) {
                MgTimerModeOnSet(lbl_1_bss_0.playerTimer[i], 2);
                MgScoreBoxDispSet(lbl_1_bss_0.scoreBox[i], 1);
            }
        }
    }
}

void fn_1_3EC(M713_BASE *obj)
{
    if (lbl_1_bss_0.listNum < 50) {
        lbl_1_bss_0.list[lbl_1_bss_0.listNum++] = obj;
    }
}

static inline void M713_ListAdd(M713_BASE *obj)
{
    if (lbl_1_bss_0.listNum < 50) {
        lbl_1_bss_0.list[lbl_1_bss_0.listNum++] = obj;
    }
}

void fn_1_42C(void)
{
    s32 i;

    for (i = lbl_1_bss_0.listNum - 1; i >= 0; i--) {
        fn_1_53C(lbl_1_bss_0.list[i], 1);
    }
    lbl_1_bss_0.listNum = 0;
}

s32 fn_1_49C(s32 no)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i <= no; i++) {
        if (GwPlayerConf[i].grpNo != 0) {
            num++;
        }
    }
    return num;
}

static inline s32 M713_GrpIdx(s32 no)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i <= no; i++) {
        if (GwPlayerConf[i].grpNo != 0) {
            num++;
        }
    }
    return num;
}

M713_BASE *fn_1_4F4(M713_BASE *this)
{
    this->obj = NULL;
    M713_ListAdd(this);
    return this;
}

static inline void M713_BaseCtor(M713_BASE *this)
{
    this->obj = NULL;
    M713_ListAdd(this);
}

M713_BASE *fn_1_53C(M713_BASE *this, s16 del)
{
    if (this && del > 0) {
        fn_1_A54C(this);
    }
    return this;
}

M713_GAME *fn_1_588(M713_GAME *this)
{
    M713_BaseCtor(&this->base);
    this->vtbl = (M713_VTBL *)lbl_1_data_D0;
    memset(&this->anim, 0, 0x5C);
    ((void (*)(M713_GAME *))this->vtbl->func[0])(this);
    return this;
}

static inline void M713_BaseDtor(M713_BASE *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
}

M713_GAME *fn_1_628(M713_GAME *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->vtbl = (M713_VTBL *)lbl_1_data_D0;
        Hu3DModelHookReset(this->base.obj->mdlId[10]);
        for (i = 0; i < 0x139; i++) {
            Hu3DModelKill(this->base.obj->mdlId[i]);
        }
        for (j = 0; j < 2; j++) {
            HuSprAnimKill(this->anim[j]);
        }
        M713_BaseDtor(&this->base, 0);
        if (del > 0) {
            fn_1_A54C(this);
        }
    }
    return this;
}

static inline M713_COLMAN *M713_ColmanCtor(M713_COLMAN *this)
{
    this->num = 0;
    return this;
}

void fn_1_6F4(M713_GAME *this)
{
    s32 mdlNo;
    s32 i;
    s32 grp;
    s32 cnt;
    s32 max;
    s32 k;
    s32 half;
    s32 side;
    s32 n;
    float x;
    float z;
    float y;
    float dist;
    float tp;
    float speed;
    OMOBJ *obj;
    s16 colMdl[1];
    s16 lightId;

    lbl_1_bss_0.objman = MgActorObjectSetup();
    obj = omAddObjEx(lbl_1_bss_0.objman, 0x6B, 0x139, 3, -1, fn_1_1AC4);
    this->base.obj = obj;
    obj->work[0] = (u32)this;
    lbl_1_bss_0.game = this;
    {
        M713_COLMAN *colman = fn_1_A4EC(sizeof(M713_COLMAN));

        if (colman) {
            colman = M713_ColmanCtor(colman);
        }
        lbl_1_bss_0.colman = colman;
    }
    this->bgmNo = -1;
    this->coopF = _CheckFlag(MP7_DATANUM(0x30002)) != 0;
    if (this->coopF == 0) {
        lbl_1_bss_0.timer = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_0.timer, 524.0f, 61.0f);
    } else {
        for (i = 0; i < 4; i++) {
            MGTIMER *timer;
            s16 gid;

            timer = MgTimerCreate(2);
            MgTimerPosSet(timer, 24.0f + (17.0f + lbl_1_rodata_E0[i][0]), 8.0f + (36.0f + lbl_1_rodata_E0[i][1]));
            MgTimerParamSet(timer, 0, 3600, 0);
            MgScoreBoxDispSet(timer->winGrpId, 0);
            timer->winDispF = 0;
            lbl_1_bss_0.playerTimer[i] = timer;
            gid = MgScoreBoxCreateChar(140, 48, GwPlayerConf[i].charNo);
            MgScoreBoxPosSet(gid, (s16)lbl_1_rodata_E0[i][0] + 17, (s16)lbl_1_rodata_E0[i][1] + 36);
            MgScoreBoxCharColorSet(gid, i);
            MgScoreBoxDispSet(gid, 0);
            lbl_1_bss_0.scoreBox[i] = gid;
        }
        lbl_1_bss_0.timer = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_0.timer, 3600, 0, 0);
        MgTimerPosSet(lbl_1_bss_0.timer, 288.0f, 419.0f);
    }
    fn_1_B118();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0x80, 0x80, 0x80);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { 0.0f, 10000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, -0.1f };

        Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    mdlNo = 0;
    colMdl[mdlNo] = obj->mdlId[mdlNo] = Hu3DModelCreateData(MP7_DATANUM(0x5C000E));
    Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 1);
    MgActorColMapInit(colMdl, 1, 40);
    mdlNo = 1;
    this->base.obj->mdlId[mdlNo] = Hu3DModelCreateData(MP7_DATANUM(0x5C0001));
    Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
    Hu3DModelShadowMapSet(this->base.obj->mdlId[mdlNo]);
    {
        s32 dataNum[10] = { MP7_DATANUM(0x5C0000), MP7_DATANUM(0x5C0004), MP7_DATANUM(0x5C0005), MP7_DATANUM(0x5C0006), MP7_DATANUM(0x5C0007), MP7_DATANUM(0x5C0008), MP7_DATANUM(0x5C0009), MP7_DATANUM(0x5C000A), MP7_DATANUM(0x5C000C), MP7_DATANUM(0x5C0002) };

        for (i = 0; i < 10; i++) {
            mdlNo = i + 2;
            this->base.obj->mdlId[mdlNo] = Hu3DModelCreateData(dataNum[i]);
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 0x40000001);
            Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
        }
    }
    mdlNo = 16;
    this->base.obj->mdlId[mdlNo] = Hu3DModelLink(this->base.obj->mdlId[8]);
    Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 0x40000001);
    Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
    Hu3DModelPosSet(this->base.obj->mdlId[mdlNo], 0.0f, 100.0f, 0.0f);
    speed = 0.25f;
    Hu3DMotionSpeedSet(this->base.obj->mdlId[mdlNo], speed);
    Hu3DModelShadowSet(this->base.obj->mdlId[10]);
    Hu3DModelPosSet(this->base.obj->mdlId[10], 0.0f, 0.0f, 5000.0f);
    {
        char *names[5] = { lbl_1_data_60, lbl_1_data_6E, lbl_1_data_7B, lbl_1_data_8A, lbl_1_data_98 };
        s32 num[5] = { 18, 18, 18, 18, 18 };
        HuVecF pos;

        grp = 0;
        cnt = 0;
        max = 0x59;
        mdlNo = 0x11;
        this->base.obj->mdlId[mdlNo] = Hu3DModelCreateData(MP7_DATANUM(0x5C0019));
        Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 1);
        for (k = 0; k <= max; k++) {
            mdlNo = k + 0x12;
            if (k == 0) {
                this->base.obj->mdlId[mdlNo] = Hu3DModelCreateData(MP7_DATANUM(0x5C000D));
            } else {
                this->base.obj->mdlId[mdlNo] = Hu3DModelLink(this->base.obj->mdlId[0x12]);
            }
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 0x40000001);
            Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
            Hu3DModelObjPosGet(this->base.obj->mdlId[0x11], names[grp], &pos);
            Hu3DModelPosSetV(this->base.obj->mdlId[mdlNo], &pos);
            Hu3DMotionTimeSet(this->base.obj->mdlId[mdlNo], (grp * 4 + (k % num[grp]) * 180 / num[grp]) % 180);
            if (grp == 1 || grp == 2 || grp == 3) {
                pos.y -= 50.0f;
                Hu3DModelPosSetV(this->base.obj->mdlId[mdlNo], &pos);
                Hu3DModelScaleSet(this->base.obj->mdlId[mdlNo], 2.0f, 2.0f, 2.0f);
            }
            if (++cnt >= num[grp]) {
                grp++;
                cnt = 0;
            }
        }
    }
    {
        float rot[4] = { -144.0f, -72.0f, 72.0f, 144.0f };
        Mtx mtx;

        Hu3DModelShadowMapSet(this->base.obj->mdlId[11]);
        for (i = 0; i < 4; i++) {
            mdlNo = i + 12;
            this->base.obj->mdlId[mdlNo] = Hu3DModelLink(this->base.obj->mdlId[11]);
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 0x40000001);
            Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
            Hu3DModelShadowMapSet(this->base.obj->mdlId[mdlNo]);
            PSMTXRotRad(mtx, 'y', 0.017453292f * rot[i]);
            Hu3DModelMtxSet(this->base.obj->mdlId[mdlNo], &mtx);
        }
    }
    {
        s32 dataNum[5] = { MP7_DATANUM(0x5C0013), MP7_DATANUM(0x5C0014), MP7_DATANUM(0x5C000F), MP7_DATANUM(0x5C0003), MP7_DATANUM(0x5C000B) };

        for (i = 0; i < 5; i++) {
            mdlNo = i + 0x6C;
            this->base.obj->mdlId[mdlNo] = Hu3DModelCreateData(dataNum[i]);
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 1);
        }
    }
    mdlNo = 0x6E;
    n = 0;
    this->base.obj->mtnId[n] = Hu3DJointMotionData(this->base.obj->mdlId[mdlNo], MP7_DATANUM(0x5C0010));
    n = 1;
    this->base.obj->mtnId[n] = Hu3DJointMotionData(this->base.obj->mdlId[mdlNo], MP7_DATANUM(0x5C0011));
    n = 2;
    this->base.obj->mtnId[n] = Hu3DJointMotionData(this->base.obj->mdlId[mdlNo], MP7_DATANUM(0x5C0012));
    {
        float height[2] = { -3000.0f, 2500.0f };

        max = 200;
        half = max / 2;
        for (k = 0; k <= max; k++) {
            mdlNo = k + 0x70;
            if (k > 0) {
                this->base.obj->mdlId[mdlNo] = Hu3DModelLink(this->base.obj->mdlId[0x70]);
            }
            Hu3DModelAttrReset(this->base.obj->mdlId[mdlNo], 1);
            Hu3DModelAttrSet(this->base.obj->mdlId[mdlNo], 0x40000001);
            Hu3DModelLayerSet(this->base.obj->mdlId[mdlNo], 2);
            if (k > half) {
                side = 0;
            } else {
                side = 1;
            }
            y = height[side] + (-200.0f + 400.0f * frandf());
            do {
                x = -9000.0f + 18000.0f * frandf();
                z = -9000.0f + 18000.0f * frandf();
                dist = fn_1_9A24(x, z);
            } while (dist > 9000.0f);
            Hu3DModelPosSet(this->base.obj->mdlId[mdlNo], x, y, z);
            tp = 0.3 + (0.5 * (9000.0f - dist)) / 9000.0;
            Hu3DModelTPLvlSet(this->base.obj->mdlId[mdlNo], tp);
        }
    }
    for (i = 0; i < 10; i++) {
        this->cloudSpeed[i] = 1.5f * frandf();
    }
    {
        s32 dataNum[2] = { MP7_DATANUM(0x5C0015), MP7_DATANUM(0x5C0016) };

        for (i = 0; i < 2; i++) {
            this->anim[i] = HuSprAnimDataRead(dataNum[i]);
            HuSprAnimLock(this->anim[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        s32 grpIdx = M713_GrpIdx(i);
        M713_PLAYER *player = fn_1_A4EC(sizeof(M713_PLAYER));

        if (player) {
            player = fn_1_29B4(player, i, grpIdx, GwPlayerConf[i].comDif);
        }
        lbl_1_bss_0.player[i] = player;
        if (GwPlayerConf[i].type) {
            M713_PLAYER *p = lbl_1_bss_0.player[i];

            p->com.comF = 1;
        }
    }
    {
        float angle[5] = { -144.0f, -72.0f, 0.0f, 72.0f, 144.0f };
        s16 mdl[4] = { 0, 0, 0, 0 };
        ANIMDATA *anim[2] = { NULL, NULL };
        HuVecF pos;

        mdl[0] = this->base.obj->mdlId[0x6E];
        mdl[1] = this->base.obj->mdlId[0x6C];
        mdl[2] = this->base.obj->mdlId[0x6D];
        mdl[3] = this->base.obj->mdlId[0x6F];
        anim[0] = this->anim[0];
        anim[1] = this->anim[1];
        for (i = 0; i < 5; i++) {
            float px = -1050.0 * sin(M_PI * angle[i] / 180.0);
            float pz = -1050.0 * cos(M_PI * angle[i] / 180.0);
            M713_CHIMNEY *chimney;

            pos.x = px;
            pos.y = 500.0f;
            pos.z = pz;
            chimney = fn_1_A4EC(sizeof(M713_CHIMNEY));
            if (chimney) {
                chimney = fn_1_6258(chimney, i, mdl, this->base.obj->mtnId, anim, &pos);
            }
            lbl_1_bss_0.chimney[i] = chimney;
        }
    }
    {
        float speedTbl[5] = { 0.0f, 4.0f, 8.0f, 12.0f, 16.0f };
        s32 num = 5;
        s32 j;

        for (i = 0; i < 5; i++) {
            s32 idx = frand() % num;
            float s = speedTbl[idx] + 2.0f * frandf();
            M713_CHIMNEY *chimney = lbl_1_bss_0.chimney[i];

            chimney->smokeSpeed = s;
            for (j = idx; j < num - 1; j++) {
                speedTbl[j] = speedTbl[j + 1];
            }
            num--;
        }
    }
    fn_1_B44C(MP7_DATANUM(0x5C0017));
    fn_1_B44C(MP7_DATANUM(0x5C0018));
    this->camF = 0;
}

void fn_1_1AC4(OMOBJ *obj)
{
    M713_GAME *this = (M713_GAME *)obj->work[0];

    fn_1_1B00(this);
}

void fn_1_1B00(M713_GAME *this)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 frame;
    u8 doneF;
    M713_PLAYER *player;
    s32 time;
    s32 state;
    u8 readyF;
    s16 winner[4];

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->state) {
                case 0:
                    if (MgSeqFrameNoGet() == 0) {
                        fn_1_B53C(0);
                        MgSeqModeChangeOff();
                        HuAudFXPlay(0x55C);
                        this->state++;
                    }
                    break;
                case 1:
                    if (MgSeqFrameNoGet() == 100) {
                        this->seNo = HuAudFXPlay(0x55D);
                    }
                    if (fn_1_B6F8() == 1) {
                        fn_1_B53C(1);
                        this->camF = 1;
                        HuAudFXPlay(0x568);
                        this->state++;
                    }
                    break;
                case 2:
                    if (fn_1_B6F8() == 1) {
                        fn_1_B694();
                        fn_1_BAF8();
                        this->state = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 3) {
                this->bgmNo = HuAudBGMPlay(0x38);
            }
            break;
        case 5:
            fn_1_ADBC(lbl_1_bss_0.colman);
            if (this->coopF == 0) {
                fn_1_2754(this);
            } else {
                fn_1_2808(this);
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->unk34 = 0;
                this->bgmNo = -1;
            }
            frame = MgSeqFrameNoGet();
            if (frame == 0) {
                if (this->coopF == 0) {
                    this->orderNum = 0;
                    for (i = 0; i < 4; i++) {
                        player = lbl_1_bss_0.player[i];
                        state = player->outF;
                        if (state == 0) {
                            this->order[this->orderNum++] = i;
                            time = player->charNo;
                            winner[i] = time;
                            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                                GwPlayer[(i) & 3].mgCoinBonus = 10;
                            }
                        } else {
                            winner[i] = -1;
                        }
                    }
                    for (j = 0; j < this->orderNum; j++) {
                        player = lbl_1_bss_0.player[this->order[j]];
                        switch (this->orderNum) {
                            case 1:
                                player->rank = 0;
                                break;
                            case 2:
                                player->rank = j + 1;
                                break;
                            case 3:
                                player->rank = j + 3;
                                break;
                            case 4:
                                player->rank = j + 6;
                                break;
                        }
                    }
                    MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
                } else {
                    for (k = 0; k < 4; k++) {
                        time = MgTimerValueGet(lbl_1_bss_0.playerTimer[k]);
                        M713_GW_TIME(k) = time;
                    }
                }
                if (lbl_1_bss_0.timer && lbl_1_bss_0.timer->stopF == 0) {
                    lbl_1_bss_0.timer->stopF = 1;
                    lbl_1_bss_0.timer->mode = 1;
                }
            }
            break;
        case 7:
            if (this->coopF) {
                MgSeqModeNext();
                break;
            }
            fn_1_ADBC(lbl_1_bss_0.colman);
            if (this->orderNum == 0) {
                MgSeqModeNext();
                break;
            }
            doneF = 1;
            for (l = 0; l < this->orderNum; l++) {
                player = lbl_1_bss_0.player[this->order[l]];
                readyF = player->doneF;
                if (readyF == 0) {
                    doneF = 0;
                    break;
                }
            }
            frame = MgSeqFrameNoGet();
            if (frame <= 60) {
                HuVecF eye;
                HuVecF at;

                eye = fn_1_8E64(lbl_1_rodata_B0[0], lbl_1_rodata_B0[2], frame, 60);
                at = fn_1_8E64(lbl_1_rodata_B0[1], lbl_1_rodata_B0[3], frame, 60);
                fn_1_BDC8(eye, at);
            }
            if (doneF == 1 && frame >= 60) {
                MgSeqModeNext();
            }
            break;
        case 8:
            if (this->coopF) {
                MgSeqModeNext();
            }
            break;
        case 9:
            if (MgSeqFrameNoGet() == 0) {
                HuAudFXFadeOut(this->seNo, 60);
            }
            break;
    }
    MgActorExec();
    fn_1_2114(this);
}

void fn_1_2114(M713_GAME *this)
{
    HuVecF mdlPos;
    const M713_CAMSTEP *step;
    s32 j;
    s32 i;
    s32 mdlNo;
    s32 mdlNo2;
    HuVecF pos;
    HuVecF rot;
    float t;

    {
        s32 max = 0x59;

        for (i = 0; i <= max; i++) {
            mdlNo = i + 0x12;
            if (0.0f == Hu3DMotionTimeGet(this->base.obj->mdlId[mdlNo])) {
                Hu3DMotionSpeedSet(this->base.obj->mdlId[mdlNo], 0.5f + 0.8f * frandf());
            }
        }
    }
    {
        s32 max2 = 200;

        for (j = 0; j <= max2; j++) {
            mdlNo2 = j + 0x70;
            Hu3DModelPosGet(this->base.obj->mdlId[mdlNo2], &mdlPos);
            mdlPos.x += this->cloudSpeed[j % 10];
            Hu3DModelPosSetV(this->base.obj->mdlId[mdlNo2], &mdlPos);
        }
    }
    if (this->camF && this->camStep < 2) {
        this->camTime++;
        step = &lbl_1_rodata_10[this->camStep];
        switch (step->type) {
            case 0:
                {
                    HuVecF tmp = fn_1_8E64(step->pos0, step->pos1, this->camTime, step->time);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                {
                    HuVecF tmp = fn_1_8E64(step->rot0, step->rot1, this->camTime, step->time);

                    rot.x = tmp.x;
                    rot.y = tmp.y;
                    rot.z = tmp.z;
                }
                break;
            case 1:
                {
                    HuVecF tmp = fn_1_9080(step->pos0, step->pos1, this->camTime, step->time);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                {
                    HuVecF tmp = fn_1_9080(step->rot0, step->rot1, this->camTime, step->time);

                    rot.x = tmp.x;
                    rot.y = tmp.y;
                    rot.z = tmp.z;
                }
                break;
            case 2:
                {
                    HuVecF tmp = fn_1_92E4(step->pos0, step->pos1, this->camTime, step->time);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                {
                    HuVecF tmp = fn_1_92E4(step->rot0, step->rot1, this->camTime, step->time);

                    rot.x = tmp.x;
                    rot.y = tmp.y;
                    rot.z = tmp.z;
                }
                break;
            case 3:
                t = this->camTime / step->time;
                {
                    HuVecF tmp = fn_1_9560(step->pos0, step->posMid, step->pos1, t);

                    pos.x = tmp.x;
                    pos.y = tmp.y;
                    pos.z = tmp.z;
                }
                {
                    HuVecF tmp = fn_1_9560(step->rot0, step->rotMid, step->rot1, t);

                    rot.x = tmp.x;
                    rot.y = tmp.y;
                    rot.z = tmp.z;
                }
                break;
        }
        Hu3DModelPosSetV(this->base.obj->mdlId[10], &pos);
        Hu3DModelRotSetV(this->base.obj->mdlId[10], &rot);
        if (this->camTime >= step->time) {
            this->camTime = 0;
            this->camStep++;
        }
    }
}

void fn_1_2754(M713_GAME *this)
{
    s32 num;
    s32 i;
    M713_PLAYER *player;
    s32 state;

    num = 0;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_0.player[i];
        state = player->outF;
        if (state == 1) {
            num++;
        }
    }
    if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        num = 4;
    }
    if (num >= 3) {
        MgSeqModeNext();
    }
}

void fn_1_2808(M713_GAME *this)
{
    s32 i;
    s32 num;
    M713_PLAYER *player;
    s32 state;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (this->doneF[i]) {
            num++;
            continue;
        }
        player = lbl_1_bss_0.player[i];
        state = player->outF;
        if (state == 1) {
            if (lbl_1_bss_0.playerTimer[i]->stopF == 0) {
                lbl_1_bss_0.playerTimer[i]->stopF = 1;
                lbl_1_bss_0.playerTimer[i]->mode = 1;
            }
            this->doneF[i] = 1;
            num++;
        }
    }
    if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        num = 4;
    }
    if (num >= 4) {
        for (i = 0; i < 4; i++) {
            if (this->doneF[i] == 0) {
                if (lbl_1_bss_0.playerTimer[i]->stopF == 0) {
                    lbl_1_bss_0.playerTimer[i]->stopF = 1;
                    lbl_1_bss_0.playerTimer[i]->mode = 1;
                }
                this->doneF[i] = 1;
            }
        }
        MgSeqModeNext();
    }
}
