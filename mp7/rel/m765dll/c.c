#include "REL/nomath.h"
#include "REL/m765dll.h"

extern M765_WORK *lbl_1_bss_0;
extern s16 lbl_1_bss_10;
extern s16 lbl_1_bss_12;
extern HuVecF lbl_1_bss_14[30];

M765_RAIL lbl_1_data_70[28] = {
    { 0, 0, 0, { -310.4f, 0.0f, 3684.4f }, { 0.0f, 0.0f, 0.0f }, 1, -1 },
    { 0, 0, 0, { -574.9f, 0.0f, 3156.7f }, { 0.0f, 0.0f, 0.0f }, 4, -1 },
    { 0, 0, 0, { 414.0f, 0.0f, 3637.8f }, { 0.0f, 0.0f, 0.0f }, 3, -1 },
    { 0, 0, 0, { 175.0f, 0.0f, 3040.7f }, { 0.0f, 0.0f, 0.0f }, 4, 5 },
    { 0, 0, 0, { -381.5f, 0.0f, 2616.3f }, { 0.0f, 0.0f, 0.0f }, 5, 100 },
    { 0, 0, 0, { 271.3f, 0.0f, 2482.5f }, { 0.0f, 0.0f, 0.0f }, 6, -1 },
    { 0, 0, 0, { 318.4f, 0.0f, 1878.3f }, { 0.0f, 0.0f, 0.0f }, 7, -1 },
    { 0, 0, 0, { 206.6f, 0.0f, 1342.6f }, { 0.0f, 0.0f, 0.0f }, 8, -1 },
    { 0, 0, 0, { -342.2f, 0.0f, 1078.6f }, { 0.0f, 0.0f, 0.0f }, 102, -1 },
    { 0, 0, 0, { -387.2f, 0.0f, 106.0f }, { 0.0f, 0.0f, 0.0f }, 10, -1 },
    { 0, 0, 0, { -239.1f, 0.0f, -432.0f }, { 0.0f, 0.0f, 0.0f }, 11, -1 },
    { 0, 0, 0, { -161.8f, 0.0f, -969.4f }, { 0.0f, 0.0f, 0.0f }, 12, -1 },
    { 0, 0, 0, { 231.0f, 0.0f, -1368.1f }, { 0.0f, 0.0f, 0.0f }, 106, -1 },
    { 0, 0, 0, { 677.405f, 0.0f, -1957.5f }, { 0.0f, 0.0f, 0.0f }, 14, 107 },
    { 0, 0, 0, { 482.3f, 0.0f, -2598.1f }, { 0.0f, 0.0f, 0.0f }, 1000, -1 },
    { 0, 0, 0, { -213.7f, 0.0f, -5005.8f }, { 0.0f, 0.0f, 0.0f }, 16, -1 },
    { 0, 0, 0, { 233.5f, 0.0f, -5395.1f }, { 0.0f, 0.0f, 0.0f }, 17, -1 },
    { 0, 0, 0, { -109.7f, 0.0f, -5858.1f }, { 0.0f, 0.0f, 0.0f }, 110, -1 },
    { 0, 0, 0, { -61.8f, 0.0f, -7309.5f }, { 0.0f, 0.0f, 0.0f }, 19, -1 },
    { 0, 0, 0, { -26.7f, 0.0f, -7930.7f }, { 0.0f, 0.0f, 0.0f }, 20, -1 },
    { 0, 0, 0, { 398.3f, 0.0f, -8230.4f }, { 0.0f, 0.0f, 0.0f }, 21, -1 },
    { 0, 0, 0, { 519.908f, 0.0f, -8860.6f }, { 0.0f, 0.0f, 0.0f }, 22, -1 },
    { 0, 0, 0, { 41.9f, 0.0f, -9226.4f }, { 0.0f, 0.0f, 0.0f }, 23, 24 },
    { 0, 0, 0, { -186.9f, 0.0f, -9730.8f }, { 0.0f, 0.0f, 0.0f }, 115, -1 },
    { 0, 0, 0, { 343.3f, 0.0f, -9825.6f }, { 0.0f, 0.0f, 0.0f }, 25, -1 },
    { 0, 0, 0, { 648.8f, 0.0f, -10259.6f }, { 0.0f, 0.0f, 0.0f }, 26, -1 },
    { 0, 0, 0, { 688.6f, 0.0f, -10844.9f }, { 0.0f, 0.0f, 0.0f }, -1, -1 },
    { 0, -1, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, -1 },
};

M765_RAIL lbl_1_data_460[18] = {
    { 0, 0, 0, { -605.5f, 0.0f, 2113.7f }, { 0.0f, 0.0f, 0.0f }, 101, -1 },
    { 0, 0, 0, { -562.7f, 0.0f, 1604.9f }, { 0.0f, 0.0f, 0.0f }, 8, -1 },
    { 0, 0, 0, { -145.2f, 0.0f, 601.7f }, { 0.0f, 0.0f, 0.0f }, 103, 9 },
    { 0, 0, 0, { 199.1f, 0.0f, 241.5f }, { 0.0f, 0.0f, 0.0f }, 104, -1 },
    { 0, 0, 0, { 605.1f, 0.0f, -243.2f }, { 0.0f, 0.0f, 0.0f }, 105, -1 },
    { 0, 0, 0, { 693.4f, 0.0f, -798.0f }, { 0.0f, 0.0f, 0.0f }, 106, -1 },
    { 0, 0, 0, { 742.8f, 0.0f, -1380.0f }, { 0.0f, 0.0f, 0.0f }, 13, -1 },
    { 0, 0, 0, { 1081.0f, 0.0f, -2230.6f }, { 0.0f, 0.0f, 0.0f }, 108, -1 },
    { 0, 0, 0, { 914.1f, 0.0f, -2747.7f }, { 0.0f, 0.0f, 0.0f }, 1000, -1 },
    { 0, 0, 0, { 1011.3f, 0.0f, -3212.5f }, { 0.0f, 0.0f, 0.0f }, 999, 0 },
    { 0, 0, 0, { 448.4f, 0.0f, -6007.9f }, { 0.0f, 0.0f, 0.0f }, 111, -1 },
    { 0, 0, 0, { 596.0f, 0.0f, -6482.5f }, { 0.0f, 0.0f, 0.0f }, 112, 113 },
    { 0, 0, 0, { -4.0f, 0.0f, -6670.4f }, { 0.0f, 0.0f, 0.0f }, 18, -1 },
    { 0, 0, 0, { 602.4f, 0.0f, -7028.5f }, { 0.0f, 0.0f, 0.0f }, 18, 114 },
    { 0, 0, 0, { 571.5f, 0.0f, -7583.5f }, { 0.0f, 0.0f, 0.0f }, 20, -1 },
    { 0, 0, 0, { -314.5f, 0.0f, -10202.6f }, { 0.0f, 0.0f, 0.0f }, 116, -1 },
    { 0, 0, 0, { -182.1f, 0.0f, -10800.0f }, { 0.0f, 0.0f, 0.0f }, -1, -1 },
    { 0, -1, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, -1, -1 },
};

HuVecF lbl_1_data_6E8 = { 0.0f, 500.0f, 0.0f };
HuVecF lbl_1_data_6F4 = { 0.0f, -1.0f, 0.02f };
GXColor lbl_1_data_700 = { 0xFF, 0x00, 0x00, 0xFF };

void fn_1_1978(M765_EFFECT *effect, M765_WORK *work)
{
    M765_WORK *w = work;
    M765_STAGE *stage = &w->stage;
    M765_CAMERA *camera = &w->camera;
    M765_RAIL *railA = effect->railA;
    M765_RAIL *railB = effect->railB;
    HU3D_MODELID mdlId;
    HU3D_MODELID particleId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HSF_MATERIAL *material;
    s32 i;
    s32 j;
    s32 num;
    s32 validA;
    s32 validB;
    float ofs;

    memset(effect, 0, sizeof(M765_EFFECT));
    effect->work = work;
    effect->unk13A0 = 0.0f;
    for (i = 0; i < 50; i++) {
        railA[i].active = 0;
        railA[i].mdlId = -1;
        railA[i].linkMdlId = -1;
    }
    for (i = 0; i < 50; i++) {
        railB[i].active = 0;
        railB[i].mdlId = -1;
        railB[i].linkMdlId = -1;
    }
    lbl_1_bss_12 = lbl_1_bss_10 = 0;
    validA = validB = 1;
    for (i = 0; i < 50; i++) {
        mdlId = (i == 0) ? Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0000), HU_MEMNUM_OVL, HEAP_MODEL)) : Hu3DModelLink(railA[0].mdlId);
        railA[i].mdlId = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 1.2f, 1.0f, 1.2f);
        Hu3DModelShadowMapSet(mdlId);
        if (validA && lbl_1_data_70[i].mdlId >= 0) {
            railA[i].pos = lbl_1_data_70[i].pos;
            railA[i].rot = lbl_1_data_70[i].rot;
            ofs = 10.0f * (i % 3) * (((i / 2) & 1) ? -1.0f : 1.0f);
            railA[i].rot.y = (i & 1) ? ofs : 180.0f + ofs;
            Hu3DModelPosSetV(railA[i].mdlId, &railA[i].pos);
            Hu3DModelAttrSet(railA[i].mdlId, HU3D_ATTR_DISPOFF);
            railA[i].active = 1;
            railA[i].linkMdlId = -1;
            railA[i].next[0] = lbl_1_data_70[i].next[0];
            railA[i].next[1] = lbl_1_data_70[i].next[1];
        }
        else {
            validA = 0;
        }
    }
    for (i = 0; i < 50; i++) {
        mdlId = (i == 0) ? Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0002), HU_MEMNUM_OVL, HEAP_MODEL)) : Hu3DModelLink(railB[0].mdlId);
        railB[i].mdlId = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 1.2f, 1.0f, 1.2f);
        Hu3DModelShadowMapSet(mdlId);
        if (validB && lbl_1_data_460[i].mdlId >= 0) {
            railB[i].pos = lbl_1_data_460[i].pos;
            railB[i].rot = lbl_1_data_460[i].rot;
            Hu3DModelPosSetV(railB[i].mdlId, &railB[i].pos);
            Hu3DModelAttrSet(railB[i].mdlId, HU3D_ATTR_DISPOFF);
            railB[i].active = 1;
            railB[i].linkMdlId = -1;
            railB[i].next[0] = lbl_1_data_460[i].next[0];
            railB[i].next[1] = lbl_1_data_460[i].next[1];
        }
        else {
            validB = 0;
        }
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0004), HU_MEMNUM_OVL, HEAP_MODEL));
    effect->mdlId12A4 = mdlId;
    Hu3DModelPosSet(mdlId, 50.0f, 0.0f, -3750.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 40.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    for (i = 0; i < 12; i++) {
        effect->mdlIdD[i] = -1;
        mdlId = (i == 0) ? Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0001), HU_MEMNUM_OVL, HEAP_MODEL)) : Hu3DModelLink(effect->mdlIdA[0]);
        effect->mdlIdA[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, -1000.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelScaleSet(mdlId, 1.275f, 1.0f, 1.275f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        effect->mdlIdE[i] = -1;
        mdlId = (i == 0) ? Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0003), HU_MEMNUM_OVL, HEAP_MODEL)) : Hu3DModelLink(effect->mdlIdB[0]);
        effect->mdlIdB[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, -1000.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelScaleSet(mdlId, 1.275f, 1.0f, 1.275f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0005), HU_MEMNUM_OVL, HEAP_MODEL));
    effect->mdlIdC = mdlId;
    Hu3DModelPosSet(mdlId, 50.0f, 0.0f, -3750.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 40.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0019), HU_MEMNUM_OVL, HEAP_MODEL));
    effect->mdlId10 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    material = Hu3DData[mdlId].hsf->material;
    num = Hu3DData[mdlId].hsf->materialNum;
    for (j = 0; j < num; material++, j++) {
        material->color[0] = material->color[1] = material->color[2] = 0;
        material->invAlpha = 1.0f;
    }
    effect->unk14 = (HuVecF) { 50.0f, 0.0f, 4000.0f };
    for (i = 0; i < 3; i++) {
        fn_1_9E78(&effect->cpu[i], i, effect);
    }
    fn_1_B8B4(&effect->cpu[0], stage->mdlId3A[0], "train01");
    fn_1_B8B4(&effect->cpu[1], stage->mdlId3A[1], "train01");
    fn_1_B8B4(&effect->cpu[2], stage->mdlId3E[1], "train00");
    effect->cpu[0].target = &w->player[0];
    effect->cpu[1].target = &w->player[0];
    effect->cpu[2].target = &w->player[0];
    for (i = 0; i < 9; i++) {
        fn_1_581C(&effect->object[i], i, effect);
    }
    effect->anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0028), HU_MEMNUM_OVL, HEAP_MODEL));
    particleId = Hu3DParticleCreate(effect->anim, 80);
    effect->particleId = particleId;
    Hu3DModelLayerSet(particleId, 2);
    Hu3DModelCameraSet(particleId, (u16)camera->cameraBit);
    Hu3DParticleHookSet(particleId, fn_1_1938);
    Hu3DParticleBlendModeSet(particleId, 1);
    Hu3DParticleAnimModeSet(particleId, 0);
    particle = Hu3DData[particleId].hookData;
    particle->emitCnt = 0;
    particle->work = NULL;
    particle->count = 1;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        effect->cnt[i] = 0;
        data->cameraBit = camera->cameraBit;
        data->scale = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        mdlId = (i == 0) ? Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F001B), HU_MEMNUM_OVL, HEAP_MODEL)) : Hu3DModelLink(effect->blastMdlId[0]);
        effect->blastMdlId[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 4.0f);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    effect->lightId = Hu3DGLightCreateV(&lbl_1_data_6E8, &lbl_1_data_6F4, &lbl_1_data_700);
    Hu3DGLightStaticSet(effect->lightId, 1);
    Hu3DGLightSpotSet(effect->lightId, 45.0f, GX_SP_COS);
    Hu3DGLightColorSet(effect->lightId, 0, 0, 0, 0);
}

void fn_1_28E0(M765_EFFECT *effect)
{
    M765_RAIL *railA = effect->railA;
    M765_RAIL *railB = effect->railB;
    s32 i;
    Hu3DGLightKill(effect->lightId);
    Hu3DModelKill(effect->mdlIdC);
    Hu3DModelKill(effect->mdlId12A4);
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(effect->blastMdlId[i]);
    }
    for (i = 0; i < 9; i++) {
        fn_1_5998(&effect->object[i]);
    }
    for (i = 0; i < 3; i++) {
        fn_1_A2B0(&effect->cpu[i]);
    }
    Hu3DModelKill(effect->mdlId10);
    for (i = 0; i < 12; i++) {
        if (effect->mdlIdA[i] >= 0) {
            Hu3DModelKill(effect->mdlIdA[i]);
        }
    }
    for (i = 0; i < 12; i++) {
        if (effect->mdlIdB[i] >= 0) {
            Hu3DModelKill(effect->mdlIdB[i]);
        }
    }
    for (i = 0; i < 50; i++) {
        if (railA[i].mdlId >= 0) {
            Hu3DModelKill(railA[i].mdlId);
        }
    }
    for (i = 0; i < 50; i++) {
        if (railB[i].mdlId >= 0) {
            Hu3DModelKill(railB[i].mdlId);
        }
    }
    memset(effect, 0, sizeof(M765_EFFECT));
}



#define M765_CLAMP(value, min, max) ((value) > (max) ? (max) : (value) < (min) ? (min) : (value))
#define M765_FRAND() ((frand() % 65535) / 65535.0f)

/* Not matching yet: the main effect update, written for behaviour */
s32 fn_1_2AA4(M765_EFFECT *effect)
{
    M765_WORK *work = effect->work;
    M765_CAMERA *camera = &work->camera;
    M765_STAGE *stage = &work->stage;
    M765_RAIL *railA = effect->railA;
    M765_RAIL *railB = effect->railB;
    s32 ret = 0;
    s32 maxTime = 3600;
    Mtx mtx;
    HuVecF dir;
    HuVecF pos;
    HuVecF scr;
    HuVecF rot;
    HuVecF tmp;
    GXColor color;
    float t;
    float rate;
    float y;
    float wave;
    float mag;
    s32 i;
    s32 j;
    s32 seNo;
    s32 cpuRet;
    t = (float)effect->time / (float)maxTime;
    t = M765_CLAMP(t, 0.0f, 1.0f);
    rate = (t < 0.5f) ? 0.0f : 0.6f * ((t - 0.5f) / 0.5f);
    effect->unk13A0 = 0.1f + 0.9f * rate;
    for (i = 0; i < 50; i++) {
        if (railA[i].active) {
            pos = railA[i].pos;
            pos.y = 0.0f;
            Hu3D3Dto2D(&pos, camera->cameraBit, &scr);
            if (scr.y >= -96.0f && scr.y <= 576.0f) {
                Hu3DModelAttrReset(railA[i].mdlId, HU3D_ATTR_DISPOFF);
                if (railA[i].linkMdlId < 0) {
                    for (j = 0; j < 12; j++) {
                        if (effect->mdlIdD[j] < 0) {
                            railA[i].linkMdlId = effect->mdlIdA[j];
                            effect->mdlIdD[j] = i;
                            break;
                        }
                    }
                }
            }
            else {
                Hu3DModelAttrSet(railA[i].mdlId, HU3D_ATTR_DISPOFF);
                if (railA[i].linkMdlId >= 0) {
                    for (j = 0; j < 12; j++) {
                        if (effect->mdlIdA[j] == railA[i].linkMdlId) {
                            Hu3DModelPosSet(railA[i].linkMdlId, railA[i].pos.x, -2000.0f, railA[i].pos.z);
                            railA[i].linkMdlId = -1;
                            effect->mdlIdD[j] = -1;
                            break;
                        }
                    }
                }
            }
            if (scr.y > 480.0f * (1.0f - effect->unk13A0)) {
                y = M765_CLAMP(-2.0f + railA[i].pos.y, -1000.0f, 0.0f);
                if (railA[i].pos.y >= -215.0f && y < -215.0f) {
                    PSMTXIdentity(mtx);
                    pos = railA[i].pos;
                    pos.y = -120.0f;
                    fn_1_D3D8(&pos, 1, mtx);
                    if (scr.x < 640.0f && scr.x > -64.0f && scr.y < 544.0f && scr.y > -64.0f) {
                        seNo = fn_1_5DC(0x6DB);
                        tmp = scr;
                        fn_1_80C(seNo, &tmp, 1, 1);
                    }
                }
                if (railA[i].pos.y >= lbl_1_data_70[i].pos.y && scr.x < 640.0f && scr.x > -64.0f && scr.y < 544.0f && scr.y > -64.0f) {
                    seNo = fn_1_5DC(0x6DA);
                    tmp = scr;
                    fn_1_80C(seNo, &tmp, 1, 1);
                }
                railA[i].pos.y = y;
                wave = (effect->unkC % 6) / 6.0f;
                wave = 8.0 * sin(M_PI * (360.0f * wave) / 180.0);
                pos = railA[i].pos;
                pos.x += wave;
                Hu3DModelPosSetV(railA[i].mdlId, &pos);
                rot = railA[i].rot;
                rot.x += (i % 4 == 0) ? 0.04f * M765_FRAND() : (i % 4 == 1) ? 0.04f * M765_FRAND() : (i % 4 == 2) ? -(0.04f * M765_FRAND()) : -(0.04f * M765_FRAND());
                rot.z += (i % 4 == 0) ? 0.04f * M765_FRAND() : (i % 4 == 1) ? -(0.04f * M765_FRAND()) : (i % 4 == 2) ? 0.04f * M765_FRAND() : -(0.04f * M765_FRAND());
                railA[i].rot = rot;
            }
            Hu3DModelRotSetV(railA[i].mdlId, &railA[i].rot);
            if (railA[i].linkMdlId >= 0) {
                Hu3DModelPosSetV(railA[i].linkMdlId, &railA[i].pos);
                Hu3DModelRotSetV(railA[i].linkMdlId, &railA[i].rot);
            }
        }
        else if (railA[i].linkMdlId >= 0) {
            for (j = 0; j < 12; j++) {
                if (effect->mdlIdA[j] == railA[i].linkMdlId) {
                    Hu3DModelPosSet(railA[i].linkMdlId, railA[i].pos.x, -2000.0f, railA[i].pos.z);
                    railA[i].linkMdlId = -1;
                    effect->mdlIdD[j] = -1;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 50; i++) {
        if (railB[i].active) {
            pos = railB[i].pos;
            pos.y = 0.0f;
            Hu3D3Dto2D(&pos, camera->cameraBit, &scr);
            if (scr.y >= -96.0f && scr.y <= 576.0f) {
                Hu3DModelAttrReset(railB[i].mdlId, HU3D_ATTR_DISPOFF);
                if (railB[i].linkMdlId < 0) {
                    for (j = 0; j < 12; j++) {
                        if (effect->mdlIdE[j] < 0) {
                            railB[i].linkMdlId = effect->mdlIdB[j];
                            effect->mdlIdE[j] = i;
                            break;
                        }
                    }
                }
            }
            else {
                Hu3DModelAttrSet(railB[i].mdlId, HU3D_ATTR_DISPOFF);
                if (railB[i].linkMdlId >= 0) {
                    for (j = 0; j < 12; j++) {
                        if (effect->mdlIdB[j] == railB[i].linkMdlId) {
                            Hu3DModelPosSet(railB[i].linkMdlId, railB[i].pos.x, -2000.0f, railB[i].pos.z);
                            railB[i].linkMdlId = -1;
                            effect->mdlIdE[j] = -1;
                            break;
                        }
                    }
                }
            }
            if (scr.y > 480.0f * (1.0f - effect->unk13A0)) {
                y = M765_CLAMP(-2.0f + railB[i].pos.y, -1000.0f, 0.0f);
                if (railB[i].pos.y >= -325.0f && y < -325.0f) {
                    PSMTXIdentity(mtx);
                    pos = railB[i].pos;
                    pos.y = -120.0f;
                    fn_1_D3D8(&pos, 1, mtx);
                    if (scr.x < 640.0f && scr.x > -64.0f && scr.y < 544.0f && scr.y > -64.0f) {
                        seNo = fn_1_5DC(0x6DB);
                        tmp = scr;
                        fn_1_80C(seNo, &tmp, 1, 1);
                    }
                }
                if (railB[i].pos.y >= lbl_1_data_460[i].pos.y && scr.x < 640.0f && scr.x > -64.0f && scr.y < 544.0f && scr.y > -64.0f) {
                    seNo = fn_1_5DC(0x6DA);
                    tmp = scr;
                    fn_1_80C(seNo, &tmp, 1, 1);
                }
                railB[i].pos.y = y;
                wave = (effect->unkC % 6) / 6.0f;
                wave = 8.0 * sin(M_PI * (360.0f * wave) / 180.0);
                pos = railB[i].pos;
                pos.x += wave;
                Hu3DModelPosSetV(railB[i].mdlId, &pos);
                rot = railB[i].rot;
                rot.x += (i % 4 == 0) ? 0.04f * M765_FRAND() : (i % 4 == 1) ? 0.04f * M765_FRAND() : (i % 4 == 2) ? -(0.04f * M765_FRAND()) : -(0.04f * M765_FRAND());
                rot.z += (i % 4 == 0) ? 0.04f * M765_FRAND() : (i % 4 == 1) ? -(0.04f * M765_FRAND()) : (i % 4 == 2) ? 0.04f * M765_FRAND() : -(0.04f * M765_FRAND());
                railB[i].rot = rot;
            }
            Hu3DModelRotSetV(railB[i].mdlId, &railB[i].rot);
            if (railB[i].linkMdlId >= 0) {
                Hu3DModelPosSetV(railB[i].linkMdlId, &railB[i].pos);
                Hu3DModelRotSetV(railB[i].linkMdlId, &railB[i].rot);
            }
        }
        else if (railB[i].linkMdlId >= 0) {
            for (j = 0; j < 12; j++) {
                if (effect->mdlIdB[j] == railB[i].linkMdlId) {
                    Hu3DModelPosSet(railB[i].linkMdlId, railB[i].pos.x, -2000.0f, railB[i].pos.z);
                    railB[i].linkMdlId = -1;
                    effect->mdlIdE[j] = -1;
                    break;
                }
            }
        }
    }
    rate = 0.05f + 0.8f * t;
    Hu3DMotionTimeSet(effect->mdlId10, rate * Hu3DMotionMaxTimeGet(effect->mdlId10));
    Hu3DModelObjPosGet(effect->mdlId10, "camea_cube", &effect->unk14);
    for (i = 29; i > 0; i--) {
        lbl_1_bss_14[i] = lbl_1_bss_14[i - 1];
    }
    lbl_1_bss_14[0] = effect->unk14;
    if (work->mode == 4) {
        camera->unk8 = 0;
        VECSubtract(&lbl_1_bss_14[29], &effect->unk14, &dir);
        mag = VECMag(&dir);
        if (mag != 0.0f) {
            camera->unk18 = effect->unk14;
            camera->unk18.y = 800.0f;
            camera->unk78 = 0.02f;
            VECNormalize(&dir, &dir);
            VECScale(&dir, &dir, 900.0f);
            VECAdd(&effect->unk14, &dir, &pos);
            pos.y = 2400.0f;
            if (t < 0.1f) {
                rate = t / 0.1f;
                rate = M765_CLAMP(rate, 0.0f, 1.0f);
                pos.x = camera->unk18.x + rate * (pos.x - camera->unk18.x);
            }
            else if (t > 0.8f) {
                rate = (t - 0.8f) / 0.1f;
                rate = 1.0f - M765_CLAMP(rate, 0.0f, 1.0f);
                pos.x = camera->unk18.x + rate * (pos.x - camera->unk18.x);
            }
            camera->unkC = pos;
        }
    }
    if (work->mode == 4) {
        if (camera->unk24.z < 500.0f && effect->cpu[0].unk16 == stage->mdlId3A[0]) {
            fn_1_B8B4(&effect->cpu[0], stage->mdlId38, "train02");
        }
        else if (camera->unk24.z > 700.0f && effect->cpu[0].unk16 == stage->mdlId38) {
            fn_1_B8B4(&effect->cpu[0], stage->mdlId3A[0], "train01");
        }
        if (camera->unk24.z < -2400.0f && effect->cpu[2].unk16 == stage->mdlId3E[0]) {
            fn_1_B8B4(&effect->cpu[2], stage->mdlId3E[1], "train00");
        }
        else if (camera->unk24.z > -2200.0f && effect->cpu[2].unk16 == stage->mdlId3E[1]) {
            fn_1_B8B4(&effect->cpu[2], stage->mdlId3E[0], "train00");
        }
    }
    for (i = 0; i < 3; i++) {
        cpuRet = fn_1_A308(&effect->cpu[i]);
    }
    for (i = 0; i < 9; i++) {
        fn_1_5A08(&effect->object[i]);
    }
    fn_1_4E3C(effect);
    pos = effect->hitPos;
    pos.y = lbl_1_data_6E8.y;
    Hu3DGLightPosSetV(effect->lightId, &pos, &lbl_1_data_6F4);
    rate = effect->hitCnt / 24.0f;
    rate = M765_CLAMP(rate, 0.0f, 1.0f);
    color.r = lbl_1_data_700.r * rate;
    color.g = lbl_1_data_700.g * rate;
    color.b = lbl_1_data_700.b * rate;
    color.a = lbl_1_data_700.a * rate;
    Hu3DGLightColorSet(effect->lightId, color.r, color.g, color.b, color.a);
    rate = 0.5f + 0.5f * (1.0f - rate);
    Hu3DAmbColorSet(0.6f * rate, 0.3f * rate, 0.3f * rate);
    if (work->mode == 4) {
        effect->time++;
    }
    effect->unkC++;
    return ret;
}

void fn_1_4A34(M765_EFFECT *effect)
{
    M765_WORK *work = effect->work;
    M765_PLAYER *player = &work->player[0];
    M765_RAIL *railA = effect->railA;
    M765_RAIL *railB = effect->railB;
    s32 i;
    s32 type;
    s32 no;
    float dist;
    float min;
    HuVecF dir;

    if ((HuPadBtnDown[0] & PAD_BUTTON_X) || (HuPadBtnDown[0] & PAD_BUTTON_Y)) {
        type = no = -1;
        min = 9999.99f;
        for (i = 0; i < 50; i++) {
            if (railA[i].active) {
                VECSubtract(&railA[i].pos, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist < min) {
                    type = 0;
                    no = i;
                    min = dist;
                }
            }
        }
        for (i = 0; i < 50; i++) {
            if (railB[i].active) {
                VECSubtract(&railB[i].pos, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist < min) {
                    type = 1;
                    no = i;
                    min = dist;
                }
            }
        }
        if (min < 200.0f) {
            if (type == 0) {
                railA[no].active = 0;
                Hu3DModelAttrSet(railA[no].mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_12--;
            }
            else {
                railB[no].active = 0;
                Hu3DModelAttrSet(railB[no].mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_10--;
            }
        }
        else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
            for (i = 0; i < 50; i++) {
                if (!railA[i].active) {
                    railA[i].pos = *player->unk60;
                    railA[i].pos.y = 0.0f;
                    Hu3DModelPosSetV(railA[i].mdlId, &railA[i].pos);
                    Hu3DModelAttrReset(railA[i].mdlId, HU3D_ATTR_DISPOFF);
                    railA[i].active = 1;
                    lbl_1_bss_12++;
                    break;
                }
            }
        }
        else {
            for (i = 0; i < 50; i++) {
                if (!railB[i].active) {
                    railB[i].pos = *player->unk60;
                    railB[i].pos.y = 0.0f;
                    Hu3DModelPosSetV(railB[i].mdlId, &railB[i].pos);
                    Hu3DModelAttrReset(railB[i].mdlId, HU3D_ATTR_DISPOFF);
                    railB[i].active = 1;
                    lbl_1_bss_10++;
                    break;
                }
            }
        }
    }
    if (player->unk60->y < -150.0f) {
        player->unk60->y = 800.0f;
        player->mgPlayer->actor->velY = 0.0f;
        MgPlayerModeSet(player->mgPlayer, 0);
    }
}

void fn_1_4E3C(M765_EFFECT *effect)
{
    M765_WORK *work = effect->work;
    M765_CAMERA *camera = &work->camera;
    HuVecF pos;
    HuVecF diff;
    s16 particleId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 j;
    s32 slot;
    M765_PLAYER *player;
    float t;
    float s;
    float alpha;
    float dist;
    effect->hitCnt = 0;
    effect->hitPos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    for (i = 0; i < 4; i++) {
        if (effect->blastTime[i] == 0) {
            continue;
        }
        if (effect->blastTime[i] == 1) {
            pos = effect->blastPos[i];
            Hu3DModelPosSetV(effect->blastMdlId[i], &pos);
            Hu3DMotionTimeSet(effect->blastMdlId[i], 0.0f);
            Hu3DModelAttrReset(effect->blastMdlId[i], HU3D_ATTR_DISPOFF);
            fn_1_79A0(camera, 10, 10.0f, 0.95f, 90.0f);
        }
        if (effect->blastTime[i] < 20) {
            for (j = 0; j < 20; j++) {
                if (effect->cnt[i * 20 + j] == 0) {
                    effect->cnt[i * 20 + j] = 1;
                    break;
                }
            }
            for (j = 0; j < 4; j++) {
                player = &work->player[j];
                if (!player->unk74 && !player->unk78) {
                    VECSubtract(&effect->blastPos[i], player->unk60, &diff);
                    dist = VECMag(&diff);
                    if (dist < 80.0f) {
                        player->modeTime = 0;
                        player->mode = 10;
                        player->time = 0;
                        player->subMode = 0;
                    }
                }
            }
        }
        if (effect->blastTime[i]++ > 30) {
            Hu3DModelAttrSet(effect->blastMdlId[i], HU3D_ATTR_DISPOFF);
            effect->blastTime[i] = 0;
        }
    }
    particleId = effect->particleId;
    particle = Hu3DData[particleId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        if (effect->cnt[i]) {
            slot = i / 20;
            t = effect->cnt[i] / 10.0f;
            s = effect->blastTime[slot] / 30.0f;
            if (effect->blastTime[slot] == 0) {
                s = 1.0f;
            }
            pos.x = effect->blastPos[slot].x + 10.0f * ((frand() % 65535) / 65535.0f) - 5.0f;
            pos.y = 200.0f * s + (effect->blastPos[slot].y + 250.0f * t);
            pos.z = effect->blastPos[slot].z + 10.0f * ((frand() % 65535) / 65535.0f) - 5.0f;
            data->pos.x = pos.x;
            data->pos.y = pos.y;
            data->pos.z = pos.z;
            data->cameraBit = camera->cameraBit;
            data->scale = 100.0f + 250.0f * (1.0f - t * t) + 5.0f * ((frand() % 65535) / 65535.0f);
            data->scale *= 0.3f + 0.7f * sin(M_PI * (180.0f * (s * s)) / 180.0);
            data->color.r = 127.0f + 128.0f * (1.0f - t);
            data->color.g = 8.0f + 16.0f * (1.0f - t);
            data->color.b = 8.0f + 16.0f * (1.0f - t);
            if (t < 0.5f) {
                alpha = 1.0f;
            } else {
                alpha = 1.0f - (t - 0.5f) / 0.5f;
            }
            data->color.a = 255.0f * ((1.0f - s) * alpha);
            if (effect->cnt[i]++ > 10) {
                effect->cnt[i] = 0;
                data->scale = 0.0f;
            }
            effect->hitCnt++;
            VECAdd(&effect->hitPos, &data->pos, &effect->hitPos);
        } else {
            data->scale = 0.0f;
        }
    }
    if (effect->hitCnt) {
        VECScale(&effect->hitPos, &effect->hitPos, 1.0f / effect->hitCnt);
    }
}

/* Almost matching: the target uses r4 instead of r3 as its scratch register (r3, the unused
   first parameter, seems to stay live). Everything else matches. */
void fn_1_5688(void *unused, s16 *arg)
{
    arg = (s16 *)(uintptr_t)(u32)(uintptr_t)arg;
    M765_WORK *work = lbl_1_bss_0;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    M765_OBJECT *object;
    s32 i;
    s16 *p;
    s32 no;
    s32 seNo;
    HuVecF *tmpP;
    HuVecF pos;
    HuVecF scr;
    HuVecF tmp;
    if (arg) {
        p = arg;
        no = *p;
        if (no >= 0 && no < 9) {
            object = &effect->object[no];
            if (object->mode == 2) {
                for (i = 0; i < 4; i++) {
                    if (effect->blastTime[i] == 0) {
                        object->time = 300;
                        pos = object->pos;
                        pos.y += 75.0f;
                        effect->blastTime[i] = 1;
                        effect->blastPos[i] = pos;
                        break;
                    }
                }
                if (work->mode == 4) {
                    Hu3D3Dto2D(&object->pos, camera->cameraBit, &scr);
                    seNo = fn_1_5DC(0x6D9);
                    tmp = scr;
                    tmpP = &tmp;
                    fn_1_80C(seNo, tmpP, 1, 1);
                }
                object->time = 300;
                if (object->col) {
                    MgPlayerColDisable(object->col);
                    object->col = NULL;
                }
            }
        }
    }
}

void fn_1_581C(M765_OBJECT *object, s16 no, M765_EFFECT *effect)
{
    M765_EFFECT *eff = effect;
    M765_WORK *work = eff->work;
    M765_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    memset(object, 0, sizeof(M765_OBJECT));
    object->effect = effect;
    object->no = no;
    object->no2 = no;
    if (object == &effect->object[0]) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F001A), HU_MEMNUM_OVL, HEAP_MODEL));
        object->mdlId = mdlId;
    }
    else {
        mdlId = Hu3DModelLink(effect->object[0].mdlId);
        object->mdlId = mdlId;
    }
    object->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DModelPosSetV(mdlId, &object->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, work->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 4.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    object->col = NULL;
}

void fn_1_5998(M765_OBJECT *object)
{
    M765_EFFECT *effect = object->effect;
    M765_WORK *work = effect->work;
    if (object->col) {
        MgPlayerColDisable(object->col);
        object->col = NULL;
    }
    Hu3DModelKill(object->mdlId);
    memset(object, 0, sizeof(M765_OBJECT));
}

void fn_1_5A08(M765_OBJECT *object)
{
    M765_EFFECT *effect = object->effect;
    M765_WORK *work = effect->work;
    M765_CAMERA *camera = &work->camera;
    Mtx mtx;
    MGACTOR_PARAM param;
    HuVecF diff;
    HuVecF a;
    HuVecF b;
    HuVecF c;
    HuVecF old;
    HuVecF new;
    float t;
    float dist;
    MtxPtr src;
    M765_PLAYER *player;
    s32 i;
    if (!object->active || !object->cpu) {
        Hu3DModelAttrSet(object->mdlId, HU3D_ATTR_DISPOFF);
        object->active = 0;
        object->cpu = NULL;
        object->mode = 0;
        object->time = 0;
        return;
    }
    switch (object->mode) {
        case 0:
            Hu3DModelScaleSet(object->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DMotionSpeedSet(object->mdlId, 0.5f);
            if (!object->col) {
                param.height = 80.0f;
                param.radius = 40.0f;
                param.param = 0;
                param.type = 0;
                param.attr = 12;
                param.narrowHook = NULL;
                param.correctHookParam = (int)&object->no2;
                param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_5688;
                object->col = MgActorCreate(&param, object->mdlId);
                MgActorPosSet(object->col, &object->pos);
                MgActorGravitySet(object->col, 0.0f);
            }
            object->mode++;
            object->time = 0;
        case 1:
            object->pos = object->cpu->pos58;
            t = object->time / 15.0f;
            Hu3DModelScaleSet(object->mdlId, 0.7f * t, 0.7f * t, 0.7f * t);
            Hu3DModelAttrReset(object->mdlId, HU3D_ATTR_DISPOFF);
            src = Hu3DData[object->cpu->mdlId1].mtx;
            a.x = src[0][2];
            a.y = src[1][2];
            a.z = src[2][2];
            VECNormalize(&a, &a);
            b.x = src[0][1];
            b.y = src[1][1];
            b.z = src[2][1];
            VECNormalize(&b, &b);
            c.x = src[0][0];
            c.y = src[1][0];
            c.z = src[2][0];
            VECNormalize(&c, &c);
            mtx[0][0] = a.x;
            mtx[1][0] = a.y;
            mtx[2][0] = a.z;
            mtx[0][1] = b.x;
            mtx[1][1] = b.y;
            mtx[2][1] = b.z;
            mtx[0][2] = c.x;
            mtx[1][2] = c.y;
            mtx[2][2] = c.z;
            PSMTXCopy(mtx, Hu3DData[object->mdlId].mtx);
            if (object->time >= 15) {
                Hu3DModelScaleSet(object->mdlId, 0.7f, 0.7f, 0.7f);
                fn_1_D3D8(&object->cpu->pos58, 0, Hu3DData[object->cpu->mdlId1].mtx);
                VECScale(&a, &object->vel, 15.0f);
                object->mode++;
                object->time = 0;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                if (!player->unk74 && !player->unk78) {
                    VECSubtract(&object->pos, player->unk60, &diff);
                    dist = VECMag(&diff);
                    if (dist < 40.0f) {
                        player->modeTime = 0;
                        player->mode = 10;
                        player->time = 0;
                        player->subMode = 0;
                    }
                }
            }
            old = object->pos;
            VECAdd(&object->pos, &object->vel, &object->pos);
            new = object->pos;
            VECNormalize(&object->vel, &diff);
            VECScale(&diff, &diff, 40.0f);
            VECAdd(&new, &diff, &new);
            VECSubtract(&old, &diff, &old);
            VECScale(&object->vel, &object->vel, 1.005f);
            if (object->time >= 300) {
                object->mode++;
                object->time = 0;
            }
            break;
        case 3:
            if (object->col) {
                MgPlayerColDisable(object->col);
                object->col = NULL;
            }
            Hu3DModelAttrSet(object->mdlId, HU3D_ATTR_DISPOFF);
            object->mode = 0;
            object->time = 0;
            object->active = 0;
            break;
    }
    if (object->col) {
        MgActorPosSetRaw(object->col, &object->pos);
    }
    Hu3DModelRotSetV(object->mdlId, &object->rot);
    object->time++;
}
