#include "REL/nomath.h"
#include "REL/m706Dll.h"
#include "game/gamemes.h"
#include "game/mg/timer.h"

typedef struct M706TimerWork_s {
    s32 unk0;
    s32 boxId[4]; /* 0x04 */
    MGTIMER *timer[4]; /* 0x14 */
    s32 unk24[4];
} M706_TIMERWORK;

void fn_1_FB70(OMOBJ *obj);
void fn_1_FBB4(OMOBJ *obj);
void fn_1_FBEC(OMOBJ *obj);
void fn_1_FD08(OMOBJ *obj);
void fn_1_FD0C(OMOBJ *obj);
void fn_1_FD10(OMOBJ *obj);
s32 fn_1_1FFC(void);
s32 fn_1_206C(void);

extern OMOBJ *lbl_1_bss_AB0;

HuVecF lbl_1_data_14A8[4] = {
    { 72.0f, 220.0f, 0.0f },
    { 504.0f, 220.0f, 0.0f },
    { 72.0f, 421.0f, 0.0f },
    { 504.0f, 421.0f, 0.0f },
};

void fn_1_FAE4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M706_TIMERWORK *work;
    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_FB70);
    lbl_1_bss_AB0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_TIMERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M706_TIMERWORK));
}

void fn_1_FB6C(void)
{
}

void fn_1_FB70(OMOBJ *obj)
{
    fn_1_FBEC(obj);
    fn_1_FD0C(obj);
    obj->objFunc = fn_1_FBB4;
}

void fn_1_FBB4(OMOBJ *obj)
{
    fn_1_FD08(obj);
    fn_1_FD10(obj);
}

void fn_1_FBEC(OMOBJ *obj)
{
    HuVecF *pos;
    s32 i;
    MGTIMER *timer;
    M706_TIMERWORK *work;
    s32 boxId;
    if (fn_1_1FFC()) {
        work = obj->data;
        for (i = 0; i < 4; i++) {
            pos = &lbl_1_data_14A8[i];
            timer = MgTimerCreate(MGTIMER_TYPE_SCORE);
            work->timer[i] = timer;
            MgTimerParamSet(timer, 0, fn_1_206C(), 0);
            MgTimerPosSet(timer, 8.0f + pos->x, 8.0f + pos->y);
            MgScoreBoxDispSet(timer->winGrpId, FALSE);
            timer->winDispF = FALSE;
            boxId = MgScoreBoxCreate(112, 48);
            work->boxId[i] = boxId;
            MgScoreBoxPosSet(boxId, pos->x, pos->y);
            MgScoreBoxCharColorSet(boxId, i);
            MgScoreBoxDispSet(boxId, FALSE);
        }
    }
}

void fn_1_FD08(OMOBJ *obj)
{
}

void fn_1_FD0C(OMOBJ *obj)
{
}

void fn_1_FD10(OMOBJ *obj)
{
}

void fn_1_FD14(void)
{
    s32 i;
    M706_TIMERWORK *work;
    OMOBJ *obj;
    if (fn_1_1FFC()) {
        obj = lbl_1_bss_AB0;
        work = obj->data;
        for (i = 0; i < 4; i++) {
            MgTimerModeOnSet(work->timer[i], MGTIMER_OFFTYPE_FLASH);
            MgScoreBoxDispSet(work->boxId[i], TRUE);
        }
    }
}

void fn_1_FDA4(void)
{
    s32 i;
    MGTIMER *timer;
    OMOBJ *obj;
    M706_TIMERWORK *work;
    if (fn_1_1FFC()) {
        obj = lbl_1_bss_AB0;
        work = obj->data;
        for (i = 0; i < 4; i++) {
            timer = work->timer[i];
            MgTimerModeOffSet(timer);
            timer->flashFlag = 1;
        }
    }
}

s32 fn_1_FE2C(s32 no)
{
    OMOBJ *obj;
    M706_TIMERWORK *work;
    if (fn_1_1FFC()) {
        obj = lbl_1_bss_AB0;
        work = obj->data;
        return MgTimerValueGet(work->timer[no]);
    }
    return 0;
}

BOOL fn_1_FE94(s32 no)
{
    OMOBJ *obj;
    M706_TIMERWORK *work;
    if (fn_1_1FFC()) {
        obj = lbl_1_bss_AB0;
        work = obj->data;
        return MgTimerDoneCheck(work->timer[no]);
    }
    return TRUE;
}

void fn_1_FEFC(s32 no)
{
    MGTIMER *timer;
    OMOBJ *obj;
    M706_TIMERWORK *work;
    if (fn_1_1FFC()) {
        obj = lbl_1_bss_AB0;
        work = obj->data;
        timer = work->timer[no];
        MgTimerModeOffSet(timer);
        timer->flashFlag = 1;
    }
}
