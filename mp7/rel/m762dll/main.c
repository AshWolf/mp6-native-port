#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "math.h"

typedef struct M762_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 motId[6]; // 0x08
    s16 motF; // 0x14
    s16 unk16; // 0x16
    s32 playerNo; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    s32 unk28; // 0x28
    u8 unk2C[0x38 - 0x2C];
    HuVecF pos; // 0x38
    HuVecF pos3; // 0x44
    float camY; // 0x50
    u8 unk54[0x5C - 0x54];
    s32 padNo; // 0x5C
    s16 mdlId2; // 0x60
    s16 motId2; // 0x62
    HuVecF pos2; // 0x64
    s16 unk70; // 0x70
    s16 unk72; // 0x72
    s16 lampMdl[5]; // 0x74
    u8 unk7E[0x80 - 0x7E];
    s32 unk80; // 0x80
    s32 unk84; // 0x84
    s32 unk88; // 0x88
    s32 winF; // 0x8C
    s32 unk90; // 0x90
} M762_PLAYER; // size 0x94

typedef struct M762_UNK15C_s {
    s32 comDif;
    s32 type;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 stkX; // 0x20
    s32 stkY; // 0x24
    s32 btnDown; // 0x28
    s32 btn; // 0x2C
    u8 unk30[0x38 - 0x30];
    float speed; // 0x38
    HuVecF tgt; // 0x3C
} M762_UNK15C; // size 0x48

typedef struct M762_UNK64_s {
    s16 mdlId;
    s16 motId[3];
    u8 unk8[0x24 - 0x8];
    s32 unk24;
    u8 unk28[0x2C - 0x28];
} M762_UNK64; // size 0x2C

HUPROCESS *lbl_1_bss_380;
MGTIMER *lbl_1_bss_37C;
HU3D_LIGHTID lbl_1_bss_378;
HuVecF lbl_1_bss_36C;
HuVecF lbl_1_bss_360;
GXColor lbl_1_bss_35C;
s32 lbl_1_bss_350[3];
OM_CAMERA_VIEW lbl_1_bss_318[2];
float lbl_1_bss_314;
M762_PLAYER lbl_1_bss_1EC[2];
M762_UNK15C lbl_1_bss_15C[2];
s16 lbl_1_bss_EC[28][2];
s32 lbl_1_bss_E8;
M762_UNK64 lbl_1_bss_64[3];
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_58;
s32 lbl_1_bss_54;
s32 lbl_1_bss_50;
s32 lbl_1_bss_4C;
float lbl_1_bss_44[2];
s16 lbl_1_bss_36[2][3];
s16 lbl_1_bss_34;
s16 lbl_1_bss_20[2][5];
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_8[4];
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;


void fn_1_2B0(void);
BOOL fn_1_3C0(void);
BOOL fn_1_53C(void);
void fn_1_8E4(void);
void fn_1_9BC(void);
BOOL fn_1_B00(void);
void fn_1_1604(void);
void fn_1_1608(void);
void fn_1_1638(void);
void fn_1_1664(void);
void fn_1_183C(void);
void fn_1_18AC(void);
void fn_1_19B0(void);
void fn_1_1A20(void);
void fn_1_1B1C(s32 mode, s32 playerNo);
BOOL fn_1_24BC(s32 mode);
void fn_1_2AEC(void);
void fn_1_338C(void);
void fn_1_39E4(M762_PLAYER *work, s32 no);
void fn_1_4A1C(M762_PLAYER *work, s32 no);
void fn_1_6348(s32 no);
void fn_1_9244(M762_UNK15C *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);
s32 fn_1_9258(s32 seNo, s16 mdlId, s16 camNo, s32 seId, s32 no);
s32 fn_1_92E8(s32 seNo, s16 mdlId, s16 camNo, s32 seId);
void fn_1_9480(void);
void fn_1_518C(void);
void fn_1_51D8(void);
s32 fn_1_51F8(HU3D_MODELID *mdlP);
void fn_1_60DC(void);
void fn_1_9480(void);

void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_150(s16 mode, s16 frameNo);
void fn_1_184(s16 mode, s16 frameNo);
void fn_1_1A4(s16 mode, s16 frameNo);
void fn_1_1E0(s16 mode, s16 frameNo);
void fn_1_200(s16 mode, s16 frameNo);
void fn_1_234(s16 mode, s16 frameNo);
void fn_1_254(s16 mode, s16 frameNo);
void fn_1_274(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_D8, fn_1_150, fn_1_184, fn_1_1A4, fn_1_1E0, fn_1_200, fn_1_234, fn_1_254, fn_1_274 };
s32 lbl_1_data_28[2] = { 1, 2 };
s32 lbl_1_data_30[6] = { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00001), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0031), MP7_DATANUM(0x00B00022), MP7_DATANUM(0x00AA00BB) };
HuVecF lbl_1_data_48[11][3] = {
    { { -150.0f, 0.0f, 400.0f }, { 150.0f, 0.0f, 400.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -300.0f, 0.0f, 600.0f }, { 0.0f, 0.0f, 600.0f }, { 300.0f, 0.0f, 600.0f } },
    { { -150.0f, 0.0f, 800.0f }, { 150.0f, 0.0f, 800.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -300.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, 1000.0f }, { 300.0f, 0.0f, 1000.0f } },
    { { -150.0f, 0.0f, 1200.0f }, { 150.0f, 0.0f, 1200.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -225.0f, 0.0f, 1600.0f }, { 225.0f, 0.0f, 1600.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 1850.0f }, { 300.0f, 0.0f, 1850.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -300.0f, 0.0f, 2100.0f }, { 0.0f, 0.0f, 2100.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -300.0f, 0.0f, 2350.0f }, { 300.0f, 0.0f, 2350.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 150.0f, 0.0f, 2600.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 2850.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } }
};
HuVecF lbl_1_data_1D4[10] = {
    { 0.0f, 0.0f, 5160.0f },
    { 0.0f, 0.0f, 4825.0f },
    { 0.0f, 0.0f, 4475.0f },
    { 0.0f, 0.0f, 4150.0f },
    { 0.0f, 0.0f, 3950.0f },
    { 0.0f, 0.0f, 3625.0f },
    { 0.0f, 0.0f, 3275.0f },
    { 0.0f, 0.0f, 2925.0f },
    { 0.0f, 0.0f, 2575.0f },
    { 0.0f, 0.0f, 2250.0f }
};
HuVecF lbl_1_data_24C = { 0.0f, 0.0f, 1900.0f };
HuVecF lbl_1_data_258[11] = {
    { 0.0f, 0.0f, -2090.0f },
    { 0.0f, 0.0f, -2400.0f },
    { 0.0f, 0.0f, -3100.0f },
    { 0.0f, 0.0f, -3350.0f },
    { 0.0f, 0.0f, -3800.0f },
    { 0.0f, 0.0f, -4050.0f },
    { 0.0f, 0.0f, -4350.0f },
    { 0.0f, 0.0f, -4700.0f },
    { 0.0f, 0.0f, -4950.0f },
    { 0.0f, 0.0f, -5150.0f },
    { 0.0f, 0.0f, -5950.0f }
};
HuVecF lbl_1_data_2DC[12][2] = {
    { { -225.0f, 0.0f, -5970.0f }, { 225.0f, 0.0f, -5970.0f } },
    { { -225.0f, 0.0f, -6275.0f }, { 225.0f, 0.0f, -6275.0f } },
    { { -225.0f, 0.0f, -6325.0f }, { 225.0f, 0.0f, -6325.0f } },
    { { -225.0f, 0.0f, -6675.0f }, { 225.0f, 0.0f, -6675.0f } },
    { { -225.0f, 0.0f, -6725.0f }, { 225.0f, 0.0f, -6725.0f } },
    { { -225.0f, 0.0f, -7100.0f }, { 225.0f, 0.0f, -7100.0f } },
    { { -225.0f, 0.0f, -7300.0f }, { 225.0f, 0.0f, -7300.0f } },
    { { -225.0f, 0.0f, -7625.0f }, { 225.0f, 0.0f, -7625.0f } },
    { { -225.0f, 0.0f, -7675.0f }, { 225.0f, 0.0f, -7675.0f } },
    { { -225.0f, 0.0f, -8025.0f }, { 225.0f, 0.0f, -8025.0f } },
    { { -225.0f, 0.0f, -8075.0f }, { 225.0f, 0.0f, -8075.0f } },
    { { -225.0f, 0.0f, -8450.0f }, { 225.0f, 0.0f, -8450.0f } }
};
HuVecF lbl_1_data_3FC[28] = {
    { -300.0f, 0.0f, 400.0f },
    { 0.0f, 0.0f, 400.0f },
    { 300.0f, 0.0f, 400.0f },
    { -150.0f, 0.0f, 600.0f },
    { 150.0f, 0.0f, 600.0f },
    { -300.0f, 0.0f, 800.0f },
    { 0.0f, 0.0f, 800.0f },
    { 300.0f, 0.0f, 800.0f },
    { -150.0f, 0.0f, 1000.0f },
    { 150.0f, 0.0f, 1000.0f },
    { -300.0f, 0.0f, 1200.0f },
    { 0.0f, 0.0f, 1200.0f },
    { 300.0f, 0.0f, 1200.0f },
    { -75.0f, 0.0f, 1600.0f },
    { 75.0f, 0.0f, 1600.0f },
    { -300.0f, 0.0f, 1850.0f },
    { -150.0f, 0.0f, 1850.0f },
    { 150.0f, 0.0f, 1850.0f },
    { -150.0f, 0.0f, 2100.0f },
    { 150.0f, 0.0f, 2100.0f },
    { 300.0f, 0.0f, 2100.0f },
    { -150.0f, 0.0f, 2350.0f },
    { 0.0f, 0.0f, 2350.0f },
    { 150.0f, 0.0f, 2350.0f },
    { -300.0f, 0.0f, 2600.0f },
    { -150.0f, 0.0f, 2600.0f },
    { 0.0f, 0.0f, 2600.0f },
    { 300.0f, 0.0f, 2600.0f }
};
HuVecF lbl_1_data_54C[18] = {
    { 0.0f, 0.0f, 8450.0f },
    { 0.0f, 0.0f, -9250.0f },
    { 0.0f, 40.0f, -9450.0f },
    { 0.0f, 0.0f, 8350.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 5100.0f },
    { 0.0f, 0.0f, 3950.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1850.0f },
    { -100.0f, -100.0f, -1950.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -2850.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -6050.0f },
    { 0.0f, 0.0f, -7300.0f },
    { 0.0f, 0.0f, -8600.0f }
};
HuVecF lbl_1_data_624[5] = {
    { 0.0f, 0.0f, 8750.0f },
    { 0.0f, 0.0f, 5400.0f },
    { 0.0f, 0.0f, 2100.0f },
    { 0.0f, 0.0f, -2550.0f },
    { 0.0f, 0.0f, -5750.0f }
};
char lbl_1_data_660[] = "itemhook_I";
char lbl_1_data_66B[] = "itemhook1";

static const GXColor lbl_1_rodata_10 = { 255, 255, 255, 0 };
static const float lbl_1_rodata_14[3] = { 0.8f, 0.8f, 0.8f };

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    OMOBJ *obj;

    Hu3DCameraCreate(3);
    obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    fn_1_2B0();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_150(s16 mode, s16 frameNo)
{
    if (fn_1_53C()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_184(s16 mode, s16 frameNo)
{
    fn_1_8E4();
}

void fn_1_1A4(s16 mode, s16 frameNo)
{
    if (fn_1_3C0()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_1E0(s16 mode, s16 frameNo)
{
    fn_1_9BC();
}

void fn_1_200(s16 mode, s16 frameNo)
{
    if (fn_1_B00()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_234(s16 mode, s16 frameNo)
{
    fn_1_1604();
}

void fn_1_254(s16 mode, s16 frameNo)
{
    fn_1_1608();
}

void fn_1_274(s16 mode, s16 frameNo)
{
    fn_1_1638();
    HuAudAllStop();
    Hu3DParManAllKill();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_2B0(void)
{
    fn_1_1664();
    fn_1_183C();
    fn_1_18AC();
    Hu3DBGColorSet(0, 0, 0);
    lbl_1_bss_314 = 0.0f;
    fn_1_24BC(0);
    fn_1_19B0();
    fn_1_518C();
    fn_1_2AEC();
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    lbl_1_bss_54 = 0;
    lbl_1_bss_50 = 0;
    lbl_1_bss_58 = 0;
    lbl_1_bss_37C = 0;
    lbl_1_bss_18 = -1;
    lbl_1_bss_1C = -1;
    lbl_1_bss_380 = HuPrcChildCreate(fn_1_9480, 100, 0x2000, 0, HuPrcCurrentGet());
}

BOOL fn_1_3C0(void)
{
    s32 i;
    BOOL ret = FALSE;

    if (lbl_1_bss_58 == 0x3F48) {
        lbl_1_bss_37C = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_37C, 1800, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_37C, 0);
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_1EC[i].player, 1);
    }
    fn_1_338C();
    fn_1_1A20();
    fn_1_18AC();
    fn_1_51D8();
    MgActorExec();
    lbl_1_bss_58++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].winF) {
            ret = TRUE;
        }
    }
    if (lbl_1_bss_37C) {
        if (MgTimerDoneCheck(lbl_1_bss_37C)) {
            HuPrcVSleep();
            ret = TRUE;
        }
        if (ret) {
            MgTimerModeOffSet(lbl_1_bss_37C);
            MgTimerRecordDispOff(lbl_1_bss_37C);
        }
    }
    return ret;
}

BOOL fn_1_53C(void)
{
    s32 i;
    BOOL ret = FALSE;

    if (lbl_1_bss_5C == 0 && lbl_1_bss_18 == -1) {
        lbl_1_bss_18 = HuAudFXPlay(0x6C2);
    }
    if (WipeCheckEnd()) {
        return FALSE;
    }
    lbl_1_bss_5C++;
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
    }
    if (!lbl_1_bss_60) {
        if (lbl_1_bss_5C == 60) {
            for (i = 0; i < 2; i++) {
                fn_1_1B1C(1, i);
                omCameraViewMoveSimpleMulti(lbl_1_data_28[i], &lbl_1_bss_318[i], 330);
            }
        }
        if (lbl_1_bss_5C > 60 && lbl_1_bss_5C >= 325) {
            if (lbl_1_bss_5C == 325) {
                HuAudFXFadeOut(lbl_1_bss_18, 1000);
            }
            if (fn_1_24BC(1) && omCameraViewCheck(3)) {
                lbl_1_bss_5C = 0;
                lbl_1_bss_60 = 1;
            }
        }
    }
    else {
        for (i = 0; i < 2; i++) {
            MgPlayerComStkOn(lbl_1_bss_1EC[i].player);
            if (MgActorVecChase(lbl_1_bss_1EC[i].player, &lbl_1_data_54C[0], 8.0f, 3.0f)) {
                Hu3DModelAttrReset(lbl_1_bss_1EC[i].lampMdl[0], 0x40000002);
                lbl_1_bss_5C = 0;
                lbl_1_bss_60 = 0;
                ret = TRUE;
                HuAudFXPlay(0x6BC);
            }
        }
    }
    if (lbl_1_bss_5C == 140) {
        Hu3DModelAttrReset(lbl_1_bss_36[0][0], 1);
        Hu3DModelAttrSet(lbl_1_bss_36[0][2], 1);
        for (i = 0; i < 28; i++) {
            Hu3DModelAttrReset(lbl_1_bss_EC[i][0], 1);
            Hu3DModelAttrReset(lbl_1_bss_EC[i][1], 1);
        }
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(lbl_1_bss_64[i].mdlId, 1);
        }
    }
    else if (lbl_1_bss_5C == 320) {
        Hu3DModelAttrReset(lbl_1_bss_36[1][0], 1);
        Hu3DModelAttrReset(lbl_1_bss_36[1][1], 1);
        Hu3DModelAttrSet(lbl_1_bss_34, 1);
    }
    fn_1_18AC();
    MgActorExec();
    return ret;
}

void fn_1_8E4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
    }
    if (++lbl_1_bss_5C >= 119) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrReset(lbl_1_bss_1EC[i].player, 1);
        }
    }
    fn_1_18AC();
    MgActorExec();
    if (lbl_1_bss_1C == -1) {
        lbl_1_bss_1C = HuAudBGMPlay(0x3C);
    }
}

void fn_1_9BC(void)
{
    s32 i;

    !lbl_1_bss_50;
    lbl_1_bss_50 = 1;
    lbl_1_bss_4C = 0;
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    if (lbl_1_bss_1C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_1C, 1000);
        lbl_1_bss_1C = -1;
    }
    fn_1_338C();
    fn_1_1A20();
    fn_1_18AC();
    fn_1_51D8();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].unk1C == -1 || lbl_1_bss_1EC[i].unk1C > 5) {
            MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
        }
        lbl_1_bss_15C[i].type = 0;
    }
    MgActorExec();
}

BOOL fn_1_B00(void)
{
    s32 i;
    s32 doneNum;
    s32 count;
    BOOL ret;
    MGPLAYER *player;
    s32 playerNo;
    s32 playerNo2;
    float speed;
    float limit;
    float rot[2];

    ret = FALSE;
    speed = 4.0f;
    doneNum = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].winF) {
            lbl_1_bss_5C = 3;
            break;
        }
    }
    if (lbl_1_bss_5C == 0) {
        while (TRUE) {
            count = 0;
            fn_1_338C();
            fn_1_1A20();
            fn_1_18AC();
            fn_1_51D8();
            for (i = 0; i < 2; i++) {
                player = lbl_1_bss_1EC[i].player;
                if (lbl_1_bss_1EC[i].unk1C == -1 || lbl_1_bss_1EC[i].unk1C > 5) {
                    MgPlayerAttrSet(player, 1);
                }
                if ((player->actor->colGroundAttr & 0x407F) && !player->mode && (lbl_1_bss_1EC[i].unk1C == -1 || lbl_1_bss_1EC[i].unk1C > 5)) {
                    count++;
                }
            }
            if (count == 2) {
                break;
            }
            MgActorExec();
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            rot[i] = lbl_1_bss_1EC[i].player->actor->rotY;
            limit = 155.0f;
            if (rot[i] > limit && rot[i] <= 180.0f) {
                lbl_1_bss_1EC[i].player->actor->rotY = -180.0f - (180.0f - rot[i]);
                rot[i] = lbl_1_bss_1EC[i].player->actor->rotY;
            }
            if (rot[i] <= -22.0f && rot[i] >= -28.0f) {
                lbl_1_bss_44[i] = 0.0f;
            }
            else if (rot[i] > -22.0f && rot[i] <= limit) {
                lbl_1_bss_44[i] = -speed;
            }
            else {
                lbl_1_bss_44[i] = speed;
            }
            if (lbl_1_bss_44[i] <= -speed || lbl_1_bss_44[i] >= speed) {
                CharMotionShiftSet(lbl_1_bss_1EC[i].charNo, lbl_1_bss_1EC[i].motId[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                lbl_1_bss_1EC[i].motF = 1;
                lbl_1_bss_60++;
            }
        }
        lbl_1_bss_5C = 1;
    }
    else if (lbl_1_bss_5C == 1) {
        if (lbl_1_bss_60) {
            for (i = 0; i < 2; i++) {
                lbl_1_bss_1EC[i].player->actor->rotY += lbl_1_bss_44[i];
                if (lbl_1_bss_44[i] <= -speed) {
                    if (lbl_1_bss_1EC[i].player->actor->rotY <= -25.0f) {
                        lbl_1_bss_1EC[i].player->actor->rotY = -25.0f;
                        if (lbl_1_bss_1EC[i].motF) {
                            CharMotionShiftSet(lbl_1_bss_1EC[i].charNo, lbl_1_bss_1EC[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                            lbl_1_bss_1EC[i].motF = 0;
                        }
                    }
                }
                else if (lbl_1_bss_44[i] >= speed) {
                    if (lbl_1_bss_1EC[i].player->actor->rotY >= -25.0f) {
                        lbl_1_bss_1EC[i].player->actor->rotY = -25.0f;
                        if (lbl_1_bss_1EC[i].motF) {
                            CharMotionShiftSet(lbl_1_bss_1EC[i].charNo, lbl_1_bss_1EC[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                            lbl_1_bss_1EC[i].motF = 0;
                        }
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            if (!lbl_1_bss_1EC[i].motF) {
                doneNum++;
            }
        }
        if (doneNum == 2) {
            lbl_1_bss_5C = 2;
        }
    }
    else {
        if (lbl_1_bss_5C == 3) {
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (TRUE) {
                for (i = 0; i < 2; i++) {
                    if (lbl_1_bss_8[i] != -1) {
                        HuAudFXFadeOut(lbl_1_bss_8[i], 1000);
                        lbl_1_bss_8[i] = -1;
                    }
                }
                fn_1_338C();
                fn_1_1A20();
                fn_1_18AC();
                fn_1_51D8();
                if (!WipeCheckEnd()) {
                    break;
                }
                MgActorExec();
                HuPrcVSleep();
            }
            fn_1_24BC(-1);
            for (i = 0; i < 2; i++) {
                fn_1_1B1C(-1, i);
                omCameraViewSetMulti(lbl_1_data_28[i], &lbl_1_bss_318[i]);
                player = lbl_1_bss_1EC[i].player;
                MgPlayerDespawn(player);
                Hu3DModelPosSetV(lbl_1_bss_1EC[i].mdlId, &lbl_1_data_54C[2]);
                Hu3DModelRotSet(lbl_1_bss_1EC[i].mdlId, 0.0f, 0.0f, 0.0f);
            }
            fn_1_18AC();
            MgActorExec();
            lbl_1_bss_18 = HuAudFXPlay(0x6C2);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            if (lbl_1_bss_1EC[0].winF) {
                CharMotionShiftSet(lbl_1_bss_1EC[0].charNo, lbl_1_bss_1EC[0].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                MgSeqWinSet(GwPlayerConf[lbl_1_bss_1EC[0].playerNo].charNo, -1, -1, -1);
                playerNo = lbl_1_bss_1EC[0].playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                }
            }
            else {
                CharMotionShiftSet(lbl_1_bss_1EC[1].charNo, lbl_1_bss_1EC[1].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                MgSeqWinSet(GwPlayerConf[lbl_1_bss_1EC[1].playerNo].charNo, -1, -1, -1);
                playerNo2 = lbl_1_bss_1EC[1].playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(playerNo2) & 3].mgCoinBonus = 10;
                }
            }
        }
        else {
            CharMotionShiftSet(lbl_1_bss_1EC[0].charNo, lbl_1_bss_1EC[0].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            CharMotionShiftSet(lbl_1_bss_1EC[1].charNo, lbl_1_bss_1EC[1].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            MgSeqWinSet(-1, -1, -1, -1);
        }
        ret = TRUE;
    }
    fn_1_338C();
    fn_1_18AC();
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_1EC[i].player;
        MgPlayerAttrSet(player, 1);
    }
    MgActorExec();
    return ret;
}

void fn_1_1604(void)
{
}

void fn_1_1608(void)
{
    HuAudFXFadeOut(lbl_1_bss_18, 1000);
}

void fn_1_1638(void)
{
    HuPrcKill(lbl_1_bss_380);
}


void fn_1_1664(void)
{
    HuVecF *posP;
    HuVecF *dirP;

    Hu3DAmbColorSet(lbl_1_rodata_14[0], lbl_1_rodata_14[1], lbl_1_rodata_14[2]);
    {
        HuVecF pos = { 0.0f, 3000.0f, 0.1f };
        posP = &pos;
        lbl_1_bss_36C = *posP;
    }
    {
        HuVecF dir = { 0.0f, -1.0f, -0.7f };
        dirP = &dir;
        lbl_1_bss_360 = *dirP;
    }
    lbl_1_bss_35C.r = lbl_1_rodata_10.r;
    lbl_1_bss_35C.g = lbl_1_rodata_10.g;
    lbl_1_bss_35C.b = lbl_1_rodata_10.b;
    lbl_1_bss_35C.a = 255;
    lbl_1_bss_378 = Hu3DGLightCreateV(&lbl_1_bss_36C, &lbl_1_bss_360, &lbl_1_bss_35C);
    lbl_1_bss_350[0] = lbl_1_bss_35C.r;
    lbl_1_bss_350[1] = lbl_1_bss_35C.g;
    lbl_1_bss_350[2] = lbl_1_bss_35C.b;
    Hu3DGLightStaticSet(lbl_1_bss_378, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_378);
}

void fn_1_1838(void)
{
}

void fn_1_183C(void)
{
    Hu3DShadowMultiCreate(10.0f, 20.0f, 10000.0f, 3);
    Hu3DShadowMultiColSet(0, 0, 0, -1);
    Hu3DShadowMultiTPLvlSet(0.4f, -1);
}

void fn_1_18AC(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1EC[i].mdlId, &pos);
        pos.y = 5000.0f;
        pos.z += 1.0f;
        target = pos;
        target.y = 0.0f;
        target.z -= 1.0f;
        Hu3DShadowMultiPosSet(&pos, &up, &target, lbl_1_data_28[i]);
    }
}

void fn_1_19B0(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_1B1C(0, i);
        omCameraViewSetMulti(lbl_1_data_28[i], &lbl_1_bss_318[i]);
    }
}

void fn_1_1A20(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].unk84 == 0) {
            fn_1_1B1C(2, i);
            omCameraViewSetMulti(lbl_1_data_28[i], &lbl_1_bss_318[i]);
        }
        else if (lbl_1_bss_1EC[i].unk84 == 1) {
            fn_1_1B1C(3, i);
            omCameraViewMoveSimpleMulti(lbl_1_data_28[i], &lbl_1_bss_318[i], 60);
            lbl_1_bss_1EC[i].unk84 = 2;
        }
    }
}

void fn_1_1B1C(s32 mode, s32 playerNo)
{
    float zoom;
    float dist;
    HuVecF target2;
    HuVecF eye2;
    HuVecF eye;
    HuVecF target;
    HuVecF d;
    HuVecF rot;
    HuVecF pos;
    HuVecF center;
    HuVecF dir;
    HuVecF diff;

    if (mode == 0) {
        target = lbl_1_data_54C[1];
        target.y = 200.0f;
        eye = target;
        eye.y += 4500.0f;
        eye.z += 5500.0f;
        lbl_1_bss_1EC[playerNo].camY = 200.0f;
    }
    else if (mode == 1) {
        target = lbl_1_data_54C[0];
        target.y = 200.0f;
        eye = target;
        eye.y += 4000.0f;
        eye.z += 5000.0f;
    }
    else if (mode == 2) {
        Hu3DModelPosGet(lbl_1_bss_1EC[playerNo].mdlId, &pos);
        pos.y += 200.0f;
        if (pos.y < 200.0f) {
            pos.y = 200.0f;
        }
        center = lbl_1_bss_318[playerNo].center;
        center.y = pos.y;
        PSVECSubtract(&pos, &center, &dir);
        dist = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, dist / 12.0f);
        PSVECAdd(&dir, &center, &center);
        target.x = center.x;
        target.z = center.z;
        dist = sqrtf((pos.y - lbl_1_bss_1EC[playerNo].camY) * (pos.y - lbl_1_bss_1EC[playerNo].camY));
        if (pos.y < lbl_1_bss_1EC[playerNo].camY) {
            dist *= -1.0f;
        }
        target.y = dist / 4.0f + lbl_1_bss_318[playerNo].center.y;
        eye = target;
        eye.y += 4000.0f;
        eye.z += 5000.0f;
        lbl_1_bss_1EC[playerNo].camY = pos.y;
    }
    else if (mode == 3) {
        target = lbl_1_bss_1EC[playerNo].pos;
        target.y = 200.0f;
        target.z += 100.0f;
        eye = target;
        eye.y += 4000.0f;
        eye.z += 5000.0f;
    }
    else if (mode == -1) {
        eye.x = 0.0f;
        eye.y = 632.423f;
        eye.z = -7227.925f;
        target.x = 0.0f;
        target.y = 159.18f;
        target.z = -9529.265f;
    }
    if (mode != -1) {
        float mag;
        float ofs;
        float angle;
        eye2 = eye;
        target2 = target;
        eye2.y = target2.y = 0.0f;
        PSVECSubtract(&eye2, &target2, &diff);
        mag = PSVECMag(&diff);
        angle = -25.0f;
        ofs = mag * sin(M_PI * angle / 180.0) / cos(M_PI * angle / 180.0);
        eye.x += ofs;
    }
    d.x = eye.x - target.x;
    d.y = eye.y - target.y;
    d.z = eye.z - target.z;
    rot.x = 180.0 * (atan2(-d.y, sqrtf(d.x * d.x + d.z * d.z)) / M_PI);
    rot.y = 180.0 * (atan2(d.x, d.z) / M_PI);
    rot.z = 0.0f;
    zoom = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    lbl_1_bss_318[playerNo].center = target;
    lbl_1_bss_318[playerNo].rot = rot;
    lbl_1_bss_318[playerNo].zoom = zoom;
}

BOOL fn_1_24BC(s32 mode)
{
    s32 i;
    s32 y;
    s32 x;
    s32 xOfs;
    BOOL ret;
    float aspect;
    float h;
    float w;
    float vpXW[2];
    float vpYH[2];

    ret = FALSE;
    x = 1;
    xOfs = x * 2;
    if (mode == -1) {
        w = 640.0f;
        h = 480.0f;
        aspect = 1.2f;
        if (lbl_1_bss_1EC[0].winF) {
            vpXW[0] = 0.0f;
            vpYH[0] = 0.0f;
            vpXW[1] = 16.0f + w;
            vpYH[1] = 40.0f + h;
            Hu3DCameraScissorSet(lbl_1_data_28[0], x, 0, w - xOfs, h);
            Hu3DCameraPerspectiveSet(lbl_1_data_28[0], 20.0f, 20.0f, 30000.0f, aspect);
            Hu3DCameraViewportSet(lbl_1_data_28[0], vpXW[0], vpYH[0], vpXW[1], vpYH[1], 0.0f, 1.0f);
            Hu3DCameraKill(lbl_1_data_28[1]);
        }
        else {
            vpXW[0] = 0.0f;
            vpYH[0] = 0.0f;
            vpXW[1] = 16.0f + w;
            vpYH[1] = 40.0f + h;
            Hu3DCameraScissorSet(lbl_1_data_28[1], x, 0, w - xOfs, h);
            Hu3DCameraPerspectiveSet(lbl_1_data_28[1], 20.0f, 20.0f, 30000.0f, aspect);
            Hu3DCameraViewportSet(lbl_1_data_28[1], vpXW[0], vpYH[0], vpXW[1], vpYH[1], 0.0f, 1.0f);
            Hu3DCameraKill(lbl_1_data_28[0]);
        }
    }
    else {
        w = 640.0f - 5.3333335f * lbl_1_bss_314;
        h = 480.0f;
        aspect = 1.2f - 0.010000001f * lbl_1_bss_314;
        for (i = 0; i < 2; i++) {
            if (lbl_1_data_28[i] == 1) {
                vpXW[0] = 0.0f;
                vpYH[0] = 0.0f;
                vpXW[1] = 16.0f + w;
                vpYH[1] = 40.0f + h;
                Hu3DCameraScissorSet(lbl_1_data_28[i], x, 0, w - xOfs, h);
            }
            else if (lbl_1_data_28[i] == 2) {
                vpXW[0] = w - 16.0f;
                vpYH[0] = 0.0f;
                vpXW[1] = 16.0f + (640.0f - w);
                vpYH[1] = 40.0f + h;
                Hu3DCameraScissorSet(lbl_1_data_28[i], w + x, 0, (640.0f - w) - xOfs, h);
            }
            Hu3DCameraPerspectiveSet(lbl_1_data_28[i], 10.0f, 20.0f, 30000.0f, aspect);
            Hu3DCameraViewportSet(lbl_1_data_28[i], vpXW[0], vpYH[0], vpXW[1], vpYH[1], 0.0f, 1.0f);
        }
        if (mode == 1) {
            if ((lbl_1_bss_314 += 1.0f) > 60.0f) {
                lbl_1_bss_314 = 60.0f;
                ret = TRUE;
            }
        }
    }
    return ret;
}

void fn_1_2AEC(void)
{
    s32 i;
    s32 j;
    MGACTOR_PARAM param;

    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_1EC[0].playerNo = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 1) {
            lbl_1_bss_1EC[1].playerNo = i;
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = i;
        param.type = 0;
        param.attr = 4;
        param.narrowHook = NULL;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        lbl_1_bss_1EC[i].charNo = GwPlayerConf[lbl_1_bss_1EC[i].playerNo].charNo;
        lbl_1_bss_1EC[i].padNo = GwPlayerConf[lbl_1_bss_1EC[i].playerNo].padNo;
        lbl_1_bss_15C[i].comDif = GwPlayerConf[lbl_1_bss_1EC[i].playerNo].comDif;
        lbl_1_bss_15C[i].type = GwPlayerConf[lbl_1_bss_1EC[i].playerNo].type;
        lbl_1_bss_15C[i].unk8 = 0;
        lbl_1_bss_15C[i].unkC = 0;
        lbl_1_bss_15C[i].unk10 = -1;
        lbl_1_bss_15C[i].unk14 = 0;
        lbl_1_bss_15C[i].unk18 = 0;
        lbl_1_bss_15C[i].unk1C = 0;
        lbl_1_bss_1EC[i].player = MgPlayerCreate(lbl_1_bss_1EC[i].playerNo, &param, 2, lbl_1_data_28[i], 3, NULL);
        MgPlayerAttrSet(lbl_1_bss_1EC[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_1EC[i].player->actor->pos.x = lbl_1_data_54C[0].x;
        lbl_1_bss_1EC[i].player->actor->pos.y = lbl_1_data_54C[0].y;
        lbl_1_bss_1EC[i].player->actor->pos.z = 850.0f + lbl_1_data_54C[0].z;
        lbl_1_bss_1EC[i].player->actor->rotY = 180.0f;
        lbl_1_bss_1EC[i].mdlId = lbl_1_bss_1EC[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_1EC[i].mdlId, lbl_1_data_28[i]);
        Hu3DModelShadowSet(lbl_1_bss_1EC[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_1EC[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_1EC[i].mdlId, 1);
        CharEffectLayerSet(5);
        for (j = 0; j < 6; j++) {
            lbl_1_bss_1EC[i].motId[j] = CharMotionCreate(lbl_1_bss_1EC[i].charNo, lbl_1_data_30[j]);
        }
        CharMotionDataClose(lbl_1_bss_1EC[i].charNo);
        Hu3DModelAttrSet(lbl_1_bss_1EC[i].mdlId, 0x40000001);
        lbl_1_bss_1EC[i].unk16 = lbl_1_bss_1EC[i].player->omObj->mtnId[2];
        lbl_1_bss_1EC[i].motF = 0;
        lbl_1_bss_1EC[i].unk1C = -1;
        lbl_1_bss_1EC[i].unk20 = 0;
        lbl_1_bss_1EC[i].unk24 = 0;
        lbl_1_bss_1EC[i].unk28 = 0;
        lbl_1_bss_1EC[i].unk80 = 0;
        lbl_1_bss_1EC[i].unk84 = 0;
        lbl_1_bss_1EC[i].unk88 = 16;
        lbl_1_bss_1EC[i].winF = 0;
        lbl_1_bss_1EC[i].unk90 = 0;
        if (i == 0) {
            lbl_1_bss_1EC[i].mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0015), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_1EC[i].mdlId2 = Hu3DModelLink(lbl_1_bss_1EC[0].mdlId2);
        }
        Hu3DModelCameraSet(lbl_1_bss_1EC[i].mdlId2, lbl_1_data_28[i]);
        Hu3DModelShadowSet(lbl_1_bss_1EC[i].mdlId2);
        Hu3DModelShadowDispOff(lbl_1_bss_1EC[i].mdlId2);
        lbl_1_bss_1EC[i].pos2 = lbl_1_bss_1EC[i].player->actor->pos;
        lbl_1_bss_1EC[i].pos2.y = 2000.0f;
        Hu3DModelPosSetV(lbl_1_bss_1EC[i].mdlId2, &lbl_1_bss_1EC[i].pos2);
        Hu3DModelRotSet(lbl_1_bss_1EC[i].mdlId2, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_1EC[i].mdlId2, 0x40000001);
        Hu3DModelLayerSet(lbl_1_bss_1EC[i].mdlId2, 2);
        Hu3DModelAttrSet(lbl_1_bss_1EC[i].mdlId2, 1);
        lbl_1_bss_1EC[i].motId2 = Hu3DJointMotion(lbl_1_bss_1EC[i].mdlId2, HuDataSelHeapReadNum(MP7_DATANUM(0x8C0016), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(lbl_1_bss_1EC[i].mdlId2, lbl_1_bss_1EC[i].motId2);
        MgPlayerVibrateCreate(lbl_1_bss_1EC[i].player);
        lbl_1_bss_8[i] = -1;
    }
    MgActorExec();
}

void fn_1_338C(void)
{
    s32 i;
    MGPLAYER *player;
    s32 count;
    s32 winNo;
    float limit;

    count = 0;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_1EC[i].player;
        if (lbl_1_bss_15C[i].type != 0) {
            fn_1_6348(i);
        }
        if (lbl_1_bss_1EC[i].unk90 == 0 && lbl_1_bss_1EC[i].unk88 == 32) {
            Hu3DModelAttrReset(lbl_1_bss_1EC[i].lampMdl[1], 0x40000002);
            lbl_1_bss_1EC[i].unk90 = 1;
            HuAudFXPlay(0x6BC);
        }
        else if (lbl_1_bss_1EC[i].unk90 == 1 && lbl_1_bss_1EC[i].unk88 == 48) {
            Hu3DModelAttrReset(lbl_1_bss_1EC[i].lampMdl[2], 0x40000002);
            lbl_1_bss_1EC[i].unk90 = 2;
            HuAudFXPlay(0x6BC);
        }
        else if (lbl_1_bss_1EC[i].unk90 == 2 && lbl_1_bss_1EC[i].unk88 == 64) {
            Hu3DModelAttrReset(lbl_1_bss_1EC[i].lampMdl[3], 0x40000002);
            lbl_1_bss_1EC[i].unk90 = 3;
            HuAudFXPlay(0x6BC);
        }
        else if (lbl_1_bss_1EC[i].unk90 == 3 && lbl_1_bss_1EC[i].unk88 == 80) {
            Hu3DModelAttrReset(lbl_1_bss_1EC[i].lampMdl[4], 0x40000002);
            lbl_1_bss_1EC[i].unk90 = 4;
            HuAudFXPlay(0x6BC);
        }
        limit = lbl_1_data_624[lbl_1_bss_1EC[i].unk90].z - 100.0f;
        if (lbl_1_bss_1EC[i].unk90 == 0) {
            limit -= 180.0f;
        }
        if (player->actor->pos.z > limit) {
            player->actor->pos.z = limit;
        }
        if ((player->actor->pos.x < -350.0f || player->actor->pos.x > 350.0f) && player->actor->pos.z < -8650.0f) {
            player->actor->pos.z = -8650.0f;
        }
        if ((player->actor->colGroundAttr & 0x40) || player->actor->pos.z < -8700.0f) {
            lbl_1_bss_1EC[i].winF = 1;
            count++;
        }
        fn_1_39E4(&lbl_1_bss_1EC[i], i);
        fn_1_4A1C(&lbl_1_bss_1EC[i], i);
        if (player->actor->pos.z > 5590.0f && lbl_1_bss_1EC[i].charNo == 6) {
            if (lbl_1_bss_1EC[i].player->actor->colGroundAttr & 0xBF80) {
                if (lbl_1_bss_1EC[i].motF == 0 && (HuPadStkX[lbl_1_bss_1EC[i].padNo] != 0 || HuPadStkY[lbl_1_bss_1EC[i].padNo] != 0)) {
                    lbl_1_bss_1EC[i].player->omObj->mtnId[2] = lbl_1_bss_1EC[i].motId[1];
                    CharMotionShiftSet(lbl_1_bss_1EC[i].charNo, lbl_1_bss_1EC[i].motId[1], 0.0f, 5.0f, 0x40000001);
                    lbl_1_bss_1EC[i].motF = 1;
                }
            }
            else if (lbl_1_bss_1EC[i].motF == 1) {
                lbl_1_bss_1EC[i].player->omObj->mtnId[2] = lbl_1_bss_1EC[i].unk16;
                lbl_1_bss_1EC[i].motF = 0;
                HuPadStkX[lbl_1_bss_1EC[i].padNo] = 0;
                HuPadStkY[lbl_1_bss_1EC[i].padNo] = 0;
            }
        }
    }
    if (count > 1) {
        winNo = frandmod(count);
        for (i = 0; i < 2; i++) {
            lbl_1_bss_1EC[i].winF = (i == winNo) ? 1 : 0;
        }
    }
}

void fn_1_39E4(M762_PLAYER *work, s32 no)
{
    MGPLAYER *player;
    s32 seNo;
    float threshold;
    float mag;
    HuVecF pos;
    HuVecF dir;

    player = work->player;
    if (player->actor->colGroundAttr & 2) {
        if (player->actor->pos.z < 0.0f && work->unk88 == 0x30) {
            work->unk88 = 0x31;
        }
    }
    else if (player->actor->colGroundAttr & 4) {
        if (player->actor->pos.z >= 0.0f) {
            if (work->unk88 == 0x10) {
                work->unk88 = 0x20;
            }
        }
        else if (work->unk88 == 0x31) {
            work->unk88 = 0x40;
        }
    }
    else if (player->actor->colGroundAttr & 8) {
        if (player->actor->pos.z >= 0.0f) {
            if (work->unk88 == 0x20) {
                work->unk88 = 0x21;
            }
        }
        else if (work->unk88 == 0x40) {
            work->unk88 = 0x50;
        }
    }
    else if (player->actor->colGroundAttr & 0x10) {
        if (player->actor->pos.z >= 0.0f) {
            if (work->unk88 == 0x21) {
                work->unk88 = 0x30;
            }
        }
        else if (work->unk88 == 0x50) {
            work->unk88 = 0x51;
        }
    }
    else if (player->actor->colGroundAttr & 0x20) {
        if (player->actor->pos.z < 0.0f && work->unk88 == 0x51) {
            work->unk88 = 0x52;
        }
    }
    if (work->unk90 == 0) {
        if (player->actor->pos.z < lbl_1_data_624[1].z - 100.0f && work->unk88 == 0x10) {
            work->unk88 = 0x20;
        }
    }
    else if (work->unk90 == 1) {
        if (player->actor->pos.z < lbl_1_data_624[2].z - 100.0f && work->unk88 == 0x21) {
            work->unk88 = 0x30;
        }
    }
    else if (work->unk90 == 2) {
        if (player->actor->pos.z < lbl_1_data_624[3].z - 100.0f && work->unk88 == 0x31) {
            work->unk88 = 0x40;
        }
    }
    else if (work->unk90 == 3) {
        if (player->actor->pos.z < lbl_1_data_624[4].z - 100.0f && work->unk88 == 0x40) {
            work->unk88 = 0x50;
        }
    }
    Hu3DModelPosGet(work->mdlId, &pos);
    if (work->unk20 != 0) {
        if (player->actor->colGroundAttr & 0x100) {
            work->unk80 = 1;
        }
        else if (work->unk20 == 1 && work->unk80 == 0) {
            player->actor->pos.z += 7.0f;
        }
        if (work->unk80 != 0) {
            pos.z -= 130.0f;
        }
        if (work->unk90 == 1) {
            if (player->actor->pos.z <= 5100.0f && player->actor->pos.z >= 4900.0f) {
                pos.z = 4950.0f;
            }
            else if (player->actor->pos.z <= 4750.0f && player->actor->pos.z >= 4550.0f) {
                pos.z = 4600.0f;
            }
            else if (player->actor->pos.z <= 4400.0f && player->actor->pos.z >= 4200.0f) {
                pos.z = 4250.0f;
            }
            else if (player->actor->pos.z <= 3900.0f && player->actor->pos.z >= 3700.0f) {
                pos.z = 3750.0f;
            }
            else if (player->actor->pos.z <= 3550.0f && player->actor->pos.z >= 3350.0f) {
                pos.z = 3400.0f;
            }
            else if (player->actor->pos.z <= 3200.0f && player->actor->pos.z >= 3000.0f) {
                pos.z = 3050.0f;
            }
            else if (player->actor->pos.z <= 2850.0f && player->actor->pos.z >= 2650.0f) {
                pos.z = 2700.0f;
            }
            else if (player->actor->pos.z <= 2500.0f && player->actor->pos.z >= 2300.0f) {
                pos.z = 2350.0f;
            }
        }
        else if (work->unk90 == 4) {
            if (player->actor->pos.z <= -6000.0f && player->actor->pos.z >= -6250.0f) {
                pos.z = -6150.0f;
            }
            else if (player->actor->pos.z <= -6400.0f && player->actor->pos.z >= -6650.0f) {
                pos.z = -6550.0f;
            }
            else if (player->actor->pos.z <= -6800.0f && player->actor->pos.z >= -7050.0f) {
                pos.z = -6950.0f;
            }
            else if (player->actor->pos.z <= -7350.0f && player->actor->pos.z >= -7600.0f) {
                pos.z = -7500.0f;
            }
            else if (player->actor->pos.z <= -7750.0f && player->actor->pos.z >= -8000.0f) {
                pos.z = -7900.0f;
            }
            else if (player->actor->pos.z <= -8150.0f && player->actor->pos.z >= -8400.0f) {
                pos.z = -8300.0f;
            }
        }
    }
    if (work->unk20 == 0) {
        work->pos2 = pos;
        work->pos2.y = 2000.0f;
        Hu3DModelPosSetV(work->mdlId2, &work->pos2);
        threshold = (work->unk88 != 0x31) ? -100.0f : -200.0f;
        if (pos.y < threshold) {
            work->unk20 = 1;
            work->unk84 = -1;
            MgPlayerAttrSet(player, 1);
            Hu3DModelShadowDispOff(work->mdlId);
            omVibrate(work->playerNo, 20, 7, 3);
            work->unk80 = 0;
            seNo = (work->charNo == 0) ? 0x1FE
                 : (work->charNo == 1) ? 0x1E6
                 : (work->charNo == 2) ? 0x246
                 : (work->charNo == 3) ? 0x2A6
                 : (work->charNo == 4) ? 0x276
                 : (work->charNo == 5) ? 0x19E
                 : (work->charNo == 6) ? 0x28E
                 : (work->charNo == 7) ? 0x1B6
                 : (work->charNo == 8) ? 0x25E
                 : (work->charNo == 9) ? 0x1CE
                 : (work->charNo == 10) ? 0x216
                 : (work->charNo == 11) ? 0x22E
                 : 0;
            fn_1_9258(seNo, work->mdlId, lbl_1_data_28[no], -1, no);
        }
    }
    else if (work->unk20 == 1) {
        MgPlayerAttrSet(player, 1);
        if (pos.y < -1000.0f) {
            MgPlayerDespawn(player);
            player->actor->rotY = -25.0f;
            work->unk20 = 2;
            work->unk24 = 0;
            Hu3DModelAttrReset(work->mdlId2, 1);
            work->pos2 = pos;
            work->pos2.y = 2000.0f;
        }
    }
    else if (work->unk20 == 2) {
        work->pos2.y = 2000.0 - 3000.0 * sin(M_PI * (float)work->unk24 / 180.0);
        Hu3DModelPosSetV(work->mdlId2, &work->pos2);
        if (++work->unk24 >= 90) {
            work->unk20 = 3;
            work->unk24 = 0;
            CharMotionShiftSet(work->charNo, work->motId[4], 0.0f, 8.0f, 0x40000001);
            Hu3DModelRotSet(work->mdlId, 0.0f, -25.0f, 0.0f);
        }
    }
    else if (work->unk20 == 3) {
        work->pos2.y = -1000.0 + 1550.0 * sin(M_PI * (float)work->unk24 / 180.0);
        Hu3DModelPosSetV(work->mdlId2, &work->pos2);
        Hu3DModelObjPosGet(work->mdlId2, lbl_1_data_660, &pos);
        pos.y -= 130.0f;
        if (work->charNo == 6) {
            pos.y += 80.0f;
        }
        else {
            pos.y += 60.0f;
        }
        pos.z = 100.0f + work->pos2.z;
        Hu3DModelPosSetV(work->mdlId, &pos);
        if (++work->unk24 >= 90) {
            work->unk20 = 4;
            work->unk24 = 0;
            work->unk84 = 1;
            Hu3DModelShadowDispOn(work->mdlId);
            Hu3DModelShadowDispOn(work->mdlId2);
            work->pos = ((HuVecF(*)[3])lbl_1_data_54C)[(work->unk88 & 0xF0) >> 4][work->unk88 & 0xF];
        }
    }
    else if (work->unk20 == 4) {
        work->pos.y = work->pos2.y;
        PSVECSubtract(&work->pos, &work->pos2, &dir);
        mag = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, mag / 15.0f);
        PSVECAdd(&dir, &work->pos2, &work->pos2);
        Hu3DModelPosSetV(work->mdlId2, &work->pos2);
        Hu3DModelObjPosGet(work->mdlId2, lbl_1_data_660, &pos);
        pos.y -= 130.0f;
        if (work->charNo == 6) {
            pos.y += 80.0f;
        }
        else {
            pos.y += 60.0f;
        }
        pos.z = 100.0f + work->pos2.z;
        Hu3DModelPosSetV(work->mdlId, &pos);
        if (mag < 1.0f) {
            work->unk20 = 5;
            pos.x = work->pos.x;
            MgPlayerSpawn(player, &pos);
            MgPlayerAttrSet(player, 1);
            work->pos3 = work->pos2;
            work->pos3.x -= 900.0f;
        }
    }
    else if (work->unk20 == 5) {
        PSVECSubtract(&work->pos3, &work->pos2, &dir);
        mag = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, mag / 15.0f);
        PSVECAdd(&dir, &work->pos2, &work->pos2);
        Hu3DModelPosSetV(work->mdlId2, &work->pos2);
        MgPlayerAttrSet(player, 1);
        if (player->actor->colGroundAttr & 0x407F) {
            MgPlayerAttrReset(player, 1);
            work->unk84 = 0;
        }
        if (mag < 100.0f) {
            work->unk20 = 0;
            work->unk80 = 0;
            Hu3DModelAttrSet(work->mdlId2, 1);
            Hu3DModelShadowDispOff(work->mdlId2);
        }
    }
}

void fn_1_4A1C(M762_PLAYER *work, s32 no)
{
    HuVecF tbl[5] = {
        { 0.0f, 100.0f, 1780.0f },
        { 0.0f, 200.0f, 1680.0f },
        { 0.0f, 300.0f, 1580.0f },
        { 0.0f, 400.0f, 1480.0f },
        { 0.0f, 400.0f, 1260.2f },
    };
    Mtx mtx;
    HuVecF target;
    HuVecF start;
    HuVecF pos;
    HuVecF dir;
    MGPLAYER *player;
    float angle;
    float mag;
    s32 stick;

    player = work->player;
    if (work->unk20 == 0 && work->unk1C <= 5) {
        Hu3DModelPosGet(work->mdlId, &pos);
        if (work->unk1C == -1) {
            if (pos.y >= 0.0f && pos.z < lbl_1_data_24C.z && work->unk88 == 0x30) {
                work->unk1C = 0;
                work->unk80 = 0;
            }
        }
        else if (work->unk1C < 5) {
            angle = 0.0f;
            stick = 0;
            if (work->unk80 == 0) {
                start = pos;
                target = tbl[work->unk1C];
                start.y = target.y = 0.0f;
                PSVECSubtract(&target, &start, &dir);
                mag = PSVECMag(&dir);
                if (mag > 6.0f) {
                    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                    angle += 25.0f;
                    stick = 35;
                }
                else {
                    work->unk80 = 1;
                }
            }
            if (work->unk1C < 4) {
                MgPlayerAttrReset(player, 1);
                if (player->actor->colGroundAttr & 0x407F) {
                    MgPlayerPadSet(player, stick * sin(M_PI * angle / 180.0), stick * -cos(M_PI * angle / 180.0), 0x100, 0);
                    if (pos.y < 500.0f) {
                        work->unk1C = 4;
                    }
                    if (pos.y < 400.0f) {
                        work->unk1C = 3;
                    }
                    if (pos.y < 300.0f) {
                        work->unk1C = 2;
                    }
                    if (pos.y < 200.0f) {
                        work->unk1C = 1;
                    }
                    if (pos.y < 100.0f) {
                        work->unk1C = 0;
                    }
                    work->unk80 = 0;
                }
                else {
                    MgPlayerPadSet(player, stick * sin(M_PI * angle / 180.0), stick * -cos(M_PI * angle / 180.0), 0, 0x100);
                }
            }
            else if (work->unk1C == 4) {
                MgPlayerComStkOn(player);
                if (MgActorVecChase(player, &tbl[work->unk1C], 8.0f, 6.0f)) {
                    player->actor->pos = tbl[work->unk1C];
                    work->unk1C++;
                    work->unk24 = -15;
                }
            }
        }
        else {
            MgPlayerAttrSet(player, 1);
            work->unk24++;
            if (work->unk24 == 0) {
                CharMotionShiftSet(work->charNo, work->motId[5], 0.0f, 8.0f, 0);
                MgPlayerDespawn(player);
            }
            else if (work->unk24 == 5) {
                Hu3DModelAttrReset(work->unk70, 0x40000002);
                Hu3DModelAttrReset(work->unk72, 0x40000002);
            }
            else if (work->unk24 == 35) {
                if (no == 0) {
                    lbl_1_bss_8[0] = HuAudFXPlay(0x6BE);
                }
                else {
                    lbl_1_bss_8[1] = HuAudFXPlay(0x6BF);
                }
            }
            else if (work->unk24 == 270) {
                if (no == 0) {
                    if (lbl_1_bss_8[0] != -1) {
                        HuAudFXStop(lbl_1_bss_8[0]);
                        lbl_1_bss_8[0] = -1;
                    }
                    HuAudFXPlay(0x6C0);
                }
                else {
                    if (lbl_1_bss_8[1] != -1) {
                        HuAudFXStop(lbl_1_bss_8[1]);
                        lbl_1_bss_8[1] = -1;
                    }
                    HuAudFXPlay(0x6C1);
                }
            }
            else if (work->unk24 == 314) {
                work->unk1C++;
                work->unk24 = 0;
                pos = player->actor->pos;
                MgPlayerSpawn(player, &pos);
                MgPlayerAttrReset(player, 1);
            }
            Hu3DMotionCalc(work->unk72);
            Hu3DModelObjMtxGet(work->unk72, lbl_1_data_66B, mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DModelPosSetV(work->mdlId, &pos);
            player->actor->pos = pos;
            Hu3DMtxRotGet(mtx, &dir);
            Hu3DModelRotSetV(work->mdlId, &dir);
        }
    }
}

void fn_1_518C(void)
{
    s32 num;
    HU3D_MODELID mdl[40];

    num = 0;
    num += fn_1_51F8(&mdl[num]);
    MgActorColMapInit(mdl, num, num);
}

void fn_1_51D8(void)
{
    fn_1_60DC();
}

s32 fn_1_51F8(HU3D_MODELID *mdlP)
{
    s32 count = 0;
    HuVecF tbl[3] = {
        { -250.0f, 0.0f, -9500.0f },
        { 250.0f, 0.0f, -9500.0f },
        { 115.0f, 350.0f, -9665.0f },
    };
    s16 linkMdl[6];
    HuVecF pos;
    s32 i;
    s32 j;
    s16 mdl;
    s32 type;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                lbl_1_bss_36[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(j + MP7_DATANUM(0x8C0000), HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                lbl_1_bss_36[i][j] = Hu3DModelLink(lbl_1_bss_36[0][j]);
            }
            Hu3DModelCameraSet(lbl_1_bss_36[i][j], lbl_1_data_28[i]);
            Hu3DModelPosSet(lbl_1_bss_36[i][j], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_36[i][j], 4);
            if (i == 1 || j == 0) {
                Hu3DModelAttrSet(lbl_1_bss_36[i][j], 1);
            }
        }
    }
    lbl_1_bss_34 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_34, lbl_1_data_28[0]);
    Hu3DModelPosSet(lbl_1_bss_34, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_34, 4);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (i == 0) {
                lbl_1_bss_20[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(j + MP7_DATANUM(0x8C0004), HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                lbl_1_bss_20[i][j] = Hu3DModelLink(lbl_1_bss_20[0][j]);
            }
            Hu3DModelCameraSet(lbl_1_bss_20[i][j], lbl_1_data_28[i]);
            Hu3DModelPosSet(lbl_1_bss_20[i][j], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_20[i][j], 4);
            Hu3DModelShadowMapSet(lbl_1_bss_20[i][j]);
            if (i == 0) {
                mdl = Hu3DModelCreate(HuDataSelHeapReadNum(j + MP7_DATANUM(0x8C0009), HU_MEMNUM_OVL, HEAP_MODEL));
                linkMdl[j] = mdl;
            }
            else {
                mdl = Hu3DModelLink(linkMdl[j]);
            }
            Hu3DModelCameraSet(mdl, lbl_1_data_28[i]);
            Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(mdl, 4);
            if (j == 2) {
                Hu3DModelAttrSet(mdl, 0x40000002);
                lbl_1_bss_1EC[i].unk70 = mdl;
            }
            if (i == 0 && j == 0) {
                lbl_1_bss_1EC[i].lampMdl[j] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C000F), HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                lbl_1_bss_1EC[i].lampMdl[j] = Hu3DModelLink(lbl_1_bss_1EC[0].lampMdl[0]);
            }
            Hu3DModelCameraSet(lbl_1_bss_1EC[i].lampMdl[j], lbl_1_data_28[i]);
            Hu3DModelPosSetV(lbl_1_bss_1EC[i].lampMdl[j], &lbl_1_data_624[j]);
            Hu3DModelLayerSet(lbl_1_bss_1EC[i].lampMdl[j], 4);
            Hu3DModelAttrSet(lbl_1_bss_1EC[i].lampMdl[j], 0x40000002);
        }
        if (i == 0) {
            lbl_1_bss_1EC[i].unk72 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C000E), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_1EC[i].unk72 = Hu3DModelLink(lbl_1_bss_1EC[0].unk72);
        }
        Hu3DModelCameraSet(lbl_1_bss_1EC[i].unk72, lbl_1_data_28[i]);
        Hu3DModelPosSet(lbl_1_bss_1EC[i].unk72, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_1EC[i].unk72, 4);
        Hu3DModelAttrSet(lbl_1_bss_1EC[i].unk72, 0x40000002);
    }
    for (i = 0; i < 2; i++) {
        mdl = Hu3DModelCreate((void *)HuDataSelHeapReadNum(i + MP7_DATANUM(0x8C0010), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdl, 3);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdl, 1);
        *mdlP = mdl;
        mdlP++;
        count++;
    }
    linkMdl[0] = linkMdl[1] = linkMdl[2] = -1;
    for (i = 0; i < 28; i++) {
        type = frandmod(3);
        if (type == 0) {
            if (linkMdl[0] == -1) {
                lbl_1_bss_EC[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0018), HU_MEMNUM_OVL, HEAP_MODEL));
                linkMdl[0] = lbl_1_bss_EC[i][0];
            }
            else {
                lbl_1_bss_EC[i][0] = Hu3DModelLink(linkMdl[0]);
            }
        }
        else if (type == 1) {
            if (linkMdl[1] == -1) {
                lbl_1_bss_EC[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0019), HU_MEMNUM_OVL, HEAP_MODEL));
                linkMdl[1] = lbl_1_bss_EC[i][0];
            }
            else {
                lbl_1_bss_EC[i][0] = Hu3DModelLink(linkMdl[1]);
            }
        }
        else {
            if (linkMdl[2] == -1) {
                lbl_1_bss_EC[i][0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C001A), HU_MEMNUM_OVL, HEAP_MODEL));
                linkMdl[2] = lbl_1_bss_EC[i][0];
            }
            else {
                lbl_1_bss_EC[i][0] = Hu3DModelLink(linkMdl[2]);
            }
        }
        Hu3DModelCameraSet(lbl_1_bss_EC[i][0], 3);
        lbl_1_data_3FC[i].x += lbl_1_data_54C[3].x;
        lbl_1_data_3FC[i].z = lbl_1_data_54C[3].z - lbl_1_data_3FC[i].z;
        Hu3DModelPosSetV(lbl_1_bss_EC[i][0], &lbl_1_data_3FC[i]);
        Hu3DModelRotSet(lbl_1_bss_EC[i][0], 0.0f, frandmod(360), 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_EC[i][0], 0.7f, 1.0f, 0.7f);
        Hu3DModelLayerSet(lbl_1_bss_EC[i][0], 4);
        Hu3DModelAttrSet(lbl_1_bss_EC[i][0], 1);
        if (i == 0) {
            lbl_1_bss_EC[i][1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0017), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_EC[i][1] = Hu3DModelLink(lbl_1_bss_EC[0][1]);
        }
        Hu3DModelCameraSet(lbl_1_bss_EC[i][1], 3);
        pos = lbl_1_data_3FC[i];
        pos.y += 0.3f;
        Hu3DModelPosSetV(lbl_1_bss_EC[i][1], &pos);
        Hu3DModelScaleSet(lbl_1_bss_EC[i][1], 0.93f, 1.0f, 0.93f);
        Hu3DModelLayerSet(lbl_1_bss_EC[i][1], 5);
        Hu3DModelAttrSet(lbl_1_bss_EC[i][1], 1);
        if (i != 14 && i != 16 && i != 20 && i != 22 && i != 23 && i != 25 && i != 26) {
            pos = lbl_1_data_3FC[i];
            if (i == 13 || i == 15 || i == 19) {
                if (i == 13) {
                    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0013), HU_MEMNUM_OVL, HEAP_MODEL));
                    linkMdl[3] = mdl;
                }
                else {
                    mdl = Hu3DModelLink(linkMdl[3]);
                }
                pos.x += 75.0f;
            }
            else if (i == 21 || i == 24) {
                if (i == 21) {
                    mdl = Hu3DModelCreate((void *)HuDataSelHeapReadNum(MP7_DATANUM(0x8C0014), HU_MEMNUM_OVL, HEAP_MODEL));
                    linkMdl[4] = mdl;
                }
                else {
                    mdl = Hu3DModelLink(linkMdl[4]);
                }
                pos.x += 150.0f;
            }
            else {
                if (i == 0) {
                    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C0012), HU_MEMNUM_OVL, HEAP_MODEL));
                    linkMdl[5] = mdl;
                }
                else {
                    mdl = Hu3DModelLink(linkMdl[5]);
                }
            }
            Hu3DModelCameraSet(mdl, 3);
            Hu3DModelPosSetV(mdl, &pos);
            Hu3DModelAttrSet(mdl, 1);
            *mdlP = mdl;
            mdlP++;
            count++;
        }
    }
    lbl_1_bss_E8 = 3;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_64[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8C001B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_64[i].mdlId, 3);
        Hu3DModelPosSetV(lbl_1_bss_64[i].mdlId, &tbl[i]);
        Hu3DModelLayerSet(lbl_1_bss_64[i].mdlId, 4);
        for (j = 0; j < 3; j++) {
            lbl_1_bss_64[i].motId[j] = Hu3DJointMotion(lbl_1_bss_64[i].mdlId, HuDataSelHeapReadNum(j + MP7_DATANUM(0x8C001C), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DMotionSet(lbl_1_bss_64[i].mdlId, lbl_1_bss_64[i].motId[0]);
        Hu3DModelAttrSet(lbl_1_bss_64[i].mdlId, 0x40000001);
        lbl_1_bss_64[i].unk24 = 0;
    }
    return count;
}

void fn_1_60DC(void)
{
    s32 i;
    s32 j;
    MGPLAYER *player;

    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_1EC[i].player;
        if (player->actor->pos.z < 300.0f) {
            Hu3DModelAttrSet(lbl_1_bss_20[i][0], 1);
            Hu3DModelAttrSet(lbl_1_bss_20[i][1], 1);
            Hu3DModelAttrReset(lbl_1_bss_20[i][3], 1);
            Hu3DModelAttrReset(lbl_1_bss_20[i][4], 1);
            Hu3DModelAttrSet(lbl_1_bss_36[i][0], 1);
            Hu3DModelAttrReset(lbl_1_bss_36[i][2], 1);
            for (j = 0; j < 3; j++) {
                Hu3DModelAttrReset(lbl_1_bss_64[j].mdlId, 1);
            }
            for (j = 0; j < 28; j++) {
                if (lbl_1_bss_E8 == 3) {
                    if (i == 0) {
                        lbl_1_bss_E8 = 2;
                    }
                    else {
                        lbl_1_bss_E8 = 1;
                    }
                    Hu3DModelCameraSet(lbl_1_bss_EC[j][0], lbl_1_bss_E8);
                    Hu3DModelCameraSet(lbl_1_bss_EC[j][1], lbl_1_bss_E8);
                }
                else if ((lbl_1_bss_E8 == 1 && i == 0) || (lbl_1_bss_E8 == 2 && i == 1)) {
                    Hu3DModelAttrSet(lbl_1_bss_EC[j][0], 1);
                    Hu3DModelAttrSet(lbl_1_bss_EC[j][1], 1);
                }
            }
        }
    }
}

void fn_1_6344(void)
{
}

void fn_1_6348(s32 no)
{
    MGPLAYER *player;
    s32 stkF;
    s32 row;
    s32 col;
    s32 stk;
    s32 stkX;
    s32 stkY;
    float speed;
    float mag;
    float rot;
    HuVecF pos;
    HuVecF target;
    HuVecF dir;

    player = lbl_1_bss_1EC[no].player;
    if (lbl_1_bss_1EC[no].unk20 != 0) {
        switch (lbl_1_bss_1EC[no].unk88) {
            case 0x10:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 0;
                break;
            case 0x20:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 1;
                break;
            case 0x21:
                lbl_1_bss_15C[no].unk18 = 4;
                lbl_1_bss_15C[no].unk14 = 1;
                break;
            case 0x30:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 2;
                break;
            case 0x31:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 3;
                break;
            case 0x40:
                lbl_1_bss_15C[no].unk18 = 2;
                lbl_1_bss_15C[no].unk14 = 3;
                break;
            case 0x50:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 4;
                break;
            case 0x51:
                lbl_1_bss_15C[no].unk18 = 6;
                lbl_1_bss_15C[no].unk14 = 4;
                break;
            case 0x52:
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14 = 5;
                break;
        }
        lbl_1_bss_15C[no].unk8 = 0;
        return;
    }
    fn_1_9244(&lbl_1_bss_15C[no], 0, 0, 0, 0);
    pos = player->actor->pos;
    pos.y = 0.0f;
    stkF = 0;
    if (lbl_1_bss_15C[no].comDif == 3) {
        speed = 10.0f;
    } else {
        speed = (lbl_1_bss_15C[no].comDif == 2) ? 10.0f - frandmod(2) : 8.0f;
    }
    lbl_1_bss_15C[no].speed = speed;
    if (lbl_1_bss_15C[no].unk14 == 0) {
        row = lbl_1_bss_15C[no].unk18;
        if (lbl_1_bss_15C[no].unk8 == 0) {
            if (row < 5) {
                if (row % 2 == 0) {
                    if (lbl_1_bss_15C[no].unk10 == -1) {
                        lbl_1_bss_15C[no].unk10 = frandmod(2);
                    } else {
                        lbl_1_bss_15C[no].unk10 = (lbl_1_bss_15C[no].unk10 == 0) ? 0 : ((lbl_1_bss_15C[no].unk10 == 1) ? frandmod(2) : 1);
                    }
                } else {
                    lbl_1_bss_15C[no].unk10 = (lbl_1_bss_15C[no].unk10 == 0) ? frandmod(2) : frandmod(2) + 1;
                }
            } else if (row == 5) {
            } else if (row == 6 || row == 8) {
                lbl_1_bss_15C[no].unk10 = (lbl_1_bss_15C[no].unk10 == 0) ? 0 : frandmod(2);
            } else if (row == 7) {
                lbl_1_bss_15C[no].unk10 = (lbl_1_bss_15C[no].unk10 == 0) ? frandmod(2) : 1;
            } else {
                lbl_1_bss_15C[no].unk10 = 0;
            }
            lbl_1_bss_15C[no].unk8 = 1;
        }
        col = lbl_1_bss_15C[no].unk10;
        target.x = lbl_1_data_48[row][col].x;
        target.y = 0.0f;
        target.z = lbl_1_data_54C[3].z - lbl_1_data_48[row][col].z;
        stkF = 1;
        MgPlayerComStkOn(player);
        if (MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f)) {
            MgPlayerComStkOff(player);
            stkF = 0;
            lbl_1_bss_15C[no].unk18++;
            lbl_1_bss_15C[no].unk8 = 0;
            if (row == 10) {
                lbl_1_bss_15C[no].unk18 = 0;
                lbl_1_bss_15C[no].unk14++;
            }
        }
    } else if (lbl_1_bss_15C[no].unk14 == 1) {
        row = lbl_1_bss_15C[no].unk18;
        if (row == 0 || row == 4) {
            target.x = lbl_1_data_1D4[row].x;
            target.y = 0.0f;
            target.z = lbl_1_data_1D4[row].z;
            stkF = 1;
            MgPlayerComStkOn(player);
            if (MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f)) {
                MgPlayerComStkOff(player);
                stkF = 0;
                lbl_1_bss_15C[no].unk18++;
                lbl_1_bss_15C[no].unk8 = 0;
            }
        } else {
            if (lbl_1_bss_15C[no].unk8 == 0) {
                if (lbl_1_bss_15C[no].comDif == 3) {
                    lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x;
                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                } else if (lbl_1_bss_15C[no].comDif == 2) {
                    if (row == 5 || row == 7) {
                        lbl_1_bss_15C[no].tgt.x = 20.0f + lbl_1_data_1D4[row].x;
                    } else if (row == 6 || row == 8) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - 20.0f;
                    } else if (frandmod(2)) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x + frandmod(10);
                    } else {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - frandmod(10);
                    }
                    if (frandmod(15) == 0) {
                        if (row != 0 && row != 9 && lbl_1_bss_15C[no].unk1C < 1) {
                            if (frandmod(2)) {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z - (lbl_1_data_1D4[row].z - lbl_1_data_1D4[row - 1].z) * 0.5f;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z + (lbl_1_data_1D4[row + 1].z - lbl_1_data_1D4[row].z) * 0.5f;
                            }
                            lbl_1_bss_15C[no].unk1C++;
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                        }
                    } else {
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                    }
                } else if (lbl_1_bss_15C[no].comDif == 1) {
                    if (row == 5 || row == 7) {
                        lbl_1_bss_15C[no].tgt.x = 50.0f + lbl_1_data_1D4[row].x;
                    } else if (row == 6 || row == 8) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - 50.0f;
                    } else if (frandmod(2)) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x + frandmod(10);
                    } else {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - frandmod(10);
                    }
                    if (frandmod(5) == 0) {
                        if (row != 0 && row != 9 && lbl_1_bss_15C[no].unk1C < 2) {
                            if (frandmod(2)) {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z - (lbl_1_data_1D4[row].z - lbl_1_data_1D4[row - 1].z) * 0.5f;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z + (lbl_1_data_1D4[row + 1].z - lbl_1_data_1D4[row].z) * 0.5f;
                            }
                            lbl_1_bss_15C[no].unk1C++;
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                        }
                    } else {
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                    }
                } else {
                    if (row == 5 || row == 7) {
                        lbl_1_bss_15C[no].tgt.x = 70.0f + lbl_1_data_1D4[row].x;
                    } else if (row == 6 || row == 8) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - 70.0f;
                    } else if (frandmod(2)) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x + frandmod(10);
                    } else {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_1D4[row].x - frandmod(10);
                    }
                    if (frandmod(3) == 0) {
                        if (row != 0 && row != 9 && lbl_1_bss_15C[no].unk1C < 3) {
                            if (frandmod(2)) {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z - (lbl_1_data_1D4[row].z - lbl_1_data_1D4[row - 1].z) * 0.5f;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z + (lbl_1_data_1D4[row + 1].z - lbl_1_data_1D4[row].z) * 0.5f;
                            }
                            lbl_1_bss_15C[no].unk1C++;
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                        }
                    } else {
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_1D4[row].z;
                    }
                }
                lbl_1_bss_15C[no].unk8 = 1;
            }
            target.x = lbl_1_bss_15C[no].tgt.x;
            target.y = 0.0f;
            target.z = lbl_1_bss_15C[no].tgt.z;
            PSVECSubtract(&target, &pos, &dir);
            mag = PSVECMag(&dir);
            if (mag > 5.0f) {
                rot = (180.0 * (atan2(dir.x, dir.z) / M_PI)) + 25.0f;
                stk = 56;
            } else {
                rot = 0.0f;
                stk = 0;
                if (player->actor->colGroundAttr & 0x407F) {
                            lbl_1_bss_15C[no].unk18++;
                            lbl_1_bss_15C[no].unk8 = 0;
                            if (row == 9) {
                                lbl_1_bss_15C[no].unk18 = 0;
                                lbl_1_bss_15C[no].unk14++;
                                lbl_1_bss_15C[no].unk1C = 0;
                            }
                    return;
                }
            }
            if (player->actor->colGroundAttr & 0x407F) {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0x100, 0);
            } else {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0, 0x100);
            }
        }
    } else if (lbl_1_bss_15C[no].unk14 == 2) {
        row = lbl_1_bss_15C[no].unk18;
        target.x = lbl_1_data_24C.x;
        target.y = 0.0f;
        target.z = lbl_1_data_24C.z - 100.0f;
        if (lbl_1_bss_1EC[no].unk1C == -1) {
            stkF = 1;
            MgPlayerComStkOn(player);
            MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f);
        } else {
            stkF = 0;
            lbl_1_bss_15C[no].unk18 = 0;
            lbl_1_bss_15C[no].unk8 = 0;
            lbl_1_bss_15C[no].unk14++;
        }
    } else if (lbl_1_bss_15C[no].unk14 == 3) {
        if (lbl_1_bss_1EC[no].unk1C < 6) {
            return;
        }
        row = lbl_1_bss_15C[no].unk18;
        if (row == 0 || row == 2 || row == 4 || row == 7 || row == 10 || (row == 1 && lbl_1_bss_15C[no].comDif == 0)) {
            target.x = lbl_1_data_258[row].x;
            target.y = 0.0f;
            target.z = lbl_1_data_258[row].z;
            stkF = 1;
            MgPlayerComStkOn(player);
            if (MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f)) {
                MgPlayerComStkOff(player);
                stkF = 0;
                lbl_1_bss_15C[no].unk18++;
                lbl_1_bss_15C[no].unk8 = 0;
                if (row == 10) {
                    lbl_1_bss_15C[no].unk18 = 0;
                    lbl_1_bss_15C[no].unk14++;
                    lbl_1_bss_15C[no].unk10 = -1;
                }
                return;
            }
        } else {
            target.x = lbl_1_data_258[row].x;
            target.y = 0.0f;
            target.z = lbl_1_data_258[row].z;
            PSVECSubtract(&target, &pos, &dir);
            mag = PSVECMag(&dir);
            if (mag > 5.0f) {
                rot = (180.0 * (atan2(dir.x, dir.z) / M_PI)) + 25.0f;
                stk = 56;
            } else {
                rot = 0.0f;
                stk = 0;
                if (player->actor->colGroundAttr & 0x407F) {
                            lbl_1_bss_15C[no].unk18++;
                            lbl_1_bss_15C[no].unk8 = 0;
                    return;
                }
            }
            if (player->actor->colGroundAttr & 0x407F) {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0x100, 0);
            } else {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0, 0x100);
            }
        }
    } else if (lbl_1_bss_15C[no].unk14 == 4) {
        row = lbl_1_bss_15C[no].unk18;
        if (lbl_1_bss_15C[no].unk8 == 0) {
            if (row == 0 || row == 6) {
                lbl_1_bss_15C[no].unk10 = frandmod(2);
            }
            lbl_1_bss_15C[no].unk8 = 1;
        }
        col = lbl_1_bss_15C[no].unk10;
        if (row % 2 == 0) {
            if (((row == 2 || row == 4) && col == 0) || ((row == 8 || row == 10) && col == 1)) {
                if (lbl_1_bss_15C[no].unk8 == 1) {
                    if (lbl_1_bss_15C[no].comDif == 3) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x;
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                    } else if (lbl_1_bss_15C[no].comDif == 2) {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(20);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(20);
                        }
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                    } else if (lbl_1_bss_15C[no].comDif == 1) {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(50);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(50);
                        }
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                    } else {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(70);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(70);
                        }
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                    }
                    lbl_1_bss_15C[no].unk8 = 2;
                }
                target.x = lbl_1_bss_15C[no].tgt.x;
                target.y = 0.0f;
                target.z = lbl_1_bss_15C[no].tgt.z;
            } else {
                target.x = lbl_1_data_2DC[row][col].x;
                target.y = 0.0f;
                target.z = lbl_1_data_2DC[row][col].z;
            }
            stkF = 1;
            MgPlayerComStkOn(player);
            if (MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f)) {
                MgPlayerComStkOff(player);
                stkF = 0;
                lbl_1_bss_15C[no].unk18++;
                lbl_1_bss_15C[no].unk8 = 0;
            }
        } else {
            if (((row == 1 || row == 3) && col == 0) || ((row == 7 || row == 9) && col == 1)) {
                if (lbl_1_bss_15C[no].unk8 == 1) {
                    if (lbl_1_bss_15C[no].comDif == 3) {
                        lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x;
                        lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                    } else if (lbl_1_bss_15C[no].comDif == 2) {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(20);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(20);
                        }
                        if (frandmod(15) == 0) {
                            if (row != 0 && row != 11 && lbl_1_bss_15C[no].unk1C < 1) {
                                if (frandmod(2)) {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z - (lbl_1_data_2DC[row][col].z - lbl_1_data_2DC[row - 1][col].z) * 0.5f;
                                } else {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z + (lbl_1_data_2DC[row + 1][col].z - lbl_1_data_2DC[row][col].z) * 0.5f;
                                }
                                lbl_1_bss_15C[no].unk1C++;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                            }
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                        }
                    } else if (lbl_1_bss_15C[no].comDif == 1) {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(50);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(50);
                        }
                        if (frandmod(5) == 0) {
                            if (row != 0 && row != 11 && lbl_1_bss_15C[no].unk1C < 2) {
                                if (frandmod(2)) {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z - (lbl_1_data_2DC[row][col].z - lbl_1_data_2DC[row - 1][col].z) * 0.5f;
                                } else {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z + (lbl_1_data_2DC[row + 1][col].z - lbl_1_data_2DC[row][col].z) * 0.5f;
                                }
                                lbl_1_bss_15C[no].unk1C++;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                            }
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                        }
                    } else {
                        if (frandmod(2)) {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x + frandmod(70);
                        } else {
                            lbl_1_bss_15C[no].tgt.x = lbl_1_data_2DC[row][col].x - frandmod(70);
                        }
                        if (frandmod(3) == 0) {
                            if (row != 0 && row != 11 && lbl_1_bss_15C[no].unk1C < 3) {
                                if (frandmod(2)) {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z - (lbl_1_data_2DC[row][col].z - lbl_1_data_2DC[row - 1][col].z) * 0.5f;
                                } else {
                                    lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z + (lbl_1_data_2DC[row + 1][col].z - lbl_1_data_2DC[row][col].z) * 0.5f;
                                }
                                lbl_1_bss_15C[no].unk1C++;
                            } else {
                                lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                            }
                        } else {
                            lbl_1_bss_15C[no].tgt.z = lbl_1_data_2DC[row][col].z;
                        }
                    }
                    lbl_1_bss_15C[no].unk8 = 2;
                }
                target.x = lbl_1_bss_15C[no].tgt.x;
                target.y = 0.0f;
                target.z = lbl_1_bss_15C[no].tgt.z;
            } else {
                target.x = lbl_1_data_2DC[row][col].x;
                target.y = 0.0f;
                target.z = lbl_1_data_2DC[row][col].z;
            }
            PSVECSubtract(&target, &pos, &dir);
            mag = PSVECMag(&dir);
            if (mag > 5.0f) {
                rot = (180.0 * (atan2(dir.x, dir.z) / M_PI)) + 25.0f;
                stk = 56;
            } else {
                rot = 0.0f;
                stk = 0;
                if (player->actor->colGroundAttr & 0x407F) {
                            lbl_1_bss_15C[no].unk18++;
                            lbl_1_bss_15C[no].unk8 = 0;
                            if (row == 11) {
                                lbl_1_bss_15C[no].unk18 = 0;
                                lbl_1_bss_15C[no].unk14++;
                                lbl_1_bss_15C[no].unk10 = -1;
                                lbl_1_bss_15C[no].unk1C = 0;
                            }
                    return;
                }
            }
            if (player->actor->colGroundAttr & 0x407F) {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0x100, 0);
            } else {
                stkY = -cos(M_PI * rot / 180.0) * stk;
                stkX = sin(M_PI * rot / 180.0) * stk;
                fn_1_9244(&lbl_1_bss_15C[no], stkX, stkY, 0, 0x100);
            }
        }
    } else if (lbl_1_bss_15C[no].unk14 == 5) {
        target.x = pos.x;
        target.y = 0.0f;
        target.z = -9250.0f;
        stkF = 1;
        MgPlayerComStkOn(player);
        MgActorVecChase(player, &target, lbl_1_bss_15C[no].speed, 5.0f);
    }
    if (!stkF) {
        MgPlayerPadSet(player, lbl_1_bss_15C[no].stkX, lbl_1_bss_15C[no].stkY, lbl_1_bss_15C[no].btnDown, lbl_1_bss_15C[no].btn);
    }
}

void fn_1_9244(M762_UNK15C *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}

s32 fn_1_9258(s32 seNo, s16 mdlId, s16 camNo, s32 seId, s32 no)
{
    s32 id;
    s16 pan;

    pan = (no == 0) ? 0x38 : 0x48;
    if (seNo == -1) {
        id = seId;
    }
    else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXPanning(id, pan);
    return id;
}

s32 fn_1_92E8(s32 seNo, s16 mdlId, s16 camNo, s32 seId)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float y;
    s32 id;
    s32 volMin = 104;
    s16 vol;
    s32 volMax = 127;

    scale = 480.0f / (volMax - volMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    y = pos2d.y;
    vol = volMin + (s32)(y / scale);
    if (seNo == -1) {
        id = seId;
    }
    else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXVolSet(id, vol);
    return id;
}

void fn_1_9480(void)
{
    s32 i;
    s32 motNo;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_64[i].unk24 == 0) {
            motNo = frandmod(3);
            Hu3DMotionShiftSet(lbl_1_bss_64[i].mdlId, lbl_1_bss_64[i].motId[motNo], 0.0f, 8.0f, 0x40000001);
            lbl_1_bss_64[i].unk24 = (motNo == 0) ? 52 : (motNo == 1) ? 52 : 32;
        }
        else {
            lbl_1_bss_64[i].unk24--;
        }
    }
    HuPrcVSleep();
}
