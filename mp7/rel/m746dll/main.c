#include "REL/m746dll.h"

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

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_D8, fn_1_27C, fn_1_29C, fn_1_2BC, fn_1_2F8, fn_1_318, fn_1_34C, fn_1_36C, fn_1_38C };

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 7500.0f, 1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3C4();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_27C(s16 mode, s16 frameNo)
{
    fn_1_638();
}

void fn_1_29C(s16 mode, s16 frameNo)
{
    fn_1_73C();
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    if (fn_1_4A0()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F8(s16 mode, s16 frameNo)
{
    fn_1_850();
}

void fn_1_318(s16 mode, s16 frameNo)
{
    if (fn_1_AE8()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    fn_1_1370();
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    fn_1_1374();
}

void fn_1_38C(s16 mode, s16 frameNo)
{
    fn_1_1378();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}
