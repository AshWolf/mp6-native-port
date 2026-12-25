/* The original passes an s32 camera bit to Hu3D3Dto2D with no extsh. */
#define Hu3D3Dto2D Hu3D3Dto2D_s16
#include "REL/nomath.h"
#include "REL/m763dll.h"
#undef Hu3D3Dto2D

extern M763_WORK *lbl_1_bss_0;

void fn_1_E3AC(M763_EFFOBJB *obj, M763_EFFECT *effect)
{
    s16 mdlId;
    s16 mdlId2;
    memset(obj, 0, sizeof(M763_EFFOBJB));
    obj->effect = effect;
    if (obj == &effect->objB[0]) {
        obj->mdlIdC = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0011), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        obj->mdlIdC = mdlId = Hu3DModelLink(effect->objB[0].mdlIdC);
    }
    Hu3DModelPosSet(mdlId, 15000.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    if (obj == &effect->objB[0]) {
        obj->mdlIdE = mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0012), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        obj->mdlIdE = mdlId2 = Hu3DModelLink(effect->objB[0].mdlIdE);
    }
    Hu3DModelRotSet(mdlId2, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId2, 1);
    Hu3DModelLayerSet(mdlId2, 0);
    Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mdlId2, 0.0f);
    Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId2, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId2, HU3D_ATTR_DISPOFF);
    obj->seNo = -1;
}

void fn_1_E5C0(M763_EFFOBJB *obj)
{
    Hu3DModelKill(obj->mdlIdE);
    Hu3DModelKill(obj->mdlIdC);
    memset(obj, 0, sizeof(M763_EFFOBJB));
}

static inline void fn_1_E608_SePos(M763_EFFOBJB *obj, HuVecF pos)
{
    HuVecF *p = &pos;
    fn_1_81C(obj->seNo, p, 0, 1);
}

void fn_1_E608(M763_EFFOBJB *obj)
{
    M763_EFFECT *effect = obj->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    M763_EFFOBJB *other;
    s32 i;
    HuVecF scr;
    if (!obj->unk1C) {
        Hu3DModelAttrSet(obj->mdlIdC, HU3D_ATTR_DISPOFF);
        obj->mode = 0;
        obj->time = 0;
        return;
    }
    switch (obj->mode) {
        case 0:
            obj->pos = (HuVecF) { 1500.0f + effect->unk10, 0.0f, 0.0f };
            Hu3DModelAttrReset(obj->mdlIdC, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(obj->mdlIdC, 1.0f);
            obj->mode = 10;
            obj->time = 0;
            obj->unk20 = 10.0f + 8.0f * ((frand() % 65535) / 65535.0f);
            break;
        case 10:
            obj->pos.x -= obj->unk20;
            for (i = 0; i < 5; i++) {
                other = &effect->objB[i];
                if (other->unk1C && obj != other && obj->pos.x > other->pos.x && obj->pos.x < 600.0f + other->pos.x) {
                    obj->pos.x = 600.0f + other->pos.x;
                }
            }
            if (obj->pos.x < effect->unk10 - 1500.0f) {
                obj->mode = 20;
                obj->time = 0;
            }
            break;
        case 20:
            Hu3DModelAttrSet(obj->mdlIdC, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(obj->mdlIdC, 0.0f);
            obj->unk1C = 0;
            obj->mode = 0;
            obj->time = 0;
            break;
    }
    if (obj->mode == 10) {
        Hu3D3Dto2D(&obj->pos, camera->cameraBit, &scr);
        if (obj->seNo < 0 && work->mode == 4 && scr.x < 640.0f && scr.x > -64.0f) {
            obj->seNo = fn_1_5EC(0x6CB);
        }
        if (obj->seNo >= 0) {
            fn_1_E608_SePos(obj, scr);
            if (work->mode != 4 || !(scr.x < 640.0f) || !(scr.x > -64.0f)) {
                fn_1_614(obj->seNo);
                obj->seNo = -1;
            }
        }
    }
    else if (obj->seNo >= 0) {
        fn_1_614(obj->seNo);
        obj->seNo = -1;
    }
    Hu3DModelPosSetV(obj->mdlIdC, &obj->pos);
    Hu3DModelPosSetV(obj->mdlIdE, &obj->pos);
    obj->time++;
}

M763_EFFOBJB *fn_1_E9CC(HuVecF *pos)
{
    M763_WORK *work = lbl_1_bss_0;
    M763_EFFECT *effect = &work->effect;
    s32 i;
    M763_EFFOBJB *obj;
    for (i = 0; i < 5; i++) {
        obj = &effect->objB[i];
        if (obj->unk1C && pos->x < obj->pos.x) {
            if (((obj->pos.x - pos->x >= 0.0f) ? (obj->pos.x - pos->x) : -(obj->pos.x - pos->x)) < 300.0f) {
                return obj;
            }
        }
    }
    return NULL;
}
