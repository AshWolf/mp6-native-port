#define M707DLL_MAIN
#include "REL/m707Dll.h"

OMOBJ *lbl_1_bss_200[4];
OMOBJ *lbl_1_bss_1E0[8];
OMOBJ *lbl_1_bss_1D8[2];
OMOBJ *lbl_1_bss_1D0[2];
s16 lbl_1_bss_1CC;
HuVecF lbl_1_bss_1C0;
OMOBJ *lbl_1_bss_1B8;
s32 lbl_1_bss_1B4;
s32 lbl_1_bss_1B0;
HUSPR_GROUPID lbl_1_bss_1A8[4];
MGSCORE *lbl_1_bss_198[4];
s32 lbl_1_bss_178[8];
s32 lbl_1_bss_174;
OMOBJMAN *lbl_1_bss_170;
OMOBJ *lbl_1_bss_16C;
M707_SE lbl_1_bss_C[11];
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

float lbl_1_data_0[4][2] = { { 47.0f, 60.0f }, { 530.0f, 60.0f }, { 47.0f, 262.0f }, { 530.0f, 262.0f } };
s32 lbl_1_data_20 = -1;
MGSEQ_PARAM lbl_1_data_24 = { 30, 0, fn_1_3C8, fn_1_5F0, fn_1_660, fn_1_74C, fn_1_750, fn_1_79C, fn_1_C10, fn_1_FAC, fn_1_FDC };

void fn_1_A0(OMOBJ *obj)
{
    s32 i;
    s32 vol;
    s32 seNo;
    s32 temp;
    s32 temp2;

    for (i = 0; i < 11; i++) {
        s32 seTbl[11] = { 0x514, 0x515, 0x516, 0x517, 0x518, 0x519, 0x51A, 0x51B, 0x51C, 0x51D, 0x51E };
        if (lbl_1_bss_C[i].num > 3) {
            lbl_1_bss_C[i].num = 3;
        }
        if (lbl_1_bss_C[i].num > 0) {
            if (seTbl[i] != -1) {
                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_C[i].seNo = seNo;
                HuAudFXPanning(seNo, 0.5 + (64.0f + 63.0f * (0.25f * (lbl_1_bss_C[i].x[lbl_1_bss_C[i].num - 1] / 440.0f))));
                vol = 107;
                vol = vol < 0 ? 0 : (vol >= 127 ? 127 : vol);
                HuAudFXVolSet(seNo, vol);
            }
            lbl_1_bss_C[i].num--;
        }
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_170 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_170);
    fn_1_4EB4();
    fn_1_2344();
    fn_1_3ACC();
    fn_1_114C();
    fn_1_5E70();
    lbl_1_bss_16C = omAddObjEx(lbl_1_bss_170, 105, 0, 0, -1, fn_1_A0);
    MgSeqCreate(&lbl_1_data_24);
    MgSeqModeHookAdd(4, fn_1_6A0);
    frandom(OSGetTime() & 0xFFFFFFFF);
}

void fn_1_380(void **out)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        out[i] = lbl_1_bss_1E0[i]->data;
    }
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_178[i] = 0;
    }
    lbl_1_bss_174 = 0;
    fn_1_1014(0);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1A8[i] = MgScoreBoxCreate(60, 48);
        MgScoreBoxPosSet(lbl_1_bss_1A8[i], lbl_1_data_0[i][0], lbl_1_data_0[i][1]);
        MgScoreBoxCharColorSet(lbl_1_bss_1A8[i], i);
        MgScoreBoxTPLvlSet(lbl_1_bss_1A8[i], 1.0f);
        MgScoreBoxDispSet(lbl_1_bss_1A8[i], FALSE);
        lbl_1_bss_198[i] = MgScoreCreate(DATA_MAKE_NUM(0xBA, 0x1A), -1, TRUE);
        MgScoreDigitNumSet(lbl_1_bss_198[i], 2);
        MgScorePosSet(lbl_1_bss_198[i], lbl_1_data_0[i][0] - 10.0f, lbl_1_data_0[i][1]);
        MgScoreColorSet(lbl_1_bss_198[i], 255, 216, 21);
        MgScoreValueIntSet(lbl_1_bss_198[i], 0);
        MgScoreDispOff(lbl_1_bss_198[i]);
    }
    MgSeqModeNext();
}

void fn_1_5F0(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_2588(0, 1);
    }
    if (frameNo == 150) {
        fn_1_186C();
    }
    else if (frameNo > 150 && fn_1_18AC()) {
        MgSeqModeNext();
    }
}

void fn_1_660(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_data_20 = HuAudBGMPlay(0x35);
    }
}

void fn_1_6A0(s16 mode, s16 frameNo)
{
    MgScoreBoxDispSet(lbl_1_bss_1A8[0], TRUE);
    MgScoreBoxDispSet(lbl_1_bss_1A8[1], TRUE);
    MgScoreBoxDispSet(lbl_1_bss_1A8[2], TRUE);
    MgScoreBoxDispSet(lbl_1_bss_1A8[3], TRUE);
    MgScoreDispOn(lbl_1_bss_198[0]);
    MgScoreDispOn(lbl_1_bss_198[1]);
    MgScoreDispOn(lbl_1_bss_198[2]);
    MgScoreDispOn(lbl_1_bss_198[3]);
}

void fn_1_74C(s16 mode, s16 frameNo) { }

void fn_1_750(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_2588(0, 3);
        HuAudSStreamFadeOut(lbl_1_data_20, 1000);
    }
}

void fn_1_79C(s16 mode, s16 frameNo)
{
    M707_PLAYER *player[8];
    s32 i;
    s32 max;
    s32 j;
    s32 num;
    s32 cnt;
    s32 side;
    s32 playerNo;

    for (i = 0; i < 8; i++) {
        player[i] = lbl_1_bss_1E0[i]->data;
    }
    if (frameNo == 0) {
        max = -1;
        for (j = 0; j < 8; j++) {
            if (max < player[j]->score) {
                max = player[j]->score;
            }
        }
        for (j = 0; j < 8; j++) {
            if (max != -1 && max == player[j]->score && lbl_1_bss_178[player[j]->playerNo] == 0) {
                lbl_1_bss_178[player[j]->playerNo] = 1;
                lbl_1_bss_178[player[j]->partnerNo] = 1;
                lbl_1_bss_174 += 2;
            }
        }
        if (lbl_1_bss_174 == 8 || lbl_1_bss_174 == 0) {
            MgSeqWinSet(-1, -1, -1, -1);
            for (j = 0; j < 8; j++) {
                lbl_1_bss_178[j] = 0;
            }
        }
        else {
            s16 winTbl[6] = { -1, -1, -1, -1, -1, -1 };
            s16 charTbl[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
            cnt = 0;
            for (j = 0; j < 8; j++) {
                if (lbl_1_bss_178[player[j]->playerNo]) {
                    if (player[j]->playerNo < player[j]->partnerNo) {
                        side = 0;
                    }
                    else {
                        side = 1;
                    }
                    charTbl[GwPlayerConf[player[j]->playerNo].grpNo * 2 + side] = player[j]->charNo;
                    cnt++;
                    playerNo = player[j]->playerNo;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                    }
                }
            }
            j = 0;
            num = 0;
            for (; j < 8; j++) {
                if (charTbl[j] != -1) {
                    winTbl[num++] = charTbl[j];
                }
            }
            switch (lbl_1_bss_174) {
                case 2:
                    MgSeq8PWinSet(winTbl[0], winTbl[1], -1, -1, -1, -1, -1, -1);
                    break;
                case 4:
                    MgSeq8PWinSet(winTbl[0], winTbl[1], winTbl[2], winTbl[3], -1, -1, -1, -1);
                    break;
                case 6:
                    MgSeq8PWinSet(winTbl[0], winTbl[1], winTbl[2], winTbl[3], winTbl[4], winTbl[5], -1, -1);
                    break;
            }
        }
    }
    else if (frameNo == 60) {
        MgSeqModeNext();
    }
}

void fn_1_C10(s16 mode, s16 frameNo)
{
    M707_PLAYER *player[8];
    s32 i;
    s32 j;
    s32 k;
    M707_GRP_WORK *grp;
    M707_BALL *work;

    for (i = 0; i < 8; i++) {
        player[i] = lbl_1_bss_1E0[i]->data;
    }
    if (frameNo == 0) {
        fn_1_2BB4((u32 *)lbl_1_bss_178);
        M707_SE_ADD(9, 0.0f, 0.0f);
        for (j = 0; j < 8; j++) {
            if (lbl_1_bss_178[j] == 0) {
                grp = lbl_1_bss_200[player[j]->grpNo]->data;
                for (k = 0; k < 8; k++) {
                    work = &grp->unk10[k];
                    fn_1_3C88(work, 0);
                }
                fn_1_535C(player[j]);
            }
        }
        if (lbl_1_bss_174 == 8 || lbl_1_bss_174 == 0) {
            if (lbl_1_bss_C[0].seNo != -1) {
                HuAudFXStop(lbl_1_bss_C[0].seNo);
            }
            for (j = 0; j < 8; j++) {
                CharMotionShiftSet(player[j]->charNo, player[j]->mot->loseMot, 0.0f, 4.0f, 0);
                player[j]->motNo = player[j]->mot->loseMot;
            }
        }
        else {
            for (j = 0; j < 8; j++) {
                if (lbl_1_bss_178[player[j]->playerNo]) {
                    CharModelVoiceFlagSet(player[j]->charNo, TRUE);
                    CharMotionShiftSet(player[j]->charNo, player[j]->mot->winMot, 0.0f, 4.0f, 0);
                    player[j]->motNo = player[j]->mot->winMot;
                }
                else {
                    CharMotionShiftSet(player[j]->charNo, player[j]->mot->loseMot, 0.0f, 4.0f, 0);
                    player[j]->motNo = player[j]->mot->loseMot;
                }
            }
        }
    }
}

void fn_1_FAC(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_FDC(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}
