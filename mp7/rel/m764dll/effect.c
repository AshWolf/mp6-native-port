#include "REL/nomath.h"
#include "REL/m764dll.h"

#define M764_CLAMP(x, lo, hi) (((x) > (hi)) ? (hi) : (((x) < (lo)) ? (lo) : (x)))

#define M764_CPU_MODE_SET(cpu, m) \
    {                             \
        (cpu).mode = (m);         \
        (cpu).time = 0;           \
        (cpu).unk6 = 0;           \
        (cpu).unkC = 0;           \
        (cpu).unk4C = 0.0f;       \
    }

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

HuVecF lbl_1_data_70 = { 0.0f, 0.0f, 300.0f };
HuVecF lbl_1_data_7C = { 0.0f, 0.1f, -1.0f };
GXColor lbl_1_data_88 = { 0xFF, 0x30, 0x20, 0xFF };

s16 lbl_1_bss_618[128];
HuVecF lbl_1_bss_18[128];

void fn_1_1AA0(M764_EFFECT *effect, M764_WORK *work)
{
    M764_CAMERA *camera = &work->camera;
    s32 i;
    HU3D_MODELID mdlId;
    float y;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID particleId;
    memset(effect, 0, sizeof(M764_EFFECT));
    effect->work = work;
    y = -1350.0f;
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            effect->mdlId[i] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x8E0001), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            effect->mdlId[i] = mdlId = Hu3DModelLink(effect->mdlId[0]);
        }
        Hu3DModelPosSet(mdlId, 0.0f, y, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, (u16)camera->cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        y += 1350.0f;
    }
    effect->anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x8E0012), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        fn_1_7F2C(&effect->cpu[i], i, effect);
    }
    CharEffectLayerSet(2);
    effect->particleId = particleId = Hu3DParticleCreate(effect->anim, 128);
    Hu3DModelLayerSet(particleId, 2);
    Hu3DModelCameraSet(particleId, camera->cameraBit);
    Hu3DParticleHookSet(particleId, fn_1_1A60);
    Hu3DParticleBlendModeSet(particleId, 1);
    Hu3DParticleAnimModeSet(particleId, 0);
    particle = Hu3DData[particleId].hookData;
    particle->emitCnt = 0;
    particle->work = NULL;
    particle->count = 1;
    for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
        effect->unk56E[i] = 0;
        data->cameraBit = camera->cameraBit;
        data->scale = 0.0f;
    }
    for (i = 0; i < 11; i++) {
        fn_1_BC64(&effect->object[i], i, effect);
    }
    effect->lightId = Hu3DGLightCreateV(&lbl_1_data_70, &lbl_1_data_7C, &lbl_1_data_88);
    Hu3DGLightStaticSet(effect->lightId, 1);
    Hu3DGLightPointSet(effect->lightId, 2000.0f, 0.5f, GX_DA_STEEP);
    Hu3DGLightColorSet(effect->lightId, 0, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DHookFuncCreate(fn_1_38A8), 0);
    memset(lbl_1_bss_618, 0, sizeof(lbl_1_bss_618));
}

void fn_1_1E08(M764_EFFECT *effect)
{
    s32 i;
    Hu3DGLightKill(effect->lightId);
    for (i = 0; i < 11; i++) {
        fn_1_BDD8(&effect->object[i]);
    }
    for (i = 0; i < 3; i++) {
        fn_1_8328(&effect->cpu[i]);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelKill(effect->mdlId[i]);
    }
    memset(effect, 0, sizeof(M764_EFFECT));
}

s32 fn_1_1EBC(M764_EFFECT *effect)
{
    M764_WORK *work = effect->work;
    M764_CAMERA *camera = &work->camera;
    s32 i;
    s32 j;
    s32 result;
    s32 frames;
    s16 num;
    float max;
    float speed;
    float t;
    float s;
    float y;
    M764_PLAYER *player;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID particleId;
    HuVecF lightPos;
    HuVecF sum;
    GXColor color;

    result = FALSE;
    frames = 3600;
    max = 4050.0f;
    speed = max / frames;
    switch (effect->mode) {
        case 0:
            effect->unk18 = 0.0f;
            effect->mode = 1;
            effect->time = 0;
            effect->phase = 0;
            effect->phaseTime = 0;
        case 1:
            if (work->mode == 4) {
                effect->mode = 2;
                effect->time = 0;
            }
            break;
        case 2:
            effect->unk18 += speed;
            if (effect->unk18 >= 4050.0f) {
                effect->unk18 = 4050.0f;
                effect->mode = 3;
                effect->time = 0;
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                if (player->unk6C == 0) {
                    player->unk70 = 1;
                    player->mode = 40;
                    player->time = 0;
                }
            }
            effect->mode = 4;
            effect->time = 0;
            break;
        case 4:
            result = TRUE;
            break;
    }
    switch (effect->phase) {
        case 0:
            if (work->mode != 4) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 1);
            }
            effect->unk2C = 90;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 1:
            if (effect->phaseTime >= 30) {
                t = (effect->phaseTime - 30) / 90.0f;
                t = M764_CLAMP(t, 0.0f, 1.0f);
                t = (t < 0.1f) ? (t / 0.1f) : (1.0f - ((t - 0.1f) / 0.9f));
                camera->unk54.y += 0.02f * ((500.0f * t) - camera->unk54.y);
                camera->unk60.y += 0.02f * ((-250.0f * t) - camera->unk60.y);
            }
            if (effect->cpuFlag == 0) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 0);
            }
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 2:
            camera->unk54.y += 0.02f * -camera->unk54.y;
            camera->unk60.y += 0.02f * -camera->unk60.y;
            if (effect->phaseTime < 120) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 2);
            }
            effect->unk2C = 60;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 3:
            if (effect->phaseTime < 700) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 4);
            }
            effect->unk2C = 150;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 4:
            if (effect->phaseTime < 360) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 2);
            }
            effect->unk2C = 90;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 5:
            if (effect->phaseTime < 650) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 5);
            }
            effect->unk2C = 150;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 6:
            if (effect->phaseTime < 340) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 3);
            }
            effect->unk2C = 100;
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 7:
            if (effect->phaseTime < 1050) {
                break;
            }
            for (i = 0; i < 3; i++) {
                M764_CPU_MODE_SET(effect->cpu[i], 6);
            }
            effect->phase++;
            effect->phaseTime = 0;
            break;
        case 8:
            break;
    }
    effect->cpuFlag = 0;
    for (i = 0; i < 3; i++) {
        effect->cpuFlag |= fn_1_8388(&effect->cpu[i]);
    }
    for (i = 0; i < 11; i++) {
        fn_1_BE18(&effect->object[i]);
    }
    num = 0;
    sum = (HuVecF) { 0.0f, 0.0f, 0.0f };
    particleId = effect->particleId;
    particle = Hu3DData[particleId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        if (effect->unk56E[i] != 0) {
            t = effect->unk56E[i] / 40.0f;
            data->cameraBit = camera->cameraBit;
            data->scale = 150.0f + (10.0f * ((frand() % 65535) / 65535.0f));
            data->pos.x = effect->unk670[i].x + work->unk1038.x;
            data->pos.y = effect->unk670[i].y + work->unk1038.y;
            data->pos.z = effect->unk670[i].z + work->unk1038.z;
            VECAdd(&sum, &data->pos, &sum);
            s = (t > 0.8f) ? 1.0f : (t / 0.8f);
            data->color.r = 96.0f + (32.0f * (1.0f - s));
            data->color.g = 16.0f + (48.0f * (1.0f - s));
            data->color.b = 16.0f + (48.0f * (1.0f - s));
            s = 2.0 * sin(M_PI * (180.0f * s) / 180.0);
            s = M764_CLAMP(s, 0.0f, 1.0f);
            data->color.a = 255.0f * s;
            if ((i & 1) && effect->unk56E[i] == 5) {
                for (j = 0; j < 128; j++) {
                    if (lbl_1_bss_618[j] == 0) {
                        lbl_1_bss_18[j] = effect->unk670[i];
                        lbl_1_bss_18[j].z = -5.0f;
                        lbl_1_bss_618[j] = 60;
                        break;
                    }
                }
            }
            if (work->mode != 4) {
                effect->unk56E[i] += 4;
            }
            if (effect->unk56E[i]++ > 40) {
                effect->unk56E[i] = 0;
                data->scale = 0.0f;
            }
            num++;
        }
        else {
            data->scale = 0.0f;
        }
    }
    t = (float)num * 0.015625f;
    t = M764_CLAMP(t, 0.0f, 1.0f);
    effect->lightPower += 0.1f * (t - effect->lightPower);
    if (num != 0) {
        VECScale(&sum, &lightPos, 1.0f / num);
        VECAdd(&lightPos, &lbl_1_data_70, &lightPos);
        Hu3DGLightPosSetV(effect->lightId, &lightPos, &lbl_1_data_7C);
    }
    color.r = lbl_1_data_88.r * effect->lightPower;
    color.g = lbl_1_data_88.g * effect->lightPower;
    color.b = lbl_1_data_88.b * effect->lightPower;
    color.a = lbl_1_data_88.a * effect->lightPower;
    Hu3DGLightColorSet(effect->lightId, color.r, color.g, color.b, color.a);
    t = (effect->lightPower < 0.5f) ? 1.0f : (1.0f - (0.9f * ((effect->lightPower - 0.5f) / 0.5f)));
    Hu3DAmbColorSet(0.5f * t, 0.5f * t, 0.5f * t);
    y = -1350.0f;
    for (i = 0; i < 6; i++) {
        lightPos = (HuVecF) { work->unk1038.x, work->unk1038.y + y, work->unk1038.z };
        Hu3DModelPosSetV(effect->mdlId[i], &lightPos);
        y += 1350.0f;
    }
    effect->phaseTime++;
    effect->time++;
    return result;
}

void fn_1_3054(M764_EFFECT *effect, HuVecF *pos)
{
    HU3D_MODELID particleId = effect->particleId;
    HU3D_PARTICLE *particle = Hu3DData[particleId].hookData;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;
    for (i = 0; i < particle->maxCnt; i++) {
        if (effect->unk56E[i] == 0) {
            effect->unk56E[i] = 1;
            effect->unk670[i] = *pos;
            break;
        }
    }
}

s16 fn_1_3104(M764_EFFECT *effect, HuVecF *pos)
{
    M764_WORK *work = effect->work;
    HU3D_MODELID particleId;
    HU3D_PARTICLE *particle;
    M764_OBJECT *object;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HuVecF dir;
    float dist;
    if (work->mode != 4) {
        return 0;
    }
    particleId = effect->particleId;
    particle = Hu3DData[particleId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++) {
        if (effect->unk56E[i] != 0) {
            VECSubtract(pos, &effect->unk670[i], &dir);
            dir.z = 0.0f;
            dist = VECMag(&dir);
            if (dist < 60.0f) {
                return 1;
            }
        }
    }
    for (i = 0; i < 11; i++) {
        object = &effect->object[i];
        VECSubtract(pos, &effect->object[i].pos, &dir);
        dir.z = 0.0f;
        dist = VECMag(&dir);
        if (dist < 120.0f) {
            return 2;
        }
    }
    return 0;
}

s32 fn_1_327C(M764_EFFECT *effect, HuVecF *pos, HuVecF *out)
{
    M764_WORK *work = effect->work;
    HU3D_PARTICLE *particle;
    s32 result;
    s32 near;
    s32 i;
    HU3D_MODELID particleId;
    M764_OBJECT *object;
    HU3D_PARTICLE_DATA *data;
    M764_CPU *cpu;
    float dist;
    float t;
    HuVecF dir;
    HuVecF lineEnd;
    HuVecF nearest;
    HuVecF sum;
    HuVecF lineStart;

    result = FALSE;
    sum = (HuVecF) { 0.0f, 0.0f, 0.0f };
    near = FALSE;
    particleId = effect->particleId;
    particle = Hu3DData[particleId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++) {
        if (effect->unk56E[i] != 0) {
            VECSubtract(pos, &effect->unk670[i], &dir);
            dir.z = 0.0f;
            dist = VECMag(&dir);
            if (dist < 300.0f) {
                near = TRUE;
                if (dist < 160.0f) {
                    t = (dist - 60.0f) / 100.0f;
                    t = 1.0f - M764_CLAMP(t, 0.0f, 1.0f);
                    if (dist) {
                        VECNormalize(&dir, &dir);
                    }
                    VECScale(&dir, &dir, t);
                    VECAdd(&sum, &dir, &sum);
                    result = TRUE;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        VECSubtract(pos, &effect->cpu[i].unk13C, &dir);
        dir.z = 0.0f;
        dist = VECMag(&dir);
        if (dist < 300.0f) {
            near = TRUE;
            break;
        }
    }
    if (near) {
        for (i = 0; i < 3; i++) {
            cpu = &effect->cpu[i];
            VECSubtract(&cpu->unk13C, &cpu->unk148, &dir);
            dist = VECMag(&dir);
            if (dist && (cpu->unk58 != 0 || cpu->eff.fireTime != 0)) {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10000.0f);
                VECAdd(&cpu->unk13C, &dir, &lineEnd);
                VECSubtract(&cpu->unk13C, &dir, &lineStart);
                fn_1_16B4(pos, &lineStart, &lineEnd, &nearest);
                VECSubtract(pos, &nearest, &dir);
                dir.z = 0.0f;
                dist = VECMag(&dir);
                if (dist < 160.0f) {
                    t = (dist - 60.0f) / 100.0f;
                    t = 1.0f - M764_CLAMP(t, 0.0f, 1.0f);
                    if (dist) {
                        VECNormalize(&dir, &dir);
                    }
                    VECScale(&dir, &dir, t);
                    VECAdd(&sum, &dir, &sum);
                    result = TRUE;
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        object = &effect->object[i];
        VECSubtract(pos, &effect->object[i].pos, &dir);
        dir.z = 0.0f;
        dist = VECMag(&dir);
        if (dist < 244.0f) {
            t = (dist - 144.0f) / 100.0f;
            t = 1.0f - M764_CLAMP(t, 0.0f, 1.0f);
            if (dist) {
                VECNormalize(&dir, &dir);
            }
            VECScale(&dir, &dir, 2.0f * t);
            VECAdd(&sum, &dir, &sum);
            result = TRUE;
        }
    }
    if (VECMag(&sum)) {
        VECNormalize(&sum, &sum);
    }
    *out = sum;
    return result;
}

void fn_1_38A8(HU3D_MODEL *model, Mtx *mtx)
{
    M764_WORK *work = lbl_1_bss_0;
    s32 i;
    s32 num;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    float w;
    float h;
    float t;
    float alpha;
    float red;
    float green;
    HuVecF pos;
    HuVecF v0;
    HuVecF v1;
    HuVecF v2;
    HuVecF v3;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGB, GX_RGBA8, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_NOOP);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetZCompLoc(GX_FALSE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    HuSprTexLoad(work->effect.anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    w = 150.0f;
    h = 150.0f;
    num = 0;
    for (i = 0; i < 128; i++) {
        if (lbl_1_bss_618[i] != 0) {
            num++;
        }
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, num * 4);
    for (i = 0; i < 128; i++) {
        r = g = b = a = 0;
        if (lbl_1_bss_618[i] == 0) {
            continue;
        }
        pos = lbl_1_bss_18[i];
        VECAdd(&pos, &work->unk1038, &pos);
        t = lbl_1_bss_618[i] / 60.0f;
        alpha = (t > 0.8f) ? (1.0f - ((t - 0.8f) / 0.2f)) : ((t < 0.1f) ? (t / 0.1f) : 1.0f);
        red = (t > 0.8f) ? (1.0f - ((t - 0.8f) / 0.2f)) : ((t < 0.1f) ? 0.0f : ((t < 0.3f) ? ((t - 0.3f) / 0.2f) : 1.0f));
        green = (t > 0.8f) ? (1.0f - ((t - 0.8f) / 0.2f)) : ((t < 0.3f) ? 0.0f : ((t < 0.5f) ? ((t - 0.3f) / 0.2f) : 1.0f));
        a = 96.0f * alpha;
        r = 255.0f * red;
        g = 96.0f * green;
        b = 96.0f * green;
        v0.x = pos.z;
        v0.y = pos.y + (0.5f * h);
        v0.z = 576.0f * ((pos.x - (0.5f * w)) / 640.0f);
        GXPosition3f32(v0.z, v0.y, v0.x);
        GXColor4u8(r, g, b, a);
        GXTexCoord2f32(0.0f, 0.0f);
        v1.x = pos.z;
        v1.y = pos.y + (0.5f * h);
        v1.z = 576.0f * ((pos.x + (0.5f * w)) / 640.0f);
        GXPosition3f32(v1.z, v1.y, v1.x);
        GXColor4u8(r, g, b, a);
        GXTexCoord2f32(1.0f, 0.0f);
        v2.x = pos.z;
        v2.y = pos.y - (0.5f * h);
        v2.z = 576.0f * ((pos.x + (0.5f * w)) / 640.0f);
        GXPosition3f32(v2.z, v2.y, v2.x);
        GXColor4u8(r, g, b, a);
        GXTexCoord2f32(1.0f, 0.1f);
        v3.x = pos.z;
        v3.y = pos.y - (0.5f * h);
        v3.z = 576.0f * ((pos.x - (0.5f * w)) / 640.0f);
        GXPosition3f32(v3.z, v3.y, v3.x);
        GXColor4u8(r, g, b, a);
        GXTexCoord2f32(0.0f, 0.1f);
        lbl_1_bss_618[i]--;
    }
}
