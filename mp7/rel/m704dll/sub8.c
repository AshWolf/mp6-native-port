#include "dolphin.h"
#include "REL/m704dll.h"

s32 fn_1_1A02C(void *ptmf)
{
    M704_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_1A05C(void *a, void *b)
{
    M704_PTMF *p = a;
    M704_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}
