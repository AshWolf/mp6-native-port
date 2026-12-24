#include "REL/nomath.h"
#include "REL/m710Dll.h"

typedef struct M710_SUB_s {
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;
    HU3D_MOTIONID motIdCur;
    HU3D_MODELID mdlId2;
    HuVecF pos;
    HuVecF dir;
    HuVecF rot;
    HuVecF pos2;
    HuVecF start;
    HuVecF end;
    s16 time;
    s16 maxTime;
    s32 mode;
    HU3D_PARMANID parManId;
} M710_SUB;

HuVecF lbl_1_data_3B0 = { 1150.0f, 0.0f, -1400.0f };
HuVecF lbl_1_data_3BC = { -1150.0f, 0.0f, -1400.0f };
HU3D_PARMAN_PARAM lbl_1_data_3C8 = { 10, 0, 0.5f, 30.0f, 30.0f, { 0.0f, -0.5f, 0.0f }, 2.5f, 0.8f, 12.5f, 0.95f, 1,
    { { 255, 255, 255, 128 } }, { { 128, 128, 128, 0 } } };

void fn_1_6634(OMOBJ *obj)
{
    M710_SUB *work = obj->data;

    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x59000C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(work->mdlId);
    work->motId = Hu3DJointMotion(work->mdlId, HuDataSelHeapReadNum(MP7_DATANUM(0x59000E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->mdlId, work->motId);
    work->motIdCur = work->motId;
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->pos = lbl_1_data_3B0;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    work->mode = 1;
    work->mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x59000D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(work->mdlId2);
    Hu3DModelObjPosGet(work->mdlId, "g002m2-itemhook-c", &work->pos2);
    work->pos2.y += 90.0;
    Hu3DModelRotSet(work->mdlId2, -20.0f, 0.0f, 0.0f);
    Hu3DModelPosSetV(work->mdlId2, &work->pos2);
    work->time = work->maxTime = 0;
    work->parManId = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x2B0009), HU_MEMNUM_OVL, HEAP_MODEL)), 30, &lbl_1_data_3C8);
    Hu3DParManAttrSet(work->parManId, 0x109);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(work->parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManLayerSet(work->parManId, 4);
    Hu3DParManVecSet(work->parManId, -1.0f, 0.0f, 0.0f);
    obj->objFunc = fn_1_681C;
}

void fn_1_681C(OMOBJ *obj)
{
    M710_SUB *work = obj->data;
    float maxTime;
    float angle;
    float ofs;

    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (lbl_1_bss_58 == 5 || lbl_1_bss_58 == 6 || (lbl_1_bss_58 == 7 && lbl_1_bss_4 < 60)) {
        switch (work->mode) {
            case 1:
                Hu3DModelRotGet(work->mdlId2, &work->rot);
                work->rot.y = -90.0f;
                Hu3DModelRotSetV(work->mdlId2, &work->rot);
                Hu3DModelRotGet(work->mdlId, &work->rot);
                work->rot.y = -90.0f;
                Hu3DModelRotSetV(work->mdlId, &work->rot);
                work->start = lbl_1_data_3B0;
                work->end = lbl_1_data_3BC;
                PSVECSubtract(&work->end, &work->start, &work->dir);
                work->time = 0;
                work->maxTime = 360;
                work->mode = 0;
                break;
            case 2:
                Hu3DModelRotGet(work->mdlId2, &work->rot);
                work->rot.y = 90.0f;
                Hu3DModelRotSetV(work->mdlId2, &work->rot);
                Hu3DModelRotGet(work->mdlId, &work->rot);
                work->rot.y = 90.0f;
                Hu3DModelRotSetV(work->mdlId, &work->rot);
                work->start = lbl_1_data_3BC;
                work->end = lbl_1_data_3B0;
                PSVECSubtract(&work->end, &work->start, &work->dir);
                work->time = 0;
                work->maxTime = 360;
                work->mode = 0;
                break;
            case 0:
                work->pos.x = work->pos2.x = work->start.x + work->dir.x * ((float)work->time / work->maxTime);
                Hu3DModelPosSetV(work->mdlId, &work->pos);
                Hu3DModelPosSetV(work->mdlId2, &work->pos2);
                work->time++;
                if (work->time == work->maxTime) {
                    if (work->dir.x < 0.0) {
                        work->time = 0;
                        work->mode = 2;
                    } else {
                        work->time = 0;
                        work->mode = 1;
                    }
                }
                break;
        }
    }
    if ((lbl_1_bss_58 == 7 && lbl_1_bss_4 >= 60) || lbl_1_bss_58 >= 8) {
        if (lbl_1_bss_58 == 7 && lbl_1_bss_4 == 60) {
            work->start = lbl_1_data_3BC;
            work->end = lbl_1_data_3B0;
            PSVECSubtract(&work->end, &work->start, &work->dir);
            Hu3DModelPosSetV(work->mdlId, &work->start);
            Hu3DModelObjPosGet(work->mdlId, "g002m2-itemhook-c", &work->pos2);
            work->pos2.y += 60.0;
            Hu3DModelRotSet(work->mdlId2, -20.0f, 0.0f, 0.0f);
            Hu3DModelPosSetV(work->mdlId2, &work->pos2);
            Hu3DModelRotGet(work->mdlId2, &work->rot);
            work->rot.y = 90.0f;
            Hu3DModelRotSetV(work->mdlId2, &work->rot);
            Hu3DModelRotGet(work->mdlId, &work->rot);
            work->rot.y = 90.0f;
            Hu3DModelRotSetV(work->mdlId, &work->rot);
            work->time = 0;
            work->maxTime = 240;
            work->mode = 3;
        }
        if (lbl_1_bss_58 == 7 && lbl_1_bss_4 == 120) {
            work->mode = 0;
        }
        if (work->mode == 0) {
            work->pos.x = work->pos2.x = work->start.x + work->dir.x * ((float)work->time / work->maxTime);
            Hu3DModelPosSetV(work->mdlId, &work->pos);
            Hu3DModelPosSetV(work->mdlId2, &work->pos2);
            Hu3DParManPosSet(work->parManId, work->pos.x - 20.0, 80.0 + work->pos.y, work->pos.z);
            Hu3DParManAttrReset(work->parManId, 1);
            work->time++;
            if (work->time == work->maxTime) {
                if (work->dir.x < 0.0) {
                    work->time = 0;
                    work->mode = 2;
                } else {
                    work->time = 0;
                    work->mode = 1;
                }
            }
        }
    }
    Hu3DModelPosGet(work->mdlId2, &work->pos2);
    maxTime = Hu3DMotionMaxTimeGet(work->mdlId);
    angle = M_PI * (2.0f * (Hu3DMotionTimeGet(work->mdlId) / maxTime));
    ofs = 4.0 * sin(2.0f * angle - M_PI / 2);
    work->pos2.y += ofs;
    Hu3DModelPosSetV(work->mdlId2, &work->pos2);
}

void fn_1_6E4C(void)
{
    lbl_1_bss_9C8 = omAddObjEx(lbl_1_bss_F8, 105, 0, 0, 5, fn_1_6634);
    lbl_1_bss_9C8->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_SUB), HU_MEMNUM_OVL);
}
