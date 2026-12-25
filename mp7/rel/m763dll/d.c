#include "REL/nomath.h"
#include "REL/m763dll.h"

extern M763_WORK *lbl_1_bss_0;

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))
#define RAND01() ((frand() % 65535) / 65535.0f)
#define DIF(a, b, c, d) ((pad->dif == 0) ? (a) : ((pad->dif == 1) ? (b) : ((pad->dif == 3) ? (c) : (d))))

u8 lbl_1_data_150[5][18] = {
    { 1, 0, 2, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
    { 1, 0, 3, 0, 0, 0, 1, 0, 0, 0, 0, 2, 1, 0, 0, 0, 0, 2 },
    { 2, 2, 3, 0, 0, 0, 1, 0, 5, 0, 2, 2, 2, 8, 9, 0, 2, 2 },
    { 2, 2, 1, 0, 0, 0, 2, 2, 7, 0, 3, 0, 0, 2, 5, 0, 2, 2 },
    { 3, 0, 2, 5, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
};

s32 fn_1_5540(M763_PAD *pad, float limit);
M763_PLAYER *fn_1_62A4(M763_PLAYER *self, HuVecF *pos);
s32 fn_1_63AC(M763_PAD *pad, s16 mdlA, s16 mdlB, float x);
s32 fn_1_6E00(M763_PAD *pad);
s32 fn_1_8378(M763_PAD *pad, float limit);
s32 fn_1_8D74(M763_PAD *pad, float limit);

#define STICK_TAIL(k)                                    \
    pad->stkXF += k * (vx - pad->stkXF);                 \
    pad->stkYF += k * (vz - pad->stkYF);                 \
    pad->stkXF = CLAMP(pad->stkXF, -1.0f, 1.0f);         \
    pad->stkYF = CLAMP(pad->stkYF, -1.0f, 1.0f);         \
    pad->stkX = (s8)(56.0f * pad->stkXF);                \
    pad->stkY = (s8)(56.0f * -pad->stkYF);               \
    pad->subTime++

#define PAD_RESET()          \
    pad->btnDown = 0;        \
    pad->stkX = 0;           \
    pad->stkY = 0;           \
    pad->btn = 0;            \
    pad->stkXF = 0.0f;       \
    pad->stkYF = 0.0f;       \
    pad->subMode = 0;        \
    pad->subTime = 0

#define STICK_ZERO()             \
    pad->stkXF = vx = 0.0f;      \
    pad->stkYF = vz = 0.0f

#define STEER(v)                          \
    PSVECSubtract(&pad->target, player->unk54, &v); \
    v.y = 0.0f;                           \
    dist = PSVECMag(&v);                  \
    if (ABS(dist) > 0.0f) {               \
        PSVECNormalize(&v, &v);           \
        vx = v.x;                         \
        vz = v.z;                         \
    }

#define AVOID_NEAR()                                                                                                                       \
    if (player->nearest && player->nearDist < 200.0f && ABS(player->unk54->z - player->nearest->unk54->z) < 120.0f) {                \
        pad->target.z = player->unk54->z + ((player->unk54->z < player->nearest->unk54->z) ? -30.0f : 30.0f);                              \
        pad->target.z = CLAMP(pad->target.z, -400.0f, 400.0f);                                                                             \
    }

void fn_1_4C54(M763_PAD *pad)
{
    M763_PLAYER *player = pad->player;
    M763_WORK *work = player->work;
    M763_EFFECT *effect = &work->effect;
    pad->btnDown = 0;
    pad->stkX = 0;
    pad->stkY = 0;
    pad->btn = 0;
    pad->rate = player->unk54->x - effect->unk10;
    pad->rate = (pad->rate < 0.0f) ? ((pad->rate / 660.0f > 0.0f) ? 0.0f : ((pad->rate / 660.0f < -1.0f) ? -1.0f : pad->rate / 660.0f))
                                   : ((pad->rate / 660.0f > 1.0f) ? 1.0f : ((pad->rate / 660.0f < 0.0f) ? 0.0f : pad->rate / 660.0f));
    switch (pad->mode) {
        case 0:
            pad->stkX = 0;
            pad->stkY = 0;
            break;
        case 10:
            pad->prob = DIF(0.9f, 0.8f, 0.3f, 0.4f);
            if (player->unk54->x >= 2325.0f && player->unk54->x < 3675.0f) {
                pad->prob = DIF(0.9f, 0.9f, 0.6f, 0.7f);
            }
            if (fn_1_5540(pad, 5250.0f)) {
                pad->time = 0;
                pad->mode = 20;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 20:
            pad->prob = DIF(0.6f, 0.6f, 0.1f, 0.2f);
            if (fn_1_63AC(pad, -1, effect->mdlId1C[5], 5775.0f)) {
                pad->time = 0;
                pad->mode++;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 21:
            if (fn_1_63AC(pad, effect->mdlId1C[5], effect->mdlId1C[6], 6200.0f)) {
                pad->time = 0;
                pad->mode++;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 22:
            if (fn_1_63AC(pad, effect->mdlId1C[6], effect->mdlId1C[7], 6625.0f)) {
                pad->time = 0;
                pad->mode++;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 23:
            if (fn_1_63AC(pad, effect->mdlId1C[7], -1, 6900.0f)) {
                pad->time = 0;
                pad->mode = 30;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 30:
            pad->prob = DIF(0.9f, 0.9f, 0.4f, 0.5f);
            if (fn_1_5540(pad, 8200.0f)) {
                pad->time = 0;
                pad->mode = 40;
                pad->subMode = pad->subTime = 0;
            }
            break;
        case 40:
            pad->prob = DIF(1.0f, 0.9f, 0.4f, 0.6f);
            if (fn_1_6E00(pad)) {
                pad->time = 0;
                pad->mode = 50;
            }
            break;
        case 50:
            pad->prob = DIF(0.6f, 0.6f, 0.1f, 0.2f);
            if (player->unk54->x < 12000.0f) {
                pad->prob = 1.0f;
            }
            if (fn_1_8378(pad, 13500.0f)) {
                pad->time = 0;
                pad->mode = 60;
            }
            break;
        case 60:
            pad->prob = DIF(0.7f, 0.7f, 0.3f, 0.4f);
            if (fn_1_8D74(pad, 16700.0f)) {
                pad->time = 0;
                pad->mode = 10;
                pad->subMode = pad->subTime = 0;
            }
            break;
    }
    pad->ratePrev = pad->rate;
    pad->time++;
}

s32 fn_1_5540(M763_PAD *pad, float limit)
{
    float dist;
    float vx;
    float vz;
    M763_PLAYER *player;
    M763_PLAYER *near;
    M763_WORK *work;
    M763_EFFECT *effect;
    HuVecF vec;

    player = pad->player;
    near = player->nearest;
    work = player->work;
    effect = &work->effect;
    vx = vz = 0.0f;
    switch (pad->subMode) {
        case 0:
            pad->probStart = pad->prob;
            pad->wait = 20.0f * DIF(0.4f, 0.8f, 1.5f, 1.0f);
            pad->wait = (pad->wait == 0) ? 0 : frand() % pad->wait;
            pad->subMode++;
            pad->subTime = 0;
        case 1:
            if (pad->time >= pad->wait) {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 2:
            if (pad->rate < pad->probStart) {
                pad->target.x = effect->unk10 + 660.0f * (pad->prob + (1.0f - pad->prob) * RAND01());
                if (pad->target.x > limit) {
                    pad->target.x = limit;
                }
                pad->target.y = 0.0f;
                if (RAND01() < 0.5f) {
                    pad->target.z = player->unk54->z;
                }
                else {
                    pad->target.z = player->unk54->z + 200.0f * (2.0f * RAND01() - 1.0f);
                }
                if ((pad->dif == 1 || pad->dif == 0) && pad->target.x >= 2325.0f && pad->target.x < 3675.0f && fn_1_F3FC(&pad->target, &vec)) {
                    pad->target.x += vec.x;
                    pad->target.z += vec.z;
                    pad->stkXF = vx;
                    pad->stkYF = vz;
                }
                if (near) {
                    if (player->nearDist < 150.0f && player->unk54->x < near->unk54->x) {
                        pad->target.x = 100.0f + near->unk54->x;
                        pad->target.z += (near->unk54->z < player->unk54->z) ? 100.0f : -100.0f;
                    }
                    else if (player->nearDist < 250.0f && ABS(player->unk54->z - player->nearest->unk54->z) < 150.0f) {
                        pad->target.z = player->unk54->z + ((player->unk54->z < player->nearest->unk54->z) ? -50.0f : 50.0f);
                    }
                }
                pad->target.z = CLAMP(pad->target.z, -400.0f, 400.0f);
                pad->subMode = 10;
                pad->subTime = 0;
            }
            break;
        case 10:
            AVOID_NEAR();
            if (pad->target.x >= 2325.0f && pad->target.x < 3675.0f && fn_1_F3FC(&pad->target, &vec)) {
                pad->target.x += vec.x;
                pad->target.z += vec.z;
                pad->target.z = CLAMP(pad->target.z, -400.0f, 400.0f);
            }
            STEER(vec);
            if (dist < 50.0f || pad->target.x < -660.0f + effect->unk10 || (pad->ratePrev >= -0.9f && pad->rate < -0.9f)) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            break;
        case 20:
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 21:
            pad->btn |= 0x100;
            STEER(vec);
            pad->stkXF = vx;
            pad->stkYF = vz;
            if (dist < 50.0f || player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 22:
            if (player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            break;
    }
    STICK_TAIL(0.1f);
    if (player->unk54->x >= limit - 55.0f) {
        PAD_RESET();
        if (player->mgPlayer->mode != 1) {
            return 1;
        }
    }
    return 0;
}

#pragma auto_inline on
M763_PLAYER *fn_1_62A4(M763_PLAYER *self, HuVecF *pos)
{
    M763_WORK *work = lbl_1_bss_0;
    M763_PLAYER *result = NULL;
    float min = 9999.99f;
    float dist;
    s32 i;
    HuVecF d;
    for (i = 0; i < 4; i++) {
        if (self == &work->player[i]) {
            continue;
        }
        PSVECSubtract(pos, work->player[i].unk54, &d);
        d.y = 0.0f;
        dist = PSVECMag(&d);
        if (dist < 80.0f && dist < min) {
            result = &work->player[i];
            min = dist;
        }
    }
    return result;
}
#pragma auto_inline reset

s32 fn_1_63AC(M763_PAD *pad, s16 mdlA, s16 mdlB, float x)
{
    float dist;
    float tA;
    float tB;
    float vx;
    float vz;
    M763_PLAYER *player;
    M763_PLAYER *near;
    M763_WORK *work;
    M763_EFFECT *effect;
    HuVecF vec;

    player = pad->player;
    near = player->nearest;
    work = player->work;
    effect = &work->effect;
    tA = tB = 0.0f;
    if (mdlA >= 0) {
        tA = Hu3DMotionTimeGet(mdlA) / Hu3DMotionMaxTimeGet(mdlA);
    }
    if (mdlB >= 0) {
        tB = Hu3DMotionTimeGet(mdlB) / Hu3DMotionMaxTimeGet(mdlB);
    }
    vx = vz = 0.0f;
    switch (pad->subMode) {
        case 0:
            pad->probStart = pad->prob;
            pad->subMode++;
            pad->subTime = 0;
        case 1:
            if (pad->rate >= pad->probStart) {
                break;
            }
            if (mdlA < 0 && mdlB >= 0) {
                if (tB > 0.8f && tB < 0.9f) {
                    pad->subMode = 10;
                    pad->subTime = 0;
                }
            }
            else if (mdlA >= 0 && mdlB >= 0) {
                if (ABS(0.5f - tA) < 0.2f && ABS(0.8f - tB) < 0.2f) {
                    pad->subMode = 10;
                    pad->subTime = 0;
                }
            }
            else if (mdlA >= 0 && mdlB < 0) {
                if (tA > 0.2f && tA < 0.7f) {
                    pad->subMode = 10;
                    pad->subTime = 0;
                }
            }
            else {
                return 1;
            }
            break;
        case 10:
            pad->wait = 20.0f * DIF(0.1f, 0.1f, 0.5f, 0.2f);
            pad->wait = (pad->wait == 0) ? 0 : frand() % pad->wait;
            pad->subMode++;
            pad->subTime = 0;
        case 11:
            if (pad->subTime >= pad->wait) {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 12:
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->btn |= 0x100;
                pad->target.x = x;
                pad->target.z = player->unk54->z;
                pad->target.z = CLAMP(pad->target.z, -400.0f, 400.0f);
                if (pad->dif == 1 && RAND01() < 0.015f) {
                    pad->target.x -= 100.0f;
                }
                else if (pad->dif == 2 && RAND01() < 0.04f) {
                    pad->target.x -= 100.0f;
                }
                else if (pad->dif == 3 && RAND01() < 0.08f) {
                    pad->target.x -= 100.0f;
                }
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 13:
            pad->btn |= 0x100;
            STEER(vec);
            pad->stkXF = vx;
            pad->stkYF = vz;
            if (dist < 50.0f || player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 14:
            if (player->mgPlayer->mode != 1) {
                PAD_RESET();
                return 1;
            }
            break;
    }
    STICK_TAIL(0.1f);
    if (player->unk54->x >= x) {
        PAD_RESET();
        if (player->mgPlayer->mode != 1) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_6E00(M763_PAD *pad)
{
    float dist;
    float vx;
    float vz;
    float lim;
    M763_PLAYER *player;
    M763_PLAYER *near;
    M763_WORK *work;
    M763_EFFECT *effect;
    M763_PLAYER *other;
    s16 gx;
    s16 gz;
    s32 ok;
    s32 i;
    HuVecF dir;
    HuVecF pos;

    player = pad->player;
    near = player->nearest;
    work = player->work;
    effect = &work->effect;
    player->gridX = gx = (vz = (vz = player->unk54->x - (vx = 8062.5f)) / (vx = 187.5f));
    player->gridZ = gz = (400.0f + player->unk54->z) / 160.0f;
    vx = vz = 0.0f;
    switch (pad->subMode) {
        case 0:
            pad->subMode = 10;
            pad->subTime = 0;
        case 10:
            pad->probStart = pad->prob;
            pad->subMode++;
            pad->subTime = 0;
        case 11:
            if (pad->rate >= pad->probStart) {
                break;
            }
            if (gx >= 17) {
                pad->stkXF = pad->stkYF = 0.0f;
                pad->subMode = 30;
                pad->subTime = 0;
                break;
            }
            pad->target.x = player->unk54->x;
            pad->target.z = player->unk54->z;
            switch (lbl_1_data_150[gz][gx]) {
                case 1:
                    pos.x = player->unk54->x;
                    pos.y = 0.0f;
                    pos.z = 160.0f * (gz + 1) - 320.0f;
                    pad->subMode++;
                    pad->subTime = 0;
                    break;
                case 2:
                    pos.x = 8156.25f + 187.5f * (gx + 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    pad->subMode++;
                    pad->subTime = 0;
                    break;
                case 3:
                    pos.x = player->unk54->x;
                    pos.y = 0.0f;
                    pos.z = 160.0f * (gz - 1) - 320.0f;
                    pad->subMode++;
                    pad->subTime = 0;
                    break;
                case 4:
                    pos.x = 8156.25f + 187.5f * (gx - 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    pad->subMode++;
                    pad->subTime = 0;
                    break;
                case 5:
                    pos.x = 8156.25f + 187.5f * (gx + 2);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    pad->subMode = 20;
                    pad->subTime = 0;
                    break;
                case 6:
                    pos.x = 8156.25f + 187.5f * (gx + 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    if (fn_1_62A4(player, &pos)) {
                        pos.x = player->unk54->x;
                        pos.y = 0.0f;
                        pos.z = 160.0f * (gz - 1) - 320.0f;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    else {
                        pos.x = 8156.25f + 187.5f * (gx + 1);
                        pos.y = 0.0f;
                        pos.z = player->unk54->z;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    break;
                case 7:
                    pos.x = 8156.25f + 187.5f * (gx - 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    if (fn_1_62A4(player, &pos)) {
                        pos.x = player->unk54->x;
                        pos.y = 0.0f;
                        pos.z = 160.0f * (gz - 1) - 320.0f;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    else {
                        pos.x = 8156.25f + 187.5f * (gx + 2);
                        pos.y = 0.0f;
                        pos.z = player->unk54->z;
                        pad->subMode = 20;
                        pad->subTime = 0;
                    }
                    break;
                case 8:
                    pos.x = 8156.25f + 187.5f * (gx + 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    if (fn_1_62A4(player, &pos)) {
                        pos.x = player->unk54->x;
                        pos.y = 0.0f;
                        pos.z = 160.0f * (gz + 1) - 320.0f;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    else {
                        pos.x = 8156.25f + 187.5f * (gx + 1);
                        pos.y = 0.0f;
                        pos.z = player->unk54->z;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    break;
                case 9:
                    pos.x = 8156.25f + 187.5f * (gx - 1);
                    pos.y = 0.0f;
                    pos.z = player->unk54->z;
                    if (fn_1_62A4(player, &pos)) {
                        pos.x = player->unk54->x;
                        pos.y = 0.0f;
                        pos.z = 160.0f * (gz + 1) - 320.0f;
                        pad->subMode++;
                        pad->subTime = 0;
                    }
                    else {
                        pos.x = 8156.25f + 187.5f * (gx + 2);
                        pos.y = 0.0f;
                        pos.z = player->unk54->z;
                        pad->subMode = 20;
                        pad->subTime = 0;
                    }
                    break;
            }
            if (fn_1_62A4(player, &pos)) {
                pad->subMode = 10;
                pad->subTime = 0;
                break;
            }
            if (pad->subMode == 20) {
                pos.x += 50.0f;
            }
            pad->target = pos;
            break;
        case 12:
            STEER(dir);
            lim = 20.0f;
            if (near && player->nearDist < 90.0f && (player->pad.mode != 40 || player->pad.subMode < 20)) {
                lim = 100.0f;
            }
            if (dist < lim) {
                pad->subMode = 10;
                pad->subTime = 0;
            }
            break;
        case 20:
            ok = 1;
            if (pad->rate > 0.0f) {
                if (pad->rate > 0.75f) {
                    ok = 0;
                }
                if (player->mgPlayer->stunTime > 0.0f) {
                    ok = 0;
                }
                for (i = 0; i < 4; i++) {
                    other = &work->player[i];
                    PSVECSubtract(other->unk54, player->unk54, &dir);
                    dir.y = 0.0f;
                    dist = PSVECMag(&dir);
                    if (other->pad.mode == 40 && other->pad.subMode >= 20 && player->unk54->x < other->unk54->x && player->gridZ == other->gridZ && other->unk64 == 0 && other != player) {
                        ok = 0;
                    }
                }
            }
            if (ok) {
                pad->subMode++;
                pad->subTime = 0;
            }
            else {
                pad->subMode = 10;
                pad->subTime = 0;
            }
            break;
        case 21:
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->btn |= 0x100;
                pad->subMode++;
                pad->subTime = 0;
            }
            STEER(dir);
            pad->stkXF = vx;
            pad->stkYF = vz;
            break;
        case 22:
            pad->btn |= 0x100;
            STEER(dir);
            pad->stkXF = vx;
            pad->stkYF = vz;
            if (40.0f + pad->target.x < player->unk54->x && player->mgPlayer->mode == 1) {
                pad->target.x += 187.5f;
            }
            else if (dist < 20.0f || player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 23:
            if (player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode = 10;
                pad->subTime = 0;
            }
            break;
        case 30:
            if (player->mgPlayer->mode != 1) {
                PAD_RESET();
                return 1;
            }
            break;
        case 40:
            break;
    }
    STICK_TAIL(0.4f);
    return 0;
}

s32 fn_1_8378(M763_PAD *pad, float limit)
{
    float dist;
    float vx;
    float vz;
    M763_PLAYER *player;
    M763_PLAYER *near;
    M763_WORK *work;
    M763_EFFECT *effect;
    HuVecF vec;

    player = pad->player;
    near = player->nearest;
    work = player->work;
    effect = &work->effect;
    vx = vz = 0.0f;
    switch (pad->subMode) {
        case 0:
            pad->probStart = pad->prob;
            pad->wait = frand() % 10;
            pad->subMode++;
            pad->subTime = 0;
        case 1:
            if (pad->time >= pad->wait) {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 2:
            if (pad->rate < pad->probStart) {
                pad->target.x = effect->unk10 + 660.0f * (pad->prob + (1.0f - pad->prob) * RAND01());
                if (pad->target.x > limit) {
                    pad->target.x = limit;
                }
                pad->target.y = 0.0f;
                pad->target.z = player->unk54->z;
                pad->subMode = 10;
                pad->subTime = 0;
            }
            if (fn_1_E9CC(player->unk54)) {
                pad->subMode = 20;
                pad->subTime = 0;
            }
            break;
        case 10:
            AVOID_NEAR();
            STEER(vec);
            if (dist < 50.0f || pad->target.x < -660.0f + effect->unk10 || (pad->ratePrev >= -0.9f && pad->rate < -0.9f)) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            if (fn_1_E9CC(player->unk54)) {
                pad->subMode = 20;
                pad->subTime = 0;
            }
            break;
        case 20:
            pad->stkXF = vx = 0.5f;
            pad->stkYF = vz = 0.0f;
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->btn |= 0x100;
                pad->subMode++;
                pad->subTime = 0;
                if (pad->dif == 1 && RAND01() < 0.015f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
                else if (pad->dif == 2 && RAND01() < 0.04f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
                else if (pad->dif == 3 && RAND01() < 0.08f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
            }
            break;
        case 21:
            pad->stkXF = vx = 0.5f;
            pad->stkYF = vz = 0.0f;
            pad->btn |= 0x100;
            if (player->mgPlayer->mode != 1) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            break;
    }
    STICK_TAIL(0.1f);
    if (player->unk54->x >= limit - 55.0f) {
        PAD_RESET();
        if (player->mgPlayer->mode != 1) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_8D74(M763_PAD *pad, float limit)
{
    float dist;
    float vx;
    float vz;
    M763_PLAYER *player;
    M763_PLAYER *near;
    M763_WORK *work;
    M763_EFFECT *effect;
    HuVecF vec;

    player = pad->player;
    near = player->nearest;
    work = player->work;
    effect = &work->effect;
    vx = vz = 0.0f;
    switch (pad->subMode) {
        case 0:
            pad->probStart = pad->prob;
            pad->wait = frand() % 10;
            pad->subMode++;
            pad->subTime = 0;
        case 1:
            if (pad->time >= pad->wait) {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 2:
            if (pad->time >= pad->wait) {
                pad->subMode++;
                pad->subTime = 0;
            }
            break;
        case 3:
            if (pad->rate < pad->probStart) {
                pad->target.x = effect->unk10 + 660.0f * (pad->prob + (1.0f - pad->prob) * RAND01());
                if (pad->target.x > limit) {
                    pad->target.x = limit;
                }
                pad->target.y = 0.0f;
                pad->target.z = player->unk54->z;
                pad->subMode = 10;
                pad->subTime = 0;
            }
            if (fn_1_E250(player->unk54)) {
                pad->subMode = 20;
                pad->subTime = 0;
            }
            break;
        case 10:
            AVOID_NEAR();
            STEER(vec);
            if (dist < 50.0f || pad->target.x < -660.0f + effect->unk10 || (pad->ratePrev >= -0.9f && pad->rate < -0.9f)) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            if (fn_1_E250(player->unk54)) {
                pad->subMode = 20;
                pad->subTime = 0;
            }
            break;
        case 20:
            pad->stkXF = vx = -0.1f;
            pad->stkYF = vz = 0.0f;
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->btn |= 0x100;
                pad->subMode++;
                pad->subTime = 0;
                if (pad->dif == 1 && RAND01() < 0.015f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
                else if (pad->dif == 2 && RAND01() < 0.04f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
                else if (pad->dif == 3 && RAND01() < 0.08f) {
                    STICK_ZERO();
                    pad->subMode = 0;
                    pad->subTime = 0;
                }
            }
            break;
        case 21:
            pad->stkXF = vx = -0.1f;
            pad->stkYF = vz = 0.0f;
            pad->btn |= 0x100;
            if (player->mgPlayer->mode != 1 || !fn_1_E250(player->unk54)) {
                STICK_ZERO();
                pad->subMode = 0;
                pad->subTime = 0;
            }
            break;
    }
    STICK_TAIL(0.2f);
    if (player->unk54->x >= limit - 55.0f) {
        PAD_RESET();
        if (player->mgPlayer->mode != 1) {
            return 1;
        }
    }
    return 0;
}
