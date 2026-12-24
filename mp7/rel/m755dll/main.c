#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

void fn_1_7F4(s16 mode, s16 frameNo);
void fn_1_22C8(s16 mode, s16 frameNo);
void fn_1_2EDC(s16 mode, s16 frameNo);
void fn_1_2F40(s16 mode, s16 frameNo);
void fn_1_3410(s16 mode, s16 frameNo);
void fn_1_35B0(s16 mode, s16 frameNo);
void fn_1_450C(s16 mode, s16 frameNo);
void fn_1_4878(OMOBJ *obj);
void fn_1_8B18(OMOBJ *obj);
void fn_1_66A8(void);
void fn_1_7AA8(void);
void fn_1_9F3C(void);
void fn_1_9DEC(void);
void fn_1_8B1C(s32 team, s32 no);
void fn_1_9158(s32 no);

s16 lbl_1_data_0[2] = { -1, -1 };
s32 lbl_1_data_4 = 18000;
s32 lbl_1_data_8[2] = { 0, 0 };
s32 lbl_1_data_10[2] = { 0, 0 };
s32 lbl_1_data_18[2] = { 0, 0 };
s32 lbl_1_data_20[2] = { 0, 0 };
s32 lbl_1_data_28[2] = { 0, 0 };
s32 lbl_1_data_30[2] = { -1475, -1400 };
s32 lbl_1_data_38[2] = { -100, -100 };
s32 lbl_1_data_40[2] = { 0, 0 };
s32 lbl_1_data_48[2] = { 0, 0 };
s32 lbl_1_data_50[2] = { 0, 0 };
s32 lbl_1_data_58[2] = { 0, 0 };
s32 lbl_1_data_60[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_70[2] = { 3, -800 };
s32 lbl_1_data_78[2] = { -800, -800 };
s32 lbl_1_data_80 = 400;
s32 lbl_1_data_84[2] = { 8, 8 };
s32 lbl_1_data_8C[2] = { 0, 0 };
s32 lbl_1_data_94 = -800;
s32 lbl_1_data_98 = 1200;
s32 lbl_1_data_9C[2] = { 0, 0 };
s32 lbl_1_data_A4[2] = { -400, -400 };
s32 lbl_1_data_AC = -1;
s32 lbl_1_data_B0 = -1;
s32 lbl_1_data_B4 = -1;
s32 lbl_1_data_B8 = -1;
s32 lbl_1_data_BC = -1;
s32 lbl_1_data_C0 = -1;
s32 lbl_1_data_C4[4] = { 0, 0, -800, -800 };
s32 lbl_1_data_D4[2] = { -200, -200 };
s32 lbl_1_data_DC[2] = { 0, 0 };
s32 lbl_1_data_E4[2] = { 0, 0 };
s32 lbl_1_data_EC[6] = { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y, PAD_TRIGGER_L, PAD_TRIGGER_R };
s32 lbl_1_data_104 = -1;
s32 lbl_1_data_108 = -1;
float lbl_1_data_10C = 640.0f;
float lbl_1_data_110 = 480.0f;
float lbl_1_data_114[2] = { 60.0f, 60.0f };
float lbl_1_data_11C[2] = { 225.0f, 255.0f };
float lbl_1_data_124 = 480.0f;
float lbl_1_data_128 = 640.0f;
char *lbl_1_data_16C[3] = { "mg755_all-kuri-null1", "mg755_all-kuri-null2", "mg755_all-kuri-null3" };
char *lbl_1_data_1A4[2] = { "mg755_all-kuri-null8", "mg755_all-kuri-null9" };
char *lbl_1_data_2A0[11] = { "mg755_all-kuri-null10", "mg755_all-kuri-null11", "mg755_all-kuri-null12", "mg755_all-kuri-null13",
    "mg755_all-kuri-null14", "mg755_all-kuri-null15", "mg755_all-kuri-null16", "mg755_all-kuri-null17", "mg755_all-kuri-null18",
    "mg755_all-kuri-null19", "mg755_all-kuri-null20" };
MGSEQ_PARAM lbl_1_data_2CC = { 0, 2, fn_1_7F4, fn_1_22C8, fn_1_2EDC, fn_1_2F40, fn_1_3410, fn_1_35B0, fn_1_450C, NULL, NULL };
unsigned int lbl_1_data_2F4[6] = { MP7_DATANUM(0x00AA0099), MP7_DATANUM(0x00AA009A), MP7_DATANUM(0x00AA008F), MP7_DATANUM(0x00AA000B), MP7_DATANUM(0x00AA0031), 0 };

OMOBJMAN *lbl_1_bss_420;
OMOBJ *lbl_1_bss_41C;
MGTIMER *lbl_1_bss_418;
MGTIMER *lbl_1_bss_414;
s16 lbl_1_bss_40E[3];
s16 lbl_1_bss_3FA[2][5];
s16 lbl_1_bss_3F8;
s16 lbl_1_bss_3F6;
s16 lbl_1_bss_3E8[7];
s16 lbl_1_bss_3E4[2];
s16 lbl_1_bss_3DC[4];
s16 lbl_1_bss_3D8[2];
s16 lbl_1_bss_3D4[2];
s16 lbl_1_bss_3AA[21];
s16 lbl_1_bss_380[21];
s16 lbl_1_bss_356[21];
s16 lbl_1_bss_32C[21];
s16 lbl_1_bss_32A;
s16 lbl_1_bss_326[2];
s16 lbl_1_bss_324;
s16 lbl_1_bss_322;
s16 lbl_1_bss_2F8[21];
s16 lbl_1_bss_2CE[21];
s16 lbl_1_bss_2A4[21];
s16 lbl_1_bss_27A[21];
s16 lbl_1_bss_226[2][21];
s16 lbl_1_bss_1FE[20];
s16 lbl_1_bss_1FC;
s16 lbl_1_bss_1FA;
s16 lbl_1_bss_1D2[20];
s16 lbl_1_bss_1CE[2];
s16 lbl_1_bss_1CC;
s16 lbl_1_bss_1C8[2];
s16 lbl_1_bss_1C4[2];
s16 lbl_1_bss_1C2;
s16 lbl_1_bss_1C0;
s16 lbl_1_bss_1BC[2];
s16 lbl_1_bss_1BA;
s16 lbl_1_bss_1B8;
s16 lbl_1_bss_1B2[3];
s16 lbl_1_bss_1AE[2];
s16 lbl_1_bss_1AA[2];
s16 lbl_1_bss_1A8;
s32 lbl_1_bss_1A0[2];
s32 lbl_1_bss_198[2];
s32 lbl_1_bss_190[2];
s32 lbl_1_bss_184[3];
s32 lbl_1_bss_17C[2];
s32 lbl_1_bss_D4[2][21];
s32 lbl_1_bss_CC[2];
s32 lbl_1_bss_C4[2];
u8 lbl_1_bss_AC[0x18];
HuVecF lbl_1_bss_A0;
HuVecF lbl_1_bss_94;
HuVecF lbl_1_bss_88;
HuVecF lbl_1_bss_7C;
HuVecF lbl_1_bss_70;
HuVecF lbl_1_bss_64;
float lbl_1_bss_60;
float lbl_1_bss_5C;
float lbl_1_bss_58;
float lbl_1_bss_54;
float lbl_1_bss_50;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_48;
s32 lbl_1_bss_44;
s32 lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_2C[2];
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

void ObjectSetup(void)
{
    s16 i;
    HU3D_LIGHTID lightId;

    lbl_1_bss_420 = omInitObjMan(50, 0x2000);
    omGameSysInit(lbl_1_bss_420);
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraCreate(HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 20.0f, 20.0f, 25000.0f, lbl_1_data_10C / lbl_1_data_110);
    lbl_1_bss_A0.x = -800.0f;
    lbl_1_bss_A0.y = 8000.0f;
    lbl_1_bss_A0.z = 0.0f;
    lbl_1_bss_94.x = -800.0f;
    lbl_1_bss_94.y = 8000.0f;
    lbl_1_bss_94.z = 0.0f;
    lbl_1_bss_88.x = 0.0f;
    lbl_1_bss_88.y = 1.0f;
    lbl_1_bss_88.z = 0.0f;
    lbl_1_bss_7C.x = 0.0f;
    lbl_1_bss_7C.y = 1.0f;
    lbl_1_bss_7C.z = 0.0f;
    lbl_1_bss_70.x = -800.1f;
    lbl_1_bss_70.y = 0.0f;
    lbl_1_bss_70.z = -0.1f;
    lbl_1_bss_64.x = -800.1f;
    lbl_1_bss_64.y = 0.0f;
    lbl_1_bss_64.z = -0.1f;
    Hu3DShadowMultiCreate(8.5f, 100.0f, 20000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.5f, 3);
    Hu3DShadowMultiPosSet(&lbl_1_bss_A0, &lbl_1_bss_88, &lbl_1_bss_70, 1);
    Hu3DShadowMultiPosSet(&lbl_1_bss_94, &lbl_1_bss_7C, &lbl_1_bss_64, 2);
    Hu3DShadowMultiColSet(0, 0, 0, 3);
    Hu3DCameraViewportSet(HU3D_CAM0, lbl_1_bss_50, lbl_1_bss_54, lbl_1_data_10C, lbl_1_data_110, 0.0f, 1.0f);
    Hu3DCameraViewportSet(HU3D_CAM1, lbl_1_bss_58, lbl_1_data_124, lbl_1_data_128, lbl_1_bss_5C, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, lbl_1_bss_50, lbl_1_bss_54, lbl_1_data_10C, lbl_1_data_110);
    Hu3DCameraScissorSet(HU3D_CAM1, lbl_1_bss_58, lbl_1_data_124, lbl_1_data_128, lbl_1_bss_5C);
    lbl_1_bss_41C = omAddObjEx(lbl_1_bss_420, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_41C->work[0] = 2;
    for (i = 0; i < 2; i++) {
        CenterM[i].x = 3195.0f;
        CenterM[i].z = 0.0f;
        CenterM[i].y = 150.0f;
        CRotM[i].x = -25.0f;
        CRotM[i].y = -70.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 1586.0f;
    }
    lbl_1_data_4 = GWMgRecordGet(10);
    lbl_1_bss_418 = MgTimerCreate(1);
    MgTimerParamSet(lbl_1_bss_418, 0, 18000, lbl_1_data_4);
    MgTimerPosSet(lbl_1_bss_418, 104.0f, 76.0f);
    lbl_1_bss_414 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_414, 1800, 0, 0);
    MgTimerPosSet(lbl_1_bss_414, 524.0f, 416.0f);
    MgTimerRecordDispOn(lbl_1_bss_418);
    omAddObjEx(lbl_1_bss_420, 0x7FDA, 0, 0, -1, fn_1_8B18);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    omAddObjEx(lbl_1_bss_420, 0x7FDA, 0, 0, -1, fn_1_4878);
    MgSeqCreate(&lbl_1_data_2CC);
}

void fn_1_7F4(s16 mode, s16 frameNo)
{
    s32 found1 = 0;
    s32 found0 = 0;
    s32 idx[7] = { 1, 2, 3, 4, 5, 6, 7 };
    float ofs[7] = { -300.0f, 300.0f, 900.0f, 1500.0f, 2100.0f, 2700.0f, 3300.0f };
    char *hookA[2] = { "m755-hoping-null3", "m755-hoping-null5" };
    char *hookB[2] = { "mg755-hoping-null2", "mg755-hoping_null1" };
    HuVecF pos;
    s32 i;
    s32 j;
    s32 k;
    s32 team;
    ANIMDATA *anim;
    ANIMDATA *anim2;
    ANIMDATA *anim3;

    for (k = 0; k < 4; k++) {
        if (GwPlayerConf[k].grpNo == 0 && found0 == 0) {
            lbl_1_bss_1C4[0] = GwPlayerConf[k].padNo;
            lbl_1_bss_1C8[0] = GwPlayerConf[k].charNo;
            lbl_1_bss_C4[0] = k;
            found0 = 1;
        }
        else if (GwPlayerConf[k].grpNo == 1 && found1 == 0) {
            lbl_1_bss_1C4[1] = GwPlayerConf[k].padNo;
            lbl_1_bss_1C8[1] = GwPlayerConf[k].charNo;
            lbl_1_bss_C4[1] = k;
            found1 = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_40E[i] = CharModelMotListCreate(lbl_1_bss_1C8[i], 4, lbl_1_data_2F4, lbl_1_bss_3FA[i]);
        CharModelVoiceFlagSet(lbl_1_bss_1C8[i], 0);
        CharMotionSet(lbl_1_bss_1C8[i], lbl_1_bss_3FA[i][0]);
        Hu3DModelAttrSet(lbl_1_bss_40E[i], HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(lbl_1_bss_40E[i]);
        Hu3DModelCameraSet(lbl_1_bss_40E[0], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_40E[1], HU3D_CAM1);
    }
    lbl_1_bss_1FC = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85002A), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1FA = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85002B), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_322 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85002C), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 20; i++) {
        if (i == 0) {
            lbl_1_bss_1FE[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85002E), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1D2[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85002D), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(lbl_1_bss_1FE[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_1D2[0], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(lbl_1_bss_1D2[0], 7);
            lbl_1_bss_1B2[0] = Hu3DJointMotion(lbl_1_bss_1FE[0], HuDataSelHeapReadNum(MP7_DATANUM(0x85002F), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1B2[1] = Hu3DJointMotion(lbl_1_bss_1FE[0], HuDataSelHeapReadNum(MP7_DATANUM(0x850030), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1B2[2] = Hu3DJointMotion(lbl_1_bss_1FE[0], HuDataSelHeapReadNum(MP7_DATANUM(0x850031), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_1FE[i] = Hu3DModelLink(lbl_1_bss_1FE[0]);
            lbl_1_bss_1D2[i] = Hu3DModelLink(lbl_1_bss_1D2[0]);
            Hu3DModelLayerSet(lbl_1_bss_1D2[i], 7);
            Hu3DModelAttrSet(lbl_1_bss_1FE[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_1D2[i], HU3D_ATTR_DISPOFF);
        }
        if (i % 2 == 0) {
            Hu3DMotionSet(lbl_1_bss_1FE[i], lbl_1_bss_1B2[2]);
        }
        else {
            Hu3DMotionSet(lbl_1_bss_1FE[i], lbl_1_bss_1B2[1]);
        }
        Hu3DModelAttrSet(lbl_1_bss_1FE[i], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_1FE[i], HU3D_CAM0 | HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_1D2[i], HU3D_CAM0 | HU3D_CAM1);
    }
    for (i = 0; i < 1; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_1FC, lbl_1_data_16C[i], &pos);
        pos.x -= 400.0;
        Hu3DModelPosSetV(lbl_1_bss_1FE[i], &pos);
        Hu3DModelRotSet(lbl_1_bss_1FE[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1FE[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_1D2[i], &pos);
        Hu3DModelAttrReset(lbl_1_bss_1D2[i], HU3D_ATTR_DISPOFF);
    }
    for (j = 0; j < 7; j++) {
        Hu3DModelObjPosGet(lbl_1_bss_1FA, lbl_1_data_1A4[i], &pos);
        pos.x += ofs[j];
        Hu3DModelPosSetV(lbl_1_bss_1FE[idx[j]], &pos);
        Hu3DModelRotSet(lbl_1_bss_1FE[idx[j]], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1FE[idx[j]], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_1D2[idx[j]], &pos);
        Hu3DModelAttrReset(lbl_1_bss_1D2[idx[j]], HU3D_ATTR_DISPOFF);
    }
    for (i = 1; i < 11; i++) {
        if (i % 4 == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_322, lbl_1_data_2A0[i], &pos);
            pos.x += 2400.0;
            Hu3DModelPosSetV(lbl_1_bss_1FE[i + 9], &pos);
            Hu3DModelPosSetV(lbl_1_bss_1D2[i + 9], &pos);
            if (i == 4) {
                Hu3DModelRotSet(lbl_1_bss_1FE[i + 9], 0.0f, -45.0f, 0.0f);
                Hu3DModelRotSet(lbl_1_bss_1D2[i + 9], 0.0f, -45.0f, 0.0f);
                Hu3DMotionSet(lbl_1_bss_1FE[i + 9], lbl_1_bss_1B2[2]);
            }
            else {
                Hu3DModelRotSet(lbl_1_bss_1FE[i + 9], 0.0f, -90.0f, 0.0f);
                Hu3DModelRotSet(lbl_1_bss_1D2[i + 9], 0.0f, -90.0f, 0.0f);
                Hu3DMotionSet(lbl_1_bss_1FE[i + 9], lbl_1_bss_1B2[1]);
            }
            Hu3DModelAttrReset(lbl_1_bss_1FE[i + 9], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_1D2[i + 9], HU3D_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_3F8 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_3F8, 2);
    Hu3DModelAttrSet(lbl_1_bss_3F8, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(lbl_1_bss_3F8);
    lbl_1_bss_32A = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850007), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_32A, 2);
    Hu3DModelShadowSet(lbl_1_bss_32A);
    Hu3DModelAttrSet(lbl_1_bss_32A, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSet(lbl_1_bss_32A, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_1AE[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000A), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1AE[0], 2);
    lbl_1_bss_1AE[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000B), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1AE[1], 2);
    lbl_1_bss_1AA[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1AA[0], 2);
    Hu3DModelPosSet(lbl_1_bss_1AA[0], 2400.0f, 0.0f, 0.0f);
    lbl_1_bss_1AA[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1AA[1], 2);
    Hu3DModelPosSet(lbl_1_bss_1AA[1], 2400.0f, 0.0f, 0.0f);
    lbl_1_bss_1A8 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1A8, 2);
    Hu3DModelPosSet(lbl_1_bss_1A8, 2400.0f, 0.0f, 0.0f);
    if (lbl_1_bss_44 == 0) {
        lbl_1_bss_3F6 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850001), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_3F6, 3);
        Hu3DModelAttrSet(lbl_1_bss_3F6, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(lbl_1_bss_3F6);
        Hu3DModelPosSet(lbl_1_bss_3F6, 2400.0f, 0.0f, 0.0f);
        for (j = 0; j < 2; j++) {
            lbl_1_bss_326[j] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850008), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelLayerSet(lbl_1_bss_326[j], 2);
            Hu3DModelShadowSet(lbl_1_bss_326[j]);
            Hu3DModelAttrSet(lbl_1_bss_326[j], HU3D_MOTATTR_PAUSE);
            Hu3DModelPosSet(lbl_1_bss_326[j], 2400.0f, 0.0f, 0.0f);
        }
        lbl_1_bss_324 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850009), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_324, 2);
        Hu3DModelAttrSet(lbl_1_bss_324, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(lbl_1_bss_324, 2400.0f, 0.0f, 0.0f);
        lbl_1_bss_44 = 1;
    }
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            lbl_1_bss_3E8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850002), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_3E8[i] = Hu3DModelLink(lbl_1_bss_3E8[0]);
        }
        Hu3DModelLayerSet(lbl_1_bss_3E8[i], 4);
        Hu3DModelAttrSet(lbl_1_bss_3E8[i], HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(lbl_1_bss_3E8[i], lbl_1_data_80, lbl_1_bss_10, 0.0f);
        lbl_1_data_80 += 800;
        Hu3DModelCameraSet(lbl_1_bss_3E8[i], HU3D_CAM0 | HU3D_CAM1);
    }
    for (i = 0; i < 21; i++) {
        fn_1_9158(i);
    }
    for (i = 0; i < 21; i++) {
        for (team = 0; team < 2; team++) {
            fn_1_8B1C(team, i);
        }
        Hu3DModelLayerSet(lbl_1_bss_226[0][i], 5);
        Hu3DModelAttrSet(lbl_1_bss_226[0][i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_226[0][i], lbl_1_data_94, lbl_1_bss_48, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_226[1][i], 5);
        Hu3DModelAttrSet(lbl_1_bss_226[1][i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_226[1][i], lbl_1_data_94, lbl_1_bss_48, 0.0f);
        lbl_1_data_94 += 200;
        Hu3DModelCameraSet(lbl_1_bss_226[0][i], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_226[1][i], HU3D_CAM1);
    }
    lbl_1_bss_3DC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850017), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_3DC[1] = Hu3DModelLink(lbl_1_bss_3DC[0]);
    Hu3DModelLayerSet(lbl_1_bss_3DC[0], 6);
    Hu3DModelLayerSet(lbl_1_bss_3DC[1], 6);
    Hu3DModelAttrSet(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C8[i] == 7 || lbl_1_bss_1C8[i] == 11 || lbl_1_bss_1C8[i] == 9) {
            if (i == 0) {
                lbl_1_bss_3E4[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850024), HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                lbl_1_bss_3E4[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850025), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        }
        else if (i == 0) {
            lbl_1_bss_3E4[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85001C), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_3E4[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85001D), HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C8[i] == 7 || lbl_1_bss_1C8[i] == 11 || lbl_1_bss_1C8[i] == 9) {
            Hu3DModelHookSet(lbl_1_bss_3E4[i], hookB[i], lbl_1_bss_40E[i]);
        }
        else {
            Hu3DModelHookSet(lbl_1_bss_3E4[i], hookA[i], lbl_1_bss_40E[i]);
        }
        Hu3DModelPosSet(lbl_1_bss_3E4[i], lbl_1_data_30[i], lbl_1_data_38[i], lbl_1_data_40[i]);
        Hu3DModelLayerSet(lbl_1_bss_3E4[i], 7);
        Hu3DModelRotSet(lbl_1_bss_3E4[i], 0.0f, 90.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_3E4[i], HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(lbl_1_bss_3E4[i]);
    }
    CharEffectLayerSet(7);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x850032), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1C2 = HuSprCreate(anim, 100, 0);
    lbl_1_bss_1C0 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1C0, 0, lbl_1_bss_1C2);
    HuSprPosSet(lbl_1_bss_1C0, 0, 320.0f, 240.0f);
    HuSprScaleSet(lbl_1_bss_1C0, 0, 1.0f, lbl_1_bss_60);
    anim2 = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_bss_1C8[0] + MP7_DATANUM(0xBA0000), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BA = HuSprCreate(anim2, 50, 0);
    lbl_1_bss_1BC[0] = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1BC[0], 0, lbl_1_bss_1BA);
    HuSprPosSet(lbl_1_bss_1BC[0], 0, lbl_1_data_114[0], lbl_1_data_11C[0]);
    HuSprScaleSet(lbl_1_bss_1BC[0], 0, 1.0f, lbl_1_bss_60);
    anim3 = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_bss_1C8[1] + MP7_DATANUM(0xBA0000), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B8 = HuSprCreate(anim3, 50, 0);
    lbl_1_bss_1BC[1] = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1BC[1], 0, lbl_1_bss_1B8);
    HuSprPosSet(lbl_1_bss_1BC[1], 0, lbl_1_data_114[1], lbl_1_data_11C[1]);
    HuSprScaleSet(lbl_1_bss_1BC[1], 0, 1.0f, lbl_1_bss_60);
    Hu3DModelCameraSet(lbl_1_bss_3F8, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_32A, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_3F6, HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1AE[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1AE[1], HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_1AA[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1AA[1], HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_1A8, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_3E4[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_3E4[1], HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_3DC[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_3DC[1], HU3D_CAM1);
    MgSeqModeNext();
}

void fn_1_22C8(s16 mode, s16 frameNo)
{
    s32 i;
    s32 comDif;
    s32 j;

    MgSeqModeChangeOff();
    if (frameNo == 0) {
        lbl_1_bss_1CC = HuAudFXPlay(0x6A1);
    }
    if (frameNo >= 30 && frameNo < 150) {
        for (i = 0; i < 2; i++) {
            CenterM[i].x -= 40.416666666666664;
            CenterM[i].z = 0.0f;
            CenterM[i].y = 150.0f;
            CRotM[i].x = -25.0f;
            CRotM[i].y = -70.0f;
            CRotM[i].z = 0.0f;
            CZoomM[i] = 1586.0f;
        }
    }
    if (frameNo == 150) {
        for (i = 0; i < 2; i++) {
            lbl_1_bss_184[0] = GwPlayerConf[lbl_1_bss_C4[i]].type ? -1 : GwPlayerConf[lbl_1_bss_C4[i]].padNo;
            if (lbl_1_bss_184[0] == -1 && i == 0) {
                lbl_1_bss_1A0[0] = lbl_1_bss_C4[0];
                lbl_1_bss_198[0] = 1;
            }
            else if (lbl_1_bss_184[0] == -1 && i == 1) {
                lbl_1_bss_1A0[1] = lbl_1_bss_C4[1];
                lbl_1_bss_198[1] = 1;
            }
            if (lbl_1_bss_184[0] == -1) {
                comDif = GwPlayerConf[lbl_1_bss_1A0[i]].comDif;
                if (i == 0) {
                    lbl_1_bss_1A0[i] = 0;
                }
                else if (i == 1) {
                    lbl_1_bss_1A0[i] = 1;
                }
            }
            if (comDif == 0) {
                lbl_1_bss_190[i] = 60;
                lbl_1_bss_17C[i] = 3;
            }
            else if (comDif == 1) {
                lbl_1_bss_190[i] = 60;
                lbl_1_bss_17C[i] = 2;
            }
            else if (comDif == 2) {
                lbl_1_bss_190[i] = 20;
                lbl_1_bss_17C[i] = 3;
            }
            else if (comDif == 3) {
                lbl_1_bss_190[i] = 20;
                lbl_1_bss_17C[i] = 1;
            }
        }
        lbl_1_data_20[0] = 1;
    }
    else if (frameNo == 190) {
        lbl_1_bss_2C[0] = 1;
        for (i = 0; i < 2; i++) {
            lbl_1_data_20[0] = 2;
            lbl_1_data_38[i] += 60;
            lbl_1_data_0[i] = 0;
            Hu3DMotionTimeSet(lbl_1_bss_3E4[i], 0.0f);
            CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
    }
    else if (frameNo == 230) {
        lbl_1_bss_2C[0] = 0;
        for (i = 0; i < 2; i++) {
            lbl_1_data_20[0] = 2;
            lbl_1_data_38[i] += 60;
            lbl_1_data_0[i] = 0;
            Hu3DMotionTimeSet(lbl_1_bss_3E4[i], 0.0f);
            CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
    }
    if (frameNo >= 290 && frameNo < 330) {
        for (i = 0; i < 2; i++) {
            CenterM[i].x += 6.375;
            CenterM[i].z = 0.0f;
            CenterM[i].y += 1.25;
            CRotM[i].x -= 0.5;
            CRotM[i].y += 0.75;
            CRotM[i].z = 0.0f;
            CZoomM[i] += 12.85;
        }
    }
    if (frameNo <= 370 && frameNo >= 330) {
        CZoomM[0] -= 18.0;
        CZoomM[1] -= 18.0;
        Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 20.0f, 20.0f, 25000.0f, lbl_1_data_10C / lbl_1_data_110);
        Hu3DCameraViewportSet(HU3D_CAM0, lbl_1_bss_50, lbl_1_bss_54, lbl_1_data_10C, lbl_1_data_110, 0.0f, 1.0f);
        Hu3DCameraViewportSet(HU3D_CAM1, lbl_1_bss_58, lbl_1_data_124, lbl_1_data_128, lbl_1_bss_5C, 0.0f, 1.0f);
        Hu3DCameraScissorSet(HU3D_CAM0, lbl_1_bss_50, lbl_1_bss_54, lbl_1_data_10C, lbl_1_data_110);
        Hu3DCameraScissorSet(HU3D_CAM1, lbl_1_bss_58, lbl_1_data_124, lbl_1_data_128, lbl_1_bss_5C);
        if (lbl_1_data_110 > 238.0f) {
            lbl_1_data_110 -= 6.05;
        }
        if (lbl_1_data_124 > 242.0f) {
            lbl_1_data_124 -= 5.95;
        }
        if (lbl_1_bss_5C < 238.0f) {
            lbl_1_bss_5C += 5.95;
        }
        if (frameNo == 420) {
            for (j = 8; j < 21; j++) {
                Hu3DModelCameraSet(lbl_1_bss_2F8[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_2CE[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_3AA[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_356[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_380[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_32C[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_2A4[j], 0);
                Hu3DModelCameraSet(lbl_1_bss_27A[j], 0);
            }
        }
    }
    if (frameNo >= 370 && frameNo <= 390) {
        lbl_1_bss_60 += 0.05;
        HuSprScaleSet(lbl_1_bss_1C0, 0, 1.0f, lbl_1_bss_60);
        HuSprScaleSet(lbl_1_bss_1BC[0], 0, 1.0f, lbl_1_bss_60);
        HuSprScaleSet(lbl_1_bss_1BC[1], 0, 1.0f, lbl_1_bss_60);
    }
    if (frameNo >= 410) {
        MgSeqModeNext();
        HuAudFXFadeOut(lbl_1_bss_1CC, 1000);
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrSet(lbl_1_bss_3E4[i], HU3D_MOTATTR_LOOP);
        }
    }
}

void fn_1_2EDC(s16 mode, s16 frameNo)
{
    if (lbl_1_data_104 == -1 && frameNo == 0) {
        lbl_1_data_104 = HuAudBGMPlay(61);
        lbl_1_data_20[1] = 1;
    }
}

void fn_1_2F40(s16 mode, s16 frameNo)
{
    s32 i;

    lbl_1_bss_8 = 1;
    MgTimerModeOnSet(lbl_1_bss_418, 0);
    HuSprPosSet(lbl_1_bss_1BC[0], 0, lbl_1_data_114[0], lbl_1_data_11C[0]);
    HuSprPosSet(lbl_1_bss_1BC[1], 0, lbl_1_data_114[1], lbl_1_data_11C[1]);
    if (frameNo == 0) {
        Hu3DModelAttrReset(lbl_1_bss_226[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_226[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_32A, HU3D_MOTATTR_PAUSE);
        HuAudFXPlay(0x69E);
        for (i = 0; i < 2; i++) {
            Hu3DModelPosSet(lbl_1_bss_3DC[i], lbl_1_data_30[i] + 200, lbl_1_data_38[i], lbl_1_data_40[i]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[i], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[i], HU3D_ATTR_DISPOFF);
        }
    }
    if (MgTimerValueGet(lbl_1_bss_418) == 16200) {
        MgTimerModeOnSet(lbl_1_bss_414, 0);
    }
    if (MgTimerDoneCheck(lbl_1_bss_418) == TRUE) {
        MgSeqModeNext();
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_data_30[0] == 3200 && lbl_1_data_30[1] == 3200 && lbl_1_bss_C != 1) {
            MgTimerModeOffSet(lbl_1_bss_418);
            lbl_1_data_108 = frandmod(2);
            lbl_1_data_70[0] = lbl_1_data_108;
            if (lbl_1_data_108 == 2) {
                lbl_1_data_108 = 1;
                lbl_1_data_70[0] = 1;
            }
            lbl_1_bss_C = 1;
            if (lbl_1_bss_198[lbl_1_data_70[0]] == 0 && lbl_1_data_4 > MgTimerValueGet(lbl_1_bss_418) && lbl_1_bss_4 == 0) {
                lbl_1_data_4 = MgTimerValueGet(lbl_1_bss_418);
                MgSeqRecordSet(lbl_1_data_4);
                lbl_1_bss_4 = 1;
            }
            MgSeqModeNext();
        }
        if (lbl_1_data_30[i] == 3200 && lbl_1_data_108 < 0) {
            MgTimerModeOffSet(lbl_1_bss_418);
            lbl_1_data_108 = i;
            lbl_1_data_70[0] = i;
            lbl_1_bss_C = 1;
            if (lbl_1_bss_198[lbl_1_data_70[0]] == 0 && lbl_1_data_4 > MgTimerValueGet(lbl_1_bss_418) && lbl_1_bss_4 == 0) {
                lbl_1_data_4 = MgTimerValueGet(lbl_1_bss_418);
                MgSeqRecordSet(lbl_1_data_4);
                lbl_1_bss_4 = 1;
            }
            MgSeqModeNext();
        }
    }
}

void fn_1_3410(s16 mode, s16 frameNo)
{
    if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[0])) {
        HuAudFXPlay(0x69C);
    }
    if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[1])) {
        HuAudFXPlay(0x69C);
    }
    if (frameNo == 0) {
        MgTimerRecordDispOff(lbl_1_bss_414);
        lbl_1_data_20[0] = 0;
        lbl_1_data_20[1] = 0;
    }
    if (lbl_1_data_108 < 3) {
        lbl_1_bss_CC[0] = lbl_1_data_30[0];
        lbl_1_bss_CC[1] = lbl_1_data_30[1];
        Hu3DModelAttrReset(lbl_1_bss_326[lbl_1_data_70[0]], HU3D_MOTATTR_PAUSE);
        if (lbl_1_bss_3C == 0) {
            HuAudFXPlay(0x69E);
            lbl_1_bss_3C = 1;
        }
    }
    if (lbl_1_data_104 != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & GAMEMES_STAT_FXPLAY)) {
        HuAudSStreamFadeOut(lbl_1_data_104, 1000);
        lbl_1_data_104 = -1;
    }
}

void fn_1_35B0(s16 mode, s16 frameNo)
{
    s32 i;

    lbl_1_data_20[0] = 0;
    lbl_1_data_20[1] = 0;
    if (frameNo >= 0 && frameNo <= 60) {
        if (lbl_1_data_70[0] < 3) {
            HuSprPosSet(lbl_1_bss_1BC[lbl_1_data_70[0]], 0, lbl_1_data_114[lbl_1_data_70[0]], lbl_1_data_11C[lbl_1_data_70[0]]);
        }
        if (frameNo == 0) {
            if (lbl_1_data_70[0] < 3) {
                HuAudFXPlay(0x69D);
                Hu3DMotionTimeSet(lbl_1_bss_3E4[lbl_1_data_70[0]], 0.0f);
                CharMotionShiftSet(lbl_1_bss_1C8[lbl_1_data_70[0]], lbl_1_bss_3FA[lbl_1_data_70[0]][1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                lbl_1_data_0[lbl_1_data_70[0]] = 0;
            }
        }
        else if (frameNo == 1) {
            WipeCreate(2, 0, 60);
            lbl_1_bss_C = 2;
        }
        if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[0])) {
            HuAudFXPlay(0x69C);
        }
        if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[1])) {
            HuAudFXPlay(0x69C);
        }
    }
    else if (frameNo == 61) {
        if (lbl_1_data_70[0] < 3) {
            HuSprGrpKill(lbl_1_bss_1C0);
            HuSprKill(lbl_1_bss_1C2);
            HuSprGrpKill(lbl_1_bss_1BC[0]);
            HuSprKill(lbl_1_bss_1BA);
            HuSprGrpKill(lbl_1_bss_1BC[1]);
            HuSprKill(lbl_1_bss_1B8);
        }
        if (lbl_1_bss_4C == 0) {
            for (i = 0; i <= 1; i++) {
                Hu3DModelHookReset(lbl_1_bss_3E4[i]);
            }
            lbl_1_bss_4C = 1;
            Hu3DModelCameraSet(lbl_1_bss_40E[0], HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_40E[1], HU3D_CAM1);
        }
        if (lbl_1_data_70[0] == 0) {
            Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 20.0f, 20.0f, 25000.0f, 1.2f);
            Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 640.0f, 640.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
            Hu3DCameraScissorSet(HU3D_CAM1, 0, 640, 640, 0);
        }
        else if (lbl_1_data_70[0] == 1) {
            Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 20.0f, 20.0f, 25000.0f, 1.2f);
            Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 0);
            Hu3DCameraScissorSet(HU3D_CAM1, 0, 0, 640, 480);
        }
        if (lbl_1_data_70[0] < 3) {
            for (i = 0; i <= 1; i++) {
                CenterM[i].x = 3375.0f;
                CenterM[i].y = 75.0f;
                CenterM[i].z = 0.0f;
                CRotM[i].x = -21.8125f;
                CRotM[i].y = -70.0f;
                CRotM[i].z = 0.0f;
                CZoomM[i] = 1250.0f;
                Hu3DModelCameraSet(lbl_1_bss_3E4[i], 0);
            }
            if (lbl_1_data_70[0] == 0) {
        if (lbl_1_bss_1C8[0] == 7 || lbl_1_bss_1C8[0] == 11 || lbl_1_bss_1C8[0] == 9) {
            lbl_1_bss_3D8[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850026), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_3D8[0], 2400.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_3D8[0], 7);
            Hu3DModelShadowSet(lbl_1_bss_3D8[0]);
            Hu3DModelCameraSet(lbl_1_bss_3D8[0], HU3D_CAM0);
        }
        else {
            lbl_1_bss_3D8[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850020), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_3D8[0], 2400.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_3D8[0], 7);
            Hu3DModelShadowSet(lbl_1_bss_3D8[0]);
            Hu3DModelCameraSet(lbl_1_bss_3D8[0], HU3D_CAM0);
        }
            }
            else if (lbl_1_data_70[0] == 1) {
        if (lbl_1_bss_1C8[1] == 7 || lbl_1_bss_1C8[1] == 11 || lbl_1_bss_1C8[1] == 9) {
            lbl_1_bss_3D8[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850027), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_3D8[1], 2400.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_3D8[1], 7);
            Hu3DModelShadowSet(lbl_1_bss_3D8[1]);
            Hu3DModelCameraSet(lbl_1_bss_3D8[1], HU3D_CAM1);
        }
        else {
            lbl_1_bss_3D8[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850021), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_3D8[1], 2400.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_3D8[1], 7);
            Hu3DModelShadowSet(lbl_1_bss_3D8[1]);
            Hu3DModelCameraSet(lbl_1_bss_3D8[1], HU3D_CAM1);
        }
            }
            Hu3DModelPosSet(lbl_1_bss_40E[lbl_1_data_70[0]], 3390.0f, 5.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_40E[lbl_1_data_70[0]], 0.0f, -70.0f, 0.0f);
            CharMotionSet(lbl_1_bss_1C8[lbl_1_data_70[0]], CharMotionCreate(lbl_1_bss_1C8[lbl_1_data_70[0]], MP7_DATANUM(0xB00000)));
        }
        if (lbl_1_data_70[0] == 3) {
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(lbl_1_bss_3E4[i], 0);
                Hu3DModelPosSet(lbl_1_bss_40E[i], lbl_1_bss_CC[i], lbl_1_data_38[i], lbl_1_data_40[i]);
                Hu3DModelRotSet(lbl_1_bss_40E[i], 0.0f, -45.0f, 0.0f);
                CharMotionSet(lbl_1_bss_1C8[i], CharMotionCreate(lbl_1_bss_1C8[i], MP7_DATANUM(0xB00000)));
                CenterM[i].x -= 120.0;
            }
    if (lbl_1_bss_1C8[0] == 7 || lbl_1_bss_1C8[0] == 11 || lbl_1_bss_1C8[0] == 9) {
        lbl_1_bss_3D4[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850028), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_3D4[0], 7);
        Hu3DModelShadowSet(lbl_1_bss_3D4[0]);
    }
    else {
        lbl_1_bss_3D4[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850022), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_3D4[0], 7);
        Hu3DModelShadowSet(lbl_1_bss_3D4[0]);
    }
    Hu3DModelPosSet(lbl_1_bss_3D4[0], lbl_1_bss_CC[0] - 200, 0.0f, 0.0f);
    if (lbl_1_bss_1C8[1] == 7 || lbl_1_bss_1C8[1] == 11 || lbl_1_bss_1C8[1] == 9) {
        lbl_1_bss_3D4[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850029), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_3D4[1], 7);
        Hu3DModelShadowSet(lbl_1_bss_3D4[1]);
    }
    else {
        lbl_1_bss_3D4[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850023), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_3D4[1], 7);
        Hu3DModelShadowSet(lbl_1_bss_3D4[1]);
    }
    Hu3DModelPosSet(lbl_1_bss_3D4[1], lbl_1_bss_CC[1] - 200, 0.0f, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_3D4[0], HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_3D4[1], HU3D_CAM1);
        }
    }
    else if (frameNo == 62) {
        WipeCreate(1, 5, 60);
        if (lbl_1_bss_4 == 1) {
            MgTimerRecordSet(lbl_1_bss_418, -1);
        }
    }
    if (lbl_1_bss_4 == 1 && frameNo > 240) {
        MgSeqModeNext();
    }
    else if (lbl_1_bss_4 == 0 && frameNo > 180) {
        MgSeqModeNext();
    }
}

void fn_1_450C(s16 mode, s16 frameNo)
{
    s16 none = -1;
    s32 i;

    if (frameNo == 1) {
        if (lbl_1_data_70[0] == 0) {
            CharFXPlay(lbl_1_bss_1C8[0], 0x1FF);
            CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            for (i = 0; i < 4; i++) {
                if (GwPlayerConf[i].grpNo == 0) {
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(i) & 3].mgCoinBonus = 10;
                    }
                    GMesCreate(4, 3, GwPlayerConf[i].charNo, none, none, none, none, none, none, none);
                }
            }
            HuAudJinglePlay(0x68);
        }
        else if (lbl_1_data_70[0] == 1) {
            CharFXPlay(lbl_1_bss_1C8[1], 0x1FF);
            CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            for (i = 0; i < 4; i++) {
                if (GwPlayerConf[i].grpNo == 1) {
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(i) & 3].mgCoinBonus = 10;
                    }
                    GMesCreate(4, 3, GwPlayerConf[i].charNo, none, none, none, none, none, none, none);
                }
            }
            HuAudJinglePlay(0x68);
        }
        else {
            GMesCreate(2, 2);
            CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            HuAudJinglePlay(0x6A);
        }
        GWMgRecordSet(10, lbl_1_data_4);
    }
}

void fn_1_4878(OMOBJ *obj)
{
    s32 i;
    s32 j;

    if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[0]) && lbl_1_data_20[0] == 1) {
        HuAudFXPlay(0x69C);
    }
    if (0.0f == Hu3DMotionTimeGet(lbl_1_bss_3E4[1]) && lbl_1_data_20[1] == 1) {
        HuAudFXPlay(0x69C);
    }
    if (lbl_1_data_8[0] == 0 && lbl_1_bss_C == 0 && lbl_1_bss_198[0] == 0 && lbl_1_data_0[0] == -1 && MgSeqModeGet() == 5 && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 8)
        && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 4) && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 0x10) && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 1) && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 2) && !(HuPadBtnDown[lbl_1_bss_1C4[0]] & 0x1000)) {
        if ((lbl_1_data_EC[lbl_1_bss_D4[0][lbl_1_data_58[0]]] & 0x40) && (HuPadBtnDown[lbl_1_bss_1C4[0]] & 0x4000)) {
            lbl_1_data_8[0] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_2A4[lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[0] = 1;
            lbl_1_data_8C[0] = 1;
            lbl_1_data_20[0] = 2;
        }
        else if ((lbl_1_data_EC[lbl_1_bss_D4[0][lbl_1_data_58[0]]] & 0x20) && (HuPadBtnDown[lbl_1_bss_1C4[0]] & 0x2000)) {
            lbl_1_data_8[0] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_2A4[lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[0] = 1;
            lbl_1_data_8C[0] = 1;
            lbl_1_data_20[0] = 2;
        }
        else if (HuPadBtnDown[lbl_1_bss_1C4[0]] != 0 && HuPadBtnDown[lbl_1_bss_1C4[0]] != lbl_1_data_EC[lbl_1_bss_D4[0][lbl_1_data_58[0]]]) {
            lbl_1_data_8[0] = 1;
            lbl_1_data_48[0] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            lbl_1_data_20[0] = 2;
        }
        else if (HuPadBtnDown[lbl_1_bss_1C4[0]] & lbl_1_data_EC[lbl_1_bss_D4[0][lbl_1_data_58[0]]]) {
            lbl_1_data_8[0] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_2A4[lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[0] = 1;
            lbl_1_data_8C[0] = 1;
            lbl_1_data_20[0] = 2;
        }
    }
    if (lbl_1_data_8[1] == 0 && lbl_1_bss_C == 0 && lbl_1_bss_198[1] == 0 && lbl_1_data_0[1] == -1 && MgSeqModeGet() == 5 && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 8)
        && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 4) && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 0x10) && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 1) && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 2) && !(HuPadBtnDown[lbl_1_bss_1C4[1]] & 0x1000)) {
        if ((lbl_1_data_EC[lbl_1_bss_D4[1][lbl_1_data_58[1]]] & 0x40) && (HuPadBtnDown[lbl_1_bss_1C4[1]] & 0x4000)) {
            lbl_1_data_8[1] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_27A[lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[1] = 1;
            lbl_1_data_8C[1] = 1;
            lbl_1_data_20[1] = 2;
        }
        else if ((lbl_1_data_EC[lbl_1_bss_D4[1][lbl_1_data_58[1]]] & 0x20) && (HuPadBtnDown[lbl_1_bss_1C4[1]] & 0x2000)) {
            lbl_1_data_8[1] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_27A[lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[1] = 1;
            lbl_1_data_8C[1] = 1;
            lbl_1_data_20[1] = 2;
        }
        else if (HuPadBtnDown[lbl_1_bss_1C4[1]] != 0 && HuPadBtnDown[lbl_1_bss_1C4[1]] != lbl_1_data_EC[lbl_1_bss_D4[1][lbl_1_data_58[1]]]) {
            lbl_1_data_8[1] = 1;
            lbl_1_data_48[1] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            lbl_1_data_20[1] = 2;
        }
        else if (HuPadBtnDown[lbl_1_bss_1C4[1]] & lbl_1_data_EC[lbl_1_bss_D4[1][lbl_1_data_58[1]]]) {
            lbl_1_data_8[1] = 1;
            Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_27A[lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
            Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
            lbl_1_data_10[1] = 1;
            lbl_1_data_8C[1] = 1;
            lbl_1_data_20[1] = 2;
        }
    }
    if (lbl_1_data_8[0] == 0 && lbl_1_bss_C == 0 && lbl_1_bss_198[0] == 1 && lbl_1_data_0[0] == -1 && MgSeqModeGet() == 5) {
        if (lbl_1_data_60[0] == 0) {
            lbl_1_data_60[0] = 1;
        }
        else if (lbl_1_data_60[0] < lbl_1_bss_190[0]) {
            lbl_1_data_60[0]++;
        }
        else if (lbl_1_data_60[0] >= lbl_1_bss_190[0]) {
            i = frandmod(20);
            if (i < 6 || i >= lbl_1_bss_17C[0] + 6) {
                lbl_1_data_8[0] = 1;
                Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_2A4[lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
                Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
                lbl_1_data_10[0] = 1;
                lbl_1_data_8C[0] = 1;
                lbl_1_data_20[0] = 2;
                lbl_1_data_60[0] = 0;
            }
            else {
                lbl_1_data_8[0] = 1;
                lbl_1_data_48[0] = 1;
                Hu3DModelAttrSet(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
                lbl_1_data_20[0] = 2;
                lbl_1_data_60[0] = 20;
            }
        }
    }
    if (lbl_1_data_8[1] == 0 && lbl_1_bss_C == 0 && lbl_1_bss_198[1] == 1 && lbl_1_data_0[1] == -1 && MgSeqModeGet() == 5) {
        if (lbl_1_data_60[1] == 0) {
            lbl_1_data_60[1] = 1;
        }
        else if (lbl_1_data_60[1] < lbl_1_bss_190[1]) {
            lbl_1_data_60[1]++;
        }
        else if (lbl_1_data_60[1] >= lbl_1_bss_190[1]) {
            i = frandmod(20);
            if (i < 6 || i >= lbl_1_bss_17C[1] + 6) {
                lbl_1_data_8[1] = 1;
                Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_27A[lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
                Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
                lbl_1_data_10[1] = 1;
                lbl_1_data_8C[1] = 1;
                lbl_1_data_20[1] = 2;
                lbl_1_data_60[1] = 0;
            }
            else {
                lbl_1_data_8[1] = 1;
                lbl_1_data_48[1] = 1;
                Hu3DModelAttrSet(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
                lbl_1_data_20[1] = 2;
                lbl_1_data_60[1] = 20;
            }
        }
    }
    if (lbl_1_data_8[0] == 1 && Hu3DMotionMotionMaxTimeGet(lbl_1_bss_3E4[0]) == Hu3DMotionTimeGet(lbl_1_bss_3E4[0])) {
        lbl_1_data_0[0] = 0;
        lbl_1_data_8[0]++;
        CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
    if (lbl_1_data_8[1] == 1 && Hu3DMotionMotionMaxTimeGet(lbl_1_bss_3E4[1]) == Hu3DMotionTimeGet(lbl_1_bss_3E4[1])) {
        lbl_1_data_0[1] = 0;
        lbl_1_data_8[1]++;
        CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
    if (lbl_1_data_0[0] >= 0) {
        fn_1_66A8();
        if (lbl_1_data_20[0] == 2) {
            HuAudFXPlay(0x69D);
            lbl_1_data_20[0] = 0;
        }
    }
    if (lbl_1_data_0[1] >= 0) {
        fn_1_7AA8();
        if (lbl_1_data_20[1] == 2) {
            HuAudFXPlay(0x69D);
            lbl_1_data_20[1] = 0;
        }
    }
    if (lbl_1_data_30[0] == 600) {
        if (lbl_1_data_C4[1] != 1) {
            Hu3DModelCameraSet(lbl_1_bss_32A, HU3D_CAM1);
            Hu3DModelCameraSet(lbl_1_bss_3F8, HU3D_CAM1);
            Hu3DModelCameraSet(lbl_1_bss_1CE[0], 0);
        }
        else {
            Hu3DModelCameraSet(lbl_1_bss_32A, 0);
            Hu3DModelCameraSet(lbl_1_bss_3F8, 0);
            Hu3DModelCameraSet(lbl_1_bss_1CE[0], 0);
        }
        lbl_1_data_C4[0] = 1;
    }
    if (lbl_1_data_30[1] == 600) {
        if (lbl_1_data_C4[0] != 1) {
            Hu3DModelCameraSet(lbl_1_bss_32A, HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_3F8, HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_1CE[1], 0);
        }
        else {
            Hu3DModelCameraSet(lbl_1_bss_32A, 0);
            Hu3DModelCameraSet(lbl_1_bss_3F8, 0);
            Hu3DModelCameraSet(lbl_1_bss_1CE[1], 0);
        }
        lbl_1_data_C4[1] = 1;
    }
    if (lbl_1_data_30[0] == 2000 && lbl_1_data_E4[1] != 0) {
        for (j = 0; j < 3; j++) {
            Hu3DModelCameraSet(lbl_1_bss_3E8[j], HU3D_CAM1);
        }
        lbl_1_data_E4[0] = 0;
    }
    else {
        for (j = 0; j < 3; j++) {
            Hu3DModelCameraSet(lbl_1_bss_3E8[j], HU3D_CAM0 | HU3D_CAM1);
        }
    }
    if (lbl_1_data_30[1] == 2000 && lbl_1_data_E4[0] != 0) {
        for (i = 0; i < 3; i++) {
            Hu3DModelCameraSet(lbl_1_bss_3E8[i], HU3D_CAM0);
        }
        lbl_1_data_E4[1] = 0;
    }
    else {
        for (i = 0; i < 3; i++) {
            Hu3DModelCameraSet(lbl_1_bss_3E8[i], HU3D_CAM0 | HU3D_CAM1);
        }
    }
    if (lbl_1_data_30[0] == lbl_1_data_D4[0] && lbl_1_data_30[0] < 3000) {
        Hu3DModelKill(lbl_1_bss_2F8[lbl_1_data_DC[0]]);
        Hu3DModelKill(lbl_1_bss_2A4[lbl_1_data_DC[0]]);
        if (lbl_1_data_DC[0] % 2 == 0) {
            Hu3DModelCameraSet(lbl_1_bss_3AA[lbl_1_data_DC[0]], 0);
        }
        else if (lbl_1_data_DC[0] % 2 == 1) {
            Hu3DModelCameraSet(lbl_1_bss_380[lbl_1_data_DC[0]], 0);
        }
        lbl_1_data_DC[0]++;
        lbl_1_data_D4[0] += 200;
    }
    if (lbl_1_data_30[1] == lbl_1_data_D4[1] && lbl_1_data_30[1] < 3000) {
        Hu3DModelKill(lbl_1_bss_2CE[lbl_1_data_DC[1]]);
        Hu3DModelKill(lbl_1_bss_27A[lbl_1_data_DC[1]]);
        if (lbl_1_data_DC[1] % 2 == 0) {
            Hu3DModelCameraSet(lbl_1_bss_356[lbl_1_data_DC[1]], 0);
        }
        else if (lbl_1_data_DC[1] % 2 == 1) {
            Hu3DModelCameraSet(lbl_1_bss_32C[lbl_1_data_DC[1]], 0);
        }
        lbl_1_data_DC[1]++;
        lbl_1_data_D4[1] += 200;
    }
    if (lbl_1_data_30[0] == lbl_1_data_98 && lbl_1_data_9C[1] != 1) {
        lbl_1_data_9C[0] = 1;
    }
    else {
        Hu3DModelCameraSet(lbl_1_bss_3F6, HU3D_CAM0 | HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_326[0], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_326[1], HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_324, HU3D_CAM0 | HU3D_CAM1);
    }
    if (lbl_1_data_30[1] == lbl_1_data_98 && lbl_1_data_9C[0] != 1) {
        lbl_1_data_9C[1] = 1;
    }
    else {
        Hu3DModelCameraSet(lbl_1_bss_3F6, HU3D_CAM0 | HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_326[1], HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_326[0], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_324, HU3D_CAM0 | HU3D_CAM1);
    }
}

void fn_1_66A8(void)
{
    if (lbl_1_data_30[0] <= 3200 && lbl_1_bss_8 == 1 && 15.0 <= Hu3DMotionTimeGet(lbl_1_bss_3DC[0]) && lbl_1_data_8C[0] == 1 && lbl_1_data_10[0] == 1) {
        lbl_1_data_10[0] = 0;
        lbl_1_data_58[0]++;
    }
    if (lbl_1_data_0[0] >= 0) {
        if (lbl_1_data_0[0] < 30) {
            if (lbl_1_data_48[0] == 1) {
                Hu3DModelAttrReset(lbl_1_bss_2F8[lbl_1_data_58[0]], HU3D_MOTATTR_PAUSE);
                if (lbl_1_data_28[0] == 0) {
                    HuAudFXPlay(0x69F);
                    lbl_1_data_28[0] = 1;
                }
            }
            if (lbl_1_bss_2C[0] == 1) {
                Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0] + 275.0 * sin(M_PI * (90.0 * (lbl_1_data_0[0] / 30.0)) / 180.0),
                    lbl_1_data_38[0] + 110.0 * sin(M_PI * (180.0 * (lbl_1_data_0[0] / 30.0)) / 180.0), lbl_1_data_40[0]);
            }
            else if (lbl_1_bss_C == 1) {
                Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0] + 200.0 * sin(M_PI * (90.0 * (lbl_1_data_0[0] / 30.0)) / 180.0),
                    lbl_1_data_38[0] + 50.0 * sin(M_PI * (180.0 * (lbl_1_data_0[0] / 30.0)) / 180.0), lbl_1_data_40[0]);
            }
            else {
                Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0] + 200.0 * sin(M_PI * (90.0 * (lbl_1_data_0[0] / 30.0)) / 180.0),
                    lbl_1_data_38[0] + 110.0 * sin(M_PI * (180.0 * (lbl_1_data_0[0] / 30.0)) / 180.0), lbl_1_data_40[0]);
            }
            CenterM[0].x += 7.0;
            if (lbl_1_data_48[0] == 0 && lbl_1_bss_8 == 1) {
                lbl_1_data_114[0] += 0.6;
            }
            if (lbl_1_data_48[0] == 1 && lbl_1_data_0[0] == 15) {
                CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            }
        }
        lbl_1_data_0[0]++;
        if (lbl_1_data_0[0] >= 30) {
            if (lbl_1_data_48[0] == 0) {
                if (lbl_1_bss_2C[0] == 1) {
                    lbl_1_data_30[0] += 275;
                }
                else {
                    lbl_1_data_30[0] += 200;
                }
                CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0], lbl_1_data_38[0], lbl_1_data_40[0]);
                if (lbl_1_data_30[0] >= -800) {
                    Hu3DMotionTimeSet(lbl_1_bss_3E4[0], 30.0f);
                    Hu3DModelAttrReset(lbl_1_bss_3E4[0], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
                    if (lbl_1_data_30[0] < 3200) {
                        Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
                        Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
                        Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
                    }
                    if (lbl_1_bss_8 == 1) {
                        lbl_1_data_114[0] += 2.0;
                        lbl_1_bss_A0.x += 200.0;
                        lbl_1_bss_A0.y = 8000.0f;
                        lbl_1_bss_A0.z = -200.0f;
                        lbl_1_bss_88.x = 0.0f;
                        lbl_1_bss_88.y = 1.0f;
                        lbl_1_bss_88.z = 0.0f;
                        lbl_1_bss_70.x += 200.0;
                        lbl_1_bss_70.y = 0.0f;
                        lbl_1_bss_70.z = -0.1f;
                        Hu3DShadowMultiPosSet(&lbl_1_bss_A0, &lbl_1_bss_88, &lbl_1_bss_70, 1);
                    }
                    CenterM[0].x -= 10.0;
                }
                lbl_1_data_0[0] = -1;
                lbl_1_data_8[0] = 0;
                lbl_1_data_20[0] = 1;
                if (lbl_1_data_30[0] >= lbl_1_data_A4[0] && lbl_1_data_8C[0] == 1 && lbl_1_data_84[0] < 21) {
                    fn_1_9DEC();
                }
                if (lbl_1_data_8C[0] == 1) {
                    lbl_1_data_8C[0] = 0;
                }
            }
            else {
                if (lbl_1_data_18[0] == 0) {
                    CharFXPlay(lbl_1_bss_1C8[0], 0x1FE);
                    lbl_1_data_18[0] = 1;
                }
                if (lbl_1_data_0[0] >= 150) {
                    lbl_1_data_28[0] = 0;
                    lbl_1_data_18[0] = 0;
                    lbl_1_data_50[0] = 0;
                    lbl_1_data_48[0] = 0;
                    lbl_1_data_38[0] = 20;
                    Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0], lbl_1_data_38[0], lbl_1_data_40[0]);
                    Hu3DMotionTimeSet(lbl_1_bss_3E4[0], 0.0f);
                    Hu3DModelAttrReset(lbl_1_bss_3E4[0], HU3D_MOTATTR_PAUSE);
                    lbl_1_data_0[0] = -1;
                    lbl_1_data_8[0] = 0;
                    Hu3DModelAttrReset(lbl_1_bss_2F8[lbl_1_data_58[0]], HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(lbl_1_bss_2F8[lbl_1_data_58[0]], 0.0f);
                    Hu3DModelAttrSet(lbl_1_bss_2F8[lbl_1_data_58[0]], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(lbl_1_bss_226[0][lbl_1_data_58[0]], HU3D_ATTR_DISPOFF);
                    if (lbl_1_data_30[0] < 3200) {
                        Hu3DModelPosSet(lbl_1_bss_3DC[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0], lbl_1_data_40[0]);
                        Hu3DMotionTimeSet(lbl_1_bss_3DC[0], 0.0f);
                        Hu3DModelAttrReset(lbl_1_bss_3DC[0], HU3D_ATTR_DISPOFF);
                    }
                    lbl_1_bss_34 = 0;
                }
                else if (lbl_1_data_0[0] < 90) {
                    lbl_1_data_50[0] -= 40;
                    Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0] + 200, lbl_1_data_38[0] + lbl_1_data_50[0], lbl_1_data_40[0]);
                    if (lbl_1_bss_198[0] == 0 && lbl_1_data_0[0] < 60) {
                        omVibrate(lbl_1_bss_C4[0], 20, 7, 3);
                    }
                }
                else if (lbl_1_data_0[0] == 120) {
                    Hu3DModelShadowDispOn(lbl_1_bss_3E4[0]);
                    lbl_1_data_20[0] = 1;
                    lbl_1_data_50[0] = 0;
                    lbl_1_data_38[0] = 900;
                    Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0], lbl_1_data_38[0], lbl_1_data_40[0]);
                    if (MgSeqModeGet() == 5) {
                        CenterM[0].x += 3.0;
                    }
                }
                else if (lbl_1_data_0[0] >= 89 && lbl_1_data_0[0] <= 119) {
                    Hu3DModelShadowDispOff(lbl_1_bss_3E4[0]);
                    CharMotionShiftSet(lbl_1_bss_1C8[0], lbl_1_bss_3FA[0][0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                    Hu3DModelAttrSet(lbl_1_bss_2F8[lbl_1_data_58[0]], HU3D_MOTATTR_REV);
                    CenterM[0].x -= 7.0;
                }
                else if (lbl_1_data_0[0] > 120 && lbl_1_data_0[0] < 150) {
                    lbl_1_data_50[0] -= 30;
                    Hu3DModelPosSet(lbl_1_bss_3E4[0], lbl_1_data_30[0], lbl_1_data_38[0] + lbl_1_data_50[0], lbl_1_data_40[0]);
                }
            }
        }
    }
}

void fn_1_7AA8(void)
{
    if (lbl_1_data_30[1] <= 3200 && lbl_1_bss_8 == 1 && 15.0 <= Hu3DMotionTimeGet(lbl_1_bss_3DC[1]) && lbl_1_data_8C[1] == 1 && lbl_1_data_10[1] == 1) {
        lbl_1_data_10[1] = 0;
        lbl_1_data_58[1]++;
    }
    if (lbl_1_data_0[1] >= 0) {
        if (lbl_1_data_0[1] < 30) {
            if (lbl_1_data_48[1] == 1) {
                Hu3DModelAttrReset(lbl_1_bss_2CE[lbl_1_data_58[1]], HU3D_MOTATTR_PAUSE);
                if (lbl_1_data_28[1] == 0) {
                    HuAudFXPlay(0x69F);
                    lbl_1_data_28[1] = 1;
                }
            }
            Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1] + 200.0 * sin(M_PI * (90.0 * (lbl_1_data_0[1] / 30.0)) / 180.0),
                lbl_1_data_38[1] + 110.0 * sin(M_PI * (180.0 * (lbl_1_data_0[1] / 30.0)) / 180.0), lbl_1_data_40[1]);
            CenterM[1].x += 7.0;
            if (lbl_1_data_48[1] == 0 && lbl_1_bss_8 == 1) {
                lbl_1_data_114[1] += 0.6;
            }
            if (lbl_1_data_48[1] == 1 && lbl_1_data_0[1] == 15) {
                CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            }
        }
        lbl_1_data_0[1]++;
        if (lbl_1_data_0[1] >= 30) {
            if (lbl_1_data_48[1] == 0) {
                lbl_1_data_30[1] += 200;
                CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                lbl_1_data_0[1] = -1;
                lbl_1_data_8[1] = 0;
                if (lbl_1_data_30[1] >= -800) {
                    Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1], lbl_1_data_38[1], lbl_1_data_40[1]);
                    Hu3DMotionTimeSet(lbl_1_bss_3E4[1], 30.0f);
                    Hu3DModelAttrReset(lbl_1_bss_3E4[1], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
                    if (lbl_1_data_30[1] < 3200) {
                        Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
                        Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
                        Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
                    }
                    CenterM[1].x -= 10.0;
                    lbl_1_data_20[1] = 1;
                    if (lbl_1_bss_8 == 1) {
                        lbl_1_data_114[1] += 2.0;
                        lbl_1_bss_94.x += 200.0;
                        lbl_1_bss_94.y = 8000.0f;
                        lbl_1_bss_94.z = -200.0f;
                        lbl_1_bss_88.x = 0.0f;
                        lbl_1_bss_88.y = 1.0f;
                        lbl_1_bss_88.z = 0.0f;
                        lbl_1_bss_64.x += 200.0;
                        lbl_1_bss_64.y = 0.0f;
                        lbl_1_bss_64.z = -0.1f;
                        Hu3DShadowMultiPosSet(&lbl_1_bss_94, &lbl_1_bss_88, &lbl_1_bss_64, 2);
                    }
                    if (lbl_1_data_30[1] >= lbl_1_data_A4[1] && lbl_1_data_8C[1] == 1 && lbl_1_data_84[1] < 21) {
                        fn_1_9F3C();
                    }
                    if (lbl_1_data_8C[1] == 1) {
                        lbl_1_data_8C[1] = 0;
                    }
                }
            }
            else {
                if (lbl_1_data_18[1] == 0) {
                    CharFXPlay(lbl_1_bss_1C8[1], 0x1FE);
                    lbl_1_data_18[1] = 1;
                }
                if (lbl_1_data_0[1] >= 150) {
                    lbl_1_data_28[1] = 0;
                    lbl_1_data_18[1] = 0;
                    lbl_1_data_0[1] = -1;
                    lbl_1_data_8[1] = 0;
                    lbl_1_data_50[1] = 0;
                    lbl_1_data_48[1] = 0;
                    lbl_1_data_38[1] = 20;
                    Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1], lbl_1_data_38[1], lbl_1_data_40[1]);
                    Hu3DMotionTimeSet(lbl_1_bss_3E4[1], 0.0f);
                    Hu3DModelAttrReset(lbl_1_bss_3E4[1], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(lbl_1_bss_2CE[lbl_1_data_58[1]], HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(lbl_1_bss_2CE[lbl_1_data_58[1]], 0.0f);
                    Hu3DModelAttrSet(lbl_1_bss_2CE[lbl_1_data_58[1]], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(lbl_1_bss_226[1][lbl_1_data_58[1]], HU3D_ATTR_DISPOFF);
                    if (lbl_1_data_30[1] < 3200) {
                        Hu3DModelPosSet(lbl_1_bss_3DC[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1], lbl_1_data_40[1]);
                        Hu3DMotionTimeSet(lbl_1_bss_3DC[1], 0.0f);
                        Hu3DModelAttrReset(lbl_1_bss_3DC[1], HU3D_ATTR_DISPOFF);
                    }
                    lbl_1_bss_38 = 0;
                }
                else if (lbl_1_data_0[1] < 90) {
                    lbl_1_data_50[1] -= 40;
                    Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1] + 200, lbl_1_data_38[1] + lbl_1_data_50[1], lbl_1_data_40[1]);
                    if (lbl_1_bss_198[1] == 0 && lbl_1_data_0[1] < 60) {
                        omVibrate(lbl_1_bss_C4[1], 20, 7, 3);
                    }
                }
                else if (lbl_1_data_0[1] == 120) {
                    Hu3DModelShadowDispOn(lbl_1_bss_3E4[1]);
                    lbl_1_data_20[1] = 1;
                    lbl_1_data_50[1] = 0;
                    lbl_1_data_38[1] = 900;
                    Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1], lbl_1_data_38[1], lbl_1_data_40[1]);
                    if (MgSeqModeGet() == 5) {
                        CenterM[1].x += 3.0;
                    }
                }
                else if (lbl_1_data_0[1] >= 89 && lbl_1_data_0[1] <= 119) {
                    Hu3DModelShadowDispOff(lbl_1_bss_3E4[1]);
                    CharMotionShiftSet(lbl_1_bss_1C8[1], lbl_1_bss_3FA[1][0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                    Hu3DModelAttrSet(lbl_1_bss_2CE[lbl_1_data_58[1]], HU3D_MOTATTR_REV);
                    CenterM[1].x -= 7.0;
                }
                else if (lbl_1_data_0[1] > 120 && lbl_1_data_0[1] < 150) {
                    lbl_1_data_50[1] -= 30;
                    Hu3DModelPosSet(lbl_1_bss_3E4[1], lbl_1_data_30[1], lbl_1_data_38[1] + lbl_1_data_50[1], lbl_1_data_40[1]);
                }
            }
        }
    }
}

#pragma auto_inline on
void fn_1_8A78(HU3D_MODELID mdlId, s32 no)
{
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, lbl_1_data_78[no], 1.0f, 0.0f);
}

void fn_1_8B18(OMOBJ *obj)
{
}

void fn_1_8B1C(s32 team, s32 no)
{
    s32 type = frandmod(6);

    if (type == 0) {
        if (lbl_1_bss_14 == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85000F), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_AC = team;
            lbl_1_bss_14 = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_AC][lbl_1_bss_14]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
    else if (type == 1) {
        if (lbl_1_bss_18 == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850010), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_B0 = team;
            lbl_1_bss_18 = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_B0][lbl_1_bss_18]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
    else if (type == 2) {
        if (lbl_1_bss_1C == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850013), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_B4 = team;
            lbl_1_bss_1C = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_B4][lbl_1_bss_1C]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
    else if (type == 3) {
        if (lbl_1_bss_20 == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850014), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_B8 = team;
            lbl_1_bss_20 = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_B8][lbl_1_bss_20]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
    else if (type == 4) {
        if (lbl_1_bss_24 == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850011), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_BC = team;
            lbl_1_bss_24 = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_BC][lbl_1_bss_24]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
    else if (type == 5) {
        if (lbl_1_bss_28 == 0) {
            lbl_1_bss_226[team][no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850012), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D4[team][no] = type;
            lbl_1_data_C0 = team;
            lbl_1_bss_28 = no;
        }
        else {
            lbl_1_bss_226[team][no] = Hu3DModelLink(lbl_1_bss_226[lbl_1_data_C0][lbl_1_bss_28]);
            lbl_1_bss_D4[team][no] = type;
        }
    }
}

void fn_1_9158(s32 no)
{
    if (lbl_1_bss_8 == 0) {
        lbl_1_bss_2F8[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850015), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_2F8[no], HU3D_MOTATTR_PAUSE);
        lbl_1_bss_2CE[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850016), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_2CE[no], HU3D_MOTATTR_PAUSE);
        if (no == 0) {
            lbl_1_bss_3AA[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850003), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_356[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850005), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_3AA[no], lbl_1_data_78[0], lbl_1_bss_48, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_356[no], lbl_1_data_78[1], lbl_1_bss_48, 0.0f);
        }
        else if (no == 1) {
            lbl_1_bss_380[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850004), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_32C[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850006), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(lbl_1_bss_380[no], lbl_1_data_78[0], lbl_1_bss_48, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_32C[no], lbl_1_data_78[1], lbl_1_bss_48, 0.0f);
        }
        else if (no % 2 == 0) {
            lbl_1_bss_3AA[no] = Hu3DModelLink(lbl_1_bss_3AA[0]);
            lbl_1_bss_356[no] = Hu3DModelLink(lbl_1_bss_356[0]);
            Hu3DModelPosSet(lbl_1_bss_3AA[no], lbl_1_data_78[0], lbl_1_bss_48, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_356[no], lbl_1_data_78[1], lbl_1_bss_48, 0.0f);
        }
        else if (no % 2 != 0) {
            lbl_1_bss_380[no] = Hu3DModelLink(lbl_1_bss_380[1]);
            lbl_1_bss_32C[no] = Hu3DModelLink(lbl_1_bss_32C[1]);
            Hu3DModelPosSet(lbl_1_bss_380[no], lbl_1_data_78[0], lbl_1_bss_48, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_32C[no], lbl_1_data_78[1], lbl_1_bss_48, 0.0f);
        }
        Hu3DModelLayerSet(lbl_1_bss_3AA[no], 4);
        Hu3DModelAttrSet(lbl_1_bss_3AA[no], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_356[no], 4);
        Hu3DModelAttrSet(lbl_1_bss_356[no], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_380[no], 4);
        Hu3DModelAttrSet(lbl_1_bss_380[no], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_32C[no], 4);
        Hu3DModelAttrSet(lbl_1_bss_32C[no], HU3D_MOTATTR_LOOP);
        lbl_1_bss_2A4[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85001A), HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_27A[no] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x85001B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelShadowMapSet(lbl_1_bss_2A4[no]);
        Hu3DModelShadowMapSet(lbl_1_bss_27A[no]);
        if (lbl_1_bss_40 == 0) {
            lbl_1_bss_1CE[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850018), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1CE[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x850019), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelLayerSet(lbl_1_bss_1CE[0], 5);
            Hu3DModelLayerSet(lbl_1_bss_1CE[1], 5);
            Hu3DModelShadowMapSet(lbl_1_bss_1CE[0]);
            Hu3DModelShadowMapSet(lbl_1_bss_1CE[1]);
            Hu3DModelCameraSet(lbl_1_bss_1CE[0], HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_1CE[1], HU3D_CAM1);
            lbl_1_bss_40 = 1;
            Hu3DModelPosSet(lbl_1_bss_1CE[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_1CE[1], 0.0f, 0.0f, 0.0f);
        }
        fn_1_8A78(lbl_1_bss_2A4[no], 0);
        fn_1_8A78(lbl_1_bss_27A[no], 1);
        Hu3DModelPosSet(lbl_1_bss_2F8[no], lbl_1_data_78[0], lbl_1_bss_48, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_2CE[no], lbl_1_data_78[1], lbl_1_bss_48, 0.0f);
        lbl_1_data_78[0] += 200;
        lbl_1_data_78[1] += 200;
        Hu3DModelCameraSet(lbl_1_bss_2F8[no], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_2CE[no], HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_2A4[no], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_27A[no], HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_3AA[no], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_356[no], HU3D_CAM1);
        Hu3DModelCameraSet(lbl_1_bss_380[no], HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_32C[no], HU3D_CAM1);
    }
}

void fn_1_9DEC(void)
{
    if (lbl_1_data_84[0] % 2 == 0) {
        Hu3DModelCameraSet(lbl_1_bss_3AA[lbl_1_data_84[0]], HU3D_CAM0);
    }
    else if (lbl_1_data_84[0] % 2 != 0) {
        Hu3DModelCameraSet(lbl_1_bss_380[lbl_1_data_84[0]], HU3D_CAM0);
    }
    lbl_1_data_78[0] += 200;
    Hu3DModelCameraSet(lbl_1_bss_2F8[lbl_1_data_84[0]], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_2A4[lbl_1_data_84[0]], HU3D_CAM0);
    lbl_1_data_8C[0] = 0;
    lbl_1_data_84[0]++;
}

void fn_1_9F3C(void)
{
    if (lbl_1_data_84[1] % 2 == 0) {
        Hu3DModelCameraSet(lbl_1_bss_356[lbl_1_data_84[1]], HU3D_CAM1);
    }
    else if (lbl_1_data_84[1] % 2 != 0) {
        Hu3DModelCameraSet(lbl_1_bss_32C[lbl_1_data_84[1]], HU3D_CAM1);
    }
    lbl_1_data_78[1] += 200;
    Hu3DModelCameraSet(lbl_1_bss_2CE[lbl_1_data_84[1]], HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_27A[lbl_1_data_84[1]], HU3D_CAM1);
    lbl_1_data_8C[1] = 0;
    lbl_1_data_84[1]++;
}
