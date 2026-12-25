#include "REL/nomath.h"
#include "REL/m765dll.h"

M765_PLAYER *lbl_1_data_938[4] = { NULL, NULL, NULL, NULL };

extern s32 lbl_1_bss_190[4];
extern s16 lbl_1_bss_1A0;

void fn_1_B928(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    M765_PLAYER *player;
    HuVecF pos;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    pos = (HuVecF) { 140.0f, 355.0f, -12800.0f };
    Hu3DMotionSet(stage->mdlId44, stage->motId[5]);
    Hu3DModelPosSetV(stage->mdlId44, &pos);
    Hu3DModelRotSet(stage->mdlId44, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(stage->mdlId44, HU3D_ATTR_DISPOFF);
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 140.0f, 545.0f, -12090.0f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 140.0f, 355.0f, -13780.0f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    Hu3DCameraPerspectiveSet(camera->cameraBit, 45.0f, 20.0f, 50000.0f, 1.2f);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        fn_1_98FC(player, 0, 0);
        *player->pos = (HuVecF) { 300.0f * i - 450.0f, 1500.0f, 4400.0f };
        player->rot->y = player->unk40 = *player->unk64 = 180.0f;
        Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DModelShadowSet(stage->mdlId44);
    shadowPos = (HuVecF) { 0.0f, 3000.0f, -100.0f };
    shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
    shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
    VECAdd(&shadowPos, &pos, &shadowPos);
    VECAdd(&shadowTarget, &pos, &shadowTarget);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_BD0C(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    M765_PLAYER *player;
    float t;
    HuVecF ofs;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    switch (work->unk10) {
        case 0:
            if (work->seNo < 0) {
                work->seNo = fn_1_5DC(0x6DC);
            }
            if (work->unk14 == 40) {
                Hu3DMotionShiftSet(stage->mdlId44, stage->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                lbl_1_bss_190[0] = lbl_1_bss_190[1] = lbl_1_bss_190[2] = lbl_1_bss_190[3] = 0;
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
                camera->unk78 = 90.0f;
                camera->unkC = (HuVecF) { 0.0f, 780.0f, 5630.0f };
                camera->unk18 = (HuVecF) { 0.0f, 440.0f, 5000.0f };
                shadowPos = (HuVecF) { 0.0f, 3000.0f, 100.0f };
                shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
                shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
                ofs = (HuVecF) { 0.0f, 0.0f, 4400.0f };
                VECAdd(&shadowPos, &ofs, &shadowPos);
                VECAdd(&shadowTarget, &ofs, &shadowTarget);
                Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 >= 90) {
                for (i = 0; i < 4; i++) {
                    player = &work->player[i];
                    if (work->unk14 == 90) {
                        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                        fn_1_98FC(player, 0, 7);
                    }
                    else if (work->unk14 > 90) {
                        player->velY -= 0.75f;
                        player->pos->y += player->velY;
                        if (player->no == 0) {
                            t = (player->pos->y > 800.0f) ? 1.0f : (player->pos->y / 800.0f);
                            t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
                            Hu3DShadowTPLvlSet(0.5f * t);
                        }
                        if (!lbl_1_bss_190[i] && player->pos->y <= 0.0f) {
                            Hu3DShadowTPLvlSet(0.5f);
                            player->pos->y = 0.0f;
                            player->motNo = 3;
                            player->motLoop = 0;
                            lbl_1_bss_190[i] = 1;
                            omVibrate(player->no, 30, 7, 3);
                            fn_1_79A0(camera, 10, 10.0f, 0.95f, 90.0f);
                        }
                    }
                }
            }
            if (lbl_1_bss_190[0] && lbl_1_bss_190[1] && lbl_1_bss_190[2] && lbl_1_bss_190[3]) {
                lbl_1_bss_190[0] = lbl_1_bss_190[1] = lbl_1_bss_190[2] = lbl_1_bss_190[3] = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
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
                    camera->unk8 = 1;
                    camera->unk78 = 30.0f;
                    camera->unkC = (HuVecF) { 0.0f, 2400.0f, 5735.0f };
                    camera->unk18 = (HuVecF) { 0.0f, 800.0f, 4785.0f };
                    work->unk10++;
                    work->unk14 = 0;
                }
            }
            break;
        case 4:
            if (work->unk14 >= 30) {
                Hu3DModelAttrSet(stage->mdlId44, HU3D_ATTR_DISPOFF);
                work->unk10 = 0;
                work->unk14 = 0;
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

void fn_1_C464(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    M765_PLAYER *player;
    lbl_1_data_938[0] = lbl_1_data_938[1] = lbl_1_data_938[2] = lbl_1_data_938[3] = NULL;
    lbl_1_bss_1A0 = 0;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->unk78) {
            lbl_1_data_938[lbl_1_bss_1A0] = player;
            lbl_1_bss_1A0++;
        }
    }
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_C554(M765_WORK *work)
{
    M765_STAGE *stage = &work->stage;
    if (lbl_1_bss_1A0) {
        return fn_1_C5AC(work);
    }
    else {
        return fn_1_C7B8(work);
    }
}
