#include "math.h"
#include "REL/m789Dll.h"
#include "game/wipe.h"

s32 fn_1_5540(HU3D_MODELID modelId);

M789_PARTICLE lbl_1_bss_27C[300];
M789_EFFECT lbl_1_bss_270;
s32 lbl_1_bss_26C;
OMOBJ *lbl_1_bss_268;
OMOBJ *lbl_1_bss_264;
s16 lbl_1_bss_262;
s16 lbl_1_bss_260;
s32 lbl_1_bss_25C;
OMOBJ *lbl_1_bss_258;
s32 lbl_1_bss_254;
OMOBJ *lbl_1_bss_234[8];
HuVecF lbl_1_bss_1D4[8];
HuVecF lbl_1_bss_198[5];
HuVecF lbl_1_bss_180[2];
OMOBJ *lbl_1_bss_17C;
M789_SE lbl_1_bss_7C[8];
s32 lbl_1_bss_5C[8];
s32 lbl_1_bss_58;
OMOBJMAN *lbl_1_bss_54;
s32 lbl_1_bss_50;
s32 lbl_1_bss_4C;
s16 lbl_1_bss_4A;
s16 lbl_1_bss_48;
M789_PLAYER *lbl_1_bss_28[8];
M789_PLAYER *lbl_1_bss_14[5];
M789_PLAYER *lbl_1_bss_C[2];
M789_PLAYER *lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

void fn_1_61C(s16 mode, s16 frame);
void fn_1_6BC(s16 mode, s16 frame);
void fn_1_8A8(s16 mode, s16 frame);
void fn_1_8E4(s16 mode, s16 frame);
void fn_1_16AC(s16 mode, s16 frame);
void fn_1_16E8(s16 mode, s16 frame);
void fn_1_20C4(s16 mode, s16 frame);
void fn_1_21EC(s16 mode, s16 frame);
void fn_1_221C(s16 mode, s16 frame);

s32 lbl_1_data_0 = -1;
s16 lbl_1_data_4[3][2] = { { 360, 600 }, { 240, 480 }, { 180, 360 } };
s16 lbl_1_data_10[3][2] = { { 180, 360 }, { 180, 360 }, { 180, 360 } };
HuVecF lbl_1_data_1C[2] = { { -80.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_34[6] = {
    { -400.0f, 60.0f, -630.0f },
    { -240.0f, 60.0f, -630.0f },
    { -80.0f, 60.0f, -630.0f },
    { 80.0f, 60.0f, -630.0f },
    { 240.0f, 60.0f, -630.0f },
    { 400.0f, 60.0f, -630.0f },
};
HuVecF lbl_1_data_7C[7] = {
    { -445.0f, 60.0f, -630.0f },
    { -315.0f, 60.0f, -630.0f },
    { -180.0f, 60.0f, -630.0f },
    { -40.0f, 60.0f, -630.0f },
    { 120.0f, 60.0f, -630.0f },
    { 260.0f, 60.0f, -630.0f },
    { 400.0f, 60.0f, -630.0f },
};
MGSEQ_PARAM lbl_1_data_D0 = { 0, 0, fn_1_61C, fn_1_6BC, fn_1_8A8, fn_1_8E4, fn_1_16AC, fn_1_16E8, fn_1_20C4, fn_1_21EC, fn_1_221C };

void fn_1_A0(HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float t, HuVecF *out)
{
    out->x = p3->x * (t * (t * t))
        + (p2->x * ((1.0f - t) * (3.0f * t * t)) + (p0->x * ((1.0f - t) * ((1.0f - t) * (1.0f - t))) + p1->x * ((1.0f - t) * (3.0f * t * (1.0f - t)))));
    out->y = p3->y * (t * (t * t))
        + (p2->y * ((1.0f - t) * (3.0f * t * t)) + (p0->y * ((1.0f - t) * ((1.0f - t) * (1.0f - t))) + p1->y * ((1.0f - t) * (3.0f * t * (1.0f - t)))));
    out->z = p3->z * (t * (t * t))
        + (p2->z * ((1.0f - t) * (3.0f * t * t)) + (p0->z * ((1.0f - t) * ((1.0f - t) * (1.0f - t))) + p1->z * ((1.0f - t) * (3.0f * t * (1.0f - t)))));
}

void fn_1_174(OMOBJ *obj)
{
    s32 i;
    s32 vol;
    s32 seNo;
    M789_PLAYER *player;
    HuVecF pos;
    s32 temp;
    float x;
    float z;

    for (i = 0; i < 8; i++) {
        s32 seTbl[8] = { 0x7D2, 0x7D3, 0x324, 0x7D4, 0x7D5, 0x323, 0x7D7, 0x7D8 };
        if (lbl_1_bss_7C[i].num > 3) {
            lbl_1_bss_7C[i].num = 3;
        }
        if (lbl_1_bss_7C[i].num > 0) {
            if (seTbl[i] != -1) {
                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_7C[i].seNo = seNo;
                HuAudFXPanning(seNo, 0.5 + (64.0f + 63.0f * (0.5f * (lbl_1_bss_7C[i].x[lbl_1_bss_7C[i].num - 1] / 350.0f))));
                vol = 0.5 + (104.0f + 23.0f * (1.0f + lbl_1_bss_7C[i].y[lbl_1_bss_7C[i].num - 1] / 550.0f));
                vol = vol < 0 ? 0 : (vol >= 127 ? 127 : vol);
                HuAudFXVolSet(seNo, vol);
            }
            lbl_1_bss_7C[i].num--;
        }
    }
    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_234[i]->data;
        Hu3DModelPosGet(player->mdl, &pos);
        x = pos.x;
        z = pos.z;
        temp = 0.5 + (104.0f + 23.0f * (1.0f + z / 350.0f));
        vol = temp < 0 ? 0 : (temp >= 127 ? 127 : temp);
        CharModelVoicePanSet(player->charNo, 0.5 + (64.0f + 63.0f * (0.5f * (x / 350.0f))));
        CharModelVoiceVolSet(player->charNo, vol);
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_54 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_54);
    lbl_1_bss_4 = (_CheckFlag(0x30005) == FALSE) ? TRUE : FALSE;
    fn_1_35A8();
    fn_1_52F4();
    fn_1_4828();
    fn_1_5738();
    lbl_1_bss_17C = omAddObjEx(lbl_1_bss_54, 104, 0, 0, -1, fn_1_174);
    MgSeqCreate(&lbl_1_data_D0);
    frandom(OSGetTime() & 0xFFFFFFFF);
}

void fn_1_5B0(M789_PLAYER **out)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        out[i] = lbl_1_bss_234[i]->data;
    }
}

void fn_1_61C(s16 mode, s16 frame)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_5C[i] = 0;
    }
    lbl_1_bss_58 = 8;
    lbl_1_bss_50 = 0;
    lbl_1_bss_4C = 0;
    lbl_1_bss_48 = 0;
    lbl_1_bss_4A = 0;
    fn_1_446C(lbl_1_bss_0);
    fn_1_6584();
    MgSeqModeNext();
}

void fn_1_6BC(s16 mode, s16 frame)
{
    M789_PLAYER *list[8];
    s32 i;

    if (frame == 0) {
        for (i = 0; i < 8; i++) {
        list[i] = lbl_1_bss_234[i]->data;
    }
        for (i = 0; i < 8; i++) {
            lbl_1_bss_28[list[i]->unk90] = list[i];
        }
        for (i = 0; i < 8; i++) {
            lbl_1_bss_28[i]->partner = lbl_1_bss_28[(i + 1) % 8];
            lbl_1_bss_28[i]->other = lbl_1_bss_28[(i + 7) % 8];
        }
        MgSeqModeChangeOff();
    }
    else if (frame == 140) {
        fn_1_46CC(1, 3, 60);
    }
    else if (frame == 280) {
        MgSeqModeChangeOn();
        MgSeqModeNext();
    }
}

void fn_1_8A8(s16 mode, s16 frame)
{
    if (frame == 0) {
        lbl_1_data_0 = HuAudBGMPlay(0x38);
    }
}

void fn_1_8E4(s16 mode, s16 frame)
{
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    HuVecF targetPos;
    HuVecF partnerPos;
    HuVecF holderPos;
    s32 i;
    s32 j;
    M789_PLAYER *player;
    M789_PROP *prop = lbl_1_bss_268->data;

    switch (lbl_1_bss_50) {
        case 0:
            switch (lbl_1_bss_4C) {
                case 0:
                    lbl_1_bss_8 = lbl_1_bss_28[frandmod(8)];
                    Hu3DModelShadowSet(prop->mdl[0]);
                    M789_SE_ADD(2, prop->pos.x, prop->pos.z);
                    break;
                case 1:
                    lbl_1_bss_8 = lbl_1_bss_14[frandmod(5)];
                    shadowPos.x = 0.0f;
                    shadowPos.y = 15000.0f;
                    shadowPos.z = 0.0f;
                    shadowUp.x = 0.0f;
                    shadowUp.y = 1.0f;
                    shadowUp.z = 0.0f;
                    shadowTarget.x = 0.0f;
                    shadowTarget.y = 0.0f;
                    shadowTarget.z = 5.0f;
                    Hu3DShadowCreate(2.631579f, 8000.0f, 18000.0f);
                    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
                    Hu3DShadowTPLvlSet(0.4f);
                    break;
                case 2:
                    lbl_1_bss_8 = lbl_1_bss_C[frandmod(2)];
                    break;
            }
            fn_1_5F0C(prop, 0);
            prop->pos = lbl_1_data_A50;
            fn_1_5CD4(prop, &lbl_1_bss_8->pos);
            fn_1_2AE4(lbl_1_bss_8, 1);
            fn_1_4370(lbl_1_bss_8, &targetPos);
            fn_1_60AC(prop, &lbl_1_data_A50, &targetPos, 40);
            lbl_1_bss_4A = 0;
            lbl_1_bss_48 = 120;
            lbl_1_bss_50++;
            break;
        case 1:
            if (lbl_1_bss_8->unkF4) {
                prop->unkA0 = 0;
                prop->unkA2 = lbl_1_data_4[lbl_1_bss_4C][0] + frandmod(lbl_1_data_4[lbl_1_bss_4C][1] - lbl_1_data_4[lbl_1_bss_4C][0]);
                prop->unkA4 = lbl_1_data_10[lbl_1_bss_4C][0] + frandmod(lbl_1_data_10[lbl_1_bss_4C][1] - lbl_1_data_10[lbl_1_bss_4C][0]) + prop->unkA2;
                fn_1_4118(lbl_1_bss_8, prop);
                lbl_1_bss_50++;
            }
            break;
        case 2:
            if (lbl_1_bss_8->holdF && lbl_1_bss_8->mode == 3 && lbl_1_bss_8->partner->mode != 4) {
                fn_1_3F20(lbl_1_bss_8->partner);
            }
            if (!lbl_1_bss_8->unkF4 && lbl_1_bss_8->holdF) {
                fn_1_4220(lbl_1_bss_8);
                fn_1_4370(lbl_1_bss_8->partner, &partnerPos);
                fn_1_4370(lbl_1_bss_8, &holderPos);
                fn_1_60AC(prop, &holderPos, &partnerPos, 40);
                fn_1_5CD4(prop, &partnerPos);
                fn_1_40C8(lbl_1_bss_8->partner);
            }
            if (lbl_1_bss_8->partner->unkF4) {
                lbl_1_bss_8 = lbl_1_bss_8->partner;
                fn_1_4118(lbl_1_bss_8, prop);
            }
            if (prop->unkA0 < prop->unkA2) {
                fn_1_5F0C(prop, 0);
            }
            else if (prop->unkA0 < prop->unkA4) {
                fn_1_5F0C(prop, 1);
            }
            else if (lbl_1_bss_8->holdF) {
                fn_1_5F0C(prop, 2);
                lbl_1_bss_50++;
                lbl_1_bss_4A = 0;
                lbl_1_bss_48 = 120;
            }
            prop->unkA0++;
            break;
        case 3:
            if (lbl_1_bss_4A == 0) {
                if (lbl_1_bss_4C == 0) {
                    fn_1_2AE4(lbl_1_bss_8, 7);
                    fn_1_2AE4(lbl_1_bss_8->partner, 7);
                    fn_1_2AE4(lbl_1_bss_8->other, 7);
                    lbl_1_bss_58 -= 3;
                }
                else if (lbl_1_bss_4C == 1) {
                    fn_1_2AE4(lbl_1_bss_8, 7);
                    fn_1_2AE4(lbl_1_bss_8->partner, 7);
                    fn_1_2AE4(lbl_1_bss_8->other, 7);
                    lbl_1_bss_58 -= 3;
                    if (lbl_1_bss_4 && lbl_1_bss_8->partner->partner->grpNo == lbl_1_bss_8->other->other->grpNo) {
                        MgSeqModeNext();
                    }
                }
                else {
                    fn_1_2AE4(lbl_1_bss_8, 7);
                    lbl_1_bss_58 -= 1;
                    MgSeqModeNext();
                }
                fn_1_4220(lbl_1_bss_8);
                lbl_1_bss_4A++;
            }
            else if (lbl_1_bss_4A >= lbl_1_bss_48) {
                if (lbl_1_bss_4C == 0) {
                    switch (lbl_1_bss_8->unk90) {
                        case 0:
                            lbl_1_bss_14[0] = lbl_1_bss_28[2];
                            lbl_1_bss_14[1] = lbl_1_bss_28[3];
                            lbl_1_bss_14[2] = lbl_1_bss_28[4];
                            lbl_1_bss_14[3] = lbl_1_bss_28[5];
                            lbl_1_bss_14[4] = lbl_1_bss_28[6];
                            break;
                        case 1:
                            lbl_1_bss_14[0] = lbl_1_bss_28[7];
                            lbl_1_bss_14[1] = lbl_1_bss_28[3];
                            lbl_1_bss_14[2] = lbl_1_bss_28[4];
                            lbl_1_bss_14[3] = lbl_1_bss_28[5];
                            lbl_1_bss_14[4] = lbl_1_bss_28[6];
                            break;
                        case 2:
                            lbl_1_bss_14[0] = lbl_1_bss_28[0];
                            lbl_1_bss_14[1] = lbl_1_bss_28[4];
                            lbl_1_bss_14[2] = lbl_1_bss_28[5];
                            lbl_1_bss_14[3] = lbl_1_bss_28[6];
                            lbl_1_bss_14[4] = lbl_1_bss_28[7];
                            break;
                        case 3:
                            lbl_1_bss_14[0] = lbl_1_bss_28[0];
                            lbl_1_bss_14[1] = lbl_1_bss_28[1];
                            lbl_1_bss_14[2] = lbl_1_bss_28[5];
                            lbl_1_bss_14[3] = lbl_1_bss_28[6];
                            lbl_1_bss_14[4] = lbl_1_bss_28[7];
                            break;
                        case 4:
                            lbl_1_bss_14[0] = lbl_1_bss_28[0];
                            lbl_1_bss_14[1] = lbl_1_bss_28[1];
                            lbl_1_bss_14[2] = lbl_1_bss_28[2];
                            lbl_1_bss_14[3] = lbl_1_bss_28[6];
                            lbl_1_bss_14[4] = lbl_1_bss_28[7];
                            break;
                        case 5:
                            lbl_1_bss_14[0] = lbl_1_bss_28[0];
                            lbl_1_bss_14[1] = lbl_1_bss_28[1];
                            lbl_1_bss_14[2] = lbl_1_bss_28[2];
                            lbl_1_bss_14[3] = lbl_1_bss_28[3];
                            lbl_1_bss_14[4] = lbl_1_bss_28[7];
                            break;
                        case 6:
                            lbl_1_bss_14[0] = lbl_1_bss_28[0];
                            lbl_1_bss_14[1] = lbl_1_bss_28[1];
                            lbl_1_bss_14[2] = lbl_1_bss_28[2];
                            lbl_1_bss_14[3] = lbl_1_bss_28[3];
                            lbl_1_bss_14[4] = lbl_1_bss_28[4];
                            break;
                        case 7:
                            lbl_1_bss_14[0] = lbl_1_bss_28[1];
                            lbl_1_bss_14[1] = lbl_1_bss_28[2];
                            lbl_1_bss_14[2] = lbl_1_bss_28[3];
                            lbl_1_bss_14[3] = lbl_1_bss_28[4];
                            lbl_1_bss_14[4] = lbl_1_bss_28[5];
                            break;
                    }
                    for (i = 0; i < 5; i++) {
                        lbl_1_bss_14[i]->unk90 = i;
                        fn_1_3A30(lbl_1_bss_14[i], &lbl_1_bss_198[i]);
                        fn_1_2AE4(lbl_1_bss_14[i], 8);
                    }
                    for (i = 0; i < 5; i++) {
                        lbl_1_bss_14[i]->partner = lbl_1_bss_14[(u32)(i + 1) % 5];
                        lbl_1_bss_14[i]->other = lbl_1_bss_14[(u32)(i + 4) % 5];
                    }
                    lbl_1_bss_4C++;
                    fn_1_46CC(2, 3, 120);
                }
                else if (lbl_1_bss_4C == 1) {
                    switch (lbl_1_bss_8->unk90) {
                        case 0:
                            lbl_1_bss_C[0] = lbl_1_bss_14[3];
                            lbl_1_bss_C[1] = lbl_1_bss_14[2];
                            break;
                        case 1:
                            lbl_1_bss_C[0] = lbl_1_bss_14[4];
                            lbl_1_bss_C[1] = lbl_1_bss_14[3];
                            break;
                        case 2:
                            lbl_1_bss_C[0] = lbl_1_bss_14[4];
                            lbl_1_bss_C[1] = lbl_1_bss_14[0];
                            break;
                        case 3:
                            lbl_1_bss_C[0] = lbl_1_bss_14[0];
                            lbl_1_bss_C[1] = lbl_1_bss_14[1];
                            break;
                        case 4:
                            lbl_1_bss_C[0] = lbl_1_bss_14[2];
                            lbl_1_bss_C[1] = lbl_1_bss_14[1];
                            break;
                    }
                    for (i = 0; i < 2; i++) {
                        lbl_1_bss_C[i]->unk90 = i;
                        fn_1_3A30(lbl_1_bss_C[i], &lbl_1_bss_180[i]);
                        fn_1_2AE4(lbl_1_bss_C[i], 8);
                    }
                    for (i = 0; i < 2; i++) {
                        lbl_1_bss_C[i]->partner = lbl_1_bss_C[(u32)(i + 1) % 2];
                        lbl_1_bss_C[i]->other = lbl_1_bss_C[(u32)(i + 1) % 2];
                    }
                    lbl_1_bss_4C++;
                    fn_1_46CC(3, 3, 120);
                }
                lbl_1_bss_4A = 0;
                lbl_1_bss_48 = 120;
                lbl_1_bss_50++;
            }
            else {
                lbl_1_bss_4A++;
            }
            break;
        case 4:
            switch (lbl_1_bss_4C) {
                case 1:
                    if (fn_1_3CDC(lbl_1_bss_14[0]) && fn_1_3CDC(lbl_1_bss_14[1]) && fn_1_3CDC(lbl_1_bss_14[2]) && fn_1_3CDC(lbl_1_bss_14[3])
                        && fn_1_3CDC(lbl_1_bss_14[4]) && lbl_1_bss_4A >= lbl_1_bss_48) {
                        lbl_1_bss_50 = 0;
                        for (j = 0; j < 5; j++) {
                            player = lbl_1_bss_14[j];
                            player->holdF = 0;
                            player->prop = NULL;
                            player->unkF4 = 0;
                            player->time = player->maxTime = 0;
                            fn_1_5708(player->mdl, player->light);
                            player->light = fn_1_5540(player->mdl);
                        }
                    }
                    else {
                        lbl_1_bss_4A++;
                    }
                    break;
                case 2:
                    if (fn_1_3CDC(lbl_1_bss_C[0]) && fn_1_3CDC(lbl_1_bss_C[1]) && lbl_1_bss_4A >= lbl_1_bss_48) {
                        lbl_1_bss_50 = 0;
                        for (i = 0; i < 2; i++) {
                            player = lbl_1_bss_C[i];
                            player->holdF = 0;
                            player->prop = NULL;
                            player->unkF4 = 0;
                            player->time = player->maxTime = 0;
                            player->light = fn_1_5540(player->mdl);
                        }
                    }
                    else {
                        lbl_1_bss_4A++;
                    }
                    break;
            }
            break;
    }
}

void fn_1_16AC(s16 mode, s16 frame)
{
    if (frame == 0) {
        HuAudSStreamFadeOut(lbl_1_data_0, 1000);
    }
}

static const HuVecF lbl_1_rodata_78 = { 0.0f, 0.0f, 0.0f };

void fn_1_16E8(s16 mode, s16 frame)
{
    M789_PLAYER *list[8];
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    s32 i;
    s32 j;
    s32 k;
    s32 grpNo;
    s32 num;
    M789_PLAYER *player;

    for (i = 0; i < 8; i++) {
        list[i] = lbl_1_bss_234[i]->data;
    }
    if (frame == 0) {
        WipeCreate(2, 0, 60);
    }
    else if (frame == 60) {
        fn_1_446C(3);
        switch (lbl_1_bss_58) {
            case 2:
                for (i = 0; i < 8; i++) {
                    if (list[i]->unkDC == 0) {
                        player = list[i];
                        grpNo = player->grpNo;
                        if (player->no < player->partnerNo) {
                            player->pos = lbl_1_data_1C[0];
                            list[player->partnerNo]->pos = lbl_1_data_1C[1];
                        }
                        else {
                            list[player->partnerNo]->pos = lbl_1_data_1C[0];
                            player->pos = lbl_1_data_1C[1];
                        }
                        break;
                    }
                }
                for (k = 0, num = 0; k < 4; k++) {
                    if (k == grpNo) {
                        continue;
                    }
                    for (j = 0; j < 8; j++) {
                        if (k == list[j]->grpNo) {
                            player = list[j];
                            if (player->no < player->partnerNo) {
                                player->pos = lbl_1_data_34[num++];
                                list[player->partnerNo]->pos = lbl_1_data_34[num++];
                            }
                            else {
                                list[player->partnerNo]->pos = lbl_1_data_34[num++];
                                player->pos = lbl_1_data_34[num++];
                            }
                            break;
                        }
                    }
                }
                break;
            case 1:
                if (lbl_1_bss_4) {
                    for (i = 0; i < 8; i++) {
                        if (list[i]->unkDC == 0) {
                            list[list[i]->partnerNo]->unkDC = 0;
                            break;
                        }
                    }
                    for (i = 0; i < 8; i++) {
                        if (list[i]->unkDC == 0) {
                            player = list[i];
                            grpNo = player->grpNo;
                            if (player->no < player->partnerNo) {
                                player->pos = lbl_1_data_1C[0];
                                list[player->partnerNo]->pos = lbl_1_data_1C[1];
                            }
                            else {
                                list[player->partnerNo]->pos = lbl_1_data_1C[0];
                                player->pos = lbl_1_data_1C[1];
                            }
                            break;
                        }
                    }
                    for (k = 0, num = 0; k < 4; k++) {
                        if (k == grpNo) {
                            continue;
                        }
                        for (j = 0; j < 8; j++) {
                            if (k == list[j]->grpNo) {
                                player = list[j];
                                if (player->no < player->partnerNo) {
                                    player->pos = lbl_1_data_34[num++];
                                    list[player->partnerNo]->pos = lbl_1_data_34[num++];
                                }
                                else {
                                    list[player->partnerNo]->pos = lbl_1_data_34[num++];
                                    player->pos = lbl_1_data_34[num++];
                                }
                                break;
                            }
                        }
                    }
                }
                else {
                    for (i = 0, num = 0; i < 8; i++) {
                        if (list[i]->unkDC) {
                            list[i]->pos = lbl_1_data_7C[num++];
                        }
                        else {
                            list[i]->pos = lbl_1_rodata_78;
                        }
                    }
                }
                break;
        }
        for (i = 0; i < 8; i++) {
            CharModelKill(list[i]->charNo);
            if (list[i]->unkDC) {
                list[i]->mdl = CharModelCreate(list[i]->charNo, 8);
            }
            else {
                list[i]->mdl = CharModelCreate(list[i]->charNo, 2);
            }
            list[i]->mot[0] = CharMotionCreate(list[i]->charNo, lbl_1_data_2E4[list[i]->charNo][0]);
            list[i]->mot[13] = CharMotionCreate(list[i]->charNo, lbl_1_data_2E4[list[i]->charNo][13]);
            list[i]->mot[14] = CharMotionCreate(list[i]->charNo, lbl_1_data_2E4[list[i]->charNo][14]);
            CharMotionDataClose(list[i]->charNo);
            fn_1_2AE4(list[i], 0);
            CharMotionSet(list[i]->charNo, list[i]->mot[0]);
            list[i]->curMot = list[i]->mot[0];
            Hu3DModelAttrSet(list[i]->mdl, HU3D_MOTATTR_LOOP);
            Hu3DModelShadowSet(list[i]->mdl);
            Hu3DModelLightBitReset(list[i]->mdl, lbl_1_bss_260);
            Hu3DModelPosSetV(list[i]->mdl, &list[i]->pos);
        }
        shadowPos.x = 0.0f;
        shadowPos.y = 12000.0f;
        shadowPos.z = 0.0f;
        shadowUp.x = 0.0f;
        shadowUp.y = 1.0f;
        shadowUp.z = 0.0f;
        shadowTarget.x = 0.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = -400.0f;
        Hu3DShadowCreate(5.0f, 8000.0f, 13000.0f);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        for (i = 0; i < 8; i++) {
            list[i]->rot.x = list[i]->rot.y = list[i]->rot.z = 0.0f;
            Hu3DModelRotSetV(list[i]->mdl, &list[i]->rot);
            Hu3DModelAttrReset(list[i]->mdl, HU3D_ATTR_DISPOFF);
            CharMotionSet(list[i]->charNo, list[i]->mot[0]);
            fn_1_5708(list[i]->mdl, list[i]->light);
            list[i]->light = fn_1_5540(list[i]->mdl);
        }
        {
            s16 winner[4] = { -1, -1, -1, -1 };

            for (j = 0, num = 0; j < 8; j++) {
                if (list[j]->unkDC == 0) {
                    winner[num++] = list[j]->charNo;
                    k = list[j]->no;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(k) & 3].mgCoinBonus = 10;
                    }
                }
            }
            MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
            {
                HuVecF effPos = { 0.0f, 600.0f, 0.0f };
                fn_1_6708(&effPos, 200);
            }
        }
    }
    else if (frame == 120) {
        WipeCreate(1, 5, 60);
    }
    else if (frame == 180) {
        fn_1_46CC(4, 3, 60);
    }
    else if (frame == 240) {
        MgSeqModeNext();
    }
}

void fn_1_20C4(s16 mode, s16 frame)
{
    M789_PLAYER *list[8];
    s32 i;

    for (i = 0; i < 8; i++) {
        list[i] = lbl_1_bss_234[i]->data;
    }
    if (frame == 0) {
        for (i = 0; i < 8; i++) {
            if (list[i]->unkDC) {
                CharMotionShiftSet(list[i]->charNo, list[i]->mot[14], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            else {
                CharMotionShiftSet(list[i]->charNo, list[i]->mot[13], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
        }
    }
    fn_1_64A8();
}

void fn_1_21EC(s16 mode, s16 frame)
{
    if (frame >= 60) {
        MgSeqModeNext();
    }
    fn_1_64A8();
}

void fn_1_221C(s16 mode, s16 frame)
{
    MgSeqModeNext();
    fn_1_66CC();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, TRUE);
}

char *lbl_1_data_148[12] = { "MA", "LU", "PE", "YO", "WR", "DA", "WL", "KN", "TE", "KP", "CA", "KA" };
char *lbl_1_data_2A4[16] = {
    "M789_MOT_STAND",
    "M789_MOT_WALK",
    "M789_MOT_RUN",
    "M789_MOT_SURPRISE",
    "M789_MOT_EXPLODE",
    "M789_MOT_OPEN_WAIT",
    "M789_MOT_OPEN_RAISE_HAND",
    "M789_MOT_OPEN_JUMP",
    "M789_MOT_BOM_CATCH",
    "M789_MOT_BOM_STAND",
    "M789_MOT_BOM_WALK",
    "M789_MOT_BOM_THROW",
    "M789_MOT_GUARD",
    "M789_MOT_WIN",
    "M789_MOT_LOSE",
    "M789_MOT_MAX",
};
s32 lbl_1_data_2E4[15][15] = {
    { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00001), MP7_DATANUM(0xB00002), MP7_DATANUM(0xB00019), MP7_DATANUM(0xB0001B), MP7_DATANUM(0xAA00B7), MP7_DATANUM(0xAA00B8), MP7_DATANUM(0xAA00B9), MP7_DATANUM(0xB00025), MP7_DATANUM(0xAA00B2), MP7_DATANUM(0xAA00B3), MP7_DATANUM(0xAA00B4), MP7_DATANUM(0xAA005C), MP7_DATANUM(0xB00006), MP7_DATANUM(0xAA0031) },
    { MP7_DATANUM(0x4F0000), MP7_DATANUM(0x4F0001), MP7_DATANUM(0x4F0002), MP7_DATANUM(0x4F0019), MP7_DATANUM(0x4F001B), MP7_DATANUM(0x4900B7), MP7_DATANUM(0x4900B8), MP7_DATANUM(0x4900B9), MP7_DATANUM(0x4F0025), MP7_DATANUM(0x4900B2), MP7_DATANUM(0x4900B3), MP7_DATANUM(0x4900B4), MP7_DATANUM(0x49005C), MP7_DATANUM(0x4F0006), MP7_DATANUM(0x490031) },
    { MP7_DATANUM(0xE10000), MP7_DATANUM(0xE10001), MP7_DATANUM(0xE10002), MP7_DATANUM(0xE10019), MP7_DATANUM(0xE1001B), MP7_DATANUM(0xDB00B7), MP7_DATANUM(0xDB00B8), MP7_DATANUM(0xDB00B9), MP7_DATANUM(0xE10025), MP7_DATANUM(0xDB00B2), MP7_DATANUM(0xDB00B3), MP7_DATANUM(0xDB00B4), MP7_DATANUM(0xDB005C), MP7_DATANUM(0xE10006), MP7_DATANUM(0xDB0031) },
    { MP7_DATANUM(0x10D0000), MP7_DATANUM(0x10D0001), MP7_DATANUM(0x10D0002), MP7_DATANUM(0x10D0019), MP7_DATANUM(0x10D001B), MP7_DATANUM(0x10700B7), MP7_DATANUM(0x10700B8), MP7_DATANUM(0x10700B9), MP7_DATANUM(0x10D0025), MP7_DATANUM(0x10700B2), MP7_DATANUM(0x10700B3), MP7_DATANUM(0x10700B4), MP7_DATANUM(0x107005C), MP7_DATANUM(0x10D0006), MP7_DATANUM(0x1070031) },
    { MP7_DATANUM(0x1050000), MP7_DATANUM(0x1050001), MP7_DATANUM(0x1050002), MP7_DATANUM(0x1050019), MP7_DATANUM(0x105001B), MP7_DATANUM(0xFF00B7), MP7_DATANUM(0xFF00B8), MP7_DATANUM(0xFF00B9), MP7_DATANUM(0x1050025), MP7_DATANUM(0xFF00B2), MP7_DATANUM(0xFF00B3), MP7_DATANUM(0xFF00B4), MP7_DATANUM(0xFF005C), MP7_DATANUM(0x1050006), MP7_DATANUM(0xFF0031) },
    { MP7_DATANUM(0x240000), MP7_DATANUM(0x240001), MP7_DATANUM(0x240002), MP7_DATANUM(0x240019), MP7_DATANUM(0x24001B), MP7_DATANUM(0x1E00B7), MP7_DATANUM(0x1E00B8), MP7_DATANUM(0x1E00B9), MP7_DATANUM(0x240025), MP7_DATANUM(0x1E00B2), MP7_DATANUM(0x1E00B3), MP7_DATANUM(0x1E00B4), MP7_DATANUM(0x1E005C), MP7_DATANUM(0x240006), MP7_DATANUM(0x1E0031) },
    { MP7_DATANUM(0xFE0000), MP7_DATANUM(0xFE0001), MP7_DATANUM(0xFE0002), MP7_DATANUM(0xFE0019), MP7_DATANUM(0xFE001B), MP7_DATANUM(0xF800B7), MP7_DATANUM(0xF800B8), MP7_DATANUM(0xF800B9), MP7_DATANUM(0xFE0025), MP7_DATANUM(0xF800B2), MP7_DATANUM(0xF800B3), MP7_DATANUM(0xF800B4), MP7_DATANUM(0xF8005C), MP7_DATANUM(0xFE0006), MP7_DATANUM(0xF80031) },
    { MP7_DATANUM(0x480000), MP7_DATANUM(0x480001), MP7_DATANUM(0x480002), MP7_DATANUM(0x480019), MP7_DATANUM(0x48001B), MP7_DATANUM(0x4200B7), MP7_DATANUM(0x4200B8), MP7_DATANUM(0x4200B9), MP7_DATANUM(0x480025), MP7_DATANUM(0x4200B2), MP7_DATANUM(0x4200B3), MP7_DATANUM(0x4200B4), MP7_DATANUM(0x42005C), MP7_DATANUM(0x480006), MP7_DATANUM(0x420031) },
    { MP7_DATANUM(0xEE0000), MP7_DATANUM(0xEE0001), MP7_DATANUM(0xEE0002), MP7_DATANUM(0xEE0019), MP7_DATANUM(0xEE001B), MP7_DATANUM(0xE800B7), MP7_DATANUM(0xE800B8), MP7_DATANUM(0xE800B9), MP7_DATANUM(0xEE0025), MP7_DATANUM(0xE800B2), MP7_DATANUM(0xE800B3), MP7_DATANUM(0xE800B4), MP7_DATANUM(0xE8005C), MP7_DATANUM(0xEE0006), MP7_DATANUM(0xE80031) },
    { MP7_DATANUM(0x410000), MP7_DATANUM(0x410001), MP7_DATANUM(0x410002), MP7_DATANUM(0x410019), MP7_DATANUM(0x41001B), MP7_DATANUM(0x3B00B7), MP7_DATANUM(0x3B00B8), MP7_DATANUM(0x3B00B9), MP7_DATANUM(0x410025), MP7_DATANUM(0x3B00B2), MP7_DATANUM(0x3B00B3), MP7_DATANUM(0x3B00B4), MP7_DATANUM(0x3B005C), MP7_DATANUM(0x410006), MP7_DATANUM(0x3B0031) },
    { MP7_DATANUM(0x1D0000), MP7_DATANUM(0x1D0001), MP7_DATANUM(0x1D0002), MP7_DATANUM(0x1D0019), MP7_DATANUM(0x1D001B), MP7_DATANUM(0x1700B7), MP7_DATANUM(0x1700B8), MP7_DATANUM(0x1700B9), MP7_DATANUM(0x1D0025), MP7_DATANUM(0x1700B2), MP7_DATANUM(0x1700B3), MP7_DATANUM(0x1700B4), MP7_DATANUM(0x17005C), MP7_DATANUM(0x1D0006), MP7_DATANUM(0x170031) },
    { MP7_DATANUM(0x3A0000), MP7_DATANUM(0x3A0001), MP7_DATANUM(0x3A0002), MP7_DATANUM(0x3A0019), MP7_DATANUM(0x3A001B), MP7_DATANUM(0x3400B7), MP7_DATANUM(0x3400B8), MP7_DATANUM(0x3400B9), MP7_DATANUM(0x3A0025), MP7_DATANUM(0x3400B2), MP7_DATANUM(0x3400B3), MP7_DATANUM(0x3400B4), MP7_DATANUM(0x34005C), MP7_DATANUM(0x3A0006), MP7_DATANUM(0x340031) },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 },
};
char *lbl_1_data_7A4[12] = {
    "M789PLAYER_STATE_STAND",
    "M789PLAYER_STATE_FIRSTCATCH",
    "M789PLAYER_STATE_HAVING",
    "M789PLAYER_STATE_THROWING",
    "M789PLAYER_STATE_READY_TO_CATCH",
    "M789PLAYER_STATE_CATCHING",
    "M789PLAYER_STATE_SURPRISE",
    "M789PLAYER_STATE_EXPLODE",
    "M789PLAYER_STATE_MOVE",
    "M789PLAYER_STATE_ROTATE",
    "M789PLAYER_STATE_GUARD",
    "M789PLAYER_STATE_MAX",
};
HuVecF lbl_1_data_7D4 = { 0.0f, 0.0f, 0.0f };
