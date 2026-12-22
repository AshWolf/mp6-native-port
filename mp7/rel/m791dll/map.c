#include "REL/m791dll.h"

void fn_1_73B8(OMOBJ *obj);

void fn_1_7310(void)
{
    OMOBJ *obj;
    s16 *work;
    s16 mdlId;

    OSReport("MAPINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x103, 0, 0, 3, fn_1_73B8);
    work = HuMemDirectMallocNum(HEAP_HEAP, 2, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 2);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 0), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_73B8(OMOBJ *obj)
{
}
