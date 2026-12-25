#include "REL/m704dll.h"

/* The game object, the base class and the stage. The players race each other in a split
   screen; in the multi-timer mode each player has a timer of their own. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 1, fn_1_37C, fn_1_39C, fn_1_3A0, fn_1_3A4, fn_1_3A8, fn_1_3AC, fn_1_3B0, fn_1_3B4, fn_1_3B8 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "mg704-Base10";
char *lbl_1_data_70[] = { lbl_1_data_60, NULL };
char lbl_1_data_78[] = "mg704-Base04";
char lbl_1_data_85[] = "mg704-Base04kabe";
char *lbl_1_data_98[] = { lbl_1_data_78, lbl_1_data_85, NULL };
char *lbl_1_data_A4[] = { lbl_1_data_60, NULL };
char *lbl_1_data_AC[] = { lbl_1_data_60, NULL };
char lbl_1_data_B4[] = "mg704-Base05";
char *lbl_1_data_C4[] = { lbl_1_data_B4, NULL };
char lbl_1_data_CC[] = "mg704-BaseG";
char *lbl_1_data_D8[] = { lbl_1_data_CC, NULL };
char lbl_1_data_E0[] = "mg704-Base09";
char *lbl_1_data_F0[] = { lbl_1_data_E0, NULL };
char *lbl_1_data_F8[] = { lbl_1_data_60, NULL };
char lbl_1_data_100[] = "mg704-Base02";
char *lbl_1_data_110[] = { lbl_1_data_100, NULL };
char lbl_1_data_118[] = "mg704-Base03";
char *lbl_1_data_128[] = { lbl_1_data_118, NULL };

M704_WORK lbl_1_bss_0;

const M704_STAGEMDL lbl_1_rodata_18[32] = {
    { MP7_DATANUM(0x530000), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_70 },
    { MP7_DATANUM(0x530001), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_98 },
    { MP7_DATANUM(0x530002), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_A4 },
    { MP7_DATANUM(0x530003), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_AC },
    { MP7_DATANUM(0x530004), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_70 },
    { MP7_DATANUM(0x530005), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_D8 },
    { MP7_DATANUM(0x530006), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_C4 },
    { MP7_DATANUM(0x530007), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_70 },
    { MP7_DATANUM(0x530008), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_70 },
    { MP7_DATANUM(0x530009), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_128 },
    { MP7_DATANUM(0x53000A), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, lbl_1_data_98 },
    { MP7_DATANUM(0x53000B), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53000C), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53000D), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530010), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530011), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530012), -1, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530013), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530014), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530015), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001E), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001F), -1, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530020), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530016), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530017), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530018), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530019), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001A), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001B), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001C), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x53001D), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { MP7_DATANUM(0x530021), -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
};
const M704_STAGEMOT lbl_1_rodata_418[1] = { { MP7_DATANUM(0x530022), 31, 1 } };
const u32 lbl_1_rodata_420[3] = { MP7_DATANUM(0x2B0002), MP7_DATANUM(0x2B0004), MP7_DATANUM(0xC0000) };
/* The split screen when nobody has won: each player's quarter grows out of its corner. */
const M704_VIEW lbl_1_rodata_42C[4] = {
    { { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 319.0f, 239.0f }, { 0.0f, 0.0f, 336.0f, 280.0f } },
    { { 642.0f, 0.0f, 0.0f, 480.0f }, { 640.0f, 0.0f, 0.0f, 480.0f }, { 321.0f, 0.0f, 319.0f, 239.0f }, { 304.0f, 0.0f, 336.0f, 280.0f } },
    { { 0.0f, 482.0f, 640.0f, 0.0f }, { 0.0f, 480.0f, 640.0f, 0.0f }, { 0.0f, 241.0f, 319.0f, 239.0f }, { 0.0f, 200.0f, 336.0f, 280.0f } },
    { { 642.0f, 482.0f, 0.0f, 0.0f }, { 640.0f, 480.0f, 0.0f, 0.0f }, { 321.0f, 241.0f, 319.0f, 239.0f }, { 304.0f, 200.0f, 336.0f, 280.0f } },
};
const M704_VIEW lbl_1_rodata_52C[4] = {
    { { 0.0f, 0.0f, 319.0f, 239.0f }, { 0.0f, 0.0f, 336.0f, 280.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
    { { 321.0f, 0.0f, 319.0f, 239.0f }, { 304.0f, 0.0f, 336.0f, 280.0f }, { 642.0f, 0.0f, 0.0f, 480.0f }, { 640.0f, 0.0f, 0.0f, 480.0f } },
    { { 0.0f, 241.0f, 319.0f, 239.0f }, { 0.0f, 200.0f, 336.0f, 280.0f }, { 0.0f, 482.0f, 640.0f, 0.0f }, { 0.0f, 480.0f, 640.0f, 0.0f } },
    { { 321.0f, 241.0f, 319.0f, 239.0f }, { 304.0f, 200.0f, 336.0f, 280.0f }, { 642.0f, 482.0f, 0.0f, 0.0f }, { 640.0f, 480.0f, 0.0f, 0.0f } },
};
const M704_VIEW lbl_1_rodata_62C[4] = {
    { { 0.0f, 0.0f, 319.0f, 239.0f }, { 0.0f, 0.0f, 336.0f, 280.0f }, { -2.0f, 0.0f, 0.0f, 480.0f }, { 0.0f, 0.0f, 0.0f, 480.0f } },
    { { 321.0f, 0.0f, 319.0f, 239.0f }, { 304.0f, 0.0f, 336.0f, 280.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
    { { 0.0f, 241.0f, 319.0f, 239.0f }, { 0.0f, 200.0f, 336.0f, 280.0f }, { -2.0f, 482.0f, 0.0f, 0.0f }, { 0.0f, 480.0f, 0.0f, 0.0f } },
    { { 321.0f, 241.0f, 319.0f, 239.0f }, { 304.0f, 200.0f, 336.0f, 280.0f }, { 0.0f, 482.0f, 640.0f, 0.0f }, { 0.0f, 480.0f, 640.0f, 0.0f } },
};
const M704_VIEW lbl_1_rodata_72C[4] = {
    { { 0.0f, 0.0f, 319.0f, 239.0f }, { 0.0f, 0.0f, 336.0f, 280.0f }, { 0.0f, -2.0f, 640.0f, 0.0f }, { 0.0f, 0.0f, 640.0f, 0.0f } },
    { { 321.0f, 0.0f, 319.0f, 239.0f }, { 304.0f, 0.0f, 336.0f, 280.0f }, { 642.0f, -2.0f, 0.0f, 0.0f }, { 640.0f, 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 241.0f, 319.0f, 239.0f }, { 0.0f, 200.0f, 336.0f, 280.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
    { { 321.0f, 241.0f, 319.0f, 239.0f }, { 304.0f, 200.0f, 336.0f, 280.0f }, { 642.0f, 0.0f, 0.0f, 480.0f }, { 640.0f, 0.0f, 0.0f, 480.0f } },
};
const M704_VIEW lbl_1_rodata_82C[4] = {
    { { 0.0f, 0.0f, 319.0f, 239.0f }, { 0.0f, 0.0f, 336.0f, 280.0f }, { -2.0f, -2.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { { 321.0f, 0.0f, 319.0f, 239.0f }, { 304.0f, 0.0f, 336.0f, 280.0f }, { 0.0f, -2.0f, 640.0f, 0.0f }, { 0.0f, 0.0f, 640.0f, 0.0f } },
    { { 0.0f, 241.0f, 319.0f, 239.0f }, { 0.0f, 200.0f, 336.0f, 280.0f }, { -2.0f, 0.0f, 0.0f, 480.0f }, { 0.0f, 0.0f, 0.0f, 480.0f } },
    { { 321.0f, 241.0f, 319.0f, 239.0f }, { 304.0f, 200.0f, 336.0f, 280.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
};
/* Where each player's timer and score box sit in the multi-timer mode. */
const float lbl_1_rodata_92C[8] = { 44.0f, 184.0f, 494.0f, 184.0f, 44.0f, 384.0f, 494.0f, 384.0f };

/* The views when that player has won, by winner. */
const M704_VIEW *lbl_1_data_130[4] = { lbl_1_rodata_52C, lbl_1_rodata_62C, lbl_1_rodata_72C, lbl_1_rodata_82C };
char lbl_1_data_140[] = "mg704-null_p2";
char lbl_1_data_14E[] = "mg704-null_p1";

static inline u8 M704_MultiF(void)
{
    M704_GAME *game = lbl_1_bss_0.game;

    return game->multiF;
}

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, 0x6C);
    lbl_1_bss_0.objman = MgActorObjectSetup();
    fn_1_198();
    lbl_1_bss_0.timer = NULL;
    if (!M704_MultiF()) {
        lbl_1_bss_0.timer = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_0.timer, 288.0f, 419.0f);
    }
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeHookAdd(4, fn_1_3E0);
}

void fn_1_198(void)
{
    M704_GAME *game = fn_1_476C(sizeof(M704_GAME));

    if (game) {
        game = fn_1_6A4(game);
    }
}

void fn_1_1DC(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    u8 multiF = M704_MultiF();

    fn_1_12B94(lbl_1_bss_0.obj68, 1);
    for (i = 0; i < 4; i++) {
        fn_1_10398(lbl_1_bss_0.obj58[i], 1);
    }
    for (j = 0; j < 4; j++) {
        fn_1_1114C(lbl_1_bss_0.obj48[j], 1);
    }
    for (k = 0; k < 4; k++) {
        fn_1_EB44(lbl_1_bss_0.obj38[k], 1);
    }
    for (l = 0; l < 4; l++) {
        fn_1_74A4(lbl_1_bss_0.player[l], 1);
    }
    fn_1_788(lbl_1_bss_0.game, 1);
    fn_1_4D50();
    if (!multiF) {
        MgTimerKill(lbl_1_bss_0.recTimer);
        if (lbl_1_bss_0.timer) {
            MgTimerKill(lbl_1_bss_0.timer);
        }
    }
    else {
        for (m = 0; m < 4; m++) {
            MgTimerKill(lbl_1_bss_0.timers[m]);
        }
    }
}

void fn_1_37C(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_39C(s16 mode, s16 time) { }

void fn_1_3A0(s16 mode, s16 time) { }

void fn_1_3A4(s16 mode, s16 time) { }

void fn_1_3A8(s16 mode, s16 time) { }

void fn_1_3AC(s16 mode, s16 time) { }

void fn_1_3B0(s16 mode, s16 time) { }

void fn_1_3B4(s16 mode, s16 time) { }

void fn_1_3B8(s16 mode, s16 time)
{
    fn_1_1DC();
    GMesClose();
    HuAudAllStop();
}

void fn_1_3E0(s16 mode, s16 time)
{
    s32 i;
    s32 frame = MgSeqFrameNoGet();

    if (frame == 0) {
        if (!M704_MultiF()) {
            MgTimerModeOnSet(lbl_1_bss_0.recTimer, 0);
        }
        else {
            for (i = 0; i < 4; i++) {
                MgTimerModeOnSet(lbl_1_bss_0.timers[i], 2);
                MgScoreBoxDispSet(lbl_1_bss_0.scoreBox[i], 1);
            }
        }
    }
}

/* How many of players 0 to no are on a team (grpNo set). */
s32 fn_1_4A0(s32 no)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i <= no; i++) {
        if (GwPlayerConf[i].grpNo) {
            count++;
        }
    }
    return count;
}

extern M704_VTBL lbl_1_data_184;
extern u32 lbl_1_data_190[4];

M704_BASE *fn_1_4F8(M704_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M704_VTBL *)lbl_1_data_190;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_65C);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M704_BASE *fn_1_5B0(M704_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M704_VTBL *)lbl_1_data_190;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

void fn_1_65C(OMOBJ *obj)
{
    M704_BASE *this = (M704_BASE *)obj->work[0];

    ((void (*)(M704_BASE *))this->vtbl->func[0])(this);
}

M704_GAME *fn_1_6A4(M704_GAME *this)
{
    s32 i;

    this->base.vtbl = (M704_VTBL *)lbl_1_data_190;
    this->base.prio = 0x6B;
    this->base.mdlNum = 32;
    this->base.mtnNum = 1;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x6B, 32, 1, -1, fn_1_65C);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 32; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_184;
    memset(&this->anim, 0, 0x354);
    lbl_1_bss_0.game = this;
    fn_1_990(this);
    return this;
}

M704_GAME *fn_1_788(M704_GAME *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;

    if (this) {
        this->base.vtbl = &lbl_1_data_184;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 16; j++) {
                Hu3DModelKill(this->laneMdl[i][j]);
            }
        }
        for (k = 0; k < 16; k++) {
            Hu3DModelKill(this->mdl258[k]);
        }
        for (l = 0; l < 16; l++) {
            Hu3DModelKill(this->part0Mdl[l]);
            Hu3DModelKill(this->part0Mdl2[l]);
        }
        for (m = 0; m < 8; m++) {
            Hu3DModelKill(this->part1Mdl[m]);
            Hu3DModelKill(this->part1Mdl2[m]);
        }
        for (n = 0; n < 24; n++) {
            Hu3DModelKill(this->part2Mdl[n]);
            Hu3DModelKill(this->part2Mdl2[n]);
        }
        for (o = 0; o < 2; o++) {
            if (this->anim[o]) {
                HuSprAnimKill(this->anim[o]);
                this->anim[o] = NULL;
            }
        }
        if (this) {
            this->base.vtbl = (M704_VTBL *)lbl_1_data_190;
            for (p = 0; p < this->base.mdlNum; p++) {
                Hu3DModelKill(this->base.obj->mdlId[p]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

static inline s32 M704_TeamCount(s32 no)
{
    s32 count = 0;
    s32 i = 0;

    for (; i <= no; i++) {
        if (GwPlayerConf[i].grpNo) {
            count++;
        }
    }
    return count;
}

static inline void M704_PlayerComDifSet(M704_PLAYER *player, s16 comDif)
{
    player->com.comDif = comDif;
}

void fn_1_990(M704_GAME *this)
{
    s16 lightId;
    s32 i;
    MGTIMER *timer;
    HUSPR_GROUPID box;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s16 mdl;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 t;
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;

    this->bgmNo = -1;
    this->winner = -1;
    this->multiF = _CheckFlag(MP7_DATANUM(0x30002)) != 0;
    if (this->multiF == 0) {
        lbl_1_bss_0.recTimer = MgTimerCreate(1);
        this->record = GWMgRecordGet(0);
        MgTimerParamSet(lbl_1_bss_0.recTimer, 0, 18000, this->record);
        MgTimerPosSet(lbl_1_bss_0.recTimer, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_0.recTimer);
    }
    else {
        for (i = 0; i < 4; i++) {
            timer = MgTimerCreate(2);
            MgTimerPosSet(timer, 6.0f + (20.0f + lbl_1_rodata_92C[i * 2]), 8.0f + (36.0f + lbl_1_rodata_92C[i * 2 + 1]));
            MgTimerParamSet(timer, 0, 5400, 0);
            MgScoreBoxDispSet(timer->winGrpId, 0);
            timer->winDispF = FALSE;
            lbl_1_bss_0.timers[i] = timer;
            box = MgScoreBoxCreate(88, 48);
            MgScoreBoxPosSet(box, (s16)lbl_1_rodata_92C[i * 2] + 20, (s16)lbl_1_rodata_92C[i * 2 + 1] + 36);
            MgScoreBoxCharColorSet(box, i);
            MgScoreBoxDispSet(box, 0);
            lbl_1_bss_0.scoreBox[i] = box;
        }
    }
    fn_1_4858();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0x40, 0x40, 0x40);
    Hu3DGLightInfinitytSet(lightId);
    shadowPos.x = 1020.0f;
    shadowPos.y = 15000.0f;
    shadowPos.z = -0.1f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 1020.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = 0.0f;
    Hu3DShadowMultiCreate(8.5f, 10000.0f, 30000.0f, 15);
    Hu3DShadowMultiTPLvlSet(0.5f, 15);
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 15);
    Hu3DShadowMultiColSet(0, 0, 0, 15);
    Hu3DShadowSizeSet(0x60);
    fn_1_1BB8(this);
    fn_1_1DCC(this);
    fn_1_1EC0(this);
    {
        s16 laneMdl[2] = { 0 };

        laneMdl[0] = this->base.obj->mdlId[12];
        laneMdl[1] = this->base.obj->mdlId[13];
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 16; k++) {
                this->laneMdl[j][k] = Hu3DModelLink(laneMdl[j]);
                Hu3DModelAttrSet(this->laneMdl[j][k], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(this->laneMdl[j][k], 0x40000002);
            }
        }
    }
    for (l = 0; l < 16; l++) {
        this->mdl258[l] = Hu3DModelLink(this->base.obj->mdlId[22]);
        Hu3DModelAttrSet(this->mdl258[l], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->mdl258[l], 0x40000002);
    }
    for (m = 0; m < 16; m++) {
        mdl = Hu3DModelLink(this->base.obj->mdlId[14]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        this->part0Mdl[m] = mdl;
        mdl = Hu3DModelLink(this->base.obj->mdlId[17]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelTPLvlSet(mdl, 0.0f);
        this->part0Mdl2[m] = mdl;
    }
    for (n = 0; n < 8; n++) {
        mdl = Hu3DModelLink(this->base.obj->mdlId[15]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        this->part1Mdl[n] = mdl;
        mdl = Hu3DModelLink(this->base.obj->mdlId[18]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelTPLvlSet(mdl, 0.0f);
        this->part1Mdl2[n] = mdl;
    }
    for (o = 0; o < 24; o++) {
        mdl = Hu3DModelLink(this->base.obj->mdlId[16]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        this->part2Mdl[o] = mdl;
        mdl = Hu3DModelLink(this->base.obj->mdlId[19]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelTPLvlSet(mdl, 0.0f);
        this->part2Mdl2[o] = mdl;
    }
    fn_1_1F44(this);
    {
        s32 mapNo;

        for (mapNo = 0; mapNo < 0x60; mapNo++) {
            MgActorColMapMaskSet(mapNo, 0);
        }
    }
    for (p = 0; p < 4; p++) {
        s32 count = M704_TeamCount(p);

        M704_PLAYER *player = fn_1_476C(sizeof(M704_PLAYER));

        if (player) {
            player = fn_1_7380(player, p, count);
        }
        lbl_1_bss_0.player[p] = player;
        if (GwPlayerConf[p].type) {
            fn_1_7D60(lbl_1_bss_0.player[p]);
            M704_PlayerComDifSet(lbl_1_bss_0.player[p], GwPlayerConf[p].comDif);
        }
    }
    {
        s16 objMdl[9] = { 0 };

        objMdl[0] = this->base.obj->mdlId[0];
        objMdl[1] = this->base.obj->mdlId[1];
        objMdl[2] = this->base.obj->mdlId[2];
        objMdl[3] = this->base.obj->mdlId[3];
        objMdl[4] = this->base.obj->mdlId[6];
        objMdl[5] = this->base.obj->mdlId[9];
        objMdl[6] = this->base.obj->mdlId[5];
        objMdl[7] = this->base.obj->mdlId[10];
        objMdl[8] = this->base.obj->mdlId[11];
        for (q = 0; q < 4; q++) {
            M704_OBJ38 *obj38 = fn_1_476C(sizeof(M704_OBJ38));

            if (obj38) {
                obj38 = fn_1_EA70(obj38, q, objMdl);
            }
            lbl_1_bss_0.obj38[q] = obj38;
        }
    }
    {
        s16 objMdl[1] = { 0 };

        objMdl[0] = this->base.obj->mdlId[4];
        for (r = 0; r < 4; r++) {
            M704_OBJ48 *obj48 = fn_1_476C(2 * 0x28);

            if (obj48) {
                obj48 = fn_1_11098(obj48, r, objMdl);
            }
            lbl_1_bss_0.obj48[r] = obj48;
        }
    }
    {
        s16 objMdl[8] = { 0 };

        objMdl[0] = this->base.obj->mdlId[23];
        objMdl[1] = this->base.obj->mdlId[25];
        objMdl[2] = this->base.obj->mdlId[26];
        objMdl[3] = this->base.obj->mdlId[27];
        objMdl[4] = this->base.obj->mdlId[28];
        objMdl[5] = this->base.obj->mdlId[29];
        objMdl[6] = this->base.obj->mdlId[24];
        objMdl[7] = this->base.obj->mdlId[30];
        for (t = 0; t < 4; t++) {
            M704_OBJ58 *obj58 = fn_1_476C(2 * 0x70);

            if (obj58) {
                obj58 = fn_1_102E4(obj58, t, objMdl);
            }
            lbl_1_bss_0.obj58[t] = obj58;
        }
    }
    {
        M704_OBJ68 *obj68 = fn_1_476C(2 * 0x1E4C);

        if (obj68) {
            obj68 = fn_1_12B30(obj68);
        }
        lbl_1_bss_0.obj68 = obj68;
    }
    fn_1_4E78(MP7_DATANUM(0x530024));
    this->viewF = TRUE;
}

static inline s32 M704_PlayerCharNo(M704_PLAYER *player)
{
    return player->charNo;
}

#define M704_TimerStop(timer) \
    if ((timer)->stopF == FALSE) { \
        (timer)->stopF = TRUE; \
        (timer)->mode = 1; \
    }

void fn_1_1540(M704_GAME *this)
{
    const M704_VIEW *view;
    s32 i;
    s32 k;
    s32 j;
    s32 l;
    s32 frame;
    M704_PLAYER *player;
    u8 recordF;
    s16 mdl;
    s32 bit;
    s32 value;
    s32 charNo;
    s16 winner[4];
    HuVecF pos;
    float x;
    float y;
    float w;
    float h;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->mode) {
                case 0:
                    MgSeqModeChangeOff();
                    this->mode++;
                    break;
                case 1:
                    if (this->introDoneF == TRUE) {
                        this->mode = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 3) {
                this->bgmNo = HuAudBGMPlay(0x37);
            }
            break;
        case 5:
            if (!this->multiF) {
                fn_1_23D8(this);
            }
            else {
                fn_1_2594(this);
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            switch (this->mode) {
                case 0:
                    for (i = 0; i < 4; i++) {
                        if (this->winner == i) {
                            player = lbl_1_bss_0.player[i];
                            charNo = player->charNo;
                            winner[i] = charNo;
                            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                                GwPlayer[(i) & 3].mgCoinBonus = 10;
                            }
                        }
                        else {
                            winner[i] = -1;
                        }
                    }
                    if (lbl_1_bss_0.timer && this->timeUpF) {
                        M704_TimerStop(lbl_1_bss_0.timer)
                    }
                    MgTimerModeOffSet(lbl_1_bss_0.recTimer);
                    MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
                    this->mode++;
                    break;
                case 0xFF:
                    for (j = 0; j < 4; j++) {
                        value = MgTimerValueGet(lbl_1_bss_0.timers[j]);
                        *(s32 *)&GwPlayer[j].capsuleUseNum = value;
                    }
                    this->mode++;
                    break;
            }
            break;
        case 7:
            recordF = FALSE;
            frame = MgSeqFrameNoGet();
            if (this->multiF) {
                MgSeqModeNext();
                break;
            }
            switch (this->mode) {
                case 1:
                    if (this->winner != -1) {
                        this->mode++;
                    }
                    else {
                        this->mode = 0xFF;
                    }
                    break;
                case 2:
                    if (!GMesStatGet(MgSeqTimerGMesIDGet())) {
                        WipeCreate(2, 0, 60);
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 3:
                    if (!WipeCheckEnd()) {
                        this->endF = TRUE;
                        fn_1_4F88(0, this->winner);
                        {
                            char *objName[2] = { lbl_1_data_140, lbl_1_data_14E };

                            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x53000F), HU_MEMNUM_OVL, HEAP_MODEL));
                            for (k = 0; k < 2; k++) {
                                if (k == 0) {
                                    this->goalMdl[k] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x53000E), HU_MEMNUM_OVL, HEAP_MODEL));
                                }
                                else {
                                    this->goalMdl[k] = Hu3DModelLink(this->goalMdl[0]);
                                }
                                Hu3DModelObjPosGet(mdl, objName[k], &pos);
                                Hu3DModelPosSetV(this->goalMdl[k], &pos);
                            }
                        }
                        Hu3DModelKill(mdl);
                        for (l = 0; l < 4; l++) {
                            bit = 1 << l;
                            view = &lbl_1_data_130[this->winner][l];
                            x = view->viewEnd.x;
                            y = view->viewEnd.y;
                            w = view->viewEnd.w;
                            h = view->viewEnd.h;
                            fn_1_276C(this, &x, &y, &w, &h);
                            Hu3DCameraViewportSet(bit, x, y, w, h, 0.0f, 1.0f);
                            x = view->scissorEnd.x;
                            y = view->scissorEnd.y;
                            w = view->scissorEnd.w;
                            h = view->scissorEnd.h;
                            fn_1_276C(this, &x, &y, &w, &h);
                            Hu3DCameraScissorSet(bit, x, y, w, h);
                        }
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 4:
                    if (++this->time > 1) {
                        WipeCreate(1, 5, 60);
                        this->mode++;
                    }
                    break;
                case 5:
                    if (!WipeCheckEnd()) {
                        this->mode++;
                    }
                    break;
                case 0xFF:
                    if (frame >= 60) {
                        MgSeqModeNext();
                    }
                    break;
            }
            if (frame == 90) {
                if (this->recordF == TRUE) {
                    recordF = TRUE;
                }
            }
            else if (frame == 120 && this->recordF == FALSE) {
                MgSeqModeNext();
            }
            if (recordF == TRUE && this->recordF == TRUE) {
                MgTimerRecordSet(lbl_1_bss_0.recTimer, -1);
            }
            break;
        case 8:
            if (this->multiF) {
                MgSeqModeNext();
            }
            break;
        case 9:
            break;
    }
    MgActorExec();
    fn_1_216C(this);
    frand();
}

M704_VTBL lbl_1_data_184 = { NULL, NULL, { fn_1_1540 } };
u32 lbl_1_data_190[4] = { 0, 0, 0, 0 };

void fn_1_1BB8(M704_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 32; i++) {
        this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_18[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_18[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].layer);
        }
        if (lbl_1_rodata_18[i].shadowMapF) {
            if (!lbl_1_rodata_18[i].shadowObj) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_18[i].shadowObj[j]; j++) {
                    Hu3DModelShadowMapObjSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].shadowObj[j]);
                }
            }
        }
        if (lbl_1_rodata_18[i].shadowF) {
            Hu3DModelShadowSet(this->base.obj->mdlId[i]);
        }
        if (lbl_1_rodata_18[i].attr) {
            Hu3DModelAttrSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].attr);
        }
        Hu3DModelPosSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_18[i].pos);
    }
}

/* Loads the stage motion. */
void fn_1_1DCC(M704_GAME *this)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        this->base.obj->mtnId[i] = Hu3DJointMotion(this->base.obj->mdlId[lbl_1_rodata_418[i].mdlNo],
            HuDataSelHeapReadNum(lbl_1_rodata_418[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_418[i].setF) {
            Hu3DMotionSet(this->base.obj->mdlId[lbl_1_rodata_418[i].mdlNo], this->base.obj->mtnId[i]);
        }
    }
}

void fn_1_1EC0(M704_GAME *this)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        this->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_420[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(this->anim[i]);
    }
}

/* Hands every lane and part model to the collision map. */
void fn_1_1F44(M704_GAME *this)
{
    s32 num = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            this->colMdl[num] = this->laneMdl[i][j];
            num++;
        }
    }
    for (k = 0; k < 16; k++) {
        this->colMdl[num] = this->mdl258[k];
            num++;
    }
    for (l = 0; l < 16; l++) {
        this->colMdl[num] = this->part0Mdl2[l];
            num++;
    }
    for (m = 0; m < 8; m++) {
        this->colMdl[num] = this->part1Mdl2[m];
            num++;
    }
    for (n = 0; n < 24; n++) {
        this->colMdl[num] = this->part2Mdl2[n];
            num++;
    }
    MgActorColMapInit(this->colMdl, num, 36);
}

s16 fn_1_2094(M704_GAME *this, s32 kind, s32 no)
{
    s16 mdl = 0;

    switch (kind) {
        case 0:
            mdl = this->part0Mdl[no];
            break;
        case 1:
            mdl = this->part1Mdl[no];
            break;
        case 2:
            mdl = this->part2Mdl[no];
            break;
    }
    return mdl;
}

s16 fn_1_2100(M704_GAME *this, s32 kind, s32 no)
{
    s16 mdl = 0;

    switch (kind) {
        case 0:
            mdl = this->part0Mdl2[no];
            break;
        case 1:
            mdl = this->part1Mdl2[no];
            break;
        case 2:
            mdl = this->part2Mdl2[no];
            break;
    }
    return mdl;
}

/* Opens the split screen at the start: each player's quarter grows out of its corner. */
void fn_1_216C(M704_GAME *this)
{
    s32 frame;
    s32 i;
    s32 bit;
    const M704_VIEW *view;
    float x;
    float y;
    float w;
    float h;

    if (this->viewF) {
        switch (MgSeqModeGet()) {
            case 2:
                frame = MgSeqFrameNoGet();
                switch (this->time) {
                    case 0:
                        this->time = 2;
                        break;
                    case 2:
                        if (frame >= 120) {
                            this->time++;
                        }
                        break;
                    case 3:
                        frame -= 120;
                        for (i = 0; i < 4; i++) {
                            bit = 1 << i;
                            view = &lbl_1_rodata_42C[i];
                            x = fn_1_2940(view->view.x, view->viewEnd.x, frame, 60);
                            y = fn_1_2940(view->view.y, view->viewEnd.y, frame, 60);
                            w = fn_1_2940(view->view.w, view->viewEnd.w, frame, 60);
                            h = fn_1_2940(view->view.h, view->viewEnd.h, frame, 60);
                            fn_1_276C(this, &x, &y, &w, &h);
                            Hu3DCameraViewportSet(bit, x, y, w, h, 0.0f, 1.0f);
                            x = fn_1_2940(view->scissor.x, view->scissorEnd.x, frame, 60);
                            y = fn_1_2940(view->scissor.y, view->scissorEnd.y, frame, 60);
                            w = fn_1_2940(view->scissor.w, view->scissorEnd.w, frame, 60);
                            h = fn_1_2940(view->scissor.h, view->scissorEnd.h, frame, 60);
                            fn_1_276C(this, &x, &y, &w, &h);
                            Hu3DCameraScissorSet(bit, x, y, w, h);
                        }
                        if (frame >= 60) {
                            this->time++;
                        }
                        break;
                    case 4:
                        if (frame >= 180) {
                            this->introDoneF = TRUE;
                            this->time++;
                        }
                        break;
                }
                break;
        }
    }
}

/* The single-timer race: the first player to reach the goal wins. */
void fn_1_23D8(M704_GAME *this)
{
    s32 num = 0;
    s32 i;
    s32 goal[4];
    s32 value;

    for (i = 0; i < 4; i++) {
        M704_OBJ38 *obj = lbl_1_bss_0.obj38[i];

        if (obj->goalF) {
            goal[num++] = i;
        }
    }
    if (MgSeqFrameNoGet() == 16200 && lbl_1_bss_0.timer) {
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
        this->timeUpF = TRUE;
    }
    if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        this->mode = 0;
        this->viewF = FALSE;
        MgSeqModeNext();
    }
    if (num >= 1) {
        this->winner = goal[frand() % num];
        MgTimerModeOffSet(lbl_1_bss_0.recTimer);
        if (!_CheckFlag(FLAG_MG_PRACTICE) && !GwPlayerConf[this->winner].type) {
            value = MgTimerValueGet(lbl_1_bss_0.recTimer);
            if (value < this->record) {
                this->record = value;
                this->recordF = TRUE;
                MgSeqRecordSet(value);
                GWMgRecordSet(0, value);
            }
        }
        this->mode = 0;
        this->viewF = FALSE;
        MgSeqModeNext();
    }
}

/* The multi-timer race: each player's timer stops at the goal, and it ends when all are in. */
void fn_1_2594(M704_GAME *this)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (this->doneF[i]) {
            num++;
        }
        else {
            M704_OBJ38 *obj = lbl_1_bss_0.obj38[i];

            if (obj->goalF) {
                M704_TimerStop(lbl_1_bss_0.timers[i])
                this->doneF[i] = TRUE;
                num++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (MgTimerDoneCheck(lbl_1_bss_0.timers[i])) {
            num = 4;
            break;
        }
    }
    if (num >= 4) {
        for (i = 0; i < 4; i++) {
            if (!this->doneF[i]) {
                M704_TimerStop(lbl_1_bss_0.timers[i])
                this->doneF[i] = TRUE;
            }
        }
        this->mode = 0xFF;
        this->viewF = FALSE;
        MgSeqModeNext();
    }
}

/* Clips a rectangle to the 640x480 screen. */
void fn_1_276C(M704_GAME *this, float *x, float *y, float *w, float *h)
{
    if (*x < 0.0f) {
        *w += *x;
        *x = 0.0f;
    }
    else if (*x > 640.0f) {
        *x = *w = 0.0f;
    }
    if (*y < 0.0f) {
        *h += *y;
        *y = 0.0f;
    }
    else if (*y > 480.0f) {
        *y = *h = 0.0f;
    }
    *w = *w < 0.0f ? 0.0f : (*w > 640.0f ? 640.0f : *w);
    *h = *h < 0.0f ? 0.0f : (*h > 480.0f ? 480.0f : *h);
}
