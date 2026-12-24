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
#include "game/esprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "math.h"

typedef struct M760_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 mot[8]; // 0x08
    s16 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 espTime; // 0x24
    u8 unk28[0x58 - 0x28];
    float rotY; // 0x58
    s32 padNo; // 0x5C
    s16 espId; // 0x60
    s16 unk62;
    s32 unk64; // 0x64
    s32 result; // 0x68
    s32 unk6C; // 0x6C
    s16 mdlIdSub[2]; // 0x70
    s16 mdlId4; // 0x74
} M760_PLAYER; // Size 0x78

typedef struct M760_UNK4B0_s {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
    s32 unkC; // 0x0C
    s32 unk10; // 0x10
    s32 unk14; // 0x14
    u8 unk18[0x1C - 0x18];
    s32 stkX; // 0x1C
    s32 stkY; // 0x20
    s32 btnDown; // 0x24
    s32 btn; // 0x28
    u8 unk2C[0x30 - 0x2C];
    float angle; // 0x30
} M760_UNK4B0; // Size 0x34

typedef struct M760_ROUTE_s {
    s32 idx[10];
    s32 num;
} M760_ROUTE;

typedef struct M760_ENEMY_s {
    s16 mdlId; // 0x00
    s16 mot[11]; // 0x02
    u8 unk18[0x1C - 0x18];
    s32 unk1C; // 0x1C
    u8 unk20[0x24 - 0x20];
    s32 mode; // 0x24
    MGACTOR *actor; // 0x28
    HuVecF pos; // 0x2C
    HuVecF target; // 0x38
    float rotY; // 0x44
    float chaseRot; // 0x48
    s32 playerNo; // 0x4C
    s32 time; // 0x50
    s32 unk54; // 0x54
    s32 unk58; // 0x58
} M760_ENEMY; // Size 0x5C

typedef struct M760_CAMDATA_s {
    HuVecF pos;
    HuVecF target;
} M760_CAMDATA;

void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_27C(s16 mode, s16 frameNo);
void fn_1_2B0(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_30C(s16 mode, s16 frameNo);
void fn_1_32C(s16 mode, s16 frameNo);
void fn_1_360(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_3A0(s16 mode, s16 frameNo);
void fn_1_3D4(void);
s32 fn_1_4A8(void);
s32 fn_1_644(void);
void fn_1_1580(void);
void fn_1_1704(void);
s32 fn_1_18B4(void);
void fn_1_21B8(void);
void fn_1_21F8(void);
void fn_1_224C(void);
void fn_1_2420(void);
void fn_1_2424(void);
void fn_1_2454(void);
void fn_1_2458(s32 no);
void fn_1_27EC(void);
int fn_1_3388(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_3124(void);
void fn_1_31D4(void);
void fn_1_33C0(void);
void fn_1_3984(void);
void fn_1_3A9C(void);
void fn_1_432C(void);
void fn_1_47C4(void);
void fn_1_5060(s32 arg0);
void fn_1_5364(void);
void fn_1_55C0(s32 arg0);
int fn_1_59F0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_5BE8(void);
void fn_1_5C5C(void);
s32 fn_1_5C7C(s16 *mdlId);
void fn_1_646C(void);
void fn_1_6470(void);
void fn_1_6474(s32 no);
void fn_1_7A20(M760_UNK4B0 *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);
s32 fn_1_7A34(s32 seNo, s16 mdlId, s16 camNo, s32 seId);
s32 fn_1_7BCC(s32 seNo, s16 mdlId, s16 camNo, s32 seId);
void fn_1_7D64(void);

MGTIMER *lbl_1_bss_678;
s16 lbl_1_bss_674;
HuVecF lbl_1_bss_668;
HuVecF lbl_1_bss_65C;
GXColor lbl_1_bss_658;
s32 lbl_1_bss_64C[3];
OM_CAMERA_VIEW lbl_1_bss_630;
M760_PLAYER lbl_1_bss_540[2];
s32 lbl_1_bss_538[2];
char lbl_1_bss_518[32];
M760_UNK4B0 lbl_1_bss_4B0[2];
M760_ENEMY lbl_1_bss_118[10];
s16 lbl_1_bss_114;
s16 lbl_1_bss_106[7];
s16 lbl_1_bss_104;
s32 lbl_1_bss_100;
HuVecF lbl_1_bss_AC[7];
HuVecF lbl_1_bss_58[7];
s32 lbl_1_bss_54;
s32 lbl_1_bss_50;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_48;
s32 lbl_1_bss_44;
s32 lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_14[10];
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_D8, fn_1_27C, fn_1_2B0, fn_1_2D0, fn_1_30C, fn_1_32C, fn_1_360, fn_1_380, fn_1_3A0 };

M760_CAMDATA lbl_1_data_28[4] = {
    { { 3.7f, 2896.263f, 3388.529f }, { 3.7f, 137.398f, -86.821f } },
    { { 0.0f, 457.247f, 1499.52f }, { 0.0f, 0.0f, 0.0f } },
    { { -289.098f, 850.056f, 831.084f }, { -289.098f, 545.878f, -166.453f } },
    { { 1.77f, 574.475f, 1997.394f }, { 1.77f, 37.115f, -55.85f } },
};

u32 lbl_1_data_88[8] = {
    DATA_MAKE_NUM(0xB0, 0x00), DATA_MAKE_NUM(0xB0, 0x01), DATA_MAKE_NUM(0xAA, 0xA3), DATA_MAKE_NUM(0xB0, 0x17),
    DATA_MAKE_NUM(0xAA, 0x54), DATA_MAKE_NUM(0xAA, 0x3C), DATA_MAKE_NUM(0xB0, 0x06), DATA_MAKE_NUM(0xB0, 0x1B),
};

s32 lbl_1_data_A8[15] = { 30, 30, 40, 70, 37, 35, 30, -1, 50, -1, 55, -1, 0, 0, 0 };

HuVecF lbl_1_data_E4[7] = {
    { -900.0f, 900.0f, -449.101f },
    { -900.0f, 900.0f, 28.4176f },
    { -900.0f, 900.0f, 490.4747f },
    { 900.0f, 900.0f, -402.577f },
    { 900.0f, 900.0f, 305.8253f },
    { 900.0f, 900.0f, 625.0046f },
    { -298.431f, 900.0f, -800.0f },
};

HuVecF lbl_1_data_138[7] = {
    { -750.0f, 0.0f, -415.0f },
    { -730.0f, -135.0f, 0.0f },
    { -712.0f, -80.0f, 555.0f },
    { 840.0f, -50.0f, -375.0f },
    { 752.0f, -50.0f, 230.0f },
    { 688.0f, -70.0f, 650.0f },
    { -280.0f, 0.0f, -735.0f },
};

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 5000.0f, 1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 32730, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3D4();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

const GXColor lbl_1_rodata_60 = { 255, 255, 255 };
const float lbl_1_rodata_64[3] = { 0.8f, 0.8f, 0.8f };

void fn_1_27C(s16 mode, s16 frameNo)
{
    if (fn_1_644()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_2B0(s16 mode, s16 frameNo)
{
    fn_1_1580();
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
    if (fn_1_4A8()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
    fn_1_1704();
}

void fn_1_32C(s16 mode, s16 frameNo)
{
    if (fn_1_18B4()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_360(s16 mode, s16 frameNo)
{
    fn_1_21B8();
}

void fn_1_380(s16 mode, s16 frameNo)
{
    fn_1_21F8();
}

void fn_1_3A0(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_3D4(void)
{
    fn_1_224C();
    fn_1_2424();
    fn_1_5BE8();
    fn_1_27EC();
    fn_1_33C0();
    MgActorExec();
    lbl_1_bss_54 = 0;
    lbl_1_bss_50 = 0;
    lbl_1_bss_48 = 0;
    lbl_1_bss_44 = 0;
    lbl_1_bss_40 = 0;
    lbl_1_bss_3C = 0;
    lbl_1_bss_10 = 0;
    lbl_1_bss_4C = 0;
    lbl_1_bss_678 = NULL;
    lbl_1_bss_C = -1;
}

s32 fn_1_4A8(void)
{
    s32 i;
    s32 ret = FALSE;

    if (lbl_1_bss_4C == 16200) {
        lbl_1_bss_678 = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_678, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_678, 524.0f, 61.0f);
        MgTimerModeOnSet(lbl_1_bss_678, 0);
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
    }
    fn_1_3124();
    fn_1_3984();
    MgActorExec();
    lbl_1_bss_4C++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_540[i].result == -1) {
            ret = TRUE;
        }
    }
    if (lbl_1_bss_678) {
        if (MgTimerDoneCheck(lbl_1_bss_678)) {
            HuPrcVSleep();
            ret = TRUE;
        }
        if (ret) {
            MgTimerModeOffSet(lbl_1_bss_678);
            MgTimerRecordDispOff(lbl_1_bss_678);
        }
    }
    return ret;
}

s32 fn_1_644(void)
{
    s32 i;
    s32 flag;
    s32 num;
    s32 ret;
    HuVecF pos;
    HuVecF pos2D;
    HuVecF ofs;

    ret = FALSE;
    if (lbl_1_bss_50 == 0) {
        lbl_1_bss_8 = HuAudFXPlay(0x6B6);
    }
    lbl_1_bss_50++;
    if (lbl_1_bss_50 == 30) {
        for (i = 0; i < 2; i++) {
            CharMotionShiftSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            if (lbl_1_bss_540[i].charNo == 3) {
                Hu3DModelHookSet(lbl_1_bss_540[i].mdlId, CharModelItemHookGet(lbl_1_bss_540[i].charNo, 2, 4), lbl_1_bss_540[i].mdlId4);
            }
        }
    }
    else if (lbl_1_bss_50 == 35) {
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_540[i].charNo == 3) {
                Hu3DModelAttrReset(lbl_1_bss_540[i].mdlId4, HU3D_ATTR_DISPOFF);
            }
        }
    }
    else if (lbl_1_bss_50 == 175) {
        HuAudFXPlay(0x376);
    }
    else if (lbl_1_bss_50 == 195) {
        fn_1_2458(2);
        omCameraViewMove(&lbl_1_bss_630, 45, 0);
    }
    else if (lbl_1_bss_50 == 315) {
        fn_1_2458(1);
        omCameraViewMove(&lbl_1_bss_630, 45, 0);
        for (i = 0; i < 2; i++) {
            if (lbl_1_data_A8[lbl_1_bss_540[i].charNo] != -1) {
                Hu3DModelHookReset(lbl_1_bss_540[i].mdlId);
            }
            Hu3DModelKill(lbl_1_bss_540[i].mdlIdSub[0]);
            Hu3DModelKill(lbl_1_bss_540[i].mdlIdSub[1]);
            if (lbl_1_bss_540[i].charNo == 3) {
                Hu3DModelHookReset(lbl_1_bss_540[i].mdlId);
                Hu3DModelKill(lbl_1_bss_540[i].mdlId4);
            }
            CharMotionSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[0]);
            Hu3DModelAttrSet(lbl_1_bss_540[i].mdlId, HU3D_MOTATTR_PAUSE);
            MgActorRotYSet(lbl_1_bss_540[i].player->actor, 180.0f);
        }
    }
    else if (lbl_1_bss_50 == 500) {
        fn_1_2458(0);
        omCameraViewMove(&lbl_1_bss_630, 45, 0);
        for (i = 0; i < 3; i++) {
            Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[7], frandmod(20), 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_118[i].mode = 7;
            lbl_1_bss_118[i].rotY = 0.0f;
            MgActorRotYSet(lbl_1_bss_118[i].actor, lbl_1_bss_118[i].rotY);
            lbl_1_bss_118[i].time = (i + 1) * frandmod(15);
        }
        Hu3DModelKill(lbl_1_bss_114);
        lbl_1_bss_54 = -1;
        HuAudFXFadeOut(lbl_1_bss_8, 1000);
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_data_A8[lbl_1_bss_540[i].charNo] != -1 && lbl_1_bss_50 == lbl_1_data_A8[lbl_1_bss_540[i].charNo] + 30) {
            if (lbl_1_bss_540[i].charNo == 8) {
                sprintf(lbl_1_bss_518, CharModelItemHookGet(lbl_1_bss_540[i].charNo, 2, 2));
            }
            else if (lbl_1_bss_540[i].charNo == 10) {
                sprintf(lbl_1_bss_518, CharModelItemHookGet(lbl_1_bss_540[i].charNo, 2, 4));
            }
            else if (lbl_1_bss_540[i].charNo == 4) {
                sprintf(lbl_1_bss_518, CharModelItemHookGet(lbl_1_bss_540[i].charNo, 2, 1));
            }
            else {
                sprintf(lbl_1_bss_518, CharModelItemHookGet(lbl_1_bss_540[i].charNo, 2, 0));
            }
            Hu3DModelHookSet(lbl_1_bss_540[i].mdlId, lbl_1_bss_518, lbl_1_bss_540[i].mdlIdSub[1]);
            Hu3DModelAttrReset(lbl_1_bss_540[i].mdlIdSub[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_540[i].mdlIdSub[0], HU3D_ATTR_DISPOFF);
        }
        flag = FALSE;
        if (lbl_1_bss_540[i].charNo == 0 && lbl_1_bss_50 == 105) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 1 && lbl_1_bss_50 == 95) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 2 && lbl_1_bss_50 == 112) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 3 && lbl_1_bss_50 == 117) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 4 && lbl_1_bss_50 == 100) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 5 && lbl_1_bss_50 == 104) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 6 && lbl_1_bss_50 == 99) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 7 && lbl_1_bss_50 == 118) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 8 && lbl_1_bss_50 == 106) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 9 && lbl_1_bss_50 == 103) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 10 && lbl_1_bss_50 == 125) {
            flag = TRUE;
        }
        if (lbl_1_bss_540[i].charNo == 11 && lbl_1_bss_50 == 70) {
            flag = TRUE;
        }
        if (flag) {
            fn_1_7A34(0x6B3, lbl_1_bss_540[i].mdlId, 1, -1);
        }
    }
    if (lbl_1_bss_50 > 420) {
        if (lbl_1_bss_50 == 425) {
            HuAudFXPlay(0x6B5);
        }
        if (lbl_1_bss_54 == 0 && omCameraViewCheck(1)) {
            num = 0;
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_540[i].charNo == 11) {
                    pos = lbl_1_bss_540[i].player->actor->pos;
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_540[i].mdlId, "ske_head", &pos);
                }
                Hu3D3Dto2D(&pos, 1, &pos2D);
                ofs.x = 30.0f;
                ofs.y = 0.0f;
                if (lbl_1_bss_540[i].charNo == 3) {
                    ofs.y -= 20.0f;
                }
                else if (lbl_1_bss_540[i].charNo == 4) {
                    ofs.x += 10.0f;
                    ofs.y -= 10.0f;
                }
                else if (lbl_1_bss_540[i].charNo == 6) {
                    ofs.x += 5.0f;
                    ofs.x -= 10.0f;
                }
                else if (lbl_1_bss_540[i].charNo == 8) {
                    ofs.x += 5.0f;
                }
                else if (lbl_1_bss_540[i].charNo == 10) {
                    ofs.x += 5.0f;
                    ofs.y -= 30.0f;
                }
                else if (lbl_1_bss_540[i].charNo == 11) {
                    ofs.y -= 50.0f;
                }
                espPosSet(lbl_1_bss_540[i].espId, pos2D.x + ofs.x, pos2D.y + ofs.y);
                espDispOn(lbl_1_bss_540[i].espId);
                espAttrReset(lbl_1_bss_540[i].espId, HUSPR_ATTR_NOANIM);
                espSpeedSet(lbl_1_bss_540[i].espId, 1.0f);
                if (lbl_1_bss_540[i].espTime <= 10) {
                    espTPLvlSet(lbl_1_bss_540[i].espId, 0.1f * lbl_1_bss_540[i].espTime);
                }
                else if (lbl_1_bss_540[i].espTime >= 60 && lbl_1_bss_540[i].espTime <= 70) {
                    espTPLvlSet(lbl_1_bss_540[i].espId, 0.1f * (70 - lbl_1_bss_540[i].espTime));
                }
                if (++lbl_1_bss_540[i].espTime >= 70) {
                    num++;
                    lbl_1_bss_540[i].espTime = 70;
                    if (lbl_1_bss_540[i].espId != -1) {
                        espKill(lbl_1_bss_540[i].espId);
                        lbl_1_bss_540[i].espId = -1;
                    }
                }
            }
            if (num == 2) {
                lbl_1_bss_54 = 1;
            }
        }
    }
    if (lbl_1_bss_54 == -1 && omCameraViewCheck(1)) {
        lbl_1_bss_50 = 0;
        lbl_1_bss_54 = 0;
        ret = TRUE;
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
    }
    MgActorExec();
    return ret;
}

void fn_1_1580(void)
{
    s32 i;

    fn_1_432C();
    lbl_1_bss_50++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_50 == 15) {
            CharMotionShiftSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(lbl_1_bss_540[i].mdlId, HU3D_MOTATTR_PAUSE);
        }
        else if (lbl_1_bss_50 >= 119) {
            MgPlayerAttrReset(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
        }
    }
    if (lbl_1_bss_50 >= 119) {
        for (i = 0; i < 3; i++) {
            lbl_1_bss_118[i].time = (i + 1) * frandmod(15);
        }
    }
    MgActorExec();
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(0x3B);
    }
}

void fn_1_1704(void)
{
    s32 i;
    s32 num;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_4B0[i].unk4 = 0;
    }
    !lbl_1_bss_44;
    lbl_1_bss_44 = 1;
    lbl_1_bss_54 = 0;
    lbl_1_bss_50 = 0;
    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 1000);
        lbl_1_bss_C = -1;
    }
    while (TRUE) {
        num = 0;
        for (i = 0; i < 2; i++) {
            if ((lbl_1_bss_540[i].player->actor->colGroundAttr & 0x407F) && lbl_1_bss_540[i].player->mode == MGPLAYER_MODE_WALK) {
                num++;
            }
        }
        if (num == 2) {
            break;
        }
        MgActorExec();
        HuPrcVSleep();
    }
    while (TRUE) {
        fn_1_31D4();
        fn_1_47C4();
        MgActorExec();
        if (++lbl_1_bss_50 == 150) {
            break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_50 = 0;
}

s32 fn_1_18B4(void)
{
    s32 i;
    s32 winner;
    s32 time;
    s32 t;
    s32 ret;
    s32 playerNo;
    s32 num[2];
    float angle;
    float rotY;
    float step;
    float diff;
    HuVecF otherPos;
    HuVecF winPos;
    HuVecF dir;

    ret = FALSE;
    if (lbl_1_bss_50 == 0) {
        fn_1_5364();
        lbl_1_bss_54 = 2;
        winner = -1;
        num[0] = num[1] = 0;
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_540[i].result == 0) {
                lbl_1_bss_54 = 0;
                winner = i;
                num[0]++;
            }
            if (lbl_1_bss_540[i].result == -1) {
                num[1]++;
            }
        }
        if (num[0] == 2 || num[1] == 2) {
            lbl_1_bss_54 = 2;
            for (i = 0; i < 2; i++) {
                lbl_1_bss_540[i].result = 1;
            }
        }
        lbl_1_bss_50 = (lbl_1_bss_54 == 2) ? -1 : 1;
        lbl_1_bss_44 = (lbl_1_bss_54 == 2) ? 0 : 1;
        if (lbl_1_bss_54 == 0) {
            step = 0.0f;
            winPos = lbl_1_bss_540[winner].player->actor->pos;
            otherPos = lbl_1_bss_540[winner ^ 1].player->actor->pos;
            PSVECSubtract(&otherPos, &winPos, &dir);
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            rotY = lbl_1_bss_540[winner].player->actor->rotY;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            if (rotY < 0.0f) {
                rotY += 360.0f;
            }
            if (rotY > angle) {
                diff = 360.0f - rotY;
                angle += diff;
            }
            else {
                diff = rotY;
                angle -= diff;
            }
            time = 30;
            if (angle < 180.0f) {
                step = angle / time;
            }
            else {
                step = -(360.0f - angle) / time;
            }
            CharMotionShiftSet(lbl_1_bss_540[winner].charNo, lbl_1_bss_540[winner].mot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            t = 0;
            while (TRUE) {
                for (i = 0; i < 2; i++) {
                    MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
                }
                if (++t <= time) {
                    lbl_1_bss_540[winner].player->actor->rotY += step;
                    if (t == time) {
                        CharMotionShiftSet(lbl_1_bss_540[winner].charNo, lbl_1_bss_540[winner].mot[5], 0.0f, 16.0f, HU3D_MOTATTR_LOOP);
                    }
                }
                else if (t == time + 30) {
                    break;
                }
                MgActorExec();
                HuPrcVSleep();
            }
        }
    }
    if (lbl_1_bss_54 == 0) {
        WipeColorSet(255, 255, 255);
        WipeCreate(WIPE_MODE_OUT, 0, 60);
        lbl_1_bss_54 = 1;
    }
    if (!WipeCheckEnd()) {
        if (lbl_1_bss_54 == 1) {
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, 0, 60);
            lbl_1_bss_54 = 2;
            fn_1_2458(3);
            omCameraViewSet(&lbl_1_bss_630);
            if (lbl_1_bss_50 != -1) {
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_540[i].mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelScaleSet(lbl_1_bss_540[i].mdlId, 1.0f, 1.0f, 1.0f);
                    if (lbl_1_bss_540[i].result == 0) {
                        Hu3DModelPosSet(lbl_1_bss_540[i].mdlId, 0.0f, 0.0f, 550.0f);
                        Hu3DModelRotSet(lbl_1_bss_540[i].mdlId, 0.0f, 0.0f, 0.0f);
                        CharMotionSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[0]);
                    }
                }
            }
            if (lbl_1_bss_44) {
                fn_1_55C0(0);
            }
            lbl_1_bss_8 = HuAudFXPlay(0x6B6);
        }
        else if (lbl_1_bss_54 == 2) {
            MgSeqWinSet(-1, -1, -1, -1);
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_540[i].result == 0) {
                    CharMotionShiftSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[6], 0.0f, 8.0f, 0);
                    MgSeqWinSet(GwPlayerConf[lbl_1_bss_538[i]].charNo, -1, -1, -1);
                    playerNo = lbl_1_bss_538[i];
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                    }
                }
                else if (lbl_1_bss_540[i].result <= 0) {
                    CharMotionShiftSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[7], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
            }
            ret = TRUE;
        }
    }
    else if (lbl_1_bss_54 == 1) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
        }
        MgActorExec();
    }
    else if (lbl_1_bss_54 == 2 && lbl_1_bss_44) {
        fn_1_55C0(1);
    }
    if (lbl_1_bss_54 < 2) {
        return FALSE;
    }
    else {
        return ret;
    }
}

void fn_1_21B8(void)
{
    if (lbl_1_bss_44) {
        fn_1_55C0(1);
    }
    else {
        MgActorExec();
    }
}

void fn_1_21F8(void)
{
    if (lbl_1_bss_44) {
        HuAudFXFadeOut(lbl_1_bss_8, 1000);
        fn_1_55C0(1);
    }
    else {
        MgActorExec();
    }
}

void fn_1_224C(void)
{
    Hu3DAmbColorSet(lbl_1_rodata_64[0], lbl_1_rodata_64[1], lbl_1_rodata_64[2]);
    {
        HuVecF posInit = { 0.0f, 1000.0f, 1000.0f };
        HuVecF *posP = &posInit;
        lbl_1_bss_668 = *posP;
    }
    {
        HuVecF dirInit = { 0.0f, -1.0f, -1.0f };
        HuVecF *dirP = &dirInit;
        lbl_1_bss_65C = *dirP;
    }
    lbl_1_bss_658.r = lbl_1_rodata_60.r;
    lbl_1_bss_658.g = lbl_1_rodata_60.g;
    lbl_1_bss_658.b = lbl_1_rodata_60.b;
    lbl_1_bss_658.a = 255;
    lbl_1_bss_674 = Hu3DGLightCreateV(&lbl_1_bss_668, &lbl_1_bss_65C, &lbl_1_bss_658);
    lbl_1_bss_64C[0] = lbl_1_bss_658.r;
    lbl_1_bss_64C[1] = lbl_1_bss_658.g;
    lbl_1_bss_64C[2] = lbl_1_bss_658.b;
    Hu3DGLightStaticSet(lbl_1_bss_674, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_674);
}

void fn_1_2420(void)
{
}

void fn_1_2424(void)
{
    fn_1_2458(1);
    omCameraViewSet(&lbl_1_bss_630);
}

void fn_1_2454(void)
{
}

void fn_1_2458(s32 no)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF rot;
    float dist;

    pos = lbl_1_data_28[no].pos;
    target = lbl_1_data_28[no].target;
    dir.x = pos.x - target.x;
    dir.y = pos.y - target.y;
    dir.z = pos.z - target.z;
    rot.x = 180.0 * (atan2(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z)) / M_PI);
    rot.y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    rot.z = 0.0f;
    dist = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
    lbl_1_bss_630.center = target;
    lbl_1_bss_630.rot = rot;
    lbl_1_bss_630.zoom = dist;
}

void fn_1_27EC(void)
{
    s32 i;
    s32 j;
    float rotY;
    float dist;
    HuVecF pos;
    MGACTOR_PARAM param;

    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_538[0] = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 1) {
            lbl_1_bss_538[1] = i;
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = i;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = fn_1_3388;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        lbl_1_bss_540[i].charNo = GwPlayerConf[lbl_1_bss_538[i]].charNo;
        lbl_1_bss_540[i].padNo = GwPlayerConf[lbl_1_bss_538[i]].padNo;
        lbl_1_bss_4B0[i].unk0 = GwPlayerConf[lbl_1_bss_538[i]].comDif;
        lbl_1_bss_4B0[i].unk4 = GwPlayerConf[lbl_1_bss_538[i]].type;
        lbl_1_bss_4B0[i].unk8 = 0;
        lbl_1_bss_4B0[i].unkC = 0;
        lbl_1_bss_4B0[i].unk10 = -1;
        lbl_1_bss_4B0[i].unk14 = 0;
        lbl_1_bss_540[i].player = MgPlayerCreate(lbl_1_bss_538[i], &param, 2, 1, 0x23, NULL);
        MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_540[i].player->actor->pos.x = (i == 0) ? -120.0f : 120.0f;
        lbl_1_bss_540[i].player->actor->pos.z = 300.0f;
        if (lbl_1_bss_540[i].charNo == 11) {
            rotY = (i == 0) ? 45.0f : -45.0f;
            lbl_1_bss_540[i].player->actor->rotY = rotY;
        } else {
            lbl_1_bss_540[i].player->actor->rotY = 0.0f;
        }
        lbl_1_bss_540[i].mdlId = lbl_1_bss_540[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_540[i].mdlId, 1);
        Hu3DModelShadowSet(lbl_1_bss_540[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_540[i].mdlId, 1);
        CharEffectLayerSet(5);
        for (j = 0; j < 8; j++) {
            lbl_1_bss_540[i].mot[j] = CharMotionCreate(lbl_1_bss_540[i].charNo, lbl_1_data_88[j]);
        }
        CharMotionSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[0]);
        CharMotionDataClose(lbl_1_bss_540[i].charNo);
        Hu3DMotionAttrSet(lbl_1_bss_540[i].mot[2], 1);
        lbl_1_bss_540[i].player->omObj->mtnId[0] = lbl_1_bss_540[i].mot[3];
        lbl_1_bss_540[i].unk18 = 0;
        lbl_1_bss_540[i].unk1C = 0;
        lbl_1_bss_540[i].unk20 = 0;
        lbl_1_bss_540[i].unk64 = 0;
        lbl_1_bss_540[i].result = 0;
        lbl_1_bss_540[i].unk6C = 0;
        lbl_1_bss_540[i].espTime = 0;
        MgPlayerVibrateCreate(lbl_1_bss_540[i].player);
        for (j = 0; j < 2; j++) {
            lbl_1_bss_540[i].mdlIdSub[j] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x1D), HU_MEMNUM_OVL, HEAP_MODEL));
            if (j == 0) {
                pos = lbl_1_bss_540[i].player->actor->pos;
                dist = 75.0f;
                if (lbl_1_bss_540[i].charNo == 11) {
                    pos.x -= dist * sin(M_PI * -rotY / 180.0);
                    pos.z += dist * cos(M_PI * -rotY / 180.0);
                } else {
                    pos.z += dist;
                }
                Hu3DModelPosSetV(lbl_1_bss_540[i].mdlIdSub[j], &pos);
            }
            Hu3DModelCameraSet(lbl_1_bss_540[i].mdlIdSub[j], 1);
            Hu3DModelLayerSet(lbl_1_bss_540[i].mdlIdSub[j], 4);
            if (j != 0) {
                Hu3DModelAttrSet(lbl_1_bss_540[i].mdlIdSub[j], HU3D_ATTR_DISPOFF);
            }
        }
        if (lbl_1_bss_540[i].charNo == 3) {
            lbl_1_bss_540[i].mdlId4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x1F), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_540[i].mdlId4, 1);
            Hu3DModelLayerSet(lbl_1_bss_540[i].mdlId4, 4);
            Hu3DModelAttrSet(lbl_1_bss_540[i].mdlId4, HU3D_ATTR_DISPOFF);
        }
        lbl_1_bss_540[i].espId = espEntry(DATA_MAKE_NUM(0x8A, 0x20), 0, 0);
        espDrawNoSet(lbl_1_bss_540[i].espId, 0);
        espDispOff(lbl_1_bss_540[i].espId);
        espTPLvlSet(lbl_1_bss_540[i].espId, 0.0f);
        espAttrSet(lbl_1_bss_540[i].espId, 3);
    }
}

void fn_1_3124(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4B0[i].unk4) {
            fn_1_6474(i);
        }
        if (lbl_1_bss_540[i].unk1C) {
            MgPlayerAttrSet(lbl_1_bss_540[i].player, MGPLAYER_ATTR_COMSTK);
        }
        !lbl_1_bss_540[i].unk1C;
    }
}

void fn_1_31D4(void)
{
    s32 i;
    s32 end;
    s32 num[2];

    end = num[0] = num[1] = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_540[i].result == 0) {
            num[0]++;
        }
        if (lbl_1_bss_540[i].result == -1) {
            num[1]++;
        }
    }
    if (num[0] == 2 || num[1] == 2) {
        end = 1;
    }
    for (i = 0; i < 2; i++) {
        if ((end || lbl_1_bss_540[i].result == -1) && lbl_1_bss_540[i].unk18 == 0 && (lbl_1_bss_540[i].player->actor->colGroundAttr & 0x407F)
            && lbl_1_bss_540[i].player->motNo == 0) {
            CharMotionShiftSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[4], 0.0f, 8.0f, 0);
            lbl_1_bss_540[i].unk18 = 4;
        }
    }
}

int fn_1_3388(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (!lbl_1_bss_10 && !b->type) {
        lbl_1_bss_10 = 1;
    }
    return 0;
}

static inline void M760VecSet(HuVecF *dst, HuVecF src)
{
    *dst = src;
}



void fn_1_33C0(void)
{
    s32 i;
    s32 j;
    s32 motNo;
    MGACTOR_PARAM param;

    lbl_1_bss_100 = 3;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_118[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x11), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_118[i].mdlId, 1);
        Hu3DModelShadowSet(lbl_1_bss_118[i].mdlId);
        for (j = 0; j < 11; j++) {
            lbl_1_bss_118[i].mot[j] = Hu3DJointMotion(lbl_1_bss_118[i].mdlId, HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x12) + j, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        if (i < 3) {
            motNo = (i == 0) ? 8 : ((i == 1) ? 9 : 7);
            Hu3DMotionSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[motNo]);
            lbl_1_bss_118[i].mode = motNo;
            Hu3DModelShadowDispOn(lbl_1_bss_118[i].mdlId);
            if (i == 0) {
                Hu3DModelPosGet(lbl_1_bss_114, &lbl_1_bss_118[i].pos);
                lbl_1_bss_118[i].pos.x -= 90.0f;
                lbl_1_bss_118[i].pos.y -= 30.0f;
                lbl_1_bss_118[i].rotY = 90.0f;
            } else if (i == 1) {
                Hu3DModelPosGet(lbl_1_bss_114, &lbl_1_bss_118[i].pos);
                lbl_1_bss_118[i].pos.x += 90.0f;
                lbl_1_bss_118[i].pos.y -= 30.0f;
                lbl_1_bss_118[i].rotY = -90.0f;
            } else if (i == 2) {
                HuVecF *src;
                HuVecF pos = { -140.0f, 330.0f, -570.0f };
                src = &pos;
                lbl_1_bss_118[i].pos = *src;
                lbl_1_bss_118[i].rotY = 0.0f;
            }
            lbl_1_bss_118[i].unk1C = -1;
        } else {
            Hu3DMotionSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[7]);
            lbl_1_bss_118[i].mode = 7;
            Hu3DModelShadowDispOff(lbl_1_bss_118[i].mdlId);
            lbl_1_bss_118[i].pos = lbl_1_bss_AC[i - 3];
            lbl_1_bss_118[i].rotY = 0.0f;
            lbl_1_bss_118[i].unk1C = 0;
        }
        Hu3DModelAttrSet(lbl_1_bss_118[i].mdlId, HU3D_MOTATTR_LOOP);
        param.height = 100.0f;
        param.radius = 50.0f;
        param.param = i;
        param.type = 5;
        param.attr = 0;
        param.narrowHook = fn_1_59F0;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        lbl_1_bss_118[i].actor = MgActorCreate(&param, lbl_1_bss_118[i].mdlId);
        lbl_1_bss_118[i].actor->gravity = 150.0f;
        MgActorColAttrSet(lbl_1_bss_118[i].actor, 0x40);
        MgActorPosSetRaw(lbl_1_bss_118[i].actor, &lbl_1_bss_118[i].pos);
        MgActorRotYSet(lbl_1_bss_118[i].actor, lbl_1_bss_118[i].rotY);
        lbl_1_bss_118[i].time = 0;
        lbl_1_bss_118[i].unk58 = 0;
        lbl_1_bss_14[i] = 0;
    }
}

void fn_1_3984(void)
{
    fn_1_5060(0);
    fn_1_3A9C();
    if (++lbl_1_bss_118[lbl_1_bss_100].time == 600 && lbl_1_bss_100 < 10) {
        Hu3DModelShadowDispOn(lbl_1_bss_118[lbl_1_bss_100].mdlId);
        lbl_1_bss_100++;
    }
    if (lbl_1_bss_118[lbl_1_bss_100].time == 510 && lbl_1_bss_100 < 10) {
        Hu3DModelAttrReset(lbl_1_bss_106[lbl_1_bss_100 - 3], HU3D_MOTATTR_PAUSE);
    }
}

void fn_1_3A9C(void)
{
    s32 i;
    MGACTOR *actor;
    s32 type;
    s32 speed;
    float x;
    float velY;
    float chase;
    BOOL ret;

    for (i = 0; i < lbl_1_bss_100; i++) {
        actor = lbl_1_bss_118[i].actor;
        if (lbl_1_bss_118[i].unk1C == 0) {
            type = (actor->colGroundAttr & 0x4) ? 2
                : (actor->colGroundAttr & 0x100) ? 1
                : (actor->colGroundAttr & 0x200) ? -1
                : (actor->colGroundAttr & 0x400) ? 3
                : (actor->colGroundAttr & 0x800) ? 4
                : (actor->colGroundAttr & 0x1000) ? 5
                : (actor->colGroundAttr & 0x2000) ? 6
                : (actor->colGroundAttr & 0x40) ? -1
                : (actor->colGroundAttr & 0x80) ? 0
                : 0;
            if ((type == 3 || type == 4 || type == 5 || type == 6) && !(actor->colGroundAttr & 1) && !(actor->colGroundAttr & 2)) {
                type = 0;
            }
            if (type != 0 && lbl_1_bss_118[i].mode == 2) {
                speed = (type == -1) ? 80 : (type == 3) ? 250 : (type == 4) ? 340 : (type == 5) ? 330 : 300;
                if (type == 6 && (actor->colGroundAttr & 1)) {
                    speed = lbl_1_bss_540[lbl_1_bss_118[i].playerNo].player->actor->pos.y;
                }
                if (actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f * speed) / actor->gravity);
                    velY = actor->gravity + actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(actor, velY);
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[5], 0.0f, 8.0f, 0);
                lbl_1_bss_118[i].mode = 5;
                lbl_1_bss_118[i].unk1C = type;
            }
        }
        if (lbl_1_bss_118[i].unk1C != 2 && lbl_1_bss_118[i].unk1C != -2) {
            lbl_1_bss_118[i].target = lbl_1_bss_540[lbl_1_bss_118[i].playerNo].player->actor->pos;
        } else if (lbl_1_bss_118[i].unk1C == 2) {
            Hu3DModelPosGet(lbl_1_bss_118[i].mdlId, &lbl_1_bss_118[i].target);
            if (lbl_1_bss_118[i].target.z < -700.0f) {
                lbl_1_bss_118[i].target.z = 0.0f;
            } else {
                lbl_1_bss_118[i].target.x = 0.0f;
            }
            lbl_1_bss_118[i].unk1C = -2;
        }
        chase = (lbl_1_bss_118[i].unk1C == -2) ? 10.0f : ((lbl_1_bss_118[i].unk1C == -1) ? 4 : 6);
        ret = MgActorVecChaseAlways(actor, &lbl_1_bss_118[i].target, chase, lbl_1_bss_118[i].chaseRot);
        if (lbl_1_bss_118[i].unk1C == 0) {
            if (ret) {
                if (lbl_1_bss_118[i].mode != 0) {
                    Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_118[i].mode = 0;
                }
            } else if (lbl_1_bss_118[i].mode != 2) {
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_118[i].mode = 2;
            }
        } else if (Hu3DMotionEndCheck(lbl_1_bss_118[i].mdlId) && (actor->colGroundAttr & 0x407F)) {
            lbl_1_bss_118[i].unk1C = 0;
            lbl_1_bss_118[i].unk58 = 0;
        }
    }
}

void fn_1_432C(void)
{
    s32 i;
    MGACTOR *actor;
    float x;
    float velY;
    BOOL ret;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_118[i].time == 0) {
            actor = lbl_1_bss_118[i].actor;
            if (lbl_1_bss_118[i].unk1C == -1) {
                if (actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f * 300.0f) / actor->gravity);
                    velY = actor->gravity + actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(actor, velY);
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[5], 0.0f, 8.0f, 0);
                lbl_1_bss_118[i].mode = 5;
                lbl_1_bss_118[i].unk1C = 1;
            }
            lbl_1_bss_118[i].target.x = -265.0f + i * 265;
            lbl_1_bss_118[i].target.y = 0.0f;
            lbl_1_bss_118[i].target.z = -300.0f;
            ret = MgActorVecChaseAlways(actor, &lbl_1_bss_118[i].target, 10.0f, 5.0f);
            if (lbl_1_bss_118[i].unk1C == 0) {
                if (lbl_1_bss_118[i].mode != 7) {
                    Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[7], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_118[i].mode = 7;
                    lbl_1_bss_118[i].rotY = 0.0f;
                    MgActorRotYSet(actor, lbl_1_bss_118[i].rotY);
                }
            } else if (Hu3DMotionEndCheck(lbl_1_bss_118[i].mdlId) && (actor->colGroundAttr & 0x407F)) {
                lbl_1_bss_118[i].unk1C = 0;
            }
        } else {
            lbl_1_bss_118[i].time--;
        }
    }
}

void fn_1_47C4(void)
{
    s32 i;
    MGACTOR *actor;
    s32 j;
    s32 rand;
    s32 end;
    float x;
    float velY;
    BOOL ret;
    s32 num[2];

    if (!lbl_1_bss_40) {
        fn_1_5060(1);
        end = num[0] = num[1] = 0;
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_540[i].result == 0) {
                num[0]++;
            }
            if (lbl_1_bss_540[i].result == -1) {
                num[1]++;
            }
        }
        if (num[0] == 2 || num[1] == 2) {
            end = 1;
        }
        if (!end) {
            for (i = 0; i < lbl_1_bss_100; i++) {
                for (j = 0; j < 2; j++) {
                    if (lbl_1_bss_540[j].result == -1) {
                        lbl_1_bss_118[i].playerNo = j;
                    }
                }
            }
        } else {
            num[0] = num[1] = 0;
            for (i = 0; i < lbl_1_bss_100; i++) {
                for (j = 0; j < 2; j++) {
                    if (j == lbl_1_bss_118[i].playerNo) {
                        num[j]++;
                    }
                }
            }
            if (num[0] >= lbl_1_bss_100 / 2) {
                for (i = 0; i < lbl_1_bss_100; i++) {
                    if (lbl_1_bss_118[i].playerNo == 0 && lbl_1_bss_118[i].unk54 >= lbl_1_bss_100 / 2) {
                        lbl_1_bss_118[i].playerNo = 1;
                    }
                }
            } else {
                for (i = 0; i < lbl_1_bss_100; i++) {
                    if (lbl_1_bss_118[i].playerNo == 1 && lbl_1_bss_118[i].unk54 >= lbl_1_bss_100 / 2) {
                        lbl_1_bss_118[i].playerNo = 0;
                    }
                }
            }
        }
        lbl_1_bss_40 = 1;
    }
    for (i = 0; i < lbl_1_bss_100; i++) {
        if (lbl_1_bss_14[i] == 1) {
            rand = frandmod(3);
            if (rand == 0) {
                if (lbl_1_bss_118[i].mode != 7) {
                    Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[7], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_118[i].mode = 7;
                }
            } else if (rand == 1) {
                if (lbl_1_bss_118[i].mode != 4) {
                    Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[4], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_118[i].mode = 4;
                }
            } else if (rand == 2) {
                if (lbl_1_bss_118[i].mode != 6) {
                    Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[6], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_118[i].mode = 6;
                }
            }
            lbl_1_bss_14[i] = -1;
        } else if (lbl_1_bss_14[i] != -1) {
            actor = lbl_1_bss_118[i].actor;
            lbl_1_bss_118[i].target = lbl_1_bss_540[lbl_1_bss_118[i].playerNo].player->actor->pos;
            ret = MgActorVecChaseAlways(actor, &lbl_1_bss_118[i].target, 10.0f, lbl_1_bss_118[i].chaseRot);
            if (lbl_1_bss_118[i].unk1C == 0) {
                if (actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f * 300.0f) / actor->gravity);
                    velY = actor->gravity + actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(actor, velY);
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[5], 0.0f, 8.0f, 0);
                lbl_1_bss_118[i].mode = 5;
                lbl_1_bss_118[i].unk1C = 1;
            } else if (Hu3DMotionEndCheck(lbl_1_bss_118[i].mdlId) && (actor->colGroundAttr & 0x407F)) {
                lbl_1_bss_118[i].unk1C = 0;
                lbl_1_bss_118[i].unk58 = 0;
            }
        }
    }
}

void fn_1_5060(s32 arg0)
{
    s32 i;
    s32 j;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF dir;
    float dist[10][2];

    for (i = 0; i < lbl_1_bss_100; i++) {
        Hu3DModelPosGet(lbl_1_bss_118[i].mdlId, &pos);
        pos.y = 0.0f;
        lbl_1_bss_118[i].playerNo = 0;
        for (j = 0; j < 2; j++) {
            playerPos = lbl_1_bss_540[j].player->actor->pos;
            playerPos.y = 0.0f;
            VECSubtract(&playerPos, &pos, &dir);
            dist[i][j] = VECMag(&dir);
            if (j > 0 && dist[i][lbl_1_bss_118[i].playerNo] > dist[i][j]) {
                lbl_1_bss_118[i].playerNo = j;
            }
        }
    }
    for (i = 0; i < lbl_1_bss_100; i++) {
        lbl_1_bss_118[i].unk54 = 0;
        for (j = 0; j < lbl_1_bss_100; j++) {
            if (i != j && lbl_1_bss_118[i].playerNo == lbl_1_bss_118[j].playerNo
                && dist[i][lbl_1_bss_118[i].playerNo] > dist[j][lbl_1_bss_118[j].playerNo]) {
                lbl_1_bss_118[i].unk54++;
            }
        }
        if (!arg0) {
            lbl_1_bss_118[i].chaseRot = 90.0f + lbl_1_bss_118[i].unk54;
        } else {
            lbl_1_bss_118[i].chaseRot = 200.0f;
        }
    }
}

void fn_1_5364(void)
{
    s32 i;
    s32 rand;

    for (i = 0; i < 10; i++) {
        MgActorColAttrSet(lbl_1_bss_118[i].actor, 4);
        rand = frandmod(3);
        if (rand == 0) {
            if (lbl_1_bss_118[i].mode != 7) {
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[7], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_118[i].mode = 7;
            }
        } else if (rand == 1) {
            if (lbl_1_bss_118[i].mode != 4) {
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[4], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_118[i].mode = 4;
            }
        } else if (rand == 2) {
            if (lbl_1_bss_118[i].mode != 6) {
                Hu3DMotionShiftSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[6], frandmod(20), 10.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_118[i].mode = 6;
            }
        }
    }
}

void fn_1_55C0(s32 arg0)
{
    s32 i;
    HuVecF *src;
    s16 motNo;
    HuVecF pos;

    for (i = 0; i < lbl_1_bss_100; i++) {
        if (arg0 == 0) {
            HuVecF start = { 480.0f, 0.0f, 300.0f };
            src = &start;
            lbl_1_bss_118[i].pos = *src;
            lbl_1_bss_118[i].pos.x += 200.0f * i;
            Hu3DModelPosSetV(lbl_1_bss_118[i].mdlId, &lbl_1_bss_118[i].pos);
            Hu3DModelRotSet(lbl_1_bss_118[i].mdlId, 0.0f, -90.0f, 0.0f);
            motNo = (i == 1) ? 10 : 1;
            Hu3DMotionSet(lbl_1_bss_118[i].mdlId, lbl_1_bss_118[i].mot[motNo]);
            Hu3DModelAttrSet(lbl_1_bss_118[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_118[i].mdlId, 1.32f);
        } else {
            lbl_1_bss_118[i].pos.x -= 2.5f;
            Hu3DModelPosSetV(lbl_1_bss_118[i].mdlId, &lbl_1_bss_118[i].pos);
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_540[i].result == -1) {
            Hu3DModelPosGet(lbl_1_bss_118[1].mdlId, &pos);
            pos.y += 70.0f;
            if (lbl_1_bss_540[i].charNo == 3) {
                pos.x += 30.0f;
            } else if (lbl_1_bss_540[i].charNo == 4) {
                pos.y += 10.0f;
            } else if (lbl_1_bss_540[i].charNo == 7 || lbl_1_bss_540[i].charNo == 9) {
                pos.y += 2.0f;
                pos.z += 10.0f;
            }
            Hu3DModelPosSetV(lbl_1_bss_540[i].mdlId, &pos);
            if (arg0 == 0) {
                CharMotionSet(lbl_1_bss_540[i].charNo, lbl_1_bss_540[i].mot[7]);
                lbl_1_bss_540[i].rotY = 90.0f;
            }
            Hu3DModelRotSet(lbl_1_bss_540[i].mdlId, 0.0f, lbl_1_bss_540[i].rotY, 0.0f);
        }
    }
}

int fn_1_59F0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (lbl_1_bss_678 && MgTimerDoneCheck(lbl_1_bss_678)) {
        return 1;
    }
    if (!lbl_1_bss_3C || lbl_1_bss_3C == lbl_1_bss_4C) {
        if (b->type == 0) {
            if (lbl_1_bss_540[b->paramB].result == 0) {
                if (lbl_1_bss_540[b->paramB].result != -1) {
                    omVibrate(lbl_1_bss_538[b->paramB], 20, 20, 0);
                }
                lbl_1_bss_540[b->paramB].result = -1;
                lbl_1_bss_3C = lbl_1_bss_4C;
                lbl_1_bss_14[a->paramB] = 1;
                lbl_1_bss_8 = fn_1_7A34(0x376, lbl_1_bss_540[b->paramB].mdlId, 1, -1);
                fn_1_7BCC(-1, lbl_1_bss_540[b->paramB].mdlId, 1, lbl_1_bss_8);
            }
        } else if (b->type == 5) {
            lbl_1_bss_118[a->paramB].unk58 = 1;
        }
    }
    return 1;
}

void fn_1_5BE8(void)
{
    s32 num;
    HU3D_MODELID mdlId[16];
    COL_ATTRPARAM param;

    num = 0;
    num += fn_1_5C7C(&mdlId[num]);
    MgActorColMapInit(mdlId, num, num + 12);
    MgActorColMapAttrParamGet(&param, 0x40);
    param.yDeviate = 0.0f;
    MgActorColMapAttrParamSet(&param, 0x40);
}

void fn_1_5C5C(void)
{
    fn_1_646C();
}

s32 fn_1_5C7C(s16 *mdlIdP)
{
    s32 i;
    s16 mdlId;
    s32 num;
    s32 j;
    s32 n;
    s32 rand;
    s32 order[7];

    num = 0;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x00), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelShadowMapSet(mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x01), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 4);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x02), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 4);
    for (i = 0; i < 4; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x03) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < 3; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x08) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        *mdlIdP = mdlId;
        mdlIdP++;
        num++;
    }
    {
        s32 tbl[7] = { 0, 1, 2, 3, 4, 5, 6 };
        i = 0;
        n = 7;
        do {
            rand = frandmod(n);
            order[i] = tbl[rand];
            for (j = rand; j < 6; j++) {
                tbl[j] = tbl[j + 1];
            }
            i++;
            n--;
        } while (n != 0);
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_AC[i] = lbl_1_data_E4[order[i]];
        lbl_1_bss_58[i] = lbl_1_data_138[order[i]];
    }
    for (i = 0; i < 7; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x0B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSetV(mdlId, &lbl_1_bss_AC[i]);
        Hu3DModelScaleSet(mdlId, 0.5f, 1.0f, 0.5f);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        *mdlIdP = mdlId;
        mdlIdP++;
        num++;
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_106[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x07), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_106[i], 1);
        Hu3DModelPosSetV(lbl_1_bss_106[i], &lbl_1_bss_58[i]);
        Hu3DModelLayerSet(lbl_1_bss_106[i], 4);
        Hu3DModelAttrSet(lbl_1_bss_106[i], HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < 3; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x0C) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(mdlId, 180.0f, 0.0f, -580.0f);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        if (i == 0) {
            Hu3DModelShadowMapSet(mdlId);
            lbl_1_bss_104 = mdlId;
        } else if (i == 2) {
            Hu3DModelTPLvlSet(mdlId, 0.0f);
            *mdlIdP = mdlId;
            mdlIdP++;
            num++;
        }
    }
    for (i = 0; i < 3; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum((i < 2) ? DATA_MAKE_NUM(0x8A, 0x0F) : DATA_MAKE_NUM(0x8A, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
        if (i == 0) {
            Hu3DModelPosSet(mdlId, -175.0f, 0.0f, 560.0f);
            Hu3DModelRotSet(mdlId, 0.0f, -15.0f, 0.0f);
        } else if (i == 1) {
            Hu3DModelPosSet(mdlId, -400.0f, 0.0f, 560.0f);
            Hu3DModelRotSet(mdlId, 0.0f, -30.0f, 0.0f);
        } else {
            Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        }
        Hu3DModelCameraSet(mdlId, 1);
        if (i < 2) {
            Hu3DModelShadowMapSet(mdlId);
        } else {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            *mdlIdP = mdlId;
            mdlIdP++;
            num++;
        }
    }
    lbl_1_bss_114 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x8A, 0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_114, 1);
    Hu3DModelPosSet(lbl_1_bss_114, -340.0f, 360.0f, -570.0f);
    Hu3DModelLayerSet(lbl_1_bss_114, 4);
    Hu3DModelShadowSet(lbl_1_bss_114);
    return num;
}

void fn_1_646C(void)
{
}

void fn_1_6470(void)
{
}

void fn_1_6474(s32 no)
{
    MGPLAYER *player = lbl_1_bss_540[no].player;
    s32 i;
    s32 j;
    s32 jump;
    s32 nearest;
    s32 route;
    s32 num;
    s32 rand;
    s32 stkY;
    float diff;
    float maxDiff;
    HuVecF b;
    HuVecF a;
    HuVecF dir;
    HuVecF playerPos;
    float enemyDist[10];
    float enemyAngle[10];
    float angle[10];
    s32 cand[10];
    s32 count[10];
    HuVecF posTbl[15] = {
        { 0.0f, 0.0f, 500.0f },
        { -600.0f, 0.0f, 500.0f },
        { 600.0f, 0.0f, 500.0f },
        { -600.0f, 0.0f, 80.0f },
        { 500.0f, 0.0f, 80.0f },
        { -500.0f, 1.0f, -500.0f },
        { 500.0f, 1.0f, -500.0f },
        { -110.0f, 1.0f, -500.0f },
        { 185.0f, 1.0f, -500.0f },
        { -200.0f, 0.0f, 90.0f },
        { 160.0f, 1.0f, 80.0f },
        { -110.0f, 1.0f, -130.0f },
        { 200.0f, 0.0f, -130.0f },
        { -600.0f, 1.0f, -130.0f },
        { 500.0f, 1.0f, -130.0f },
    };
    M760_ROUTE routeTbl[16] = {
        { { 1, 2, 3, 4, 9, 10, -1, -1, -1, -1 }, 6 },
        { { 0, 3, 9, -1, -1, -1, -1, -1, -1, -1 }, 3 },
        { { 0, 4, 10, -1, -1, -1, -1, -1, -1, -1 }, 3 },
        { { 0, 1, 9, 13, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 0, 2, 10, 14, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 7, 9, 13, -1, -1, -1, -1, -1, -1, -1 }, 3 },
        { { 8, 12, 14, -1, -1, -1, -1, -1, -1, -1 }, 3 },
        { { 5, 8, 11, 12, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 6, 7, 11, 12, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 0, 1, 3, 10, 11, -1, -1, -1, -1, -1 }, 5 },
        { { 0, 2, 4, 9, 11, 12, -1, -1, -1, -1 }, 6 },
        { { 7, 9, 10, 12, 13, -1, -1, -1, -1, -1 }, 5 },
        { { 8, 10, 11, 14, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 3, 5, 9, 11, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 4, 6, 10, 12, -1, -1, -1, -1, -1, -1 }, 4 },
        { { 0, 1, 2, 3, 4, 9, 10, -1, -1, -1 }, 7 },
    };

    fn_1_7A20(&lbl_1_bss_4B0[no], 0, 0, 0, 0);
    playerPos = player->actor->pos;
    jump = 0;
    for (i = 0; i < lbl_1_bss_100; i++) {
        a = playerPos;
        Hu3DModelPosGet(lbl_1_bss_118[i].mdlId, &b);
        a.y = b.y = 0.0f;
        VECSubtract(&b, &a, &dir);
        enemyAngle[i] = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        if (enemyAngle[i] < 0.0f) {
            enemyAngle[i] += 360.0f;
        }
        enemyDist[i] = VECMag(&dir);
        if (i == 0) {
            nearest = 0;
        } else if (enemyDist[i] < enemyDist[nearest]) {
            nearest = i;
        }
    }
    if (lbl_1_bss_4B0[no].unk8 == 0) {
        if (lbl_1_bss_4B0[no].unk0 != 0 && enemyDist[nearest] > 460.0f) {
            return;
        }
        for (j = 0; j < 10; j++) {
            count[j] = 0;
        }
        route = (lbl_1_bss_4B0[no].unk10 == -1) ? 15 : lbl_1_bss_4B0[no].unk10;
        for (i = 0; i < lbl_1_bss_100; i++) {
            for (j = 0; j < routeTbl[route].num; j++) {
                a = playerPos;
                b = posTbl[routeTbl[route].idx[j]];
                a.y = b.y = 0.0f;
                VECSubtract(&b, &a, &dir);
                angle[j] = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                if (angle[j] < 0.0f) {
                    angle[j] += 360.0f;
                }
                if (angle[j] > enemyAngle[i]) {
                    diff = angle[j] - enemyAngle[i];
                } else {
                    diff = enemyAngle[i] - angle[j];
                }
                if (diff > 180.0f) {
                    diff -= 360.0f;
                }
                if (fabs(diff) < 45.0) {
                    count[j]++;
                }
            }
        }
        num = 0;
        for (j = 0; j < routeTbl[route].num; j++) {
            if (lbl_1_bss_4B0[no].unk0 == 3 || (lbl_1_bss_4B0[no].unk0 == 2 && lbl_1_bss_100 < 6)
                || (lbl_1_bss_4B0[no].unk0 == 1 && lbl_1_bss_100 < 5) || (lbl_1_bss_4B0[no].unk0 == 0 && lbl_1_bss_100 < 4)) {
                if (count[j] == 0) {
                    cand[num] = j;
                    num++;
                }
            } else {
                cand[num] = j;
                num++;
            }
        }
        if (num == 0) {
            for (i = 0; i < lbl_1_bss_100; i++) {
                if (i == nearest) {
                    for (j = 0; j < routeTbl[route].num; j++) {
                        if (angle[j] > enemyAngle[i]) {
                            diff = angle[j] - enemyAngle[i];
                        } else {
                            diff = enemyAngle[i] - angle[j];
                        }
                        if (diff > 180.0f) {
                            diff -= 360.0f;
                        }
                        if (j == 0) {
                            cand[0] = 0;
                            num = 1;
                            maxDiff = fabsf(diff);
                        } else if (diff > maxDiff) {
                            cand[0] = 1;
                            maxDiff = diff;
                        }
                    }
                    break;
                } else if (lbl_1_bss_4B0[no].unk0 == 3 || lbl_1_bss_4B0[no].unk0 == 2) {
                    jump = -1;
                } else if (lbl_1_bss_4B0[no].unk0 == 1) {
                    jump = frandmod(2) * -1;
                }
            }
        }
        rand = frandmod(num);
        lbl_1_bss_4B0[no].unk10 = routeTbl[route].idx[cand[rand]];
        if (lbl_1_bss_4B0[no].unk10 == -1) {
            if (no == 0 && lbl_1_bss_4B0[no].unk10 == 2) {
                lbl_1_bss_4B0[no].unk10 = 1;
            }
            if (no == 1 && lbl_1_bss_4B0[no].unk10 == 1) {
                lbl_1_bss_4B0[no].unk10 = 2;
            }
        } else {
            if (route == 8 && (lbl_1_bss_4B0[no].unk10 == 6 || lbl_1_bss_4B0[no].unk10 == 7)) {
                jump = 1;
            }
            if ((route == 7 || route == 10) && lbl_1_bss_4B0[no].unk10 == 11) {
                jump = 1;
            }
            if (route == 11 && (lbl_1_bss_4B0[no].unk10 == 7 || lbl_1_bss_4B0[no].unk10 == 10)) {
                jump = 1;
            }
            if ((route == 4 || route == 14) && lbl_1_bss_4B0[no].unk10 == 10) {
                jump = 1;
            }
        }
        lbl_1_bss_4B0[no].unk8 = 1;
    } else {
        if ((lbl_1_bss_4B0[no].unk0 == 3 || lbl_1_bss_4B0[no].unk0 == 2) && enemyDist[nearest] < 100.0f) {
            jump = 1;
        }
        if (lbl_1_bss_10 == 1 && frandmod(2) && (player->actor->colGroundAttr & 0x407F)) {
            jump = 1;
            lbl_1_bss_10 = 2;
        }
    }
    a = playerPos;
    b = posTbl[lbl_1_bss_4B0[no].unk10];
    a.y = b.y = 0.0f;
    VECSubtract(&b, &a, &dir);
    if (VECMag(&dir) < 10.0f) {
        if (jump == -1) {
            lbl_1_bss_4B0[no].unk8 = 0;
        }
        if (player->actor->colGroundAttr & 0x407F) {
            lbl_1_bss_4B0[no].unk8 = 0;
        }
        return;
    }
    lbl_1_bss_4B0[no].angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    if ((player->actor->colGroundAttr & 0x100) && (player->actor->colGroundAttr & 1)) {
        jump = 1;
    }
    if (player->actor->colGroundAttr & 0x200) {
        jump = 2;
    }
    if (player->actor->colGroundAttr & 0x400) {
        jump = 3;
    }
    if (player->actor->colGroundAttr & 0x800) {
        jump = 4;
    }
    if (player->actor->colGroundAttr & 0x1000) {
        jump = 5;
    }
    if (player->actor->colGroundAttr & 0x407F) {
        if (jump != 0) {
            if (jump == 2) {
                float x;
                float velY;

                if (player->actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f * 80.0f) / player->actor->gravity);
                    velY = player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(player->actor, velY);
            } else if (jump == 3) {
                if (lbl_1_bss_4B0[no].unk10 == 10) {
                    float x;
                        float velY;

                    if (player->actor->gravity) {
                        x = 1.0f + 8.0f * ((100.0f * 120.0f) / player->actor->gravity);
                        velY = player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                    } else {
                        velY = 0.0f;
                    }
                    MgActorVelYSet(player->actor, velY);
                } else if (lbl_1_bss_4B0[no].unk10 == 11) {
                    float x;
                        float velY;

                    if (player->actor->gravity) {
                        x = 1.0f + 8.0f * ((100.0f * 220.0f) / player->actor->gravity);
                        velY = player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                    } else {
                        velY = 0.0f;
                    }
                    MgActorVelYSet(player->actor, velY);
                }
            } else if (lbl_1_bss_4B0[no].unk0 == 0 || lbl_1_bss_4B0[no].unk0 == 1) {
                float x;
                float velY;

                if (player->actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f + 100.0f * frandmod(200)) / player->actor->gravity);
                    velY = player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(player->actor, velY);
            } else {
                float x;
                float velY;

                if (player->actor->gravity) {
                    x = 1.0f + 8.0f * ((100.0f * 250.0f) / player->actor->gravity);
                    velY = player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(x)) / 2.0f);
                } else {
                    velY = 0.0f;
                }
                MgActorVelYSet(player->actor, velY);
            }
        }
        if (jump == 0 && lbl_1_bss_10 == 2) {
            lbl_1_bss_10 = 0;
        }
    }
    stkY = 56.0 * -cos(M_PI * lbl_1_bss_4B0[no].angle / 180.0);
    fn_1_7A20(&lbl_1_bss_4B0[no], 56.0 * sin(M_PI * lbl_1_bss_4B0[no].angle / 180.0), stkY, 0, 0);
    MgPlayerPadSet(player, lbl_1_bss_4B0[no].stkX, lbl_1_bss_4B0[no].stkY, lbl_1_bss_4B0[no].btnDown, lbl_1_bss_4B0[no].btn);
}

void fn_1_7A20(M760_UNK4B0 *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}

s32 fn_1_7A34(s32 seNo, s16 mdlId, s16 camNo, s32 seId)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float x;
    s32 id;
    s32 panMin = 48;
    s16 pan;
    s32 panMax = 80;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    if (seNo == -1) {
        id = seId;
    } else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXPanning(id, pan);
    return id;
}

s32 fn_1_7BCC(s32 seNo, s16 mdlId, s16 camNo, s32 seId)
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
    } else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXVolSet(id, vol);
    return id;
}

void fn_1_7D64(void)
{
    HuPrcVSleep();
}
