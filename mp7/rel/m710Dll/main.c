#include "REL/m710Dll.h"
#include "math.h"
#include "game/flag.h"
#include "game/pad.h"
#include "game/wipe.h"

#ifndef FLT_MIN
#define FLT_MIN 1.175494351e-38F
#endif

void fn_1_3C6C(s16 mode, s16 frameNo);
void fn_1_3CA8(s16 mode, s16 frameNo);
void fn_1_3DB8(s16 mode, s16 frameNo);
void fn_1_3E0C(s16 mode, s16 frameNo);
void fn_1_3E10(s16 mode, s16 frameNo);
void fn_1_3E64(s16 mode, s16 frameNo);
void fn_1_3E68(s16 mode, s16 frameNo);
void fn_1_3E6C(s16 mode, s16 frameNo);
void fn_1_3E98(s16 mode, s16 frameNo);

#define M710_MOT(a, b)                                                                                                                         \
    { DATA_MAKE_NUM(a, 0x90), DATA_MAKE_NUM(a, 0x91), DATA_MAKE_NUM(a, 0x92), DATA_MAKE_NUM(a, 0x95), DATA_MAKE_NUM(a, 0x93),                \
        DATA_MAKE_NUM(a, 0x94), DATA_MAKE_NUM(b, 0x00), DATA_MAKE_NUM(b, 0x06), DATA_MAKE_NUM(b, 0x07) }

u32 lbl_1_data_0[12][9] = {
    M710_MOT(0xAA, 0xB0),
    M710_MOT(0x49, 0x4F),
    M710_MOT(0xDB, 0xE1),
    M710_MOT(0x107, 0x10D),
    M710_MOT(0xFF, 0x105),
    M710_MOT(0x1E, 0x24),
    M710_MOT(0xF8, 0xFE),
    M710_MOT(0x42, 0x48),
    M710_MOT(0xE8, 0xEE),
    M710_MOT(0x3B, 0x41),
    M710_MOT(0x17, 0x1D),
    M710_MOT(0x34, 0x3A),
};
float lbl_1_data_1B0[4][2] = { { 64.0f, 60.0f }, { 180.0f, 60.0f }, { 397.0f, 60.0f }, { 513.0f, 60.0f } };
u8 lbl_1_data_1D0[8] = { 1, 2, 4, 8, 16, 31, 0, 0 };
OM_CAMERA_VIEW lbl_1_data_1D8[2] = {
    { { 0.0f, 375.0f, 0.0f }, { -14.545f, 0.0f, 0.0f }, 4450.0f },
    { { 0.0f, 135.0f, 0.0f }, { -14.545f, 0.0f, 0.0f }, 2250.0f },
};
s32 lbl_1_data_210 = -1;
s32 lbl_1_data_214[4] = { 0 };
MGSEQ_PARAM lbl_1_data_224 = { 30, 0, fn_1_3C6C, fn_1_3CA8, fn_1_3DB8, fn_1_3E0C, fn_1_3E10, fn_1_3E64, fn_1_3E68, fn_1_3E6C, fn_1_3E98 };
char lbl_1_data_24C[] = "c000m2-itemhook-r";

s16 lbl_1_bss_9D8;
OMOBJ *lbl_1_bss_9D0;
OMOBJ *lbl_1_bss_9C8;
M710_PARTICLE lbl_1_bss_9B0;
OMOBJMAN *lbl_1_bss_F8;
OMOBJ *lbl_1_bss_F4;
OMOBJ *lbl_1_bss_F0;
OMOBJ *lbl_1_bss_E0[4];
OMOBJ *lbl_1_bss_DC;
M710_SE lbl_1_bss_5C[4];
s32 lbl_1_bss_58;
s32 lbl_1_bss_54;
HuVecF lbl_1_bss_28;
HuVecF lbl_1_bss_1C;
HuVecF lbl_1_bss_10;
M710_RUMBLE *lbl_1_bss_C;
HUPROCESS *lbl_1_bss_8;
s32 lbl_1_bss_4;

void fn_1_A0(HuVecF *pos)
{
    lbl_1_bss_28.x = pos->x;
    lbl_1_bss_28.y = pos->y;
    lbl_1_bss_28.z = pos->z;
}

void fn_1_C4(HuVecF *up)
{
    lbl_1_bss_1C.x = up->x;
    lbl_1_bss_1C.y = up->y;
    lbl_1_bss_1C.z = up->z;
}

void fn_1_E8(HuVecF *target)
{
    lbl_1_bss_10.x = target->x;
    lbl_1_bss_10.y = target->y;
    lbl_1_bss_10.z = target->z;
}

void fn_1_10C(void)
{
    Hu3DShadowPosSet(&lbl_1_bss_28, &lbl_1_bss_1C, &lbl_1_bss_10);
}

void fn_1_144(HuVecF *pos)
{
    lbl_1_bss_28.x = pos->x;
    lbl_1_bss_28.y = pos->y;
    lbl_1_bss_28.z = pos->z;
    lbl_1_bss_10.x = pos->x;
    lbl_1_bss_10.y = -100.0f;
    lbl_1_bss_10.z = pos->z - 150.0;
    Hu3DShadowPosSet(&lbl_1_bss_28, &lbl_1_bss_1C, &lbl_1_bss_10);
}

void fn_1_1C4(void)
{
    float stkX;
    float stkY;
    float subStkX = HuPadSubStkXf[0];
    float subStkY = HuPadSubStkYf[0];
    u16 btn = HuPadBtn[0];

    stkX = ((btn & PAD_BUTTON_RIGHT) != 0) - ((btn & PAD_BUTTON_LEFT) != 0);
    stkY = ((btn & PAD_BUTTON_UP) != 0) - ((btn & PAD_BUTTON_DOWN) != 0);

    Center.x += 25.0 * stkX * cos(M_PI * CRot.y / 180.0);
    Center.y += 25.0 * stkY;
    Center.z += 25.0 * -stkX * sin(M_PI * CRot.y / 180.0);
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_Y) != 0) - ((HuPadBtn[0] & PAD_BUTTON_X) != 0));
    CRot.x -= subStkY;
    CRot.y += subStkX;
}

void fn_1_42C(s32 no)
{
    CZoom = lbl_1_data_1D8[no].zoom;
    Center.x = lbl_1_data_1D8[no].center.x;
    Center.y = lbl_1_data_1D8[no].center.y;
    Center.z = lbl_1_data_1D8[no].center.z;
    CRot.x = lbl_1_data_1D8[no].rot.x;
    CRot.y = lbl_1_data_1D8[no].rot.y;
    CRot.z = lbl_1_data_1D8[no].rot.z;
}

void fn_1_490(s32 no)
{
    omCameraViewMove(&lbl_1_data_1D8[no], 60, 3);
}

void fn_1_4C8(void)
{
}

void fn_1_4CC(OMOBJ *obj)
{
    s32 i;
    s32 seNo;
    M710_PLAYER *player;
    s32 vol;

    for (i = 0; i < 4; i++) {
        s32 seTbl[4] = { 0x544, 0x545, 0x546, 0x547 };
        if (lbl_1_bss_5C[i].num > 3) {
            lbl_1_bss_5C[i].num = 3;
        }
        if (lbl_1_bss_5C[i].num > 0) {
            if (seTbl[i] != -1) {
                float x = lbl_1_bss_5C[i].x[lbl_1_bss_5C[i].num - 1];
                float z = lbl_1_bss_5C[i].z[lbl_1_bss_5C[i].num - 1];
                lbl_1_bss_5C[i].seId = seNo = HuAudFXPlay(seTbl[i]);
                HuAudFXPanning(seNo, 64.0f + 63.0f * (0.25f * (x / 400.0f)) + 0.5);
                vol = 104.0f + 23.0f * (1.0f + z / 400.0f) + 0.5;
                HuAudFXVolSet(seNo, (vol < 0) ? 0 : ((vol >= 127) ? 127 : vol));
            }
            lbl_1_bss_5C[i].num--;
        }
    }
    for (i = 0; i < 4; i++) {
        HuVecF pos;
        float x;
        float z;
        s32 v;
        player = lbl_1_bss_E0[i]->data;
        Hu3DModelPosGet(player->mdlId, &pos);
        x = pos.x;
        z = pos.z;
        v = 104.0f + 23.0f * (1.0f + z / 400.0f) + 0.5;
        vol = (v < 0) ? 0 : ((v >= 127) ? 127 : v);
        CharModelVoicePanSet(player->charNo, 64.0f + 63.0f * (0.25f * (x / 400.0f)) + 0.5);
        CharModelVoiceVolSet(player->charNo, vol);
    }
}

void fn_1_818(void)
{
    s32 i;
    M710_RUMBLE *rumble = lbl_1_bss_8->property;
    M710_PLAYER *player[4];
    s32 j;

    for (i = 0; i < 4; i++) {
        player[i] = lbl_1_bss_E0[i]->data;
    }
    for (i = 0; i < rumble->num; i++) {
        for (j = 0; j < 4; j++) {
            if (player[j]->com == 0) {
                HuPadRumbleSet(GwPlayerConf[player[j]->unk0].padNo, rumble->time + rumble->wait, rumble->time, rumble->wait);
            }
        }
        if (i == rumble->num - 1) {
            HuPrcEnd();
        }
        else {
            HuPrcSleep(rumble->time + rumble->wait);
        }
    }
}

void fn_1_924(s32 mode, s16 time, s16 wait, s16 num)
{
    M710_GAME *game = lbl_1_bss_F4->data;
    M710_STAGE *stage = lbl_1_bss_9D0->data;
    M710_PLAYER *player[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        player[i] = lbl_1_bss_E0[i]->data;
    }
    switch (mode) {
        case 0:
            if (game->mode) {
                lbl_1_bss_8 = HuPrcChildCreate(fn_1_818, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_F8);
                lbl_1_bss_C->time = time;
                lbl_1_bss_C->wait = wait;
                lbl_1_bss_C->num = num;
                lbl_1_bss_8->property = lbl_1_bss_C;
            }
            else {
                if (game->unk4 == 0) {
                    for (i = 0; i < 4; i++) {
                        player[i]->unkBC = TRUE;
                    }
                }
                lbl_1_bss_9B0.unk8 = 0;
                lbl_1_bss_9B0.unkA = num * (time + wait);
                lbl_1_bss_9B0.unkC = 100.0f;
                lbl_1_bss_9B0.unk10 = 70.0f;
            }
            stage->time = 0;
            stage->unkC = time;
            stage->unkE = wait;
            stage->unk10 = num * (time + wait);
            break;
        case 1:
            if (game->mode) {
                lbl_1_bss_8 = HuPrcChildCreate(fn_1_818, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_F8);
                lbl_1_bss_C->time = time;
                lbl_1_bss_C->wait = wait;
                lbl_1_bss_C->num = num;
                lbl_1_bss_8->property = lbl_1_bss_C;
            }
            else {
                if (game->unk4 == 0) {
                    for (i = 0; i < 4; i++) {
                        player[i]->unkBC = TRUE;
                    }
                }
                lbl_1_bss_9B0.unk8 = 0;
                lbl_1_bss_9B0.unkA = num * (time + wait);
                lbl_1_bss_9B0.unkC = 150.0f;
                lbl_1_bss_9B0.unk10 = 120.0f;
            }
            stage->time = 0;
            stage->unkC = time;
            stage->unkE = wait;
            stage->unk10 = num * (time + wait);
            break;
    }
}

void fn_1_BB8(M710_PLAYER *player)
{
    HuVecF pos;
    HuVecF hook;
    HuVecF dir;

    Hu3DModelPosGet(player->mdlId, &pos);
    pos.y = 0.0f;
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &hook);
    hook.y = 0.0f;
    PSVECSubtract(&hook, &pos, &dir);
    PSVECScale(&dir, &dir, 0.5f);
    PSVECAdd(&pos, &dir, &player->unk4C);
}

void fn_1_EBC(OMOBJ *obj);
void fn_1_16EC(OMOBJ *obj);
void fn_1_3F1C(s16 mode, s16 frameNo);

void fn_1_C58(OMOBJ *obj)
{
    u32 mask[4] = { PAD_CHAN0_BIT, PAD_CHAN1_BIT, PAD_CHAN2_BIT, PAD_CHAN3_BIT };
    M710_GAME *work = obj->data;

    fn_1_42C(0);
    lbl_1_bss_54 = 0;
    if (GwPlayerConf[0].type == 1 && GwPlayerConf[1].type == 1 && GwPlayerConf[2].type == 1 && GwPlayerConf[3].type == 1) {
        work->unk4 = 1;
        work->mode = 0;
    }
    else {
        work->unk4 = 0;
        if (!GWVibrateGet()) {
            work->mode = 0;
        }
        else if ((!(mask[GwPlayerConf[0].padNo] & HuPadRumbleGet()) && GwPlayerConf[0].type == 0)
            || (!(mask[GwPlayerConf[1].padNo] & HuPadRumbleGet()) && GwPlayerConf[1].type == 0)
            || (!(mask[GwPlayerConf[2].padNo] & HuPadRumbleGet()) && GwPlayerConf[2].type == 0)
            || (!(mask[GwPlayerConf[3].padNo] & HuPadRumbleGet()) && GwPlayerConf[3].type == 0)) {
            work->mode = 0;
        }
        else {
            work->mode = 1;
        }
    }
    work->time = 0;
    work->maxTime = 240;
    work->unkC = 3;
    work->unkE = 2;
    work->state = 4;
    MgSeqModeHookAdd(4, fn_1_3F1C);
    obj->objFunc = fn_1_EBC;
}

void fn_1_EBC(OMOBJ *obj)
{
    M710_GAME *work = obj->data;
    M710_PLAYER *player[4];
    s32 i;
    s32 j;
    s32 num;
    M710_PLAYER *other;
    HuVecF posA;
    HuVecF posB;
    HuVecF dir;
    float dist;

    for (i = 0; i < 4; i++) {
        player[i] = lbl_1_bss_E0[i]->data;
    }
    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (lbl_1_bss_58 >= 5) {
        for (i = 0; i < 4; i++) {
            for (j = i; j < 4; j++) {
                if (j != i) {
                    other = lbl_1_bss_E0[j]->data;
                    PSVECAdd(&player[i]->unk4C, &player[i]->unk34, &posA);
                    PSVECAdd(&other->unk4C, &other->unk34, &posB);
                    PSVECSubtract(&posA, &posB, &dir);
                    if (PSVECSquareMag(&dir) < 15625.0f) {
                        player[i]->unk7C |= lbl_1_data_1D0[j];
                        other->unk7C |= lbl_1_data_1D0[i];
                    }
                    else {
                        player[i]->unk7C &= ~lbl_1_data_1D0[j];
                        other->unk7C &= ~lbl_1_data_1D0[i];
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            PSVECAdd(&player[i]->unk4C, &player[i]->unk34, &dir);
            if (PSVECSquareMag(&dir) > 438906.25f) {
                player[i]->unk7C |= 0x10;
            }
            else {
                player[i]->unk7C &= ~0x10;
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (j != player[i]->unk0 && (lbl_1_data_1D0[j] & player[i]->unk7C)) {
                    other = lbl_1_bss_E0[j]->data;
                    PSVECSubtract(&other->unk4C, &player[i]->unk4C, &dir);
                    dist = PSVECMag(&dir);
                    PSVECNormalize(&dir, &dir);
                    PSVECScale(&dir, &dir, 125.0f - dist);
                    PSVECScale(&dir, &dir, 0.3f);
                    PSVECAdd(&dir, &other->unk64, &other->unk64);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (player[i]->unk7C & 0x10) {
                PSVECAdd(&player[i]->unk4C, &player[i]->unk34, &dir);
                dist = PSVECMag(&dir) - 662.5f;
                PSVECNormalize(&dir, &dir);
                PSVECScale(&dir, &dir, dist);
                PSVECScale(&dir, &dir, -1.0f);
                PSVECScale(&dir, &dir, 0.3f);
                PSVECAdd(&dir, &player[i]->unk64, &player[i]->unk64);
            }
        }
        for (i = 0; i < 4; i++) {
            player[i]->unk70 = player[i]->unk58;
            PSVECAdd(&player[i]->unk70, &player[i]->unk64, &player[i]->unk70);
            player[i]->unk70.y = 0.0f;
            player[i]->unk34 = player[i]->unk70;
            PSVECAdd(&player[i]->pos, &player[i]->unk70, &player[i]->pos);
            Hu3DModelPosSetV(player[i]->mdlId, &player[i]->pos);
            fn_1_BB8(player[i]);
            player[i]->unk58.x = player[i]->unk58.y = player[i]->unk58.z = player[i]->unk64.x = player[i]->unk64.y = player[i]->unk64.z
                = player[i]->unk70.x = player[i]->unk70.y = player[i]->unk70.z = 0.0f;
        }
    }
    switch (lbl_1_bss_58) {
        case 5:
            switch (work->state) {
                case 1:
                    if (work->time < work->maxTime) {
                        work->time++;
                    }
                    else if (work->time == work->maxTime) {
                        num = frandmod(5) + 3;
                        fn_1_924(0, 10, 10, num);
                        work->state = 2;
                        work->time = 0;
                        work->maxTime = num * 20;
                    }
                    break;
                case 2:
                    if (work->time < work->maxTime) {
                        work->time++;
                    }
                    else if (work->time == work->maxTime) {
                        if (frandmod(work->unkC) < work->unkE || (work->unkC == 0 && work->unkE == 0 && frandf() < 2.0 / 3.0)) {
                            fn_1_924(1, 1, 1, 40);
                            work->state = 3;
                            work->unkE -= (work->unkE >= 1) ? 1 : 0;
                            work->unkC -= (work->unkC >= 1) ? 1 : 0;
                            work->time = 0;
                            work->maxTime = 30;
                            M710SeAdd(&lbl_1_bss_5C[1], 0.0f, 0.0f);
                        }
                        else {
                            work->state = 1;
                            work->unkC -= (work->unkC >= 1) ? 1 : 0;
                            work->time = 0;
                            work->maxTime = 240;
                        }
                    }
                    break;
                case 3:
                    if (work->time < work->maxTime) {
                        work->time++;
                    }
                    else if (work->time == work->maxTime) {
                        work->state = 4;
                        work->maxTime = 80 - work->time;
                        work->time = 0;
                    }
                    break;
                case 4:
                case 5:
                    if (work->time == work->maxTime - 10) {
                        work->state = 5;
                        work->time++;
                    }
                    else if (work->time == work->maxTime) {
                        work->time = 0;
                        work->maxTime = 240;
                        work->state = 1;
                        for (i = 0; i < 4; i++) {
                            if (player[i]->mode == 7) {
                                break;
                            }
                        }
                        if (i == 4 && lbl_1_bss_5C[1].seId != -1) {
                            HuAudFXStop(lbl_1_bss_5C[1].seId);
                        }
                    }
                    else {
                        work->time++;
                    }
                    break;
            }
            break;
        case 6:
            work->state = 6;
            obj->objFunc = fn_1_16EC;
            break;
    }
}

void fn_1_16EC(OMOBJ *obj)
{
    M710_PLAYER *player[4];
    s32 i;
    s32 max;
    s32 winNo;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    for (i = 0; i < 4; i++) {
        player[i] = lbl_1_bss_E0[i]->data;
    }
    if (lbl_1_bss_58 >= 7) {
        for (i = 0; i < 4; i++) {
            HuPadBtn[player[i]->padNo] &= ~PAD_BUTTON_A;
            HuPadBtnDown[player[i]->padNo] &= ~PAD_BUTTON_A;
        }
    }
    if (lbl_1_bss_58 == 7) {
        if (lbl_1_bss_4 == 0) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        }
        if (lbl_1_bss_4 == 60) {
            max = -1;
            for (i = 0; i < 4; i++) {
                if (max < player[i]->score) {
                    max = player[i]->score;
                }
            }
            for (i = 0; i < 4; i++) {
                if (max == player[i]->score) {
                    lbl_1_bss_54++;
                    lbl_1_data_214[i] = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                player[i]->pos.x = player[i]->unk0 * 200 - 300;
                player[i]->pos.y = 0.0f;
                player[i]->pos.z = 0.0f;
                Hu3DModelPosSetV(player[i]->mdlId, &player[i]->pos);
                player[i]->rot.x = player[i]->rot.y = player[i]->rot.z = 0.0f;
                Hu3DModelRotSetV(player[i]->mdlId, &player[i]->rot);
                Hu3DModelHookObjReset(player[i]->mdlId, lbl_1_data_24C);
                Hu3DModelRotSet(player[i]->unk82, player[i]->rot.x - 90.0f, player[i]->rot.y, player[i]->rot.z);
                Hu3DModelPosSet(player[i]->unk82, player[i]->pos.x, 40.0f + player[i]->pos.y, 200.0f + player[i]->pos.z);
                Hu3DModelAttrSet(player[i]->mdlId, HU3D_MOTATTR_LOOP);
                CharMotionSet(player[i]->charNo, player[i]->motId[6]);
                player[i]->motNo = player[i]->motId[6];
            }
            fn_1_42C(1);
        }
        else if (lbl_1_bss_4 == 120) {
            WipeCreate(WIPE_MODE_IN, 5, 60);
        }
        else if (lbl_1_bss_4 == 180) {
            if (lbl_1_bss_54 != 0 && lbl_1_bss_54 != 4) {
                MgSeqModeNext();
                MgSeqWinSet(lbl_1_data_214[0] ? player[0]->charNo : -1, lbl_1_data_214[1] ? player[1]->charNo : -1,
                    lbl_1_data_214[2] ? player[2]->charNo : -1, lbl_1_data_214[3] ? player[3]->charNo : -1);
                for (i = 0; i < 4; i++) {
                    CharMotionShiftSet(player[i]->charNo, player[i]->motId[lbl_1_data_214[i] ? 7 : 8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                    if (lbl_1_data_214[i]) {
                        winNo = player[i]->unk0;
                        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                            GwPlayer[(winNo) & 3].mgCoinBonus = 10;
                        }
                    }
                }
            }
            else {
                MgSeqModeNext();
                MgSeqWinSet(-1, -1, -1, -1);
                for (i = 0; i < 4; i++) {
                    CharMotionShiftSet(player[i]->charNo, player[i]->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                }
            }
        }
    }
}

void fn_1_223C(OMOBJ *obj);

void fn_1_1D64(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    s32 i;
    HuVecF hookPos;

    player->unkB8 = 0;
    player->unkBC = 0;
    player->mdlId = CharModelCreate(player->charNo, 4);
    player->unk82 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x59, 5) + player->unk0, HU_MEMNUM_OVL, HEAP_MODEL));
    player->unk84 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x59, 10), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(player->mdlId, 0);
    CharEffectLayerSet(7);
    Hu3DModelShadowSet(player->mdlId);
    Hu3DModelShadowSet(player->unk82);
    for (i = 0; i < 9; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_0[player->charNo][i]);
    }
    CharMotionSet(player->charNo, player->motId[0]);
    player->motNo = player->motId[0];
    Hu3DModelAttrSet(player->unk82, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(player->unk84, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(player->unk84, HU3D_ATTR_DISPOFF);
    player->pos.x = 350.0 * ((player->unk0 % 2 == 0) ? -1.0 : 1.0);
    player->pos.y = 0.0f;
    player->pos.z = 350.0 * ((player->unk0 < 2) ? -1.0 : 1.0);
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    player->unk34.x = player->unk34.y = player->unk34.z = 0.0f;
    player->rot.x = player->rot.z = 0.0f;
    player->rot.y = -45.0f;
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &hookPos);
    hookPos.y += 25.0;
    Hu3DModelPosSetV(player->unk84, &hookPos);
    Hu3DModelScaleSet(player->unk84, 0.75f, 0.75f, 0.75f);
    Hu3DModelHookSet(player->mdlId, lbl_1_data_24C, player->unk82);
    fn_1_BB8(player);
    player->unk64.x = player->unk64.y = player->unk64.z = 0.0f;
    player->unk7C = 0;
    player->mode = 0;
    if (player->com) {
        HuVecF zero = { 0.0f, 0.0f, 0.0f };
        player->unk9C = 0;
        player->unk9E = (4 - player->comDif) * 20 + frandmod(30);
        player->unkA0 = 0;
        player->unkA2 = (120 - player->comDif * 20) + frandmod(10);
        if (player->comDif == 0) {
            player->unkA2 += 20;
        }
        player->unkA4 = zero;
        player->unkB4 = 0;
    }
    player->score = 0;
    player->scoreBox = MgScoreBoxCreateChar(90, 48, player->charNo);
    MgScoreBoxPosSet(player->scoreBox, lbl_1_data_1B0[player->unk0][0], lbl_1_data_1B0[player->unk0][1]);
    MgScoreBoxCharColorSet(player->scoreBox, player->grpNo);
    MgScoreBoxTPLvlSet(player->scoreBox, 1.0f);
    MgScoreBoxDispSet(player->scoreBox, 0);
    player->scoreP = MgScoreCreate(DATA_MAKE_NUM(0xBA, 0x1A), -1, 1);
    MgScoreDigitNumSet(player->scoreP, 2);
    MgScorePosSet(player->scoreP, 4.0f + lbl_1_data_1B0[player->unk0][0], lbl_1_data_1B0[player->unk0][1]);
    MgScoreColorSet(player->scoreP, 255, 216, 21);
    MgScoreValueIntSet(player->scoreP, player->score);
    MgScoreDispOff(player->scoreP);
    obj->objFunc = fn_1_223C;
}

void fn_1_2528(OMOBJ *obj);

static inline BOOL M710MotionEndCheck(s16 mdlId)
{
    float maxTime = Hu3DMotionMaxTimeGet(mdlId);
    return Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= maxTime;
}

void fn_1_223C(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    HuVecF pos;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    switch (lbl_1_bss_58) {
        case 2:
            if (lbl_1_bss_4 == 120) {
                CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                player->motNo = player->motId[3];
            }
            else if (lbl_1_bss_4 > 60) {
                if (M710MotionEndCheck(player->mdlId)) {
                    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_REV);
                    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_PAUSE);
                }
            }
            break;
        case 3:
            if (lbl_1_bss_4 == 0) {
                CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 15.0f, HU3D_MOTATTR_NONE);
                player->motNo = player->motId[0];
                obj->objFunc = fn_1_2528;
            }
            break;
    }
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &pos);
    pos.y += 25.0;
    Hu3DModelPosSetV(player->unk84, &pos);
}

void fn_1_23F4(s32 cameraBit, Mtx mtx)
{
    HuVecF x = { 1.0f, 0.0f, 0.0f };
    HuVecF y = { 0.0f, 1.0f, 0.0f };
    HuVecF z = { 0.0f, 0.0f, 1.0f };
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    Hu3DCameraPosGet(cameraBit, &pos, &up, &target);
    PSVECSubtract(&target, &pos, &z);
    z.y = 0.0f;
    PSVECNormalize(&z, &z);
    PSVECCrossProduct(&z, &y, &x);
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

void fn_1_3368(OMOBJ *obj);
void fn_1_30FC(OMOBJ *obj);
void fn_1_3768(OMOBJ *obj);

void fn_1_2528(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    M710_GAME *game = lbl_1_bss_F4->data;
    HuVecF dir = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    s32 i;
    s16 best;
    float min;
    float dist;
    float mag;
    HuVecF vec;
    HuVecF hook;
    HuVecF norm;
    M710_PROP *prop;
    M710_PLAYER *other;
    s32 a;
    s32 b;
    s32 c;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    Hu3DModelPosGet(player->mdlId, &player->pos);
    Hu3DModelRotGet(player->mdlId, &player->rot);
    switch (lbl_1_bss_58) {
        case 3:
            Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
            break;
        case 5:
            if (game->state == 4 && game->time + 20 < game->maxTime && player->mode != 3 && player->mode != 4) {
                player->mode = 6;
                player->unkBC = 0;
                break;
            }
            if (player->com == 0) {
                dir.x = HuPadStkX[player->padNo] / 5.6;
                dir.y = 0.0f;
                dir.z = HuPadStkY[player->padNo] / 5.6;
                fn_1_23F4(1, mtx);
                PSMTXMultVec(mtx, &dir, &dir);
            }
            else {
                switch (player->unkB4) {
                    case 0:
                        if (player->unk9C == player->unk9E) {
                            min = 10000.0f;
                            best = -1;
                            for (i = 0; i < 10; i++) {
                                if (i != player->unkB0) {
                                    PSVECSubtract(&lbl_1_data_5A8.pos[i], &player->pos, &vec);
                                    dist = (PSVECMag(&vec) < FLT_MIN) ? FLT_MIN : PSVECMag(&vec);
                                    if (dist < min) {
                                        min = dist;
                                        best = i;
                                    }
                                }
                            }
                            player->unkB0 = (best == -1) ? player->unkB0 : best;
                            player->unkA4 = lbl_1_data_5A8.pos[player->unkB0];
                            player->unkB4 = 1;
                            player->unk9C = 0;
                            player->unk9E = 180;
                        }
                        else {
                            dir.x = dir.y = dir.z = 0.0f;
                            player->unk9C++;
                        }
                        break;
                    case 1:
                        prop = lbl_1_bss_A54->data;
                        min = 10000.0f;
                        best = -1;
                        for (i = 0; i < 10; i++) {
                            if (prop->item[i].state == 1 || prop->item[i].state == 2) {
                                PSVECSubtract(&lbl_1_data_5A8.pos[i], &player->pos, &vec);
                                dist = (PSVECMag(&vec) < FLT_MIN) ? FLT_MIN : PSVECMag(&vec);
                                if (dist < min) {
                                    min = dist;
                                    best = i;
                                }
                            }
                        }
                        player->unkB0 = (best == -1) ? player->unkB0 : best;
                        player->unkA4 = lbl_1_data_5A8.pos[player->unkB0];
                        PSVECSubtract(&player->unkA4, &player->pos, &vec);
                        if (PSVECMag(&vec) < 31.25f) {
                            player->unkB4 = 0;
                            player->unk9C = 0;
                            a = (player->comDif == 2 || player->comDif == 3) ? 0 : 25;
                            b = (player->comDif == 3) ? 0 : 30;
                            c = (player->comDif == 1 || player->comDif == 2 || player->comDif == 3) ? 0 : 25;
                            player->unk9E = (3 - player->comDif) * 60 + (b + a + c + frandmod(20));
                            dir.x = dir.y = dir.z = 0.0f;
                        }
                        else {
                            for (i = 0; i < 10; i++) {
                                if (prop->item[i].state == 1 || prop->item[i].state == 2) {
                                    PSVECSubtract(&lbl_1_data_5A8.pos[i], &player->pos, &vec);
                                    dist = PSVECMag(&vec) / 100.0f;
                                    PSVECScale(&vec, &vec, -0.0f / pow(dist, 1.0f) + 13000.0f / pow(dist, 2.5f));
                                    PSVECAdd(&dir, &vec, &dir);
                                }
                            }
                            for (i = 0; i < 4; i++) {
                                other = lbl_1_bss_E0[i]->data;
                                if (i != player->unk0) {
                                    PSVECSubtract(&other->pos, &player->pos, &vec);
                                    dist = PSVECMag(&vec) / 100.0f;
                                    PSVECScale(&vec, &vec, -1000.0f / pow(dist, 1.5f) + 1000.0f / pow(dist, 3.0f));
                                    PSVECAdd(&dir, &vec, &dir);
                                }
                            }
                            if (fabs(dir.x) < (double)FLT_MIN && fabs(dir.z) < (double)FLT_MIN) {
                                dir.x = dir.y = dir.z = 0.0f;
                            }
                            else {
                                PSVECNormalize(&dir, &dir);
                                PSVECScale(&dir, &dir, 10.0f);
                            }
                        }
                        break;
                }
            }
            player->unk58 = dir;
            mag = dir.x * dir.x + dir.z * dir.z;
            if (mag >= FLT_MIN) {
                float angle;
                PSVECNormalize(&dir, &norm);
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
            if (FLT_MIN <= mag && mag < 25.0) {
                player->mode = 1;
            }
            else if (mag >= 25.0) {
                player->mode = 2;
            }
            else {
                player->mode = 0;
            }
            if (player->com == 0) {
                if (HuPadBtn[player->padNo] & PAD_BUTTON_A) {
                    player->mode = 3;
                }
            }
            else if (game->state == 2) {
                if (player->unkA0 == player->unkA2) {
                    player->mode = 3;
                    player->unkA0 = 0;
                    player->unkA2 = (3 - player->comDif) * 20 + frandmod(15);
                }
                else {
                    player->unkA0++;
                }
            }
            else if (game->state == 1) {
                player->unkA0 = 0;
            }
            break;
        case 6:
        case 7:
            if (player->motNo != player->motId[0]) {
                player->mode = 0;
            }
            obj->objFunc = fn_1_3768;
            break;
    }
    MgScoreValueIntSet(player->scoreP, player->score);
    switch (player->mode) {
        case 0:
            if (player->motNo != player->motId[0]) {
                CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                player->motNo = player->motId[0];
            }
            break;
        case 1:
            if (player->motNo != player->motId[1]) {
                CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                player->motNo = player->motId[1];
            }
            break;
        case 2:
            if (player->motNo != player->motId[2]) {
                CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                player->motNo = player->motId[2];
            }
            break;
        case 3:
            obj->objFunc = fn_1_3368;
            break;
        case 6:
            player->unk7E = 0;
            obj->objFunc = fn_1_30FC;
            break;
    }
    if (player->mode != 3) {
        Hu3DModelRotSetV(player->mdlId, &player->rot);
    }
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &hook);
    hook.y += 25.0;
    Hu3DModelPosSetV(player->unk84, &hook);
}

void fn_1_30FC(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    M710_GAME *game = lbl_1_bss_F4->data;
    HuVecF pos;

    switch (player->mode) {
        case 6:
            if (player->unk7E == 10) {
                player->mode = 7;
                player->unk7E = 0;
                player->unk80 = 130;
                if (player->motNo != player->motId[4]) {
                    CharMotionShiftSet(player->charNo, player->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    player->motNo = player->motId[4];
                }
                _CharFXPlay(player->charNo, 0x1FE, 0);
            }
            else if (player->unk7E == 0) {
                if (player->motNo != player->motId[0]) {
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    player->motNo = player->motId[0];
                }
                player->unk7E++;
            }
            else {
                player->unk7E++;
            }
            break;
        case 7:
            if (game->state != 4 && game->state != 3) {
                if (player->unk7E >= player->unk80) {
                    player->unk7E = 0;
                    player->unk80 = 120;
                    player->mode = 8;
                    CharMotionShiftSet(player->charNo, player->motId[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    player->motNo = player->motId[5];
                }
                else {
                    player->unk7E++;
                }
            }
            break;
        case 8:
            if (player->unk7E == player->unk80) {
                player->unk7E = 0;
                player->mode = 0;
                player->unkA0 = 0;
                player->unkA2 = (120 - player->comDif * 20) + frandmod(10);
                obj->objFunc = fn_1_2528;
            }
            else {
                player->unk7E++;
            }
            break;
    }
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &pos);
    pos.y += 25.0;
    Hu3DModelPosSetV(player->unk84, &pos);
}

void fn_1_3368(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    M710_GAME *game = lbl_1_bss_F4->data;
    HuVecF pos;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (player->com) {
        if (game->state == 2 || game->state == 3 || game->state == 4) {
            HuPadBtn[player->padNo] |= PAD_BUTTON_A;
        }
        else if (player->unkA0 < player->unkA2) {
            HuPadBtn[player->padNo] |= PAD_BUTTON_A;
            player->unkA0++;
        }
        else {
            HuPadBtn[player->padNo] &= ~PAD_BUTTON_A;
        }
    }
    if (lbl_1_bss_58 >= 6) {
        HuPadBtn[player->padNo] &= ~PAD_BUTTON_A;
    }
    switch (player->mode) {
        case 3:
            player->unk7E = 0;
            player->mode = 4;
            if (player->motNo != player->motId[3]) {
                CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                player->motNo = player->motId[3];
            }
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV);
            break;
        case 4:
            if (player->unk7E++ <= Hu3DMotionMaxTimeGet(player->mdlId) || (HuPadBtn[player->padNo] & PAD_BUTTON_A)) {
                if (M710MotionEndCheck(player->mdlId)) {
                    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_PAUSE);
                }
            }
            else if (game->state == 4) {
                player->unk80 = 0;
                player->unk7E = 0;
                player->mode = 0;
                player->unkA0 = 0;
                player->unkA2 = (120 - player->comDif * 20) + frandmod(10);
                obj->objFunc = fn_1_2528;
            }
            else {
                player->unk7E = 0;
                player->unk80 = Hu3DMotionMaxTimeGet(player->mdlId);
                player->mode = 5;
                Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
            }
            break;
        case 5:
            if (player->unk7E++ >= player->unk80) {
                player->unk80 = 0;
                player->unk7E = 0;
                player->mode = 0;
                player->unkA0 = 0;
                player->unkA2 = (120 - player->comDif * 20) + frandmod(10);
                obj->objFunc = fn_1_2528;
            }
            else if (HuPadBtn[player->padNo] & PAD_BUTTON_A) {
                player->mode = 3;
            }
            break;
    }
    Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &pos);
    pos.y += 25.0;
    Hu3DModelPosSetV(player->unk84, &pos);
}

void fn_1_3768(OMOBJ *obj)
{
    M710_PLAYER *player = obj->data;
    HuVecF pos;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (lbl_1_bss_58 == 7 && lbl_1_bss_4 >= 60 && player->motNo != player->motId[6]) {
        if (player->motNo != player->motId[6]) {
            CharMotionSet(player->charNo, player->motId[6]);
            player->motNo = player->motId[6];
        }
    }
    if (lbl_1_bss_58 <= 6) {
        Hu3DModelObjPosGet(player->mdlId, lbl_1_data_24C, &pos);
        pos.y += 25.0;
        Hu3DModelPosSetV(player->unk84, &pos);
    }
}

void fn_1_3968(OMOBJ *obj);

void fn_1_3844(OMOBJ *obj)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 40000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    fn_1_42C(0);
    omOutView(NULL);
    obj->objFunc = fn_1_3968;
}

void fn_1_3968(OMOBJ *obj)
{
    omOutView(NULL);
}

void ObjectSetup(void)
{
    HuVecF lightPos = { 0.0f, 1000.0f, 1000.0f };
    HuVecF lightAim = { 0.0f, -1.0f, -1.0f };
    s32 i;
    OMOBJ *obj;
    M710_PLAYER *player;
    s16 lightId;

    lbl_1_bss_F8 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_F8);
    lbl_1_bss_F4 = omAddObjEx(lbl_1_bss_F8, 101, 0, 0, 1, fn_1_C58);
    lbl_1_bss_F4->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_GAME), HU_MEMNUM_OVL);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_E0[i] = omAddObjEx(lbl_1_bss_F8, 100, 0, 0, 4, fn_1_1D64);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_PLAYER), HU_MEMNUM_OVL);
        player = obj->data;
        player->unk0 = i;
        obj->work[0] = i;
        player->charNo = GwPlayerConf[player->unk0].charNo;
        player->grpNo = GwPlayerConf[player->unk0].grpNo;
        player->padNo = GwPlayerConf[player->unk0].padNo;
        player->com = GwPlayerConf[player->unk0].type;
        player->comDif = GwPlayerConf[player->unk0].comDif;
    }
    fn_1_728C();
    lbl_1_bss_F0 = omAddObjEx(lbl_1_bss_F8, 0x7FDA, 0, 0, -1, fn_1_3844);
    lbl_1_bss_F0->data = HuMemDirectMallocNum(HEAP_HEAP, 0x1C, HU_MEMNUM_OVL);
    fn_1_7F08();
    fn_1_5FAC();
    fn_1_6E4C();
    lbl_1_bss_DC = omAddObjEx(lbl_1_bss_F8, 106, 0, 0, -1, fn_1_4CC);
    fn_1_601C();
    fn_1_61FC();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lightId, &lightPos, &lightAim);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DGLightColorSet(lightId, 192, 192, 192, 255);
    frandom(OSGetTime() & 0xFFFFFFFF);
    MgSeqCreate(&lbl_1_data_224);
}

void fn_1_3C6C(s16 mode, s16 frameNo)
{
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_RUMBLE), HU_MEMNUM_OVL);
    MgSeqModeNext();
}

void fn_1_3CA8(s16 mode, s16 frameNo)
{
    M710_GAME *game = lbl_1_bss_F4->data;

    if (frameNo == 0) {
        game->state = 0;
    }
    else if (frameNo == 60) {
        fn_1_924(0, 10, 10, 3);
        game->state = 2;
    }
    else if (frameNo == 120) {
        fn_1_924(1, 1, 1, 30);
        game->state = 4;
        M710SeAdd(&lbl_1_bss_5C[1], 0.0f, 0.0f);
    }
    else if (frameNo == 180) {
        game->state = 1;
    }
    else if (frameNo == 179) {
        game->time = 0;
        game->maxTime = 240;
    }
}

void fn_1_3DB8(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        if (lbl_1_bss_5C[1].seId != -1) {
            HuAudFXStop(lbl_1_bss_5C[1].seId);
        }
        lbl_1_data_210 = HuAudBGMPlay(0x35);
    }
}

void fn_1_3E0C(s16 mode, s16 frameNo)
{
}

void fn_1_3E10(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_data_210, 1000);
        if (lbl_1_bss_5C[1].seId != -1) {
            HuAudFXStop(lbl_1_bss_5C[1].seId);
        }
    }
}

void fn_1_3E64(s16 mode, s16 frameNo)
{
}

void fn_1_3E68(s16 mode, s16 frameNo)
{
}

void fn_1_3E6C(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_3E98(s16 mode, s16 frameNo)
{
    s32 i;

    HuAudSStreamFadeOut(lbl_1_data_210, 1000);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_5C[i].seId != -1) {
            HuAudFXFadeOut(lbl_1_bss_5C[i].seId, 1000);
        }
    }
    HuPadRumbleAllStop();
    MgSeqModeNext();
    omOvlReturnEx(1, 1);
}

void fn_1_3F1C(s16 mode, s16 frameNo)
{
    MgScoreBoxDispSet(((M710_PLAYER *)lbl_1_bss_E0[0]->data)->scoreBox, 1);
    MgScoreBoxDispSet(((M710_PLAYER *)lbl_1_bss_E0[1]->data)->scoreBox, 1);
    MgScoreBoxDispSet(((M710_PLAYER *)lbl_1_bss_E0[2]->data)->scoreBox, 1);
    MgScoreBoxDispSet(((M710_PLAYER *)lbl_1_bss_E0[3]->data)->scoreBox, 1);
    MgScoreDispOn(((M710_PLAYER *)lbl_1_bss_E0[0]->data)->scoreP);
    MgScoreDispOn(((M710_PLAYER *)lbl_1_bss_E0[1]->data)->scoreP);
    MgScoreDispOn(((M710_PLAYER *)lbl_1_bss_E0[2]->data)->scoreP);
    MgScoreDispOn(((M710_PLAYER *)lbl_1_bss_E0[3]->data)->scoreP);
}
