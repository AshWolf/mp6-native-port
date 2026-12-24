/* The original passes an s32 camera bit to Hu3D3Dto2D with no extsh. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#include "REL/nomath.h"
#include "REL/m764dll.h"
#undef Hu3D3Dto2D

#define M764_RANDF() ((frand() % 65535) / 65535.0f)

s32 fn_1_8E70(M764_CPU *cpu);
s32 fn_1_9094(M764_CPU *cpu);
s32 fn_1_92E4(M764_CPU *cpu);
s32 fn_1_9B38(M764_CPU *cpu);
s32 fn_1_A398(M764_CPU *cpu);
s32 fn_1_A7E4(M764_CPU *cpu);
s32 fn_1_ACE0(M764_CPU *cpu);
void fn_1_B0DC(M764_CPU *cpu);
void fn_1_B2FC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_B33C(M764_CPUEFF *eff, M764_CPU *cpu);
void fn_1_B48C(M764_CPUEFF *eff);
void fn_1_B4E4(M764_CPUEFF *eff);

HuVecF lbl_1_data_2A8 = { 0.0f, 117.5f, 350.0f };

void fn_1_7F2C(M764_CPU *cpu, s16 no, M764_EFFECT *effect)
{
    HU3D_MODELID mdlId;
    memset(cpu, 0, sizeof(M764_CPU));
    cpu->effect = effect;
    cpu->no = no;
    cpu->unk48 = 0.1f;
    cpu->unk50 = 1.0f;
    cpu->unk38 = 1;
    cpu->mdlId0 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8E0003), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->goal = cpu->pos = (HuVecF) { (800.0f * no) - 800.0f, -2000.0f, -900.0f };
    Hu3DModelPosSetV(mdlId, &cpu->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 4.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    cpu->unk58 = 0;
    fn_1_B33C(&cpu->eff, cpu);
    cpu->mdlId1 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum((no == 0) ? MP7_DATANUM(0x8E0005) : ((no == 1) ? MP7_DATANUM(0x8E0006) : MP7_DATANUM(0x8E0007)), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelHookSet(cpu->mdlId0, "rgbkoopa", mdlId);
    cpu->mdlId3 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8E0009), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 0.3f, 0.3f, 0.3f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_ZCMP_OFF);
    cpu->unk13C = (HuVecF) { 0.0f, 0.0f, 0.0f };
}

void fn_1_8328(M764_CPU *cpu)
{
    Hu3DModelKill(cpu->mdlId3);
    Hu3DModelHookReset(cpu->mdlId1);
    Hu3DModelKill(cpu->mdlId1);
    fn_1_B48C(&cpu->eff);
    Hu3DModelKill(cpu->mdlId0);
    memset(cpu, 0, sizeof(M764_CPU));
}

s32 fn_1_8388(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    s32 result;
    s32 i;
    M764_CPU *other;
    M764_PLAYER *player;
    MtxPtr mtx;
    float dist;
    float t;
    float min;
    float scale;
    Mtx rot;
    HuVecF dir;
    HuVecF playerPos;
    Quaternion q1;
    Quaternion q2;
    Quaternion q3;
    HuVecF zAxis;
    HuVecF yAxis;

    cpu->unk154 = 0;
    result = 0;
    switch (cpu->mode) {
        case 0:
            result = fn_1_8E70(cpu);
            break;
        case 1:
            result = fn_1_9094(cpu);
            break;
        case 2:
            result = fn_1_92E4(cpu);
            break;
        case 3:
            result = fn_1_9B38(cpu);
            break;
        case 4:
            result = fn_1_A398(cpu);
            break;
        case 5:
            result = fn_1_A7E4(cpu);
            break;
        case 6:
            result = fn_1_ACE0(cpu);
            break;
    }
    for (i = 0; i < 3; i++) {
        other = &effect->cpu[i];
        if (other == cpu) {
            continue;
        }
        VECSubtract(&cpu->pos, &other->pos, &dir);
        dist = VECMag(&dir);
        if (dist < 400.0f) {
            VECNormalize(&dir, &dir);
            VECScale(&dir, &dir, 400.0f - dist);
            VECAdd(&cpu->goal, &dir, &cpu->goal);
            VECScale(&dir, &dir, 0.1f);
            VECAdd(&cpu->pos, &dir, &cpu->pos);
        }
        else if (dist < 1000.0f) {
            t = (dist - 400.0f) / 600.0f;
            t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
        }
    }
    if (cpu->goal.z > -900.0f) {
        cpu->goal.z = -900.0f;
    }
    if (cpu->pos.z > -700.0f) {
        cpu->pos.z = -700.0f;
    }
    if (cpu->unk38 == 0) {
        VECSubtract(&cpu->goal, &cpu->pos, &dir);
        dist = VECMag(&dir);
        if (dist > cpu->unk48) {
            VECScale(&dir, &dir, cpu->unk48 / dist);
        }
    }
    else {
        VECSubtract(&cpu->goal, &cpu->pos, &dir);
        VECScale(&dir, &dir, cpu->unk48);
        dist = VECMag(&dir);
        if (dist > 50.0f) {
            VECScale(&dir, &dir, 50.0f / dist);
        }
    }
    dist = VECMag(&dir);
    if (dist) {
        cpu->unk4C += 0.1f * (dist - cpu->unk4C);
        VECNormalize(&dir, &dir);
        VECScale(&dir, &dir, cpu->unk4C);
    }
    VECAdd(&cpu->pos, &dir, &cpu->pos);
    mtx = Hu3DData[cpu->mdlId0].mtx;
    zAxis.x = mtx[0][2];
    zAxis.y = mtx[1][2];
    zAxis.z = mtx[2][2];
    VECNormalize(&zAxis, &zAxis);
    yAxis.x = mtx[0][1];
    yAxis.y = mtx[1][1];
    yAxis.z = mtx[2][1];
    VECNormalize(&yAxis, &yAxis);
    {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    HuVecF hit;
    HuVecF normal = { 0.0f, 0.0f, -1.0f };
    HuVecF start;
    HuVecF end;
    u16 flag;
    start = cpu->pos;
    cpu->unk148 = cpu->unk13C;
    MTXMultVec(Hu3DData[cpu->mdlId0].mtx, &lbl_1_data_2A8, &dir);
    VECAdd(&start, &dir, &start);
    cpu->unk128 = start;
    VECScale(&zAxis, &dir, 10000.0f);
    VECAdd(&start, &dir, &end);
    flag = 0;
    hit = (HuVecF) { 0.0f, 0.0f, 10.0f };
    if (fn_1_189C(&normal, 0.0f, &start, &end, &flag) && flag) {
        hit = *((flag == 1) ? &start : &end);
        VECSubtract(&hit, &cpu->unk13C, &dir);
        VECScale(&dir, &dir, 0.2f);
        dist = VECMag(&dir);
        if (dist > 30.0f) {
            VECScale(&dir, &dir, 30.0f / dist);
        }
        VECAdd(&cpu->unk13C, &dir, &cpu->unk13C);
        Hu3DModelPosSetV(cpu->mdlId3, &cpu->unk13C);
    }
    if (cpu->unk58 != 0 || eff->fireTime != 0) {
        cpu->unk154 = 1;
    }
    if (cpu->unk154 != 0) {
        Hu3DMotionSpeedSet(cpu->mdlId3, 4.0f);
        Hu3DModelAttrReset(cpu->mdlId3, HU3D_MOTATTR_REV);
    }
    else {
        Hu3DMotionSpeedSet(cpu->mdlId3, 4.0f);
        Hu3DModelAttrSet(cpu->mdlId3, HU3D_MOTATTR_REV);
    }
    if (cpu->unk58 == 0 && cpu->eff.fireTime == 0) {
        cpu->target = NULL;
        min = 99999.99f;
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            if (player->unk6C == 0) {
                playerPos = player->unk34;
                VECSubtract(&hit, &playerPos, &dir);
                dist = VECMag(&dir);
                if (dist < min - 100.0f) {
                    cpu->target = player;
                    min = dist;
                }
            }
        }
    }
    VECSubtract(&cpu->lookAt, &cpu->pos, &dir);
    VECNormalize(&dir, &dir);
    q1 = fn_1_11D0(&zAxis, &dir);
    C_QUATMtx(&q2, mtx);
    QUATMultiply(&q1, &q2, &q3);
    C_QUATSlerp(&q2, &q3, &q3, cpu->unk50);
    MTXQuat(rot, &q3);
    MTXCopy(rot, mtx);
    dir = (HuVecF) { 0.0f, 1.0f, 0.0f };
    q1 = fn_1_11D0(&yAxis, &dir);
    C_QUATMtx(&q2, mtx);
    QUATMultiply(&q1, &q2, &q3);
    C_QUATSlerp(&q2, &q3, &q3, cpu->unk50 * ((cpu->unk38 == 0) ? 2.0f : 0.08f));
    MTXQuat(rot, &q3);
    MTXCopy(rot, mtx);
    Hu3DModelPosSetV(cpu->mdlId0, &cpu->pos);
    VECSubtract(&cpu->pos, &cpu->oldPos, &dir);
    dist = VECMag(&dir);
    t = ((dist / 50.0f) > 1.0f) ? 1.0f : (((dist / 50.0f) < 0.0f) ? 0.0f : (dist / 50.0f));
    Hu3DMotionSpeedSet(cpu->mdlId0, 2.0f + (10.0f * t));
    fn_1_B0DC(cpu);
    scale = 0.98f + (0.02f * (1.0 + sin(M_PI * (360.0f * ((cpu->time % 90) / 90.0f)) / 180.0)));
    Hu3DModelScaleSet(cpu->mdlId1, 1.0f, scale, 1.0f);
    cpu->oldPos = cpu->pos;
    cpu->time++;
    return result;
    }
}

s32 fn_1_8E70(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float t;
    switch (cpu->unk6) {
        case 0:
            cpu->unk158 = cpu->pos.y;
            cpu->unk160 = (frand() % 120) + 120;
            cpu->unk38 = 1;
            cpu->unk48 = 0.02f;
            cpu->unk50 = 0.005f;
            cpu->unk6++;
            cpu->unkC = 0;
        case 1:
            t = (float)(cpu->unkC % cpu->unk160) / cpu->unk160;
            cpu->goal.y = cpu->unk158 + (100.0 * sin(M_PI * (360.0f * t) / 180.0));
            cpu->lookAt = (HuVecF) { 0.5f * cpu->goal.x, 200.0f + cpu->goal.y, 0.0f };
            break;
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_9094(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float t;
    switch (cpu->unk6) {
        case 0:
            if (cpu->pos.y > -2000.0f + effect->unk18) {
                cpu->goal.y = cpu->pos.y = -2000.0f + effect->unk18;
            }
            cpu->unk38 = 0;
            cpu->unk48 = 20.0f;
            cpu->unk50 = 0.01f;
            cpu->unk58 = 0;
            eff->fireTime = 0;
            cpu->unk6++;
            cpu->unkC = 0;
        case 1:
            t = cpu->unkC / 180.0f;
            cpu->goal.y = (-2000.0f + effect->unk18) - (-2000.0f * t);
            cpu->lookAt = (HuVecF) { 0.5f * cpu->goal.x, 500.0f + cpu->goal.y, 0.0f };
            if (cpu->pos.y > effect->unk18 - 1100.0f) {
                cpu->unk154 = 1;
            }
            if (cpu->pos.y > effect->unk18 - 1000.0f) {
                cpu->unk58 = 1;
            }
            if (cpu->unkC >= 180) {
                cpu->unk58 = 0;
                cpu->unk6 = 0;
                cpu->unkC = 0;
                return 1;
            }
            break;
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_92E4(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float dist;
    float t;
    Mtx rotMtx;
    HuVecF dir;
    switch (cpu->unk6) {
        case 0:
            cpu->unk38 = 0;
            cpu->unk48 = 10.0f;
            cpu->unk50 = 0.05f;
            cpu->unk58 = 0;
            eff->fireTime = 0;
            cpu->goal = (HuVecF) { (800.0f * cpu->no) - 800.0f, -250.0f + effect->unk18, -900.0f };
            VECSubtract(&cpu->goal, &cpu->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 200.0f) {
                cpu->unk38 = 1;
                cpu->unk48 = 0.02f;
                cpu->unk50 = 0.02f;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 1:
            if (effect->cpu[0].unk6 >= 1 && effect->cpu[1].unk6 >= 1 && effect->cpu[2].unk6 >= 1) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 2:
            cpu->unk158 = (180.0f * M764_RANDF()) - 90.0f;
            cpu->unk158 = (cpu->unk158 > 90.0f) ? 90.0f : ((cpu->unk158 < -90.0f) ? -90.0f : cpu->unk158);
            cpu->unk15C = 2000.0f + (500.0f * cpu->no);
            cpu->unkC = cpu->no * 130;
            cpu->unk6++;
        case 3:
            t = 1.0f - ((cpu->unkC % 390) / 390.0f);
            dir.x = 0.0f;
            dir.y = cpu->unk15C * sin(M_PI * (360.0f * t) / 180.0);
            dir.z = cpu->unk15C * cos(M_PI * (360.0f * t) / 180.0);
            MTXRotRad(rotMtx, 'Z', 0.017453292f * cpu->unk158);
            MTXMultVec(rotMtx, &dir, &dir);
            cpu->goal.x = 0.5f * dir.x;
            cpu->goal.y = -250.0f + ((0.5f * dir.y) + effect->unk18);
            cpu->goal.z = dir.z - 1000.0f;
            cpu->unk58 = 0;
            if (t < 0.2f && t > 0.0f) {
                cpu->unk154 = 1;
            }
            if (t < 0.15f && t > 0.0f) {
                cpu->unk58 = 1;
            }
            if (cpu->unkC > 390) {
                cpu->unk158 += (60.0f * M764_RANDF()) - 30.0f;
                cpu->unk158 = (cpu->unk158 > 180.0f) ? (cpu->unk158 - 360.0f) : ((cpu->unk158 <= -180.0f) ? (360.0f + cpu->unk158) : cpu->unk158);
                cpu->unk158 = (cpu->unk158 > 90.0f) ? 90.0f : ((cpu->unk158 < -90.0f) ? -90.0f : cpu->unk158);
                cpu->unk6 = 3;
                cpu->unkC = 0;
            }
            break;
    }
    cpu->lookAt = (HuVecF) { 0.0f, effect->unk18, 0.0f };
    if (cpu->target && cpu->target->unk6C == 0) {
        cpu->lookAt = cpu->target->unk34;
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_9B38(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float dist;
    float t;
    Mtx rotMtx;
    HuVecF dir;
    switch (cpu->unk6) {
        case 0:
            cpu->unk38 = 0;
            cpu->unk48 = 4.0f;
            cpu->unk50 = 0.05f;
            cpu->unk58 = 0;
            eff->fireTime = 0;
            cpu->goal = (HuVecF) { (800.0f * cpu->no) - 800.0f, -250.0f + effect->unk18, -1800.0f };
            VECSubtract(&cpu->goal, &cpu->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 100.0f) {
                cpu->unk38 = 1;
                cpu->unk48 = 0.05f;
                cpu->unk50 = 0.015f;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 1:
            if (effect->cpu[0].unk6 >= 1 && effect->cpu[1].unk6 >= 1 && effect->cpu[2].unk6 >= 1) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 2:
            cpu->unk158 = (180.0f * M764_RANDF()) - 90.0f;
            cpu->unk158 = (cpu->unk158 > 90.0f) ? 90.0f : ((cpu->unk158 < -90.0f) ? -90.0f : cpu->unk158);
            cpu->unk15C = 1500.0f + (500.0f * cpu->no);
            cpu->unkC = cpu->no * 90;
            cpu->unk6++;
        case 3:
            t = 1.0f - ((cpu->unkC % 270) / 270.0f);
            dir.x = 0.0f;
            dir.y = cpu->unk15C * sin(M_PI * (360.0f * t) / 180.0);
            dir.z = cpu->unk15C * cos(M_PI * (360.0f * t) / 180.0);
            MTXRotRad(rotMtx, 'Z', 0.017453292f * cpu->unk158);
            MTXMultVec(rotMtx, &dir, &dir);
            cpu->goal.x = 0.5f * dir.x;
            cpu->goal.y = -250.0f + ((0.5f * dir.y) + effect->unk18);
            cpu->goal.z = dir.z - 1000.0f;
            cpu->unk58 = 0;
            if (t < 0.2f && t > 0.0f) {
                cpu->unk154 = 1;
            }
            if (t < 0.15f && t > 0.0f) {
                cpu->unk58 = 1;
            }
            if (cpu->unkC > 270) {
                cpu->unk158 += (60.0f * M764_RANDF()) - 30.0f;
                cpu->unk158 = (cpu->unk158 > 180.0f) ? (cpu->unk158 - 360.0f) : ((cpu->unk158 <= -180.0f) ? (360.0f + cpu->unk158) : cpu->unk158);
                cpu->unk158 = (cpu->unk158 > 90.0f) ? 90.0f : ((cpu->unk158 < -90.0f) ? -90.0f : cpu->unk158);
                cpu->unk6 = 3;
                cpu->unkC = 0;
            }
            break;
    }
    if (cpu->unk6 > 1) {
        cpu->lookAt = (HuVecF) { 0.0f, effect->unk18, 0.0f };
        if (cpu->target && cpu->target->unk6C == 0) {
            cpu->lookAt = cpu->target->unk34;
        }
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_A398(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float dist;
    float t;
    HuVecF dir;
    switch (cpu->unk6) {
        case 0:
            cpu->unk58 = 0;
            eff->fireTime = 0;
            if (cpu->unk124 != 0) {
                break;
            }
            cpu->unk38 = 0;
            cpu->unk48 = 20.0f;
            cpu->unk50 = 0.005f;
            cpu->goal.x = (500.0f * cpu->no) - 500.0f;
            cpu->goal.y = 800.0f + effect->unk18;
            cpu->goal.z = -900.0f;
            VECSubtract(&cpu->goal, &cpu->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 200.0f) {
                cpu->unk38 = 1;
                cpu->unk48 = 0.05f;
                cpu->unk50 = 0.03f;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 1:
            if (effect->cpu[0].unk6 >= 1 && effect->cpu[1].unk6 >= 1 && effect->cpu[2].unk6 >= 1) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 2:
            t = cpu->unkC / 240.0f;
            cpu->goal.y = (800.0f + effect->unk18) - (2000.0f * t);
            if (cpu->unkC >= 20) {
                cpu->unk154 = 1;
            }
            if (cpu->unkC == 30) {
                cpu->unk58 = 1;
            }
            if (cpu->unkC >= 240) {
                cpu->unk58 = 0;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y - 500.0f, 0.0f };
            break;
        case 3:
            cpu->unk58 = 0;
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            return 1;
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_A7E4(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float dist;
    float t;
    HuVecF dir;
    switch (cpu->unk6) {
        case 0:
            cpu->unk58 = 0;
            eff->fireTime = 0;
            if (cpu->unk124 != 0) {
                break;
            }
            cpu->unk38 = 0;
            cpu->unk48 = 20.0f;
            cpu->unk50 = 0.005f;
            cpu->goal.x = (500.0f * cpu->no) - 500.0f;
            cpu->goal.y = (cpu->no == 1) ? (800.0f + effect->unk18) : (effect->unk18 - 800.0f);
            cpu->goal.z = -900.0f;
            VECSubtract(&cpu->goal, &cpu->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 200.0f) {
                cpu->unk38 = 1;
                cpu->unk48 = 0.05f;
                cpu->unk50 = 0.03f;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 1:
            if (effect->cpu[0].unk6 >= 1 && effect->cpu[1].unk6 >= 1 && effect->cpu[2].unk6 >= 1) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 2:
            t = cpu->unkC / 240.0f;
            cpu->goal.y = (cpu->no == 1) ? ((800.0f + effect->unk18) - (2000.0f * t)) : ((effect->unk18 - 800.0f) + (2000.0f * t));
            if (cpu->unkC >= 10) {
                cpu->unk154 = 1;
            }
            if (cpu->unkC == 20) {
                cpu->unk58 = 1;
            }
            if (cpu->unkC >= 240) {
                cpu->unk58 = 0;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, (cpu->no == 1) ? (cpu->pos.y - 500.0f) : (500.0f + cpu->pos.y), 0.0f };
            break;
        case 3:
            cpu->unk58 = 0;
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            return 1;
    }
    cpu->unkC++;
    return 0;
}

s32 fn_1_ACE0(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    float dist;
    float t;
    HuVecF dir;
    switch (cpu->unk6) {
        case 0:
            cpu->unk58 = 0;
            eff->fireTime = 0;
            if (cpu->unk124 != 0) {
                break;
            }
            cpu->unk38 = 0;
            cpu->unk48 = 20.0f;
            cpu->unk50 = 0.02f;
            cpu->goal.x = (500.0f * cpu->no) - 500.0f;
            cpu->goal.y = effect->unk18;
            cpu->goal.z = -900.0f;
            VECSubtract(&cpu->goal, &cpu->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 200.0f) {
                cpu->unk38 = 1;
                cpu->unk48 = 0.05f;
                cpu->unk50 = 0.03f;
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 1:
            if (effect->cpu[0].unk6 >= 1 && effect->cpu[1].unk6 >= 1 && effect->cpu[2].unk6 >= 1) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 2:
            t = cpu->unkC / 120.0f;
            cpu->goal.y = effect->unk18 - (1500.0f * t);
            cpu->unk58 = 0;
            if (cpu->unkC >= 120) {
                cpu->unk6++;
                cpu->unkC = 0;
            }
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
        case 3:
            cpu->goal.y = effect->unk18 - 1500.0f;
            cpu->lookAt = (HuVecF) { 0.5f * cpu->pos.x, cpu->pos.y, 0.0f };
            break;
    }
    cpu->unkC++;
    return 0;
}

void fn_1_B0DC(M764_CPU *cpu)
{
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    M764_CPUEFF *eff = &cpu->eff;
    HuVecF pos = lbl_1_data_2A8;
    MTXMultVec(Hu3DData[cpu->mdlId0].mtx, &pos, &pos);
    VECAdd(&pos, &cpu->pos, &pos);
    cpu->eff.pos = pos;
    cpu->unk124 = 0;
    eff->on = 1;
    if (work->mode == 4 && eff->fireTime == 0 && cpu->unk58 != 0 && cpu->unk5C == 0) {
        eff->fireTime = effect->unk2C;
    }
    if (eff->fireTime != 0) {
        if (eff->active == 0 && eff->fire == 0) {
            eff->fire = 1;
            eff->pos = cpu->pos;
            eff->time = 0;
            eff->angle = 0.0f;
        }
        eff->angle = (4.0f * M764_RANDF()) - 2.0f;
        if (--eff->fireTime <= 0) {
            eff->fire = 0;
        }
    }
    else {
        eff->fire = 0;
        eff->fireTime = 0;
    }
    fn_1_B4E4(eff);
    cpu->unk5C = cpu->unk58;
}

void fn_1_B2FC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_B33C(M764_CPUEFF *eff, M764_CPU *cpu)
{
    s32 i;
    M764_CPU *c = cpu;
    M764_EFFECT *effect = c->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID mdlId;
    memset(eff, 0, sizeof(M764_CPUEFF));
    eff->cpu = cpu;
    eff->fire = 0;
    eff->active = 0;
    eff->on = 0;
    eff->visible = 0;
    eff->particleId = mdlId = Hu3DParticleCreate(effect->anim, 24);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
    Hu3DParticleHookSet(mdlId, fn_1_B2FC);
    Hu3DParticleBlendModeSet(mdlId, 1);
    Hu3DParticleAnimModeSet(mdlId, 0);
    particle = Hu3DData[mdlId].hookData;
    particle->emitCnt = 0;
    particle->work = NULL;
    particle->count = 1;
    for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
        eff->cnt[i] = 0;
        data->cameraBit = camera->cameraBit;
        data->scale = 0.0f;
    }
}

void fn_1_B48C(M764_CPUEFF *eff)
{
    M764_CPU *cpu = eff->cpu;
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    memset(eff, 0, sizeof(M764_CPUEFF));
}

void fn_1_B4E4(M764_CPUEFF *eff)
{
    M764_CPU *cpu = eff->cpu;
    M764_EFFECT *effect = cpu->effect;
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID particleId;
    HuVecF *sndPosP;
    s32 i;
    s32 emitted;
    s16 num;
    float r;
    float t;
    HuVecF pos;
    HuVecF scrPos;
    HuVecF sndPos;

    if (eff->on && !eff->visible) {
        eff->visible = 1;
    }
    else if (!eff->on && eff->visible) {
        particle = Hu3DData[eff->particleId].hookData;
        for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
            data->scale = 0.0f;
        }
        eff->visible = 0;
    }
    if (!eff->visible) {
        return;
    }
    if (!eff->active) {
        if (eff->fire) {
            eff->active = 1;
            if (eff->seNo < 0) {
                eff->seNo = fn_1_5DC(1744);
            }
        }
        else {
            if (eff->seNo >= 0) {
                fn_1_604(eff->seNo);
                eff->seNo = -1;
            }
            return;
        }
    }
    if (eff->active && eff->seNo >= 0) {
        Hu3D3Dto2D(&eff->pos, camera->cameraBit, &scrPos);
        sndPos = scrPos;
        sndPosP = &sndPos;
        fn_1_80C(eff->seNo, sndPosP, 0, 1);
    }
    particleId = eff->particleId;
    particle = Hu3DData[particleId].hookData;
    data = particle->data;
    emitted = FALSE;
    num = 0;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        if (eff->cnt[i] != 0) {
            t = eff->cnt[i] / 20.0f;
            r = (1100.0f * t) + (5.0f * M764_RANDF());
            pos.x = r * sin(M_PI * eff->cntAngle[i] / 180.0);
            pos.y = 0.0f;
            r = (1100.0f * t) + (5.0f * M764_RANDF());
            pos.z = r * cos(M_PI * eff->cntAngle[i] / 180.0);
            MTXMultVec(Hu3DData[cpu->mdlId0].mtx, &pos, &pos);
            VECAdd(&pos, &eff->pos, &pos);
            data->cameraBit = camera->cameraBit;
            data->scale = (100.0f + (100.0f * (t * t))) + (20.0f * M764_RANDF());
            data->color.r = 48.0f + (16.0f * (1.0f - t));
            data->color.g = 8.0f + (8.0f * (1.0f - t));
            data->color.b = 8.0f + (8.0f * (1.0f - t));
            data->color.a = (t < 0.8f) ? 255 : (u8)(255.0f * (1.0f - ((t - 0.8f) / 0.2f)));
            if (pos.z > 0.0f) {
                data->color.a = 0;
            }
            if (data->pos.z < 0.0f && pos.z >= 0.0f && ((pos.x >= 0.0f) ? pos.x : -pos.x) < 580.0f) {
                fn_1_3054(effect, &pos);
            }
            data->pos.x = pos.x;
            data->pos.y = pos.y;
            data->pos.z = pos.z;
            cpu->unk124++;
            if (eff->cnt[i]++ > 20) {
                eff->cntAngle[i] = 0.0f;
                eff->cnt[i] = 0;
                data->scale = 0.0f;
            }
            num++;
        }
        else {
            if (eff->fire && !emitted) {
                eff->cntAngle[i] = eff->angle;
                eff->cnt[i] = 1;
                emitted = TRUE;
            }
            data->scale = 0.0f;
        }
    }
    if (num == 0 && !eff->fire && eff->active) {
        eff->active = 0;
    }
    eff->time++;
}
