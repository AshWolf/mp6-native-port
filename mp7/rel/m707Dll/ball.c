#include "REL/m707Dll.h"

HuVecF lbl_1_data_80 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_8C[2] = { { -270.0f, 500.0f, -100.0f }, { 270.0f, 500.0f, -100.0f } };
HuVecF lbl_1_data_A4[2] = { { -270.0f, 210.0f, -130.0f }, { 270.0f, 210.0f, -130.0f } };
float lbl_1_data_BC = 70.0f;

void fn_1_3028(M707_BALL *ball)
{
    float theta;
    float t1;
    float t8;
    float phi;
    float dy1;
    float ang1;
    float ang2;
    float t3;
    float dy3;
    float t10;
    HuVecF pos1;
    HuVecF cur1;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF cur3;

    lbl_1_bss_8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    switch (ball->mode) {
        case 0:
            Hu3DModelPosSetV(ball->mdl, &lbl_1_data_80);
            Hu3DModelAttrSet(ball->mdl, HU3D_ATTR_DISPOFF);
            ball->unk58 = 0;
            ball->unk5A = 10;
            ball->rot.x = ball->rot.y = ball->rot.z = 0.0f;
            Hu3DModelRotSetV(ball->mdl, &ball->rot);
            break;
        case 1:
            if (lbl_1_bss_8 == 2 || lbl_1_bss_8 == 5 || lbl_1_bss_8 == 6) {
                fn_1_2E98(&pos1);
                pos1.y -= 25.0f;
                if (ball->time >= ball->maxTime) {
                    ball->time = 0;
                    ball->mode = 2;
                    Hu3DModelPosSetV(ball->mdl, &pos1);
                    Hu3DModelRotSet(ball->mdl, 0.0f, 0.0f, 0.0f);
                }
                else {
                    t1 = (float)ball->time / ball->maxTime;
                    dy1 = pos1.y - lbl_1_data_80.y;
                    Hu3DModelAttrReset(ball->mdl, HU3D_ATTR_DISPOFF);
                    Hu3DModelPosGet(ball->mdl, &cur1);
                    cur1.y = lbl_1_data_80.y + dy1 * (1.0 - cos(M_PI / 2 * t1));
                    Hu3DModelPosSetV(ball->mdl, &cur1);
                    if (ball->side == 0) {
                        ang1 = 360.0 * t1;
                        ball->rot.x = ball->rot.z = 0.0f;
                        ball->rot.y = ang1;
                        Hu3DModelRotSetV(ball->mdl, &ball->rot);
                    }
                    else {
                        ang2 = 360.0 * t1;
                        ball->rot.x = ball->rot.z = 0.0f;
                        ball->rot.y = ang2;
                        Hu3DModelRotSetV(ball->mdl, &ball->rot);
                    }
                    ball->time++;
                }
            }
            break;
        case 2:
            fn_1_2E98(&pos2);
            pos2.y -= 25.0f;
            Hu3DModelPosSetV(ball->mdl, &pos2);
            if (lbl_1_bss_8 >= 6 && lbl_1_bss_0 >= 30 && fn_1_2F10() == 3) {
                fn_1_39A0(ball, 3);
            }
            break;
        case 3:
            fn_1_2E98(&pos3);
            pos3.y -= 25.0f;
            if (ball->time >= ball->maxTime) {
                ball->time = 0;
                ball->mode = 4;
                Hu3DModelPosSetV(ball->mdl, &lbl_1_data_80);
                Hu3DModelRotSet(ball->mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(ball->mdl, HU3D_ATTR_DISPOFF);
            }
            else {
                t3 = (float)ball->time / ball->maxTime;
                dy3 = pos3.y - lbl_1_data_80.y;
                Hu3DModelAttrReset(ball->mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelPosGet(ball->mdl, &cur3);
                cur3.y = lbl_1_data_80.y + dy3 * cos(M_PI / 2 * t3);
                Hu3DModelPosSetV(ball->mdl, &cur3);
                ball->time++;
            }
            break;
        case 5: {
            HuVecF pos5 = { 0.0f, 0.0f, 0.0f };
            Hu3DModelPosSetV(ball->mdl, &pos5);
            break;
        }
        case 8:
            if (ball->time >= ball->maxTime) {
                ball->time = 0;
                ball->mode = 9;
            }
            else {
                HuVecF dist;
                HuVecF pos8;
                t8 = (float)ball->time / ball->maxTime;
                dist.x = lbl_1_data_8C[ball->side].x - ball->pos.x;
                dist.y = lbl_1_data_8C[ball->side].y - ball->pos.y;
                dist.z = lbl_1_data_8C[ball->side].z - ball->pos.z;
                pos8.x = ball->pos.x + dist.x * sin(M_PI / 2 * t8);
                pos8.y = ball->pos.y + dist.y * sin(M_PI / 2 * t8);
                pos8.z = ball->pos.z + dist.z * sin(M_PI / 2 * t8);
                Hu3DModelPosSetV(ball->mdl, &pos8);
                ball->time++;
            }
            break;
        case 9:
            Hu3DModelMtxSet(ball->mdl, &ball->mtx);
            fn_1_39A0(ball, 10);
            break;
        case 10:
            if (ball->time >= ball->maxTime) {
                ball->time = 0;
                fn_1_39A0(ball, 0);
            }
            else {
                t10 = (float)ball->time / ball->maxTime;
                {
                    HuVecF pos10;
                    HuVecF rot10 = { 0.0f, 0.0f, 0.0f };
                    phi = 1.5707964f;
                    theta = M_PI * (2.0f * t10);
                    if (ball->side == 0) {
                        theta = theta - M_PI / 2;
                    }
                    else {
                        theta = 2 * M_PI - theta;
                        theta += M_PI / 2;
                    }
                    pos10.x = lbl_1_data_BC * sin(phi) * sin(theta);
                    pos10.y = lbl_1_data_BC * cos(phi);
                    pos10.z = lbl_1_data_BC * sin(phi) * cos(theta);
                    pos10.x = pos10.x + lbl_1_data_A4[ball->side].x;
                    pos10.y = pos10.y + lbl_1_data_A4[ball->side].y;
                    pos10.z = pos10.z + lbl_1_data_A4[ball->side].z;
                    Hu3DModelPosSetV(ball->mdl, &pos10);
                    rot10.y = 57.29578f * (2.0f * theta);
                    Hu3DModelRotSetV(ball->mdl, &rot10);
                    ball->time++;
                }
            }
            break;
    }
}

void fn_1_39A0(M707_BALL *ball, s32 mode)
{
    switch (mode) {
        case 1:
            ball->time = 0;
            ball->maxTime = 10;
            break;
        case 3:
            ball->time = 0;
            ball->maxTime = 10;
            break;
        case 8:
            ball->time = 1;
            ball->maxTime = 30;
            break;
        case 10:
            ball->time = 0;
            ball->maxTime = 60;
            break;
    }
    ball->mode = mode;
}

void fn_1_3A14(M707_BALL *ball, Mtx mtx)
{
    Mtx temp;

    ball->pos.x = mtx[0][3];
    ball->pos.y = mtx[1][3];
    ball->pos.z = mtx[2][3];
    Hu3DModelMtxGet(ball->mdl, &ball->mtx);
    PSMTXCopy(mtx, temp);
    temp[0][3] = 0.0f;
    temp[1][3] = 0.0f;
    temp[2][3] = 0.0f;
    Hu3DModelMtxSet(ball->mdl, &temp);
    ball->time = 1;
    ball->maxTime = 30;
    ball->mode = 8;
}

void fn_1_3ACC(void)
{
    M707_BALL *ball0;
    M707_BALL *ball1;
    M707_BALL *work;

    lbl_1_bss_1D8[0] = omAddObjEx(lbl_1_bss_170, 101, 0, 0, -1, fn_1_301C);
    lbl_1_bss_1D8[0]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_BALL) * 2, HU_MEMNUM_OVL);
    work = lbl_1_bss_1D8[0]->data;
    ball0 = &work[0];
    ball1 = &work[1];
    ball0->side = 0;
    ball1->side = 1;
    ball0->mdl = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 1));
    ball1->mdl = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 2));
    Hu3DModelLayerSet(ball0->mdl, 0);
    Hu3DModelLayerSet(ball1->mdl, 0);
    Hu3DModelPosSetV(ball0->mdl, &lbl_1_data_80);
    Hu3DModelPosSetV(ball1->mdl, &lbl_1_data_80);
    Hu3DModelAttrSet(ball0->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(ball1->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(ball0->mdl, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(ball1->mdl, HU3D_MOTATTR_PAUSE);
    ball0->motFlag = 0;
    ball1->motFlag = 0;
    fn_1_3C88(ball0, 1);
    fn_1_3C88(ball1, 1);
    ball0->time = ball0->maxTime = 0;
    ball1->time = ball1->maxTime = 0;
    ball0->mode = ball1->mode = 0;
    Hu3DModelMtxGet(ball0->mdl, &ball0->mtx);
    Hu3DModelMtxGet(ball1->mdl, &ball1->mtx);
}

void fn_1_3C88(M707_BALL *ball, s32 flag)
{
    if (ball->motFlag != flag) {
        if (ball->motFlag == 0) {
            ball->motFlag = 1;
            Hu3DMotionTimeSet(ball->mdl, 0.0f);
        }
        else {
            ball->motFlag = 0;
            Hu3DMotionTimeSet(ball->mdl, Hu3DMotionMaxTimeGet(ball->mdl));
        }
    }
}
