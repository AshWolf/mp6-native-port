#include "REL/nomath.h"
#include "REL/m710Dll.h"

void fn_1_6EBC(OMOBJ *obj)
{
    M710_STAGE *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-stage01");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-back");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-stage_side1");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop1");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop2");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop3");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop4");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop5");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop6");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop7");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop8");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop9");
    Hu3DModelShadowMapObjSet(work->mdlId[0], "m710_01-syrop10");
    work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590002), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->mdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlId[1], HU3D_MOTATTR_PAUSE);
    work->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590004), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->mdlId[3], HU3D_MOTATTR_LOOP);
    work->unkC = work->unkE = work->unk10 = work->time = work->unkA = 0;
    pos.x = 0.0f;
    pos.y = 10000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -410.0f;
    Hu3DShadowCreate(13.5f, 5000.0f, 13000.0f);
    Hu3DShadowSizeSet(480);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    obj->objFunc = fn_1_7108;
}

void fn_1_7108(OMOBJ *obj)
{
    M710_STAGE *work = obj->data;
    s16 t;

    if (work->unk10 > 0) {
        if (work->time >= work->unk10) {
            Hu3DModelAttrSet(work->mdlId[1], HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(work->mdlId[1], 0.0f);
            work->unk10 = 0;
            return;
        }
        t = work->time % (work->unkC + work->unkE);
        if (t == 0) {
            Hu3DModelAttrReset(work->mdlId[1], HU3D_MOTATTR_PAUSE);
            if (work->unkC == 10) {
                M710SeAdd(&lbl_1_bss_5C[0], 0.0f, 0.0f);
            } else if (work->unkC == 1 && Hu3DMotionTimeGet(work->mdlId[1]) == 0.0f) {
                M710SeAdd(&lbl_1_bss_5C[0], 0.0f, 0.0f);
            }
        } else if (t == work->unkC) {
            Hu3DModelAttrSet(work->mdlId[1], HU3D_MOTATTR_PAUSE);
        }
        work->time++;
    }
}

void fn_1_728C(void)
{
    lbl_1_bss_9D0 = omAddObjEx(lbl_1_bss_F8, 102, 0, 0, 0, fn_1_6EBC);
    lbl_1_bss_9D0->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_STAGE), HU_MEMNUM_OVL);
}
