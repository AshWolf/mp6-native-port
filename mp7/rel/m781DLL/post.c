#include "REL/m781DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void M781_exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_25BFC(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_B08;

void *fn_1_25E30(void *arg);

s32 fn_1_25C00(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_13A0[4] = { NULL, NULL, fn_1_25CA0, NULL };

static void CoBody(void *arg)
{
    M781_THREAD *th = arg;
    ((void (*)(M781_THREAD *, s32))th->vtbl[3])(th, th->value);
    th->done = 1;
    for (;;) {
        mp7CoYield();
    }
}

M781_THREAD *fn_1_25C24(M781_THREAD *th, u32 stackSize)
{
    th->vtbl = lbl_1_data_13A0;
    th->done = 0;
    th->coro = mp7CoCreate(CoBody, th);
    return th;
}

M781_THREAD *fn_1_25CA0(M781_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_13A0;
        if (th->coro) {
            mp7CoDestroy(th->coro);
            th->coro = NULL;
        }
        if (del > 0) {
            fn_1_110A4(th);
        }
    }
    return th;
}

u8 fn_1_25D04(M781_THREAD *th)
{
    return th->done;
}

/* Runs the coroutine until it yields or ends; returns the value it yielded. */
s32 fn_1_25D4C(M781_THREAD *th, s32 value)
{
    if (th->done) {
        return th->value;
    }
    th->value = value;
    mp7CoResume(th->coro);
    return th->value;
}

/* Called on the coroutine: hands value back to whoever resumed it. */
s32 fn_1_25DD0(M781_THREAD *th, s32 value)
{
    th->value = value;
    mp7CoYield();
    return th->value;
}


M781_OSTHREAD *fn_1_25E8C(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_11024(words * 4);
    th->stack = stack;
    fn_1_25F90(th, func, arg, stack, words, prio, attr);
    return th;
}

M781_OSTHREAD *fn_1_25F14(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_25F90(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_25F90(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_26280(stack, words);
    fn_1_2620C(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M781_OSTHREAD *fn_1_26054(M781_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_B08) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_2616C(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_11108(th->stack);
        if (del > 0) {
            fn_1_110A4(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_2616C(M781_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_2620C(end, 1)) {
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
BOOL fn_1_2620C(u32 *stack, s32 mode)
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

void fn_1_26280(u32 *stack, u32 words)
{
    if (lbl_1_bss_B08) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M781_TIMER *fn_1_262CC(M781_TIMER *timer, s32 type)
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
    fn_1_26470(timer, 2, 0);
    return timer;
}

M781_TIMER *fn_1_26364(M781_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_110A4(timer);
        }
    }
    return timer;
}

void fn_1_263B8(M781_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_26400(M781_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_26430(M781_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* The source-control tag of timer.cpp. */
const char lbl_1_rodata_D78[0x38] = "$Id: timer.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_DB0[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_DD4[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_26470(M781_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_DB0[timer->timer->type][x];
    float posY = lbl_1_rodata_DD4[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_26520(M781_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_26560(M781_TIMER *timer, s32 offType)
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

void fn_1_265E4(M781_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_26614(M781_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_26640(M781_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_26670(M781_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_266AC(M781_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_266EC(M781_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_26738(M781_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
