#include "REL/nomath.h"
#include "REL/m764dll.h"

u32 lbl_1_data_B0[] = { MP7_DATANUM(0x008E000B), MP7_DATANUM(0x008E000C), MP7_DATANUM(0x008E000D), MP7_DATANUM(0x008E000E), MP7_DATANUM(0x008E000F), MP7_DATANUM(0x008E0010), MP7_DATANUM(0x008E0011) };

void fn_1_4238(M764_STAGE *stage, M764_WORK *work)
{
    HU3D_MODELID mdlId;
    M764_WORK *w = work;
    s32 i;
    memset(stage, 0, sizeof(M764_STAGE));
    stage->work = work;
    mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8E0000));
    stage->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, -8500.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.2f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8E0002));
    stage->mdlId2 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8E0004));
    stage->mdlId = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 7; i++) {
        stage->motId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_B0[i]);
    }
    Hu3DMotionSet(mdlId, stage->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8E000A));
    stage->mdlId3 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 4050.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
}

void fn_1_4600(M764_STAGE *stage)
{
    s32 i;
    Hu3DModelKill(stage->mdlId3);
    for (i = 0; i < 7; i++) {
        Hu3DMotionKill(stage->motId[i]);
    }
    Hu3DModelKill(stage->mdlId);
    Hu3DModelKill(stage->mdlId2);
    Hu3DModelKill(stage->mdlId0);
    memset(stage, 0, sizeof(M764_STAGE));
}

void fn_1_4684(M764_STAGE *stage)
{
    M764_WORK *work = stage->work;
    M764_CAMERA *camera = &work->camera;
    M764_EFFECT *effect = &work->effect;
    float t;
    t = camera->unk30.y / 4050.0f;
    t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
    Hu3DModelPosSet(stage->mdlId0, 0.0f, 2000.0f * t, -8500.0f);
    Hu3DModelPosSet(stage->mdlId3, 0.0f, 4050.0f + work->unk1038.y, 0.0f);
}
