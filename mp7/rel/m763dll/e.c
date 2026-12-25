#include "REL/nomath.h"
#include "REL/m763dll.h"

s32 lbl_1_data_500[7] = { MP7_DATANUM(0x8D0028), MP7_DATANUM(0x8D0029), MP7_DATANUM(0x8D002A), MP7_DATANUM(0x8D002B), MP7_DATANUM(0x8D002C), MP7_DATANUM(0x8D002D), MP7_DATANUM(0x8D002E) };

void fn_1_AC40(M763_STAGE *stage, M763_WORK *work)
{
    M763_WORK *w = work;
    s16 mdlId;
    s32 i;
    memset(stage, 0, sizeof(M763_STAGE));
    stage->work = work;
    stage->mdlId4 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    stage->unk50 = 0.0f;
    stage->unk54 = 0.0f;
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            stage->mdlId6[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0013), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            stage->mdlId6[i] = mdlId = Hu3DModelLink(stage->mdlId6[0]);
        }
        Hu3DModelPosSet(mdlId, 255.0f + 1275.0f * (i - 1), 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 8; i++) {
        if (i == 0) {
            stage->mdlId26[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0014), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            stage->mdlId26[i] = mdlId = Hu3DModelLink(stage->mdlId26[0]);
        }
        Hu3DModelPosSet(mdlId, 3600.0f * (i - 1), 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    stage->mdlId4C = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0018), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 16500.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId4E = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0019), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 16500.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId46[0] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0015), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId46[1] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0016), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId46[2] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0017), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId36 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 7; i++) {
        stage->motId[i] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_500[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(mdlId, stage->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
}

void fn_1_B458(M763_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        Hu3DMotionKill(stage->motId[i]);
    }
    Hu3DModelKill(stage->mdlId36);
    Hu3DModelKill(stage->mdlId46[2]);
    Hu3DModelKill(stage->mdlId46[1]);
    Hu3DModelKill(stage->mdlId46[0]);
    Hu3DModelKill(stage->mdlId4E);
    Hu3DModelKill(stage->mdlId4C);
    for (i = 0; i < 8; i++) {
        Hu3DModelKill(stage->mdlId26[i]);
    }
    for (i = 0; i < 16; i++) {
        Hu3DModelKill(stage->mdlId6[i]);
    }
    Hu3DModelKill(stage->mdlId4);
    memset(stage, 0, sizeof(M763_STAGE));
}

void fn_1_B53C(M763_STAGE *stage)
{
    M763_WORK *work = stage->work;
    M763_EFFECT *effect = &work->effect;
    Hu3DModelPosSet(stage->mdlId4, effect->unk10, stage->unk54, 0.0f);
    Hu3DModelRotSet(stage->mdlId4, 0.0f, stage->unk50, 0.0f);
    stage->unk50 = 360.0f * (fmodf(effect->unk10, 240000.0f) / 240000.0f);
}
