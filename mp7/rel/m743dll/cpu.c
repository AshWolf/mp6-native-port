/* math.h is kept out: its sqrtf static doubles are not in cpu.c's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/m743dll.h"

void fn_1_9A0C(M743_WORK *work, M743_CPU *cpu)
{
    cpu->mode = 0;
    cpu->unk24 = 0;
    cpu->found = 0;
    cpu->num = 0;
    cpu->target = -1;
    cpu->btn = 0;
    cpu->stkX = cpu->stkY = 0;
}

void fn_1_9A4C(M743_WORK *work, M743_CPU *cpu)
{
    cpu->mode = 0;
    cpu->num = 0;
    cpu->target = -1;
    cpu->btn = 0;
    cpu->stkX = cpu->stkY = 0;
}

void fn_1_9A7C(M743_WORK *work, M743_CPU *cpu)
{
    s32 waitTbl[4] = { 25, 25, 20, 10 };
    s32 rateTbl[4] = { 50, 20, 20, 10 };
    s32 rnd;
    M743_HOOK *hook;

    fn_1_9DA8(cpu, 0);
    fn_1_9DB0(cpu, 0, 0);
    switch (cpu->mode) {
        case 0:
            cpu->wait = frandmod(waitTbl[cpu->dif]);
            cpu->mode = 1;
        case 1:
            if (cpu->wait != 0) {
                cpu->wait--;
                break;
            }
            fn_1_9E88(work, cpu);
            if (fn_1_A008(work, cpu) == 1) {
                rnd = frandmod(100);
                if (rateTbl[cpu->dif] > rnd) {
                    fn_1_A2C4(work, cpu);
                }
                cpu->mode = 2;
            }
            break;
        case 2:
            if (cpu->target != -1 && fn_1_9FC4(work, cpu, cpu->target) != 2) {
                cpu->mode = 0;
                break;
            }
            if (fn_1_A444(work, cpu) == 1 && cpu->dif >= 2) {
                cpu->mode = 0;
                break;
            }
            if (fn_1_A4B4(work, cpu) < 35.0f) {
                cpu->mode = 3;
                cpu->wait = frandmod(waitTbl[cpu->dif]);
                break;
            }
            fn_1_9DBC(cpu, cpu->angle);
            break;
        case 3:
            if (cpu->wait != 0) {
                cpu->wait--;
                break;
            }
            rnd = frandmod(100);
            if (rnd < rateTbl[cpu->dif]) {
                cpu->mode = 1;
                break;
            }
            fn_1_9DA8(cpu, 0x100);
            cpu->mode = 4;
            break;
        case 4:
            hook = fn_1_A5DC(work, cpu);
            if (hook == NULL) {
                cpu->mode = 3;
                break;
            }
            if (hook->unkC == 1) {
                break;
            }
            if (hook->unk10 != 0) {
                cpu->time = cpu->player->unk170 + frandmod(3) * 15;
                cpu->mode = 5;
            }
            else {
                cpu->mode = 0;
            }
            break;
        case 5:
            if (cpu->time != 0) {
                cpu->time--;
                break;
            }
            cpu->mode = 3;
            break;
    }
}

void fn_1_9DA8(M743_CPU *cpu, s32 btn)
{
    cpu->btn = btn;
}

void fn_1_9DB0(M743_CPU *cpu, s32 x, s32 y)
{
    cpu->stkX = x;
    cpu->stkY = y;
}

void fn_1_9DBC(M743_CPU *cpu, float angle)
{
    s32 x;
    s32 y;
    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    cpu->stkX = x;
    cpu->stkY = y;
}

void fn_1_9E88(M743_WORK *work, M743_CPU *cpu)
{
    s32 i;
    M743_ITEM *item;
    float len;
    HuVecF dir;

    cpu->num = 0;
    cpu->target = -1;
    for (i = 0; i < 34; i++) {
        item = &work->item[i];
        if (item->mode == 0 || item->mode == 3 || item->mode == 4) {
            continue;
        }
        if (item->unkC == 1) {
            continue;
        }
        if (item->team != cpu->info->team) {
            continue;
        }
        PSVECSubtract(&item->pos, &cpu->player->pos, &dir);
        dir.y = 0.0f;
        len = PSVECMag(&dir);
        cpu->dist[cpu->num] = len;
        cpu->itemNo[cpu->num] = item->no;
        cpu->skip[cpu->num] = 0;
        cpu->num++;
    }
}

s32 fn_1_9FC4(M743_WORK *work, M743_CPU *cpu, s32 target)
{
    s32 mode = 0;
    if (cpu->target != -1) {
        mode = work->item[cpu->itemNo[cpu->target]].mode;
    }
    return mode;
}

s32 fn_1_A008(M743_WORK *work, M743_CPU *cpu)
{
    M743_TEAM *team;
    float maxLen;
    HuVecF pos;
    HuVecF dir;
    s32 i;
    s32 best;
    s32 best2;
    float minLen;
    float len;

    team = &work->team[cpu->info->team];
    cpu->found = 0;
    cpu->target = -1;
retry:
    best = -1;
    for (i = 0; i < cpu->num; i++) {
        if (best == -1 || minLen > cpu->dist[i]) {
            if (cpu->skip[i] == 0 || cpu->dif < 2) {
                minLen = cpu->dist[i];
                best = i;
            }
        }
    }
    if (best != -1) {
        pos = work->item[cpu->itemNo[best]].pos;
        PSVECSubtract(&pos, &cpu->partner->player->pos, &dir);
        dir.y = 0.0f;
        len = PSVECMag(&dir);
        if (minLen > len && cpu->dif >= 2) {
            cpu->skip[best] = 1;
            goto retry;
        }
        cpu->found = 1;
        cpu->targetPos = work->item[cpu->itemNo[best]].pos;
        cpu->target = best;
    } else if (cpu->num > 1) {
        best2 = -1;
        for (i = 0; i < cpu->num; i++) {
            if (best2 == -1 || best2 < cpu->dist[i]) {
                if (cpu->partner->target == -1 || cpu->partner->itemNo[cpu->partner->target] != cpu->itemNo[i]) {
                    maxLen = cpu->dist[i];
                    best2 = i;
                }
            }
        }
        if (best2 != -1) {
            cpu->found = 1;
            cpu->targetPos = work->item[cpu->itemNo[best2]].pos;
            cpu->target = best2;
        }
    }
    return cpu->found;
}

void fn_1_A2C4(M743_WORK *work, M743_CPU *cpu)
{
    float angle;
    float len;
    HuVecF pos;

    cpu->target = -1;
    angle = frandmod(360) - 180;
    len = frandmod(300) + 35;
    pos = cpu->targetPos;
    pos.x += len * sin(M_PI * angle / 180.0);
    pos.z -= len * cos(M_PI * angle / 180.0);
    cpu->targetPos = fn_1_3C5C(cpu->info->team, pos);
}

s32 fn_1_A444(M743_WORK *work, M743_CPU *cpu)
{
    s32 result = 0;
    if (cpu->partner->target != -1 && cpu->target != -1 && cpu->itemNo[cpu->target] == cpu->partner->itemNo[cpu->partner->target]) {
        result = 1;
    }
    return result;
}

float fn_1_A4B4(M743_WORK *work, M743_CPU *cpu)
{
    float angle = 0.0f;
    float len;
    HuVecF dir;

    PSVECSubtract(&cpu->targetPos, &cpu->player->pos, &dir);
    dir.y = 0.0f;
    len = PSVECMag(&dir);
    if (len > 1.0f) {
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
    }
    cpu->angle = angle;
    cpu->len = len;
    return len;
}

M743_HOOK *fn_1_A5DC(M743_WORK *work, M743_CPU *cpu)
{
    M743_HOOK *hook = NULL;
    s32 i;
    for (i = 0; i < 2; i++) {
        if (cpu->player->hook[i].unkC != 0) {
            hook = &cpu->player->hook[i];
            break;
        }
    }
    return hook;
}
