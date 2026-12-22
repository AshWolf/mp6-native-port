#include "REL/m707Dll.h"

s32 lbl_1_data_118[12][8] = {
    { DATA_MAKE_NUM(0xB0, 0x00), DATA_MAKE_NUM(0xB0, 0x01), DATA_MAKE_NUM(0xAA, 0xA6), DATA_MAKE_NUM(0xAA, 0xA7), DATA_MAKE_NUM(0xAA, 0xA8), DATA_MAKE_NUM(0xAA, 0xA9), DATA_MAKE_NUM(0xB0, 0x1F), DATA_MAKE_NUM(0xAA, 0x31) },
    { DATA_MAKE_NUM(0x4F, 0x00), DATA_MAKE_NUM(0x4F, 0x01), DATA_MAKE_NUM(0x49, 0xA6), DATA_MAKE_NUM(0x49, 0xA7), DATA_MAKE_NUM(0x49, 0xA8), DATA_MAKE_NUM(0x49, 0xA9), DATA_MAKE_NUM(0x4F, 0x1F), DATA_MAKE_NUM(0x49, 0x31) },
    { DATA_MAKE_NUM(0xE1, 0x00), DATA_MAKE_NUM(0xE1, 0x01), DATA_MAKE_NUM(0xDB, 0xA6), DATA_MAKE_NUM(0xDB, 0xA7), DATA_MAKE_NUM(0xDB, 0xA8), DATA_MAKE_NUM(0xDB, 0xA9), DATA_MAKE_NUM(0xE1, 0x1F), DATA_MAKE_NUM(0xDB, 0x31) },
    { DATA_MAKE_NUM(0x10D, 0x00), DATA_MAKE_NUM(0x10D, 0x01), DATA_MAKE_NUM(0x107, 0xA6), DATA_MAKE_NUM(0x107, 0xA7), DATA_MAKE_NUM(0x107, 0xA8), DATA_MAKE_NUM(0x107, 0xA9), DATA_MAKE_NUM(0x10D, 0x1F), DATA_MAKE_NUM(0x107, 0x31) },
    { DATA_MAKE_NUM(0x105, 0x00), DATA_MAKE_NUM(0x105, 0x01), DATA_MAKE_NUM(0xFF, 0xA6), DATA_MAKE_NUM(0xFF, 0xA7), DATA_MAKE_NUM(0xFF, 0xA8), DATA_MAKE_NUM(0xFF, 0xA9), DATA_MAKE_NUM(0x105, 0x1F), DATA_MAKE_NUM(0xFF, 0x31) },
    { DATA_MAKE_NUM(0x24, 0x00), DATA_MAKE_NUM(0x24, 0x01), DATA_MAKE_NUM(0x1E, 0xA6), DATA_MAKE_NUM(0x1E, 0xA7), DATA_MAKE_NUM(0x1E, 0xA8), DATA_MAKE_NUM(0x1E, 0xA9), DATA_MAKE_NUM(0x24, 0x1F), DATA_MAKE_NUM(0x1E, 0x31) },
    { DATA_MAKE_NUM(0xFE, 0x00), DATA_MAKE_NUM(0xFE, 0x01), DATA_MAKE_NUM(0xF8, 0xA6), DATA_MAKE_NUM(0xF8, 0xA7), DATA_MAKE_NUM(0xF8, 0xA8), DATA_MAKE_NUM(0xF8, 0xA9), DATA_MAKE_NUM(0xFE, 0x1F), DATA_MAKE_NUM(0xF8, 0x31) },
    { DATA_MAKE_NUM(0x48, 0x00), DATA_MAKE_NUM(0x48, 0x01), DATA_MAKE_NUM(0x42, 0xA6), DATA_MAKE_NUM(0x42, 0xA7), DATA_MAKE_NUM(0x42, 0xA8), DATA_MAKE_NUM(0x42, 0xA9), DATA_MAKE_NUM(0x48, 0x1F), DATA_MAKE_NUM(0x42, 0x31) },
    { DATA_MAKE_NUM(0xEE, 0x00), DATA_MAKE_NUM(0xEE, 0x01), DATA_MAKE_NUM(0xE8, 0xA6), DATA_MAKE_NUM(0xE8, 0xA7), DATA_MAKE_NUM(0xE8, 0xA8), DATA_MAKE_NUM(0xE8, 0xA9), DATA_MAKE_NUM(0xEE, 0x1F), DATA_MAKE_NUM(0xE8, 0x31) },
    { DATA_MAKE_NUM(0x41, 0x00), DATA_MAKE_NUM(0x41, 0x01), DATA_MAKE_NUM(0x3B, 0xA6), DATA_MAKE_NUM(0x3B, 0xA7), DATA_MAKE_NUM(0x3B, 0xA8), DATA_MAKE_NUM(0x3B, 0xA9), DATA_MAKE_NUM(0x41, 0x1F), DATA_MAKE_NUM(0x3B, 0x31) },
    { DATA_MAKE_NUM(0x1D, 0x00), DATA_MAKE_NUM(0x1D, 0x01), DATA_MAKE_NUM(0x17, 0xA6), DATA_MAKE_NUM(0x17, 0xA7), DATA_MAKE_NUM(0x17, 0xA8), DATA_MAKE_NUM(0x17, 0xA9), DATA_MAKE_NUM(0x1D, 0x1F), DATA_MAKE_NUM(0x17, 0x31) },
    { DATA_MAKE_NUM(0x3A, 0x00), DATA_MAKE_NUM(0x3A, 0x01), DATA_MAKE_NUM(0x34, 0xA6), DATA_MAKE_NUM(0x34, 0xA7), DATA_MAKE_NUM(0x34, 0xA8), DATA_MAKE_NUM(0x34, 0xA9), DATA_MAKE_NUM(0x3A, 0x1F), DATA_MAKE_NUM(0x34, 0x31) },
};
HuVecF lbl_1_data_298[2] = { { -120.0f, 0.0f, 0.0f }, { 120.0f, 0.0f, 0.0f } };

void fn_1_3D08(M707_PLAYER *player)
{
    float ang5;
    float ang9;
    float t5;
    float t9;
    s16 mot;

    switch (player->mode) {
        case 0:
            player->rot.x = player->rot.z = 0.0f;
            player->rot.y = (player->playerNo < player->partnerNo) ? 30.0 : -30.0;
            Hu3DModelRotSetV(player->mdl, &player->rot);
            Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_REV);
            Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
            M707_MOTSET(player, 0);
            fn_1_5368(player, 1);
            break;
        case 1:
            fn_1_5368(player, 0);
            Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_LOOP);
            M707_MOTSET(player, M707_SIDE_MOT(player));
            if (Hu3DMotionEndCheck(player->mdl)) {
                if (player->unk4C) {
                    if (player->unk44 == player->ball->side) {
                        fn_1_45AC(player, 2);
                    }
                    else {
                        fn_1_45AC(player, 6);
                    }
                }
                else {
                    fn_1_45AC(player, 8);
                }
            }
            else {
                player->rot.x = player->rot.y = player->rot.z = 0.0f;
                Hu3DModelRotSetV(player->mdl, &player->rot);
                if (Hu3DMotionTimeGet(player->mdl) == 9.0f) {
                    player->unk48 = 1;
                }
                else {
                    player->unk48 = 0;
                }
            }
            break;
        case 2:
            fn_1_45AC(player, 3);
            break;
        case 3:
            M707_MOTSET(player, 4);
            if (Hu3DMotionEndCheck(player->mdl)) {
                fn_1_45AC(player, 5);
                player->timer = 0;
                player->maxTimer = 5;
            }
            else if (Hu3DMotionTimeGet(player->mdl) == 9.0f) {
                fn_1_5094(player);
            }
            break;
        case 5:
            fn_1_5368(player, 1);
            M707_MOTSHIFT(player, 1);
            if (player->timer >= player->maxTimer) {
                player->timer = 0;
                player->maxTimer = 0;
                fn_1_45AC(player, 0);
                M707_MOTSHIFT(player, 0);
            }
            else {
                t5 = (float)player->timer / player->maxTimer;
                ang5 = (player->playerNo < player->partnerNo) ? 30.0 : -30.0;
                ang5 *= t5;
                Hu3DModelRotSet(player->mdl, 0.0f, ang5, 0.0f);
                player->timer++;
            }
            break;
        case 6:
            M707_MOTSET(player, 5);
            if (Hu3DMotionEndCheck(player->mdl)) {
                mot = player->mot->motTbl[M707_SIDE_MOT(player)];
                if (player->motNo != mot) {
                    Hu3DMotionSet(player->mdl, mot);
                    Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(player->mdl, Hu3DMotionMaxTimeGet(player->mdl));
                    player->motNo = mot;
                }
                fn_1_45AC(player, 7);
            }
            break;
        case 7:
            if (Hu3DMotionEndCheck(player->mdl)) {
                fn_1_45AC(player, 0);
            }
            else {
                fn_1_5368(player, 1);
                if (Hu3DMotionTimeGet(player->mdl) == 9.0f) {
                    fn_1_5094(player);
                }
            }
            break;
        case 8:
            fn_1_45AC(player, 5);
            player->timer = 0;
            player->maxTimer = 5;
            break;
        case 9:
            M707_MOTSHIFT(player, 1);
            if (player->timer >= player->maxTimer) {
                player->timer = 0;
                player->maxTimer = 0;
                fn_1_45AC(player, 10);
                M707_MOTSHIFT(player, 0);
            }
            else {
                t9 = (float)player->timer / player->maxTimer;
                ang9 = (player->playerNo < player->partnerNo) ? 30.0 : -30.0;
                ang9 *= 1.0 - t9;
                Hu3DModelRotSet(player->mdl, 0.0f, ang9, 0.0f);
                player->timer++;
            }
            break;
        case 10:
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelRotSetV(player->mdl, &player->rot);
            Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_REV);
            if (player->motNo == player->mot->motTbl[0]) {
                Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
            }
            else {
                Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_LOOP);
            }
            break;
    }
}

void fn_1_45AC(M707_PLAYER *player, s32 mode)
{
    switch (mode) {
        case 0:
            break;
        case 9:
            player->maxTimer = 5;
            break;
        case 11:
            break;
    }
    player->mode = mode;
}

void fn_1_45D8(OMOBJ *obj)
{
    M707_PLAYER *player;
    s32 i;
    M707_PLAYER *other;
    M707_CAMERA_WORK *camWork;
    HuVecF pos;
    HuVecF dir;

    camWork = lbl_1_bss_1B8->data;
    player = obj->data;
    player->score = 0;
    player->mdl = CharModelCreate(player->charNo, 8);
    CharEffectLayerSet(7);
    CharMotionVoiceOnSet(player->charNo, lbl_1_data_118[player->charNo][1], FALSE);
    CharModelVoiceFlagSet(player->charNo, FALSE);
    Hu3DModelCameraSet(player->mdl, camWork->cam[player->grpNo].bit);
    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_1E0[i]->data;
        if (player->playerNo != other->playerNo && player->padNo == other->padNo) {
            player->partnerNo = other->playerNo;
            other->partnerNo = player->playerNo;
            if (player->playerNo < other->playerNo) {
                player->unk14 = 0x4000;
                other->unk14 = 0x2000;
            }
            else {
                player->unk14 = 0x2000;
                other->unk14 = 0x4000;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (player->grpNo == i) {
            if (player->playerNo < player->partnerNo) {
                player->posIdx = 0;
            }
            else {
                player->posIdx = 1;
            }
            Hu3DModelPosSetV(player->mdl, &lbl_1_data_298[player->posIdx]);
            break;
        }
    }
    Hu3DModelPosGet(player->mdl, &player->pos);
    Hu3DModelLayerSet(player->mdl, 0);
    player->rot.x = player->rot.z = 0.0f;
    player->rot.y = (player->playerNo < player->partnerNo) ? 30.0 : -30.0;
    Hu3DModelRotSetV(player->mdl, &player->rot);
    player->mot = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_MOT), HU_MEMNUM_OVL);
    for (i = 0; i < 8; i++) {
        if (i == 2) {
            if (player->playerNo > player->partnerNo) {
                player->mot->motTbl[i] = CharMotionCreate(player->charNo, lbl_1_data_118[player->charNo][i]);
            }
            else {
                player->mot->motTbl[i] = -1;
            }
        }
        else if (i == 3) {
            if (player->playerNo < player->partnerNo) {
                player->mot->motTbl[i] = CharMotionCreate(player->charNo, lbl_1_data_118[player->charNo][i]);
            }
            else {
                player->mot->motTbl[i] = -1;
            }
        }
        else {
            player->mot->motTbl[i] = CharMotionCreate(player->charNo, lbl_1_data_118[player->charNo][i]);
        }
    }
    player->mode = 0;
    CharMotionSet(player->charNo, player->mot->motTbl[0]);
    player->motNo = player->mot->motTbl[0];
    Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(player->mdl);
    player->unk44 = (player->playerNo < player->partnerNo) ? 0 : 1;
    player->unk4C = 0;
    player->unk48 = 0;
    player->ball = NULL;
    player->unk5C = player->unk5E = 0;
    player->unk64 = 0;
    Hu3DModelLightBitReset(player->mdl, lbl_1_bss_1CC);
    player->light = fn_1_2F38(player->mdl);
    Hu3DLLightParamGet(player->light, &pos, &dir, &player->color);
    player->unk78 = 0;
    player->unk7C = 0;
    player->unk7E = 60;
    obj->objFunc = fn_1_4A1C;
}

void fn_1_4AD8(OMOBJ *obj);
void fn_1_4CA0(OMOBJ *obj);

void fn_1_4A1C(OMOBJ *obj)
{
    M707_PLAYER *player = obj->data;
    lbl_1_bss_8 = MgSeqModeGet();
    HuPadBtnDown[player->padNo] &= ~player->unk14;
    HuPadBtn[player->padNo] &= ~player->unk14;
    if (lbl_1_bss_8 == 3) {
        obj->objFunc = fn_1_4AD8;
    }
    fn_1_3D08(player);
}

void fn_1_4AD8(OMOBJ *obj)
{
    M707_PLAYER *player = obj->data;
    lbl_1_bss_8 = MgSeqModeGet();
    if (lbl_1_bss_8 != 5) {
        HuPadBtnDown[player->padNo] &= ~player->unk14;
        HuPadBtn[player->padNo] &= ~player->unk14;
    }
    else if (player->type) {
        if (player->unk64 == 1) {
            if (player->unk5C >= player->unk5E) {
                if (player->mode == 0) {
                    if (player->unk44 == player->unk68 || (player->unk44 != player->unk68 && frandf() < player->unk60)) {
                        player->mode = 1;
                    }
                    else {
                        player->mode = 0;
                    }
                }
                player->unk64 = 0;
                player->unk5C = 0;
                player->unk5E = 0;
            }
            else {
                player->unk5C++;
            }
        }
    }
    else if ((player->unk14 & HuPadBtnDown[player->padNo]) && player->mode == 0) {
        player->mode = 1;
    }
    if (lbl_1_bss_8 == 7) {
        player->maxTimer = 5;
        player->mode = 9;
        obj->objFunc = fn_1_4CA0;
    }
    fn_1_3D08(player);
}

void fn_1_4CA0(OMOBJ *obj)
{
    M707_PLAYER *player = obj->data;
    float t;
    lbl_1_bss_8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    fn_1_5368(player, 0);
    if (player->unk78) {
        if (player->unk7C == player->unk7E) {
            Hu3DLLightColorSet(player->mdl, player->light, 0, 0, 0, 255);
            player->unk7C++;
        }
        else if (player->unk7C < player->unk7E) {
            t = (float)player->unk7C / player->unk7E;
            Hu3DLLightColorSet(player->mdl, player->light, player->color.r * (1.0 - t), player->color.g * (1.0 - t), player->color.b * (1.0 - t), 255);
            player->unk7C++;
        }
    }
    fn_1_3D08(player);
}

void fn_1_4EB4(void)
{
    M707_PLAYER *player;
    s32 i;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_1E0[i] = omAddObjEx(lbl_1_bss_170, 100, 0, 0, -1, fn_1_45D8);
        lbl_1_bss_1E0[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_PLAYER), HU_MEMNUM_OVL);
        player = lbl_1_bss_1E0[i]->data;
        player->playerNo = i;
        lbl_1_bss_1E0[i]->work[0] = i;
        player->charNo = GwPlayerConf[player->playerNo].charNo;
        player->grpNo = GwPlayerConf[player->playerNo].grpNo;
        player->padNo = GwPlayerConf[player->playerNo].padNo;
        player->type = GwPlayerConf[player->playerNo].type;
        player->comDif = GwPlayerConf[player->playerNo].comDif;
    }
}

void fn_1_5018(M707_PLAYER *player, M707_BALL *ball)
{
    if (player->unk4C == 0) {
        player->unk4C = 1;
        player->ball = ball;
        Hu3DModelHookSet(player->mdl, CharModelItemHookGet(player->charNo, 8, 1), ball->mdl);
        fn_1_39A0(ball, 5);
    }
}

void fn_1_5094(M707_PLAYER *player)
{
    Mtx mtx;
    if (player->unk4C == 1) {
        player->unk4C = 0;
        Hu3DModelHookObjReset(player->mdl, CharModelItemHookGet(player->charNo, 8, 1));
        if (player->mode == 3) {
            Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 8, 1), mtx);
            fn_1_3A14(player->ball, mtx);
            if (MgSeqModeGet() == 2) {
                M707_SE_ADD(5, 0.0f, 0.0f);
            }
            else {
                M707_SE_ADD(player->padNo + 5, 0.0f, 0.0f);
            }
        }
        else {
            fn_1_39A0(player->ball, 2);
        }
        player->ball = NULL;
    }
}

void fn_1_52B4(M707_PLAYER *player, s32 arg1)
{
    if (player->type && player->unk64 != 1) {
        player->unk64 = 1;
        player->unk68 = arg1;
        player->unk60 = lbl_1_data_2EC[player->comDif];
        player->unk5C = 0;
        player->unk5E = frandmod(10) - 5 + lbl_1_data_2DC[player->comDif];
    }
}

void fn_1_535C(M707_PLAYER *player)
{
    player->unk78 = 1;
}

s32 lbl_1_data_2DC[4] = { 90, 40, 30, 20 };
float lbl_1_data_2EC[4] = { 0.44f, 0.33f, 0.22f, 0.11f };

void fn_1_5368(M707_PLAYER *player, s32 flag)
{
    float ofs;
    float rot;
    if (flag) {
        if (player->charNo == 11) {
            ofs = 10.0f;
            Hu3DMotionForceSet(player->mdl, "null_sp_head1", 0x100, (player->posIdx == 0) ? -90.0 + ofs : -90.0 - ofs);
            Hu3DMotionForceSet(player->mdl, "null_sp_head2", 0x100, (player->posIdx == 0) ? -90.0 + ofs : -90.0 - ofs);
        }
        else if (player->charNo != 8) {
            rot = 20.0f;
            Hu3DMotionForceSet(player->mdl, "root_head", 0x100, (player->posIdx == 0) ? rot : -rot);
        }
    }
    else {
        if (player->charNo == 11) {
            Hu3DMotionNoMotReset(player->mdl, "null_sp_head1", 0x380);
            Hu3DMotionNoMotReset(player->mdl, "null_sp_head2", 0x380);
        }
        else if (player->charNo != 8) {
            Hu3DMotionNoMotReset(player->mdl, "root_head", 0x100);
        }
    }
}
