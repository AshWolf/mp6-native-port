#include "REL/nomath.h"
#include "REL/m763dll.h"

extern M763_WORK *lbl_1_bss_0;

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))
#define RAND01() ((frand() % 65535) / 65535.0f)

HuVecF lbl_1_data_520 = { 0.0f, 1000.0f, 0.0f };
HuVecF lbl_1_data_52C = { 0.0f, -1.0f, 0.02f };
GXColor lbl_1_data_538 = { 0x80, 0x00, 0x00, 0xFF };
HuVecF lbl_1_data_53C[3] = { { 245.0f, 60.0f, -315.0f }, { 245.0f, 60.0f, 0.0f }, { 245.0f, 60.0f, 315.0f } };

void fn_1_CB50(M763_EFFSUB *sub, s16 idx);
void fn_1_CBCC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_CC0C(M763_EFFSUBA *a, M763_EFFSUB *sub);
void fn_1_CD64(M763_EFFSUBA *a);
void fn_1_CDBC(M763_EFFSUBA *a);
void fn_1_D5B8(M763_EFFSUBA *a, M763_PLAYER *player);
void fn_1_D8E4(M763_EFFSUBB *b, M763_EFFSUB *sub);
void fn_1_DB28(M763_EFFSUBB *b);
void fn_1_DB90(M763_EFFSUBB *b);
void fn_1_E040(M763_EFFSUBB *b, M763_PLAYER *player);

void fn_1_B630(M763_EFFSUB *sub, M763_EFFECT *effect)
{
    s16 mdlId;
    s32 i;
    memset(sub, 0, sizeof(M763_EFFSUB));
    sub->effect = effect;
    sub->mdlIdC = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D000C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    sub->unk1C = sub->unk18 = 0.0f;
    sub->unk20 = 0.01f;
    sub->unk38 = 0;
    sub->anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0034), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        fn_1_CC0C(&sub->a[i], sub);
    }
    for (i = 0; i < 9; i++) {
        fn_1_D8E4(&sub->b[i], sub);
    }
    sub->lightId = Hu3DGLightCreateV(&lbl_1_data_520, &lbl_1_data_52C, &lbl_1_data_538);
    Hu3DGLightStaticSet(sub->lightId, 1);
    Hu3DGLightSpotSet(sub->lightId, 45.0f, GX_SP_COS);
    Hu3DGLightColorSet(sub->lightId, 0, 0, 0, 0);
    sub->unk410 = 0.0f;
    sub->mdlId10 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D000E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    sub->mdlId12 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D000F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    sub->mdlId14 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0010), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    sub->unk414 = 0;
    sub->seNo = -1;
}

void fn_1_BA5C(M763_EFFSUB *sub)
{
    s32 i;
    Hu3DModelKill(sub->mdlId14);
    Hu3DModelKill(sub->mdlId12);
    Hu3DModelKill(sub->mdlId10);
    Hu3DGLightKill(sub->lightId);
    for (i = 0; i < 9; i++) {
        fn_1_DB28(&sub->b[i]);
    }
    for (i = 0; i < 3; i++) {
        fn_1_CD64(&sub->a[i]);
    }
    Hu3DModelKill(sub->mdlIdC);
    memset(sub, 0, sizeof(M763_EFFSUB));
}

void fn_1_BB0C(M763_EFFSUB *sub)
{
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    M763_EFFSUBA *a;
    M763_EFFSUBB *b;
    s32 i;
    float x;
    float t;
    float scale;
    HuVecF pos;
    GXColor color;

    sub->unk1C += sub->unk20 * (sub->unk18 - sub->unk1C);
    sub->unk1C = CLAMP01(sub->unk1C);
    x = (-300.0f + effect->unk10) + (-1200.0f * (1.0f - sub->unk1C));
    sub->ofs += 0.2f * (sub->vel - sub->ofs);
    sub->vel *= 0.99f;
    sub->pos.x = x + sub->ofs;
    sub->pos.y = 0.0f;
    sub->pos.z = 0.0f;
    if (sub->pos.x >= 16140.0f) {
        sub->pos.x = 16140.0f;
        if (!sub->unk414) {
            fn_1_5EC(0x6C8);
            fn_1_9EC8(camera, 10, 20.0f, 0.95f, 90.0f);
            sub->vel = -80.0f;
        }
        sub->unk414 = 1;
    }
    Hu3DModelPosSetV(sub->mdlIdC, &sub->pos);
    t = fmodf(15300.0f + sub->pos.x, 1530.0f) / 1530.0f;
    Hu3DMotionTimeSet(sub->mdlIdC, t * Hu3DMotionMaxTimeGet(sub->mdlIdC));
    if (sub->seNo < 0) {
        if (work->mode == 4 && effect->unk4 >= 2) {
            sub->seNo = fn_1_5EC(0x6C6);
        }
    }
    else if (work->mode != 4 || sub->unk414) {
        fn_1_614(sub->seNo);
        sub->seNo = -1;
    }
    sub->a[0].pos = lbl_1_data_53C[0];
    sub->a[0].pos.x += sub->pos.x;
    sub->a[1].pos = lbl_1_data_53C[1];
    sub->a[1].pos.x += sub->pos.x;
    sub->a[2].pos = lbl_1_data_53C[2];
    sub->a[2].pos.x += sub->pos.x;
    sub->count = 0;
    for (i = 0; i < 3; i++) {
        a = &sub->a[i];
        a->unk18 = 1;
        if (!sub->unk3C && work->mode == 4 && !a->wait && !a->dur && sub->unk18 >= sub->unk1C && sub->unk1C > sub->unk18 - 0.1f) {
            if (RAND01() > 0.4f || effect->unkC == 3) {
                a->dur = 60.0f * (1.0f + 2.0f * RAND01());
            }
            else {
                a->wait = 60.0f * (0.5f + 0.5f * RAND01());
            }
        }
        if (sub->pos.x >= 15700.0f) {
            a->dur = 0;
            a->wait = 60;
        }
        if (sub->unk18 <= 0.0f) {
            a->wait = 60;
        }
        if (a->wait) {
            a->unk10 = 0;
            a->dur = 0;
            a->wait--;
        }
        else if (a->dur) {
            a->wait = 0;
            if (!a->unk14 && !a->unk10) {
                a->unk10 = 1;
                a->pos = sub->pos;
                a->time = 0;
                a->unk30 = 90.0f;
            }
            a->unk30 = 90.0 + 20.0 * sin(M_PI * (360.0f * ((a->time % 90) / 90.0f)) / 180.0);
            if (--a->dur <= 0) {
                a->unk10 = 0;
            }
        }
        fn_1_CDBC(a);
    }
    if (sub->timer <= 0) {
        if (sub->unk3C && work->mode == 4 && sub->unk18 >= sub->unk1C && sub->unk1C > sub->unk18 - 0.1f && sub->pos.x < 15700.0f) {
            if (RAND01() < 0.3f) {
                fn_1_CB50(sub, 0);
                fn_1_CB50(sub, 1);
                fn_1_CB50(sub, 2);
            }
            else {
                switch (frand() % 3) {
                    case 0:
                        fn_1_CB50(sub, 0);
                        fn_1_CB50(sub, 1);
                        break;
                    case 1:
                        fn_1_CB50(sub, 1);
                        fn_1_CB50(sub, 2);
                        break;
                    case 2:
                        fn_1_CB50(sub, 0);
                        fn_1_CB50(sub, 2);
                        break;
                }
            }
        }
        sub->timer = 50.0f + 20.0f * RAND01();
    }
    sub->timer--;
    sub->count2 = 0;
    for (i = 0; i < 9; i++) {
        b = &sub->b[i];
        if (b->active) {
            sub->count2++;
        }
        fn_1_DB90(b);
    }
    pos = sub->pos;
    pos.x += 245.0f;
    pos.y = lbl_1_data_520.y;
    Hu3DGLightPosSetV(sub->lightId, &pos, &lbl_1_data_52C);
    t = sub->count / 60.0f;
    if (sub->unk3C) {
        t += sub->count2 / 9.0f;
    }
    t = CLAMP01(t);
    sub->unk410 += 0.05f * (t - sub->unk410);
    sub->unk410 = CLAMP01(sub->unk410);
    color.r = lbl_1_data_538.r * sub->unk410;
    color.g = lbl_1_data_538.g * sub->unk410;
    color.b = lbl_1_data_538.b * sub->unk410;
    color.a = lbl_1_data_538.a * sub->unk410;
    Hu3DGLightColorSet(sub->lightId, color.r, color.g, color.b, color.a);
    Hu3DModelPosSet(sub->mdlId10, sub->pos.x, 183.0f + sub->pos.y, sub->pos.z);
    Hu3DModelPosSet(sub->mdlId12, sub->pos.x, 183.0f + sub->pos.y, sub->pos.z);
    Hu3DModelPosSet(sub->mdlId14, sub->pos.x, 183.0f + sub->pos.y, sub->pos.z);
    scale = 0.98f + 0.02f * (1.0 + sin(M_PI * (360.0f * ((sub->time % 90) / 90.0f)) / 180.0));
    Hu3DModelScaleSet(sub->mdlId10, 1.0f, scale, 1.0f);
    scale = 0.98f + 0.02f * (1.0 + sin(M_PI * (360.0f * ((sub->time % 80) / 80.0f)) / 180.0));
    Hu3DModelScaleSet(sub->mdlId12, 1.0f, scale, 1.0f);
    scale = 0.98f + 0.02f * (1.0 + sin(M_PI * (360.0f * ((sub->time % 85) / 85.0f)) / 180.0));
    Hu3DModelScaleSet(sub->mdlId14, 1.0f, scale, 1.0f);
    sub->time++;
}

void fn_1_CB50(M763_EFFSUB *sub, s16 idx)
{
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    M763_EFFSUBB *b;
    s32 i;
    for (i = 0; i < 9; i++) {
        b = &sub->b[i];
        if (!b->active) {
            b->idx = idx;
            b->active = 1;
            b->mode = 0;
            b->time = 0;
            break;
        }
    }
}

void fn_1_CBCC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_CC0C(M763_EFFSUBA *a, M763_EFFSUB *sub)
{
    s32 i;
    M763_EFFSUB *s = sub;
    M763_EFFECT *effect = s->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 mdlId;
    memset(a, 0, sizeof(M763_EFFSUBA));
    a->sub = sub;
    a->unk10 = 0;
    a->unk14 = 0;
    a->unk18 = 0;
    a->unk1C = 0;
    a->seNo = -1;
    a->mdlId = mdlId = Hu3DParticleCreate(s->anim, 20);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DParticleHookSet(mdlId, fn_1_CBCC);
    Hu3DParticleBlendModeSet(mdlId, 1);
    Hu3DParticleAnimModeSet(mdlId, 0);
    particle = Hu3DData[mdlId].hookData;
    particle->emitCnt = 0;
    particle->work = NULL;
    particle->count = 1;
    for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
        a->cnt[i] = 0;
        data->cameraBit = camera->cameraBit;
        data->scale = 0.0f;
    }
}

void fn_1_CD64(M763_EFFSUBA *a)
{
    M763_EFFSUB *sub = a->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    memset(a, 0, sizeof(M763_EFFSUBA));
}

void fn_1_CDBC(M763_EFFSUBA *a)
{
    M763_EFFSUB *sub = a->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s16 mdlId;
    s16 num;
    s32 emit;
    s32 alpha;
    M763_PLAYER *player;
    float t;
    HuVecF pos;

    if (a->unk18 && !a->unk1C) {
        a->unk1C = 1;
    }
    else if (!a->unk18 && a->unk1C) {
        particle = Hu3DData[a->mdlId].hookData;
        for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
            data->scale = 0.0f;
        }
        a->unk1C = 0;
    }
    if (!a->unk1C) {
        return;
    }
    if (!a->unk14) {
        if (a->unk10) {
            a->unk14 = 1;
            if (a->seNo < 0) {
                a->seNo = fn_1_5EC(0x6C5);
            }
        }
        else {
            if (a->seNo >= 0) {
                fn_1_614(a->seNo);
                a->seNo = -1;
            }
            return;
        }
    }
    mdlId = a->mdlId;
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    emit = 0;
    num = 0;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        if (a->cnt[i] != 0) {
            t = a->cnt[i] / 40.0f;
            pos.x = a->pos.x + sin(M_PI * a->ang[i] / 180.0) * (300.0f * t + 5.0f * RAND01());
            pos.y = a->pos.y + 30.0f * ((1.0f - t) * ((1.0f - t) * (1.0f - t)));
            pos.z = a->pos.z + cos(M_PI * a->ang[i] / 180.0) * (300.0f * t + 5.0f * RAND01());
            pos.z += 15.0f * ((i % 3) - 1);
            data->cameraBit = camera->cameraBit;
            data->scale = 80.0f + 200.0f * (t * t) + 10.0f * RAND01();
            data->scale *= 1.0f + 0.1f * ((i % 5) - 2);
            data->color.r = 128.0f + 96.0f * (1.0f - t);
            data->color.g = 32.0f + 96.0f * (1.0f - t) * (1.0f - t);
            data->color.b = 32.0f + 96.0f * (1.0f - t) * (1.0f - t);
            if (t < 0.9f) {
                alpha = 255;
            }
            else {
                alpha = (u8)(255.0f * (1.0f - (t - 0.9f) / 0.1f));
            }
            data->color.a = (u8)alpha;
            data->pos.x = pos.x;
            data->pos.y = pos.y;
            data->pos.z = pos.z;
            sub->count++;
            if (a->cnt[i]++ > 40) {
                a->ang[i] = 0.0f;
                a->cnt[i] = 0;
                data->scale = 0.0f;
            }
            num++;
        }
        else {
            if (a->unk10 && !emit && a->time % 3 == 0) {
                a->ang[i] = a->unk30;
                a->cnt[i] = 1;
                emit = 1;
            }
            data->scale = 0.0f;
        }
    }
    if (num) {
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            if (player->mode == 0) {
                fn_1_D5B8(a, player);
            }
        }
    }
    if (!num && !a->unk10 && a->unk14) {
        a->unk14 = 0;
    }
    a->time++;
}

void fn_1_D5B8(M763_EFFSUBA *a, M763_PLAYER *player)
{
    M763_EFFSUB *sub = a->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float t;
    float dx;
    float dy;
    float dz;
    if (work->mode != 4) {
        return;
    }
    mdlId = a->mdlId;
    particle = Hu3DData[mdlId].hookData;
    for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
        if (a->cnt[i] == 0) {
            continue;
        }
        t = a->cnt[i] / 40.0f;
        t = CLAMP01(t);
        dx = ABS(data->pos.x - player->pos->x);
        dy = ABS(data->pos.y - player->pos->y);
        dz = ABS(data->pos.z - player->pos->z);
        if (dx < 50.0f + 50.0f * t && dy < 150.0f && dz < 200.0f) {
            player->modeTime = 0;
            player->mode = 30;
            player->time = 0;
            player->subMode = 0;
            return;
        }
    }
}

void fn_1_D8E4(M763_EFFSUBB *b, M763_EFFSUB *sub)
{
    M763_EFFSUB *s = sub;
    M763_EFFECT *effect = s->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    s16 mdlId;
    memset(b, 0, sizeof(M763_EFFSUBB));
    b->sub = sub;
    if (b == &sub->b[0]) {
        b->mdlId10 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0026), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        b->mdlId10 = mdlId = Hu3DModelLink(sub->b[0].mdlId10);
    }
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, work->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    if (b == &sub->b[0]) {
        b->mdlId12 = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8D0027), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        b->mdlId12 = mdlId = Hu3DModelLink(sub->b[0].mdlId12);
    }
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, work->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_DB28(M763_EFFSUBB *b)
{
    M763_EFFSUB *sub = b->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    Hu3DModelKill(b->mdlId12);
    Hu3DModelKill(b->mdlId10);
    memset(b, 0, sizeof(M763_EFFSUBB));
}

void fn_1_DB90(M763_EFFSUBB *b)
{
    M763_EFFSUB *sub = b->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    M763_CAMERA *camera = &work->camera;
    M763_PLAYER *player;
    s32 i;
    float t;
    float lim;
    if (!b->active) {
        Hu3DModelAttrSet(b->mdlId10, HU3D_ATTR_DISPOFF);
        b->mode = 0;
        b->time = 0;
        return;
    }
    switch (b->mode) {
        case 0:
            Hu3DModelScaleSet(b->mdlId10, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(b->mdlId12, 0.0f, 0.0f, 0.0f);
            Hu3DMotionSpeedSet(b->mdlId10, 0.5f);
            b->mode++;
            b->time = 0;
        case 1:
            b->pos.x = 50.0f + (sub->pos.x + lbl_1_data_53C[b->idx].x);
            b->pos.y = 40.0f + lbl_1_data_53C[b->idx].y;
            b->pos.z = lbl_1_data_53C[b->idx].z;
            t = b->time / 15.0f;
            Hu3DModelScaleSet(b->mdlId10, 0.8f * t, 0.8f * t, 0.8f * t);
            Hu3DModelAttrReset(b->mdlId10, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(b->mdlId12, 0.6f * t, 0.6f * t, 0.6f * t);
            Hu3DModelAttrReset(b->mdlId12, HU3D_ATTR_DISPOFF);
            if (b->time >= 15) {
                Hu3DModelScaleSet(b->mdlId10, 0.8f, 0.8f, 0.8f);
                Hu3DModelScaleSet(b->mdlId12, 0.6f, 0.6f, 0.6f);
                b->mode++;
                b->time = 0;
                fn_1_5EC(0x6C7);
                fn_1_9EC8(camera, 10, 10.0f, 0.95f, 90.0f);
                fn_1_1162C(camera->cameraBit, &b->pos, 1);
                sub->vel = -80.0f;
            }
            break;
        case 2:
            b->pos.x += 16.0f;
            lim = lbl_1_data_53C[b->idx].y - 20.0f;
            if (b->pos.y > lim) {
                b->pos.y -= 0.5f;
            }
            else {
                b->pos.y = lim;
            }
            if (b->time >= 300 || b->pos.x > 1000.0f + effect->unk10) {
                b->mode++;
                b->time = 0;
            }
            break;
        case 3:
            Hu3DModelAttrSet(b->mdlId10, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(b->mdlId12, HU3D_ATTR_DISPOFF);
            b->mode = 0;
            b->time = 0;
            b->active = 0;
            break;
    }
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->mode == 0) {
            fn_1_E040(b, player);
        }
    }
    Hu3DModelPosSetV(b->mdlId10, &b->pos);
    Hu3DModelRotSetV(b->mdlId10, &b->rot);
    Hu3DModelPosSet(b->mdlId12, b->pos.x, 1.0f, b->pos.z);
    Hu3DModelRotSetV(b->mdlId12, &b->rot);
    b->time++;
}

void fn_1_E040(M763_EFFSUBB *b, M763_PLAYER *player)
{
    M763_EFFSUB *sub = b->sub;
    M763_EFFECT *effect = sub->effect;
    M763_WORK *work = effect->work;
    float dx;
    float dy;
    float dz;
    if (work->mode == 4) {
        dx = ABS(b->pos.x - player->pos->x);
        dy = ABS(40.0f - player->pos->y);
        dz = ABS(b->pos.z - player->pos->z);
        if (dx < 33.3f && dy < 50.0f && dz < 200.0f) {
            player->modeTime = 0;
            player->mode = 30;
            player->time = 0;
            player->subMode = 0;
            return;
        }
    }
}

M763_EFFSUBB *fn_1_E250(HuVecF *pos)
{
    M763_WORK *work = lbl_1_bss_0;
    M763_EFFECT *effect = &work->effect;
    M763_EFFSUB *sub = &effect->sub;
    M763_EFFSUBB *b;
    s32 i;
    for (i = 0; i < 9; i++) {
        b = &sub->b[i];
        if (b->active && pos->x >= b->pos.x && ABS(b->pos.x - pos->x) < 400.0f && ABS(b->pos.z - pos->z) < 210.0f) {
            return b;
        }
    }
    return NULL;
}
