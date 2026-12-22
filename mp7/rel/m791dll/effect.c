#include "REL/m791dll.h"


void fn_1_70B8(OMOBJ *obj);
void fn_1_7114(M791_EFFECT *work);
void fn_1_71E8(M791_EFFECT *work);

void fn_1_6D8C(s32 no)
{
    M791_EFFECT *work;
    OMOBJ *obj;

    OSReport("EFFECTINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x104, 0, 0, 4, fn_1_70B8);
    lbl_1_bss_48[no] = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M791_EFFECT), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M791_EFFECT));
    work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 4), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 5), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 6), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId[3], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId[0], 0x40000001);
    Hu3DModelAttrSet(work->mdlId[1], 0x40000001);
    Hu3DModelAttrSet(work->mdlId[2], 0x40000001);
    Hu3DModelAttrSet(work->mdlId[3], 0x40000001);
    if (no < 4) {
        work->pos.x = (no % 2) ? 185.0f : -510.0f;
        work->pos.y = (no / 2) ? 0.0f : 430.0f;
        work->pos.z = 0.0f;
    } else {
        work->pos.x = ((no - 4) % 2) ? 510.0f : -185.0f;
        work->pos.y = ((no - 4) / 2) ? 0.0f : 430.0f;
        work->pos.z = 0.0f;
    }
    Hu3DModelPosSet(work->mdlId[1], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[0], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[2], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[3], work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_70B8(OMOBJ *obj)
{
    M791_EFFECT *work;
    M791_EFFECT_FUNC func;

    work = obj->data;
    if (work->func) {
        func = work->func;
        func(work);
    }
}

void fn_1_7114(M791_EFFECT *work)
{
    work->time = 0.0f;
    switch (work->type) {
        case 0:
            Hu3DModelAttrReset(work->mdlId[1], HU3D_ATTR_DISPOFF);
            work->func = fn_1_71E8;
            break;
        case 1:
            Hu3DModelAttrReset(work->mdlId[0], HU3D_ATTR_DISPOFF);
            work->func = fn_1_71E8;
            break;
        case 2:
            Hu3DModelAttrReset(work->mdlId[2], HU3D_ATTR_DISPOFF);
            work->func = fn_1_71E8;
            break;
        case 3:
            Hu3DModelAttrReset(work->mdlId[3], HU3D_ATTR_DISPOFF);
            work->func = fn_1_71E8;
            break;
    }
}

void fn_1_71E8(M791_EFFECT *work)
{
    if (work->time > 60.0f) {
        switch (work->type) {
            case 0:
                Hu3DModelAttrSet(work->mdlId[1], HU3D_ATTR_DISPOFF);
                work->func = NULL;
                work->time = 0.0f;
                break;
            case 1:
                Hu3DModelAttrSet(work->mdlId[0], HU3D_ATTR_DISPOFF);
                work->func = NULL;
                work->time = 0.0f;
                break;
            case 2:
                Hu3DModelAttrSet(work->mdlId[2], HU3D_ATTR_DISPOFF);
                work->func = NULL;
                work->time = 0.0f;
                break;
            case 3:
                Hu3DModelAttrSet(work->mdlId[3], HU3D_ATTR_DISPOFF);
                work->func = NULL;
                work->time = 0.0f;
                break;
        }
        return;
    } else {
        work->time += 1.0f;
    }
}
