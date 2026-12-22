#include "REL/nomath.h"
#include "game/hu3d.h"

HU3D_LLIGHTID fn_1_5540(HU3D_MODELID modelId)
{
    HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
    HuVecF dir = { 0.0f, -1.0f, -1.0f };
    GXColor color = { 0xC0, 0xC0, 0xC0, 0xFF };
    s32 lightId;

    lightId = Hu3DLLightCreateV(modelId, &pos, &dir, &color);
    Hu3DLLightPosAimSetV(modelId, lightId, &pos, &dir);
    Hu3DLLightInfinitytSet(modelId, lightId);
    Hu3DLLightStaticSet(modelId, lightId, TRUE);
    return lightId;
}


HU3D_LLIGHTID fn_1_5624(HU3D_MODELID modelId)
{
    HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
    HuVecF dir = { 0.0f, -1.0f, -1.0f };
    GXColor color = { 0x28, 0x28, 0x28, 0xFF };
    s32 lightId;

    lightId = Hu3DLLightCreateV(modelId, &pos, &dir, &color);
    Hu3DLLightPosAimSetV(modelId, lightId, &pos, &dir);
    Hu3DLLightInfinitytSet(modelId, lightId);
    Hu3DLLightStaticSet(modelId, lightId, TRUE);
    return lightId;
}

void fn_1_5708(HU3D_MODELID modelId, HU3D_LLIGHTID lightId)
{
    if (lightId >= 0 && Hu3DData[modelId].LLightId[lightId] >= 0) {
        Hu3DLLightKill(modelId, lightId);
    }
}
