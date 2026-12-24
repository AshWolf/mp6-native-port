#include "REL/m779DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void M779_exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_2811C(void) { }

/* ---- thread.cpp ---- */

void *fn_1_28350(void *arg);

s32 fn_1_28120(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_990[4] = { NULL, NULL, fn_1_281C0, NULL };

static void CoBody(void *arg)
{
    M779_THREAD *th = arg;
    ((void (*)(M779_THREAD *, s32))th->vtbl[3])(th, th->value);
    th->done = 1;
    for (;;) {
        mp7CoYield();
    }
}

M779_THREAD *fn_1_28144(M779_THREAD *th, u32 stackSize)
{
    th->vtbl = lbl_1_data_990;
    th->done = 0;
    th->coro = mp7CoCreate(CoBody, th);
    return th;
}

M779_THREAD *fn_1_281C0(M779_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_990;
        if (th->coro) {
            mp7CoDestroy(th->coro);
            th->coro = NULL;
        }
        if (del > 0) {
            fn_1_13A6C(th);
        }
    }
    return th;
}

u8 fn_1_28224(M779_THREAD *th)
{
    return th->done;
}

/* Runs the coroutine until it yields or ends; returns the value it yielded. */
s32 fn_1_2826C(M779_THREAD *th, s32 value)
{
    if (th->done) {
        return th->value;
    }
    th->value = value;
    mp7CoResume(th->coro);
    return th->value;
}

/* Called on the coroutine: hands value back to whoever resumed it. */
s32 fn_1_282F0(M779_THREAD *th, s32 value)
{
    th->value = value;
    mp7CoYield();
    return th->value;
}

