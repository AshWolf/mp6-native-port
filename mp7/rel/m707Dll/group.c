#include "REL/m707Dll.h"

void fn_1_56C8(OMOBJ *obj);

void fn_1_5540(OMOBJ *obj)
{
    M707_GRP_WORK *grp = obj->data;
    M707_BALL *ballTbl = lbl_1_bss_1D8[0]->data;
    s32 grpNo = grp->grpNo;
    s32 num = 0;
    s32 i;
    M707_PLAYER *player;
    M707_BALL *src;

    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_1E0[i]->data;
        if (player->grpNo == grpNo) {
            grp->player[num++] = player;
        }
    }
    grp->unk10 = HuMemDirectMallocNum(HEAP_HEAP, 8 * sizeof(M707_BALL), HU_MEMNUM_OVL);
    for (i = 0; i < 8; i++) {
        if (i < 4) {
            src = &ballTbl[0];
        }
        else {
            src = &ballTbl[1];
        }
        grp->unk10[i].mdl = Hu3DModelLink(src->mdl);
        grp->unk10[i].side = src->side;
        grp->unk10[i].time = grp->unk10[i].maxTime = 0;
        grp->unk10[i].mode = 0;
        Hu3DModelCameraSet(grp->unk10[i].mdl, 1 << grpNo);
    }
    grp->unk14 = 0;
    grp->unk4 = 0;
    grp->unk18 = 30;
    grp->unk1C = grp->unk18 / 2;
    obj->objFunc = fn_1_56C8;
}

void fn_1_5A7C(OMOBJ *obj);

void fn_1_56C8(OMOBJ *obj)
{
    M707_GRP_WORK *grp = obj->data;
    M707_BALL *ballTbl = lbl_1_bss_1D8[0]->data;
    M707_BALL *ball = &grp->unk10[grp->unk14];
    M707_PLAYER *player1 = grp->player[0];
    s32 i;
    M707_PLAYER *player2 = grp->player[1];
    s32 n;

    lbl_1_bss_8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (grp->unk4 < 2) {
        if (ball->side == 0) {
            if (lbl_1_bss_8 == 2 && lbl_1_bss_0 >= 60) {
                switch (ball->mode) {
                    case 0:
                        fn_1_39A0(ball, 1);
                        break;
                    case 1:
                        if (ball->time == ball->maxTime) {
                            fn_1_45AC(player1, 1);
                        }
                        else if (ball->time == 1) {
                            fn_1_2974(0, player1->grpNo, 1);
                            M707_SE_ADD(10, 0.0f, 0.0f);
                        }
                        break;
                    case 2:
                        if (player1->unk48) {
                            fn_1_5018(player1, ball);
                        }
                        break;
                    case 8:
                        if (grp->unk14 == 0) {
                            grp->unk14 = 4;
                        }
                        grp->unk4 = 1;
                        break;
                }
            }
        }
        else {
            switch (ball->mode) {
                case 0:
                    fn_1_39A0(ball, 1);
                    break;
                case 1:
                    if (ball->time == ball->maxTime) {
                        fn_1_45AC(player2, 1);
                    }
                    else if (ball->time == 1) {
                        fn_1_2974(0, player1->grpNo, 1);
                        M707_SE_ADD(10, 0.0f, 0.0f);
                    }
                    break;
                case 2:
                    if (player2->unk48) {
                        fn_1_5018(player2, ball);
                    }
                    break;
                case 8:
                    n = 4;
                    if (grp->unk14 >= n) {
                        grp->unk14 -= n;
                    }
                    grp->unk14 = (grp->unk14 + 1) & 3;
                    if (frandmod(2) == 1) {
                        grp->unk14 += n;
                    }
                    grp->unk4 = 2;
                    break;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        fn_1_3028(&grp->unk10[i]);
    }
    if (lbl_1_bss_8 == 5) {
        grp->unk4 = 0;
        obj->objFunc = fn_1_5A7C;
    }
}

void fn_1_5A7C(OMOBJ *obj)
{
    M707_GRP_WORK *grp = obj->data;
    M707_BALL *ballTbl = lbl_1_bss_1D8[0]->data;
    M707_BALL *ball = &grp->unk10[grp->unk14];
    M707_PLAYER *player1;
    M707_PLAYER *player2;
    s32 i;
    s32 n;

    lbl_1_bss_8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    player1 = grp->player[0];
    player2 = grp->player[1];
    switch (ball->mode) {
        case 0:
            if (lbl_1_bss_8 < 6) {
                fn_1_39A0(ball, 1);
            }
            break;
        case 1:
            if (ball->time == 1) {
                fn_1_2974(0, player1->grpNo, 1);
                M707_SE_ADD(grp->grpNo + 1, 0.0f, 0.0f);
            }
            break;
        case 2:
            fn_1_52B4(player1, ball->side);
            fn_1_52B4(player2, ball->side);
            if (player1->unk48 || player2->unk48) {
                if (player1->unk48 && player2->unk48) {
                    fn_1_5018((frandmod(2) == 0) ? player1 : player2, ball);
                }
                else if (player1->unk48) {
                    fn_1_5018(player1, ball);
                }
                else {
                    fn_1_5018(player2, ball);
                }
            }
            break;
        case 8:
            n = 4;
            if (grp->unk4 < 99) {
                grp->unk4++;
                player1->score = player2->score = grp->unk4;
            }
            if (grp->unk4 <= 99) {
                MgScoreValueIntSet(lbl_1_bss_198[grp->grpNo], grp->unk4);
            }
            else {
                MgScoreValueIntSet(lbl_1_bss_198[grp->grpNo], 99);
            }
            if (grp->unk14 >= n) {
                grp->unk14 -= n;
            }
            grp->unk14 = (grp->unk14 + 1) & 3;
            if (frandmod(grp->unk18) < grp->unk1C || (grp->unk18 == 0 && grp->unk1C == 0 && frandf() < 0.5)) {
                grp->unk1C -= (grp->unk1C >= 1) ? 1 : 0;
                grp->unk18 -= (grp->unk18 >= 1) ? 1 : 0;
            }
            else {
                grp->unk14 += n;
                grp->unk18 -= (grp->unk18 >= 1) ? 1 : 0;
            }
            break;
    }
    for (i = 0; i < 8; i++) {
        fn_1_3028(&grp->unk10[i]);
    }
}

void fn_1_5E70(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_200[i] = omAddObjEx(lbl_1_bss_170, 103, 0, 0, -1, fn_1_5540);
        lbl_1_bss_200[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_GRP_WORK), HU_MEMNUM_OVL);
        ((M707_GRP_WORK *)lbl_1_bss_200[i]->data)->grpNo = i;
    }
}
