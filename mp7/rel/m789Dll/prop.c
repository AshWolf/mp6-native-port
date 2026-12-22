#include "REL/nomath.h"
#include "REL/m789Dll.h"

s16 fn_1_5540(HU3D_MODELID modelId);

HuVecF lbl_1_data_A50 = { 0.0f, 1000.0f, 0.0f };
s32 lbl_1_data_A5C[2] = { MP7_DATANUM(0xA70003), MP7_DATANUM(0xA70004) };
float lbl_1_data_A64 = 0.6f;

void fn_1_5950(OMOBJ *obj);
void fn_1_5990(OMOBJ *obj);
void fn_1_5C24(M789_PROP *work, s32 no);
s32 fn_1_5E38(M789_PROP *work);
void fn_1_5F00(M789_PROP *work);
s32 fn_1_6220(M789_PROP *work);
void fn_1_6308(M789_PROP *work);

void fn_1_5738(void)
{
    M789_PROP *work;
    s32 i;

    lbl_1_bss_268 = omAddObjEx(lbl_1_bss_54, 102, 0, 0, -1, fn_1_5950);
    lbl_1_bss_268->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M789_PROP), HU_MEMNUM_OVL);
    work = lbl_1_bss_268->data;
    work->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA70002), HU_MEMNUM_OVL, HEAP_MODEL));
    work->pos = lbl_1_data_A50;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    Hu3DModelPosSetV(work->mdl[0], &work->pos);
    Hu3DModelRotSetV(work->mdl[0], &work->rot);
    Hu3DModelScaleSet(work->mdl[0], lbl_1_data_A64, lbl_1_data_A64, lbl_1_data_A64);
    for (i = 0; i < 2; i++) {
        work->mot[i] = Hu3DJointMotion(work->mdl[0], HuDataSelHeapReadNum(lbl_1_data_A5C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    work->mode = 0;
    Hu3DModelAttrSet(work->mdl[0], HU3D_MOTATTR_LOOP);
    work->mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA70006), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(work->mdl[0], "itemhook_C", work->mdl[1]);
    Hu3DModelAttrSet(work->mdl[1], HU3D_MOTATTR_LOOP);
    work->mdl[2] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA70005), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSetV(work->mdl[2], &work->pos);
    Hu3DModelAttrSet(work->mdl[2], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->mdl[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work->mdl[2], HU3D_MOTATTR_LOOP);
    fn_1_5540(work->mdl[0]);
}

void fn_1_5950(OMOBJ *obj)
{
    M789_PROP *work = obj->data;
    work->time = 0;
    work->maxTime = 240;
    work->bzTime = work->bzMax = 0;
    work->bzF = 0;
    work->rotF = 0;
    work->unkA0 = work->unkA2 = work->unkA4 = 0;
    obj->objFunc = fn_1_5990;
}

void fn_1_5990(OMOBJ *obj)
{
    M789_PROP *work;
    s32 mode;
    u32 frame;

    work = obj->data;
    mode = MgSeqModeGet();
    frame = MgSeqFrameNoGet();
    if (fn_1_6220(work)) {
        fn_1_6308(work);
    }
    if (fn_1_5E38(work)) {
        fn_1_5F00(work);
    }
    switch (work->mode) {
        case 0:
            Hu3DModelAttrReset(work->mdl[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->mdl[1], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(work->mdl[1], 1.0f);
            Hu3DModelScaleSet(work->mdl[1], 1.0f, 1.0f, 1.0f);
            fn_1_5C24(work, 0);
            break;
        case 1:
            fn_1_5C24(work, 1);
            Hu3DMotionSpeedSet(work->mdl[1], 1.25f);
            Hu3DModelScaleSet(work->mdl[1], 1.0 / lbl_1_data_A64, 1.0 / lbl_1_data_A64, 1.0 / lbl_1_data_A64);
            break;
        case 2:
            if (work->time == 0) {
                Hu3DModelAttrSet(work->mdl[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->mdl[1], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(work->mdl[2], 0.0f);
                Hu3DModelAttrReset(work->mdl[2], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(work->mdl[2], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(work->mdl[0], &work->pos);
                Hu3DModelPosSetV(work->mdl[2], &work->pos);
                if (lbl_1_bss_4C == 0 && lbl_1_bss_8->unk90 != 3 && lbl_1_bss_8->unk90 != 4) {
                    Hu3DModelScaleSet(work->mdl[2], 1.4f, 1.4f, 1.4f);
                }
                else {
                    Hu3DModelScaleSet(work->mdl[2], 1.0f, 1.0f, 1.0f);
                }
                if (work->pos.z >= 0.0) {
                    Hu3DModelAttrSet(work->mdl[2], HU3D_ATTR_ZCMP_OFF);
                }
                else {
                    Hu3DModelAttrReset(work->mdl[2], HU3D_ATTR_ZCMP_OFF);
                }
            }
            else if (work->time >= work->maxTime) {
                Hu3DModelAttrSet(work->mdl[2], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(work->mdl[2], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(work->mdl[2], 0.0f);
            }
            work->time++;
            break;
    }
}

void fn_1_5C24(M789_PROP *work, s32 no)
{
    if (work->curMot != work->mot[no]) {
        work->curMot = work->mot[no];
        Hu3DMotionSet(work->mdl[0], work->curMot);
    }
}

void fn_1_5C6C(M789_PROP *work, s32 no)
{
    if (work->curMot != work->mot[no]) {
        work->curMot = work->mot[no];
        Hu3DMotionShiftSet(work->mdl[0], work->curMot, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_5CD4(M789_PROP *work, HuVecF *target)
{
    Mtx mtx;
    Mtx rotMtx;
    HuVecF dir;
    float angle;

    work->target = *target;
    work->rotF = 1;
    work->rotTime = 0;
    work->rotMax = 30;
    PSMTXCopy(Hu3DData[work->mdl[0]].mtx, mtx);
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    C_QUATMtx(&work->quatStart, mtx);
    PSVECSubtract(&work->target, &work->pos, &dir);
    dir.y = 0.0f;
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
    mtxRot(rotMtx, 0.0f, (180.0 / M_PI) * angle, 0.0f);
    C_QUATMtx(&work->quatEnd, rotMtx);
}

s32 fn_1_5E38(M789_PROP *work)
{
    Quaternion quat;
    Mtx mtx;

    if (!work->rotF) {
        return 1;
    }
    if (work->rotTime > work->rotMax) {
        return 1;
    }
    C_QUATSlerp(&work->quatStart, &work->quatEnd, &quat, (float)work->rotTime / work->rotMax);
    PSMTXQuat(mtx, &quat);
    Hu3DModelMtxSet(work->mdl[0], (Mtx *)mtx);
    work->rotTime++;
    return 0;
}

void fn_1_5F00(M789_PROP *work)
{
    work->rotF = 0;
}

void fn_1_5F0C(M789_PROP *work, s32 mode)
{
    if (work->mode == mode) {
        return;
    }
    switch (mode) {
        case 0:
            work->time = 0;
            work->maxTime = 0;
            M789_SE_ADD(2, work->pos.x, work->pos.z);
            break;
        case 1:
            work->time = 0;
            work->maxTime = 0;
            M789_SE_ADD(2, work->pos.x, work->pos.z);
            break;
        case 2:
            work->time = 0;
            work->maxTime = 60;
            M789_SE_ADD(5, work->pos.x, work->pos.z);
            Hu3DModelObjPosGet(lbl_1_bss_8->mdl, CharModelItemHookGet(lbl_1_bss_8->charNo, 4, 0), &work->pos);
            break;
    }
    work->mode = mode;
}

void fn_1_60AC(M789_PROP *work, HuVecF *start, HuVecF *end, s32 time)
{
    HuVecF ofs;
    HuVecF dir;
    float mag;

    work->end = *end;
    work->bezier[0] = *start;
    work->bezier[3] = work->end;
    PSVECSubtract(&work->bezier[3], &work->bezier[0], &dir);
    mag = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &ofs, mag / 3.0);
    PSVECAdd(&work->bezier[0], &ofs, &work->bezier[1]);
    work->bezier[1].y += 200.0;
    PSVECScale(&dir, &ofs, 2.0 * mag / 3.0);
    PSVECAdd(&work->bezier[0], &ofs, &work->bezier[2]);
    work->bezier[2].y += 200.0;
    work->bzTime = 1;
    work->bzMax = time + 1;
    work->bzF = 1;
}

s32 fn_1_6220(M789_PROP *work)
{
    HuVecF pos;

    if (!work->bzF) {
        return 1;
    }
    if (work->bzTime > work->bzMax) {
        return 1;
    }
    fn_1_A0(&work->bezier[0], &work->bezier[1], &work->bezier[2], &work->bezier[3], (float)work->bzTime / work->bzMax, &pos);
    work->pos = pos;
    Hu3DModelPosSetV(work->mdl[0], &pos);
    Hu3DModelPosSetV(work->mdl[2], &pos);
    work->bzTime++;
    return 0;
}

void fn_1_6308(M789_PROP *work)
{
    work->bzF = 0;
}
