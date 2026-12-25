#include "REL/nomath.h"
#include "REL/m765dll.h"

HuVecF lbl_1_data_30 = { 0.0f, 6000.0f, 100.0f };
HuVecF lbl_1_data_3C = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_48 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_54 = { 0.0f, 2000.0f, 2000.0f };
HuVecF lbl_1_data_60 = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_6C = { 0xE5, 0xE5, 0xE5, 0xFF };

void fn_1_9B4(M765_WORK *work, OMOBJMAN *objman)
{
    s32 i;
    M765_EFFECT *effect = &work->effect;
    HuVecF dir;
    memset(work, 0, sizeof(M765_WORK));
    work->objman = objman;
    work->unkC = 3600;
    work->unk1858 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_7294(&work->camera, work);
    dir = (HuVecF) { -lbl_1_data_54.x, -lbl_1_data_54.y, -lbl_1_data_54.z };
    PSVECNormalize(&dir, &lbl_1_data_60);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_54, &lbl_1_data_60, &lbl_1_data_6C);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    fn_1_5FA0(&work->stage, work);
    fn_1_1978(&work->effect, work);
    work->colNum = 0;
    work->colList[work->colNum++] = work->stage.mdlId6;
    work->colList[work->colNum++] = work->stage.mdlId8;
    work->colList[work->colNum++] = work->stage.mdlId16[0];
    work->colList[work->colNum++] = work->stage.mdlId16[1];
    work->colList[work->colNum++] = work->stage.mdlId42;
    for (i = 0; i < 12; i++) {
        work->colList[work->colNum++] = effect->mdlIdA[i];
    }
    for (i = 0; i < 12; i++) {
        work->colList[work->colNum++] = effect->mdlIdB[i];
    }
    work->colList[work->colNum++] = effect->mdlIdC;
    ColMapKill();
    MgActorColMapInit(work->colList, work->colNum, 0x77);
    for (i = 0; i < 4; i++) {
        fn_1_8810(&work->player[i], i, work);
    }
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
    Hu3DShadowCreate(45.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(200);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_48, &lbl_1_data_3C);
    fn_1_D2E4();
    fn_1_DCD0();
}

void fn_1_D4C(M765_WORK *work)
{
    s32 i;
    fn_1_D33C();
    Hu3DGLightKill(work->lightId);
    for (i = 0; i < 4; i++) {
        fn_1_8AD4(&work->player[i]);
    }
    fn_1_7060(&work->stage);
    fn_1_28E0(&work->effect);
    fn_1_74B8(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M765_WORK));
    fn_1_76C();
}

s32 fn_1_DF4(M765_WORK *work, s32 arg1)
{
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    s32 result = 0;
    HuVecF lightPos;
    HuVecF pos;
    HuVecF target;
    fn_1_74E8(&work->camera);
    fn_1_2AA4(&work->effect);
    fn_1_71D8(&work->stage);
    for (i = 0; i < 4; i++) {
        fn_1_8B14(&work->player[i]);
    }
    if (MgSeqModeGet() == 2 || MgSeqModeGet() == 3 || MgSeqModeGet() == 4 || MgSeqModeGet() == 5 || MgSeqModeGet() == 6
        || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgActorExec();
    }
    if (work->mode == 4) {
        pos = lbl_1_data_30;
        target = lbl_1_data_3C;
        pos.x += camera->unk30.x;
        pos.z += camera->unk30.z;
        target.x += camera->unk30.x;
        target.z += camera->unk30.z;
        Hu3DShadowPosSet(&pos, &lbl_1_data_48, &target);
    }
    if (work->mode == 4) {
        lightPos = lbl_1_data_54;
        lightPos.x = camera->unk30.x + lbl_1_data_54.x;
        lightPos.z = camera->unk30.z + lbl_1_data_54.z;
        Hu3DGLightPosSetV(work->lightId, &lightPos, &lbl_1_data_60);
    }
    if ((work->player[0].unk74 || work->player[0].unk78) && (work->player[1].unk74 || work->player[1].unk78)
        && (work->player[2].unk74 || work->player[2].unk78) && (work->player[3].unk74 || work->player[3].unk78)) {
        if (work->player[0].unk78 || work->player[1].unk78 || work->player[2].unk78 || work->player[3].unk78) {
            if (work->seNo >= 0) {
                fn_1_604(work->seNo);
                work->seNo = -1;
            }
        }
        result = 1;
    }
    work->unk1868++;
    return result;
}

Quaternion fn_1_10A8(Vec *a, Vec *b)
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
HuVecF fn_1_1418(Vec *a, Vec *b)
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

void fn_1_1494(Vec *a, Vec *b)
{
    HuVecF proj;
    float lenProj;
    float lenB;
    proj = fn_1_1418(a, b);
    lenProj = PSVECMag(&proj);
    lenB = PSVECMag(b);
    if (lenProj > lenB) {
        PSVECScale(&proj, &proj, lenB / lenProj);
    }
    PSVECSubtract(b, &proj, &proj);
    PSVECAdd(a, &proj, a);
}

void fn_1_158C(Vec *a, Vec *b, Vec *c, Vec *out)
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

s32 fn_1_1774(Vec *n, float d, Vec *a, Vec *b, u16 *flag)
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

void fn_1_1938(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
