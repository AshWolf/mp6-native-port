#include "REL/nomath.h"
#include "REL/m765dll.h"

M765_EFFWORK lbl_1_data_948 = { 0, { 0xE0, 0xE0, 0xE0, 0x7F }, { 0x00, 0x00, 0x00, 0x7F }, { 0.0f, 2.0f, 1.0f }, { 0.95f, 0.99f, 0.95f }, 0.0f, 0.0f, 1.0f, -4.0f, 0.0f, 0 };
M765_EFFWORK lbl_1_data_984 = { 0, { 0xE0, 0x40, 0x00, 0x7F }, { 0x00, 0x00, 0x00, 0x7F }, { 0.0f, 2.0f, 1.0f }, { 0.95f, 0.99f, 0.95f }, 0.0f, 0.0f, 1.0f, -4.0f, 0.0f, 0 };

extern s16 lbl_1_bss_1B0[2];
extern void *lbl_1_bss_1A8[2];

s16 fn_1_DA94(float x, float y, float z, float scale, M765_EFFWORK *param);
void fn_1_DD10(s16 no);
void fn_1_DE90(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

void fn_1_D3D8(HuVecF *pos, s16 no, Mtx mtx)
{
    s16 i;
    M765_EFFWORK *param;
    HuVecF vel;
    param = (no == 0) ? &lbl_1_data_948 : &lbl_1_data_984;
    if (no == 0) {
        for (i = 0; i < 6; i++) {
            vel.x = 3.0 * (4.0 * sin(M_PI * (270.0f + 60.0f * i) / 180.0));
            vel.y = 3.0 * (4.0 * cos(M_PI * (270.0f + 60.0f * i) / 180.0));
            vel.z = 2.0f;
            MTXMultVec(mtx, &vel, &param->vel);
            param->no = no;
            fn_1_DA94(pos->x, pos->y, pos->z, 100.0f, param);
        }
        for (i = 0; i < 6; i++) {
            vel.x = 3.0 * (3.95f * sin(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            vel.y = 3.0 * (3.95f * cos(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            vel.z = 2.0f;
            MTXMultVec(mtx, &vel, &param->vel);
            param->no = no;
            fn_1_DA94(pos->x, pos->y, pos->z, 90.0f, param);
        }
    }
    else {
        for (i = 0; i < 6; i++) {
            vel.x = 4.0 * (4.0 * sin(M_PI * (270.0f + 60.0f * i) / 180.0));
            vel.y = 2.0f;
            vel.z = 4.0 * (4.0 * cos(M_PI * (270.0f + 60.0f * i) / 180.0));
            MTXMultVec(mtx, &vel, &param->vel);
            param->no = no;
            fn_1_DA94(pos->x, pos->y, pos->z, 400.0f, param);
        }
        for (i = 0; i < 6; i++) {
            vel.x = 4.0 * (3.9f * sin(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            vel.y = 2.0f;
            vel.z = 4.0 * (3.9f * cos(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            MTXMultVec(mtx, &vel, &param->vel);
            param->no = no;
            fn_1_DA94(pos->x, pos->y, pos->z, 360.0f, param);
        }
    }
}

s16 fn_1_DA94(float x, float y, float z, float scale, M765_EFFWORK *param)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 j;
    s16 *mdlIdP;
    s16 result;
    s16 no;
    HU3D_MODEL *model;
    M765_EFFWORK *work;
    s16 mdlId;
    void **workP;
    no = param->no;
    mdlIdP = &lbl_1_bss_1B0[no];
    workP = &lbl_1_bss_1A8[no];
    result = -1;
    if (*mdlIdP == -1) {
        return 0;
    }
    {
        mdlId = *mdlIdP;
        if (mdlId == -1) {
            return -1;
        }
        model = &Hu3DData[mdlId];
        particle = model->hookData;
        work = particle->work;
        data = &particle->data[particle->emitCnt];
        for (j = particle->emitCnt; j < particle->maxCnt; j++, data++) {
            if (!data->scale) {
                break;
            }
        }
        if (j >= particle->maxCnt) {
            data = particle->data;
            for (j = 0; j < particle->maxCnt; j++, data++) {
                if (!data->scale) {
                    break;
                }
            }
        }
        if (j != particle->maxCnt) {
            work[j] = *param;
            data->cameraBit = 1;
            data->pos.x = x;
            data->pos.y = y;
            data->pos.z = z;
            data->vel = param->vel;
            data->color.r = param->color.r;
            data->color.g = param->color.g;
            data->color.b = param->color.b;
            data->color.a = param->color.a;
            data->scaleBase = scale;
            data->scale = scale;
            data->time = 0;
            data->parManId = -1;
            particle->emitCnt = j;
            result = j;
        }
    }
    return result;
}

void fn_1_DCD0(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        fn_1_DD10(i);
    }
}

void fn_1_DD10(s16 no)
{
    s16 *mdlIdP;
    HU3D_PARTICLE *particle;
    void **workP;
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim;
    s16 j;
    void *file;
    mdlIdP = &lbl_1_bss_1B0[no];
    workP = &lbl_1_bss_1A8[no];
    anim = NULL;
    if (*mdlIdP == -1) {
        if (!anim) {
            file = HuDataSelHeapReadNum(MP7_DATANUM(0x8F0029), HU_MEMNUM_OVL, HEAP_MODEL);
            anim = HuSprAnimRead(file);
        }
        *mdlIdP = Hu3DParticleCreate(anim, 150);
        Hu3DModelLayerSet(*mdlIdP, 1);
        Hu3DParticleHookSet(*mdlIdP, fn_1_DE90);
        Hu3DModelCameraSet(*mdlIdP, 1);
        if (*workP == NULL) {
            *workP = HuMemDirectMallocNum(HEAP_HEAP, 150 * sizeof(M765_EFFWORK), HU_MEMNUM_OVL);
        }
        if (no == 0) {
            Hu3DParticleBlendModeSet(*mdlIdP, 0);
        }
        else {
            Hu3DParticleBlendModeSet(*mdlIdP, 1);
        }
        particle = Hu3DData[*mdlIdP].hookData;
        particle->emitCnt = 0;
        particle->work = *workP;
        particle->count = 1;
        for (data = particle->data, j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_DE90(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M765_EFFWORK *work = particle->work;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 c;
    if (particle->count == 0) {
        for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
            data->scale = 0.0f;
        }
    }
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->scale) {
        data->vel.x *= work[i].decay.x;
        data->vel.y *= work[i].decay.y;
        data->vel.z *= work[i].decay.z;
        VECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.y += work[i].gravity;
        c = data->color.r + work[i].colorSpeed * (work[i].colorEnd.r - work[i].color.r);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.r = c;
        c = data->color.g + work[i].colorSpeed * (work[i].colorEnd.g - work[i].color.g);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.g = c;
        c = data->color.b + work[i].colorSpeed * (work[i].colorEnd.b - work[i].color.b);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.b = c;
        c = data->color.a + work[i].alphaSpeed;
        if (c < 1) {
            data->scale = 0.0f;
        }
        data->color.a = c;
        if (data->scale) {
            if (work[i].flag & 1) {
                data->scale = data->scaleBase * (((data->time + i) & 1) ? 1.0 : 0.5);
            }
            else {
                data->scale = data->scaleBase;
            }
            data->scaleBase += work[i].scaleSpeed;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
        data->time++;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
