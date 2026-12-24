#include "REL/m777DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void M777_exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_247A0(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_B80;

void *fn_1_249D4(void *arg);

s32 fn_1_247A4(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_1458[4] = { NULL, NULL, fn_1_24844, NULL };

static void CoBody(void *arg)
{
    M777_THREAD *th = arg;
    ((void (*)(M777_THREAD *, s32))th->vtbl[3])(th, th->value);
    th->done = 1;
    for (;;) {
        mp7CoYield();
    }
}

M777_THREAD *fn_1_247C8(M777_THREAD *th, u32 stackSize)
{
    th->vtbl = lbl_1_data_1458;
    th->done = 0;
    th->coro = mp7CoCreate(CoBody, th);
    return th;
}

M777_THREAD *fn_1_24844(M777_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_1458;
        if (th->coro) {
            mp7CoDestroy(th->coro);
            th->coro = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(th);
        }
    }
    return th;
}

u8 fn_1_248A8(M777_THREAD *th)
{
    return th->done;
}

/* Runs the coroutine until it yields or ends; returns the value it yielded. */
s32 fn_1_248F0(M777_THREAD *th, s32 value)
{
    if (th->done) {
        return th->value;
    }
    th->value = value;
    mp7CoResume(th->coro);
    return th->value;
}

/* Called on the coroutine: hands value back to whoever resumed it. */
s32 fn_1_24974(M777_THREAD *th, s32 value)
{
    th->value = value;
    mp7CoYield();
    return th->value;
}


M777_OSTHREAD *fn_1_24A30(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_E760(words * 4);
    th->stack = stack;
    fn_1_24B34(th, func, arg, stack, words, prio, attr);
    return th;
}

M777_OSTHREAD *fn_1_24AB8(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_24B34(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_24B34(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_24E24(stack, words);
    fn_1_24DB0(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M777_OSTHREAD *fn_1_24BF8(M777_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_B80) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_24D10(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_E844(th->stack);
        if (del > 0) {
            fn_1_E7E0(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_24D10(M777_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_24DB0(end, 1)) {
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
BOOL fn_1_24DB0(u32 *stack, s32 mode)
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

void fn_1_24E24(u32 *stack, u32 words)
{
    if (lbl_1_bss_B80) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M777_TIMER *fn_1_24E70(M777_TIMER *timer, s32 type)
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
    fn_1_25014(timer, 2, 0);
    return timer;
}

M777_TIMER *fn_1_24F08(M777_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_E7E0(timer);
        }
    }
    return timer;
}

void fn_1_24F5C(M777_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_24FA4(M777_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_24FD4(M777_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* The source-control tag of timer.cpp. */
const char lbl_1_rodata_D78[0x38] = "$Id: timer.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_DB0[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_DD4[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_25014(M777_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_DB0[timer->timer->type][x];
    float posY = lbl_1_rodata_DD4[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_250C4(M777_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_25104(M777_TIMER *timer, s32 offType)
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

void fn_1_25188(M777_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_251B8(M777_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_251E4(M777_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_25214(M777_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_25250(M777_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_25290(M777_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_252DC(M777_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
