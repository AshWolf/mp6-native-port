#include "math.h"
#include "REL/m743dll.h"

void fn_1_D8(void);
void fn_1_180(void);
void fn_1_54C(void);
void fn_1_7CC(void);
void fn_1_F24(void);
void fn_1_13AC(void);
void fn_1_14CC(void);
void fn_1_1A3C(void);
void fn_1_1CBC(void);
void fn_1_1CF0(M743_WORK *work);
void fn_1_2028(M743_WORK *work);
void fn_1_2158(M743_WORK *work);
void fn_1_2448(M743_WORK *work);
void fn_1_26BC(M743_WORK *work);
void fn_1_2C78(M743_WORK *work, M743_TEAM *team, s16 mode);
void fn_1_2EE8(M743_WORK *work, s16 team, s16 score);
void fn_1_2F5C(M743_WORK *work);
void fn_1_329C(M743_WORK *work);
void fn_1_37F0(M743_WORK *work, M743_PLAYER *player);
void fn_1_3D78(M743_WORK *work, M743_PLAYER *player);
void fn_1_402C(M743_WORK *work, M743_PLAYER *player);
void fn_1_4490(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_4148(M743_WORK *work, M743_PLAYER *player, HuVecF *pos);
int fn_1_4668(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
s32 fn_1_49B4(M743_WORK *work, M743_PLAYER *player);
HuVecF fn_1_8D9C(float t, HuVecF *a, HuVecF *b);
void fn_1_51D0(M743_WORK *work, M743_HOOK *hook);
void fn_1_5484(M743_WORK *work, M743_HOOK *hook, M743_ITEM *item);
void fn_1_55C4(M743_WORK *work, M743_HOOK *hook, M743_ITEM *item);
void fn_1_69C4(M743_WORK *work, M743_ITEM *item);
void fn_1_6AB8(M743_WORK *work, M743_ITEM *item);
void fn_1_72F4(M743_WORK *work, M743_ITEM *item);
void fn_1_2C38(M743_WORK *work, s16 no);
void fn_1_45DC(M743_WORK *work);
void fn_1_5288(M743_WORK *work);
void fn_1_5668(M743_WORK *work, M743_HOOK *hook);
s32 fn_1_94C8(s32 seNo, s16 mdlId, s16 camNo);
void fn_1_5978(M743_WORK *work);
void fn_1_5D54(M743_WORK *work);
M743_ITEM *fn_1_5E48(M743_WORK *work);
HuVecF fn_1_5EA4(s16 team, s16 no);
M743_ITEM *fn_1_6138(M743_WORK *work, s16 team, s16 no);
M743_ITEM *fn_1_6B44(M743_WORK *work, s16 team, s16 no);
void fn_1_7364(M743_WORK *work, M743_ITEM *item);
void fn_1_6524(M743_WORK *work, s16 team, s16 no);
void fn_1_6930(M743_WORK *work, M743_ITEM *item);
void fn_1_6EF0(M743_WORK *work, s16 team, s16 no);
void fn_1_72A8(M743_WORK *work, M743_ITEM *item);
void fn_1_748C(M743_WORK *work);
void fn_1_75BC(M743_WORK *work, s32 round);
s32 fn_1_778C(s32 *tbl, s32 num);
void fn_1_7804(M743_WORK *work, s16 team, s16 dir);
void fn_1_78D0(M743_WORK *work);
void fn_1_7A70(M743_WORK *work);
float fn_1_8B34(s32 time, s32 max);
float fn_1_8B8C(s32 time, s32 max);
float fn_1_8C3C(s32 time, s32 max);
float fn_1_8CDC(s32 time, s32 max);
void fn_1_9710(M743_WORK *work);
void fn_1_9A0C(M743_WORK *work, M743_CPU *cpu);
void fn_1_9A4C(M743_WORK *work, M743_CPU *cpu);
void fn_1_9A7C(M743_WORK *work, M743_CPU *cpu);

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, (MGSEQ_FUNC)fn_1_D8, (MGSEQ_FUNC)fn_1_180, (MGSEQ_FUNC)fn_1_54C, (MGSEQ_FUNC)fn_1_7CC,
    (MGSEQ_FUNC)fn_1_F24, (MGSEQ_FUNC)fn_1_13AC, (MGSEQ_FUNC)fn_1_14CC, (MGSEQ_FUNC)fn_1_1A3C, (MGSEQ_FUNC)fn_1_1CBC };
s32 lbl_1_data_28[28] = {
    DATA_MAKE_NUM(0x79, 0), DATA_MAKE_NUM(0x79, 1), DATA_MAKE_NUM(0x79, 2), DATA_MAKE_NUM(0x79, 3),
    DATA_MAKE_NUM(0x79, 4), DATA_MAKE_NUM(0x79, 5), DATA_MAKE_NUM(0x79, 6), DATA_MAKE_NUM(0x79, 7),
    DATA_MAKE_NUM(0x79, 8), DATA_MAKE_NUM(0x79, 9), DATA_MAKE_NUM(0x79, 10), DATA_MAKE_NUM(0x79, 11),
    DATA_MAKE_NUM(0x79, 12), DATA_MAKE_NUM(0x79, 13), DATA_MAKE_NUM(0x79, 14), DATA_MAKE_NUM(0x79, 15),
    DATA_MAKE_NUM(0x79, 16), DATA_MAKE_NUM(0x79, 17), DATA_MAKE_NUM(0x79, 18), DATA_MAKE_NUM(0x79, 19),
    DATA_MAKE_NUM(0x79, 20), DATA_MAKE_NUM(0x79, 21), DATA_MAKE_NUM(0x79, 22), DATA_MAKE_NUM(0x79, 23),
    DATA_MAKE_NUM(0x79, 24), DATA_MAKE_NUM(0x79, 25), DATA_MAKE_NUM(0x79, 26), DATA_MAKE_NUM(0x79, 33),
};
s32 lbl_1_data_98[6] = {
    DATA_MAKE_NUM(0x79, 27), DATA_MAKE_NUM(0x79, 29), DATA_MAKE_NUM(0x79, 29),
    DATA_MAKE_NUM(0x79, 30), DATA_MAKE_NUM(0x79, 31), DATA_MAKE_NUM(0x79, 32),
};
s32 lbl_1_data_B0[7] = {
    MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00AA007E), MP7_DATANUM(0x00B0001D), MP7_DATANUM(0x00B0001E), MP7_DATANUM(0x00B0001F), MP7_DATANUM(0x00AA0031), MP7_DATANUM(0x00B00001),
};

M743_WORK lbl_1_bss_4;
s32 lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_4.objman = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(void)
{
    M743_WORK *work = &lbl_1_bss_4;
    fn_1_1CF0(work);
    fn_1_2028(work);
    fn_1_2158(work);
    fn_1_2448(work);
    fn_1_26BC(work);
    fn_1_329C(work);
    fn_1_5D54(work);
    fn_1_748C(work);
    work->timer = MgTimerCreate(0);
    lbl_1_bss_0 = -1;
    work->seq.mode = 0;
    work->seq.time = 0;
    work->seq.count = 0;
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_180(void)
{
    M743_WORK *work = &lbl_1_bss_4;
    s32 i;
    M743_SEQ *seq = &work->seq;
    s32 j;
    s32 start;
    float y;
    s32 tbl[5][7] = {
        { 0, 0, 3, 1, 2, 1, 0 },
        { 0, 3, 4, 1, 2, 1, 2 },
        { 0, 7, 3, 2, 1, 2, 0 },
        { 0, 10, 4, 2, 1, 2, 1 },
        { 0, 14, 3, 1, 2, 1, 0 },
    };

    switch (seq->mode) {
        case 0:
            if (seq->time == 0) {
                MgSeqModeChangeOff();
                for (i = 0; i < 4; i++) {
                    work->player[i].basePos.y = -750.0f;
                    Hu3DModelPosSet(work->player[i].model[0], work->player[i].basePos.x, -900.0f, work->player[i].basePos.z);
                    Hu3DModelPosSet(work->player[i].model[1], work->player[i].basePos.x, -900.0f, work->player[i].basePos.z);
                }
                fn_1_2C78(work, &work->team[0], 1);
                fn_1_2C78(work, &work->team[1], 1);
                work->unk1294 = 1;
            }
            if (seq->time++ <= 30) {
                break;
            }
            seq->mode++;
            seq->time = 0;
        case 1:
            y = -900.0f + 900.0f * fn_1_8C3C(seq->time, 90);
            for (i = 0; i < 4; i++) {
                work->player[i].basePos.y = 150.0f + y;
                Hu3DModelPosSet(work->player[i].model[0], work->player[i].basePos.x, y, work->player[i].basePos.z);
                Hu3DModelPosSet(work->player[i].model[1], work->player[i].basePos.x, y, work->player[i].basePos.z);
            }
            if (seq->time == 15) {
                HuAudFXPlay(0x644);
            }
            if (seq->time++ > 90) {
                Hu3DMotionTimeSet(work->team[0].model, 0.0f);
                Hu3DModelAttrSet(work->team[0].model, 0x40000002);
                seq->time = 0;
                seq->mode = 0;
                MgSeqModeNext();
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 5; i++) {
        if (seq->count == tbl[i][0]) {
            start = tbl[i][1];
            for (j = 0; j < tbl[i][2]; j++) {
                switch (tbl[i][j + 3]) {
                    case 0:
                        break;
                    case 1:
                        fn_1_6524(work, 0, start + j);
                        fn_1_6524(work, 1, start + j);
                        break;
                    case 2:
                        fn_1_6EF0(work, 0, start + j);
                        fn_1_6EF0(work, 1, start + j);
                        break;
                }
            }
        }
    }
    seq->count++;
    fn_1_2F5C(work);
    fn_1_45DC(work);
    fn_1_5978(work);
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_54C(void)
{
    M743_WORK *work;
    s32 i;
    M743_SEQ *seq;
    float t;

    work = &lbl_1_bss_4;
    seq = &work->seq;
    if (lbl_1_bss_0 == -1) {
        lbl_1_bss_0 = HuAudBGMPlay(0x3B);
    }
    switch (seq->mode) {
        case 0:
            for (i = 0; i < 34; i++) {
                if (work->item[i].mode == 2) {
                    fn_1_6930(work, &work->item[i]);
                }
                else if (work->item[i].mode == 6) {
                    fn_1_72A8(work, &work->item[i]);
                }
            }
            seq->time = 0;
            MgScoreBoxDispSet(work->team[0].scoreBox, 1);
            MgScoreBoxDispSet(work->team[1].scoreBox, 1);
            MgScoreBoxTPLvlSet(work->team[0].scoreBox, 0.0f);
            MgScoreBoxTPLvlSet(work->team[1].scoreBox, 0.0f);
            for (i = 0; i < 3; i++) {
                HuSprAttrReset(work->team[0].sprGrp, i + 3, 4);
                HuSprAttrReset(work->team[1].sprGrp, i + 3, 4);
                HuSprTPLvlSet(work->team[0].sprGrp, i + 3, 0.0f);
                HuSprTPLvlSet(work->team[1].sprGrp, i + 3, 0.0f);
            }
            work->round = 0;
            work->state = 0;
            seq->mode++;
            break;
        case 1:
            if (seq->time < 15) {
                seq->time++;
                t = fn_1_8B34(seq->time, 15);
                MgScoreBoxTPLvlSet(work->team[0].scoreBox, t);
                MgScoreBoxTPLvlSet(work->team[1].scoreBox, t);
                for (i = 0; i < 3; i++) {
                    HuSprTPLvlSet(work->team[0].sprGrp, i + 3, t);
                    HuSprTPLvlSet(work->team[1].sprGrp, i + 3, t);
                }
            }
            break;
    }
    fn_1_2F5C(work);
    fn_1_45DC(work);
    fn_1_5978(work);
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_7CC(void)
{
    M743_WORK *work;
    s32 i;
    s32 done;
    s32 flag;
    float t;

    work = &lbl_1_bss_4;
    done = 0;
    flag = 0;
    switch (work->state) {
        case 0:
            MgTimerParamSet(work->timer, 600, 0, 0);
            MgTimerModeOnSet(work->timer, 1);
            fn_1_75BC(work, work->round);
            fn_1_7804(work, 0, -1);
            fn_1_7804(work, 1, -1);
            fn_1_7804(work, 0, 1);
            fn_1_7804(work, 1, 1);
            HuAudFXPlay(0x646);
            fn_1_2C78(work, &work->team[0], 2);
            fn_1_2C78(work, &work->team[1], 2);
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrReset(work->player[i].cannonMdl, 1);
                Hu3DModelScaleSet(work->player[i].cannonMdl, 0.001f, 1.0f, 0.001f);
            }
            work->team[0].unk28 = work->team[1].unk28 = 0;
            work->seq.unk10 = 0;
            work->roundTeam = -1;
            work->state++;
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (work->cpu[i].type != 0) {
                    fn_1_9A7C(work, &work->cpu[i]);
                }
            }
            if (work->seq.unk10 < 15) {
                work->seq.unk10++;
                t = fn_1_8C3C(work->seq.unk10, 15);
                for (i = 0; i < 4; i++) {
                    Hu3DModelScaleSet(work->player[i].cannonMdl, t, 1.0f, t);
                }
            }
            if (work->team[0].unk7C == 0 || work->team[1].unk7C == 0) {
                MgTimerModeOffSet(work->timer);
                MgTimerRecordDispOff(work->timer);
                if (work->team[0].unk7C == 0 && work->team[1].unk7C == 0) {
                    work->roundTeam = (frandmod(10) < 5) ? 0 : 1;
                }
                else if (work->team[0].unk7C == 0) {
                    work->roundTeam = 0;
                }
                else {
                    work->roundTeam = 1;
                }
                work->team[work->roundTeam].score++;
                fn_1_2EE8(work, work->roundTeam, work->team[work->roundTeam].score);
                done = 1;
            }
            else if (MgTimerDoneCheck(work->timer) == 1) {
                done = 1;
            }
            if (done == 1) {
                for (i = 0; i < 4; i++) {
                    fn_1_9A4C(work, &work->cpu[i]);
                }
                work->round++;
                work->team[0].unk28 = work->team[1].unk28 = 1;
                fn_1_5288(work);
                if (work->team[0].score == 3 || work->team[1].score == 3) {
                    flag = 1;
                }
                if (work->team[0].score + 5 - work->round < 3 && work->team[1].score + 5 - work->round < 3) {
                    flag = 1;
                }
                if (flag == 0) {
                    work->seq.time = 60;
                    work->state++;
                }
                else {
                    if (work->team[0].score == 3 && work->team[1].score < 3) {
                        work->winner = 0;
                    }
                    else if (work->team[1].score == 3 && work->team[0].score < 3) {
                        work->winner = 1;
                    }
                    else {
                        work->winner = -1;
                    }
                    work->seq.mode = 0;
                    work->seq.time = 60;
                    MgSeqModeNext();
                }
                work->seq.unk10 = 0;
            }
            break;
        case 2:
            if (work->seq.unk10 < 15) {
                work->seq.unk10++;
                t = fn_1_8C3C(work->seq.unk10, 15);
                for (i = 0; i < 4; i++) {
                    Hu3DModelScaleSet(work->player[i].cannonMdl, 1.001 - t, 1.0f, 1.001 - t);
                }
                if (work->seq.unk10 == 15) {
                    for (i = 0; i < 4; i++) {
                        Hu3DModelAttrSet(work->player[i].cannonMdl, 1);
                    }
                }
            }
            work->seq.time--;
            if (work->seq.time == 0) {
                for (i = 0; i < 2; i++) {
                    CharMotionShiftSet(work->team[i].info[0]->charNo, work->team[i].info[0]->mot[(work->roundTeam == i) ? 2 : 3], 0.0f, 8.0f, 0);
                    CharMotionShiftSet(work->team[i].info[1]->charNo, work->team[i].info[1]->mot[(work->roundTeam == i) ? 2 : 3], 0.0f, 8.0f, 0);
                }
                work->unk1294 = 0;
                if (work->roundTeam == 0) {
                    fn_1_2C78(work, &work->team[0], 5);
                }
                if (work->roundTeam == 1) {
                    fn_1_2C78(work, &work->team[1], 5);
                }
                fn_1_78D0(work);
                work->seq.time = 120;
                work->state++;
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                if (Hu3DMotionEndCheck(work->info[i].model) == 1) {
                    CharMotionSet(work->info[i].charNo, work->info[i].mot[0]);
                    work->state = 4;
                }
            }
            work->seq.time--;
            break;
        case 4:
            if (work->seq.time == 16) {
                for (i = 0; i < 4; i++) {
                    CharMotionShiftSet(work->info[i].charNo, work->info[i].mot[1], work->player[i].unk17C, 16.0f, 0x40000002);
                }
            }
            if (work->seq.time != 0) {
                work->seq.time--;
            }
            else {
                work->unk1294 = 1;
                work->state = 0;
            }
            break;
    }
    fn_1_2F5C(work);
    fn_1_45DC(work);
    fn_1_5978(work);
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_F24(void)
{
    M743_WORK *work;
    s32 i;
    M743_SEQ *seq;
    float t;
    float a;
    float b;
    Mtx mtx;
    HuVecF pos;

    work = &lbl_1_bss_4;
    seq = &work->seq;
    if (lbl_1_bss_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
        lbl_1_bss_0 = -1;
    }
    switch (seq->mode) {
        case 0:
            seq->count = 0;
            for (i = 0; i < 4; i++) {
                CharMotionShiftSet(work->info[i].charNo, work->mot[i][6], 0.0f, 8.0f, 0x40000001);
            }
            seq->mode++;
            break;
        case 1:
            if (work->seq.unk10 < 15) {
                work->seq.unk10++;
                t = fn_1_8C3C(work->seq.unk10, 15);
                for (i = 0; i < 4; i++) {
                    Hu3DModelScaleSet(work->player[i].cannonMdl, 1.001 - t, 1.0f, 1.001 - t);
                }
                if (work->seq.unk10 == 15) {
                    for (i = 0; i < 4; i++) {
                        Hu3DModelAttrSet(work->player[i].cannonMdl, 1);
                    }
                }
            }
            t = fn_1_8CDC(seq->count, 60);
            for (i = 0; i < 4; i++) {
                if (work->player[i].unk20 < 0.0f) {
                    a = work->player[i].unk20 + (-180.0f - work->player[i].unk20) * t;
                }
                else {
                    a = work->player[i].unk20 + (180.0f - work->player[i].unk20) * t;
                }
                b = work->player[i].unk20 - work->player[i].unk20 * t;
                Hu3DModelRotSet(work->player[i].model[0], 0.0f, -180.0f + a, 0.0f);
                Hu3DModelRotSet(work->player[i].info->model, 0.0f, b, 0.0f);
                pos = (HuVecF) { 0.0f, 0.0f, -60.0f };
                PSMTXRotRad(mtx, 'Y', 0.017453292f * a);
                PSMTXMultVec(mtx, &pos, &pos);
                PSVECAdd(&work->player[i].basePos, &pos, &pos);
                Hu3DModelPosSetV(work->player[i].info->model, &pos);
            }
            seq->count++;
            if (seq->count > 60) {
                seq->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                CharMotionShiftSet(work->info[i].charNo, work->mot[i][0], 0.0f, 8.0f, 0x40000001);
            }
            seq->mode++;
            break;
        case 3:
            break;
    }
    if (seq->time != 0) {
        seq->time--;
        if (seq->time == 0) {
            fn_1_78D0(work);
        }
    }
    fn_1_2F5C(work);
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_13AC(void)
{
    M743_WORK *work;
    M743_SEQ *seq;
    s32 no;
    s32 no2;

    work = &lbl_1_bss_4;
    seq = &work->seq;
    seq->mode = 0;
    if (work->winner < 0) {
        MgSeqDrawSet();
        MgSeqModeNext();
    }
    else {
        MgSeqWinSet(work->team[work->winner].info[0]->charNo, work->team[work->winner].info[1]->charNo, -1, -1);
        no = work->team[work->winner].info[0]->no;
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[(no) & 3].mgCoinBonus = 10;
        }
        no2 = work->team[work->winner].info[1]->no;
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[(no2) & 3].mgCoinBonus = 10;
        }
        MgSeqModeNext();
    }
}

void fn_1_14CC(void)
{
    M743_WORK *work = &lbl_1_bss_4;
    M743_SEQ *seq = &work->seq;
    M743_PLAYER *player;
    s32 i;
    M743_INFO *info;
    s16 no;
    float y;
    s16 tbl[5][4] = {
        { 0, 1, 2, -1 },
        { 3, 4, 5, 6 },
        { 7, 8, 9, -1 },
        { 10, 11, 12, 13 },
        { 14, 15, 16, -1 },
    };
    HuVecF pos;

    switch (seq->mode) {
        case 0:
            for (i = 0; i < 2; i++) {
                info = work->team[0].info[i];
                CharMotionShiftSet(info->charNo, info->mot[(work->winner == 0) ? 4 : 5], 0.0f, 8.0f, 0);
                info = work->team[1].info[i];
                CharMotionShiftSet(info->charNo, info->mot[(work->winner == 1) ? 4 : 5], 0.0f, 8.0f, 0);
            }
            if (work->winner == 0) {
                fn_1_2C78(work, &work->team[0], 6);
            }
            else if (work->winner == 1) {
                fn_1_2C78(work, &work->team[1], 6);
            }
            MgSeqModeChangeOff();
            seq->time = 60;
            seq->count = 0;
            seq->unkC = 0;
            seq->unk10 = 0;
            seq->mode++;
            break;
        case 1:
            seq->time--;
            if (seq->time == 0) {
                seq->mode++;
            }
            break;
        case 2:
            y = -900.0f * fn_1_8B8C(seq->time, 90);
            for (i = 0; i < 2; i++) {
                if (work->winner != 0) {
                    player = work->team[0].player[i];
                    player->basePos.y = 150.0f + y;
                    Hu3DModelPosSet(player->model[0], player->basePos.x, y, player->basePos.z);
                    Hu3DModelPosSet(player->model[1], player->basePos.x, y, player->basePos.z);
                    Hu3DModelPosGet(player->info->model, &pos);
                    Hu3DModelPosSet(player->info->model, pos.x, player->basePos.y, pos.z);
                    if (seq->time == 0) {
                        HuAudFXPlay(0x650);
                    }
                }
                if (work->winner != 1) {
                    player = work->team[1].player[i];
                    player->basePos.y = 150.0f + y;
                    Hu3DModelPosSet(player->model[0], player->basePos.x, y, player->basePos.z);
                    Hu3DModelPosSet(player->model[1], player->basePos.x, y, player->basePos.z);
                    Hu3DModelPosGet(player->info->model, &pos);
                    Hu3DModelPosSet(player->info->model, pos.x, player->basePos.y, pos.z);
                    if (seq->time == 0) {
                        HuAudFXPlay(0x651);
                    }
                }
            }
            if (seq->time++ > 90) {
                seq->mode++;
                MgSeqModeChangeOn();
            }
            break;
        case 3:
            break;
    }
    if (work->winner < 0) {
        return;
    }
    switch (seq->count) {
        case 0:
            for (i = 0; i < 4; i++) {
                no = tbl[seq->unkC][i];
                if (no != -1) {
                    fn_1_6138(work, work->winner, no);
                }
            }
            seq->count++;
            seq->unk10 = 45;
            break;
        case 1:
            seq->unk10--;
            if (seq->unk10 == 0) {
                seq->count++;
            }
            break;
        case 2:
            for (i = 0; i < 17; i++) {
                if (work->item[i].mode == 2) {
                    fn_1_6930(work, &work->item[i]);
                }
            }
            if (seq->unkC < 4) {
                seq->unkC++;
            }
            else {
                seq->unkC = 0;
            }
            for (i = 0; i < 4; i++) {
                no = tbl[seq->unkC][i];
                if (no != -1) {
                    fn_1_6138(work, work->winner, no);
                }
            }
            seq->unk10 = 45;
            seq->count = 1;
            break;
    }
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_1A3C(void)
{
    M743_WORK *work = &lbl_1_bss_4;
    M743_SEQ *seq = &work->seq;
    s32 i;
    s16 no;
    s16 tbl[5][4] = {
        { 0, 1, 2, -1 },
        { 3, 4, 5, 6 },
        { 7, 8, 9, -1 },
        { 10, 11, 12, 13 },
        { 14, 15, 16, -1 },
    };

    if (work->winner < 0) {
        return;
    }
    switch (seq->count) {
        case 0:
            for (i = 0; i < 4; i++) {
                no = tbl[seq->unkC][i];
                if (no != -1) {
                    fn_1_6138(work, work->winner, no);
                }
            }
            seq->count++;
            seq->unk10 = 45;
            break;
        case 1:
            seq->unk10--;
            if (seq->unk10 == 0) {
                seq->count++;
            }
            break;
        case 2:
            for (i = 0; i < 17; i++) {
                if (work->item[i].mode == 2) {
                    fn_1_6930(work, &work->item[i]);
                }
            }
            if (seq->unkC < 4) {
                seq->unkC++;
            }
            else {
                seq->unkC = 0;
            }
            for (i = 0; i < 4; i++) {
                no = tbl[seq->unkC][i];
                if (no != -1) {
                    fn_1_6138(work, work->winner, no);
                }
            }
            seq->unk10 = 45;
            seq->count = 1;
            break;
    }
    fn_1_7A70(work);
    fn_1_9710(work);
    MgActorExec();
}

void fn_1_1CBC(void)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_1CF0(M743_WORK *work)
{
    OMOBJ *obj;
    HuVecF dir;
    HuVecF xAxis = { 1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF pos;
    HuVecF target;

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    obj = omAddObjEx(work->objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    pos = (HuVecF) { 0.0f, 2050.0f, 2380.0f };
    target = (HuVecF) { 0.0f, 46.0f, 168.0f };
    PSVECSubtract(&pos, &target, &dir);
    work->cam.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->cam.center = target;
    work->cam.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.z = 0.0f;
    omCameraViewSetMulti(1, &work->cam);
}

void fn_1_2028(M743_WORK *work)
{
    work->lightPos = (HuVecF) { 0.0f, 3200.0f, 4000.0f };
    work->lightDir = (HuVecF) { 0.0f, -1.6f, -2.0f };
    work->lightCol = (GXColor) { 255, 255, 255, 0 };
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->light = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightCol);
    Hu3DGLightStaticSet(work->light, 1);
}

void fn_1_2158(M743_WORK *work)
{
    s16 model;
    s32 i;

    for (i = 0; i < 28; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->model[i] = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelAttrSet(model, 0x40000001);
    }
    for (i = 0; i < 6; i++) {
        work->jointMot[i] = Hu3DJointMotion(work->model[26], HuDataSelHeapReadNum(lbl_1_data_98[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x79, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
    work->colMdl[0] = model;
    Hu3DModelPosSet(model, 400.0f, 100.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x79, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
    work->colMdl[1] = model;
    Hu3DModelPosSet(model, -400.0f, 100.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelAttrSet(model, 0x40000002);
    work->anim[0] = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x79, 0x24), HU_MEMNUM_OVL, HEAP_MODEL));
    work->anim[1] = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xBA, 0x0E), HU_MEMNUM_OVL, HEAP_MODEL));
    work->anim[2] = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xBA, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    MgActorColMapInit(work->colMdl, 2, 0x40);
    Hu3DZClearLayerSet(8);
}

void fn_1_2448(M743_WORK *work)
{
    M743_INFO *info;
    s32 i;
    s32 j;
    s32 other;
    s32 cnt[2] = { 0, 0 };

    for (i = 0; i < 4; i++) {
        info = &work->info[i];
        info->no = i;
        info->charNo = GwPlayerConf[i].charNo;
        info->com = GwPlayerConf[i].padNo;
        info->team = GwPlayerConf[i].grpNo % 2;
        info->teamNo = cnt[info->team]++;
        work->team[info->team].info[info->teamNo] = info;
        info->cpu = &work->cpu[i];
        info->cpu->type = GwPlayerConf[i].type;
        info->cpu->dif = GwPlayerConf[i].comDif;
        info->cpu->info = info;
        fn_1_9A0C(work, info->cpu);
        info->model = CharModelCreate(info->charNo, 2);
        for (j = 0; j < 7; j++) {
            work->mot[i][j] = CharMotionCreate(info->charNo, lbl_1_data_B0[j]);
        }
        CharMotionDataClose(info->charNo);
        info->mot = work->mot[i];
        CharMotionSet(info->charNo, info->mot[1]);
        CharModelAttrReset(info->charNo, 1);
        CharModelAttrSet(info->charNo, 0x40000002);
        CharModelAttrReset(info->charNo, 0x40000001);
        Hu3DModelLayerSet(info->model, 1);
    }
    for (i = 0; i < 4; i++) {
        info = &work->info[i];
        if (info->teamNo == 0) {
            other = 1;
        }
        else {
            other = 0;
        }
        info->cpu->partner = work->team[info->team].info[other]->cpu;
    }
}

void fn_1_26BC(M743_WORK *work)
{
    M743_TEAM *team;
    s16 model;
    s32 j;
    s32 i;
    float x;
    HuVecF teamPos[2] = { { -400.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f } };
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    float sbX[2] = { 64.0f, 512.0f };
    u8 charTbl[2];

    for (i = 0; i < 2; i++) {
        team = &work->team[i];
        team->flag = 0;
        team->pos = teamPos[i];
        team->ofs = (HuVecF) { 0.0f, 0.0f, 0.0f };
        team->unk28 = 1;
        team->motMode = 0;
        team->sprMode = 0;
        charTbl[0] = team->info[0]->charNo;
        charTbl[1] = team->info[1]->charNo;
        team->scoreBox = MgScoreBoxCreate(0x58, 0x30);
        if (i == 0) {
            MgScoreBoxColorSet(team->scoreBox, 250, 0, 30);
        }
        else {
            MgScoreBoxColorSet(team->scoreBox, 0, 50, 250);
        }
        MgScoreBoxPosSet(team->scoreBox, sbX[i], 60.0f);
        MgScoreBoxDispSet(team->scoreBox, 0);
        team->sprGrp = HuSprGrpCreate(6);
        for (j = 0; j < 3; j++) {
            team->spr[j] = HuSprCreate(work->anim[1], 0x62, 0);
            team->spr2[j] = HuSprCreate(work->anim[2], 0x63, 0);
            HuSprGrpMemberSet(team->sprGrp, j, team->spr[j]);
            HuSprGrpMemberSet(team->sprGrp, j + 3, team->spr2[j]);
            x = 60.0f + sbX[i] - 12.0f - 72.0f;
            HuSprPosSet(team->sprGrp, j, x + 24.0f * j, 60.0f);
            HuSprPosSet(team->sprGrp, j + 3, x + 24.0f * j, 60.0f);
            HuSprAttrSet(team->sprGrp, j, 4);
            HuSprAttrSet(team->sprGrp, j + 3, 4);
        }
        model = work->model[i + 1];
        team->model = model;
        Hu3DModelPosSetV(model, &team->pos);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelAttrReset(model, 0x40000001);
        Hu3DModelAttrSet(model, 0x40000002);
        model = work->model[i + 3];
        team->model2 = model;
        Hu3DModelPosSetV(model, &team->pos);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelAttrReset(model, 0x40000001);
        Hu3DModelAttrSet(model, 0x40000002);
    }
    model = work->model[0];
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model, 1);
    Hu3DModelAttrReset(model, 0x40000002);
    Hu3DModelAttrSet(model, 0x40000001);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DShadowMultiCreate(15.0f, 4000.0f, 5000.0f, 1);
    Hu3DShadowMultiTPLvlSet(0.3f, 1);
    pos = (HuVecF) { 0.0f, 4900.0f, 1.0f };
    up = (HuVecF) { 0.0f, 1.0f, 0.0f };
    target = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    Hu3DShadowMultiSizeSet(480, 1);
    Hu3DModelShadowMapSet(work->team[0].model2);
    Hu3DModelShadowMapSet(work->team[1].model2);
}

void fn_1_2C38(M743_WORK *work, s16 no)
{
    M743_TEAM *team = &work->team[no];
    team->flag & 2;
    team->shakeTime = 30;
    team->flag |= 2;
}

void fn_1_2C78(M743_WORK *work, M743_TEAM *team, s16 mode)
{
    team->motMode = mode;
    switch (mode) {
        case 1:
            Hu3DMotionStartEndSet(team->model, 0.0f, 139.0f);
            Hu3DMotionTimeSet(team->model, 0.0f);
            break;
        case 2:
            Hu3DMotionStartEndSet(team->model, 139.0f, 199.0f);
            Hu3DMotionTimeSet(team->model, 139.0f);
            break;
        case 3:
            Hu3DMotionStartEndSet(team->model, 209.0f, 239.0f);
            Hu3DMotionTimeSet(team->model, 209.0f);
            team->motCnt = 2;
            break;
        case 4:
            Hu3DMotionStartEndSet(team->model, 249.0f, 279.0f);
            Hu3DMotionTimeSet(team->model, 249.0f);
            break;
        case 5:
            Hu3DMotionStartEndSet(team->model, 289.0f, 349.0f);
            Hu3DMotionTimeSet(team->model, 289.0f);
            HuAudFXPlay((team->no == 0) ? 0x652 : 0x653);
            break;
        case 6:
            Hu3DMotionStartEndSet(team->model, 399.0f, 499.0f);
            Hu3DMotionTimeSet(team->model, 399.0f);
            break;
    }
    Hu3DModelAttrReset(team->model, 0x40000002);
    if (mode != 6) {
        Hu3DModelAttrReset(team->model, 0x40000001);
    }
    else {
        Hu3DModelAttrSet(team->model, 0x40000001);
    }
    if (mode != 3) {
        Hu3DMotionSpeedSet(team->model, 1.0f);
    }
    else {
        Hu3DMotionSpeedSet(team->model, 2.0f);
    }
    team->flag |= 4;
}

void fn_1_2EE8(M743_WORK *work, s16 no, s16 score)
{
    M743_TEAM *team = &work->team[no];
    HuSprAttrReset(team->sprGrp, score - 1, 4);
    team->score = score;
    team->sprMode = 1;
    team->sprTime = 0;
}

void fn_1_2F5C(M743_WORK *work)
{
    M743_TEAM *team;
    s32 i;
    float t;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        team = &work->team[i];
        if (team->shakeTime < 0) {
            team->flag &= ~2;
        }
        if (team->flag & 2) {
            team->ofs.x = (5.0f + 5.0f * fn_1_8B34(team->shakeTime, 30)) * sin(M_PI * (2160.0f * fn_1_8B34(team->shakeTime, 30)) / 180.0);
            team->ofs.y = 0.0f;
            team->ofs.z = (10.0f + 10.0f * fn_1_8B34(team->shakeTime, 30)) * sin(M_PI * (1080.0f * fn_1_8B34(team->shakeTime, 30)) / 180.0);
            PSVECAdd(&team->ofs, &team->pos, &pos);
            Hu3DModelPosSetV(team->model, &pos);
            Hu3DModelPosSetV(team->model2, &pos);
            team->shakeTime--;
        }
        if (team->flag & 4) {
            if (Hu3DMotionEndCheck(team->model) == 1) {
                if (team->motMode == 3) {
                    team->motCnt--;
                    if (team->motCnt != 0) {
                        Hu3DMotionTimeSet(team->model, 0.0f);
                    }
                    else {
                        team->motMode = 0;
                        team->flag &= ~4;
                    }
                }
                else {
                    team->motMode = 0;
                    team->flag &= ~4;
                }
            }
        }
        switch (team->sprMode) {
            case 0:
                break;
            case 1:
                t = fn_1_8C3C(team->sprTime, 30);
                HuSprScaleSet(team->sprGrp, team->score - 1, 4.0 - 3.0 * t, 4.0 - 3.0 * t);
                HuSprTPLvlSet(team->sprGrp, team->score - 1, t);
                team->sprTime++;
                if (team->sprTime > 30) {
                    team->sprMode = 0;
                    HuAudFXPlay((i == 0) ? 0x64E : 0x64F);
                }
                break;
        }
    }
}

void fn_1_329C(M743_WORK *work)
{
    M743_PLAYER *player;
    s32 j;
    s32 i;
    HuVecF basePos[4] = { { -540.0f, 150.0f, 800.0f }, { -200.0f, 150.0f, 800.0f }, { 200.0f, 150.0f, 800.0f }, { 540.0f, 150.0f, 800.0f } };
    char *houName[4] = { "hook_hou0", "hook_hou1", "hook_hou2", "hook_hou3" };
    char *leverName[4] = { "hook_lever0", "hook_lever1", "hook_lever2", "hook_lever3" };

    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        player->no = i;
        player->team = i / 2;
        player->teamNo = i % 2;
        player->basePos = basePos[i];
        player->unk178 = frandmod(90);
        player->unk174 = 0;
        player->unk17C = 11.0f;
        work->team[player->team].player[player->teamNo] = player;
        player->model[0] = work->model[i + 5];
        Hu3DModelPosSet(player->model[0], player->basePos.x, 0.0f, player->basePos.z);
        Hu3DModelAttrReset(player->model[0], 1);
        Hu3DModelLayerSet(player->model[0], 1);
        player->model[1] = Hu3DModelLink(work->model[14]);
        Hu3DModelPosSet(player->model[1], player->basePos.x, 0.0f, player->basePos.z);
        Hu3DModelAttrReset(player->model[1], 1);
        Hu3DModelLayerSet(player->model[1], 1);
        player->model[2] = Hu3DModelLink(work->model[i + 9]);
        Hu3DModelHookSet(player->model[0], houName[i], player->model[2]);
        Hu3DModelAttrReset(player->model[2], 1);
        Hu3DModelRotSet(player->model[2], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(player->model[2], 1);
        player->model[3] = Hu3DModelLink(work->model[13]);
        Hu3DModelHookSet(player->model[0], leverName[i], player->model[3]);
        Hu3DModelAttrReset(player->model[3], 1);
        Hu3DModelAttrSet(player->model[3], 0x40000002);
        Hu3DModelAttrReset(player->model[3], 0x40000001);
        player->cannonMdl = Hu3DModelLink(work->model[i + 22]);
        player->pos.x = player->basePos.x;
        player->pos.y = 150.0f - player->teamNo;
        player->pos.z = 430.0f;
        player->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
        Hu3DModelLayerSet(player->cannonMdl, 1);
        Hu3DModelPosSetV(player->cannonMdl, &player->pos);
        Hu3DModelRotSetV(player->cannonMdl, &player->rot);
        Hu3DModelShadowSet(player->cannonMdl);
        player->unk16C = 0;
        for (j = 0; j < 2; j++) {
            player->hook[j].no = j + i * 2;
            player->hook[j].unkC = 0;
            player->hook[j].model[0] = Hu3DModelLink(work->model[player->team + 16]);
            player->hook[j].model[1] = Hu3DModelLink(work->model[19]);
            player->hook[j].model[2] = Hu3DModelLink(work->model[20]);
            player->hook[j].model[3] = Hu3DModelLink(work->model[21]);
            Hu3DModelLayerSet(player->hook[j].model[2], 1);
            Hu3DModelLayerSet(player->hook[j].model[3], 1);
            Hu3DModelShadowSet(player->hook[j].model[0]);
        }
        for (j = 0; j < 4; j++) {
            if (player->team == work->info[j].team && player->teamNo == work->info[j].teamNo) {
                player->info = &work->info[j];
                work->info[j].cpu->player = player;
            }
        }
        Hu3DModelPosSetV(player->info->model, &player->basePos);
        Hu3DModelRotSet(player->info->model, 0.0f, -180.0f, 0.0f);
        fn_1_402C(work, player);
    }
}

void fn_1_37F0(M743_WORK *work, M743_PLAYER *player)
{
    Mtx mtx;
    HuVecF vel;
    HuVecF dir;
    float angle;

    if (work->team[player->team].unk28 == 0) {
        if (player->info->cpu->type == 0) {
            vel.x = 0.17857143f * HuPadStkX[player->info->com];
            vel.y = 0.0f;
            vel.z = -(0.17857143f * HuPadStkY[player->info->com]);
        }
        else {
            vel.x = 0.17857143f * player->info->cpu->stkX;
            vel.y = 0.0f;
            vel.z = -(0.17857143f * player->info->cpu->stkY);
        }
    }
    else {
        vel = (HuVecF) { 0.0f, 0.0f, 0.0f };
    }
    PSVECAdd(&player->pos, &vel, &player->pos);
    player->pos = fn_1_3C5C(player->team, player->pos);
    Hu3DModelPosSetV(player->cannonMdl, &player->pos);
    PSVECSubtract(&player->pos, &player->basePos, &dir);
    dir.y = 0.0f;
    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    player->unk20 = angle;
    Hu3DModelRotSet(player->model[0], 0.0f, player->unk20 - 180.0f, 0.0f);
    dir = (HuVecF) { 0.0f, 0.0f, -60.0f };
    PSMTXRotRad(mtx, 'Y', 0.017453292f * player->unk20);
    PSMTXMultVec(mtx, &dir, &dir);
    PSVECAdd(&player->basePos, &dir, &dir);
    Hu3DModelPosSetV(player->info->model, &dir);
    Hu3DModelRotSet(player->info->model, 0.0f, player->unk20, 0.0f);
    player->unk24 = 20.0f + 25.0f * fn_1_8B34(430.0f - player->pos.z, 760);
    Hu3DModelRotSet(player->model[2], player->unk24, 0.0f, 0.0f);
}

HuVecF fn_1_3C5C(s16 team, HuVecF pos)
{
    if (team == 0) {
        if (pos.x < -627.5f) {
            pos.x = -627.5f;
        }
        if (pos.x > -172.5f) {
            pos.x = -172.5f;
        }
    }
    else {
        if (pos.x < 172.5f) {
            pos.x = 172.5f;
        }
        if (pos.x > 627.5f) {
            pos.x = 627.5f;
        }
    }
    if (pos.z < -330.0f) {
        pos.z = -330.0f;
    }
    if (pos.z > 430.0f) {
        pos.z = 430.0f;
    }
    return pos;
}

void fn_1_3D78(M743_WORK *work, M743_PLAYER *player)
{
    float diff;
    float scale;

    diff = player->unk28 - player->unk20;
    player->unk28 = player->unk20;
    if (diff < 0.0f) {
        player->unk174 = 1;
    }
    else if (diff > 0.0f) {
        player->unk174 = 2;
    }
    else {
        player->unk174 = 0;
    }
    switch (player->unk174) {
        case 0:
            if (player->unk17C < 11.0f) {
                player->unk17C += 1.0f;
            }
            else if (player->unk17C > 11.0f) {
                player->unk17C -= 1.0f;
            }
            Hu3DMotionTimeSet(player->info->model, player->unk17C);
            Hu3DMotionTimeSet(player->model[3], player->unk17C);
            if (11.0f == player->unk17C) {
                scale = 0.98f - 0.02 * sin(M_PI * (360.0f * fn_1_8B34(player->unk178, 90)) / 180.0);
                Hu3DModelScaleSet(player->info->model, 1.0f, scale, 1.0f);
                if (player->unk178 < 90) {
                    player->unk178++;
                }
                else {
                    player->unk178 = 0;
                }
            }
            break;
        case 1:
            if (player->unk17C > 0.0f) {
                player->unk17C -= 1.0f;
                Hu3DMotionTimeSet(player->info->model, player->unk17C);
                Hu3DMotionTimeSet(player->model[3], player->unk17C);
            }
            break;
        case 2:
            if (player->unk17C < 20.0f) {
                player->unk17C += 1.0f;
                Hu3DMotionTimeSet(player->info->model, player->unk17C);
                Hu3DMotionTimeSet(player->model[3], player->unk17C);
            }
            break;
    }
}

void fn_1_402C(M743_WORK *work, M743_PLAYER *player)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    player->parMdl = Hu3DParticleCreate(work->anim[0], 16);
    Hu3DModelAttrSet(player->parMdl, 1);
    Hu3DModelLayerSet(player->parMdl, 1);
    Hu3DModelCameraSet(player->parMdl, 1);
    Hu3DParticleColSet(player->parMdl, 0xE0, 0xE0, 0xE0);
    Hu3DParticleScaleSet(player->parMdl, 1.0f);
    Hu3DParticleBlendModeSet(player->parMdl, 0);
    Hu3DParticleTPLvlSet(player->parMdl, 1.0f);
    Hu3DParticleHookSet(player->parMdl, fn_1_4490);
    particle = Hu3DData[player->parMdl].hookData;
    particle->work = player;
    data = particle->data;
    for (i = 0; i < 16; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
}

void fn_1_4148(M743_WORK *work, M743_PLAYER *player, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float speed;
    float angle;

    particle = Hu3DData[player->parMdl].hookData;
    data = particle->data;
    for (i = 0; i < 16; i++, data++) {
        data->time = 1;
        data->parManId = 0;
        speed = 4.0 + 0.2f * sin(M_PI * frandmod(180) / 180.0);
        angle = 360.0f * i / 16.0f + 15.0 * sin(M_PI * frandmod(180) / 180.0);
        data->pos.x = 35.0 * cos(M_PI * angle / 180.0);
        data->pos.y = 35.0 * sin(M_PI * angle / 180.0);
        data->pos.z = 0.0f;
        data->vel.x = speed * cos(M_PI * angle / 180.0);
        data->vel.y = speed * sin(M_PI * angle / 180.0);
        data->vel.z = 1.0f;
        data->zRot = 0.0f;
        data->scale = 100.0f;
    }
    Hu3DModelAttrReset(player->parMdl, 1);
    Hu3DModelScaleSet(player->parMdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelRotSet(player->parMdl, -player->unk24, player->unk20, 0.0f);
    Hu3DModelPosSet(player->parMdl, pos->x, 35.0f + pos->y, pos->z);
}

void fn_1_4490(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 done;
    float t;

    done = 0;
    data = particle->data;
    for (i = 0; i < 16; i++, data++) {
        if (data->time != 0) {
            data->parManId++;
            if (data->parManId > 30) {
                data->time = 0;
                done = 1;
            }
            else {
                t = fn_1_8C3C(data->parManId, 30);
                PSVECAdd(&data->pos, &data->vel, &data->pos);
                PSVECScale(&data->vel, &data->vel, 0.98f);
                data->scale *= 1.01;
                data->color.a = 255.0f - 255.0f * fn_1_8B34(data->parManId, 30);
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    if (done) {
        Hu3DModelAttrSet(((M743_PLAYER *)particle->work)->parMdl, 1);
    }
}

void fn_1_45DC(M743_WORK *work)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_37F0(work, &work->player[i]);
        if (work->unk1294 == 1) {
            fn_1_3D78(work, &work->player[i]);
        }
        fn_1_49B4(work, &work->player[i]);
    }
}

int fn_1_4668(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M743_WORK *work;
    M743_ITEM *item;
    M743_HOOK *hook;
    M743_TEAM *team;
    M743_PLAYER *player;
    s32 ok;
    s32 playerNo;
    s32 hookNo;
    s32 angle;
    s16 no;

    work = &lbl_1_bss_4;
    ok = 1;
    playerNo = a->paramB / 2;
    hookNo = a->paramB % 2;
    player = &lbl_1_bss_4.player[playerNo];
    hook = &player->hook[hookNo];

    if (b->paramB >= 42 && hook->unkC == 1) {
        item = &work->item[b->paramB - 42];
        if (item->mode == 5 && item->unk18 < 6) {
            ok = 0;
        }
        if (ok && item->mode != 7) {
            fn_1_5484(work, hook, item);
            fn_1_55C4(work, hook, item);
            fn_1_72F4(work, item);
            no = item->team;
            team = &work->team[no];
            team->flag & 2;
            team->shakeTime = 30;
            team->flag |= 2;
            fn_1_2C78(work, &work->team[item->team], 4);
            fn_1_7804(work, item->team, work->team[item->team].unk7A + 2);
            work->team[item->team].unk7A++;
            omVibrate(work->team[player->team].info[0]->no, 20, 20, 0);
            omVibrate(work->team[player->team].info[1]->no, 20, 20, 0);
            HuAudFXPlay(0x646);
        }
    }
    else if (b->paramB >= 8 && hook->unkC == 1) {
        item = &work->item[b->paramB - 8];
        if (item->mode == 1) {
            if (item->unk18 < 6) {
                ok = 0;
            }
            else {
                angle = -30.0f + 180.0f * fn_1_8C3C(item->unk18 - 1, 15);
                if (hook->pos.y > angle) {
                    ok = 0;
                }
            }
        }
        if (ok && item->mode != 3) {
            fn_1_5484(work, hook, item);
            fn_1_69C4(work, item);
            fn_1_6AB8(work, item);
            fn_1_2C78(work, &work->team[item->team], 3);
            work->team[item->team].unk7C--;
        }
        else {
            fn_1_51D0(work, hook);
        }
    }
    else if (b->paramB < 8) {
        fn_1_51D0(work, hook);
        hook->unk10 = 1;
    }
    return 0;
}

s32 fn_1_49B4(M743_WORK *work, M743_PLAYER *player)
{
    Mtx mtx;
    MGACTOR_PARAM param;
    HuVecF dir;
    HuVecF diff;
    M743_HOOK *hook = NULL;
    s32 press = 0;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 j;
    s32 i;
    float len;
    float height;
    float speed;
    float angle;
    if (player->unk170 != 0) {
        player->unk170--;
        return 0;
    }
    if (player->info->cpu->type == 0) {
        if (HuPadBtnDown[player->info->com] & PAD_BUTTON_A) {
            press = 1;
        }
    }
    else if (player->info->cpu->btn & PAD_BUTTON_A) {
        press = 1;
    }
    if (player->unk16C >= 2) {
        return 0;
    }
    if (!press || work->team[player->team].unk28 == 1) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (player->hook[i].unkC == 0) {
            hook = &player->hook[i];
            break;
        }
    }
    if (hook != NULL) {
        omVibrate(player->info->no, 20, 4, 4);
        switch (player->no) {
            case 0:
                HuAudFXPlay(0x647);
                break;
            case 1:
                HuAudFXPlay(0x648);
                break;
            case 2:
                HuAudFXPlay(0x649);
                break;
            case 3:
                HuAudFXPlay(0x64A);
                break;
        }
        player->unk170 = 45;
        hook->unkC = 1;
        hook->unk10 = 0;
        hook->player = player;
        dir = (HuVecF) { 0.0f, 0.0f, 150.0f };
        PSMTXRotRad(mtx, 'Y', 0.017453292f * player->unk20);
        PSMTXMultVec(mtx, &dir, &dir);
        dir.y = 35.0f * fn_1_8B34(player->unk24 - 20.0f, 25);
        PSVECAdd(&player->basePos, &dir, &hook->start);
        hook->end = player->pos;
        PSVECSubtract(&hook->end, &hook->start, &diff);
        len = PSVECMag(&diff);
        height = (len - 150.0f) / 2.0f;
        hook->mid = fn_1_8D9C(0.7f, &hook->start, &hook->end);
        hook->mid.y = hook->start.y + height;
        hook->unk28 = 0.0f;
        hook->unk2C = 0.7f;
        hook->unk30 = 1.0f;
        diff.x = 0.0f;
        diff.y = height;
        diff.z = len;
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, 30.0f);
        hook->unk24 = 1.0f / (len / diff.z);
        hook->unk20 = 0.0f;
        hook->pos = hook->start;
        param.height = 70.0f;
        param.radius = 35.0f;
        param.param = hook->no;
        param.type = 6;
        param.attr = 0;
        param.narrowHook = fn_1_4668;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        hook->actor = MgActorCreate(&param, hook->model[0]);
        MgActorPosSet(hook->actor, &hook->pos);
        MgActorGravitySet(hook->actor, 0.0f);
        Hu3DModelAttrReset(hook->model[0], 1);
        Hu3DModelAttrReset(player->model[2], 0x40000002);
        Hu3DModelAttrReset(player->model[2], 0x40000001);
        Hu3DMotionTimeSet(player->model[2], 8.0f);
        Hu3DModelAttrReset(player->cannonMdl, 0x40000002);
        Hu3DModelAttrReset(player->cannonMdl, 0x40000001);
        Hu3DMotionTimeSet(player->cannonMdl, 0.0f);
        particle = Hu3DData[player->parMdl].hookData;
        data = particle->data;
        for (j = 0; j < 16; j++, data++) {
            data->time = 1;
            data->parManId = 0;
            speed = 4.0 + 0.2f * sin(M_PI * frandmod(180) / 180.0);
            angle = 360.0f * j / 16.0f + 15.0 * sin(M_PI * frandmod(180) / 180.0);
            data->pos.x = 35.0 * cos(M_PI * angle / 180.0);
            data->pos.y = 35.0 * sin(M_PI * angle / 180.0);
            data->pos.z = 0.0f;
            data->vel.x = speed * cos(M_PI * angle / 180.0);
            data->vel.y = speed * sin(M_PI * angle / 180.0);
            data->vel.z = 1.0f;
            data->zRot = 0.0f;
            data->scale = 100.0f;
        }
        Hu3DModelAttrReset(player->parMdl, 1);
        Hu3DModelScaleSet(player->parMdl, 1.0f, 1.0f, 1.0f);
        Hu3DModelRotSet(player->parMdl, -player->unk24, player->unk20, 0.0f);
        Hu3DModelPosSet(player->parMdl, hook->start.x, 35.0f + hook->start.y, hook->start.z);
        return 1;
    }
    return 0;
}

inline void fn_1_51D0(M743_WORK *work, M743_HOOK *hook)
{
    hook->unkC = 2;
    Hu3DModelAttrSet(hook->model[0], 1);
    MgPlayerColDisable(hook->actor);
    Hu3DModelPosSet(hook->model[2], hook->pos.x, 35.0f + hook->pos.y, hook->pos.z);
    Hu3DModelAttrReset(hook->model[2], 1);
    Hu3DModelAttrReset(hook->model[2], 0x40000002);
    Hu3DModelAttrReset(hook->model[2], 0x40000001);
    Hu3DMotionTimeSet(hook->model[2], 0.0f);
    fn_1_94C8(0x64B, hook->model[2], 1);
}

void fn_1_5288(M743_WORK *work)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (work->player[i].hook[j].unkC == 1) {
                fn_1_51D0(work, &work->player[i].hook[j]);
            }
        }
    }
}

void fn_1_5484(M743_WORK *work, M743_HOOK *hook, M743_ITEM *item)
{
    HuVecF dir;
    HuVecF itemPos;
    HuVecF hookPos;
    HuVecF pos;

    hook->unkC = 3;
    Hu3DModelAttrSet(hook->model[0], 1);
    MgPlayerColDisable(hook->actor);
    itemPos = item->pos;
    itemPos.y += 75.0f;
    hookPos = hook->pos;
    hookPos.y += 35.0f;
    PSVECSubtract(&item->pos, &hook->pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, 35.0f);
    PSVECAdd(&hookPos, &dir, &pos);
    Hu3DModelPosSetV(hook->model[1], &pos);
    Hu3DModelAttrReset(hook->model[1], 1);
    Hu3DModelAttrReset(hook->model[1], 0x40000002);
    Hu3DModelAttrReset(hook->model[1], 0x40000001);
    Hu3DMotionTimeSet(hook->model[1], 0.0f);
}

void fn_1_55C4(M743_WORK *work, M743_HOOK *hook, M743_ITEM *item)
{
    s16 model = hook->model[3];

    Hu3DMotionTimeSet(model, 0.0f);
    Hu3DModelAttrReset(model, 1);
    Hu3DModelAttrReset(model, 0x40000002);
    Hu3DModelAttrReset(model, 0x40000001);
    Hu3DModelPosSet(model, item->pos.x, 100.0f + item->pos.y, item->pos.z);
}

#pragma auto_inline on
void fn_1_5668(M743_WORK *work, M743_HOOK *hook)
{
    float y[3];
    float x[3];
    HuVecF pos;
    float t;

    if (hook->actor->colGroundAttr != 0) {
        fn_1_51D0(work, hook);
    }
    else if (1.0f == hook->unk20) {
        hook->vel.y *= 1.05f;
        hook->vel.x *= 0.9f;
        hook->vel.z *= 0.9f;
        PSVECAdd(&hook->pos, &hook->vel, &hook->pos);
        MgActorPosSetRaw(hook->actor, &hook->pos);
    }
    else {
        x[0] = hook->unk28;
        x[1] = hook->unk2C;
        x[2] = hook->unk30;
        y[0] = hook->start.y;
        y[1] = hook->mid.y;
        y[2] = hook->end.y;
        t = hook->unk20;
        pos.x = hook->start.x + t * (hook->end.x - hook->start.x);
        pos.z = hook->start.z + t * (hook->end.z - hook->start.z);
        pos.y = y[0] * ((t - x[1]) / (x[0] - x[1])) * ((t - x[2]) / (x[0] - x[2])) + y[1] * ((t - x[0]) / (x[1] - x[0])) * ((t - x[2]) / (x[1] - x[2]))
            + y[2] * ((t - x[0]) / (x[2] - x[0])) * ((t - x[1]) / (x[2] - x[1]));
        MgActorPosSetRaw(hook->actor, &pos);
        hook->unk20 += hook->unk24;
        if (hook->unk20 > 1.0f) {
            hook->unk20 = 1.0f;
            PSVECSubtract(&pos, &hook->pos, &hook->vel);
            hook->pos = pos;
        }
        else {
            hook->pos = pos;
        }
    }
}

void fn_1_5978(M743_WORK *work)
{
    M743_HOOK *hook;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            hook = &work->player[i].hook[j];
            switch (hook->unkC) {
                case 0:
                    break;
                case 1:
                    fn_1_5668(work, hook);
                    break;
                case 2:
                    if (Hu3DMotionEndCheck(hook->model[2]) == 1) {
                        Hu3DModelAttrSet(hook->model[2], 1);
                        hook->unkC = 0;
                    }
                    break;
                case 3:
                    if (Hu3DMotionEndCheck(hook->model[1]) == 1) {
                        Hu3DModelAttrSet(hook->model[1], 1);
                        hook->unkC = 0;
                    }
                    break;
            }
        }
    }
}

void fn_1_5D54(M743_WORK *work)
{
    M743_ITEM *item;
    s32 i;

    for (i = 0; i < 34; i++) {
        item = &work->item[i];
        item->no = i;
        item->jointMot = work->jointMot;
        item->unk1C = -1;
        item->team = -1;
        item->mode = 0;
        item->unkC = 0;
        item->model[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[26], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(item->model[0], 1);
        Hu3DModelShadowMapSet(item->model[0]);
        item->model[1] = Hu3DModelLink(work->model[18]);
        Hu3DModelAttrSet(item->model[1], 1);
        Hu3DModelShadowMapSet(item->model[1]);
        item->model[2] = Hu3DModelLink(work->model[15]);
        Hu3DModelAttrSet(item->model[2], 1);
    }
}

#pragma auto_inline reset

#pragma auto_inline on
M743_ITEM *fn_1_5E48(M743_WORK *work)
{
    M743_ITEM *item = NULL;
    s32 i;

    for (i = 0; i < 34; i++) {
        if (work->item[i].mode == 0) {
            item = &work->item[i];
            break;
        }
    }
    return item;
}

HuVecF fn_1_5EA4(s16 team, s16 no)
{
    HuVecF pos;
    float ofs;

    if (no < 3) {
        pos.x = -160.0f + 160.0f * no;
        pos.z = -360.0f;
    }
    else if (no < 7) {
        pos.x = -240.0f + 160.0f * (no - 3);
        pos.z = -180.0f;
    }
    else if (no < 10) {
        pos.x = -160.0f + 160.0f * (no - 7);
        pos.z = 0.0f;
    }
    else if (no < 14) {
        pos.x = -240.0f + 160.0f * (no - 10);
        pos.z = 180.0f;
    }
    else {
        pos.x = -160.0f + 160.0f * (no - 14);
        pos.z = 360.0f;
    }
    if (team == 0) {
        ofs = -400.0f;
    }
    else {
        ofs = 400.0f;
    }
    pos.x += ofs;
    pos.y = 0.0f;
    return pos;
}

M743_ITEM *fn_1_6138(M743_WORK *work, s16 team, s16 no)
{
    M743_ITEM *item = fn_1_5E48(work);

    if (item == NULL) {
        return NULL;
    }
    {
        item->mode = 1;
        item->team = team;
        item->unkC = 0;
        item->unk18 = 0;
        item->unk30 = frandmod(300) + 30;
        item->unk1C = no;
        item->pos = fn_1_5EA4(team, no);
        item->pos.y = -50.0f;
        Hu3DModelPosSetV(item->model[0], &item->pos);
        Hu3DMotionSet(item->model[0], item->jointMot[2]);
        Hu3DMotionTimeSet(item->model[0], 15.0f);
        Hu3DModelAttrReset(item->model[0], 1);
        Hu3DModelAttrReset(item->model[0], 0x40000002);
        Hu3DModelAttrReset(item->model[0], 0x40000001);
        Hu3DModelAttrSet(item->model[0], 0x40000004);
        fn_1_7364(work, item);
    }
    return item;
}

void fn_1_6524(M743_WORK *work, s16 team, s16 no)
{
    M743_ITEM *item = fn_1_6138(work, team, no);

    Hu3DMotionTimeSet(item->model[0], 0.0f);
    item->unk18 = 15;
}

void fn_1_6930(M743_WORK *work, M743_ITEM *item)
{
    MgPlayerColDisable(item->actor);
    if (item->mode == 1) {
        Hu3DModelAttrReset(item->model[0], 0x40000001);
    }
    else {
        Hu3DMotionShiftSet(item->model[0], item->jointMot[2], 0.0f, 8.0f, 0);
    }
    Hu3DModelAttrReset(item->model[0], 0x40000004);
    item->mode = 4;
}

void fn_1_69C4(M743_WORK *work, M743_ITEM *item)
{
    if (item->mode == 1) {
        fn_1_6930(work, item);
    }
    else {
        Hu3DMotionSet(item->model[0], item->jointMot[5]);
        Hu3DModelAttrReset(item->model[0], 0x40000001);
        Hu3DModelAttrReset(item->model[0], 0x40000004);
    }
    item->unk18 = 30;
    item->mode = 3;
    fn_1_94C8(0x64C, item->model[0], 1);
}

void fn_1_6AB8(M743_WORK *work, M743_ITEM *item)
{
    Hu3DMotionTimeSet(item->model[2], 0.0f);
    Hu3DModelAttrReset(item->model[2], 1);
    Hu3DModelAttrReset(item->model[2], 0x40000002);
    Hu3DModelAttrReset(item->model[2], 0x40000001);
    Hu3DModelPosSet(item->model[2], item->pos.x, 1.0f + item->pos.y, item->pos.z);
}

M743_ITEM *fn_1_6B44(M743_WORK *work, s16 team, s16 no)
{
    M743_ITEM *item = fn_1_5E48(work);

    if (item == NULL) {
        return NULL;
    }
    {
        item->mode = 5;
        item->unkC = 1;
        item->team = team;
        item->unk18 = 0;
        item->unk1C = no;
        item->pos = fn_1_5EA4(team, no);
        item->pos.y = -50.0f;
        Hu3DModelPosSetV(item->model[1], &item->pos);
        Hu3DMotionTimeSet(item->model[1], 0.0f);
        Hu3DModelAttrSet(item->model[1], 0x40000002);
        Hu3DModelAttrReset(item->model[1], 1);
        fn_1_7364(work, item);
    }
    return item;
}

void fn_1_6EF0(M743_WORK *work, s16 team, s16 no)
{
    M743_ITEM *item = fn_1_6B44(work, team, no);

    item->unk18 = 15;
}

void fn_1_72A8(M743_WORK *work, M743_ITEM *item)
{
    MgPlayerColDisable(item->actor);
    item->mode == 5;
    item->mode = 8;
}

void fn_1_72F4(M743_WORK *work, M743_ITEM *item)
{
    MgPlayerColDisable(item->actor);
    Hu3DModelAttrReset(item->model[1], 0x40000002);
    Hu3DModelAttrReset(item->model[1], 0x40000001);
    item->mode = 7;
    item->unk18 = 6;
    fn_1_94C8(0x64D, item->model[1], 1);
}

void fn_1_7364(M743_WORK *work, M743_ITEM *item)
{
    MGACTOR_PARAM param;
    HuVecF pos;
    HuVecF rot;

    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = (item->unkC == 0) ? item->no + 8 : item->no + 42;
    param.type = 7;
    param.attr = 2;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    if (item->unkC == 0) {
        Hu3DModelPosGet(item->model[0], &pos);
        Hu3DModelRotGet(item->model[0], &rot);
        item->actor = MgActorCreate(&param, item->model[0]);
    }
    else {
        Hu3DModelPosGet(item->model[1], &pos);
        Hu3DModelRotGet(item->model[1], &rot);
        item->actor = MgActorCreate(&param, item->model[1]);
    }
    MgActorPosSet(item->actor, &pos);
    MgActorRotYSet(item->actor, rot.y);
    item->actor->gravity = 0.0f;
}

s16 lbl_1_data_124[5][2] = { { 6, 2 }, { 5, 2 }, { 4, 2 }, { 3, 1 }, { 3, 3 } };

void fn_1_748C(M743_WORK *work)
{
    s32 tbl[5] = { 0, 1, 2, 3, 4 };
    s32 i;
    s32 j;
    s32 sel;
    s32 idx;

    for (i = 0; i < 4; i++) {
        idx = frandmod(5 - i);
        sel = tbl[idx];
        work->roundCfg[i][0] = lbl_1_data_124[sel][0];
        work->roundCfg[i][1] = lbl_1_data_124[sel][1];
        for (j = idx; j < 4; j++) {
            tbl[j] = tbl[j + 1];
        }
    }
    sel = tbl[0];
    work->roundCfg[4][0] = lbl_1_data_124[sel][0];
    work->roundCfg[4][1] = lbl_1_data_124[sel][1];
}

void fn_1_75BC(M743_WORK *work, s32 round)
{
    s32 tbl[17] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    s32 i;
    s32 j;
    s32 idx;
    s32 num;

    num = 17;
    for (i = 0; i < 17; i++) {
        work->team[0].slot[i] = 0;
        work->team[1].slot[i] = 0;
    }
    work->team[0].unk7C = work->team[1].unk7C = 0;
    work->team[0].unk7A = work->team[1].unk7A = 0;
    for (i = 0; i < work->roundCfg[round][1]; i++) {
        idx = fn_1_778C(tbl, num);
        work->team[0].slot[idx] = -1;
        work->team[1].slot[idx] = -1;
        num--;
    }
    for (i = 0; i < work->roundCfg[round][0]; i++) {
        idx = fn_1_778C(tbl, num);
        work->team[0].slot[idx] = 1;
        work->team[1].slot[idx] = 1;
        num--;
    }
    for (i = 0; i < work->roundCfg[round][1]; i++) {
        for (j = 0; j < 3; j++) {
            idx = fn_1_778C(tbl, num);
            work->team[0].slot[idx] = i + 2;
            work->team[1].slot[idx] = i + 2;
            num--;
        }
    }
}

s32 fn_1_778C(s32 *tbl, s32 num)
{
    s32 i;
    s32 idx;
    s32 val;

    idx = frandmod(num);
    val = tbl[idx];
    for (i = idx; i < num - 1; i++) {
        tbl[i] = tbl[i + 1];
    }
    return val;
}
#pragma auto_inline reset

void fn_1_7804(M743_WORK *work, s16 team, s16 dir)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (work->team[team].slot[i] == dir) {
            if (dir < 0) {
                fn_1_6B44(work, team, i);
            }
            else {
                fn_1_6138(work, team, i);
                work->team[team].unk7C++;
            }
        }
    }
}

#pragma auto_inline on
void fn_1_78D0(M743_WORK *work)
{
    s32 i;

    for (i = 0; i < 34; i++) {
        if (work->item[i].mode == 2 || work->item[i].mode == 1) {
            fn_1_6930(work, &work->item[i]);
        }
        else if (work->item[i].mode == 6 || work->item[i].mode == 5) {
            fn_1_72A8(work, &work->item[i]);
        }
    }
}
#pragma auto_inline reset

void fn_1_7A70(M743_WORK *work)
{
    M743_ITEM *item;
    s32 i;
    HuVecF pos;
    float scale;

    for (i = 0; i < 34; i++) {
        item = &work->item[i];
        switch (item->mode) {
            case 0:
                break;
            case 1:
                item->pos.y = -50.0f + 50.0f * fn_1_8B34(item->unk18, 15);
                PSVECAdd(&work->team[item->team].ofs, &item->pos, &pos);
                MgActorPosSetRaw(item->actor, &pos);
                if (item->unk18 < 15) {
                    item->unk18++;
                }
                if (Hu3DMotionEndCheck(item->model[0]) == 1) {
                    item->mode = 2;
                    if (MgSeqModeGet() == 5) {
                        Hu3DMotionShiftSet(item->model[0], item->jointMot[0], 0.0f, 8.0f, 0x40000001);
                    }
                    else {
                        Hu3DMotionSet(item->model[0], item->jointMot[0]);
                    }
                    Hu3DModelAttrReset(item->model[0], 0x40000004);
                }
                break;
            case 4:
                item->pos.y = -50.0f + 50.0f * fn_1_8B34(item->unk18, 15);
                PSVECAdd(&work->team[item->team].ofs, &item->pos, &pos);
                Hu3DModelPosSetV(item->model[0], &pos);
                if (item->unk18 != 0) {
                    item->unk18--;
                }
                if (Hu3DMotionIDGet(item->model[0]) == item->jointMot[2] && Hu3DMotionEndCheck(item->model[0]) == 1) {
                    item->mode = 0;
                    item->team = -1;
                    Hu3DModelAttrSet(item->model[0], 1);
                }
                break;
            case 2:
                if (Hu3DMotionIDGet(item->model[0]) == item->jointMot[0]) {
                    if (item->unk30 != 0) {
                        item->unk30--;
                    }
                    else if (MgSeqModeGet() == 5) {
                        if (frandmod(2)) {
                            Hu3DMotionShiftSet(item->model[0], item->jointMot[3], 6.0f, 4.0f, 0x40000001);
                        }
                        else {
                            Hu3DMotionSet(item->model[0], item->jointMot[4]);
                            Hu3DMotionTimeSet(item->model[0], 0.0f);
                            Hu3DModelAttrSet(item->model[0], 0x40000001);
                        }
                        Hu3DModelAttrReset(item->model[0], 0x40000004);
                        item->unk30 = frandmod(60) + 30;
                    }
                }
                else if (item->unk30 == 0) {
                    Hu3DMotionShiftSet(item->model[0], item->jointMot[0], 0.0f, 8.0f, 0x40000001);
                    item->unk30 = frandmod(300) + 30;
                }
                else {
                    item->unk30--;
                }
                if (work->team[item->team].flag & 2) {
                    pos = item->pos;
                    pos.x += work->team[item->team].ofs.x;
                    pos.z += work->team[item->team].ofs.z;
                    MgActorPosSetRaw(item->actor, &pos);
                }
                break;
            case 3:
                item->pos.y = -50.0f + 50.0f * fn_1_8B34(item->unk18, 30);
                PSVECAdd(&work->team[item->team].ofs, &item->pos, &pos);
                Hu3DModelPosSetV(item->model[0], &pos);
                if (item->unk18 != 0) {
                    item->unk18--;
                }
                if (Hu3DMotionIDGet(item->model[0]) == item->jointMot[5] && Hu3DMotionEndCheck(item->model[0]) == 1) {
                    MgPlayerColDisable(item->actor);
                    item->mode = 0;
                    item->team = -1;
                    Hu3DModelAttrSet(item->model[0], 1);
                }
                break;
            case 5:
                item->pos.y = -180.0f + 180.0f * fn_1_8C3C(item->unk18, 15);
                PSVECAdd(&work->team[item->team].ofs, &item->pos, &pos);
                MgActorPosSetRaw(item->actor, &pos);
                scale = 0.5f + 0.5f * fn_1_8B34(item->unk18, 15);
                Hu3DModelScaleSet(item->model[1], scale, 1.0f, scale);
                if (item->unk18 < 15) {
                    item->unk18++;
                }
                else {
                    item->mode = 6;
                }
                break;
            case 6:
                if (work->team[item->team].flag & 2) {
                    pos = item->pos;
                    pos.x += work->team[item->team].ofs.x;
                    pos.z += work->team[item->team].ofs.z;
                    MgActorPosSetRaw(item->actor, &pos);
                }
                break;
            case 8:
                item->pos.y = -180.0f + 180.0f * fn_1_8B8C(item->unk18, 15);
                PSVECAdd(&work->team[item->team].ofs, &item->pos, &pos);
                Hu3DModelPosSetV(item->model[1], &pos);
                scale = 0.5f + 0.5f * fn_1_8B34(item->unk18, 15);
                Hu3DModelScaleSet(item->model[1], scale, 1.0f, scale);
                if (item->unk18 != 0) {
                    item->unk18--;
                }
                else {
                    item->mode = 0;
                    Hu3DModelAttrSet(item->model[1], 1);
                }
                break;
            case 7:
                if (work->team[item->team].flag & 2) {
                    pos = item->pos;
                    pos.x += work->team[item->team].ofs.x;
                    pos.z += work->team[item->team].ofs.z;
                    Hu3DModelPosSetV(item->model[1], &pos);
                }
                if (item->unk18 == 0) {
                    item->mode = 0;
                    Hu3DModelAttrSet(item->model[1], 1);
                    Hu3DModelTPLvlSet(item->model[1], 1.0f);
                }
                else {
                    scale = fn_1_8B34(item->unk18, 6);
                    Hu3DModelTPLvlSet(item->model[1], scale);
                    item->unk18--;
                }
                break;
        }
    }
}

void fn_1_8210(float *time, HuVecF *pos, HuVecF *out, s32 num)
{
    s32 i;
    float *diff;
    HuVecF *work;
    HuVecF tmp;

    diff = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(float), HU_MEMNUM_OVL);
    work = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(HuVecF), HU_MEMNUM_OVL);
    out[0].x = 0.0f;
    out[0].y = 0.0f;
    out[0].z = 0.0f;
    out[num - 1].x = 0.0f;
    out[num - 1].y = 0.0f;
    out[num - 1].z = 0.0f;
    for (i = 0; i < num - 1; i++) {
        diff[i] = time[i + 1] - time[i];
        work[i + 1].x = (pos[i + 1].x - pos[i].x) / diff[i];
        work[i + 1].y = (pos[i + 1].y - pos[i].y) / diff[i];
        work[i + 1].z = (pos[i + 1].z - pos[i].z) / diff[i];
    }
    out[1].x = work[2].x - work[1].x - diff[0] * out[0].x;
    out[1].y = work[2].y - work[1].y - diff[0] * out[0].y;
    out[1].z = work[2].z - work[1].z - diff[0] * out[0].z;
    work[1].x = 2.0f * (time[2] - time[0]);
    work[1].y = 2.0f * (time[2] - time[0]);
    work[1].z = 2.0f * (time[2] - time[0]);
    for (i = 1; i < num - 2; i++) {
        tmp.x = diff[i] / work[i].x;
        tmp.y = diff[i] / work[i].y;
        tmp.z = diff[i] / work[i].z;
        out[i + 1].x = work[i + 2].x - work[i + 1].x - tmp.x * out[i].x;
        out[i + 1].y = work[i + 2].y - work[i + 1].y - tmp.y * out[i].y;
        out[i + 1].z = work[i + 2].z - work[i + 1].z - tmp.z * out[i].z;
        work[i + 1].x = 2.0f * (time[i + 2] - time[i]) - tmp.x * diff[i];
        work[i + 1].y = 2.0f * (time[i + 2] - time[i]) - tmp.y * diff[i];
        work[i + 1].z = 2.0f * (time[i + 2] - time[i]) - tmp.z * diff[i];
    }
    out[num - 2].x -= diff[num - 2] * out[num - 1].x;
    out[num - 2].y -= diff[num - 2] * out[num - 1].y;
    out[num - 2].z -= diff[num - 2] * out[num - 1].z;
    for (i = num - 2; i > 0; i--) {
        out[i].x = (out[i].x - diff[i] * out[i + 1].x) / work[i].x;
        out[i].y = (out[i].y - diff[i] * out[i + 1].y) / work[i].y;
        out[i].z = (out[i].z - diff[i] * out[i + 1].z) / work[i].z;
    }
    HuMemDirectFree(work);
    HuMemDirectFree(diff);
}

HuVecF fn_1_883C(float t, float *time, HuVecF *pos, HuVecF *coef, s32 num)
{
    HuVecF ret;
    float h;
    float dt;
    s32 lo;
    s32 hi;
    s32 mid;

    lo = 0;
    hi = num - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (time[mid] < t) {
            lo = mid + 1;
        }
        else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    h = time[lo + 1] - time[lo];
    dt = t - time[lo];
    ret.x = pos[lo].x + dt * (dt * (3.0f * coef[lo].x + dt * (coef[lo + 1].x - coef[lo].x) / h) + ((pos[lo + 1].x - pos[lo].x) / h - h * (2.0f * coef[lo].x + coef[lo + 1].x)));
    ret.y = pos[lo].y + dt * (dt * (3.0f * coef[lo].y + dt * (coef[lo + 1].y - coef[lo].y) / h) + ((pos[lo + 1].y - pos[lo].y) / h - h * (2.0f * coef[lo].y + coef[lo + 1].y)));
    ret.z = pos[lo].z + dt * (dt * (3.0f * coef[lo].z + dt * (coef[lo + 1].z - coef[lo].z) / h) + ((pos[lo + 1].z - pos[lo].z) / h - h * (2.0f * coef[lo].z + coef[lo + 1].z)));
    return ret;
}

float fn_1_8B34(s32 time, s32 max)
{
    return (float)time / max;
}

float fn_1_8B8C(s32 time, s32 max)
{
    return 1.0 - cos(M_PI * (0.5f * time) / max);
}

float fn_1_8C3C(s32 time, s32 max)
{
    return sin(M_PI * (0.5f * time) / max);
}

float fn_1_8CDC(s32 time, s32 max)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * time / max));
}

HuVecF fn_1_8D9C(float t, HuVecF *a, HuVecF *b)
{
    HuVecF ret;

    ret.x = a->x + t * (b->x - a->x);
    ret.y = a->y + t * (b->y - a->y);
    ret.z = a->z + t * (b->z - a->z);
    return ret;
}

void fn_1_8E14(M743_WORK *work)
{
    HuVecF pos;

    fontcolor = 3;
    if (HuPadTrigL[3] == 0) {
        work->cam.rot.x -= HuPadStkY[3] / 56.0f;
        work->cam.rot.y += HuPadStkX[3] / 56.0f;
        print8(16, 60, 1.5f, "RotX (L-stk) : %.1f", work->cam.rot.x);
        print8(16, 75, 1.5f, "RotY (L-stk) : %.1f", work->cam.rot.y);
    }
    else {
        work->cam.center.x += HuPadStkX[3] / 56.0f;
        work->cam.center.z -= HuPadStkY[3] / 56.0f;
        if (HuPadBtn[3] & PAD_BUTTON_Y) {
            work->cam.center.y += 1.0f;
        }
        if (HuPadBtn[3] & PAD_BUTTON_X) {
            work->cam.center.y -= 1.0f;
        }
        print8(16, 60, 1.5f, "PosX (L-trg+L-stkLR) : %.1f", work->cam.center.x);
        print8(16, 75, 1.5f, "PosZ (L-trg+L-stkUD) : %.1f", work->cam.center.z);
        print8(16, 90, 1.5f, "PosY (L-trg+Y/X-btn) : %.1f", work->cam.center.y);
    }
    work->cam.zoom -= 10.0 * (HuPadSubStkY[3] / 44.0f);
    omCameraViewSetMulti(HU3D_CAM0, &work->cam);
    print8(16, 105, 1.5f, "Zoom (C-stk) : %.1f", work->cam.zoom);
    pos.x = work->cam.center.x + work->cam.zoom * (sin(M_PI * work->cam.rot.y / 180.0) * cos(M_PI * work->cam.rot.x / 180.0));
    pos.y = work->cam.center.y + work->cam.zoom * -sin(M_PI * work->cam.rot.x / 180.0);
    pos.z = work->cam.center.z + work->cam.zoom * (cos(M_PI * work->cam.rot.y / 180.0) * cos(M_PI * work->cam.rot.x / 180.0));
    fontcolor = 15;
    print8(16, 140, 1.5f, "CamPosX : %.1f", pos.x);
    print8(16, 155, 1.5f, "CamPosY : %.1f", pos.y);
    print8(16, 170, 1.5f, "CamPosZ : %.1f", pos.z);
    pos.z -= 100.0f;
}

s32 fn_1_9338(s32 seNo, s16 mdlId, s16 camNo)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float x;
    s32 seId;
    s32 panMin = 48;
    s32 pan;
    s32 panMax = 80;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    return seId;
}

s32 fn_1_94C8(s32 seNo, s16 mdlId, s16 camNo)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float scale;
    float x;
    s32 panMin = 48;
    s32 seId;
    s32 volMin;
    s32 pan;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    volMin = 104;
    volMax = 127;
    scale = 1200.0f / (volMax - volMin);
    z = 400.0f + pos.z;
    if (z < 0.0f) {
        z = 0.0f;
    }
    else if (z > 1200.0f) {
        z = 1200.0f;
    }
    vol = volMin + (s32)(z / scale);
    HuAudFXVolSet(seId, vol);
    return seId;
}

void fn_1_9710(M743_WORK *work)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float panScale;
    float volScale;
    float x;
    s32 i;
    s32 pan;
    s32 panMin = 48;
    s32 volMin;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    panScale = 576.0f / (panMax - panMin);
    volMin = 104;
    volMax = 127;
    volScale = 1200.0f / (volMax - volMin);
    for (i = 0; i < 4; i++) {
        pos = Hu3DData[work->info[i].model].pos;
        Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2d);
        pos2d.x = (pos2d.x < 0.0f) ? 0.0f : pos2d.x;
        pos2d.x = (pos2d.x > 576.0f) ? 576.0f : pos2d.x;
        pos2d.y = (pos2d.y < 0.0f) ? 0.0f : pos2d.y;
        pos2d.y = (pos2d.y > 480.0f) ? 480.0f : pos2d.y;
        x = pos2d.x;
        pan = panMin + (s32)(x / panScale);
        CharModelVoicePanSet(work->info[i].charNo, pan);
        z = 400.0f + pos.z;
        if (z < 0.0f) {
            z = 0.0f;
        }
        else if (z > 1200.0f) {
            z = 1200.0f;
        }
        vol = volMin + (s32)(z / volScale);
        CharModelVoiceVolSet(work->info[i].charNo, vol);
    }
}
