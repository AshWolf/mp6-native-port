#include "REL/nomath.h"
#include "REL/m765dll.h"

char lbl_1_data_920[] = "rgbkoopa";
HuVecF lbl_1_data_92C = { 0.0f, 123.0f, 220.0f };

void fn_1_9E78(M765_CPU *cpu, s16 no, M765_EFFECT *effect)
{
    M765_EFFECT *eff = effect;
    M765_WORK *work = eff->work;
    M765_CAMERA *camera = &work->camera;
    s16 mdlId;
    memset(cpu, 0, sizeof(M765_CPU));
    cpu->effect = effect;
    cpu->no = no;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0011), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F0012), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId1 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    cpu->unk16 = -1;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum((no == 0) ? MP7_DATANUM(0x8F001D) : ((no == 1) ? MP7_DATANUM(0x8F001E) : MP7_DATANUM(0x8F001F)), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId2 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(cpu->mdlId1, lbl_1_data_920, mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8F001C), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId3 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, -90.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 0.3f, 0.3f, 0.3f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_ZCMP_OFF);
    cpu->pos2 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    cpu->unk8C = -1;
}

void fn_1_A2B0(M765_CPU *cpu)
{
    Hu3DModelKill(cpu->mdlId3);
    Hu3DModelKill(cpu->mdlId2);
    Hu3DModelKill(cpu->mdlId1);
    Hu3DModelKill(cpu->mdlId0);
    memset(cpu, 0, sizeof(M765_CPU));
}


#define M765_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M765_ONSCREEN(v) ((v).x < 640.0f && (v).x > -64.0f && (v).y < 544.0f && (v).y > -64.0f)

/* Not matching yet: train AI, written for behaviour */
s32 fn_1_A308(M765_CPU *cpu)
{
    M765_EFFECT *effect = cpu->effect;
    M765_WORK *work = effect->work;
    M765_STAGE *stage = &work->stage;
    M765_CAMERA *camera = &work->camera;
    Mtx rotMtx;
    Mtx objMtx;
    HuVecF diff;
    HuVecF ofs;
    HuVecF fwd;
    HuVecF side;
    HuVecF dirA;
    HuVecF dirB;
    HuVecF axis;
    HuVecF hit;
    HuVecF upV;
    HuVecF offset;
    HuVecF scr;
    HuVecF scr2;
    HuVecF start;
    HuVecF end;
    HuVecF tmp;
    HuVecF tmp2;
    Quaternion q1;
    Quaternion q2;
    Quaternion q3;
    u16 flag;
    MtxPtr mtx;
    HuVecF *hitP;
    M765_CPU *other;
    M765_PLAYER *player;
    M765_PLAYER *skip;
    float dist;
    float best;
    float s;
    float h;
    float sgn;
    float rad;
    float deg;
    s32 seNo;
    s32 busy;
    s32 playSe;
    s32 i;
    s32 ret;
    s16 cnt;
    upV = (HuVecF) { 0.0f, 1.0f, 0.0f };
    ret = 0;
    busy = 0;
    playSe = 0;
    cpu->active = 0;
    offset = (HuVecF) { 0.0f, 0.0f, 0.0f };
    switch (cpu->mode) {
        case 0:
            Hu3DModelAttrSet(cpu->mdlId0, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(cpu->mdlId1, HU3D_ATTR_DISPOFF);
            cpu->unk16 = -1;
            break;
        case 20:
            if (cpu->time > 3) {
                cpu->time = cpu->no * 20;
                cpu->mode = 30;
                cpu->dir = 1;
            }
            break;
        case 30:
            if (cpu->unk16 < 0) {
                cpu->time = 0;
                cpu->mode = 0;
                break;
            }
            if (cpu->unk16 != stage->mdlId38) {
                if (!cpu->target) {
                    dist = M765_ABS(cpu->pos.z - camera->unk30.z);
                    if (dist < 100.0f) {
                        cpu->dir = 0;
                    }
                    else if (cpu->pos.z < camera->unk30.z) {
                        cpu->dir = 1;
                    }
                    else {
                        cpu->dir = -1;
                    }
                }
                else {
                    dist = M765_ABS(cpu->pos.z - cpu->target->unk60->z);
                    if (dist < 100.0f) {
                        cpu->dir = 0;
                    }
                    else if (cpu->pos.z < cpu->target->unk60->z) {
                        cpu->dir = 1;
                    }
                    else {
                        cpu->dir = -1;
                    }
                    if (cpu->unk16 == stage->mdlId3A[1] || cpu->unk16 == stage->mdlId3E[1]) {
                        cpu->dir = cpu->dir * -1;
                    }
                }
            }
            else if (cpu->unk30 > 0.55f) {
                cpu->dir = -1;
                cpu->speed -= 0.00004f;
            }
            else if (cpu->unk30 < 0.35f) {
                cpu->dir = 1;
                cpu->speed += 0.00004f;
            }
            if (cpu->dir < 0) {
                cpu->speed -= 0.00002f;
            }
            else if (cpu->dir > 0) {
                cpu->speed += 0.00002f;
            }
            else {
                cpu->speed *= 0.91f;
            }
            cpu->speed = (cpu->speed > 0.002f) ? 0.002f : (cpu->speed < -0.002f) ? -0.002f : cpu->speed;
            if (cpu->target && work->mode == 4) {
                VECSubtract(&cpu->pos2, cpu->target->unk60, &diff);
                diff.y = 0.0f;
                dist = VECMag(&diff);
                if (cpu->unk16 != stage->mdlId38) {
                    if (cpu->dir == 0 && cpu->time > 30 && dist < 120.0f && cpu->dispCnt >= 20) {
                        cpu->time = 0;
                        cpu->mode = 40;
                        cpu->time2 = 0;
                    }
                }
                else if (cpu->time > 60 && dist < 120.0f && cpu->dispCnt >= 20) {
                    cpu->time = 0;
                    cpu->mode = 40;
                    cpu->time2 = 0;
                }
                if (cpu->time2 > 300 && cpu->dispCnt >= 20) {
                    cpu->time = 0;
                    cpu->mode = 40;
                    cpu->time2 = 0;
                }
            }
            break;
        case 40:
            cpu->speed *= 0.9f;
            if (cpu->unk16 < 0) {
                cpu->time = 0;
                cpu->mode = 0;
            }
            else if (!cpu->target) {
                cpu->time = 0;
                cpu->mode = 30;
            }
            else {
                cpu->active = 1;
                if (cpu->time > 10) {
                    busy = 1;
                    for (i = 0; i < 9; i++) {
                        if (!effect->object[i].active) {
                            effect->object[i].active = 1;
                            effect->object[i].cpu = cpu;
                            playSe = 1;
                            break;
                        }
                    }
                    cpu->time = 0;
                    cpu->mode++;
                }
            }
            break;
        case 41:
            cpu->speed *= 0.9f;
            busy = 1;
            cpu->active = 1;
            if (cpu->time > 90) {
                cpu->active = 0;
                cpu->time = 0;
                cpu->mode = 30;
            }
            break;
    }
    Hu3D3Dto2D(&cpu->pos, camera->cameraBit, &scr);
    if (cpu->unk8C < 0 && M765_ONSCREEN(scr) && cpu->mode == 30 && work->mode == 4) {
        cpu->unk8C = fn_1_5DC(0x6D7);
    }
    if (cpu->unk8C >= 0) {
        tmp = scr;
        fn_1_80C(cpu->unk8C, &tmp, 1, 1);
        if (!(M765_ONSCREEN(scr) && cpu->mode == 30 && work->mode == 4)) {
            fn_1_604(cpu->unk8C);
            cpu->unk8C = -1;
        }
    }
    if (playSe && work->mode == 4) {
        seNo = fn_1_5DC(0x6D8);
        tmp2 = scr;
        fn_1_80C(seNo, &tmp2, 1, 1);
    }
    if (cpu->unk16 >= 0) {
        cpu->unk30 += cpu->speed;
        cpu->unk30 = (cpu->unk30 > 1.0f) ? 0.0f : (cpu->unk30 < 0.0f) ? 1.0f : cpu->unk30;
        Hu3DMotionTimeSet(cpu->unk16, cpu->unk30 * Hu3DMotionMaxTimeGet(cpu->unk16));
        Hu3DMotionSpeedSet(cpu->unk16, 0.0f);
        Hu3DModelObjMtxGet(cpu->unk16, cpu->name, objMtx);
        cpu->pos.x = objMtx[0][3];
        cpu->pos.y = objMtx[1][3];
        cpu->pos.z = objMtx[2][3];
        mtx = Hu3DData[cpu->mdlId0].mtx;
        PSMTXCopy(objMtx, mtx);
        objMtx[0][3] = 0.0f;
        objMtx[1][3] = 0.0f;
        objMtx[2][3] = 0.0f;
        mtx = Hu3DData[cpu->mdlId1].mtx;
        fwd.x = mtx[0][2];
        fwd.y = mtx[1][2];
        fwd.z = mtx[2][2];
        VECNormalize(&fwd, &fwd);
        if (cpu->mode == 41 && cpu->time > 5 && cpu->time <= 35) {
            s = (cpu->time - 5) / 30.0f;
            s = sin(M_PI * (180.0f * s) / 180.0);
            s = s * s;
            VECScale(&fwd, &offset, 30.0f * -s);
        }
        side.x = mtx[0][1];
        side.y = mtx[1][1];
        side.z = mtx[2][1];
        VECNormalize(&side, &side);
        PSMTXMultVec(mtx, &lbl_1_data_92C, &ofs);
        VECAdd(&cpu->pos, &ofs, &cpu->pos58);
        if (cpu->target && !busy) {
            dirA = fwd;
            if (dirA.x != 0.0f || dirA.z != 0.0f) {
                VECNormalize(&dirA, &dirA);
            }
            ofs = *cpu->target->unk60;
            ofs.y -= 40.0f;
            if (ofs.y > 165.0f) {
                ofs.y = 165.0f;
            }
            VECSubtract(&ofs, &cpu->pos58, &dirB);
            if (dirB.x != 0.0f || dirB.z != 0.0f) {
                VECNormalize(&dirB, &dirB);
            }
            if ((dirA.x != 0.0f || dirA.z != 0.0f) && (dirB.x != 0.0f || dirB.z != 0.0f)) {
                q1 = fn_1_10A8(&dirA, &dirB);
                C_QUATMtx(&q2, mtx);
                PSQUATMultiply(&q1, &q2, &q3);
                C_QUATSlerp(&q2, &q3, &q3, 0.06f);
                PSMTXQuat(rotMtx, &q3);
                PSMTXCopy(rotMtx, mtx);
            }
            q1 = fn_1_10A8(&side, &upV);
            C_QUATMtx(&q2, mtx);
            PSQUATMultiply(&q1, &q2, &q3);
            C_QUATSlerp(&q2, &q3, &q3, 0.0015f);
            PSMTXQuat(rotMtx, &q3);
            PSMTXCopy(rotMtx, mtx);
            rad = acos(VECDotProduct(&side, &upV));
            deg = 180.0 * (rad / M_PI);
            if (deg > 50.0f) {
                diff.x = side.x;
                diff.y = 0.0f;
                diff.z = side.z;
                if (diff.x != 0.0f || diff.z != 0.0f) {
                    VECNormalize(&diff, &diff);
                    VECCrossProduct(&side, &diff, &axis);
                    PSMTXRotAxisRad(rotMtx, &axis, 0.87266463f);
                    PSMTXMultVec(rotMtx, &upV, &diff);
                    q1 = fn_1_10A8(&side, &diff);
                    C_QUATMtx(&q2, mtx);
                    PSQUATMultiply(&q1, &q2, &q3);
                    PSMTXQuat(rotMtx, &q3);
                    PSMTXCopy(rotMtx, mtx);
                }
            }
        }
        Hu3D3Dto2D(&cpu->pos, camera->cameraBit, &scr2);
        if (work->mode != 4 || scr2.x < -28.800001f || scr2.x > 604.8f || scr2.y < -24.0f || scr2.y > 504.0f) {
            cnt = (cpu->dispCnt - 1 > 20) ? 20 : (cpu->dispCnt - 1 < 0) ? 0 : cpu->dispCnt - 1;
            cpu->dispCnt = cnt;
        }
        else {
            cnt = (cpu->dispCnt + 1 > 20) ? 20 : (cpu->dispCnt + 1 < 0) ? 0 : cpu->dispCnt + 1;
            cpu->dispCnt = cnt;
        }
        {
        GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        cpu->pos2Prev = cpu->pos2;
        start = cpu->pos58;
        VECScale(&fwd, &diff, 10000.0f);
        VECAdd(&start, &diff, &end);
        flag = 0;
        hit = (HuVecF) { 0.0f, 0.0f, 0.0f };
        h = 0.0f;
        if (cpu->target) {
            if (!cpu->target->unk74) {
                h = cpu->target->unk60->y - 40.0f;
            }
            if (h > 165.0f) {
                h = 165.0f;
            }
        }
        cpu->hitY = cpu->hitY + 0.1f * (h - cpu->hitY);
        if (fn_1_1774(&up, cpu->hitY, &start, &end, &flag) && flag) {
            hitP = (flag == 1) ? &start : &end;
            hit = *hitP;
            if (!cpu->active) {
                VECSubtract(&hit, &cpu->pos2, &diff);
                VECScale(&diff, &diff, 0.2f);
                dist = VECMag(&diff);
                if (dist > 30.0f) {
                    VECScale(&diff, &diff, 30.0f / dist);
                }
                VECAdd(&cpu->pos2, &diff, &cpu->pos2);
            }
            Hu3DModelPosSetV(cpu->mdlId3, &cpu->pos2);
        }
        if (cpu->active) {
            Hu3DMotionSpeedSet(cpu->mdlId3, 4.0f);
            Hu3DModelAttrReset(cpu->mdlId3, HU3D_MOTATTR_REV);
        }
        else {
            Hu3DMotionSpeedSet(cpu->mdlId3, 4.0f);
            Hu3DModelAttrSet(cpu->mdlId3, HU3D_MOTATTR_REV);
        }
        if (cpu->dispCnt >= 20) {
            Hu3DModelScaleSet(cpu->mdlId3, 0.3f, 0.3f, 0.3f);
            Hu3DModelAttrReset(cpu->mdlId3, HU3D_ATTR_DISPOFF);
            cpu->time2++;
        }
        else if (cpu->dispCnt) {
            s = cpu->dispCnt / 20.0f;
            Hu3DModelScaleSet(cpu->mdlId3, 0.3f * s, 0.3f * s, 0.3f * s);
            Hu3DModelAttrReset(cpu->mdlId3, HU3D_ATTR_DISPOFF);
        }
        else {
            Hu3DModelAttrSet(cpu->mdlId3, HU3D_ATTR_DISPOFF);
        }
        if (cpu->mode == 30) {
            skip = NULL;
            for (i = 0; i < 3; i++) {
                other = &effect->cpu[i];
                if (cpu != other && other->dispCnt >= 20 && cpu->no > other->no) {
                    skip = other->target;
                    break;
                }
            }
            cpu->target = NULL;
            best = 99999.99f;
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                if (!player->unk74 && !player->unk78 && player != skip) {
                    ofs = *player->pos;
                    VECSubtract(&hit, &ofs, &diff);
                    dist = VECMag(&diff);
                    if (dist < best - 100.0f) {
                        cpu->target = player;
                        best = dist;
                    }
                }
            }
        }
        }
    }
    VECSubtract(&cpu->pos, &cpu->prevPos, &diff);
    diff.y = 0.0f;
    dist = VECMag(&diff);
    sgn = (cpu->speed < 0.0f) ? 1.0f : -1.0f;
    Hu3DMotionSpeedSet(cpu->mdlId0, 4.0f * (dist / 20.0f) * sgn);
    VECAdd(&cpu->pos, &offset, &ofs);
    Hu3DModelPosSetV(cpu->mdlId1, &ofs);
    cpu->prevPos = cpu->pos;
    cpu->time++;
    return ret;
}

void fn_1_B8B4(M765_CPU *cpu, s16 no, char *name)
{
    cpu->unk16 = no;
    strcpy(cpu->name, name);
    Hu3DModelAttrReset(cpu->mdlId0, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(cpu->mdlId1, HU3D_ATTR_DISPOFF);
    cpu->unk30 = 0.5f;
    cpu->mode = 20;
}
