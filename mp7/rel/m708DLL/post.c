#include "REL/m708DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void M708_exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_23AC8(void) { }

/* ---- thread.cpp ---- */

void *fn_1_23CFC(void *arg);

s32 fn_1_23ACC(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_14D8[4] = { NULL, NULL, fn_1_23B6C, NULL };

static void CoBody(void *arg)
{
    M708_THREAD *th = arg;
    ((void (*)(M708_THREAD *, s32))th->vtbl[3])(th, th->value);
    th->done = 1;
    for (;;) {
        mp7CoYield();
    }
}

M708_THREAD *fn_1_23AF0(M708_THREAD *th, u32 stackSize)
{
    th->vtbl = lbl_1_data_14D8;
    th->done = 0;
    th->coro = mp7CoCreate(CoBody, th);
    return th;
}

M708_THREAD *fn_1_23B6C(M708_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_14D8;
        if (th->coro) {
            mp7CoDestroy(th->coro);
            th->coro = NULL;
        }
        if (del > 0) {
            fn_1_C444(th);
        }
    }
    return th;
}

u8 fn_1_23BD0(M708_THREAD *th)
{
    return th->done;
}

/* Runs the coroutine until it yields or ends; returns the value it yielded. */
s32 fn_1_23C18(M708_THREAD *th, s32 value)
{
    if (th->done) {
        return th->value;
    }
    th->value = value;
    mp7CoResume(th->coro);
    return th->value;
}

/* Called on the coroutine: hands value back to whoever resumed it. */
s32 fn_1_23C9C(M708_THREAD *th, s32 value)
{
    th->value = value;
    mp7CoYield();
    return th->value;
}

