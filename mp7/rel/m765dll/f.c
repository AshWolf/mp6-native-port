/* The original passes an s32 camera bit to Hu3D3Dto2D and Hu3D2Dto3D with no extsh: declare them with an int param here. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#define Hu3D2Dto3D Hu3D2Dto3D_s16
#include "REL/nomath.h"
#include "REL/m765dll.h"
#undef Hu3D3Dto2D
#undef Hu3D2Dto3D


u32 lbl_1_data_848[12] = { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00001), MP7_DATANUM(0x00B00002), MP7_DATANUM(0x00B0000A), MP7_DATANUM(0x00B00015), MP7_DATANUM(0x00B00016), MP7_DATANUM(0x00B00018), MP7_DATANUM(0x00B0001B), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0031), MP7_DATANUM(0x00AA0035), MP7_DATANUM(0x00B00013) };

extern MGPLAYER *lbl_1_bss_180[4];

void fn_1_9A88(MGACTOR *actor, int param);
void fn_1_E350(M765_PAD *pad, M765_PLAYER *player);
void fn_1_E4E4(M765_PAD *pad);
void fn_1_E514(M765_PAD *pad);
s32 fn_1_9504(M765_PLAYER *player);
void fn_1_9C1C(HuVecF *pos, s16 cameraBit, HuVecF *out);

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

void fn_1_8810(M765_PLAYER *player, s32 no, M765_WORK *work)
{
    M765_WORK *w = work;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    MGACTOR_PARAM param;
    memset(player, 0, sizeof(M765_PLAYER));
    player->work = work;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->unk74 = 0;
    player->unk7C = 0;
    player->unk5C = 0;
    fn_1_E350((M765_PAD *)&player->unk8C, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0x100;
    param.narrowHook = NULL;
    param.correctHook = fn_1_9A88;
    param.correctHookParam = (int)player;
    player->mgPlayer = lbl_1_bss_180[no] = MgPlayerCreate(no, &param, 2, camera->cameraBit, -0x1D, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    player->unk60 = &player->mgPlayer->actor->pos;
    player->unk64 = &player->mgPlayer->actor->rotY;
    player->mode = 0;
    player->unk70 = -1;
    player->unk72 = -1;
    player->mgPlayer->actor->velY = 0.0f;
    player->pos->x = player->unk60->x = 360.0f - 200.0f * no;
    player->pos->y = 0.0f;
    player->pos->z = player->unk60->z = 4400.0f;
    player->rot->y = *player->unk64 = -90.0f;
    MgActorPosSetRaw(player->mgPlayer->actor, player->pos);
    for (i = 0; i < 12; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_848[i]);
    }
    Hu3DModelShadowSet(player->mdlId);
    MgPlayerVibrateCreate(player->mgPlayer);
}

void fn_1_8AD4(M765_PLAYER *player)
{
    fn_1_E4E4((M765_PAD *)&player->unk8C);
    memset(player, 0, sizeof(M765_PLAYER));
}

s32 fn_1_8B14(M765_PLAYER *player)
{
    M765_WORK *work = player->work;
    M765_CAMERA *camera = &work->camera;
    M765_EFFECT *effect = &work->effect;
    M765_PAD *pad = (M765_PAD *)&player->unk8C;
    M765_PLAYER *other;
    M765_PLAYER *nearest;
    s32 i;
    s32 done;
    float t;
    float dist;
    float diff;
    float minDist;
    float step;
    float pan;
    float vol;
    float shiftTime;
    HuVecF dir;
    HuVecF pos3d;
    HuVecF scr;
    HuVecF scr2;
    Hu3D3Dto2D(player->pos, camera->cameraBit, &scr);
    t = 2.0f * (scr.x / 576.0f - 0.5f);
    t = (t > 1.0f) ? 1.0f : ((t < -1.0f) ? -1.0f : t);
    pan = 64.0f + 16.0f * t;
    CharModelVoicePanSet(player->charNo, pan);
    t = scr.y / 480.0f;
    t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    vol = 104.0f + 23.0f * t;
    CharModelVoiceVolSet(player->charNo, vol);
    nearest = NULL;
    minDist = 1e9f;
    for (i = 0; i < 4; i++) {
        other = &work->player[i];
        if (other != player && other->unk74 == 0 && player->unk74 == 0) {
            VECSubtract(other->pos, player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            dist = (dist < 0.0f) ? 0.0f : dist;
            if (dist < minDist) {
                minDist = dist;
                nearest = other;
            }
        }
    }
    player->nearest = nearest;
    player->nearDist = (nearest) ? minDist : 0.0f;
    if (pad->type && player->unk74 == 0) {
        fn_1_E514(pad);
        MgPlayerPadSet(player->mgPlayer, pad->stkX, pad->stkY, pad->btnDown, pad->btn);
    }
    switch (player->mode) {
        case 0:
            if (player->unk74 == 0 && player->unk78 == 0 && player->unk60->y < -180.0f) {
                player->modeTime = 0;
                player->mode = 10;
                player->time = 0;
                player->subMode = 0;
            }
            else if (player->unk60->z <= -11060.0f && player->unk60->y <= 50.0f && player->unk74 == 0 && player->mgPlayer->mode == 0) {
                fn_1_98FC(player, 0, 2);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                player->pos->y = player->unk60->y = 0.0f;
                player->unk78 = 1;
                player->modeTime = 0;
                player->mode = 30;
                player->time = 0;
                player->subMode = 0;
            }
            break;
        case 10:
            if (fn_1_9504(player)) {
                player->mode = 20;
                player->modeTime = 0;
            }
            break;
        case 20:
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            MgPlayerVibrateKill(player->mgPlayer);
            player->mode++;
            player->modeTime = 0;
            break;
        case 30:
            done = 1;
            if (player->pos->z > -11660.0f) {
                step = -10.0f;
                player->motNo = 2;
                player->motLoop = 1;
                if (player->nearest && player->nearDist < 150.0f && player->pos->z > player->nearest->pos->z) {
                    player->motNo = 0;
                    player->motLoop = 1;
                    step = 0.0f;
                }
                player->pos->z += step;
                done = 0;
            }
            diff = (180.0f - player->rot->y > 180.0f) ? (180.0f - player->rot->y - 360.0f) : ((180.0f - player->rot->y <= -180.0f) ? (360.0f + (180.0f - player->rot->y)) : (180.0f - player->rot->y));
            if (ABS(diff) > 5.0f) {
                player->rot->y += (diff < 0.0f) ? -5.0f : 5.0f;
                done = 0;
            }
            else {
                player->rot->y = 180.0f;
            }
            if (done) {
                player->motNo = 0;
                player->motLoop = 1;
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 21:
        case 31:
        case 40:
            break;
    }
    if (!player->unk7C || player->unk74) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
    }
    if (!player->unk5C && player->motNoNext != player->motNo && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shiftTime = 4.0f;
        player->motNoNext = player->motNo;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->motId[player->motNoNext], 0.0f, shiftTime, (player->motLoop) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (player->unk60->y < -500.0f) {
        player->unk60->y = 1000.0f;
        player->mgPlayer->actor->velY = 0.0f;
    }
    if (player->unk74 == 0 && work->mode == 4) {
        fn_1_9C1C(player->unk60, camera->cameraBit, &scr2);
        if (scr2.y < 60.0f) {
            if (player->unk60->z >= -10800.0f) {
                scr2.y = 60.0f;
                Hu3D2Dto3D(&scr2, camera->cameraBit, &pos3d);
                player->unk60->x = pos3d.x;
                player->unk60->z = pos3d.z;
            }
        }
        else if (scr2.y > 420.0f) {
            scr2.y = 420.0f;
            Hu3D2Dto3D(&scr2, camera->cameraBit, &pos3d);
            player->unk60->x = pos3d.x;
            player->unk60->z = pos3d.z;
        }
        player->unkD8 = scr2;
    }
    player->modeTime++;
    return 0;
}

s32 fn_1_9504(M765_PLAYER *player)
{
    M765_WORK *work = player->work;
    M765_CAMERA *camera = &work->camera;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    M765_CPU *cpu;
    float dist;
    HuVecF dir;
    HuVecF old;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_5DC(0x6DD);
            fn_1_98FC(player, 0, 11);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(2700.0f);
            VECSubtract(&camera->unk30, player->pos, &dir);
            dir.y = 0.0f;
            if (dir.x || dir.z) {
                VECNormalize(&dir, &dir);
                dir.z = -ABS(dir.z);
                VECScale(&dir, &dir, 40.0f);
                player->vel = dir;
            }
            else {
                player->vel = (HuVecF) { 0.0f, 0.0f, -40.0f };
            }
            player->unk74 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY += 0.75f;
            player->pos->y += player->velY;
            old = *player->pos;
            VECAdd(player->pos, &player->vel, player->pos);
            for (i = 0; i < 3; i++) {
                cpu = &effect->cpu[i];
                VECSubtract(player->pos, &cpu->pos, &dir);
                dist = VECMag(&dir);
                if (dist < 400.0f && dist > 0.0f) {
                    player->pos->y = old.y;
                    break;
                }
            }
            if (player->time >= 120) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

void fn_1_98FC(M765_PLAYER *player, s32 spawn, s16 motNo)
{
    if (spawn) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
        MgPlayerSpawn(player->mgPlayer, player->pos);
        MgPlayerModeSet(player->mgPlayer, 0);
    }
    else {
        MgPlayerDespawn(player->mgPlayer);
        if (motNo >= 0) {
            player->motNoNext = player->motNo = motNo;
        }
        else {
            player->motNoNext = player->motNo = 0;
        }
        player->motLoop = 1;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->motId[player->motNoNext], 0.0f, 4.0f, player->motLoop ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    player->unk5C = spawn;
}

void fn_1_9A18(M765_PLAYER *player, float angle, s32 knockback)
{
    if (knockback) {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_KNOCKBACK, angle, -1);
    }
    else {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_HIT, angle, -1);
    }
}

void fn_1_9A88(MGACTOR *actor, int param)
{
    M765_PLAYER *player = (M765_PLAYER *)(uintptr_t)(u32)actor->correctHookParam;
    M765_WORK *work = player->work;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    s16 colMesh = actor->colMesh;
    if (work->mode == 4) {
        for (i = 0; i < 12; i++) {
            if (effect->mdlIdD[i] >= 0 && work->colList[colMesh] == effect->mdlIdA[i]) {
                if (player->unk70 != effect->mdlIdD[i]) {
                    player->unk72 = player->unk70;
                    player->unk70 = effect->mdlIdD[i];
                }
                break;
            }
        }
        for (i = 0; i < 12; i++) {
            if (effect->mdlIdE[i] >= 0 && work->colList[colMesh] == effect->mdlIdB[i]) {
                if (player->unk70 != effect->mdlIdE[i] + 100) {
                    player->unk72 = player->unk70;
                    player->unk70 = effect->mdlIdE[i] + 100;
                }
                break;
            }
        }
        player->unk88 = 0;
        if (work->colList[colMesh] == effect->mdlIdC) {
            player->unk88 = 1;
        }
    }
}

void fn_1_9C1C(HuVecF *pos, s16 cameraBit, HuVecF *out)
{
    s16 i;
    HU3D_CAMERA *camera;
    float x;
    float y;
    Mtx mtx;
    HuVecF v;
    for (i = 0; i < 16; i++) {
        if (cameraBit & (1 << i)) {
            break;
        }
    }
    camera = &Hu3DCamera[i];
    MTXLookAt(mtx, &camera->pos, &camera->up, &camera->target);
    MTXMultVec(mtx, pos, &v);
    x = 1.2f * (v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0)));
    y = v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0));
    out->x = 288.0f + v.x * (288.0f / -x);
    out->y = 240.0f + v.y * (240.0f / y);
    out->z = -v.z;
}
