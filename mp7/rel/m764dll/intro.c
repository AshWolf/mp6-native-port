#include "REL/nomath.h"
#include "REL/m764dll.h"

HuVecF lbl_1_bss_728;
HuVecF lbl_1_bss_71C;
s32 lbl_1_bss_718;

void fn_1_BE28(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    s32 i;
    M764_PLAYER *player;
    HuVecF pos;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    pos = (HuVecF) { 0.0f, 4050.0f, 0.0f };
    Hu3DModelPosSetV(stage->mdlId2, &pos);
    Hu3DModelAttrReset(stage->mdlId2, HU3D_ATTR_DISPOFF);
    lbl_1_bss_728 = pos;
    Hu3DMotionSet(stage->mdlId, stage->motId[5]);
    pos.y += 1340.0f;
    pos.z += -1520.0f;
    Hu3DModelPosSetV(stage->mdlId, &pos);
    lbl_1_bss_71C = pos;
    Hu3DModelRotSet(stage->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(stage->mdlId, HU3D_ATTR_DISPOFF);
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 5590.0f, -590.0f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 5560.0f, -1520.0f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    Hu3DCameraPerspectiveSet(camera->cameraBit, 40.0f, 20.0f, 50000.0f, 1.2f);
    fn_1_1148(work, 0);
    Hu3DModelAttrSet(effect->mdlId[5], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        player->unk34 = player->unk40 = (HuVecF) { 200.0f * player->unk10 - 300.0f, -400.0f, 60.0f };
    }
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DModelShadowMapSet(stage->mdlId2);
    Hu3DModelShadowSet(stage->mdlId);
    shadowPos = (HuVecF) { 0.0f, 10000.0f, -100.0f };
    shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
    shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    work->unk10 = 0;
    work->unk14 = 0;
    lbl_1_bss_718 = -1;
}

s32 fn_1_C27C(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    s32 i;
    M764_PLAYER *player;
    float t;
    HuVecF pos;
    switch (work->unk10) {
        case 0:
            if (lbl_1_bss_718 < 0) {
                lbl_1_bss_718 = fn_1_5DC(0x6CE);
            }
            if (work->unk14 == 40) {
                Hu3DMotionShiftSet(stage->mdlId, stage->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (work->unk14 == 20) {
                fn_1_5DC(0x34F);
            }
            else if (work->unk14 >= 30) {
                camera->unk8 = 1;
                camera->unk78 = 30.0f;
                camera->unkC = (HuVecF) { 0.0f, 5680.0f, 2200.0f };
                camera->unk18 = (HuVecF) { 0.0f, 5560.0f, -1520.0f };
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 >= 30) {
                camera->unk8 = 1;
                camera->unk78 = 90.0f;
                camera->unkC = (HuVecF) { 0.0f, 200.0f, 2000.0f };
                camera->unk18 = (HuVecF) { 0.0f, 100.0f, 0.0f };
                if (work->seNo < 0) {
                    work->seNo = fn_1_5DC(0x6D2);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (work->unk14 == 15 && lbl_1_bss_718 >= 0) {
                fn_1_604(lbl_1_bss_718);
                lbl_1_bss_718 = -1;
            }
            if (work->unk14 >= 80) {
                for (i = 0; i < 4; i++) {
                    player = &work->player[i];
                    Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                }
                fn_1_1148(work, 1);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            t = work->unk14 / 60.0f;
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                player->unk34.y = -400.0f * (1.0f - t);
            }
            if (work->unk14 >= 60) {
                for (i = 0; i < 4; i++) {
                    player = &work->player[i];
                    Hu3DMotionSpeedSet(player->mdlId, 0.0f);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            Hu3DModelAttrReset(effect->mdlId[5], HU3D_ATTR_DISPOFF);
            camera->unk78 = 0.4f;
            camera->unk8 = 0;
            work->unk10 = 0;
            work->unk14 = 0;
            return 1;
    }
    PSVECAdd(&lbl_1_bss_728, &work->unk1038, &pos);
    Hu3DModelPosSetV(stage->mdlId2, &pos);
    PSVECAdd(&lbl_1_bss_71C, &work->unk1038, &pos);
    Hu3DModelPosSetV(stage->mdlId, &pos);
    work->unk14++;
    return 0;
}
