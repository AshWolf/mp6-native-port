#include "REL/nomath.h"
#include "REL/m764dll.h"

HuVecF lbl_1_data_30 = { 0.0f, 20000.0f, 100.0f };
HuVecF lbl_1_data_3C = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_48 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_54 = { 0.0f, 1000.0f, 1000.0f };
HuVecF lbl_1_data_60 = { -1.0f, -1.0f, -1.0f };
GXColor lbl_1_data_6C = { 0xCC, 0xCC, 0xCC, 0xFF };

s32 lbl_1_bss_10;

void fn_1_9B4(M764_WORK *work, OMOBJMAN *objman)
{
    s32 i;
    s32 j;
    s16 tmp;
    s16 a;
    s16 b;
    HuVecF dir;
    memset(work, 0, sizeof(M764_WORK));
    work->objman = objman;
    work->unkC = 3600;
    work->unk1038 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_47D4(&work->camera, work);
    dir = (HuVecF) { -lbl_1_data_54.x, -lbl_1_data_54.y, -lbl_1_data_54.z };
    PSVECNormalize(&dir, &lbl_1_data_60);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_54, &lbl_1_data_60, &lbl_1_data_6C);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DAmbColorSet(0.5f, 0.5f, 0.5f);
    fn_1_1AA0(&work->effect, work);
    fn_1_4238(&work->stage, work);
    for (i = 0; i < 4; i++) {
        fn_1_5C8C(&work->player[i], i, work);
    }
    {
    s16 order[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 16; i++) {
        a = frand() & 3;
        b = frand() & 3;
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    for (i = 0; i < 4; i++) {
        work->player[i].unk30 = order[i];
    }
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (work->player[i].unk30 > work->player[j].unk30 && work->player[i].pad.com.dif < work->player[j].pad.com.dif) {
                tmp = work->player[i].unk30;
                work->player[i].unk30 = work->player[j].unk30;
                work->player[j].unk30 = tmp;
            }
        }
    }
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
    Hu3DShadowCreate(40.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(200);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_48, &lbl_1_data_3C);
    lbl_1_bss_10 = (frand() % 180) + 60;
}

void fn_1_DAC(M764_WORK *work)
{
    s32 i;
    Hu3DGLightKill(work->lightId);
    for (i = 0; i < 4; i++) {
        fn_1_5F5C(&work->player[i]);
    }
    fn_1_4600(&work->stage);
    fn_1_1E08(&work->effect);
    fn_1_49F8(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M764_WORK));
    fn_1_76C();
}

s32 fn_1_E50(M764_WORK *work, s32 arg1)
{
    M764_EFFECT *effect = &work->effect;
    s32 i;
    s32 result = 0;
    float t;
    HuVecF pos;
    fn_1_4A28(&work->camera);
    fn_1_1EBC(&work->effect);
    fn_1_4684(&work->stage);
    for (i = 0; i < 4; i++) {
        fn_1_5FD4(&work->player[i]);
    }
    if (work->mode == 4) {
        pos = lbl_1_data_54;
        pos.y = work->effect.unk18 + lbl_1_data_54.y;
        Hu3DGLightPosSetV(work->lightId, &pos, &lbl_1_data_60);
    }
    if ((work->player[0].unk6C || work->player[0].unk70) && (work->player[1].unk6C || work->player[1].unk70)
        && (work->player[2].unk6C || work->player[2].unk70) && (work->player[3].unk6C || work->player[3].unk70)) {
        if (work->seNo >= 0) {
            fn_1_604(work->seNo);
            work->seNo = -1;
        }
        result = 1;
    }
    if (work->mode == 4) {
        if (lbl_1_bss_10 > 0) {
            lbl_1_bss_10--;
        }
        else {
            switch (frand() % 3) {
                case 0:
                    fn_1_5DC(0x6D3);
                    break;
                case 1:
                    fn_1_5DC(0x6D4);
                    break;
                case 2:
                    fn_1_5DC(0x6D5);
                    break;
            }
            lbl_1_bss_10 = (frand() % 120) + 180;
        }
    }
    t = (work->unk1048 % 240) / 240.0f;
    if (work->mode < 8) {
        work->unk1038.y = 10.0 * sin(M_PI * (360.0f * t) / 180.0);
    }
    work->unk1048++;
    return result;
}

void fn_1_1148(M764_WORK *work, s32 hide)
{
    M764_EFFECT *effect = &work->effect;
    M764_STAGE *stage = &work->stage;
    if (hide) {
        Hu3DModelAttrSet(stage->mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(stage->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowReset(stage->mdlId);
    }
    else {
        Hu3DModelAttrReset(stage->mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId, HU3D_ATTR_DISPOFF);
    }
}

Quaternion fn_1_11D0(Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
    float dot;
    float s;
    PSVECCrossProduct(a, b, &cross);
    dot = PSVECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf(2.0f * (1.0f + dot));
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = s / 2.0f;
    }
    else if (dot < 0.0f) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    }
    else {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    return q;
}

#pragma auto_inline on
HuVecF fn_1_1540(Vec *a, Vec *b)
{
    HuVecF n;
    HuVecF proj;
    float d;
    PSVECNormalize(b, &n);
    d = PSVECDotProduct(&n, a);
    PSVECScale(&n, &proj, d);
    return proj;
}
#pragma auto_inline reset

void fn_1_15BC(Vec *a, Vec *b)
{
    HuVecF proj;
    float lenProj;
    float lenB;
    proj = fn_1_1540(a, b);
    lenProj = PSVECMag(&proj);
    lenB = PSVECMag(b);
    if (lenProj > lenB) {
        PSVECScale(&proj, &proj, lenB / lenProj);
    }
    PSVECSubtract(b, &proj, &proj);
    PSVECAdd(a, &proj, a);
}

void fn_1_16B4(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec *pa = a;
    float lenCB;
    float lenAB;
    float lenCA;
    float t;
    float dotCA;
    float dotAB;
    HuVecF cb;
    HuVecF ab;
    HuVecF ca;
    HuVecF r;
    HuVecF nCB;
    HuVecF nAB;
    HuVecF nCA;
    PSVECSubtract(c, b, &cb);
    PSVECSubtract(pa, b, &ab);
    PSVECSubtract(c, pa, &ca);
    lenCB = PSVECMag(&cb);
    lenAB = PSVECMag(&ab);
    lenCA = PSVECMag(&ca);
    PSVECNormalize(&cb, &nCB);
    PSVECNormalize(&ab, &nAB);
    PSVECNormalize(&ca, &nCA);
    dotCA = PSVECDotProduct(&nCA, &nCB);
    dotAB = PSVECDotProduct(&nAB, &nCB);
    if (dotCA > 0.0f && dotAB > 0.0f) {
        t = PSVECDotProduct(&ab, &nCB);
        PSVECScale(&nCB, &r, t);
        PSVECAdd(&r, b, &r);
        *out = r;
    }
    else if (lenAB < lenCA) {
        *out = *b;
    }
    else {
        *out = *c;
    }
}

s32 fn_1_189C(Vec *n, float d, Vec *a, Vec *b, u16 *flag)
{
    float da;
    float db;
    float t;
    s32 inA;
    s32 inB;
    HuVecF v;
    da = -PSVECDotProduct(a, n);
    db = -PSVECDotProduct(b, n);
    inA = d + da >= 0.0f;
    inB = d + db >= 0.0f;
    if (inA && inB) {
        return 1;
    }
    if (!inA && !inB) {
        return 0;
    }
    if (!inA) {
        PSVECSubtract(a, b, &v);
        t = (d + db) / (-da + db);
        PSVECScale(&v, &v, t);
        PSVECAdd(b, &v, a);
        *flag |= 1;
    }
    if (!inB) {
        PSVECSubtract(b, a, &v);
        t = (d + da) / (-db + da);
        PSVECScale(&v, &v, t);
        PSVECAdd(a, &v, b);
        *flag |= 2;
    }
    return 1;
}

void fn_1_1A60(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
