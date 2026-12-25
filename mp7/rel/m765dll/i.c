#include "REL/nomath.h"
#include "REL/m765dll.h"
#include "game/wipe.h"

extern M765_PLAYER *lbl_1_data_938[4];
extern s16 lbl_1_bss_1A0;
extern s16 lbl_1_bss_1B0[2];
extern void *lbl_1_bss_1A8[2];

void fn_1_C9C0(M765_WORK *work);

s32 fn_1_C5AC(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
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
                fn_1_C9C0(work);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (!WipeCheckEnd()) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            for (i = 0; i < lbl_1_bss_1A0; i++) {
                lbl_1_data_938[i]->motNo = 8;
                lbl_1_data_938[i]->motLoop = 0;
            }
            Hu3DMotionShiftSet(stage->mdlId44, stage->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            fn_1_7B4(0x68);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 5:
            if (work->unk14 >= 240) {
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

s32 fn_1_C7B8(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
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
                fn_1_C9C0(work);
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
            Hu3DMotionShiftSet(stage->mdlId44, stage->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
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
                if (work->seNo >= 0) {
                    fn_1_604(work->seNo);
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

void fn_1_C9C0(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    M765_PLAYER *player;
    s32 i;
    s32 n;
    HuVecF ofs;
    HuVecF pos;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF shadowPos2;
    HuVecF shadowTarget2;
    HuVecF shadowUp2;
    effect->unk4 = 0;
    effect->unkC = 0;
    pos = (HuVecF) { 140.0f, 355.0f, -12600.0f };
    Hu3DModelPosSetV(stage->mdlId44, &pos);
    Hu3DModelRotSet(stage->mdlId44, 0.0f, 0.0f, 0.0f);
    Hu3DMotionSet(stage->mdlId44, stage->motId[0]);
    Hu3DModelAttrReset(stage->mdlId44, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(effect->cpu[i].mdlId0, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(effect->cpu[i].mdlId1, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(effect->cpu[i].mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(effect->cpu[i].mdlId3, HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_1A0) {
        for (i = 0, n = 0; i < 4; i++) {
            player = &work->player[i];
            if (player->unk78) {
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                player->mode = 40;
                player->motNo = 0;
                player->motLoop = 1;
                Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                Hu3DModelShadowSet(player->mdlId);
                player->pos->z = -11560.0f;
                player->pos->y = 0.0f;
                player->rot->y = player->unk40 = *player->unk64 = 0.0f;
                switch (lbl_1_bss_1A0) {
                    case 1:
                        player->pos->x = 140.0f;
                        break;
                    case 2:
                        player->pos->x = 240.0f - 200.0f * n;
                        break;
                    case 3:
                        player->pos->x = 340.0f - 200.0f * n;
                        break;
                    case 4:
                        player->pos->x = 440.0f - 200.0f * n;
                        break;
                }
                n++;
            }
            else {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        Hu3DModelShadowReset(stage->mdlId44);
        shadowPos = (HuVecF) { 0.0f, 3000.0f, 100.0f };
        shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
        shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
        ofs = (HuVecF) { 0.0f, 0.0f, -11060.0f };
        VECAdd(&shadowPos, &ofs, &shadowPos);
        VECAdd(&shadowTarget, &ofs, &shadowTarget);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowTPLvlSet(0.5f);
    }
    else {
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelShadowSet(stage->mdlId44);
        shadowPos2 = (HuVecF) { 0.0f, 3000.0f, -100.0f };
        shadowTarget2 = (HuVecF) { 0.0f, 0.0f, 0.0f };
        shadowUp2 = (HuVecF) { 0.0f, 1.0f, 0.0f };
        VECAdd(&shadowPos2, &pos, &shadowPos2);
        VECAdd(&shadowTarget2, &pos, &shadowTarget2);
        Hu3DShadowPosSet(&shadowPos2, &shadowUp2, &shadowTarget2);
        Hu3DShadowTPLvlSet(0.5f);
    }
    if (lbl_1_bss_1A0) {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 140.0f, 385.0f, -10280.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 140.0f, 85.0f, -13280.0f };
    }
    else {
        camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 140.0f, 545.0f, -11690.0f };
        camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 140.0f, 355.0f, -13380.0f };
    }
    camera->unk60 = camera->unk54 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DCameraPerspectiveSet(camera->cameraBit, 30.0f, 20.0f, 50000.0f, 1.2f);
    camera->unk8 = 1;
    camera->unk78 = 30.0f;
    camera->unk90 = 0;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk78) {
            WINSTAR_SET(player->no, 10);
        }
        else {
            WINSTAR_SET(player->no, 0);
        }
    }
}

void fn_1_D2E4(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1B0[i] = -1;
        lbl_1_bss_1A8[i] = NULL;
    }
}

void fn_1_D33C(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1A8[i]) {
            HuMemDirectFree(lbl_1_bss_1A8[i]);
            lbl_1_bss_1A8[i] = NULL;
        }
        lbl_1_bss_1B0[i] = -1;
    }
}
