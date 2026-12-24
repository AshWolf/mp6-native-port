#include "REL/nomath.h"
#include "REL/m764dll.h"

M764_PLAYER *lbl_1_data_368[4] = { NULL, NULL, NULL, NULL };
HuVecF lbl_1_bss_74C;
HuVecF lbl_1_bss_740;
s32 lbl_1_bss_73C;
s16 lbl_1_bss_738;

#define WINSTAR_SET(no, value)                \
    {                                         \
        s32 playerNo = no;                    \
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {           \
            GwPlayer[(playerNo) & 3].mgCoinBonus = value; \
        }                                     \
    }

void fn_1_C710(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    s32 i;
    M764_PLAYER *player;
    lbl_1_data_368[0] = lbl_1_data_368[1] = lbl_1_data_368[2] = lbl_1_data_368[3] = NULL;
    lbl_1_bss_738 = 0;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk70) {
            lbl_1_data_368[lbl_1_bss_738] = player;
            lbl_1_bss_738++;
        }
    }
    work->unk10 = 0;
    work->unk14 = 0;
    lbl_1_bss_73C = -1;
}

s32 fn_1_C810(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    HuVecF pos;
    VECAdd(&lbl_1_bss_74C, &work->unk1038, &pos);
    Hu3DModelPosSetV(stage->mdlId2, &pos);
    VECAdd(&lbl_1_bss_740, &work->unk1038, &pos);
    Hu3DModelPosSetV(stage->mdlId, &pos);
    if (lbl_1_bss_738) {
        return fn_1_C8AC(work);
    }
    else {
        return fn_1_CB14(work);
    }
}

s32 fn_1_C8AC(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    s32 i;
    switch (work->unk10) {
        case 0:
            if (work->unk14 >= 60) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 2:
            if (!WipeCheckEnd()) {
                fn_1_CD5C(work);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (!WipeCheckEnd()) {
                if (lbl_1_bss_73C < 0) {
                    lbl_1_bss_73C = fn_1_5DC(0x6CE);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            for (i = 0; i < lbl_1_bss_738; i++) {
                lbl_1_data_368[i]->motNoNext = 5;
                lbl_1_data_368[i]->motLoop = 0;
            }
            Hu3DMotionShiftSet(stage->mdlId, stage->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            fn_1_7B4(0x68);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 5:
            if (work->unk14 >= 240) {
                if (lbl_1_bss_73C >= 0) {
                    fn_1_604(lbl_1_bss_73C);
                    lbl_1_bss_73C = -1;
                }
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

s32 fn_1_CB14(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    switch (work->unk10) {
        case 0:
            if (work->unk14 >= 60) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (!WipeCheckEnd()) {
                fn_1_CD5C(work);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (!WipeCheckEnd()) {
                if (lbl_1_bss_73C < 0) {
                    lbl_1_bss_73C = fn_1_5DC(0x6CE);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            Hu3DMotionShiftSet(stage->mdlId, stage->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            fn_1_7B4(0x69);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 4:
            if (work->unk14 == 3) {
                fn_1_5DC(0x34D);
            }
            else if (work->unk14 >= 175) {
                WipeCreate(WIPE_MODE_OUT, 0x89, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (!WipeCheckEnd()) {
                MgSeqModeSet(10);
                if (lbl_1_bss_73C >= 0) {
                    fn_1_604(lbl_1_bss_73C);
                    lbl_1_bss_73C = -1;
                }
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

void fn_1_CD5C(M764_WORK *work)
{
    M764_STAGE *stage = &work->stage;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    M764_PLAYER *player;
    s32 i;
    s32 n;
    HuVecF pos;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF shadowPos2;
    HuVecF shadowTarget2;
    HuVecF shadowUp2;
    effect->mode = 0;
    effect->time = 0;
    pos = (HuVecF) { 0.0f, 4050.0f, 0.0f };
    lbl_1_bss_74C = pos;
    pos.y += 1340.0f;
    pos.z += -1220.0f;
    Hu3DModelPosSetV(stage->mdlId, &pos);
    lbl_1_bss_740 = pos;
    Hu3DModelRotSet(stage->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DMotionSet(stage->mdlId, stage->motId[0]);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(effect->cpu[i].mdlId0, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(effect->cpu[i].mdlId1, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(effect->cpu[i].mdlId3, HU3D_ATTR_DISPOFF);
    }
    fn_1_1148(work, 0);
    Hu3DModelAttrSet(effect->mdlId[5], HU3D_ATTR_DISPOFF);
    if (lbl_1_bss_738) {
        for (i = 0, n = 0; i < 4; i++) {
            player = &work->player[i];
            if (player->unk70) {
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                player->mode = 50;
                player->motNoNext = 0;
                player->motLoop = 1;
                Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                Hu3DModelShadowSet(player->mdlId);
                player->unk34.z = -300.0f;
                player->unk34.y = 5035.0f;
                player->rotY = 0.0f;
                switch (lbl_1_bss_738) {
                    case 1:
                        player->unk34.x = 0.0f;
                        break;
                    case 2:
                        player->unk34.x = 100.0f - 200.0f * n;
                        break;
                    case 3:
                        player->unk34.x = 200.0f - 200.0f * n;
                        break;
                    case 4:
                        player->unk34.x = 300.0f - 200.0f * n;
                        break;
                }
                n++;
            }
            else {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        Hu3DModelShadowMapSet(stage->mdlId2);
        Hu3DModelShadowReset(stage->mdlId);
        shadowPos = (HuVecF) { 0.0f, 8000.0f, -200.0f };
        shadowTarget = (HuVecF) { 0.0f, 0.0f, -300.0f };
        shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowTPLvlSet(0.5f);
    }
    else {
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelShadowMapSet(stage->mdlId2);
        Hu3DModelShadowSet(stage->mdlId);
        shadowPos2 = (HuVecF) { 0.0f, 10000.0f, -100.0f };
        shadowTarget2 = (HuVecF) { 0.0f, 0.0f, 0.0f };
        shadowUp2 = (HuVecF) { 0.0f, 1.0f, 0.0f };
        Hu3DShadowPosSet(&shadowPos2, &shadowUp2, &shadowTarget2);
        Hu3DShadowTPLvlSet(0.5f);
    }
    if (lbl_1_bss_738) {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 5380.0f, 1220.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 5240.0f, -1520.0f };
    }
    else {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 5540.0f, -90.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 5510.0f, -1520.0f };
    }
    camera->unk60 = camera->unk54 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DCameraPerspectiveSet(camera->cameraBit, 30.0f, 20.0f, 50000.0f, 1.2f);
    camera->unk8 = 1;
    camera->unk78 = 30.0f;
    camera->unk90 = 0;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk70) {
            WINSTAR_SET(player->unk10, 10);
        }
        else {
            WINSTAR_SET(player->unk10, 0);
        }
    }
}
