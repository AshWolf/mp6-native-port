/* The original passes an s32 charNo to CharFXPlay with no extsh. */
#define CharFXPlay CharFXPlay_s16
/* The original passes an s32 camera bit to Hu3D3Dto2D with no extsh. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#include "REL/nomath.h"
#include "REL/m763dll.h"
#undef CharFXPlay
#undef Hu3D3Dto2D

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

u32 lbl_1_data_E0[12] = { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00001), MP7_DATANUM(0x00B00002), MP7_DATANUM(0x00B0000A), MP7_DATANUM(0x00B00015), MP7_DATANUM(0x00B00016), MP7_DATANUM(0x00B00018), MP7_DATANUM(0x00B0001B), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0031), MP7_DATANUM(0x00AA0035), MP7_DATANUM(0x00B00013) };
s32 lbl_1_data_110[16] = { MP7_DATANUM(0x008D001A), MP7_DATANUM(0x008D001B), MP7_DATANUM(0x008D001C), MP7_DATANUM(0x008D001D), MP7_DATANUM(0x008D001E), MP7_DATANUM(0x008D001F), MP7_DATANUM(0x008D0020), MP7_DATANUM(0x008D0021), MP7_DATANUM(0x008D0022), MP7_DATANUM(0x008D0023), MP7_DATANUM(0x008D0024), MP7_DATANUM(0x008D0025), -1, -1, -1, -1 };

extern MGPLAYER *lbl_1_bss_10[4];

void fn_1_2B74(M763_PLAYER *player, s32 no, M763_WORK *work)
{
    M763_WORK *w = work;
    M763_CAMERA *camera = &work->camera;
    s32 i;
    s16 mdlId;
    MGACTOR_PARAM param;
    memset(player, 0, sizeof(M763_PLAYER));
    player->work = work;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->unk64 = 0;
    player->unk6C = 0;
    player->unk50 = 0;
    fn_1_4B34(&player->pad, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = fn_1_4A6C;
    param.correctHookParam = (int)player;
    player->mgPlayer = lbl_1_bss_10[no] = MgPlayerCreate(no, &param, 2, camera->cameraBit, -0x1D, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    player->unk54 = &player->mgPlayer->actor->pos;
    player->unk58 = &player->mgPlayer->actor->rotY;
    player->mode = 0;
    player->mgPlayer->actor->velY = 0.0f;
    player->pos->x = 0.0f;
    player->pos->y = 0.0f;
    player->pos->z = player->unk54->z = 360.0f - 200.0f * no;
    player->rot->y = *player->unk58 = -90.0f;
    MgActorPosSetRaw(player->mgPlayer->actor, player->pos);
    for (i = 0; i < 12; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_E0[i]);
    }
    Hu3DModelShadowReset(player->mdlId);
    MgPlayerVibrateCreate(player->mgPlayer);
    player->mdlId7C = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_110[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    fn_1_48E0(player, 0, 0);
}

void fn_1_2F14(M763_PLAYER *player)
{
    Hu3DModelKill(player->mdlId7C);
    fn_1_4C24(&player->pad);
    memset(player, 0, sizeof(M763_PLAYER));
}

s32 fn_1_2F5C(M763_PLAYER *player)
{
    M763_WORK *work = player->work;
    M763_EFFECT *effect = &work->effect;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUB *sub = &effect->sub;
    M763_PAD *pad = &player->pad;
    M763_PLAYER *other;
    M763_PLAYER *nearest;
    s32 i;
    float dist;
    float t;
    float rate;
    float diff;
    float minDist;
    float lim;
    float pan;
    float shiftTime;
    HuVecF dir;
    HuVecF scr;
    Hu3D3Dto2D(player->pos, camera->cameraBit, &scr);
    t = 2.0f * (scr.x / 576.0f - 0.5f);
    t = (t > 1.0f) ? 1.0f : ((t < -1.0f) ? -1.0f : t);
    pan = 64.0f + 16.0f * t;
    CharModelVoicePanSet(player->charNo, pan);
    nearest = NULL;
    minDist = 1e9f;
    for (i = 0; i < 4; i++) {
        other = &work->player[i];
        if (other != player && other->unk64 == 0 && player->unk64 == 0) {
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
    if (pad->type && player->unk64 == 0) {
        fn_1_4C54(pad);
        MgPlayerPadSet(player->mgPlayer, pad->stkX, pad->stkY, pad->btnDown, pad->btn);
    }
    switch (player->mode) {
        case 0:
            if (player->unk54->y < -120.0f) {
                player->modeTime = 0;
                player->mode = 10;
                player->time = 0;
                player->subMode = 0;
            }
            else if (player->unk54->x >= 16500.0f && player->unk54->y <= 50.0f && player->unk64 == 0 && player->mgPlayer->mode == 0) {
                fn_1_48E0(player, 0, 2);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                player->pos->y = player->unk54->y = 0.0f;
                player->unk68 = 1;
                player->modeTime = 0;
                player->mode = 60;
                player->time = 0;
                player->subMode = 0;
            }
            break;
        case 10:
            if (fn_1_4510(player)) {
                player->mode = 50;
                player->modeTime = 0;
            }
            break;
        case 20:
            if (fn_1_4644(player)) {
                player->mode = 50;
                player->modeTime = 0;
            }
            break;
        case 30:
            if (fn_1_3AB0(player)) {
                player->mode = 50;
                player->modeTime = 0;
            }
            break;
        case 40:
            if (fn_1_3D24(player)) {
                player->mode = 0;
                player->modeTime = 0;
            }
            break;
        case 50:
            MgPlayerVibrateKill(player->mgPlayer);
            player->mode++;
            player->modeTime = 0;
            break;
        case 60:
            if (player->pos->x < 17500.0f) {
                player->pos->x += 10.0f;
                diff = (90.0f - player->rot->y > 180.0f) ? (90.0f - player->rot->y - 360.0f) : ((90.0f - player->rot->y <= -180.0f) ? (360.0f + (90.0f - player->rot->y)) : (90.0f - player->rot->y));
                if (ABS(diff) > 5.0f) {
                    player->rot->y += (diff < 0.0f) ? -5.0f : 5.0f;
                }
                else {
                    player->rot->y = 90.0f;
                }
            }
            break;
        case 51:
        case 70:
            break;
    }
    if (!player->unk6C || player->unk64) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
    }
    if (!player->unk50 && player->motNoNext != player->motNo && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shiftTime = 4.0f;
        player->motNoNext = player->motNo;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->motId[player->motNoNext], 0.0f, shiftTime, (player->motLoop) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (ABS(player->unk54->z) > 400.0f) {
        player->unk54->z = 400.0f * ((player->unk54->z < 0.0f) ? -1.0f : 1.0f);
    }
    if (player->unk54->y < -9999.99f) {
        player->unk54->z = 0.0f;
        player->unk54->y = 1000.0f;
        player->mgPlayer->actor->velY = 0.0f;
        player->pad.subMode = player->pad.subTime = 0;
    }
    if (!player->unk68) {
        if (player->unk54->x < -660.0f + effect->unk10) {
            player->unk54->x = -660.0f + effect->unk10;
        }
        else if (player->unk54->x > 660.0f + effect->unk10) {
            player->unk54->x = 660.0f + effect->unk10;
        }
        if (player->pos->x < -660.0f + effect->unk10) {
            player->pos->x = -660.0f + effect->unk10;
        }
        else if (player->pos->x > 660.0f + effect->unk10) {
            player->pos->x = 660.0f + effect->unk10;
        }
        rate = (sub->pos.x < 15840.0f) ? 0.0f : (sub->pos.x - 15840.0f) / 300.0f;
        rate = (rate > 1.0f) ? 1.0f : ((rate < 0.0f) ? 0.0f : rate);
        lim = sub->pos.x + 200.0f * rate;
        if (player->unk54->x < 340.0f + lim) {
            player->unk54->x = 340.0f + lim;
        }
        if (player->pos->x < 340.0f + lim) {
            player->pos->x = 340.0f + lim;
        }
    }
    player->modeTime++;
    return 0;
}

s32 fn_1_3AB0(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_48E0(player, 0, 11);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(1200.0f);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -20.0f : 20.0f;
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

s32 fn_1_3D24(M763_PLAYER *player)
{
    float t;
    float scale;
    float scaleY;
    HuVecF pos;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            CharFXPlay(player->charNo, 0x204);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            fn_1_48E0(player, 0, 0);
            fn_1_5EC(0x6CC);
            player->subMode++;
            player->time = 0;
        case 1:
            t = player->time / 15.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            scale = 1.0f + 0.5f * t;
            scaleY = 0.05f + 0.95f * (1.0f - t);
            Hu3DModelScaleSet(player->mdlId, scale, scaleY, scale);
            if (player->time >= 15) {
                Hu3DMotionClusterSpeedSet(player->mdlId7C, 0, 2.0f);
                Hu3DMotionClusterTimeSet(player->mdlId7C, 0, 0.0f);
                Hu3DModelClusterAttrSet(player->mdlId7C, 0, HU3D_CLUSTER_ATTR_LOOP);
                Hu3DModelClusterAttrReset(player->mdlId7C, 0, HU3D_CLUSTER_ATTR_PAUSE);
                Hu3DModelAttrReset(player->mdlId7C, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId7C, 0.0f, 1.0f, 0.0f);
                Hu3DModelScaleSet(player->mdlId, 1.05f, 0.05f, 1.05f);
                Hu3DModelPosSet(player->mdlId7C, player->pos->x, 10.0f + player->pos->y, player->pos->z);
                Hu3DModelRotSet(player->mdlId7C, 0.0f, *player->unk58, 0.0f);
                player->unk64 = 1;
                player->subMode++;
                player->time = 0;
            }
            break;
        case 2:
            t = player->time / 4.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            Hu3DModelScaleSet(player->mdlId7C, t, 1.0f, t);
            t = player->time / 8.0f;
            t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
            Hu3DModelScaleSet(player->mdlId, 1.05f * t, 0.05f, 1.05f * t);
            if (player->time >= 15) {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                player->velY = sqrtf(150.0f);
                player->subMode++;
                player->time = 0;
            }
            break;
        case 3:
            player->velY -= 0.3f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -10.0f : 10.0f;
            t = (player->time % 90) / 90.0f;
            t = sin(M_PI * (360.0f * t) / 180.0);
            pos.x = player->pos->x + 150.0f * t;
            pos.y = player->pos->y;
            pos.z = player->pos->z;
            Hu3DModelPosSetV(player->mdlId7C, &pos);
            if (player->time >= 600) {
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

s32 fn_1_4510(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_48E0(player, 0, 7);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = -6.0f;
            Hu3DModelShadowReset(player->mdlId);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            if (player->time >= 120) {
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

s32 fn_1_4644(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            CharFXPlay(player->charNo, 0x1FE);
            fn_1_48E0(player, 0, 0);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(900.0f);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -20.0f : 20.0f;
            player->rot->y += 30.0f;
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

void fn_1_48E0(M763_PLAYER *player, s32 spawn, s16 motNo)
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
    player->unk50 = spawn;
}

void fn_1_49FC(M763_PLAYER *player, float angle, s32 knockback)
{
    if (knockback) {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_KNOCKBACK, angle, -1);
    }
    else {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_HIT, angle, -1);
    }
}

void fn_1_4A6C(MGACTOR *actor, int param)
{
    M763_PLAYER *player = (M763_PLAYER *)(uintptr_t)(u32)actor->correctHookParam;
    M763_WORK *work = player->work;
    M763_EFFECT *effect = &work->effect;
    M763_EFFOBJB *obj;
    s32 i;
    s16 colMesh = actor->colMesh;
    if (work->mode == 4) {
        for (i = 0; i < 5; i++) {
            obj = &effect->objB[i];
            if (obj->unk1C && work->colList[colMesh] == obj->mdlIdE && player->mode == 0) {
                player->modeTime = 0;
                player->mode = 20;
                player->time = 0;
                player->subMode = 0;
                break;
            }
        }
    }
}

void fn_1_4B34(M763_PAD *pad, M763_PLAYER *player)
{
    memset(pad, 0, sizeof(M763_PAD));
    pad->player = player;
    pad->type = GwPlayerConf[player->no].type;
    pad->dif = (GwPlayerConf[player->no].comDif == 3) ? 0 : (GwPlayerConf[player->no].comDif == 2) ? 1 : (GwPlayerConf[player->no].comDif == 1) ? 2 : 3;
}

void fn_1_4C24(M763_PAD *pad)
{
    memset(pad, 0, sizeof(M763_PAD));
}
