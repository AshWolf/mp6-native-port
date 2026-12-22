#define M791DLL_MAIN
#include "math.h"
#include "REL/m791dll.h"

OMOBJ *lbl_1_bss_70;
s32 lbl_1_bss_6C;
OMOBJ *lbl_1_bss_68;
OMOBJ *lbl_1_bss_48[8];
OMOBJ *lbl_1_bss_28[8];
OMOBJ *lbl_1_bss_8[8];
s32 lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

void fn_1_F4(s16 mode, s16 frameNo);
void fn_1_124(s16 mode, s16 frameNo);
void fn_1_154(s16 mode, s16 frameNo);
void fn_1_1D8(s16 mode, s16 frameNo);
void fn_1_1DC(s16 mode, s16 frameNo);
void fn_1_234(s16 mode, s16 frameNo);
void fn_1_238(s16 mode, s16 frameNo);
void fn_1_23C(s16 mode, s16 frameNo);
void fn_1_240(s16 mode, s16 frameNo);
void fn_1_244(void);

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_F4, fn_1_124, fn_1_154, fn_1_1D8, fn_1_1DC, fn_1_234, fn_1_238, fn_1_23C, fn_1_240 };

void ObjectSetup(void)
{
    lbl_1_bss_0 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    fn_1_244();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F4(s16 mode, s16 frameNo)
{
    OSReport("---------------M790_MINIGAMEDLLSTART--------------------\n");
    MgSeqModeNext();
}

void fn_1_124(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
}

void fn_1_154(s16 mode, s16 frameNo)
{
    M791_MAIN *work = lbl_1_bss_70->data;

    if (0.0f == frameNo) {
        work->streamNo = HuAudBGMPlay(0x40);
    }
}

void fn_1_1D8(s16 mode, s16 frameNo)
{
}

void fn_1_1DC(s16 mode, s16 frameNo)
{
    M791_MAIN *work = lbl_1_bss_70->data;

    if (frameNo == 0) {
        HuAudSStreamFadeOut(work->streamNo, 1000);
        work->streamNo = 0;
    }
}

void fn_1_234(s16 mode, s16 frameNo)
{
}

void fn_1_238(s16 mode, s16 frameNo)
{
}

void fn_1_23C(s16 mode, s16 frameNo)
{
}

void fn_1_240(s16 mode, s16 frameNo)
{
}

void fn_1_244(void)
{
    s32 i = 0;

    for (i = 0; i < 8; i++) {
        fn_1_2CC(i);
    }
    for (i = 0; i < 8; i++) {
        fn_1_3A9C(i);
    }
    for (i = 0; i < 8; i++) {
        fn_1_6D8C(i);
    }
    fn_1_7310();
    fn_1_73BC();
    fn_1_7C88();
}
