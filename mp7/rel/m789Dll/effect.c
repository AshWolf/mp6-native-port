#include "REL/nomath.h"
#include "REL/m789Dll.h"
#include "game/hsfformat.h"



GXColor lbl_1_data_A78[4] = {
    { 255, 64, 64, 255 }, { 255, 255, 0, 255 },
    { 0, 128, 255, 255 }, { 64, 255, 64, 255 }
};

void fn_1_6314(HU3D_MODEL *modelP, Mtx *mtx)
{
    HuVecF unused = { 0.0f, 1.0f, 1.0f };
    Mtx matrix;
    float scale;
    HU3D_MODEL *model;
    M789_PARTICLE *particle;
    s32 i;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 j;
    HSF_MATERIAL *material;

    scale = 1.0f;
    Hu3DModelObjDrawInit();
    model = &Hu3DData[lbl_1_bss_270.model0];
    hsf = model->hsf;
    obj = Hu3DModelObjPtrGet(lbl_1_bss_270.model0, "m569_ef2");
    for (i = 0; i < 300; i++) {
        particle = &lbl_1_bss_27C[i];
        if (particle->active) {
            mtxRot(matrix, particle->rot.x, particle->rot.y, particle->rot.z);
            mtxTransCat(matrix, particle->pos.x, particle->pos.y, particle->pos.z);
            PSMTXConcat(*mtx, matrix, matrix);
            Hu3DModelObjPtrDraw(lbl_1_bss_270.model0, obj, matrix);
            for (j = 0, material = hsf->material; j < hsf->materialNum; j++, material++) {
                material->color[0] = particle->color.r * scale;
                material->color[1] = particle->color.g * scale;
                material->color[2] = particle->color.b * scale;
            }
        }
    }
}

void fn_1_64A8(void)
{
    s32 i;
    M789_PARTICLE *particle;

    if (lbl_1_bss_270.count) {
        for (i = 0; i < 300; i++) {
            particle = &lbl_1_bss_27C[i];
            if (particle->active) {
                if (!particle->landed) {
                    PSVECAdd(&particle->pos, &particle->vel, &particle->pos);
                    PSVECAdd(&particle->rot, &particle->angVel, &particle->rot);
                }
                if (particle->pos.y <= lbl_1_bss_270.floorHeight) {
                    particle->pos.y = lbl_1_bss_270.floorHeight;
                    particle->rot.x = -90.0f;
                    particle->rot.z = 0.0f;
                    particle->landed = 1;
                }
            }
        }
    }
}

void fn_1_6584(void)
{
    int i;

    lbl_1_bss_270.model0 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xBF0017), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_270.model0, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_270.model0, HU3D_ATTR_DISPOFF);
    lbl_1_bss_270.model1 = Hu3DHookFuncCreate(fn_1_6314);
    Hu3DModelCameraSet(lbl_1_bss_270.model1, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_270.model1, 1);
    lbl_1_bss_270.floorHeight = 1.0f;
    lbl_1_bss_270.count = 0;
    for (i = 0; i < 300; i++) {
        lbl_1_bss_27C[i].active = 0;
        lbl_1_bss_27C[i].landed = 0;
    }
}

void fn_1_66CC(void)
{
    Hu3DModelKill(lbl_1_bss_270.model0);
    Hu3DModelKill(lbl_1_bss_270.model1);
}

void fn_1_6708(HuVecF *origin, s32 count)
{
    s32 i;
    s32 spawned;
    float pitch;
    float radius;
    float yaw;
    M789_PARTICLE *particle;

    spawned = 0;
    for (i = 0; i < 300; i++) {
        if (spawned == count) {
            break;
        }
        particle = &lbl_1_bss_27C[i];
        if (!particle->active) {
            particle->active = 1;
            spawned++;
            lbl_1_bss_270.count++;
            radius = (float)frandmod(30000) / 100.0f;
            pitch = (float)frandmod(360);
            yaw = (float)frandmod(360);
            particle->pos.x = origin->x + radius * (sin(M_PI * yaw / 180.0) * cos(M_PI * pitch / 180.0));
            particle->pos.y = origin->y + radius * -sin(M_PI * pitch / 180.0);
            particle->pos.z = origin->z + radius * (cos(M_PI * yaw / 180.0) * cos(M_PI * pitch / 180.0));
            particle->vel.x = 0.8f * (((float)frandmod(201) - 100.0) / 100.0);
            particle->vel.y = -6.5f * ((float)frandmod(100) / 100.0f);
            if (particle->vel.y > -2.6000001f) {
                particle->vel.y = -2.6000001f;
            }
            particle->vel.z = 0.5 * (((float)frandmod(201) - 100.0) / 100.0);
            particle->rot.x = particle->rot.y = particle->rot.z = 0.0f;
            particle->angVel.x = 14.0 * (((float)frandmod(201) - 100.0) / 100.0);
            particle->angVel.y = 14.0 * (((float)frandmod(201) - 100.0) / 100.0);
            particle->angVel.z = 14.0 * (((float)frandmod(201) - 100.0) / 100.0);
            particle->color.r = frandmod(192) + 64;
            particle->color.g = frandmod(192) + 64;
            particle->color.b = frandmod(192) + 64;
            particle->color.a = 255;
            particle->landedFrames = 0;
        }
    }
}
