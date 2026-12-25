#include "dolphin.h"
#include "REL/m712dll.h"

s32 fn_1_9478(void *ptmf)
{
    M712_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_94A8(void *a, void *b)
{
    M712_PTMF *p = a;
    M712_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}
