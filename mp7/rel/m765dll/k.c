#include "REL/nomath.h"
#include "REL/m765dll.h"
#include "game/frand.h"

extern s16 lbl_1_bss_1B8;

void fn_1_EA80(M765_PAD *pad);

void fn_1_E350(M765_PAD *pad, M765_PLAYER *player)
{
    M765_PLAYER *p = player;
    memset(pad, 0, sizeof(M765_PAD));
    pad->player = player;
    pad->type = GwPlayerConf[p->no].type;
    pad->dif = (GwPlayerConf[p->no].comDif == 3) ? 0 : (GwPlayerConf[p->no].comDif == 2) ? 1 : (GwPlayerConf[p->no].comDif == 1) ? 2 : 3;
    pad->target = 240.0f + 80.0f * ((frand() % 65535) / 65535.0f) - 40.0f;
    lbl_1_bss_1B8 = frand() & 0xFFFF;
}

void fn_1_E4E4(M765_PAD *pad)
{
    memset(pad, 0, sizeof(M765_PAD));
}

void fn_1_E514(M765_PAD *pad)
{
    M765_PLAYER *player = pad->player;
    M765_WORK *work = player->work;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    M765_CPU *cpu;
    float dist;
    float limit;
    HuVecF dir;
    pad->near = 0;
    for (i = 0; i < 3; i++) {
        cpu = &effect->cpu[i];
        if (cpu->active) {
            VECSubtract(player->unk60, &cpu->pos2, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 150.0f) {
                pad->near = 1;
                break;
            }
        }
    }
    pad->stkX = 0;
    pad->stkY = 0;
    pad->btnDown = 0;
    pad->btn = 0;
    switch (pad->mode) {
        case 0:
            if (player->nearest && player->nearDist < 300.0f && player->unk60->z < player->nearest->unk60->z) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->near) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->time > pad->wait) {
                limit = 480.0f * (1.0f - effect->unk13A0);
                pad->target = (pad->dif == 0) ? (192.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                    : (pad->dif == 1) ? (264.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                    : (pad->dif == 2) ? (312.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                                      : (360.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f);
                if (pad->target > limit - 100.0f) {
                    pad->target = limit - 100.0f;
                }
                pad->time = 0;
                pad->wait = 0;
                pad->mode++;
            }
            break;
        case 1:
            if (player->nearest && player->nearDist < 300.0f && player->unk60->z < player->nearest->unk60->z) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->near) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (player->unkD8.y > pad->target) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            break;
        case 10:
            fn_1_EA80(pad);
            break;
    }
    pad->time++;
}

#define M765_RAILPTR(effect, n) (((n) < 0) ? (M765_RAIL *)NULL : ((n) >= 100) ? &(effect)->railB[(n) - 100] : &(effect)->railA[(n)])
#define M765_PAD_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M765_PAD_CLAMP(v, min, max) ((v) > (max) ? (max) : (v) < (min) ? (min) : (v))
#define M765_PAD_RESET(pad, w) \
    do {                       \
        (pad)->wait = (w);     \
        (pad)->mode = 0;       \
        (pad)->time = 0;       \
        (pad)->subMode = 0;    \
        (pad)->time2 = 0;      \
    } while (0)

void fn_1_EA80(M765_PAD *pad)
{
    M765_PLAYER *player = pad->player;
    M765_WORK *work = player->work;
    M765_EFFECT *effect = &work->effect;
    HuVecF up;
    HuVecF goal;
    HuVecF diff;
    HuVecF side;
    HuVecF cur;
    HuVecF temp;
    float stkDirX;
    float stkDirZ;
    float dist;
    float ofs;
    float limit;
    float rate;
    M765_RAIL *rail;
    M765_CPU *cpu;
    s32 i;
    HuVecF *src;

    up = (HuVecF) { 0.0f, 1.0f, 0.0f };
    stkDirX = stkDirZ = 0.0f;
    switch (pad->subMode) {
        case 0:
            if (player->mgPlayer->mode == 1) {
                break;
            }
            if (player->unk70 < 0) {
                if (player->unk60->x < 0.0f) {
                    src = &effect->railA[0].pos;
                }
                else {
                    src = &effect->railA[2].pos;
                }
                goal = *src;
                if (player->unk60->z > 3900.0f) {
                    VECSubtract(&goal, player->unk60, &diff);
                    diff.y = 0.0f;
                    dist = VECMag(&diff);
                    if (M765_PAD_ABS(dist) >= 40.0f) {
                        VECNormalize(&diff, &diff);
                        stkDirX = diff.x;
                        stkDirZ = diff.z;
                    }
                    if (player->unk60->z < 4100.0f) {
                        pad->goal = goal;
                        pad->subMode = 10;
                        pad->time2 = 0;
                    }
                }
                else {
                    M765_PAD_RESET(pad, frandmod(15) + 15);
                }
            }
            else {
                rail = M765_RAILPTR(effect, player->unk70);
                if (rail->next[1] >= 0) {
                    if (lbl_1_bss_1B8 & 1) {
                        pad->nextRail = (player->no & 1) ? rail->next[0] : rail->next[1];
                    }
                    else {
                        pad->nextRail = (player->no & 1) ? rail->next[1] : rail->next[0];
                    }
                }
                else {
                    pad->nextRail = rail->next[0];
                }
                if (pad->nextRail < 0) {
                    rail = M765_RAILPTR(effect, player->unk70);
                    goal = rail->pos;
                    goal.z -= 160.0f;
                    VECSubtract(&goal, player->unk60, &diff);
                    diff.y = 0.0f;
                    dist = VECMag(&diff);
                    if (M765_PAD_ABS(dist) >= 40.0f) {
                        VECNormalize(&diff, &diff);
                        stkDirX = diff.x;
                        stkDirZ = diff.z;
                    }
                    if (dist < 45.0f) {
                        temp = *player->unk60;
                        temp.z -= 500.0f;
                        pad->goal = temp;
                        pad->subMode = 10;
                        pad->time2 = 0;
                    }
                }
                else if (player->unk88) {
                    pad->subMode = 2;
                    pad->time2 = 0;
                    break;
                }
                else {
                    pad->subMode++;
                    pad->time2 = 0;
                    break;
                }
            }
            if (player->nearest && player->nearDist < 200.0f && player->unk60->z > player->nearest->unk60->z) {
                M765_PAD_RESET(pad, frandmod(5) + 10);
            }
            break;
        case 1:
            if (pad->nextRail == 1000) {
                goal = (HuVecF) { 354.0f, 0.0f, -3266.0f };
            }
            else {
                goal = M765_RAILPTR(effect, pad->nextRail)->pos;
            }
            cur = M765_RAILPTR(effect, player->unk70)->pos;
            VECSubtract(&goal, &cur, &diff);
            diff.y = 0.0f;
            dist = 99999.99f;
            if (diff.x || diff.z) {
                VECNormalize(&diff, &diff);
                VECCrossProduct(&diff, &up, &side);
                ofs = (player->unk70 >= 100) ? 160.0f : 200.0f;
                VECScale(&diff, &temp, ofs);
                VECAdd(&temp, &cur, &temp);
                VECScale(&side, &diff, ((player->no / 2) & 1) ? 50.0f : -50.0f);
                VECAdd(&temp, &diff, &temp);
                VECSubtract(&temp, player->unk60, &diff);
                diff.y = 0.0f;
                dist = VECMag(&diff);
                if (M765_PAD_ABS(dist) >= 40.0f) {
                    VECNormalize(&diff, &diff);
                    stkDirX = diff.x;
                    stkDirZ = diff.z;
                }
            }
            if (dist < 45.0f) {
                temp = goal;
                VECScale(&side, &diff, ((player->no / 2) & 1) ? 50.0f : -50.0f);
                VECAdd(&temp, &diff, &temp);
                pad->goal = temp;
                pad->subMode = 10;
                pad->time2 = 0;
            }
            if (player->nearest && player->nearDist < 200.0f) {
                if (player->unk60->z > player->nearest->unk60->z) {
                    pad->dirX = pad->dirZ = stkDirX = stkDirZ = 0.0f;
                    M765_PAD_RESET(pad, frandmod(5) + 10);
                }
                else {
                    pad->dirX = stkDirX;
                    pad->dirZ = stkDirZ;
                }
            }
            break;
        case 2:
            goal = (HuVecF) { -200.0f, 0.0f, -4244.0f };
            goal.x = goal.x + 80.0f * ((float)player->no - 1.5f);
            VECSubtract(&goal, player->unk60, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (M765_PAD_ABS(dist) >= 40.0f) {
                VECNormalize(&diff, &diff);
                stkDirX = diff.x;
                stkDirZ = diff.z;
            }
            if (player->nearest && player->nearDist < 120.0f && player->unk60->z > player->nearest->unk60->z) {
                stkDirX = stkDirZ = 0.0f;
            }
            if (dist < 200.0f) {
                pad->subMode++;
                pad->time2 = 0;
            }
            break;
        case 3:
            goal = (HuVecF) { -196.0f, 0.0f, -4544.0f };
            VECSubtract(&goal, player->unk60, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (M765_PAD_ABS(dist) >= 40.0f) {
                VECNormalize(&diff, &diff);
                stkDirX = diff.x;
                stkDirZ = diff.z;
            }
            if (player->nearest && player->nearDist < 120.0f && player->unk60->z > player->nearest->unk60->z) {
                stkDirX = stkDirZ = 0.0f;
            }
            if (dist < 60.0f) {
                stkDirX = stkDirZ = 0.0f;
                if (player->unkD8.y > 144.0f) {
                    pad->goal = effect->railA[15].pos;
                    pad->subMode = 10;
                    pad->time2 = 0;
                }
            }
            break;
        case 10:
            if (player->mgPlayer->stunTime > 0.0f || player->unkD8.y < 105.6f) {
                M765_PAD_RESET(pad, frandmod(5) + 10);
                break;
            }
            limit = 480.0f * (1.0f - effect->unk13A0);
            if (player->unkD8.y < limit) {
                for (i = 0; i < 3; i++) {
                    cpu = &effect->cpu[i];
                    if (cpu->active) {
                        VECSubtract(&pad->goal, &cpu->pos2, &diff);
                        diff.y = 0.0f;
                        if (VECMag(&diff) < 150.0f) {
                            M765_PAD_RESET(pad, frandmod(5) + 10);
                            break;
                        }
                    }
                }
            }
            pad->subMode++;
            pad->time2 = 0;
            break;
        case 11:
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->flag = 0;
                pad->subMode++;
                pad->time2 = 0;
            }
            break;
        case 12:
            pad->btn |= 0x100;
            if (!pad->flag) {
                if (player->mgPlayer->actor->velY < 0.0f) {
                    pad->flag = 1;
                }
            }
            else if (player->mgPlayer->actor->velY > 0.0f) {
                pad->dirX = pad->dirZ = stkDirX = stkDirZ = 0.0f;
                pad->subMode = 15;
                pad->time2 = 0;
                break;
            }
            VECSubtract(&pad->goal, player->unk60, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (M765_PAD_ABS(dist) >= 10.0f) {
                VECNormalize(&diff, &diff);
                stkDirX = diff.x;
                stkDirZ = diff.z;
            }
            pad->dirX = stkDirX;
            pad->dirZ = stkDirZ;
            if (dist < 10.0f || player->mgPlayer->mode != 1) {
                pad->subMode++;
                pad->time2 = 0;
            }
            break;
        case 13:
            if (player->mgPlayer->mode != 1) {
                pad->subMode++;
                pad->time2 = 0;
            }
            break;
        case 14:
            pad->dirX = pad->dirZ = stkDirX = stkDirZ = 0.0f;
            M765_PAD_RESET(pad, (pad->dif == 0) ? 0 : (pad->dif == 1) ? 0 : (pad->dif == 2) ? frandmod(10) + 10 : frandmod(20) + 20);
            break;
        case 15:
            VECSubtract(&pad->goal, player->unk60, &diff);
            diff.y = 0.0f;
            if (VECMag(&diff) > 100.0f) {
                VECSubtract(&pad->goal, player->unk60, &diff);
                diff.y = 0.0f;
                dist = VECMag(&diff);
                if (M765_PAD_ABS(dist) >= 40.0f) {
                    VECNormalize(&diff, &diff);
                    stkDirX = diff.x;
                    stkDirZ = diff.z;
                }
            }
            if (player->mgPlayer->mode != 1) {
                M765_PAD_RESET(pad, (player->unkD8.y > pad->target) ? frandmod(6) : frandmod(10) + 10);
            }
            break;
    }
    if (pad->dif == 0 || pad->dif == 1) {
        if (pad->near) {
            pad->dirX = stkDirX;
            pad->dirZ = stkDirZ;
        }
        if (player->nearest && player->nearDist < 300.0f && player->unk60->z < player->nearest->unk60->z) {
            pad->dirX = stkDirX;
            pad->dirZ = stkDirZ;
        }
    }
    rate = (pad->dif == 0) ? 0.1f : (pad->dif == 1) ? 0.08f : (pad->dif == 2) ? 0.07f : 0.06f;
    pad->dirX += rate * (stkDirX - pad->dirX);
    pad->dirZ += rate * (stkDirZ - pad->dirZ);
    pad->dirX = M765_PAD_CLAMP(pad->dirX, -1.0f, 1.0f);
    pad->dirZ = M765_PAD_CLAMP(pad->dirZ, -1.0f, 1.0f);
    pad->stkX = (s8)(56.0f * pad->dirX);
    pad->stkY = (s8)(56.0f * -pad->dirZ);
    pad->time2++;
}
