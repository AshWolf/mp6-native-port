#include "math.h"
#include "REL/m714dll.h"

OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void fn_1_204(void);

void ObjectSetup(void)
{
    HU3D_LIGHTID lightId;

    lbl_1_bss_4 = MgActorObjectSetup();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, -1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    HuPrcChildCreate(fn_1_204, 100, 0x3000, 0, lbl_1_bss_4);
}

void fn_1_228(void);
void fn_1_2A0(void);
void fn_1_2A4(void);
void fn_1_318(void);
void fn_1_31C(void);
void fn_1_370(void);
void fn_1_374(void);
void fn_1_378(void);
void fn_1_37C(void);
MGSEQ_PARAM lbl_1_data_0 = { 0, 1, (MGSEQ_FUNC)fn_1_228, (MGSEQ_FUNC)fn_1_2A0, (MGSEQ_FUNC)fn_1_2A4, (MGSEQ_FUNC)fn_1_318, (MGSEQ_FUNC)fn_1_31C,
    (MGSEQ_FUNC)fn_1_370, (MGSEQ_FUNC)fn_1_374, (MGSEQ_FUNC)fn_1_378, (MGSEQ_FUNC)fn_1_37C };
s32 lbl_1_data_28 = -1;

void fn_1_204(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_228(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_9A0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xC, HU_MEMNUM_OVL);
    memset(obj->data, 0, 0xC);
    MgSeqModeNext();
}

void fn_1_2A0(void)
{
}

void fn_1_2A4(void)
{
    if (lbl_1_data_28 == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28 = HuAudSStreamPlay(0x49);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_318(void)
{
}

void fn_1_31C(void)
{
    if (lbl_1_data_28 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28, 1000);
        lbl_1_data_28 = -1;
    }
}

void fn_1_370(void)
{
}

void fn_1_374(void)
{
}

void fn_1_378(void)
{
}

void fn_1_37C(void)
{
}
