/* math.h is kept out: its sqrtf static doubles are not in game.c's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/m746dll.h"
#include "humath.h"

static const GXColor lbl_1_rodata_60 = { 255, 255, 255, 0 };
static const HuVecF lbl_1_rodata_64 = { 0.8f, 0.8f, 0.8f };

typedef struct M746_CAMERA_s {
    HuVecF pos;
    HuVecF target;
} M746_CAMERA;

M746_CAMERA lbl_1_data_28[4] = {
    { { 0.0f, 5213.913f, 2827.2749f }, { 0.0f, 10.912f, 45.027f } },
    { { 0.0f, 2700.0f, 1500.0f }, { 0.0f, 300.0f, -1300.0f } },
    { { 0.0f, 6824.83f, 3956.415f }, { 0.0f, 121.063f, -117.363f } },
    { { 0.0f, 1124.718f, 1074.817f }, { 0.0f, 409.948f, -1322.525f } },
};

s32 lbl_1_data_88[6] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00017), MP7_DATANUM(0xB00001), MP7_DATANUM(0xB00004), MP7_DATANUM(0xB00006), MP7_DATANUM(0xAA0031) };

HuVecF lbl_1_data_A0[18] = {
    { -787.5f, 0.0f, -562.5f },
    { -562.5f, 0.0f, -337.5f },
    { -337.5f, 0.0f, -337.5f },
    { -112.5f, 0.0f, -562.5f },
    { -112.5f, 0.0f, -787.5f },
    { 112.5f, 0.0f, -562.5f },
    { 562.5f, 0.0f, -787.5f },
    { 337.5f, 0.0f, -562.5f },
    { 787.5f, 0.0f, -787.5f },
    { -787.5f, 0.0f, -337.5f },
    { -562.5f, 0.0f, -112.5f },
    { -787.5f, 0.0f, 112.5f },
    { -787.5f, 0.0f, 337.5f },
    { -562.5f, 0.0f, 112.5f },
    { -337.5f, 0.0f, 337.5f },
    { -337.5f, 0.0f, -112.5f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 300.0f, -1275.0f },
};

s32 lbl_1_data_178[18] = { 8, 11, 9, 13, 12, 10, 15, 14, 0, 2, 5, 1, 4, 3, 7, 6, 17, -1 };

u8 lbl_1_data_1C0[18] = { 1, 1, 1, 4, 8, 1, 4, 8, 2, 2, 4, 1, 8, 2, 4, 2, 0xFF, 2 };

HUPROCESS *lbl_1_bss_334;
MGTIMER *lbl_1_bss_330;
s16 lbl_1_bss_32C;
HuVecF lbl_1_bss_320;
HuVecF lbl_1_bss_314;
GXColor lbl_1_bss_310;
s32 lbl_1_bss_304[3];
OM_CAMERA_VIEW lbl_1_bss_2E8;
M746_PLAYER lbl_1_bss_210[2];
s32 lbl_1_bss_208[2];
M746_COM lbl_1_bss_170[2];
s32 lbl_1_bss_F0[2][16];
s32 lbl_1_bss_E8[2];
M746_OBJ lbl_1_bss_88[4];
s32 lbl_1_bss_84;
s32 lbl_1_bss_80;
s32 lbl_1_bss_7C;
s32 lbl_1_bss_78;
s32 lbl_1_bss_74;
s32 lbl_1_bss_70;
s16 lbl_1_bss_28[2][18];
s32 lbl_1_bss_20[2];
float lbl_1_bss_18[2];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_8[2];

void fn_1_3C4(void)
{
    fn_1_13A4();
    fn_1_157C();
    fn_1_408C();
    fn_1_1944();
    fn_1_6124();
    lbl_1_bss_84 = 0;
    lbl_1_bss_80 = 0;
    lbl_1_bss_78 = 0;
    lbl_1_bss_74 = 0;
    lbl_1_bss_70 = -1;
    lbl_1_bss_7C = 0;
    lbl_1_bss_330 = NULL;
    lbl_1_bss_14 = -1;
    lbl_1_bss_334 = HuPrcChildCreate(fn_1_5FF8, 100, 0x2000, 0, HuPrcCurrentGet());
}

s32 fn_1_4A0(void)
{
    s32 i;
    s32 result = 0;

    if (lbl_1_bss_7C == 16200) {
        lbl_1_bss_330 = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_330, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_330, 524.0f, 61.0f);
        MgTimerModeOnSet(lbl_1_bss_330, 0);
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
    }
    fn_1_1FB4();
    MgActorExec();
    lbl_1_bss_7C++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_210[i].result) {
            result = 1;
        }
    }
    if (lbl_1_bss_330) {
        if (MgTimerDoneCheck(lbl_1_bss_330)) {
            HuPrcVSleep();
            result = 1;
        }
        if (result) {
            MgTimerModeOffSet(lbl_1_bss_330);
            MgTimerRecordDispOff(lbl_1_bss_330);
        }
    }
    return result;
}

void fn_1_638(void)
{
    s32 i;

    if (lbl_1_bss_80 == 0) {
        lbl_1_bss_10 = HuAudFXPlay(0x664);
    }
    lbl_1_bss_80++;
    if (lbl_1_bss_80 == 90) {
        fn_1_15B0(0);
        omCameraViewMove(&lbl_1_bss_2E8, 60, 0);
    }
    if (lbl_1_bss_80 > 90 && omCameraViewCheck(1)) {
        lbl_1_bss_80 = 0;
        MgSeqModeNext();
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
    }
    MgActorExec();
}

void fn_1_73C(void)
{
    s32 i;

    if (++lbl_1_bss_80 >= 119) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrReset(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
        }
    }
    if (lbl_1_bss_80 == 10) {
        for (i = 0; i < 2; i++) {
            CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[0], 0.0f, 20.0f, 0);
        }
    }
    MgActorExec();
    if (lbl_1_bss_14 == -1) {
        lbl_1_bss_14 = HuAudBGMPlay(0x35);
    }
}

void fn_1_850(void)
{
    s32 i;
    s32 num;

    if (lbl_1_bss_14 != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_14, 1000);
        lbl_1_bss_14 = -1;
    }
    if (lbl_1_bss_74 == 0) {
        num = 0;
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_210[i].result) {
                num = 1;
            }
        }
        if (num) {
            fn_1_15B0(2);
            omCameraViewMove(&lbl_1_bss_2E8, 90, 0);
        }
        lbl_1_bss_80 = 0;
        while (1) {
            for (i = 0; i < 2; i++) {
                MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_170[i].type = 0;
            }
            fn_1_1FB4();
            if (++lbl_1_bss_80 == 60) {
                break;
            }
            MgActorExec();
            HuPrcVSleep();
        }
        if (!num) {
            num = 0;
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_210[i].result) {
                    num = 1;
                }
            }
            if (num) {
                fn_1_15B0(2);
                omCameraViewMove(&lbl_1_bss_2E8, 90, 0);
            }
        }
        while (1) {
            num = 0;
            for (i = 0; i < 2; i++) {
                MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_170[i].type = 0;
                if (lbl_1_bss_210[i].state == 0) {
                    num++;
                }
            }
            fn_1_1FB4();
            if (num == 2) {
                break;
            }
            MgActorExec();
            HuPrcVSleep();
        }
        while (1) {
            if (omCameraViewCheck(1)) {
                break;
            }
            MgActorExec();
            HuPrcVSleep();
        }
    }
    lbl_1_bss_74 = 1;
    lbl_1_bss_84 = 0;
    lbl_1_bss_80 = 0;
    MgActorExec();
}

s32 fn_1_AE8(void)
{
    float rotSpd[2];
    float rot[2];
    s32 i;
    s32 num;
    s32 winNo;
    s32 result;
    s32 time;
    float spd;

    result = 0;
    if (lbl_1_bss_80 == 0) {
        lbl_1_bss_84 = 2;
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_210[i].result) {
                lbl_1_bss_84 = 0;
                break;
            }
        }
        lbl_1_bss_80 = (lbl_1_bss_84 == 2) ? -1 : 1;
        if (lbl_1_bss_84 == 2) {
            num = 0;
            time = 0;
            spd = 4.0f;
            for (i = 0; i < 2; i++) {
                rot[i] = lbl_1_bss_210[i].player->actor->rotY;
                if (rot[i] <= 3.0f && rot[i] >= -3.0f) {
                    rotSpd[i] = 0.0f;
                }
                else if (rot[i] > 3.0f && rot[i] <= 180.0f) {
                    rotSpd[i] = -spd;
                }
                else {
                    rotSpd[i] = spd;
                }
                if (rotSpd[i] <= -spd || rotSpd[i] >= spd) {
                    CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[2], 0.0f, 8.0f, 0);
                    lbl_1_bss_210[i].unk14 = 1;
                    num++;
                }
            }
            if (num) {
                while (1) {
                    for (i = 0; i < 2; i++) {
                        MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                        lbl_1_bss_210[i].player->actor->rotY += rotSpd[i];
                        if (rotSpd[i] <= -spd) {
                            if (lbl_1_bss_210[i].player->actor->rotY <= 0.0f) {
                                lbl_1_bss_210[i].player->actor->rotY = 0.0f;
                                if (lbl_1_bss_210[i].unk14) {
                                    CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[0], 0.0f, 8.0f, 0);
                                    lbl_1_bss_210[i].unk14 = 0;
                                }
                            }
                        }
                        else if (rotSpd[i] >= spd) {
                            if (lbl_1_bss_210[i].player->actor->rotY >= 0.0f) {
                                lbl_1_bss_210[i].player->actor->rotY = 0.0f;
                                if (lbl_1_bss_210[i].unk14) {
                                    CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[0], 0.0f, 8.0f, 0);
                                    lbl_1_bss_210[i].unk14 = 0;
                                }
                            }
                        }
                    }
                    if (++time == 60) {
                        for (i = 0; i < 2; i++) {
                            lbl_1_bss_210[i].player->actor->rotY = 0.0f;
                        }
                        break;
                    }
                    MgActorExec();
                    HuPrcVSleep();
                }
            }
        }
    }
    if (lbl_1_bss_84 == 0) {
        WipeColorSet(255, 255, 255);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        lbl_1_bss_84 = 1;
    }
    if (!WipeCheckEnd()) {
        if (lbl_1_bss_84 == 1) {
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            lbl_1_bss_84 = 2;
            fn_1_15B0(3);
            omCameraViewSet(&lbl_1_bss_2E8);
            if (lbl_1_bss_80 != -1) {
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_210[i].mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelScaleSet(lbl_1_bss_210[i].mdlId, 1.0f, 1.0f, 1.0f);
                    if (lbl_1_bss_210[i].result == 0) {
                        Hu3DModelAttrSet(lbl_1_bss_210[i].mdlId, HU3D_ATTR_DISPOFF);
                    }
                }
            }
        }
        else if (lbl_1_bss_84 == 2) {
            winNo = -1;
            MgSeqWinSet(-1, -1, -1, -1);
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_210[i].result > 0) {
                    CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[4], 0.0f, 8.0f, 0);
                    MgSeqWinSet(GwPlayerConf[lbl_1_bss_208[i]].charNo, -1, -1, -1);
                    winNo = lbl_1_bss_208[i];
                }
                else {
                    CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[5], 0.0f, 8.0f, 0);
                }
            }
            if (winNo != -1 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[(winNo) & 3].mgCoinBonus = 10;
            }
            result = 1;
        }
    }
    else if (lbl_1_bss_84 == 1) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
        }
        MgActorExec();
    }
    if (lbl_1_bss_84 < 2) {
        return 0;
    }
    return result;
}

void fn_1_1370(void) { }

void fn_1_1374(void) { }

void fn_1_1378(void)
{
    HuPrcKill(lbl_1_bss_334);
}

void fn_1_13A4(void)
{
    Hu3DAmbColorSet(lbl_1_rodata_64.x, lbl_1_rodata_64.y, lbl_1_rodata_64.z);
    {
        HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
        HuVecF *posP = &pos;
        lbl_1_bss_320 = *posP;
    }
    {
        HuVecF dir = { 0.0f, -1.0f, -1.0f };
        HuVecF *dirP = &dir;
        lbl_1_bss_314 = *dirP;
    }
    lbl_1_bss_310.r = lbl_1_rodata_60.r;
    lbl_1_bss_310.g = lbl_1_rodata_60.g;
    lbl_1_bss_310.b = lbl_1_rodata_60.b;
    lbl_1_bss_310.a = 255;
    lbl_1_bss_32C = Hu3DGLightCreateV(&lbl_1_bss_320, &lbl_1_bss_314, &lbl_1_bss_310);
    lbl_1_bss_304[0] = lbl_1_bss_310.r;
    lbl_1_bss_304[1] = lbl_1_bss_310.g;
    lbl_1_bss_304[2] = lbl_1_bss_310.b;
    Hu3DGLightStaticSet(lbl_1_bss_32C, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_32C);
}

void fn_1_1578(void) { }

void fn_1_157C(void)
{
    fn_1_15B0(1);
    omCameraViewSet(&lbl_1_bss_2E8);
}

void fn_1_15AC(void) { }

/* math.h's sqrtf without its static doubles: game.c has only the 0.5/3.0 literals. */
#define sqrtf m746_sqrtf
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

void fn_1_15B0(s32 no)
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
    lbl_1_bss_2E8.center = target;
    lbl_1_bss_2E8.rot = rot;
    lbl_1_bss_2E8.zoom = zoom;
}

void fn_1_1944(void)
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
    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_208[0] = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 1) {
            lbl_1_bss_208[1] = i;
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_210[i].charNo = GwPlayerConf[lbl_1_bss_208[i]].charNo;
        lbl_1_bss_210[i].padNo = GwPlayerConf[lbl_1_bss_208[i]].padNo;
        lbl_1_bss_170[i].comDif = GwPlayerConf[lbl_1_bss_208[i]].comDif;
        lbl_1_bss_170[i].type = GwPlayerConf[lbl_1_bss_208[i]].type;
        lbl_1_bss_170[i].state = 0;
        lbl_1_bss_170[i].unkC = 0;
        lbl_1_bss_170[i].target = -1;
        lbl_1_bss_170[i].moveF = 0;
        lbl_1_bss_170[i].routeF = 0;
        lbl_1_bss_170[i].routeNum = 0;
        lbl_1_bss_170[i].routeOn = 0;
        for (j = 0; j < 4; j++) {
            lbl_1_bss_170[i].route[j] = -1;
        }
        lbl_1_bss_210[i].player = MgPlayerCreate(lbl_1_bss_208[i], &param, 2, 1, 3, NULL);
        MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_210[i].player->actor->pos.x = (i == 0) ? -800.0f : 800.0f;
        lbl_1_bss_210[i].player->actor->pos.z = (i == 0) ? -800.0f : 800.0f;
        lbl_1_bss_210[i].player->actor->rotY = (i == 0) ? 0.0f : 180.0f;
        lbl_1_bss_210[i].mdlId = lbl_1_bss_210[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_210[i].mdlId, HU3D_CAM0);
        Hu3DModelShadowSet(lbl_1_bss_210[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_210[i].mdlId, 1);
        CharEffectLayerSet(5);
        for (j = 0; j < 6; j++) {
            lbl_1_bss_210[i].mot[j] = CharMotionCreate(lbl_1_bss_210[i].charNo, lbl_1_data_88[j]);
        }
        CharMotionSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[1]);
        CharMotionDataClose(lbl_1_bss_210[i].charNo);
        lbl_1_bss_210[i].unk16 = lbl_1_bss_210[i].player->omObj->mtnId[2];
        lbl_1_bss_210[i].unk14 = 0;
        lbl_1_bss_210[i].state = 0;
        lbl_1_bss_210[i].unk1C = 0;
        lbl_1_bss_210[i].unk5C = 0;
        lbl_1_bss_210[i].scale = 1.0f;
        lbl_1_bss_210[i].result = 0;
        lbl_1_bss_210[i].area = 0;
        lbl_1_bss_210[i].unk64 = 0;
        MgPlayerVibrateCreate(lbl_1_bss_210[i].player);
    }
    MgActorExec();
}

void fn_1_1FB4(void)
{
    HuVecF pos;
    HuVecF centerPos;
    HuVecF vec;
    HuVecF limit;
    s32 i;
    s32 cell;
    s32 j;
    s32 num;
    s32 stkX;
    s32 stkY;

    if (lbl_1_bss_70 == -1 && lbl_1_bss_210[0].unk64 && lbl_1_bss_210[1].unk64) {
        num = 0;
        for (i = 0; i < 2; i++) {
            centerPos = lbl_1_bss_210[i].player->actor->pos;
            if (i == 0) {
                if (centerPos.x > -65.0f && centerPos.z < 65.0f && centerPos.z > -65.0f) {
                    num++;
                }
            }
            else if (centerPos.x < 65.0f && centerPos.z < 65.0f && centerPos.z > -65.0f) {
                num++;
            }
        }
        if (num == 2) {
            lbl_1_bss_70 = frandmod(2);
        }
    }
    if (lbl_1_bss_70 > -1) {
        {
            HuVecF tmp = { 0.0f, 0.0f, 0.0f };
            HuVecF *tmpP = &tmp;
            vec = *tmpP;
        }
        for (i = 0; i < 2; i++) {
            MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
            if (i == lbl_1_bss_70) {
                lbl_1_bss_210[i].player->actor->pos.x = (i == 0) ? -10.0f : 10.0f;
            }
            else {
                lbl_1_bss_210[i].player->actor->pos.x = (i == 0) ? -90.0f : 90.0f;
                CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[0], 0.0f, 8.0f, 0);
            }
        }
        lbl_1_bss_70 = -2;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_170[i].type) {
            fn_1_5100(i);
        }
        if (lbl_1_bss_210[i].state) {
            MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_210[i].state == 0) {
            fn_1_3BB8(i);
            if (!(lbl_1_bss_210[i].player->actor->colGroundAttr & 0x407F)) {
                cell = fn_1_3A28(i, 0);
                if (cell != -1 && lbl_1_bss_210[i].player->actor->pos.y < 125.0f) {
                    lbl_1_bss_210[i].state = -1;
                    MgPlayerAttrSet(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                    if (cell == 16) {
                        lbl_1_bss_210[i].result = 1;
                        for (j = 0; j < 2; j++) {
                            if (j != i && lbl_1_bss_210[j].result == 1) {
                                lbl_1_bss_210[i].result = -1;
                                MgActorColAttrSet(lbl_1_bss_210[i].player->actor, 4);
                            }
                        }
                    }
                    if (lbl_1_bss_210[i].result != -1) {
                        omVibrate(lbl_1_bss_208[i], 20, 4, 4);
                    }
                    Hu3DModelShadowReset(lbl_1_bss_210[i].mdlId);
                    lbl_1_bss_F0[i][cell] = 1;
                    lbl_1_bss_210[i].player->omObj->mtnId[0] = lbl_1_bss_210[i].mot[3];
                    CharMotionSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[3]);
                    CharMotionSpeedSet(lbl_1_bss_210[i].charNo, 0.0f);
                    if (lbl_1_bss_210[i].result != -1) {
                        lbl_1_bss_8[i] = fn_1_5CC8(0x663, lbl_1_bss_210[i].mdlId, 1, -1);
                        fn_1_5E60(-1, lbl_1_bss_210[i].mdlId, 1, lbl_1_bss_8[i]);
                        lbl_1_bss_8[i] = -1;
                    }
                }
            }
        }
        else if (lbl_1_bss_210[i].state == -1) {
            cell = fn_1_3A28(i, 1);
            pos.x = lbl_1_data_A0[cell].x;
            pos.z = lbl_1_data_A0[cell].z;
            if (i != 0 && cell != 16) {
                pos.x *= -1.0f;
                pos.z *= -1.0f;
            }
            lbl_1_bss_210[i].player->actor->pos.x = pos.x;
            lbl_1_bss_210[i].player->actor->pos.z = pos.z;
            Hu3DModelScaleSet(lbl_1_bss_210[i].mdlId, lbl_1_bss_210[i].scale, lbl_1_bss_210[i].scale, lbl_1_bss_210[i].scale);
            lbl_1_bss_210[i].scale -= 0.05f;
            if (lbl_1_bss_210[i].scale < 0.0f) {
                lbl_1_bss_210[i].scale = 0.0f;
            }
            if ((lbl_1_bss_210[i].player->actor->colGroundAttr & 0x407F) && lbl_1_bss_210[i].player->actor->pos.y < 0.0f) {
                cell = fn_1_3A28(i, 1);
                if (lbl_1_data_178[cell] == 15) {
                    lbl_1_bss_210[i].unk64 = 1;
                }
                else {
                    lbl_1_bss_210[i].unk64 = 0;
                }
                pos.x = lbl_1_data_A0[lbl_1_data_178[cell]].x;
                pos.z = lbl_1_data_A0[lbl_1_data_178[cell]].z;
                if (i != 0 && cell != 16) {
                    pos.x *= -1.0f;
                    pos.z *= -1.0f;
                }
                pos.y = lbl_1_bss_210[i].player->actor->pos.y;
                if (cell == 16) {
                    pos.y -= -300.0f;
                }
                MgActorPosSetHit(lbl_1_bss_210[i].player, &pos);
                lbl_1_bss_210[i].player->actor->rotY = (lbl_1_data_1C0[lbl_1_data_178[cell]] & 1) ? 180.0f : ((lbl_1_data_1C0[lbl_1_data_178[cell]] & 4) ? -90.0f : ((lbl_1_data_1C0[lbl_1_data_178[cell]] & 8) ? 90.0f : 0.0f));
                lbl_1_bss_20[i] = lbl_1_data_178[cell];
                lbl_1_bss_18[i] = -300.0f;
                if (cell == 16) {
                    lbl_1_bss_18[i] -= -300.0f;
                }
                lbl_1_bss_210[i].state = 1;
                lbl_1_bss_210[i].player->omObj->mtnId[0] = lbl_1_bss_210[i].mot[0];
                CharMotionSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[0]);
                CharMotionSpeedSet(lbl_1_bss_210[i].charNo, 1.0f);
            }
        }
        else if (lbl_1_bss_210[i].state == 1) {
            if (lbl_1_bss_210[i].result == -1) {
                lbl_1_bss_210[i].state = 0;
                MgPlayerDespawn(lbl_1_bss_210[i].player);
                continue;
            }
            if (lbl_1_bss_210[i].player->actor->colGroundAttr & 0x407F) {
                if (lbl_1_bss_210[i].player->actor->colGroundAttr & 1) {
                    pos = lbl_1_data_A0[lbl_1_bss_20[i]];
                    if (i != 0 && lbl_1_bss_20[i] != 17) {
                        pos.x *= -1.0f;
                        pos.z *= -1.0f;
                    }
                    pos.y = -300.0f;
                    if (lbl_1_bss_20[i] == 17) {
                        pos.y -= -300.0f;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_28[i][lbl_1_bss_20[i]], &pos);
                    lbl_1_bss_210[i].state = 0;
                }
                else {
                    limit.x = (lbl_1_bss_20[i] != 17) ? 0.0f : 300.0f;
                    if (lbl_1_bss_210[i].player->actor->pos.y >= limit.x) {
                        pos = lbl_1_data_A0[lbl_1_bss_20[i]];
                        if (i != 0 && lbl_1_bss_20[i] != 17) {
                            pos.x *= -1.0f;
                            pos.z *= -1.0f;
                        }
                        pos.y = -300.0f;
                        if (lbl_1_bss_20[i] == 17) {
                            pos.y -= -300.0f;
                        }
                        Hu3DModelPosSetV(lbl_1_bss_28[i][lbl_1_bss_20[i]], &pos);
                        lbl_1_bss_210[i].state = 0;
                    }
                    else {
                        limit.y = (lbl_1_bss_20[i] != 17) ? -50.0f : 250.0f;
                        pos = lbl_1_data_A0[lbl_1_bss_20[i]];
                        if (i != 0 && lbl_1_bss_20[i] != 17) {
                            pos.x *= -1.0f;
                            pos.z *= -1.0f;
                        }
                        pos.y = lbl_1_bss_18[i];
                        Hu3DModelPosSetV(lbl_1_bss_28[i][lbl_1_bss_20[i]], &pos);
                        lbl_1_bss_18[i] += 10.0f;
                        if (lbl_1_bss_18[i] > limit.y) {
                            lbl_1_bss_18[i] = limit.y;
                        }
                        if (lbl_1_bss_18[i] >= limit.y) {
                            MgPlayerAttrReset(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                            MgPlayerPadSet(lbl_1_bss_210[i].player, 0, 0, PAD_BUTTON_A, 0);
                            omVibrate(lbl_1_bss_208[i], 20, 4, 4);
                            Hu3DModelShadowSet(lbl_1_bss_210[i].mdlId);
                            lbl_1_bss_F0[i][lbl_1_bss_20[i]] = -1;
                            lbl_1_bss_E8[i] = lbl_1_bss_20[i];
                            if (lbl_1_bss_8[i] == -1) {
                                lbl_1_bss_8[i] = fn_1_5CC8(0x663, lbl_1_bss_210[i].mdlId, 1, -1);
                                fn_1_5E60(-1, lbl_1_bss_210[i].mdlId, 1, lbl_1_bss_8[i]);
                            }
                        }
                    }
                }
                if (lbl_1_bss_20[i] == 0 || lbl_1_bss_20[i] == 1) {
                    lbl_1_bss_210[i].area = 0;
                }
                else if (lbl_1_bss_20[i] == 2 || lbl_1_bss_20[i] == 3) {
                    lbl_1_bss_210[i].area = 1;
                }
                else if (lbl_1_bss_20[i] == 4 || lbl_1_bss_20[i] == 5 || lbl_1_bss_20[i] == 6) {
                    lbl_1_bss_210[i].area = 2;
                }
                else if (lbl_1_bss_20[i] == 7 || lbl_1_bss_20[i] == 8) {
                    lbl_1_bss_210[i].area = 3;
                }
                else if (lbl_1_bss_20[i] == 9 || lbl_1_bss_20[i] == 10 || lbl_1_bss_20[i] == 11) {
                    lbl_1_bss_210[i].area = 4;
                }
                else if (lbl_1_bss_20[i] == 12 || lbl_1_bss_20[i] == 13 || lbl_1_bss_20[i] == 14) {
                    lbl_1_bss_210[i].area = 5;
                }
                else {
                    lbl_1_bss_210[i].area = 6;
                }
            }
            else {
                stkX = (lbl_1_data_1C0[lbl_1_bss_20[i]] & 4) ? -40 : ((lbl_1_data_1C0[lbl_1_bss_20[i]] & 8) ? 40 : 0);
                stkY = (lbl_1_data_1C0[lbl_1_bss_20[i]] & 1) ? 40 : ((lbl_1_data_1C0[lbl_1_bss_20[i]] & 2) ? -40 : 0);
                if (i != 0 && lbl_1_bss_20[i] != 17) {
                    stkX *= -1;
                    stkY *= -1;
                }
                limit.z = (lbl_1_bss_20[i] != 17) ? 100.0f : 400.0f;
                if (lbl_1_bss_210[i].player->actor->pos.y < limit.z) {
                    stkX = stkY = 0;
                }
                MgPlayerAttrReset(lbl_1_bss_210[i].player, MGPLAYER_ATTR_COMSTK);
                MgPlayerPadSet(lbl_1_bss_210[i].player, stkX, stkY, 0, PAD_BUTTON_A);
                Hu3DModelScaleSet(lbl_1_bss_210[i].mdlId, lbl_1_bss_210[i].scale, lbl_1_bss_210[i].scale, lbl_1_bss_210[i].scale);
                lbl_1_bss_210[i].scale += 0.05f;
                if (lbl_1_bss_210[i].scale > 1.0f) {
                    lbl_1_bss_210[i].scale = 1.0f;
                }
            }
        }
        if (lbl_1_bss_210[i].unk64) {
            if (i == 0) {
                if (lbl_1_bss_210[i].player->actor->pos.x > 5.0f) {
                    lbl_1_bss_210[i].player->actor->pos.x = 5.0f;
                }
            }
            else if (lbl_1_bss_210[i].player->actor->pos.x < -5.0f) {
                lbl_1_bss_210[i].player->actor->pos.x = -5.0f;
            }
        }
        if (lbl_1_bss_210[i].player->actor->colGroundAttr & 0xBF80) {
            if (lbl_1_bss_210[i].unk14 == 0 && (HuPadStkX[lbl_1_bss_210[i].padNo] != 0 || HuPadStkY[lbl_1_bss_210[i].padNo] != 0)) {
                lbl_1_bss_210[i].player->omObj->mtnId[2] = lbl_1_bss_210[i].mot[2];
                CharMotionShiftSet(lbl_1_bss_210[i].charNo, lbl_1_bss_210[i].mot[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_210[i].unk14 = 1;
            }
        }
        else if (lbl_1_bss_210[i].unk14 == 1) {
            lbl_1_bss_210[i].player->omObj->mtnId[2] = lbl_1_bss_210[i].unk16;
            lbl_1_bss_210[i].unk14 = 0;
            HuPadStkX[lbl_1_bss_210[i].padNo] = 0;
            HuPadStkY[lbl_1_bss_210[i].padNo] = 0;
        }
    }
}

inline s32 fn_1_3A28(s32 playerNo, s32 mode)
{
    HuVecF pos;
    HuVecF cellPos;
    HuVecF dir;
    float dist;
    float range;
    s32 i;
    s32 result;

    result = -1;
    pos = lbl_1_bss_210[playerNo].player->actor->pos;
    pos.y = 0.0f;
    for (i = 0; i < 17; i++) {
        cellPos = lbl_1_data_A0[i];
        if (playerNo != 0) {
            cellPos.x *= -1.0f;
            cellPos.z *= -1.0f;
        }
        cellPos.y = 0.0f;
        PSVECSubtract(&pos, &cellPos, &dir);
        dist = PSVECMag(&dir);
        range = mode ? 100.0f : 60.0f;
        if (dist < range) {
            result = i;
            break;
        }
    }
    return result;
}

void fn_1_3BB8(s32 playerNo)
{
    HuVecF pos;
    s32 i;
    s32 cell;
    s32 flag;

    cell = fn_1_3A28(playerNo, 0);
    for (i = 0; i < 16; i++) {
        pos = lbl_1_data_A0[i];
        if (playerNo != 0) {
            pos.x *= -1.0f;
            pos.z *= -1.0f;
        }
        pos.y = (cell != -1) ? -300.0f : 125.0f;
        Hu3DModelPosSetV(lbl_1_bss_28[playerNo][i], &pos);
    }
    flag = 0;
    cell = fn_1_3A28(0, 0);
    if (cell == 16) {
        flag = 1;
    }
    cell = fn_1_3A28(1, 0);
    if (cell == 16) {
        flag = 1;
    }
    pos = lbl_1_data_A0[16];
    pos.y = flag ? -300.0f : 125.0f;
    Hu3DModelPosSetV(lbl_1_bss_28[0][i], &pos);
    Hu3DModelPosSetV(lbl_1_bss_28[1][i], &pos);
}

void fn_1_408C(void)
{
    s16 mdlId[100];
    s32 num = 0;

    num += fn_1_40F8(&mdlId[num]);
    MgActorColMapInit(mdlId, num, 6);
}

void fn_1_40D8(void)
{
    fn_1_50F8();
}

s32 fn_1_40F8(s16 *mdlId)
{
    HuVecF pos;
    HuVecF rot;
    s16 model;
    s32 i;
    s32 j;
    s32 num;

    num = 0;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelShadowMapSet(model);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0001), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0002), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0004), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0005), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(model, 4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0010), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_88[i].mdlId, HU3D_CAM0);
        if (i < 2) {
            {
                HuVecF tmp = { -175.0f, 300.0f, -1225.0f };
                HuVecF *tmpP = &tmp;
                pos = *tmpP;
            }
            if (i != 0) {
                pos.x *= -1.0f;
            }
        }
        else {
            {
                HuVecF tmp = { 0.0f, 455.0f, -1600.0f };
                HuVecF *tmpP = &tmp;
                pos = *tmpP;
            }
            pos.x = (i == 2) ? -281.0f : 305.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_88[i].mdlId, &pos);
        Hu3DModelShadowSet(lbl_1_bss_88[i].mdlId);
        for (j = 0; j < 3; j++) {
            lbl_1_bss_88[i].mot[j] = Hu3DJointMotion(lbl_1_bss_88[i].mdlId, HuDataSelHeapReadNum(MP7_DATANUM(0x7C0011) + j, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DMotionSet(lbl_1_bss_88[i].mdlId, lbl_1_bss_88[i].mot[0]);
        Hu3DModelAttrSet(lbl_1_bss_88[i].mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_88[i].timer = 0;
    }
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0006), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    *mdlId = model;
    mdlId++;
    num++;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0007), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    *mdlId = model;
    mdlId++;
    num++;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            lbl_1_bss_28[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0009), HU_MEMNUM_OVL, HEAP_MODEL));
            pos = lbl_1_data_A0[j];
            if (i != 0) {
                pos.x *= -1.0f;
                pos.z *= -1.0f;
            }
            pos.y = -300.0f;
            Hu3DModelPosSetV(lbl_1_bss_28[i][j], &pos);
            Hu3DModelScaleSet(lbl_1_bss_28[i][j], 0.7f, 1.0f, 0.7f);
            Hu3DModelCameraSet(lbl_1_bss_28[i][j], HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_28[i][j], HU3D_ATTR_DISPOFF);
            *mdlId = lbl_1_bss_28[i][j];
            mdlId++;
            num++;
            model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C000A), HU_MEMNUM_OVL, HEAP_MODEL));
            pos = lbl_1_data_A0[j];
            if (i != 0) {
                pos.x *= -1.0f;
                pos.z *= -1.0f;
            }
            Hu3DModelPosSetV(model, &pos);
            Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
            Hu3DModelCameraSet(model, HU3D_CAM0);
            Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
            *mdlId = model;
            mdlId++;
            num++;
            if (j != 0 && j != 15) {
                model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C000B), HU_MEMNUM_OVL, HEAP_MODEL));
                pos = lbl_1_data_A0[j];
                {
                    HuVecF tmp = { 0.0f, 0.0f, 0.0f };
                    HuVecF *tmpP = &tmp;
                    rot = *tmpP;
                }
                if (lbl_1_data_1C0[j] & 2) {
                    pos.z += 100.0f;
                }
                else if (lbl_1_data_1C0[j] & 1) {
                    pos.z -= 100.0f;
                    rot.y = 180.0f;
                }
                else if (lbl_1_data_1C0[j] & 4) {
                    pos.x -= 100.0f;
                    rot.y = -90.0f;
                }
                else {
                    pos.x += 100.0f;
                    rot.y = 90.0f;
                }
                if (i != 0) {
                    pos.x *= -1.0f;
                    pos.z *= -1.0f;
                    rot.y += 180.0f;
                }
                Hu3DModelPosSetV(model, &pos);
                Hu3DModelRotSetV(model, &rot);
                Hu3DModelScaleSet(model, 1.2f, 1.0f, 1.0f);
                Hu3DModelCameraSet(model, HU3D_CAM0);
                Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
                *mdlId = model;
                mdlId++;
                num++;
                lbl_1_bss_F0[i][j] = 0;
            }
        }
        if (frandmod(2)) {
            lbl_1_bss_F0[i][0] = -1;
            lbl_1_bss_E8[i] = 0;
        }
        else {
            lbl_1_bss_F0[i][1] = -1;
            lbl_1_bss_E8[i] = 1;
        }
        lbl_1_bss_28[i][16] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0009), HU_MEMNUM_OVL, HEAP_MODEL));
        pos = lbl_1_data_A0[16];
        pos.y = -300.0f;
        Hu3DModelPosSetV(lbl_1_bss_28[i][16], &pos);
        Hu3DModelScaleSet(lbl_1_bss_28[i][16], 0.7f, 1.0f, 0.7f);
        Hu3DModelCameraSet(lbl_1_bss_28[i][16], HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_28[i][16], HU3D_ATTR_DISPOFF);
        *mdlId = lbl_1_bss_28[i][16];
        mdlId++;
        num++;
        lbl_1_bss_28[i][17] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0009), HU_MEMNUM_OVL, HEAP_MODEL));
        pos = lbl_1_data_A0[17];
        pos.y = 0.0f;
        Hu3DModelPosSetV(lbl_1_bss_28[i][17], &pos);
        Hu3DModelScaleSet(lbl_1_bss_28[i][17], 0.7f, 1.0f, 0.7f);
        Hu3DModelCameraSet(lbl_1_bss_28[i][17], HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_28[i][17], HU3D_ATTR_DISPOFF);
        *mdlId = lbl_1_bss_28[i][17];
        mdlId++;
        num++;
    }
    for (i = 0; i < 4; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C000C) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        if (i % 2 == 0) {
            pos = lbl_1_data_A0[0];
        }
        else {
            pos = lbl_1_data_A0[15];
        }
        if (i > 1) {
            pos.x *= -1.0f;
            pos.z *= -1.0f;
        }
        Hu3DModelPosSetV(model, &pos);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelCameraSet(model, HU3D_CAM0);
        Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
        *mdlId = model;
        mdlId++;
        num++;
    }
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C000A), HU_MEMNUM_OVL, HEAP_MODEL));
    {
        HuVecF tmp = { 0.0f, 0.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        pos = *tmpP;
    }
    {
        HuVecF tmp = { 0.0f, 0.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        rot = *tmpP;
    }
    Hu3DModelPosSetV(model, &pos);
    Hu3DModelRotSetV(model, &rot);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    *mdlId = model;
    mdlId++;
    num++;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x7C0008), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(model, 0.0f, 300.0f, -1100.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 0.5f);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    *mdlId = model;
    mdlId++;
    num++;
    return num;
}

void fn_1_50F8(void) { }

void fn_1_50FC(void) { }

void fn_1_5100(s32 playerNo)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    s32 list[3];
    float dist;
    s32 i;
    s32 start;
    s32 num;
    s32 range;
    s32 stkF;
    s32 chaseF;

    if (lbl_1_bss_210[playerNo].state == 0 && lbl_1_bss_70 == -1) {
        fn_1_5CB4(&lbl_1_bss_170[playerNo], 0, 0, 0, 0);
        pos = lbl_1_bss_210[playerNo].player->actor->pos;
        pos.y = 0.0f;
        chaseF = 0;
        stkF = 0;
        if (lbl_1_bss_210[playerNo].player->actor->colGroundAttr & 0x407F) {
            if (lbl_1_bss_170[playerNo].state == 0) {
                if (lbl_1_bss_170[playerNo].comDif == 0) {
                    switch (lbl_1_bss_210[playerNo].area) {
                        case 0:
                            lbl_1_bss_170[playerNo].target = frandmod(2);
                            break;
                        case 1:
                            lbl_1_bss_170[playerNo].target = frandmod(2) + 2;
                            break;
                        case 2:
                            lbl_1_bss_170[playerNo].target = frandmod(3) + 4;
                            break;
                        case 3:
                            lbl_1_bss_170[playerNo].target = frandmod(2) + 7;
                            break;
                        case 4:
                            lbl_1_bss_170[playerNo].target = frandmod(3) + 9;
                            break;
                        case 5:
                            lbl_1_bss_170[playerNo].target = frandmod(3) + 12;
                            break;
                        case 6:
                            lbl_1_bss_170[playerNo].target = 16;
                            break;
                    }
                }
                else if (lbl_1_bss_170[playerNo].routeF == 0) {
                    switch (lbl_1_bss_210[playerNo].area) {
                        case 0:
                            start = 0;
                            range = 2;
                            break;
                        case 1:
                            start = 2;
                            range = 2;
                            break;
                        case 2:
                            start = 4;
                            range = 3;
                            break;
                        case 3:
                            start = 7;
                            range = 2;
                            break;
                        case 4:
                            start = 9;
                            range = 3;
                            break;
                        case 5:
                            start = 12;
                            range = 3;
                            break;
                        case 6:
                            lbl_1_bss_170[playerNo].target = 16;
                            break;
                    }
                    if (lbl_1_bss_210[playerNo].area < 6) {
                        num = 0;
                        if (lbl_1_bss_170[playerNo].comDif != 1) {
                            for (i = 0; i < range; i++) {
                                if (lbl_1_bss_F0[playerNo][start + i] == 0) {
                                    list[num] = i;
                                    num++;
                                }
                            }
                        }
                        if (num) {
                            lbl_1_bss_170[playerNo].target = start + list[frandmod(num)];
                            if (num > 1) {
                                lbl_1_bss_170[playerNo].routeOn = 1;
                            }
                        }
                        else {
                            num = 0;
                            for (i = 0; i < range; i++) {
                                if (lbl_1_bss_F0[playerNo][start + i] != -1 || i + start != lbl_1_bss_E8[playerNo]) {
                                    list[num] = i;
                                    num++;
                                }
                            }
                            lbl_1_bss_170[playerNo].target = start + list[frandmod(num)];
                        }
                        for (i = 0; i < range; i++) {
                            if (lbl_1_bss_F0[playerNo][start + i] == -1 && start + i == lbl_1_bss_E8[playerNo]) {
                                break;
                            }
                        }
                        if (lbl_1_bss_170[playerNo].comDif == 3 && lbl_1_bss_170[playerNo].routeOn) {
                            lbl_1_bss_170[playerNo].route[lbl_1_bss_170[playerNo].routeNum] = start + i;
                            if (++lbl_1_bss_170[playerNo].routeNum == 4) {
                                lbl_1_bss_170[playerNo].routeNum = 3;
                                lbl_1_bss_170[playerNo].routeF = 1;
                                lbl_1_bss_170[playerNo].target = lbl_1_bss_170[playerNo].route[lbl_1_bss_170[playerNo].routeNum];
                                lbl_1_bss_170[playerNo].routeNum--;
                            }
                        }
                    }
                }
                else {
                    lbl_1_bss_170[playerNo].target = lbl_1_bss_170[playerNo].route[lbl_1_bss_170[playerNo].routeNum];
                    lbl_1_bss_170[playerNo].routeNum--;
                    if (lbl_1_bss_170[playerNo].comDif == 3 && lbl_1_bss_170[playerNo].routeNum == 0) {
                        lbl_1_bss_170[playerNo].routeNum = 0;
                        lbl_1_bss_170[playerNo].routeF = 0;
                        lbl_1_bss_170[playerNo].routeOn = 0;
                    }
                }
                lbl_1_bss_170[playerNo].state = 1;
            }
            else {
                if (chaseF == 0) {
                    target = lbl_1_data_A0[lbl_1_bss_170[playerNo].target];
                    if (lbl_1_bss_170[playerNo].target == 1) {
                        target.x += 100.0f;
                        target.z -= 120.0f;
                    }
                    else if (lbl_1_bss_170[playerNo].target == 7) {
                        target.x += 100.0f;
                        target.z += 200.0f;
                    }
                    else if (lbl_1_bss_170[playerNo].target == 8) {
                        target.x += 120.0f;
                    }
                    if (playerNo != 0) {
                        target.x *= -1.0f;
                        target.z *= -1.0f;
                    }
                    target.y = 0.0f;
                    stkF = 1;
                    MgPlayerComStkOn(lbl_1_bss_210[playerNo].player);
                    chaseF = MgActorVecChase(lbl_1_bss_210[playerNo].player, &target, 10.0f, 220.0f);
                }
                if (chaseF) {
                    MgPlayerComStkOff(lbl_1_bss_210[playerNo].player);
                    stkF = 0;
                    target = lbl_1_data_A0[lbl_1_bss_170[playerNo].target];
                    if (playerNo != 0) {
                        target.x *= -1.0f;
                        target.z *= -1.0f;
                    }
                    target.y = 0.0f;
                    PSVECSubtract(&target, &pos, &dir);
                    fn_1_5CB4(&lbl_1_bss_170[playerNo], dir.x, -dir.z, PAD_BUTTON_A, 0);
                    lbl_1_bss_170[playerNo].moveF = 1;
                }
            }
        }
        else if (lbl_1_bss_170[playerNo].moveF) {
            target = lbl_1_data_A0[lbl_1_bss_170[playerNo].target];
            if (playerNo != 0) {
                target.x *= -1.0f;
                target.z *= -1.0f;
            }
            target.y = 0.0f;
            PSVECSubtract(&target, &pos, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 56.0f);
            fn_1_5CB4(&lbl_1_bss_170[playerNo], dir.x, -dir.z, 0, PAD_BUTTON_A);
            PSVECSubtract(&target, &pos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 30.0f) {
                lbl_1_bss_170[playerNo].moveF = 0;
                lbl_1_bss_170[playerNo].state = 0;
            }
        }
        if (!stkF) {
            MgPlayerPadSet(lbl_1_bss_210[playerNo].player, lbl_1_bss_170[playerNo].stkX, lbl_1_bss_170[playerNo].stkY, lbl_1_bss_170[playerNo].btnDown, lbl_1_bss_170[playerNo].btn);
        }
    }
}

void fn_1_5CB4(M746_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}

s32 fn_1_5CC8(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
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
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = min + (s32)(x / scale);
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXPanning(result, pan);
    return result;
}

s32 fn_1_5E60(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo)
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
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    y = pos2d.y;
    vol = min + (s32)(y / scale);
    if (seId == -1) {
        result = seNo;
    }
    else {
        result = HuAudFXPlay(seId);
    }
    HuAudFXVolSet(result, vol);
    return result;
}

void fn_1_5FF8(void)
{
    s32 i;
    s32 motNo;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_88[i].timer == 0) {
            motNo = frandmod(3);
            Hu3DMotionShiftSet(lbl_1_bss_88[i].mdlId, lbl_1_bss_88[i].mot[motNo], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_88[i].timer = (motNo == 0) ? 52 : ((motNo == 1) ? 52 : 32);
        }
        else {
            lbl_1_bss_88[i].timer--;
        }
    }
    HuPrcVSleep();
}

#define SWAP_CELL(x, y)                         \
    lbl_1_data_178[x] = lbl_1_data_178[y];      \
    lbl_1_data_178[a[x]] = b[y];                \
    lbl_1_data_178[y] = a[x];                   \
    lbl_1_data_178[a[y]] = b[x]

void fn_1_6124(void)
{
    s32 grp[3];
    s32 a[18];
    s32 b[18];
    s32 i;

    fn_1_71C0(a, b);
    if (frandmod(2)) {
        lbl_1_data_178[2] = lbl_1_data_178[7];
        lbl_1_data_178[3] = lbl_1_data_178[8];
        lbl_1_data_178[a[2]] = b[7];
        lbl_1_data_178[a[3]] = b[8];
        lbl_1_data_178[7] = a[2];
        lbl_1_data_178[8] = a[3];
        lbl_1_data_178[a[7]] = b[2];
        lbl_1_data_178[a[8]] = b[3];
    }
    fn_1_7294(a, b);
    switch (frandmod(6)) {
        case 0:
            break;
        case 1:
            lbl_1_data_178[9] = lbl_1_data_178[12];
            lbl_1_data_178[10] = lbl_1_data_178[13];
            lbl_1_data_178[11] = lbl_1_data_178[14];
            lbl_1_data_178[a[9]] = b[12];
            lbl_1_data_178[a[10]] = b[13];
            lbl_1_data_178[a[11]] = b[14];
            lbl_1_data_178[12] = a[9];
            lbl_1_data_178[13] = a[10];
            lbl_1_data_178[14] = a[11];
            lbl_1_data_178[a[12]] = b[9];
            lbl_1_data_178[a[13]] = b[10];
            lbl_1_data_178[a[14]] = b[11];
            break;
        case 2:
            lbl_1_data_178[4] = lbl_1_data_178[9];
            lbl_1_data_178[6] = lbl_1_data_178[11];
            lbl_1_data_178[a[4]] = b[9];
            lbl_1_data_178[a[6]] = b[11];
            lbl_1_data_178[9] = a[4];
            lbl_1_data_178[11] = a[6];
            lbl_1_data_178[a[9]] = b[4];
            lbl_1_data_178[a[11]] = b[6];
            break;
        case 3:
            lbl_1_data_178[4] = lbl_1_data_178[9];
            lbl_1_data_178[6] = lbl_1_data_178[11];
            lbl_1_data_178[a[4]] = b[9];
            lbl_1_data_178[a[6]] = b[11];
            lbl_1_data_178[9] = a[4];
            lbl_1_data_178[11] = a[6];
            lbl_1_data_178[a[9]] = b[4];
            lbl_1_data_178[a[11]] = b[6];
            fn_1_7294(a, b);
            lbl_1_data_178[10] = lbl_1_data_178[13];
            lbl_1_data_178[11] = lbl_1_data_178[14];
            lbl_1_data_178[a[10]] = b[13];
            lbl_1_data_178[a[11]] = b[14];
            lbl_1_data_178[13] = a[10];
            lbl_1_data_178[14] = a[11];
            lbl_1_data_178[a[13]] = b[10];
            lbl_1_data_178[a[14]] = b[11];
            break;
        case 4:
            lbl_1_data_178[5] = lbl_1_data_178[13];
            lbl_1_data_178[6] = lbl_1_data_178[14];
            lbl_1_data_178[a[5]] = b[13];
            lbl_1_data_178[a[6]] = b[14];
            lbl_1_data_178[13] = a[5];
            lbl_1_data_178[14] = a[6];
            lbl_1_data_178[a[13]] = b[5];
            lbl_1_data_178[a[14]] = b[6];
            fn_1_7294(a, b);
            lbl_1_data_178[9] = lbl_1_data_178[12];
            lbl_1_data_178[11] = lbl_1_data_178[14];
            lbl_1_data_178[a[9]] = b[12];
            lbl_1_data_178[a[11]] = b[14];
            lbl_1_data_178[12] = a[9];
            lbl_1_data_178[14] = a[11];
            lbl_1_data_178[a[12]] = b[9];
            lbl_1_data_178[a[14]] = b[11];
            break;
        case 5:
            lbl_1_data_178[5] = lbl_1_data_178[13];
            lbl_1_data_178[6] = lbl_1_data_178[14];
            lbl_1_data_178[a[5]] = b[13];
            lbl_1_data_178[a[6]] = b[14];
            lbl_1_data_178[13] = a[5];
            lbl_1_data_178[14] = a[6];
            lbl_1_data_178[a[13]] = b[5];
            lbl_1_data_178[a[14]] = b[6];
            break;
    }
    grp[0] = 0;
    grp[1] = 2;
    grp[2] = 7;
    for (i = 0; i < 3; i++) {
        fn_1_746C(a, b);
        if (frandmod(2)) {
            SWAP_CELL(grp[i], grp[i] + 1);
        }
    }
    grp[0] = 4;
    grp[1] = 9;
    grp[2] = 12;
    for (i = 0; i < 3; i++) {
        fn_1_7294(a, b);
        switch (frandmod(6)) {
            case 0:
                break;
            case 1:
                SWAP_CELL(grp[i] + 1, grp[i] + 2);
                break;
            case 2:
                SWAP_CELL(grp[i], grp[i] + 1);
                break;
            case 3:
                SWAP_CELL(grp[i], grp[i] + 1);
                fn_1_7294(a, b);
                SWAP_CELL(grp[i] + 1, grp[i] + 2);
                break;
            case 4:
                SWAP_CELL(grp[i], grp[i] + 2);
                fn_1_7294(a, b);
                SWAP_CELL(grp[i] + 1, grp[i] + 2);
                break;
            case 5:
                SWAP_CELL(grp[i], grp[i] + 2);
                break;
        }
    }
}

#define COPY_CELL(k)                    \
    a[k] = lbl_1_data_178[k];           \
    b[k] = lbl_1_data_178[lbl_1_data_178[k]]

void fn_1_71C0(s32 *a, s32 *b)
{
    COPY_CELL(2);
    COPY_CELL(3);
    COPY_CELL(7);
    COPY_CELL(8);
}

void fn_1_7294(s32 *a, s32 *b)
{
    COPY_CELL(4);
    COPY_CELL(5);
    COPY_CELL(6);
    COPY_CELL(9);
    COPY_CELL(10);
    COPY_CELL(11);
    COPY_CELL(12);
    COPY_CELL(13);
    COPY_CELL(14);
}

void fn_1_746C(s32 *a, s32 *b)
{
    COPY_CELL(0);
    COPY_CELL(1);
    COPY_CELL(2);
    COPY_CELL(3);
    COPY_CELL(7);
    COPY_CELL(8);
}
