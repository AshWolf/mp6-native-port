#include "REL/m757dll.h"
HUPROCESS *lbl_1_bss_474;
MGTIMER *lbl_1_bss_470;
s16 lbl_1_bss_46C;
HuVecF lbl_1_bss_460;
HuVecF lbl_1_bss_454;
GXColor lbl_1_bss_450;
s32 lbl_1_bss_444[3];
OM_CAMERA_VIEW lbl_1_bss_428;
s16 lbl_1_bss_424;
s16 lbl_1_bss_422;
s16 lbl_1_bss_420;
s16 lbl_1_bss_41E;
s16 lbl_1_bss_41C;
s16 lbl_1_bss_41A;
s16 lbl_1_bss_416[2];
s16 lbl_1_bss_414;
M757_PLAYER lbl_1_bss_204[4];
M757_COM lbl_1_bss_144[4];
M757_CELL lbl_1_bss_24[9];
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;


void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_27C(s16 mode, s16 frameNo);
void fn_1_29C(s16 mode, s16 frameNo);
void fn_1_2BC(s16 mode, s16 frameNo);
void fn_1_2F8(s16 mode, s16 frameNo);
void fn_1_318(s16 mode, s16 frameNo);
void fn_1_34C(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_38C(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_D8, fn_1_27C, fn_1_29C, fn_1_2BC, fn_1_2F8, fn_1_318, fn_1_34C, fn_1_36C, fn_1_38C };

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

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 40.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3C0();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_27C(s16 mode, s16 frameNo)
{
    fn_1_5AC();
}

void fn_1_29C(s16 mode, s16 frameNo)
{
    fn_1_B78();
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    if (fn_1_488()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F8(s16 mode, s16 frameNo)
{
    fn_1_DD4();
}

void fn_1_318(s16 mode, s16 frameNo)
{
    if (fn_1_EA4()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    fn_1_218C();
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    fn_1_2190();
}

void fn_1_38C(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}
