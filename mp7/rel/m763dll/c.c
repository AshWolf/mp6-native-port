#include "REL/nomath.h"
#include "REL/m763dll.h"

s16 lbl_1_data_70[16] = { 0, 0, 0, 0, 0, 1, 1, 1, 0, 2, 0, 0, 0, 0, 0, 0 };
s16 lbl_1_data_90[3] = { -1, -1, -1 };
float lbl_1_data_98[13] = { -1500.0f, 0.0f, 1500.0f, 3000.0f, 4500.0f, 7500.0f, 12000.0f, 13500.0f, 15000.0f, 16500.0f, 18000.0f, 19500.0f,
    21000.0f };
float lbl_1_data_CC[3] = { 5575.0f, 6000.0f, 6425.0f };
float lbl_1_data_D8[1] = { 8250.0f };

void fn_1_1BF8(M763_EFFECT *effect, M763_WORK *work)
{
    M763_CAMERA *camera = &work->camera;
    s16 mdlId;
    s16 mdlId2;
    HSF_MATERIAL *material;
    s32 i;
    s16 n0;
    s16 n1;
    s16 n2;
    s32 j;
    s32 num;
    float x;
    memset(effect, 0, sizeof(M763_EFFECT));
    effect->work = work;
    effect->unk14 = 0;
    lbl_1_data_90[0] = lbl_1_data_90[1] = lbl_1_data_90[2] = -1;
    effect->seNo[0] = effect->seNo[1] = effect->seNo[2] = -1;
    n0 = n1 = n2 = 0;
    for (i = 0; i < 16; i++) {
        x = 0.0f;
        switch (lbl_1_data_70[i]) {
            case 0:
                if (lbl_1_data_90[0] >= 0) {
                    effect->mdlId1C[i] = mdlId = Hu3DModelLink(lbl_1_data_90[0]);
                }
                else {
                    effect->mdlId1C[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0004), HU_MEMNUM_OVL, HEAP_MODEL));
                }
                if (lbl_1_data_90[0] < 0) {
                    lbl_1_data_90[0] = mdlId;
                }
                effect->mdlIdA[i] = mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0005), HU_MEMNUM_OVL, HEAP_MODEL));
                x = lbl_1_data_98[n0++];
                break;
            case 1:
                effect->mdlId1C[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0006), HU_MEMNUM_OVL, HEAP_MODEL));
                if (lbl_1_data_90[1] < 0) {
                    lbl_1_data_90[1] = mdlId;
                }
                effect->mdlIdA[i] = mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0007), HU_MEMNUM_OVL, HEAP_MODEL));
                x = lbl_1_data_CC[n1++];
                break;
            case 2:
                effect->mdlId1C[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0008), HU_MEMNUM_OVL, HEAP_MODEL));
                if (lbl_1_data_90[2] < 0) {
                    lbl_1_data_90[2] = mdlId;
                }
                effect->mdlIdA[i] = mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0009), HU_MEMNUM_OVL, HEAP_MODEL));
                x = lbl_1_data_D8[n2++];
                break;
            default:
                mdlId = -1;
                break;
        }
        if (mdlId >= 0) {
            Hu3DModelPosSet(mdlId, x, 0.0f, 0.0f);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlId, camera->cameraBit);
            Hu3DModelLayerSet(mdlId, 0);
            Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelShadowMapSet(mdlId);
            Hu3DMotionSpeedSet(mdlId, 1.0f);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelPosSet(mdlId2, x, 0.0f, 0.0f);
            Hu3DModelRotSet(mdlId2, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlId2, camera->cameraBit);
            Hu3DModelLayerSet(mdlId2, 0);
            Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(mdlId2, 1.0f);
            Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(mdlId2, HU3D_MOTATTR_PAUSE);
            if (lbl_1_data_70[i] == 1) {
                Hu3DMotionSpeedSet(mdlId, (n1 == 1) ? 0.55f : (n1 == 2) ? 0.25f : 0.45f);
                Hu3DMotionSpeedSet(mdlId2, (n1 == 1) ? 0.55f : (n1 == 2) ? 0.25f : 0.45f);
            }
            Hu3DModelAttrReset(mdlId2, HU3D_ATTR_DISPOFF);
            material = Hu3DData[mdlId2].hsf->material;
            num = Hu3DData[mdlId2].hsf->materialNum;
            for (j = 0; j < num; material++, j++) {
                material->color[0] = material->color[1] = material->color[2] = 0;
                material->invAlpha = 1.0f;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        fn_1_EAB8(&effect->objA[i], i, effect);
    }
    for (i = 0; i < 5; i++) {
        fn_1_E3AC(&effect->objB[i], effect);
    }
    fn_1_B630(&effect->sub, effect);
    CharEffectLayerSet(4);
}

void fn_1_2250(M763_EFFECT *effect)
{
    s32 i;
    fn_1_BA5C(&effect->sub);
    for (i = 0; i < 5; i++) {
        fn_1_E5C0(&effect->objB[i]);
    }
    for (i = 0; i < 6; i++) {
        fn_1_ED68(&effect->objA[i]);
    }
    for (i = 0; i < 16; i++) {
        Hu3DModelKill(effect->mdlIdA[i]);
        Hu3DModelKill(effect->mdlId1C[i]);
    }
    memset(effect, 0, sizeof(M763_EFFECT));
}

static inline void fn_1_2314_SePos(M763_EFFECT *effect, s32 i, HuVecF pos)
{
    HuVecF *p = &pos;
    fn_1_81C(effect->seNo[i], p, 0, 1);
}

s32 fn_1_2314(M763_EFFECT *effect)
{
    HuVecF v;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    s32 i;
    s32 frames = 3600;
    float dist = 16500.0f;
    float speed = dist / frames;
    s32 result;
    switch (effect->unk4) {
        case 0:
            effect->unk10 = 0.0f;
            effect->unk18 = 11500.0f + 150.0f * ((frand() % 65535) / 65535.0f);
            effect->unk4 = 1;
            effect->unk8 = 0;
        case 1:
            if (work->mode == 4) {
                effect->unk4 = 2;
                effect->unk8 = 0;
            }
            break;
        case 2:
            effect->unk10 += speed;
            if (effect->unk10 >= 16500.0f) {
                effect->unk10 = 16500.0f;
            }
            break;
        case 3:
            break;
    }
    if (effect->unk10 >= 1475.0f && effect->unk10 < 4525.0f) {
        for (i = 0; i < 6; i++) {
            fn_1_EDDC(&effect->objA[i]);
        }
    }
    if (work->mode < 4) {
        sub->unk1C = sub->unk18;
        effect->unkC = 0;
    }
    else if (effect->unk10 < 2600.0f) {
        sub->unk18 = 0.7f;
        sub->unk20 = 0.01f;
        effect->unkC = 1;
    }
    else if (effect->unk10 < 4300.0f) {
        sub->unk18 = 0.0f;
        effect->unkC = 2;
    }
    else if (effect->unk10 < 5000.0f) {
        if (sub->unk18 <= 0.0f) {
            fn_1_9EC8(camera, 120, 5.0f, 0.99f, 90.0f);
        }
        sub->unk18 = 0.8f;
        sub->unk20 = 0.03f;
        effect->unkC = 3;
    }
    else if (effect->unk10 < 7200.0f) {
        sub->unk18 = 0.0f;
        effect->unkC = 4;
    }
    else if (effect->unk10 < 11500.0f) {
        if (sub->unk18 <= 0.0f) {
            fn_1_9EC8(camera, 120, 5.0f, 0.99f, 90.0f);
        }
        sub->unk18 = 0.57f;
        sub->unk20 = 0.02f;
        effect->unkC = 5;
    }
    else if (effect->unk10 < 13500.0f) {
        sub->unk18 = 0.0f;
        sub->unk20 = 0.01f;
        effect->unkC = 6;
    }
    else if (effect->unk10 < 15500.0f) {
        if (sub->unk18 <= 0.0f) {
            fn_1_9EC8(camera, 120, 5.0f, 0.99f, 90.0f);
        }
        sub->unk18 = 0.7f;
        sub->unk20 = 0.03f;
        sub->unk3C = 1;
        effect->unkC = 7;
    }
    else {
        if (sub->unk18 <= 1.0f) {
            fn_1_9EC8(camera, 30, 5.0f, 0.99f, 90.0f);
        }
        sub->unk18 = 1.2f;
        sub->unk20 = 0.005f;
        sub->unk3C = 1;
        effect->unkC = 8;
    }
    fn_1_BB0C(&effect->sub);
    if (effect->unk10 >= 10500.0f && effect->unk10 < 14000.0) {
        if (effect->unk10 >= effect->unk18 && effect->unk14 < 5) {
            for (i = 0; i < 5; i++) {
                if (effect->objB[i].unk1C == 0) {
                    effect->objB[i].unk1C = 1;
                    break;
                }
            }
            effect->unk14++;
            effect->unk18 = 11500.0f + 300.0f * effect->unk14 + 150.0f * ((frand() % 65535) / 65535.0f);
        }
        for (i = 0; i < 5; i++) {
            fn_1_E608(&effect->objB[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        HuVecF scr;
        HuVecF pos = { 0.0f, 0.0f, 0.0f };
        HuVecF *p;
        pos.x = lbl_1_data_CC[i];
        p = &pos;
        v = *p;
        Hu3D3Dto2D(&v, camera->cameraBit, &scr);
        if (effect->seNo[i] < 0 && work->mode == 4 && scr.x < 640.0f && scr.x > -64.0f) {
            effect->seNo[i] = fn_1_5EC(0x6CA);
        }
        if (effect->seNo[i] >= 0) {
            fn_1_2314_SePos(effect, i, scr);
            if (work->mode != 4 || !(scr.x < 640.0f) || !(scr.x > -64.0f)) {
                fn_1_614(effect->seNo[i]);
                effect->seNo[i] = -1;
            }
        }
    }
    effect->unk8++;
    result = 0;
    return result;
}
