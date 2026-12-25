#include "REL/nomath.h"
#include "REL/m765dll.h"

s32 lbl_1_data_728[7] = { MP7_DATANUM(0x8F0021), MP7_DATANUM(0x8F0022), MP7_DATANUM(0x8F0023), MP7_DATANUM(0x8F0024), MP7_DATANUM(0x8F0025), MP7_DATANUM(0x8F0026), MP7_DATANUM(0x8F0027) };
char lbl_1_data_744[10][16] = { "hook_a0", "hook_a1", "hook_a2", "hook_a3", "hook_a4", "hook_a5", "hook_a6", "hook_a7", "hook_a8", "hook_a9" };

void fn_1_5FA0(M765_STAGE *stage, M765_WORK *work)
{
    M765_WORK *w = work;
    s16 mdlId;
    s32 i;
    memset(stage, 0, sizeof(M765_STAGE));
    stage->work = work;
    stage->mdlId4 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0006));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.2f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    stage->mdlId6 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0007));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId8 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0008));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlIdA = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0017));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    stage->mdlIdC = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0018));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    stage->mdlId44 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0020));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, -11060.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 7; i++) {
        stage->motId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_728[i]);
    }
    Hu3DMotionSet(mdlId, stage->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 2; i++) {
        stage->mdlId10[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F0014)) : Hu3DModelLink(stage->mdlId10[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(mdlId);
        stage->mdlId16[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F0015)) : Hu3DModelLink(stage->mdlId16[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelPosSet(stage->mdlId10[0], 0.0f, 0.0f, 3968.809f);
    Hu3DModelRotSet(stage->mdlId10[0], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(stage->mdlId10[1], 140.0f, 0.0f, -11196.7f);
    Hu3DModelRotSet(stage->mdlId10[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(stage->mdlId16[0], 0.0f, 0.0f, 3968.809f);
    Hu3DModelRotSet(stage->mdlId16[0], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(stage->mdlId16[1], 140.0f, 0.0f, -11196.7f);
    Hu3DModelRotSet(stage->mdlId16[1], 0.0f, 0.0f, 0.0f);
    stage->mdlId1A = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F000A));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 10; i++) {
        stage->mdlId1C[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F0009)) : Hu3DModelLink(stage->mdlId1C[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelHookSet(stage->mdlId1A, lbl_1_data_744[i], mdlId);
    }
    stage->mdlId30 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F000C));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        stage->mdlId32[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F000B)) : Hu3DModelLink(stage->mdlId32[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.5f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    Hu3DModelHookSet(stage->mdlId30, "hook_b0", stage->mdlId32[0]);
    Hu3DModelHookSet(stage->mdlId30, "hook_b1", stage->mdlId32[1]);
    Hu3DModelHookSet(stage->mdlId30, "hook_b2", stage->mdlId32[2]);
    stage->mdlId38 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F000D));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 2; i++) {
        stage->mdlId3A[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F000E)) : Hu3DModelLink(stage->mdlId3A[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < 2; i++) {
        stage->mdlId3E[i] = mdlId = (i == 0) ? Hu3DModelCreateData(MP7_DATANUM(0x8F000F)) : Hu3DModelLink(stage->mdlId3E[0]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    Hu3DModelPosSet(stage->mdlId3A[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(stage->mdlId3A[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(stage->mdlId3A[1], 264.4012f, 0.0f, -7376.72f);
    Hu3DModelRotSet(stage->mdlId3A[1], 0.0f, -170.97f, 0.0f);
    Hu3DModelPosSet(stage->mdlId3E[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(stage->mdlId3E[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(stage->mdlId3E[1], 516.4699f, 0.0f, -7267.43f);
    Hu3DModelRotSet(stage->mdlId3E[1], 0.0f, -169.824f, 0.0f);
    stage->mdlId42 = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8F0013));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_7060(M765_STAGE *stage)
{
    s32 i;
    Hu3DModelKill(stage->mdlId42);
    Hu3DModelKill(stage->mdlId38);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId3A[i]);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId3E[i]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(stage->mdlId32[i]);
    }
    Hu3DModelKill(stage->mdlId30);
    for (i = 0; i < 10; i++) {
        Hu3DModelKill(stage->mdlId1C[i]);
    }
    Hu3DModelKill(stage->mdlId1A);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId16[i]);
        Hu3DModelKill(stage->mdlId10[i]);
    }
    for (i = 0; i < 7; i++) {
        Hu3DMotionKill(stage->motId[i]);
    }
    Hu3DModelKill(stage->mdlId44);
    Hu3DModelKill(stage->mdlIdC);
    Hu3DModelKill(stage->mdlIdA);
    Hu3DModelKill(stage->mdlId8);
    Hu3DModelKill(stage->mdlId6);
    Hu3DModelKill(stage->mdlId4);
    memset(stage, 0, sizeof(M765_STAGE));
}

void fn_1_71D8(M765_STAGE *stage)
{
    M765_WORK *work = stage->work;
    M765_CAMERA *camera = &work->camera;
    M765_EFFECT *effect = &work->effect;
    PSMTXCopy(Hu3DData[stage->mdlId10[0]].mtx, Hu3DData[stage->mdlId16[0]].mtx);
    PSMTXCopy(Hu3DData[stage->mdlId10[1]].mtx, Hu3DData[stage->mdlId16[1]].mtx);
}
