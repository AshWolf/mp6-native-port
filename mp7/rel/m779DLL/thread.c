#include "REL/m779DLL.h"

/* ---- thread.cpp (the OS thread with its own stack) and timer.cpp ---- */

const char lbl_1_rodata_D20[0x38] = "$Id: thread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

u8 lbl_1_bss_F10;

M779_OSTHREAD *fn_1_2A218(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_139EC(words * 4);
    th->stack = stack;
    fn_1_2A31C(th, func, arg, stack, words, prio, attr);
    return th;
}

M779_OSTHREAD *fn_1_2A2A0(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_2A31C(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_2A31C(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_2A60C(stack, words);
    fn_1_2A598(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M779_OSTHREAD *fn_1_2A3E0(M779_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_F10) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_2A4F8(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_13AD0(th->stack);
        if (del > 0) {
            fn_1_13A6C(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_2A4F8(M779_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_2A598(end, 1)) {
        OSPanic("thread.cpp", 133, "stack overflow\n");
    }
    p = end;
    base = (u32 *)th->thread.stackBase;
    while (p < base && *p == 0xDEADBABE) {
        p++;
    }
    return (u8 *)p - (u8 *)end;
}

/* Mode 0 writes the 32-byte guard at the stack's end, mode 1 checks it (TRUE if broken). */
BOOL fn_1_2A598(u32 *stack, s32 mode)
{
    u32 *end = (u32 *)((u8 *)stack + 0x20);
    switch (mode) {
        case 0:
            while (stack != end) {
                *stack++ = 0xDEADBABE;
            }
            break;
        case 1:
            while (stack != end) {
                if (*stack++ != 0xDEADBABE) {
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

void fn_1_2A60C(u32 *stack, u32 words)
{
    if (lbl_1_bss_F10) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

const char lbl_1_rodata_D68[0x36] = "$Id: timer.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

M779_TIMER *fn_1_2A658(M779_TIMER *timer, s32 type)
{
    switch (type) {
        case 0:
            timer->timer = MgTimerCreate(0);
            break;
        case 1:
            timer->timer = MgTimerCreate(1);
            break;
        case 2:
            timer->timer = MgTimerCreate(2);
            break;
    }
    fn_1_2A7FC(timer, 2, 0);
    return timer;
}

M779_TIMER *fn_1_2A6F0(M779_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_13A6C(timer);
        }
    }
    return timer;
}

void fn_1_2A744(M779_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_2A78C(M779_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_2A7BC(M779_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_DA0[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_DC4[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_2A7FC(M779_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_DA0[timer->timer->type][x];
    float posY = lbl_1_rodata_DC4[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_2A8AC(M779_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_2A8EC(M779_TIMER *timer, s32 offType)
{
    switch (offType) {
        case 0:
            MgTimerModeOnSet(timer->timer, 0);
            break;
        case 1:
            MgTimerModeOnSet(timer->timer, 1);
            break;
        case 2:
            MgTimerModeOnSet(timer->timer, 2);
            break;
    }
}

void fn_1_2A970(M779_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_2A9A0(M779_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_2A9CC(M779_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_2A9FC(M779_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_2AA38(M779_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_2AA78(M779_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_2AAC4(M779_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
