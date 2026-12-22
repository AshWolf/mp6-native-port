#include "REL/nomath.h"
#include "REL/m789Dll.h"
#include "game/pad.h"

#define M789_MOT_SHIFT(p, no, start, end, attr)                                     \
    if ((p)->curMot != (p)->mot[no]) {                                              \
        CharMotionShiftSet((p)->charNo, (p)->mot[no], (start), (end), (attr));      \
        (p)->curMot = (p)->mot[no];                                                 \
    }

#define M789_MOT_SET(p, no)                                                         \
    if ((p)->curMot != (p)->mot[no]) {                                              \
        CharMotionSet((p)->charNo, (p)->mot[no]);                                   \
        (p)->curMot = (p)->mot[no];                                                 \
    }

void fn_1_2258(M789_PLAYER *player);
void fn_1_3164(OMOBJ *obj);
void fn_1_33C8(OMOBJ *obj);

void fn_1_2258(M789_PLAYER *player)
{
    HuVecF pos;

    switch (player->mode) {
        case 0:
            M789_MOT_SHIFT(player, 0, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            break;

        case 1:
            if (player->time >= player->maxTime) {
                if (player->charNo != 1) {
                    M789_MOT_SHIFT(player, 9, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                }
                else {
                    M789_MOT_SET(player, 9);
                    Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
                }
                fn_1_2AE4(player, 2);
            }
            else if (player->time >= 0 && player->time < 10) {
                M789_MOT_SHIFT(player, 3, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            else if (player->time >= 10 && player->time < 41) {
                M789_MOT_SHIFT(player, 8, 10.0f, 4.0f, HU3D_MOTATTR_NONE);
                if (player->time == 40) {
                    player->unkF4 = 1;
                }
            }
            player->time++;
            break;

        case 2:
            M789_MOT_SHIFT(player, 9, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            break;

        case 3:
            if (fn_1_3E84(player)) {
                fn_1_3F14(player);
                if (player->time >= player->maxTime) {
                    if (lbl_1_bss_4C != 2) {
                        fn_1_3CEC(player, &lbl_1_data_7D4);
                        fn_1_2AE4(player, 9);
                    }
                    else {
                        fn_1_2AE4(player, 0);
                    }
                }
                else if (player->time == 15) {
                    player->unkF4 = 0;
                }
                else {
                    M789_MOT_SHIFT(player, 11, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                }
                player->time++;
            }
            else {
                M789_MOT_SHIFT(player, 10, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            break;

        case 4:
            if (fn_1_3E84(player)) {
                fn_1_3F14(player);
                M789_MOT_SHIFT(player, 0, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            else {
                M789_MOT_SHIFT(player, 1, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            break;

        case 5:
            if (player->time >= player->maxTime) {
                if (lbl_1_bss_4C != 2) {
                    fn_1_2AE4(player, 9);
                    fn_1_3CEC(player, &lbl_1_data_7D4);
                }
                else {
                    fn_1_2AE4(player, 2);
                    if (player->charNo != 1) {
                        M789_MOT_SHIFT(player, 9, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    }
                    else {
                        M789_MOT_SET(player, 9);
                        Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
                    }
                }
            }
            else {
                M789_MOT_SHIFT(player, 8, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                if (player->time == 40) {
                    player->unkF4 = 1;
                }
                player->time++;
            }
            break;

        case 7:
            if (player->time >= player->maxTime / 2) {
                fn_1_2AE4(player, 0);
                Hu3DModelAttrSet(player->mdl, HU3D_ATTR_DISPOFF);
            }
            else {
                fn_1_A0(&player->bezier[0], &player->bezier[1], &player->bezier[2], &player->bezier[3],
                    (float)player->time / (float)player->maxTime, &pos);
                player->pos = pos;
                Hu3DModelPosSetV(player->mdl, &pos);
                player->rot.y += 20.0;
                Hu3DModelRotSetV(player->mdl, &player->rot);
                M789_MOT_SHIFT(player, 4, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                player->time++;
            }
            break;

        case 8:
            if (fn_1_3A54(player)) {
                fn_1_3CA4(player);
                fn_1_2AE4(player, 9);
                fn_1_3CEC(player, &lbl_1_data_7D4);
            }
            else {
                M789_MOT_SHIFT(player, 2, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            break;

        case 9:
            if (fn_1_3E84(player)) {
                fn_1_3F14(player);
                if (player->holdF) {
                    fn_1_2AE4(player, 2);
                }
                else {
                    fn_1_2AE4(player, 0);
                }
            }
            else if (player->holdF) {
                M789_MOT_SHIFT(player, 10, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            else {
                M789_MOT_SHIFT(player, 1, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
            break;

        case 10:
            if (player->time > player->maxTime) {
                Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_REV);
                fn_1_2AE4(player, 0);
                M789_MOT_SET(player, 0);
                Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
            }
            else if (player->time == 60) {
                Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_REV);
            }
            else {
                M789_MOT_SHIFT(player, 12, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(player->mdl, HU3D_MOTATTR_LOOP);
            }
            player->time++;
            break;
    }
}

void fn_1_2AE4(M789_PLAYER *player, s32 mode)
{
    HuVecF ofs;
    HuVecF dir;
    float mag;

    if (player->mode == mode) {
        return;
    }
    switch (mode) {
        case 0:
            player->time = 0;
            player->maxTime = 0;
            break;
        case 1:
            player->time = 0;
            player->maxTime = 60;
            break;
        case 2:
            player->time = 0;
            player->maxTime = 0;
            break;
        case 3:
            player->time = 0;
            player->maxTime = 25;
            break;
        case 4:
            player->time = 0;
            player->maxTime = 0;
            break;
        case 5:
            player->time = 0;
            player->maxTime = 60;
            break;
        case 7:
            player->bezier[0] = player->pos;
            if (player->holdF) {
                PSVECSubtract(&player->bezier[0], &lbl_1_data_7D4, &ofs);
            }
            else if (player->partner->holdF) {
                PSVECSubtract(&player->bezier[0], &player->partner->pos, &ofs);
            }
            else if (player->other->holdF) {
                PSVECSubtract(&player->bezier[0], &player->other->pos, &ofs);
            }
            if (lbl_1_bss_4C == 0 && (player->unk90 == 3 || player->unk90 == 4 || player->unk90 == 5)) {
                PSVECScale(&ofs, &ofs, 3.0f);
            }
            else {
                PSVECScale(&ofs, &ofs, 5.0f);
            }
            PSVECAdd(&player->bezier[0], &ofs, &player->bezier[3]);
            PSVECSubtract(&player->bezier[3], &player->bezier[0], &dir);
            mag = PSVECMag(&dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &ofs, mag / 3.0);
            PSVECAdd(&player->bezier[0], &ofs, &player->bezier[1]);
            player->bezier[1].y += 800.0;
            PSVECScale(&dir, &ofs, (2.0 * mag) / 3.0);
            PSVECAdd(&player->bezier[0], &ofs, &player->bezier[2]);
            player->bezier[2].y += 1000.0;
            player->time = 0;
            player->maxTime = 120;
            player->unkDC = 1;
            break;
        case 10:
            player->time = 0;
            player->maxTime = 120;
            break;
    }
    player->mode = mode;
}

void fn_1_2DB4(OMOBJ *obj)
{
    s32 i;
    M789_PLAYER *player;
    M789_PLAYER *other;
    HuVecF dir;
    float angle;

    player = obj->data;
    player->mdl = CharModelCreate(player->charNo, 4);
    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_234[i]->data;
        if (player->no != other->no && player->padNo == other->padNo) {
            player->partnerNo = other->no;
            other->partnerNo = player->no;
            if (player->no < other->no) {
                player->btnMask = PAD_BUTTON_TRIGGER_L;
                other->btnMask = PAD_BUTTON_TRIGGER_R;
            }
            else {
                player->btnMask = PAD_BUTTON_TRIGGER_R;
                other->btnMask = PAD_BUTTON_TRIGGER_L;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (player->grpNo == i) {
            player->unk90 = player->grpNo + ((player->no < player->partnerNo) ? 0 : 4);
            player->pos = lbl_1_bss_1D4[player->unk90];
            Hu3DModelPosSetV(player->mdl, &player->pos);
            break;
        }
    }
    Hu3DModelPosGet(player->mdl, &player->pos);
    PSVECSubtract(&player->pos, &lbl_1_data_7D4, &dir);
    PSVECNormalize(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    }
    else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    angle = acos(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    player->rot.y = (180.0 / M_PI) * angle;
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelRotSetV(player->mdl, &player->rot);
    for (i = 0; i < 15; i++) {
        player->mot[i] = CharMotionCreate(player->charNo, lbl_1_data_2E4[player->charNo][i]);
    }
    CharMotionDataClose(player->charNo);
    fn_1_2AE4(player, 0);
    CharMotionSet(player->charNo, player->mot[5]);
    player->curMot = player->mot[5];
    Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(player->mdl, 0);
    CharEffectLayerSet(7);
    Hu3DModelShadowSet(player->mdl);
    player->comTime = 0;
    player->comMax = frandmod(60);
    player->moveTarget = player->pos;
    player->lookTarget = lbl_1_data_7D4;
    player->holdF = 0;
    player->unkF4 = 0;
    player->prop = NULL;
    player->unkDC = 0;
    Hu3DModelLightBitReset(player->mdl, lbl_1_bss_260);
    player->light = fn_1_5624(player->mdl);
    obj->objFunc = fn_1_3164;
}

void fn_1_3164(OMOBJ *obj)
{
    M789_PLAYER *player;
    u32 frame;
    s32 i;

    player = obj->data;
    frame = MgSeqFrameNoGet();
    if (frame == 170) {
        Hu3DMotionAttrSet(player->mot[6], 1);
        M789_MOT_SHIFT(player, 6, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
    }
    else if (frame == 210) {
        M789_MOT_SHIFT(player, 7, 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    }
    else if (frame > 210 && frame < 229) {
        if (Hu3DMotionTimeGet(player->mdl) == 10.0f) {
            Hu3DMotionSpeedSet(player->mdl, 0.5f);
        }
        if (frame == 225) {
            Hu3DMotionSpeedSet(player->mdl, 1.0f);
        }
    }
    else if (frame > 230 && frame <= 257) {
        player->rot.y -= 20.0;
        Hu3DModelRotSetV(player->mdl, &player->rot);
        if (frame >= 251) {
            s32 fxNo = frame - 251;
            s8 fxFrame[12][2] = {
                { 2, 4 }, { 3, 5 }, { 2, 3 }, { 3, -1 }, { 2, 3 }, { 4, 5 },
                { 2, 4 }, { 1, 2 }, { 4, -1 }, { 2, 4 }, { 3, -1 }, { 3, -1 },
            };
            for (i = 0; i < 2; i++) {
                if (fxNo == fxFrame[player->charNo][i]) {
                    CharFXPlayPos(player->charNo, 0xB3, &player->pos);
                    break;
                }
            }
        }
    }
    else if (frame == 267) {
        fn_1_2AE4(player, 0);
        M789_MOT_SET(player, 0);
        Hu3DModelAttrSet(player->mdl, HU3D_MOTATTR_LOOP);
        obj->objFunc = fn_1_33C8;
    }
}

void fn_1_33C8(OMOBJ *obj)
{
    M789_PLAYER *player;

    player = obj->data;
    if (MgSeqModeGet() != 5) {
        HuPadBtnDown[player->padNo] &= ~player->btnMask;
        HuPadBtn[player->padNo] &= ~player->btnMask;
    }
    else if (player->comF) {
        if (!player->unkDC && player->holdF) {
            if (player->comTime >= player->comMax) {
                if (lbl_1_bss_4C != 2) {
                    fn_1_3CEC(player, &player->partner->pos);
                }
                fn_1_40EC(player);
                player->comTime = 0;
                player->comMax = frandmod(60);
            }
            else {
                player->comTime++;
            }
        }
    }
    else if (!player->unkDC) {
        if (player->holdF) {
            if (player->btnMask & HuPadBtnDown[player->padNo]) {
                if (lbl_1_bss_4C != 2) {
                    fn_1_3CEC(player, &player->partner->pos);
                }
                fn_1_40EC(player);
            }
        }
        else if (player->btnMask & HuPadBtnDown[player->padNo]) {
            if (lbl_1_bss_4C != 2 && lbl_1_bss_50 == 2 && player->mode == 0) {
                fn_1_2AE4(player, 10);
            }
        }
    }
    fn_1_2258(player);
}

void fn_1_35A8(void)
{
    s32 i;
    M789_PLAYER *player;
    float angle;
    float rad;
    float rad2;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_234[i] = omAddObjEx(lbl_1_bss_54, 100, 0, 0, -1, fn_1_2DB4);
        lbl_1_bss_234[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M789_PLAYER), HU_MEMNUM_OVL);
        player = lbl_1_bss_234[i]->data;
        player->no = i;
        lbl_1_bss_234[i]->work[0] = i;
        player->charNo = GwPlayerConf[player->no].charNo;
        player->grpNo = GwPlayerConf[player->no].grpNo;
        player->padNo = GwPlayerConf[player->no].padNo;
        player->comF = GwPlayerConf[player->no].type;
        player->comDif = GwPlayerConf[player->no].comDif;
    }
    for (i = 0; i < 8; i++) {
        angle = 22.5 + (270.0 + 45.0 * i);
        if (angle > 360.0) {
            angle -= 360.0;
        }
        rad = M_PI * angle / 180.0;
        lbl_1_bss_1D4[i].x = 350.0 * cos(rad);
        lbl_1_bss_1D4[i].y = 0.0f;
        lbl_1_bss_1D4[i].z = 350.0 * sin(rad);
    }
    for (i = 0; i < 5; i++) {
        angle = 90.0 + (180.0 + 72.0 * i);
        if (angle > 360.0) {
            angle -= 360.0;
        }
        rad2 = M_PI * angle / 180.0;
        lbl_1_bss_198[i].x = 230.0 * cos(rad2);
        lbl_1_bss_198[i].y = 0.0f;
        lbl_1_bss_198[i].z = 230.0 * sin(rad2);
        if (i == 2) {
            lbl_1_bss_198[i].x -= 25.0;
        }
        if (i == 3) {
            lbl_1_bss_198[i].x += 25.0;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_180[i].x = 150 * ((i == 0) ? -1 : 1);
        lbl_1_bss_180[i].y = 0.0f;
        lbl_1_bss_180[i].z = 0.0f;
    }
}

void fn_1_3A30(M789_PLAYER *player, HuVecF *target)
{
    player->moveTarget = *target;
    player->moveF = 1;
}

s32 fn_1_3A54(M789_PLAYER *player)
{
    HuVecF dir;
    HuVecF norm;
    float mag;
    float angle;

    if (!player->moveF) {
        return 1;
    }
    PSVECSubtract(&player->moveTarget, &player->pos, &dir);
    mag = PSVECSquareMag(&dir);
    if (mag < sqrtf(50.0)) {
        player->vel.x = player->vel.y = player->vel.z = 0.0f;
        return 1;
    }
    fn_1_2AE4(player, 8);
    PSVECNormalize(&dir, &player->vel);
    if (fabs(player->vel.x) < 0.000001 && fabs(player->vel.z) < 0.000001) {
        player->vel.x = player->vel.y = player->vel.z = 0.0f;
    }
    else {
        PSVECScale(&player->vel, &player->vel, 5.0f);
    }
    if (player->vel.x * player->vel.x + player->vel.z * player->vel.z >= 0.001) {
        PSVECNormalize(&player->vel, &norm);
        if (norm.z > 1.0f) {
            norm.z = 1.0f;
        }
        else if (norm.z < -1.0f) {
            norm.z = -1.0f;
        }
        angle = acos(norm.z);
        if (norm.x < 0.0f) {
            angle = -angle;
        }
        player->rot.y = 57.29578f * angle;
    }
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    Hu3DModelPosSetV(player->mdl, &player->pos);
    Hu3DModelRotSet(player->mdl, 0.0f, player->rot.y, 0.0f);
    return 0;
}

void fn_1_3CA4(M789_PLAYER *player)
{
    fn_1_2AE4(player, 0);
    player->moveF = 0;
}

s32 fn_1_3CDC(M789_PLAYER *player)
{
    return player->moveF == 0;
}

void fn_1_3CEC(M789_PLAYER *player, HuVecF *target)
{
    HuVecF dir;
    HuVecF fwd;
    HuVecF cross;

    player->lookTarget = *target;
    fwd.x = sin(0.017453292f * player->rot.y);
    fwd.y = 0.0f;
    fwd.z = cos(0.017453292f * player->rot.y);
    PSVECSubtract(&player->lookTarget, &player->pos, &dir);
    PSVECNormalize(&dir, &dir);
    player->rotAngle = 57.29578f * (float)acos(PSVECDotProduct(&fwd, &dir));
    player->rotTime = 0;
    player->rotMax = 15.0 * (player->rotAngle / 180.0);
    player->rotSpeed = player->rotAngle / player->rotMax;
    PSVECCrossProduct(&fwd, &dir, &cross);
    if (cross.y > 0.0) {
        player->rotDir = 1.0f;
    }
    else {
        player->rotDir = -1.0f;
    }
    player->rotF = 1;
}

s32 fn_1_3E84(M789_PLAYER *player)
{
    if (!player->rotF) {
        return 1;
    }
    if (player->rotTime >= player->rotMax) {
        return 1;
    }
    player->rot.y += player->rotDir * player->rotSpeed;
    player->rotTime++;
    Hu3DModelRotSet(player->mdl, 0.0f, player->rot.y, 0.0f);
    return 0;
}

void fn_1_3F14(M789_PLAYER *player)
{
    player->rotF = 0;
}

void fn_1_3F20(M789_PLAYER *player)
{
    HuVecF cross;
    HuVecF fwd;
    HuVecF dir;

    player->lookTarget = player->other->pos;
    fwd.x = sin(0.017453292f * player->rot.y);
    fwd.y = 0.0f;
    fwd.z = cos(0.017453292f * player->rot.y);
    PSVECSubtract(&player->lookTarget, &player->pos, &dir);
    PSVECNormalize(&dir, &dir);
    player->rotAngle = 57.29578f * (float)acos(PSVECDotProduct(&fwd, &dir));
    player->rotTime = 0;
    player->rotMax = 15.0 * (player->rotAngle / 180.0);
    player->rotSpeed = player->rotAngle / player->rotMax;
    PSVECCrossProduct(&fwd, &dir, &cross);
    if (cross.y > 0.0) {
        player->rotDir = 1.0f;
    }
    else {
        player->rotDir = -1.0f;
    }
    player->rotF = 1;
    fn_1_2AE4(player, 4);
}

void fn_1_40C8(M789_PLAYER *player)
{
    fn_1_2AE4(player, 5);
}

void fn_1_40EC(M789_PLAYER *player)
{
    fn_1_2AE4(player, 3);
}

s32 fn_1_4110(M789_PLAYER *player)
{
    return player->holdF;
}

void fn_1_4118(M789_PLAYER *player, M789_PROP *prop)
{
    Mtx mtx;

    player->holdF = 1;
    player->prop = prop;
    Hu3DModelHookSet(player->mdl, CharModelItemHookGet(player->charNo, 4, 0), prop->mdl[0]);
    fn_1_6308(prop);
    mtxRot(mtx, 0.0f, 180.0f, 0.0f);
    Hu3DModelMtxSet(player->prop->mdl[0], &mtx);
    prop->pos.x = prop->pos.y = prop->pos.z = 0.0f;
    Hu3DModelPosSetV(prop->mdl[0], &prop->pos);
    M789_SE_ADD(4, player->pos.x, player->pos.z);
}

void fn_1_4220(M789_PLAYER *player)
{
    Mtx hookMtx;
    Mtx mtx;

    PSMTXCopy(Hu3DData[player->prop->mdl[0]].mtx, mtx);
    Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 4, 0), hookMtx);
    player->prop->pos.x = hookMtx[0][3];
    player->prop->pos.y = hookMtx[1][3];
    player->prop->pos.z = hookMtx[2][3];
    Hu3DModelPosSetV(player->prop->mdl[0], &player->prop->pos);
    hookMtx[0][3] = 0.0f;
    hookMtx[1][3] = 0.0f;
    hookMtx[2][3] = 0.0f;
    PSMTXConcat(mtx, hookMtx, hookMtx);
    Hu3DModelMtxSet(player->prop->mdl[0], &hookMtx);
    player->prop = NULL;
    player->holdF = 0;
    Hu3DModelHookObjReset(player->mdl, CharModelItemHookGet(player->charNo, 4, 0));
    M789_SE_ADD(3, player->pos.x, player->pos.z);
}

void fn_1_4370(M789_PLAYER *player, HuVecF *out)
{
    Mtx mtx;
    HU3D_MODEL *model;
    float time;
    s16 motId;

    model = &Hu3DData[player->mdl];
    time = model->motWork.time;
    motId = model->motId;
    if (model->motId == player->mot[11]) {
        Hu3DMotionExec(player->mdl, player->mot[11], 14.0f, FALSE);
    }
    else {
        Hu3DMotionExec(player->mdl, player->mot[8], 39.0f, FALSE);
    }
    Hu3DModelObjMtxGet(player->mdl, CharModelItemHookGet(player->charNo, 4, 0), mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
    Hu3DMotionExec(player->mdl, motId, time, FALSE);
}
