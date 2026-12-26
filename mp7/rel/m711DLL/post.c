#include "REL/m711DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void M711_exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_25088(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_DB0;

void *fn_1_252BC(void *arg);

s32 fn_1_2508C(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_980[4] = { NULL, NULL, fn_1_2512C, NULL };

static void CoBody(void *arg)
{
    M711_THREAD *th = arg;
    ((void (*)(M711_THREAD *, s32))th->vtbl[3])(th, th->value);
    th->done = 1;
    for (;;) {
        mp7CoYield();
    }
}

M711_THREAD *fn_1_250B0(M711_THREAD *th, u32 stackSize)
{
    th->vtbl = lbl_1_data_980;
    th->done = 0;
    th->coro = mp7CoCreate(CoBody, th);
    return th;
}

M711_THREAD *fn_1_2512C(M711_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_980;
        if (th->coro) {
            mp7CoDestroy(th->coro);
            th->coro = NULL;
        }
        if (del > 0) {
            fn_1_12CF4(th);
        }
    }
    return th;
}

u8 fn_1_25190(M711_THREAD *th)
{
    return th->done;
}

/* Runs the coroutine until it yields or ends; returns the value it yielded. */
s32 fn_1_251D8(M711_THREAD *th, s32 value)
{
    if (th->done) {
        return th->value;
    }
    th->value = value;
    mp7CoResume(th->coro);
    return th->value;
}

/* Called on the coroutine: hands value back to whoever resumed it. */
s32 fn_1_2525C(M711_THREAD *th, s32 value)
{
    th->value = value;
    mp7CoYield();
    return th->value;
}


M711_OSTHREAD *fn_1_25318(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_12C74(words * 4);
    th->stack = stack;
    fn_1_2541C(th, func, arg, stack, words, prio, attr);
    return th;
}

M711_OSTHREAD *fn_1_253A0(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_2541C(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_2541C(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_2570C(stack, words);
    fn_1_25698(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M711_OSTHREAD *fn_1_254E0(M711_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_DB0) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_255F8(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_12D58(th->stack);
        if (del > 0) {
            fn_1_12CF4(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_255F8(M711_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_25698(end, 1)) {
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
BOOL fn_1_25698(u32 *stack, s32 mode)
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

void fn_1_2570C(u32 *stack, u32 words)
{
    if (lbl_1_bss_DB0) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}
