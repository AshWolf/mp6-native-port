#include "REL/nomath.h"
#include "REL/m763dll.h"

extern M763_PLAYER *lbl_1_data_638[4];
extern s16 lbl_1_bss_38;
extern s16 lbl_1_bss_40[16];
extern M763_EFFWORK *lbl_1_bss_60;

s32 fn_1_10880(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    s32 i;
    switch (work->unk10) {
        case 0:
            if (work->unk14 > 60) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (!WipeCheckEnd()) {
                fn_1_10CA8(work);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (!WipeCheckEnd()) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            for (i = 0; i < lbl_1_bss_38; i++) {
                lbl_1_data_638[i]->motNo = 8;
                lbl_1_data_638[i]->motLoop = 0;
            }
            Hu3DMotionShiftSet(stage->mdlId36, stage->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            fn_1_7C4(0x68);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 4:
            if (work->unk14 >= 240) {
                if (work->seNo >= 0) {
                    fn_1_614(work->seNo);
                    work->seNo = -1;
                }
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

s32 fn_1_10A94(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    switch (work->unk10) {
        case 0:
            if (work->unk14 > 60) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (!WipeCheckEnd()) {
                fn_1_10CA8(work);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (!WipeCheckEnd()) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            Hu3DMotionShiftSet(stage->mdlId36, stage->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            fn_1_7C4(0x69);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 4:
            if (work->unk14 == 3) {
                fn_1_5EC(0x34D);
            }
            else if (work->unk14 >= 175) {
                WipeCreate(WIPE_MODE_OUT, 0x89, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (!WipeCheckEnd()) {
                if (work->seNo >= 0) {
                    fn_1_614(work->seNo);
                    work->seNo = -1;
                }
                MgSeqModeSet(10);
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

#define WINSTAR_SET(no, value)                \
    {                                         \
        s32 playerNo = no;                    \
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {           \
            GwPlayer[(playerNo) & 3].mgCoinBonus = value; \
        }                                     \
    }

void fn_1_10CA8(M763_WORK *work)
{
    M763_STAGE *stage = &work->stage;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    M763_PLAYER *player;
    s32 i;
    s32 n;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF shadowPos2;
    HuVecF shadowTarget2;
    HuVecF shadowUp2;
    Hu3DModelPosSet(stage->mdlId36, -1700.0f, 355.0f, 0.0f);
    Hu3DModelRotSet(stage->mdlId36, 0.0f, 90.0f, 0.0f);
    Hu3DMotionSet(stage->mdlId36, stage->motId[0]);
    effect->unk4 = 0;
    effect->unk8 = 0;
    effect->unk10 = 0.0f;
    Hu3DShadowTPLvlSet(0.5f);
    sub->unk18 = sub->unk1C = 1.0f;
    Hu3DModelAttrSet(sub->mdlIdC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(sub->mdlId10, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(sub->mdlId12, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(sub->mdlId14, HU3D_ATTR_DISPOFF);
    fn_1_15D4(work, 0);
    if (lbl_1_bss_38) {
        for (i = 0, n = 0; i < 4; i++) {
            player = &work->player[i];
            fn_1_48E0(player, 0, 0);
            player->mode = 70;
            player->modeTime = 0;
            if (player->unk68) {
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                player->pos->x = player->unk54->x = -500.0f;
                player->pos->y = 0.0f;
                player->unk54->y = 40.0f;
                player->rot->y = *player->unk58 = 90.0f;
                switch (lbl_1_bss_38) {
                    case 1:
                        player->pos->z = 0.0f;
                        break;
                    case 2:
                        player->pos->z = player->unk54->z = 100.0f - 200.0f * n;
                        break;
                    case 3:
                        player->pos->z = player->unk54->z = 200.0f - 200.0f * n;
                        break;
                    case 4:
                        player->pos->z = player->unk54->z = 300.0f - 200.0f * n;
                        break;
                }
                n++;
            }
            else {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        Hu3DModelShadowMapReset(stage->mdlId46[0]);
        Hu3DModelShadowReset(stage->mdlId36);
        shadowPos = (HuVecF) { 0.0f, 20000.0f, 100.0f };
        shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
        shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowTPLvlSet(0.5f);
    }
    else {
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            fn_1_48E0(player, 0, 0);
            player->mode = 70;
            player->modeTime = 0;
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelShadowMapSet(stage->mdlId46[0]);
        Hu3DModelShadowSet(stage->mdlId36);
        shadowPos2 = (HuVecF) { -1500.0f, 20000.0f, 100.0f };
        shadowTarget2 = (HuVecF) { -1500.0f, 350.0f, 0.0f };
        shadowUp2 = (HuVecF) { 0.0f, 1.0f, 0.0f };
        Hu3DShadowPosSet(&shadowPos2, &shadowUp2, &shadowTarget2);
        Hu3DShadowTPLvlSet(0.5f);
    }
    if (lbl_1_bss_38) {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 690.0f, 315.0f, 0.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { -2050.0f, 162.0f, 0.0f };
    }
    else {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { -385.0f, 554.0f, 0.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { -2015.0f, 488.0f, 0.0f };
    }
    Hu3DCameraPerspectiveSet(camera->cameraBit, 30.0f, 20.0f, 50000.0f, 1.2f);
    camera->unk8 = 1;
    camera->unk78 = 30.0f;
    camera->unk90 = 0;
    stage->unk54 = 5500.0f;
    HuSprTPLvlSet(work->sprGrpId, 0, 0.0f);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk68) {
            WINSTAR_SET(player->no, 10);
        }
        else {
            WINSTAR_SET(player->no, 0);
        }
    }
}

void fn_1_11548(void)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_40[i] = -1;
    }
    lbl_1_bss_60 = NULL;
}

void fn_1_11598(void)
{
    s32 i;
    if (lbl_1_bss_60) {
        HuMemDirectFree(lbl_1_bss_60);
        lbl_1_bss_60 = NULL;
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_40[i] = -1;
    }
    lbl_1_bss_60 = NULL;
}
