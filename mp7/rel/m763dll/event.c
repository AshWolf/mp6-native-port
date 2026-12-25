#include "REL/nomath.h"
#include "REL/m763dll.h"

M763_PLAYER *lbl_1_data_638[4] = { NULL, NULL, NULL, NULL };

extern s16 lbl_1_bss_38;
extern s32 lbl_1_bss_24[5];
extern float lbl_1_bss_20;

void fn_1_F6A4(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    s32 i;
    M763_PLAYER *player;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    Hu3DModelPosSet(stage->mdlId46[0], -2000.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(stage->mdlId46[0], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(stage->mdlId46[1], -3000.0f, 500.0f, 0.0f);
    Hu3DModelScaleSet(stage->mdlId46[1], 0.75f, 0.75f, 0.75f);
    Hu3DModelAttrReset(stage->mdlId46[1], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(stage->mdlId46[2], -2000.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(stage->mdlId46[2], HU3D_ATTR_DISPOFF);
    Hu3DMotionSet(stage->mdlId36, stage->motId[5]);
    Hu3DModelPosSet(stage->mdlId36, -2000.0f, 355.0f, 0.0f);
    Hu3DModelRotSet(stage->mdlId36, 0.0f, 90.0f, 0.0f);
    Hu3DModelAttrReset(stage->mdlId36, HU3D_ATTR_DISPOFF);
    stage->unk54 = 5500.0f;
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { -945.0f, 823.0f, 0.0f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { -2000.0f, 823.0f, 0.0f };
    camera->unkC = (HuVecF) { -745.0f, 542.0f, 0.0f };
    camera->unk18 = (HuVecF) { -2000.0f, 423.0f, 0.0f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    Hu3DCameraPerspectiveSet(camera->cameraBit, 30.0f, 20.0f, 50000.0f, 1.2f);
    sub->unk18 = sub->unk1C = 0.7f;
    fn_1_15D4(work, 0);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        fn_1_48E0(player, 0, 0);
        player->pos->x = player->unk54->x = 200.0f;
        player->pos->y = 1500.0f;
        player->velY = 0.0f;
        player->rot->y = *player->unk58 = -90.0f;
        Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DModelShadowMapSet(stage->mdlId46[0]);
    Hu3DModelShadowSet(stage->mdlId36);
    shadowPos = (HuVecF) { -1500.0f, 10000.0f, 200.0f };
    shadowTarget = (HuVecF) { -1500.0f, 100.0f, 0.0f };
    shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    if (work->seNo < 0) {
        work->seNo = fn_1_5EC(0x6CD);
    }
}

s32 fn_1_FB8C(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    s32 i;
    M763_PLAYER *player;
    float t;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    switch (work->unk10) {
        case 0:
            if (work->unk14 == 40) {
                lbl_1_bss_20 = 0.0f;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (work->unk14 == 1) {
                Hu3DMotionShiftSet(stage->mdlId36, stage->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            else if (work->unk14 == 20) {
                fn_1_5EC(0x34F);
            }
            else if (work->unk14 >= 30) {
                camera->unk8 = 1;
                camera->unk78 = 50.0f;
                camera->unkC = (HuVecF) { 5860.0f, 1300.0f, 0.0f };
                camera->unk18 = (HuVecF) { -570.0f, 150.0f, 0.0f };
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 >= 40) {
                Hu3DMotionShiftSet(stage->mdlId36, stage->motId[5], 0.0f, 20.0f, HU3D_MOTATTR_LOOP);
                camera->unk88 = 0;
                camera->unk84 = 0;
                camera->unkC = (HuVecF) { 100.0f, 7290.0f, 12560.0f };
                camera->unk18 = (HuVecF) { 0.0f, 0.0f, 0.0f };
                camera->unk78 = 80.0f;
                lbl_1_bss_24[0] = lbl_1_bss_24[1] = lbl_1_bss_24[2] = lbl_1_bss_24[3] = 0;
                for (i = 0; i < 4; i++) {
                    player = &work->player[i];
                    Hu3DModelShadowSet(player->mdlId);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            t = work->unk14 / 60.0f;
            t = (t > 1.0f) ? 1.0 : ((t < 0.0) ? 0.0 : t);
            stage->unk54 = 5500.0f - 5750.0f * t;
            if (work->unk14 == 20) {
                Hu3DModelShadowMapReset(stage->mdlId46[0]);
                Hu3DModelShadowReset(stage->mdlId36);
                shadowPos = (HuVecF) { 0.0f, 20000.0f, 100.0f };
                shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
                shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
                Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
                Hu3DShadowTPLvlSet(0.0f);
            }
            else if (work->unk14 >= 30) {
                t = (work->unk14 - 30) / 30.0f;
                t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
                HuSprTPLvlSet(work->sprGrpId, 0, 0.4f * t);
            }
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                if (work->unk14 == 60) {
                    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                    fn_1_48E0(player, 0, 7);
                }
                else if (work->unk14 > 60) {
                    player->velY -= 0.75f;
                    player->pos->y += player->velY;
                    if (player->no == 0) {
                        t = (player->pos->y > 800.0f) ? 1.0f : player->pos->y / 800.0f;
                        t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
                        Hu3DShadowTPLvlSet(0.5f * t);
                    }
                    if (!lbl_1_bss_24[i] && player->pos->y <= 0.0f) {
                        Hu3DShadowTPLvlSet(0.5f);
                        player->pos->y = 0.0f;
                        player->motNo = 3;
                        player->motLoop = 0;
                        lbl_1_bss_24[i] = 1;
                        omVibrate(player->no, 30, 7, 3);
                        fn_1_9EC8(camera, 10, 10.0f, 0.95f, 90.0f);
                    }
                }
            }
            if (lbl_1_bss_24[0] && lbl_1_bss_24[1] && lbl_1_bss_24[2] && lbl_1_bss_24[3]) {
                lbl_1_bss_24[0] = lbl_1_bss_24[1] = lbl_1_bss_24[2] = lbl_1_bss_24[3] = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                if (work->unk14 == 15) {
                    player->motNo = 4;
                    player->motLoop = 1;
                }
                else if (work->unk14 == 90) {
                    player->motNo = 5;
                    player->motLoop = 0;
                }
                else if (work->unk14 == 120) {
                    player->motNo = 0;
                    player->motLoop = 1;
                }
                else if (work->unk14 == 140) {
                    player->motNo = 6;
                    player->motLoop = 0;
                }
                else if (work->unk14 >= 185 && work->unk14 < 215) {
                    player->motNo = 2;
                    player->motLoop = 0;
                    t = (work->unk14 - 185) / 30.0f;
                    player->rot->y = *player->unk58 = -90.0f + 180.0f * t;
                }
                else if (work->unk14 >= 215) {
                    player->motNo = 0;
                    player->motLoop = 1;
                }
            }
            if (work->unk14 == 120) {
                sub->a[0].dur = sub->a[1].dur = sub->a[2].dur = 60;
            }
            else if (work->unk14 >= 215) {
                for (i = 0; i < 6; i++) {
                    Hu3DModelShadowSet(effect->objA[i].mdlIdE);
                }
                fn_1_15D4(work, 1);
                camera->unk8 = 0;
                camera->unk78 = 0.4f;
                return 1;
            }
            break;
    }
    if (work->unk10 >= 2) {
        lbl_1_bss_20 = (0.01f + lbl_1_bss_20 > 1.0f) ? 1.0f : ((0.01f + lbl_1_bss_20 < 0.0f) ? 0.0f : 0.01f + lbl_1_bss_20);
        t = 1.0f - lbl_1_bss_20;
        t *= t;
        Hu3DCameraPerspectiveSet(camera->cameraBit, 5.0f + 25.0f * t, 20.0f, 50000.0f, 1.2f);
    }
    work->unk14++;
    return 0;
}

void fn_1_10734(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    s32 i;
    M763_PLAYER *player;
    lbl_1_data_638[0] = lbl_1_data_638[1] = lbl_1_data_638[2] = lbl_1_data_638[3] = NULL;
    lbl_1_bss_38 = 0;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk68) {
            lbl_1_data_638[lbl_1_bss_38] = player;
            lbl_1_bss_38++;
        }
    }
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_10830(M763_WORK *work)
{
    if (lbl_1_bss_38) {
        return fn_1_10880(work);
    }
    else {
        return fn_1_10A94(work);
    }
}
