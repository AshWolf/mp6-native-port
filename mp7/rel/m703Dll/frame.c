#include "REL/nomath.h"
#include "REL/m703Dll.h"

void fn_1_8204(OMOBJ *obj);
void fn_1_8350(OMOBJ *obj);

HuVecF lbl_1_data_288[4] = {
    { 86.0f, 60.0f, 0.0f },
    { 490.0f, 60.0f, 0.0f },
    { 86.0f, 421.0f, 0.0f },
    { 490.0f, 421.0f, 0.0f },
};

OMOBJ *lbl_1_bss_C60;

void fn_1_7F44(OMOBJMAN *objman)
{
    lbl_1_bss_C60 = omAddObjEx(objman, 200, 0, 0, -1, fn_1_8204);
    lbl_1_bss_C60->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M703_FRAME), HU_MEMNUM_OVL);
}

void fn_1_7FB0(void)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        MgTimerModeOnSet(work->timer[i], 2);
        MgScoreBoxDispSet(work->scoreBox[i], TRUE);
    }
    MgTimerModeOnSet(work->totalTimer, 0);
    MgTimerPosSet(work->totalTimer, 640.0f, 480.0f);
}

s32 fn_1_8054(void)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    return MgTimerValueGet(work->totalTimer);
}

void fn_1_8090(void)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    MgTimerModeOffSet(work->totalTimer);
}

BOOL fn_1_80CC(void)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    return MgTimerDoneCheck(work->totalTimer);
}

s32 fn_1_8108(s32 playerNo)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    return MgTimerValueGet(work->timer[playerNo]);
}

void fn_1_8154(s32 playerNo)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    MgTimerModeOffSet(work->timer[playerNo]);
    work->timer[playerNo]->flashFlag = 1;
}

BOOL fn_1_81B8(s32 playerNo)
{
    M703_FRAME *work = lbl_1_bss_C60->data;
    return MgTimerDoneCheck(work->timer[playerNo]);
}

void fn_1_8204(OMOBJ *obj)
{
    s32 i;
    HuVecF *pos;
    MGTIMER *timer;
    M703_FRAME *work;
    s32 gid;
    MGTIMER *totalTimer;

    work = obj->data;
    for (i = 0; i < 4; i++) {
        timer = MgTimerCreate(2);
        work->timer[i] = timer;
        MgTimerParamSet(timer, 0, 3600, 0);
        pos = &lbl_1_data_288[i];
        MgTimerPosSet(timer, 24.0f + pos->x, 8.0f + pos->y);
        MgScoreBoxDispSet(timer->winGrpId, FALSE);
        timer->winDispF = FALSE;
        gid = MgScoreBoxCreateChar(140, 48, GwPlayerConf[i].charNo);
        work->scoreBox[i] = gid;
        MgScoreBoxPosSet(gid, pos->x, pos->y);
        MgScoreBoxCharColorSet(gid, i);
        MgScoreBoxDispSet(gid, FALSE);
    }
    totalTimer = MgTimerCreate(2);
    work->totalTimer = totalTimer;
    MgTimerParamSet(totalTimer, 0, 3600, 0);
    obj->objFunc = fn_1_8350;
}

void fn_1_8350(OMOBJ *obj) { }
