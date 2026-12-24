#include "REL/nomath.h"
#include "REL/m764dll.h"

HuVecF lbl_1_data_2E0[] = {
    { -480.0f, 1012.5f, 0.0f },
    { -240.0f, 1012.5f, 0.0f },
    { 0.0f, 1012.5f, 0.0f },
    { 0.0f, 1687.5f, 0.0f },
    { 240.0f, 1687.5f, 0.0f },
    { 480.0f, 1687.5f, 0.0f },
    { -385.7143f, 2314.2856f, 0.0f },
    { 385.7143f, 2314.2856f, 0.0f },
    { 0.0f, 2700.0f, 0.0f },
    { -385.7143f, 3085.7144f, 0.0f },
    { 385.7143f, 3085.7144f, 0.0f },
};

void fn_1_BC64(M764_OBJECT *object, s32 no, M764_EFFECT *effect)
{
    HU3D_MODELID mdlId;
    memset(object, 0, sizeof(M764_OBJECT));
    object->effect = effect;
    object->no = no;
    if (no == 0) {
        object->mdlId = mdlId = Hu3DModelCreateData(MP7_DATANUM(0x8E0008));
    }
    else {
        object->mdlId = mdlId = Hu3DModelLink(effect->object[0].mdlId);
    }
    object->pos = lbl_1_data_2E0[no];
    Hu3DModelPosSetV(mdlId, &object->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.75f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_BDD8(M764_OBJECT *object)
{
    Hu3DModelKill(object->mdlId);
    memset(object, 0, sizeof(M764_OBJECT));
}

void fn_1_BE18(M764_OBJECT *object)
{
    object->time++;
}
