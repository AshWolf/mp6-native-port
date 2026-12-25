/* The original passes an s32 camera bit to Hu3D3Dto2D with no extsh. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#include "REL/nomath.h"
#include "REL/m763dll.h"
#undef Hu3D3Dto2D

extern M763_WORK *lbl_1_bss_0;

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

HuVecF lbl_1_data_560[6] = {
    { 2475.0f, 0.0f, 0.0f },
    { 2825.0f, 0.0f, -300.0f },
    { 2825.0f, 0.0f, 300.0f },
    { 3175.0f, 0.0f, 0.0f },
    { 3525.0f, 0.0f, -300.0f },
    { 3525.0f, 0.0f, 300.0f },
};

s32 lbl_1_data_5A8[3] = { MP7_DATANUM(0x8D0031), MP7_DATANUM(0x8D0032), MP7_DATANUM(0x8D0033) };

void fn_1_EAB8(M763_EFFOBJA *obj, s16 type, M763_EFFECT *effect)
{
    s16 mdlId;
    s16 mdlId2;
    s32 i;
    memset(obj, 0, sizeof(M763_EFFOBJA));
    obj->effect = effect;
    obj->type = type;
    obj->mdlIdE = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D000A), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    Hu3DModelShadowReset(mdlId);
    for (i = 0; i < 3; i++) {
        obj->motId[i] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_5A8[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(mdlId, obj->motId[1]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    obj->mdlId16 = mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D000B), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelRotSet(mdlId2, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId2, 1);
    Hu3DModelLayerSet(mdlId2, 0);
    Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mdlId2, 1.0f);
    Hu3DModelScaleSet(mdlId2, 1.5f, 1.5f, 1.5f);
    Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId2, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId2, HU3D_ATTR_DISPOFF);
    obj->pos.x = lbl_1_data_560[type].x;
    obj->pos.y = 450.0f;
    obj->pos.z = lbl_1_data_560[type].z;
    Hu3DModelPosSetV(mdlId, &obj->pos);
    Hu3DModelPosSetV(mdlId2, &obj->pos);
}

void fn_1_ED68(M763_EFFOBJA *obj)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        Hu3DMotionKill(obj->motId[i]);
    }
    Hu3DModelKill(obj->mdlId16);
    Hu3DModelKill(obj->mdlIdE);
    memset(obj, 0, sizeof(M763_EFFOBJA));
}

static inline void fn_1_EDDC_SePos(s32 seNo, HuVecF pos)
{
    HuVecF *p = &pos;
    fn_1_81C(seNo, p, 0, 1);
}

void fn_1_EDDC(M763_EFFOBJA *obj)
{
    M763_EFFECT *effect = obj->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    s32 i;
    M763_PLAYER *player;
    float t;
    HuVecF pos;
    HuVecF scr;
    s32 seNo;
    switch (obj->mode) {
        case 0:
            obj->mode = 10;
            obj->time = 0;
            if (obj->type == 1 || obj->type == 5) {
                obj->time = 60;
            }
            else if (obj->type == 2 || obj->type == 4) {
                obj->time = 30;
            }
            else {
                obj->pos.y = 0.0f;
                obj->mode = 30;
            }
        case 10:
            obj->wait = 30.0f * ((frand() % 65535) / 65535.0f);
            obj->mode++;
            obj->time = 0;
            break;
        case 11:
            if (obj->time >= obj->wait) {
                obj->mode++;
                obj->time = 0;
            }
            break;
        case 12:
            if (obj->time == 1) {
                Hu3DMotionSpeedSet(obj->mdlIdE, 1.0f);
                Hu3DMotionShiftSet(obj->mdlIdE, obj->motId[2], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            if (obj->time >= 60) {
                Hu3DMotionSpeedSet(obj->mdlIdE, 0.0f);
                obj->mode = 20;
                obj->time = 0;
            }
            break;
        case 20:
            t = obj->time / 30.0f;
            t *= t;
            obj->pos.y = 450.0f - 450.0f * t;
            if (obj->time >= 30) {
                if (work->mode == 4) {
                    pos = obj->pos;
                    pos.y = 40.0f;
                    fn_1_1162C(camera->cameraBit, &pos, 0);
                    fn_1_9EC8(camera, 10, 10.0f, 0.95f, 90.0f);
                    Hu3D3Dto2D(&obj->pos, camera->cameraBit, &scr);
                    seNo = fn_1_5EC(0x331);
                    fn_1_EDDC_SePos(seNo, scr);
                }
                Hu3DMotionSpeedSet(obj->mdlIdE, 1.0f);
                Hu3DMotionShiftSet(obj->mdlIdE, obj->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                obj->mode = 30;
                obj->time = 0;
            }
            break;
        case 30:
            if (obj->time > 30) {
                Hu3DMotionShiftSet(obj->mdlIdE, obj->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                obj->mode++;
                obj->time = 0;
            }
            break;
        case 31:
            t = obj->time / 60.0f;
            obj->pos.y = 450.0f * t;
            if (obj->time >= 60) {
                obj->mode = 10;
                obj->time = 0;
            }
            break;
    }
    Hu3DModelPosSetV(obj->mdlIdE, &obj->pos);
    Hu3DModelPosSetV(obj->mdlId16, &obj->pos);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->mode == 0) {
            fn_1_F284(obj, player);
        }
    }
    obj->time++;
}

void fn_1_F284(M763_EFFOBJA *obj, M763_PLAYER *player)
{
    float dx;
    float dz;
    if (obj->mode == 20) {
        if (obj->pos.y > 150.0f) {
            return;
        }
        if (player->pos->y > obj->pos.y) {
            return;
        }
        dx = ABS(obj->pos.x - player->pos->x);
        dz = ABS(obj->pos.z - player->pos->z);
        if (dx < 115.0f && dz < 110.0f) {
            player->modeTime = 0;
            player->mode = 40;
            player->time = 0;
            player->subMode = 0;
            return;
        }
    }
}

M763_EFFOBJA *fn_1_F3FC(HuVecF *pos, HuVecF *out)
{
    M763_EFFOBJA *obj;
    s32 i;
    M763_WORK *work = lbl_1_bss_0;
    M763_EFFECT *effect = &work->effect;
    float dx;
    float dz;
    for (i = 0; i < 6; i++) {
        obj = &effect->objA[i];
        dx = ABS(obj->pos.x - pos->x);
        dz = ABS(obj->pos.z - pos->z);
        if (dx < 115.0f && dz < 110.0f) {
            out->x = ABS(80.0f + (115.0f + obj->pos.x) - pos->x);
            out->y = 0.0f;
            out->z = (obj->pos.z < pos->z) ? 80.0f + (110.0f + obj->pos.z) - pos->z : obj->pos.z - 110.0f - 80.0f - pos->z;
            return obj;
        }
    }
    return NULL;
}
