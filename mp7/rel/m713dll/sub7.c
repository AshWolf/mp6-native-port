#include "dolphin.h"
#include "REL/m713dll.h"

s32 fn_1_FD40(void *ptmf)
{
    M713_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_FD70(void *a, void *b)
{
    M713_PTMF *p = a;
    M713_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}
