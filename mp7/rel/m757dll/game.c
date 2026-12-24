/* math.h is kept out: its sqrtf static doubles are not in game.c's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/m757dll.h"
#include "humath.h"

static const GXColor lbl_1_rodata_60 = { 255, 255, 255, 0 };
static const HuVecF lbl_1_rodata_64 = { 0.8f, 0.8f, 0.8f };

typedef struct M757_CAMERA_s {
    HuVecF pos;
    HuVecF target;
} M757_CAMERA;

M757_CAMERA lbl_1_data_28[3] = {
    { { 0.0f, 1215.0f, 1583.0f }, { 0.0f, 86.0f, -59.0f } },
    { { 0.0f, 762.0f, 2264.0f }, { 0.0f, 109.0f, -58.0f } },
    { { 0.0f, 489.0f, 1295.0f }, { 0.0f, 109.0f, -58.0f } },
};

s32 lbl_1_data_70[6] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00028), MP7_DATANUM(0xB0001B), MP7_DATANUM(0xB00022), MP7_DATANUM(0xB00006), MP7_DATANUM(0xB00007) };

HuVecF lbl_1_data_88[9] = {
    { -300.0f, 0.0f, -300.0f },
    { 0.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
    { -300.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 300.0f },
    { 0.0f, 0.0f, 300.0f },
    { 300.0f, 0.0f, 300.0f },
};

void fn_1_3C0(void)
{
    fn_1_21C0();
    fn_1_2398();
    fn_1_3024();
    fn_1_2760();
    lbl_1_bss_20 = 0;
    lbl_1_bss_1C = 0;
    lbl_1_bss_14 = 4;
    lbl_1_bss_10 = 0;
    lbl_1_bss_18 = 0;
    lbl_1_bss_470 = NULL;
    lbl_1_bss_C = -1;
    lbl_1_bss_474 = HuPrcChildCreate(fn_1_5DF4, 100, 0x2000, 0, HuPrcCurrentGet());
}

s32 fn_1_488(void)
{
    s32 result = 0;

    if (lbl_1_bss_18 == 0) {
        lbl_1_bss_470 = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_470, 1800, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_470, 0);
    }
    fn_1_2FC8();
    fn_1_4C54();
    fn_1_5338();
    MgActorExec();
    lbl_1_bss_18++;
    if (lbl_1_bss_14 < 2) {
        result = 1;
    }
    if (lbl_1_bss_470) {
        if (MgTimerDoneCheck(lbl_1_bss_470)) {
            HuPrcVSleep();
            result = 1;
        }
        if (result) {
            MgTimerModeOffSet(lbl_1_bss_470);
            MgTimerRecordDispOff(lbl_1_bss_470);
        }
    }
    return result;
}

void fn_1_5AC(void)
{
    HuVecF otherPos;
    HuVecF myPos;
    HuVecF pos;
    HuVecF dir;
    s32 i;

    if (lbl_1_bss_1C == 0) {
        lbl_1_bss_8 = HuAudFXPlay(0x6A9);
    }
    lbl_1_bss_1C++;
    if (lbl_1_bss_20 == 0) {
        fn_1_4C54();
    }
    if (lbl_1_bss_1C > 90) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_10 == 0) {
                MgPlayerComStkOn(lbl_1_bss_204[i].player);
                pos = *(i == 0 ? &lbl_1_data_88[0] : (i == 1 ? &lbl_1_data_88[2] : (i == 2 ? &lbl_1_data_88[6] : &lbl_1_data_88[8])));
                pos.x += (i % 2) ? 300.0f : -300.0f;
                pos.y += 300.0f;
                if (MgActorVecChase(lbl_1_bss_204[i].player, &pos, 10.0f, 30.0f) && i == 3) {
                    lbl_1_bss_10++;
                }
            }
            else {
                MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
                if (lbl_1_bss_10 == 1) {
                    MgPlayerAttrReset(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
                    MgPlayerPadSet(lbl_1_bss_204[i].player, 0, 0, PAD_BUTTON_A, PAD_BUTTON_A);
                    if (i == 3 && !(lbl_1_bss_204[i].player->actor->colGroundAttr & 0x407F)) {
                        lbl_1_bss_10++;
                    }
                }
                else if (lbl_1_bss_10 == 2) {
                    if (!(lbl_1_bss_204[i].player->actor->colGroundAttr & 0x407F)) {
                        s32 stkX;
                        s32 stkY;
                        MgPlayerAttrReset(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
                        stkX = (i % 2) ? -40 : 40;
                        stkY = (i / 2) ? 3 : -3;
                        MgPlayerPadSet(lbl_1_bss_204[i].player, stkX, stkY, 0, PAD_BUTTON_A);
                    }
                    else {
                        myPos = lbl_1_bss_204[i].player->actor->pos;
                        otherPos = lbl_1_bss_204[3 - i].player->actor->pos;
                        PSVECSubtract(&otherPos, &myPos, &dir);
                        lbl_1_bss_204[i].player->actor->rotY = HuAtan(dir.x, dir.z);
                        if (i == 3) {
                            Hu3DModelPosSet(lbl_1_bss_41A, 0.0f, 0.0f, 0.0f);
                            lbl_1_bss_10 = -1;
                            Hu3DModelShadowMapReset(lbl_1_bss_41C);
                            HuAudFXPlay(0x6A8);
                        }
                    }
                }
            }
        }
    }
    if (lbl_1_bss_10 == -1) {
        lbl_1_bss_1C = 0;
        Hu3DMotionSpeedSet(lbl_1_bss_41E, 1.0f);
        Hu3DModelObjPosGet(lbl_1_bss_41E, "hook", &pos);
        for (i = 0; i < 9; i++) {
            Hu3DModelPosSet(lbl_1_bss_24[i].mdlId, lbl_1_data_88[i].x, pos.y, lbl_1_data_88[i].z);
            Hu3DModelPosSet(lbl_1_bss_24[i].mdlId2, lbl_1_data_88[i].x, pos.y, lbl_1_data_88[i].z);
        }
    }
    MgActorExec();
}

void fn_1_B78(void)
{
    HuVecF pos;
    s32 i;

    Hu3DModelObjPosGet(lbl_1_bss_41E, "hook", &pos);
    for (i = 0; i < 9; i++) {
        Hu3DModelPosSet(lbl_1_bss_24[i].mdlId, lbl_1_data_88[i].x, pos.y, lbl_1_data_88[i].z);
        Hu3DModelPosSet(lbl_1_bss_24[i].mdlId2, lbl_1_data_88[i].x, pos.y, lbl_1_data_88[i].z);
    }
    if (lbl_1_bss_1C == 0) {
        fn_1_23CC(0);
        omCameraViewMove(&lbl_1_bss_428, 100, 0);
        for (i = 0; i < 4; i++) {
            CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[1], 0.0f, 8.0f, 0);
        }
    }
    if (lbl_1_bss_1C == 90) {
        for (i = 0; i < 4; i++) {
            CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (++lbl_1_bss_1C >= 119) {
        for (i = 0; i < 4; i++) {
            MgPlayerAttrReset(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
        }
    }
    MgActorExec();
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(0x3B);
    }
}

void fn_1_DD4(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_144[i].type = 0;
    }
    fn_1_2FC8();
    fn_1_5BFC();
    MgActorExec();
    lbl_1_bss_20 = 0;
    lbl_1_bss_1C = 0;
    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 1000);
        lbl_1_bss_C = -1;
    }
}

static inline s32 fn_1_SePan(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
{
    HuVecF pos;
    HuVecF pos2d;
    s16 pan;
    s32 min;
    s32 result;
    s32 max;
    float scale;
    float x;

    min = 48;
    max = 80;
    scale = 576.0f / (max - min);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, cameraBit, &pos2d);
    x = pos2d.x;
    pan = min + (s32)(x / scale);
    if (pan < min) {
        pan = min;
    }
    if (pan > max) {
        pan = max;
    }
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXPanning(result, pan);
    return result;
}

static inline s32 fn_1_SeVol(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
{
    HuVecF pos;
    HuVecF pos2d;
    s16 vol;
    s32 min;
    s32 max;
    s32 result;
    float scale;
    float y;

    min = 104;
    max = 127;
    scale = 480.0f / (max - min);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, cameraBit, &pos2d);
    y = pos2d.y;
    vol = min + (s32)(y / scale);
    if (vol < min) {
        vol = min;
    }
    if (vol > max) {
        vol = max;
    }
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXVolSet(result, vol);
    return result;
}

s32 fn_1_EA4(void)
{
    HuVecF pos;
    s32 idx[4];
    s32 i;
    s32 num;
    s32 cnt;
    s32 j;
    s32 n;
    s32 result;
    s32 rank;
    s32 jingle;

    result = 0;
    if (lbl_1_bss_20 == 0) {
        num = 0;
        for (i = 0; i < 4; i++) {
            lbl_1_bss_204[i].area = 0;
            if (lbl_1_bss_204[i].rank < 2 && lbl_1_bss_204[i].player->actor->pos.y <= -100.0f) {
                idx[num] = i;
                num++;
                lbl_1_bss_204[i].pos2.y = -3000.0f;
                lbl_1_bss_204[i].pos2.z = -700.0f;
                pos = lbl_1_bss_204[i].pos2;
                pos.y -= 80.0f;
                pos.z += 80.0f;
                Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &pos);
                Hu3DModelRotSet(lbl_1_bss_204[i].mdlId, 0.0f, 0.0f, 0.0f);
                CharMotionSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[3]);
                Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(lbl_1_bss_204[i].mdlId, 1.0f, 1.0f, 1.0f);
                MgPlayerDespawn(lbl_1_bss_204[i].player);
                Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId2, HU3D_ATTR_DISPOFF);
                lbl_1_bss_204[i].area = 1;
            }
        }
        if (num != 0) {
            for (i = 0; i < num; i++) {
                lbl_1_bss_204[idx[i]].timer = 0;
            }
            while (1) {
                for (i = 0; i < num; i++) {
                    lbl_1_bss_204[idx[i]].pos2.y = -2800.0 + 3000.0 * HuSin(lbl_1_bss_204[idx[i]].timer / 2.0f);
                    Hu3DModelPosSetV(lbl_1_bss_204[idx[i]].mdlId2, &lbl_1_bss_204[idx[i]].pos2);
                    pos = lbl_1_bss_204[idx[i]].pos2;
                    pos.y -= 80.0f;
                    pos.z += 80.0f;
                    Hu3DModelPosSetV(lbl_1_bss_204[idx[i]].mdlId, &pos);
                    lbl_1_bss_204[idx[i]].timer++;
                }
                cnt = 0;
                for (i = 0; i < num; i++) {
                    if (lbl_1_bss_204[idx[i]].timer == 180) {
                        cnt++;
                    }
                }
                if (cnt == num) {
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_204[i].timer = 0;
                    }
                    break;
                }
                for (i = 0; i < 4; i++) {
                    MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
                }
                fn_1_2FC8();
                fn_1_5BFC();
                MgActorExec();
                HuPrcVSleep();
            }
        }
    }
    if (lbl_1_bss_20 == 0) {
        WipeColorSet(255, 255, 255);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        lbl_1_bss_20 = 1;
    }
    if (!WipeCheckEnd()) {
        if (lbl_1_bss_20 == 1) {
            while (1) {
                fn_1_4C54();
                for (i = 0; i < 9; i++) {
                    if (lbl_1_bss_24[i].fallF) {
                        break;
                    }
                }
                if (i == 9) {
                    break;
                }
                HuPrcVSleep();
            }
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            lbl_1_bss_20 = 2;
            for (i = 0; i < 4; i++) {
                Hu3DModelShadowSet(lbl_1_bss_204[i].mdlId);
                Hu3DModelRotSet(lbl_1_bss_204[i].mdlId, 0.0f, 0.0f, 0.0f);
                if (lbl_1_bss_204[i].rank < 2) {
                    Hu3DModelPosSet(lbl_1_bss_204[i].mdlId, -300.0f + 200.0f * i, 0.0f, 0.0f);
                    CharMotionSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[0]);
                    Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId2, HU3D_ATTR_DISPOFF);
                }
                else {
                    pos = lbl_1_bss_204[i].pos2;
                    pos.y -= 80.0f;
                    pos.z += 80.0f;
                    Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &pos);
                    CharMotionSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[3]);
                    Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId2, HU3D_ATTR_DISPOFF);
                    Hu3DModelShadowSet(lbl_1_bss_204[i].mdlId2);
                }
                Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(lbl_1_bss_204[i].mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId3, HU3D_ATTR_DISPOFF);
            }
            fn_1_23CC(2);
            omCameraViewSet(&lbl_1_bss_428);
            HuPrcKill(lbl_1_bss_474);
        }
        else if (lbl_1_bss_20 == 2) {
            n = 2;
            for (i = 0; i < 4; i++) {
                lbl_1_bss_204[i].timer = 0;
            }
            while (1) {
                for (j = 2; j <= n; j++) {
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_204[i].rank < 2) {
                            lbl_1_bss_204[i].timer = 180;
                        }
                        else if (j == lbl_1_bss_204[i].rank) {
                            lbl_1_bss_204[i].pos2.y = 800.0 - 600.0 * HuSin((float)lbl_1_bss_204[i].timer);
                            lbl_1_bss_204[i].pos2.z = -680.0 + 600.0 * HuSin((float)lbl_1_bss_204[i].timer);
                            Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId2, &lbl_1_bss_204[i].pos2);
                            if (lbl_1_bss_204[i].timer <= 180) {
                                if (lbl_1_bss_204[i].timer <= 90) {
                                    pos = lbl_1_bss_204[i].pos2;
                                    pos.y -= 80.0f;
                                    if (pos.y < 0.0f) {
                                        pos.y = 0.0f;
                                    }
                                    pos.z += 80.0f;
                                    Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &pos);
                                    lbl_1_bss_204[i].fallPos = pos;
                                }
                                else if (lbl_1_bss_204[i].timer <= 105) {
                                    pos = lbl_1_bss_204[i].fallPos;
                                    pos.y -= 120.0 - 120.0 * HuCos(6.0f * (lbl_1_bss_204[i].timer - 90.0f));
                                    Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &pos);
                                    if (lbl_1_bss_204[i].timer == 105) {
                                        s32 seTbl[12] = { 0xB3, 0x95, 0x10D, 0x185, 0x149, 0x3B, 0x167, 0x59, 0x12B, 0x77, 0xD1, 0xEF };
                                        fn_1_49CC(seTbl[lbl_1_bss_204[i].charNo], lbl_1_bss_204[i].mdlId, 1, -1);
                                    }
                                }
                                lbl_1_bss_204[i].timer++;
                                if (lbl_1_bss_204[i].timer == 85) {
                                    CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[0], 0.0f, 16.0f, 0);
                                }
                                if (lbl_1_bss_204[i].timer == 90) {
                                    Hu3DMotionShiftSet(lbl_1_bss_204[i].mdlId2, lbl_1_bss_204[i].mot2[1], 0.0f, 8.0f, 0);
                                }
                            }
                        }
                    }
                }
                lbl_1_bss_1C++;
                if (lbl_1_bss_1C % 30 == 0) {
                    n++;
                    if (n > 4) {
                        n = 4;
                    }
                }
                cnt = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_204[i].timer >= 180) {
                        cnt++;
                    }
                }
                if (cnt == 4) {
                    break;
                }
                HuPrcVSleep();
            }
            n = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_204[i].rank < 2) {
                    CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[4], 0.0f, 8.0f, 0);
                    rank = 0;
                }
                else {
                    CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[5], 0.0f, 8.0f, 0);
                    rank = lbl_1_bss_204[i].rank - 1;
                    n++;
                }
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(i) & 3].mgCoinBonus = rank;
                }
            }
            if (lbl_1_bss_C == -1) {
                jingle = (n < 4) ? 0x68 : 0x69;
                lbl_1_bss_C = HuAudJinglePlay(jingle);
            }
            result = 1;
        }
    }
    else if (lbl_1_bss_20 == 1) {
        for (i = 0; i < 4; i++) {
            MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
            if (lbl_1_bss_204[i].area) {
                lbl_1_bss_204[i].pos2.y = 200.0 - 100.0 * HuSin(lbl_1_bss_204[i].timer / 2.0f);
                Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId2, &lbl_1_bss_204[i].pos2);
                pos = lbl_1_bss_204[i].pos2;
                pos.y -= 80.0f;
                pos.z += 80.0f;
                Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &pos);
                lbl_1_bss_204[i].timer++;
            }
        }
        fn_1_2FC8();
        fn_1_5BFC();
        MgActorExec();
    }
    if (lbl_1_bss_20 < 2) {
        return 0;
    }
    else {
        return result;
    }
}

void fn_1_218C(void) { }

void fn_1_2190(void)
{
    HuAudFXFadeOut(lbl_1_bss_8, 300);
}

void fn_1_21C0(void)
{
    Hu3DAmbColorSet(lbl_1_rodata_64.x, lbl_1_rodata_64.y, lbl_1_rodata_64.z);
    {
        HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
        HuVecF *posP = &pos;
        lbl_1_bss_460 = *posP;
    }
    {
        HuVecF dir = { 0.0f, -1.0f, -1.0f };
        HuVecF *dirP = &dir;
        lbl_1_bss_454 = *dirP;
    }
    lbl_1_bss_450.r = lbl_1_rodata_60.r;
    lbl_1_bss_450.g = lbl_1_rodata_60.g;
    lbl_1_bss_450.b = lbl_1_rodata_60.b;
    lbl_1_bss_450.a = 255;
    lbl_1_bss_46C = Hu3DGLightCreateV(&lbl_1_bss_460, &lbl_1_bss_454, &lbl_1_bss_450);
    lbl_1_bss_444[0] = lbl_1_bss_450.r;
    lbl_1_bss_444[1] = lbl_1_bss_450.g;
    lbl_1_bss_444[2] = lbl_1_bss_450.b;
    Hu3DGLightStaticSet(lbl_1_bss_46C, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_46C);
}

void fn_1_2394(void) { }

void fn_1_2398(void)
{
    fn_1_23CC(1);
    omCameraViewSet(&lbl_1_bss_428);
}

void fn_1_23C8(void) { }

/* math.h's sqrtf without its static doubles: game.c has only the 0.5/3.0 literals. */
#define sqrtf m757_sqrtf
static inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_23CC(s32 no)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF rot;
    float zoom;

    pos = lbl_1_data_28[no].pos;
    target = lbl_1_data_28[no].target;
    dir.x = pos.x - target.x;
    dir.y = pos.y - target.y;
    dir.z = pos.z - target.z;
    rot.x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    rot.y = HuAtan(dir.x, dir.z);
    rot.z = 0.0f;
    zoom = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
    lbl_1_bss_428.center = target;
    lbl_1_bss_428.rot = rot;
    lbl_1_bss_428.zoom = zoom;
}

void fn_1_2760(void)
{
    MGACTOR_PARAM param;
    s32 i;
    s32 j;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_204[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_204[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_144[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_144[i].type = GwPlayerConf[i].type;
        lbl_1_bss_144[i].chaseTime = 0;
        lbl_1_bss_144[i].wait = 0;
        lbl_1_bss_144[i].target = -1;
        lbl_1_bss_144[i].returnF = 0;
        lbl_1_bss_204[i].player = MgPlayerCreate(i, &param, 2, 1, 0x2F, NULL);
        MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_204[i].player->actor->pos = *(i == 0 ? &lbl_1_data_88[0] : (i == 1 ? &lbl_1_data_88[2] : (i == 2 ? &lbl_1_data_88[6] : &lbl_1_data_88[8])));
        lbl_1_bss_204[i].player->actor->pos.x += (i % 2) ? 1150.0f : -1150.0f;
        lbl_1_bss_204[i].player->actor->pos.y += 300.0f;
        lbl_1_bss_204[i].player->actor->rotY = 0.0f;
        lbl_1_bss_204[i].mdlId = lbl_1_bss_204[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_204[i].mdlId, HU3D_CAM0);
        Hu3DModelShadowSet(lbl_1_bss_204[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_204[i].mdlId, 1);
        CharEffectLayerSet(5);
        for (j = 0; j < 6; j++) {
            lbl_1_bss_204[i].mot[j] = CharMotionCreate(lbl_1_bss_204[i].charNo, lbl_1_data_70[j]);
        }
        CharMotionDataClose(lbl_1_bss_204[i].charNo);
        lbl_1_bss_204[i].mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870018), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_204[i].mdlId2, HU3D_CAM0);
        lbl_1_bss_204[i].pos2.x = -300.0f + 200.0f * i;
        lbl_1_bss_204[i].pos2.y = 800.0f;
        lbl_1_bss_204[i].pos2.z = -680.0f;
        Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId2, &lbl_1_bss_204[i].pos2);
        Hu3DModelRotSet(lbl_1_bss_204[i].mdlId2, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId2, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_204[i].mdlId2, 2);
        Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId2, HU3D_ATTR_DISPOFF);
        lbl_1_bss_204[i].mot2[0] = Hu3DJointMotion(lbl_1_bss_204[i].mdlId2, HuDataSelHeapReadNum(MP7_DATANUM(0x870019), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_204[i].mot2[1] = Hu3DJointMotion(lbl_1_bss_204[i].mdlId2, HuDataSelHeapReadNum(MP7_DATANUM(0x87001A), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_204[i].mot2[2] = Hu3DJointMotion(lbl_1_bss_204[i].mdlId2, HuDataSelHeapReadNum(MP7_DATANUM(0x87001B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(lbl_1_bss_204[i].mdlId2, lbl_1_bss_204[i].mot2[2]);
        lbl_1_bss_204[i].mdlId3 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870004), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_204[i].mdlId3, HU3D_CAM0);
        lbl_1_bss_204[i].pos3.x = 0.0f;
        lbl_1_bss_204[i].pos3.y = -3170.0f;
        lbl_1_bss_204[i].pos3.z = 0.0f;
        Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId3, &lbl_1_bss_204[i].pos3);
        Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId3, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_204[i].mdlId3, 5);
        Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId3, HU3D_ATTR_DISPOFF);
        lbl_1_bss_204[i].unk14 = 0;
        lbl_1_bss_204[i].rank = 0;
        lbl_1_bss_204[i].state = 0;
        lbl_1_bss_204[i].unk58 = 0;
        MgPlayerVibrateCreate(lbl_1_bss_204[i].player);
    }
    MgActorExec();
}

void fn_1_2FC8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_144[i].type) {
            fn_1_3A60(i);
        }
    }
}

void fn_1_3024(void)
{
    s16 mdlId[16];
    s32 num;

    num = 0;
    num += fn_1_3090(&mdlId[num]);
    MgActorColMapInit(mdlId, num, 19);
}

void fn_1_3070(void)
{
    fn_1_3A58();
}

s32 fn_1_3090(s16 *mdlId)
{
    HuVecF pos;
    s32 num;
    s32 i;
    HU3D_MOTIONID motId;

    num = 0;
    lbl_1_bss_424 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_424, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_424, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_424, 4);
    lbl_1_bss_422 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870001), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_422, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_422, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_422, 4);
    Hu3DModelAttrSet(lbl_1_bss_422, HU3D_MOTATTR_LOOP);
    lbl_1_bss_420 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870002), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_420, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_420, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_420, 4);
    Hu3DModelAttrSet(lbl_1_bss_420, HU3D_MOTATTR_LOOP);
    lbl_1_bss_41C = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_41C, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_41C, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_41C, 4);
    Hu3DModelShadowMapSet(lbl_1_bss_41C);
    for (i = 0; i < 9; i++) {
        lbl_1_bss_24[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870005), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_24[i].mdlId, HU3D_CAM0);
        Hu3DModelPosSetV(lbl_1_bss_24[i].mdlId, &lbl_1_data_88[i]);
        Hu3DModelLayerSet(lbl_1_bss_24[i].mdlId, 4);
        lbl_1_bss_24[i].mot[0] = Hu3DJointMotion(lbl_1_bss_24[i].mdlId, HuDataSelHeapReadNum(MP7_DATANUM(0x870006), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_24[i].mot[1] = Hu3DJointMotion(lbl_1_bss_24[i].mdlId, HuDataSelHeapReadNum(MP7_DATANUM(0x870007), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(lbl_1_bss_24[i].mdlId, lbl_1_bss_24[i].mot[0]);
        lbl_1_bss_24[i].interval = 60;
        lbl_1_bss_24[i].wait = 0;
        lbl_1_bss_24[i].motNo = 0;
        lbl_1_bss_24[i].timer = lbl_1_bss_24[i].interval * 2;
        Hu3DMotionSpeedSet(lbl_1_bss_24[i].mdlId, 0.0f);
        lbl_1_bss_24[i].fallF = 0;
        lbl_1_bss_24[i].animId = Hu3DAnimCreate(HuDataReadNum(MP7_DATANUM(0x87000D) + lbl_1_bss_24[i].timer / lbl_1_bss_24[i].interval, HU_MEMNUM_OVL), lbl_1_bss_24[i].mdlId, "p0");
        lbl_1_bss_24[i].mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x87000A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_24[i].mdlId2, HU3D_CAM0);
        Hu3DModelPosSetV(lbl_1_bss_24[i].mdlId2, &lbl_1_data_88[i]);
        Hu3DModelLayerSet(lbl_1_bss_24[i].mdlId2, 4);
        Hu3DModelAttrSet(lbl_1_bss_24[i].mdlId2, HU3D_ATTR_DISPOFF);
        *mdlId = lbl_1_bss_24[i].mdlId2;
        mdlId++;
        num++;
        Hu3DModelShadowMapSet(lbl_1_bss_24[i].mdlId);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_416[i] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x87000A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_416[i], HU3D_CAM0);
        if (i == 0) {
            pos = lbl_1_data_88[3];
            pos.x += -750.0f;
        }
        else {
            pos = lbl_1_data_88[5];
            pos.x += 750.0f;
        }
        pos.y += 305.0f;
        Hu3DModelPosSetV(lbl_1_bss_416[i], &pos);
        Hu3DModelLayerSet(lbl_1_bss_416[i], 4);
        Hu3DModelScaleSet(lbl_1_bss_416[i], 3.0f, 1.0f, 3.0f);
        Hu3DModelAttrSet(lbl_1_bss_416[i], HU3D_ATTR_DISPOFF);
        *mdlId = lbl_1_bss_416[i];
        mdlId++;
        num++;
    }
    lbl_1_bss_41E = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x870008), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_41E, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_41E, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_41E, 4);
    Hu3DMotionSpeedSet(lbl_1_bss_41E, 0.0f);
    motId = Hu3DJointMotion(lbl_1_bss_41E, HuDataSelHeapReadNum(MP7_DATANUM(0x870009), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_41E, motId);
    lbl_1_bss_41A = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x87000B), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_41A, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_41A, 0.0f, 10000.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_41A, 4);
    Hu3DModelAttrSet(lbl_1_bss_41A, HU3D_ATTR_DISPOFF);
    *mdlId = lbl_1_bss_41A;
    mdlId++;
    num++;
    lbl_1_bss_414 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x87000C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_414, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_414, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_414, 4);
    Hu3DModelAttrSet(lbl_1_bss_414, HU3D_ATTR_DISPOFF);
    *mdlId = lbl_1_bss_414;
    mdlId++;
    num++;
    return num;
}

void fn_1_3A58(void) { }

void fn_1_3A5C(void) { }

void fn_1_3A60(s32 playerNo)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    float dist;
    s32 i;
    s32 found;
    s32 waitF;
    s32 rnd;
    s32 act;
    s32 comStkF;
    float speed;

    if (lbl_1_bss_204[playerNo].state) {
        MgPlayerPadSet(lbl_1_bss_204[playerNo].player, 0, 0, 0, 0);
        return;
    }
    fn_1_4904(&lbl_1_bss_144[playerNo], 0, 0, 0, 0);
    pos = lbl_1_bss_204[playerNo].player->actor->pos;
    pos.y = 0.0f;
    comStkF = 0;
    waitF = comStkF;
    found = 0;
    if (lbl_1_bss_204[playerNo].player->actor->colGroundAttr & 0x407F) {
        if (lbl_1_bss_144[playerNo].wait) {
            lbl_1_bss_144[playerNo].wait--;
            MgPlayerPadSet(lbl_1_bss_204[playerNo].player, 0, 0, 0, 0);
            return;
        }
        if (lbl_1_bss_204[playerNo].player->stunType && lbl_1_bss_144[playerNo].comDif <= 1) {
            MgPlayerPadSet(lbl_1_bss_204[playerNo].player, 0, 0, 0, 0);
            return;
        }
        if (lbl_1_bss_144[playerNo].chaseTime == 0) {
            if (lbl_1_bss_144[playerNo].target == -1) {
                for (i = 0; i < 4; i++) {
                    if (i == playerNo || lbl_1_bss_204[i].state) {
                        continue;
                    }
                    if (frandmod(2)) {
                        lbl_1_bss_144[playerNo].target = i;
                        break;
                    }
                    if (lbl_1_bss_144[playerNo].target <= -3) {
                        lbl_1_bss_144[playerNo].target = i;
                    }
                    else if (i == 3) {
                        i = 0;
                        lbl_1_bss_144[playerNo].target--;
                    }
                }
            }
        }
        else if (lbl_1_bss_144[playerNo].target != -1) {
            for (i = 0; i < 4; i++) {
                if (i == playerNo || lbl_1_bss_204[i].state) {
                    continue;
                }
                target = lbl_1_bss_204[i].player->actor->pos;
                target.y = 0.0f;
                PSVECSubtract(&target, &pos, &dir);
                dist = PSVECMag(&dir);
                if (dist < 100.0f) {
                    found = -1;
                    break;
                }
            }
            if (found == 0) {
                for (i = 0; i < 9; i++) {
                    if (lbl_1_bss_24[i].timer >= 60) {
                        continue;
                    }
                    target = lbl_1_data_88[i];
                    target.y = 0.0f;
                    PSVECSubtract(&target, &pos, &dir);
                    dist = PSVECMag(&dir);
                    if (dist < 200.0f) {
                        found = -2;
                        break;
                    }
                }
            }
            if (found == 0) {
                target = lbl_1_bss_204[lbl_1_bss_144[playerNo].target].player->actor->pos;
                target.y = 0.0f;
                comStkF = 1;
                MgPlayerComStkOn(lbl_1_bss_204[playerNo].player);
                speed = (lbl_1_bss_144[playerNo].comDif == 3) ? 10.0f : ((lbl_1_bss_144[playerNo].comDif == 2) ? 8.0f : ((lbl_1_bss_144[playerNo].comDif == 1) ? 6.0f : 5.0f));
                found = MgActorVecChase(lbl_1_bss_204[playerNo].player, &target, speed, 100.0f);
            }
            if (found == -1) {
                MgPlayerComStkOff(lbl_1_bss_204[playerNo].player);
                comStkF = 0;
                if (lbl_1_bss_144[playerNo].comDif == 3) {
                    act = frandmod(2) ? 1 : 2;
                }
                else if (lbl_1_bss_144[playerNo].comDif == 2) {
                    act = frandmod(3) ? 2 : 1;
                }
                else if (lbl_1_bss_144[playerNo].comDif == 1) {
                    rnd = frandmod(10);
                    act = (rnd > 4) ? 1 : ((rnd > 1) ? 2 : 0);
                }
                else {
                    rnd = frandmod(10);
                    act = (rnd > 5) ? 1 : ((rnd > 1) ? 2 : 0);
                }
                target = lbl_1_bss_204[lbl_1_bss_144[playerNo].target].player->actor->pos;
                target.y = 0.0f;
                PSVECSubtract(&target, &pos, &dir);
                if (act == 1) {
                    fn_1_4904(&lbl_1_bss_144[playerNo], dir.x, -dir.z, PAD_BUTTON_A, 0);
                    lbl_1_bss_144[playerNo].wait = 0;
                }
                else if (act == 2) {
                    fn_1_4904(&lbl_1_bss_144[playerNo], dir.x, -dir.z, PAD_BUTTON_B, 0);
                    waitF = 1;
                }
                else {
                    lbl_1_bss_144[playerNo].target = -1;
                    lbl_1_bss_144[playerNo].chaseTime = 0;
                }
            }
            else if (found == -2) {
                MgPlayerComStkOff(lbl_1_bss_204[playerNo].player);
                comStkF = 0;
                target = lbl_1_bss_204[lbl_1_bss_144[playerNo].target].player->actor->pos;
                target.y = 0.0f;
                PSVECSubtract(&target, &pos, &dir);
                fn_1_4904(&lbl_1_bss_144[playerNo], dir.x, -dir.z, PAD_BUTTON_A, 0);
                lbl_1_bss_204[playerNo].returnPos = target;
                lbl_1_bss_144[playerNo].returnF = 1;
            }
        }
        else {
            lbl_1_bss_144[playerNo].chaseTime = 0;
        }
    }
    else if (lbl_1_bss_144[playerNo].returnF) {
        target = lbl_1_bss_204[playerNo].returnPos;
        target.y = 0.0f;
        PSVECSubtract(&target, &pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 56.0f);
        fn_1_4904(&lbl_1_bss_144[playerNo], dir.x, -dir.z, 0, PAD_BUTTON_A);
        PSVECSubtract(&target, &pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 100.0f) {
            lbl_1_bss_144[playerNo].returnF = 0;
        }
    }
    else if (lbl_1_bss_144[playerNo].target != -1) {
        target = lbl_1_bss_204[lbl_1_bss_144[playerNo].target].player->actor->pos;
        target.y = 0.0f;
        PSVECSubtract(&target, &pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 10.0f);
        if (++lbl_1_bss_144[playerNo].wait < 5) {
            fn_1_4904(&lbl_1_bss_144[playerNo], dir.x, -dir.z, 0, PAD_BUTTON_A);
        }
        else {
            if (lbl_1_bss_144[playerNo].comDif >= 2) {
                fn_1_4904(&lbl_1_bss_144[playerNo], 0, 0, PAD_BUTTON_B, PAD_BUTTON_A);
            }
            else if (lbl_1_bss_144[playerNo].comDif == 1) {
                if (!frandmod(3)) {
                    fn_1_4904(&lbl_1_bss_144[playerNo], 0, 0, PAD_BUTTON_B, PAD_BUTTON_A);
                }
            }
            else if (!frandmod(5)) {
                fn_1_4904(&lbl_1_bss_144[playerNo], 0, 0, PAD_BUTTON_B, PAD_BUTTON_A);
            }
            waitF = 1;
        }
    }
    else {
        lbl_1_bss_144[playerNo].chaseTime = 0;
    }
    if (waitF) {
        lbl_1_bss_144[playerNo].wait = (lbl_1_bss_144[playerNo].comDif == 3) ? 0 : ((lbl_1_bss_144[playerNo].comDif == 2) ? 30 : ((lbl_1_bss_144[playerNo].comDif == 1) ? 60 : 90));
    }
    if (lbl_1_bss_204[lbl_1_bss_144[playerNo].target].state) {
        lbl_1_bss_144[playerNo].target = -1;
        lbl_1_bss_144[playerNo].chaseTime = 0;
    }
    if (lbl_1_bss_144[playerNo].target > -1) {
        lbl_1_bss_144[playerNo].chaseTime++;
        lbl_1_bss_144[playerNo].chaseTime %= 300;
        if (lbl_1_bss_144[playerNo].chaseTime == 0) {
            lbl_1_bss_144[playerNo].target = -1;
        }
    }
    if (!comStkF) {
        MgPlayerPadSet(lbl_1_bss_204[playerNo].player, lbl_1_bss_144[playerNo].stkX, lbl_1_bss_144[playerNo].stkY, lbl_1_bss_144[playerNo].btnDown, lbl_1_bss_144[playerNo].btn);
    }
}

void fn_1_4904(M757_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}

s32 fn_1_4918(s32 skip)
{
    s32 list[9];
    s32 result;
    s32 num;
    s32 i;

    result = -1;
    num = 0;
    for (i = 0; i < 9; i++) {
        if (i != skip && lbl_1_bss_24[i].timer > 40) {
            list[num] = i;
            num++;
        }
    }
    if (num > 0) {
        result = list[frandmod(num)];
    }
    else {
        result = -1;
    }
    return result;
}

s32 fn_1_49CC(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
{
    HuVecF pos;
    HuVecF pos2d;
    s16 pan;
    s32 min;
    s32 result;
    s32 max;
    float scale;
    float x;

    min = 48;
    max = 80;
    scale = 576.0f / (max - min);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, cameraBit, &pos2d);
    x = pos2d.x;
    pan = min + (s32)(x / scale);
    if (pan < min) {
        pan = min;
    }
    if (pan > max) {
        pan = max;
    }
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXPanning(result, pan);
    return result;
}

s32 fn_1_4B10(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
{
    HuVecF pos;
    HuVecF pos2d;
    s16 vol;
    s32 min;
    s32 result;
    s32 max;
    float scale;
    float y;

    min = 104;
    max = 127;
    scale = 480.0f / (max - min);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, cameraBit, &pos2d);
    y = pos2d.y;
    vol = min + (s32)(y / scale);
    if (vol < min) {
        vol = min;
    }
    if (vol > max) {
        vol = max;
    }
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXVolSet(result, vol);
    return result;
}

void fn_1_4C54(void)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        if (lbl_1_bss_24[i].wait == 0) {
            if (lbl_1_bss_24[i].timer > -15) {
                if (lbl_1_bss_24[i].timer % lbl_1_bss_24[i].interval == 0) {
                    Hu3DAnimKill(lbl_1_bss_24[i].animId);
                    lbl_1_bss_24[i].animId = Hu3DAnimCreate(HuDataReadNum(MP7_DATANUM(0x87000D) + lbl_1_bss_24[i].timer / lbl_1_bss_24[i].interval, HU_MEMNUM_OVL), lbl_1_bss_24[i].mdlId, "p0");
                    if (lbl_1_bss_18 == 640) {
                        lbl_1_bss_24[i].interval = 60;
                        lbl_1_bss_24[i].timer = (lbl_1_bss_24[i].timer / 80) * 60;
                    }
                    if (lbl_1_bss_18 == 1240) {
                        lbl_1_bss_24[i].interval = 40;
                        lbl_1_bss_24[i].timer = (lbl_1_bss_24[i].timer / 60) * 40;
                    }
                }
                lbl_1_bss_24[i].timer--;
                if (lbl_1_bss_24[i].timer % lbl_1_bss_24[i].interval == 0 && lbl_1_bss_20 != 1) {
                    HuAudFXPlay(0x6A5);
                }
                continue;
            }
            else if (lbl_1_bss_24[i].timer == -15) {
                lbl_1_bss_24[i].timer = -100;
                Hu3DMotionSpeedSet(lbl_1_bss_24[i].mdlId, 1.0f);
                Hu3DModelPosSet(lbl_1_bss_24[i].mdlId2, lbl_1_data_88[i].x, lbl_1_data_88[i].y - 10000.0f, lbl_1_data_88[i].z);
                lbl_1_bss_24[i].fallF = 1;
                if (lbl_1_bss_20 != 1) {
                    HuAudFXPlay(0x6A6);
                }
            }
        }
        else {
            if (lbl_1_bss_24[i].timer > 0) {
                lbl_1_bss_24[i].timer--;
                continue;
            }
            else if (lbl_1_bss_24[i].timer == 0) {
                lbl_1_bss_24[i].timer = -100;
                Hu3DMotionSpeedSet(lbl_1_bss_24[i].mdlId, 1.0f);
                Hu3DModelPosSetV(lbl_1_bss_24[i].mdlId2, &lbl_1_data_88[i]);
            }
        }
        if (Hu3DMotionEndCheck(lbl_1_bss_24[i].mdlId)) {
            if (lbl_1_bss_24[i].motNo == 0) {
                Hu3DMotionSet(lbl_1_bss_24[i].mdlId, lbl_1_bss_24[i].mot[1]);
                lbl_1_bss_24[i].timer = lbl_1_bss_24[i].interval - 33;
                Hu3DMotionSpeedSet(lbl_1_bss_24[i].mdlId, 0.0f);
                lbl_1_bss_24[i].wait = 1;
            }
            else {
                Hu3DMotionSet(lbl_1_bss_24[i].mdlId, lbl_1_bss_24[i].mot[0]);
                if (lbl_1_bss_20 == 0) {
                    lbl_1_bss_24[i].interval = 80;
                }
                lbl_1_bss_24[i].timer = lbl_1_bss_24[i].interval * 2 + lbl_1_bss_24[i].interval * (frandmod(7) + 1);
                Hu3DMotionSpeedSet(lbl_1_bss_24[i].mdlId, 0.0f);
                Hu3DAnimKill(lbl_1_bss_24[i].animId);
                lbl_1_bss_24[i].animId = Hu3DAnimCreate(HuDataReadNum(MP7_DATANUM(0x87000D) + lbl_1_bss_24[i].timer / lbl_1_bss_24[i].interval, HU_MEMNUM_OVL), lbl_1_bss_24[i].mdlId, "p0");
                lbl_1_bss_24[i].wait = 0;
                if (i == 8 && lbl_1_bss_20 == 0) {
                    lbl_1_bss_20 = -1;
                }
                lbl_1_bss_24[i].fallF = 0;
            }
            lbl_1_bss_24[i].motNo ^= 1;
        }
    }
}

void fn_1_5338(void)
{
    s32 fallList[4];
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_204[i].player->actor->pos.x < -530.0f) {
            lbl_1_bss_204[i].player->actor->pos.x = -530.0f;
        }
        if (lbl_1_bss_204[i].player->actor->pos.x > 530.0f) {
            lbl_1_bss_204[i].player->actor->pos.x = 530.0f;
        }
        if (lbl_1_bss_204[i].player->actor->pos.x < -150.0f) {
            lbl_1_bss_204[i].area = 0;
        }
        else if (lbl_1_bss_204[i].player->actor->pos.x > 150.0f) {
            lbl_1_bss_204[i].area = 2;
        }
        else {
            lbl_1_bss_204[i].area = 1;
        }
        if (lbl_1_bss_204[i].player->actor->pos.z < -150.0f) {
            lbl_1_bss_204[i].area += 0;
        }
        else if (lbl_1_bss_204[i].player->actor->pos.z > 150.0f) {
            lbl_1_bss_204[i].area += 6;
        }
        else {
            lbl_1_bss_204[i].area += 3;
        }
        if (lbl_1_bss_204[i].state == 0 && lbl_1_bss_204[i].player->actor->pos.y <= -100.0f) {
            lbl_1_bss_204[i].state = 1;
            MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
            Hu3DModelShadowReset(lbl_1_bss_204[i].mdlId);
            lbl_1_bss_204[i].player->omObj->mtnId[3] = lbl_1_bss_204[i].mot[2];
            CharMotionShiftSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_204[i].unk14 = 2;
            CharMotionVoiceOnSet(lbl_1_bss_204[i].charNo, lbl_1_data_70[2], FALSE);
            {
                s32 seTbl[12] = { 0x1FE, 0x1E6, 0x246, 0x2A6, 0x276, 0x19E, 0x28E, 0x1B6, 0x25E, 0x1CE, 0x216, 0x22E };
                s32 seNo;
                seNo = fn_1_SePan(seTbl[lbl_1_bss_204[i].charNo], lbl_1_bss_204[i].mdlId, 1, -1);
                fn_1_SeVol(-1, lbl_1_bss_204[i].mdlId, 1, seNo);
            }
            MgActorColAttrSet(lbl_1_bss_204[i].player->actor, 0x10);
            fallList[num] = i;
            num++;
            omVibrate(i, 20, 20, 0);
        }
        if (lbl_1_bss_204[i].state == 1 && lbl_1_bss_204[i].player->actor->pos.y <= -2090.0f) {
            lbl_1_bss_204[i].state = -1;
            lbl_1_bss_204[i].fallPos = lbl_1_bss_204[i].player->actor->pos;
            lbl_1_bss_204[i].fallPos.x = 0.0f;
            lbl_1_bss_204[i].fallPos.y = -3170.0f;
            MgPlayerDespawn(lbl_1_bss_204[i].player);
            Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId, HU3D_MOTATTR_LOOP);
            CharMotionSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[2]);
            Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(lbl_1_bss_204[i].mdlId, 1.0f, 1.0f, 1.0f);
        }
    }
    if (num != 0) {
        for (i = 0; i < num; i++) {
            lbl_1_bss_204[fallList[i]].rank = (num < 4) ? lbl_1_bss_14 - (num - 1) : 4;
        }
        lbl_1_bss_14 -= num;
    }
}

void fn_1_5BFC(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_204[i].rank >= 2 && lbl_1_bss_204[i].state != -1 && lbl_1_bss_204[i].player->actor->pos.y <= -2090.0f) {
            lbl_1_bss_204[i].state = -1;
            lbl_1_bss_204[i].fallPos = lbl_1_bss_204[i].player->actor->pos;
            lbl_1_bss_204[i].fallPos.x = 0.0f;
            lbl_1_bss_204[i].fallPos.y = -3170.0f;
            MgPlayerDespawn(lbl_1_bss_204[i].player);
            Hu3DModelAttrSet(lbl_1_bss_204[i].mdlId, HU3D_MOTATTR_LOOP);
            CharMotionSet(lbl_1_bss_204[i].charNo, lbl_1_bss_204[i].mot[2]);
            Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(lbl_1_bss_204[i].mdlId, 1.0f, 1.0f, 1.0f);
        }
    }
}

void fn_1_5DF4(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_204[i].player->actor->pos.y <= -100.0f) {
            MgPlayerAttrSet(lbl_1_bss_204[i].player, MGPLAYER_ATTR_COMSTK);
            Hu3DModelShadowReset(lbl_1_bss_204[i].mdlId);
        }
        if (lbl_1_bss_204[i].state == -1 && lbl_1_bss_204[i].fallPos.z >= -20000.0f) {
            if (lbl_1_bss_204[i].fallPos.z < -10000.0f) {
                lbl_1_bss_204[i].fallPos.y -= 2.0f;
            }
            lbl_1_bss_204[i].fallPos.z -= 10.0f + frandmod(5);
            Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId, &lbl_1_bss_204[i].fallPos);
            lbl_1_bss_204[i].pos3 = lbl_1_bss_204[i].fallPos;
            lbl_1_bss_204[i].pos3.y += 40.0f;
            Hu3DModelPosSetV(lbl_1_bss_204[i].mdlId3, &lbl_1_bss_204[i].pos3);
            Hu3DModelAttrReset(lbl_1_bss_204[i].mdlId3, HU3D_ATTR_DISPOFF);
        }
    }
    HuPrcVSleep();
}
