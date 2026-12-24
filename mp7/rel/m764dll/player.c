/* The original passes an s32 camera bit to Hu3D3Dto2D with no extsh: declare it with an int param here. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#include "REL/nomath.h"
#include "REL/m764dll.h"
#undef Hu3D3Dto2D

u32 lbl_1_data_118[] = { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00001), MP7_DATANUM(0x00B00002), MP7_DATANUM(0x00B00027), MP7_DATANUM(0x00B0001B), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0031), MP7_DATANUM(0x00B00013) };

void fn_1_5C8C(M764_PLAYER *player, s32 no, M764_WORK *work)
{
    M764_WORK *w = work;
    M764_CAMERA *camera = &work->camera;
    OMOBJ *obj = NULL;
    s32 i;
    memset(player, 0, sizeof(M764_PLAYER));
    player->work = work;
    player->unk10 = no;
    player->charNo = GwPlayerConf[player->unk10].charNo;
    obj = omAddObjEx(w->objman, 100, 1, 8, -1, NULL);
    player->obj = obj;
    player->unk6C = 0;
    player->unk74 = 0;
    {
        HU3D_MODELID mdlId = CharModelCreate(player->charNo, 2);
        player->mdlId = mdlId;
        obj->mdlId[0] = mdlId;
    }
    CharModelStepSet(player->charNo, 0);
    CharEffectLayerSet(2);
    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(player->mdlId, 1);
    Hu3DModelCameraSet(player->mdlId, camera->cameraBit);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_118[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    Hu3DMotionSet(player->mdlId, obj->mtnId[0]);
    Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[3], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
    player->motNoNext = player->motNo = 3;
    player->motLoop = 1;
    player->unk34 = player->unk40 = (HuVecF) { 200.0f * no - 300.0f, 0.0f, 60.0f };
    player->rotY = 180.0f;
    omSetTra(obj, player->unk34.x, player->unk34.y, player->unk34.z);
    omSetRot(obj, 0.0f, player->rotY, 0.0f);
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_6EB0(&player->pad, no, player);
}

void fn_1_5F5C(M764_PLAYER *player)
{
    M764_WORK *work = player->work;
    fn_1_6F20(&player->pad);
    if (player->obj) {
        CharModelKill(player->charNo);
        omDelObjEx(work->objman, player->obj);
        player->obj = NULL;
    }
    memset(player, 0, sizeof(M764_PLAYER));
}

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

s32 fn_1_5FD4(M764_PLAYER *player)
{
    M764_WORK *work = player->work;
    M764_EFFECT *effect = &work->effect;
    M764_CAMERA *camera = &work->camera;
    M764_PLAYER *other;
    M764_PLAYER *nearest;
    s32 i;
    u32 attr;
    float dist;
    float pan;
    float minDist;
    float t;
    float dx;
    float dy;
    float dz;
    float shiftTime;
    HuVecF dir;
    HuVecF scr;
    HuVecF pos = player->unk34;
    HuVecF *posP = &pos;
    Hu3D3Dto2D(posP, camera->cameraBit, &scr);
    t = 2.0f * (scr.x / 576.0f - 0.5f);
    t = (t > 1.0f) ? 1.0f : ((t < -1.0f) ? -1.0f : t);
    pan = 64.0f + 16.0f * t;
    CharModelVoicePanSet(player->charNo, pan);
    nearest = NULL;
    minDist = 1e9f;
    for (i = 0; i < 4; i++) {
        other = &work->player[i];
        if (other != player && other->unk6C == 0 && player->unk6C == 0) {
            VECSubtract(&other->unk34, &player->unk34, &dir);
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
    if (player->unk74 != 0) {
        fn_1_6F60(&player->pad);
    }
    else {
        player->pad.btn = player->pad.btnDown = player->pad.stkX = player->pad.stkY = 0;
    }
    switch (player->mode) {
        case 0:
            fn_1_6828(player);
            break;
        case 10:
            fn_1_6AA8(player);
            break;
        case 20:
            fn_1_6CAC(player);
            break;
        case 40:
            Hu3DMotionSpeedSet(player->mdlId, 2.0f);
            player->unk34.y += 8.0f;
            break;
        case 50:
            break;
    }
    player->unk40 = player->unk34;
    if (player->motNo != player->motNoNext && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shiftTime = 4.0f;
        player->motNo = player->motNoNext;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[player->motNo], 0.0f, shiftTime, (player->motLoop) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    player->hitPlayer = NULL;
    for (i = 0; i < 4; i++) {
        other = &work->player[i];
        if (other != player && other->unk6C == 0 && player->unk6C == 0) {
            dx = player->unk34.x - other->unk34.x;
            dy = player->unk34.y - other->unk34.y;
            dz = player->unk34.z - other->unk34.z;
            if (ABS(dx) < 80.0f && ABS(dy) < 150.0f && ABS(dz) < 80.0f) {
                player->hitPlayer = other;
                other->hitPlayer = player;
                dx = 0.5f * (80.0f - ABS(dx));
                dy = 0.5f * (150.0f - ABS(dy));
                if (ABS(dx) < ABS(dy)) {
                    if (player->unk34.x < other->unk34.x) {
                        player->unk34.x -= dx;
                        other->unk34.x += dx;
                    }
                    else {
                        player->unk34.x += dx;
                        other->unk34.x -= dx;
                    }
                }
                else {
                    if (player->unk34.y < other->unk34.y) {
                        player->unk34.y -= dy;
                        other->unk34.y += dy;
                    }
                    else {
                        player->unk34.y += dy;
                        other->unk34.y -= dy;
                    }
                }
            }
        }
    }
    if (player->unk6C == 0 && player->unk70 == 0) {
        if (player->unk34.y < -520.0f + effect->unk18) {
            player->unk34.y = -520.0f + effect->unk18;
        }
        else if (player->unk34.y > 480.0f + effect->unk18) {
            player->unk34.y = 480.0f + effect->unk18;
        }
        player->unk34.x = (player->unk34.x > 470.0f) ? 470.0f : ((player->unk34.x < -470.0f) ? -470.0f : player->unk34.x);
    }
    omSetTra(player->obj, player->unk34.x + work->unk1038.x, player->unk34.y + work->unk1038.y, player->unk34.z + work->unk1038.z);
    omSetRot(player->obj, 0.0f, player->rotY, 0.0f);
    player->time++;
    return 0;
}

void fn_1_6828(M764_PLAYER *player)
{
    M764_WORK *work = player->work;
    M764_EFFECT *effect = &work->effect;
    M764_PAD *pad = &player->pad;
    s16 hit;
    float mag;
    float t;
    HuVecF move;
    HuVecF pos;
    move.x = 8.0f * (pad->stkX / 56.0f);
    move.y = 8.0f * (pad->stkY / 56.0f);
    move.z = 0.0f;
    VECAdd(&player->unk34, &move, &player->unk34);
    Hu3DMotionSpeedSet(player->mdlId, 0.0f);
    VECSubtract(&player->unk34, &player->unk40, &move);
    move.z = 0.0f;
    mag = VECMag(&move);
    if (mag) {
        player->walkDist += mag;
        t = fmodf(player->walkDist, 200.0f) / 200.0f;
        Hu3DMotionTimeSet(player->mdlId, t * Hu3DMotionMaxTimeGet(player->mdlId));
    }
    pos = player->unk34;
    pos.y += 75.0f;
    if (player->unk6C == 0) {
        hit = fn_1_3104(effect, &pos);
        if (hit != 0) {
            player->mode = (hit == 1) ? 10 : 20;
            player->time = 0;
            player->unk6 = 0;
            player->unkC = 0;
        }
    }
}
