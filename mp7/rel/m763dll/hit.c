#include "REL/nomath.h"
#include "REL/m763dll.h"

HuVecF lbl_1_data_30 = { -1500.0f, 10000.0f, 200.0f };
HuVecF lbl_1_data_3C = { -1500.0f, 100.0f, 0.0f };
HuVecF lbl_1_data_48 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_54 = { 1000.0f, 2000.0f, 1000.0f };
HuVecF lbl_1_data_60 = { -1.0f, -1.0f, -1.0f };
GXColor lbl_1_data_6C = { 0xE5, 0xE5, 0xE5, 0xFF };

void fn_1_9C4(M763_WORK *work, OMOBJMAN *objman)
{
    s32 i;
    HUSPRID sprId;
    HuVecF dir;
    memset(work, 0, sizeof(M763_WORK));
    work->objman = objman;
    work->unkC = 3600;
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_97A8(&work->camera, work);
    fn_1_1BF8(&work->effect, work);
    fn_1_AC40(&work->stage, work);
    work->colNum = 0;
    for (i = 0; i < 16; i++) {
        work->colList[work->colNum++] = work->effect.mdlIdA[i];
    }
    for (i = 0; i < 6; i++) {
        work->colList[work->colNum++] = work->effect.objA[i].mdlId16;
    }
    for (i = 0; i < 5; i++) {
        work->colList[work->colNum++] = work->effect.objB[i].mdlIdE;
    }
    ColMapKill();
    MgActorColMapInit(work->colList, work->colNum, 0x21);
    for (i = 0; i < 4; i++) {
        fn_1_2B74(&work->player[i], i, work);
    }
    Hu3DShadowCreate(5.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(200);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_48, &lbl_1_data_3C);
    dir = (HuVecF) { -lbl_1_data_54.x, -lbl_1_data_54.y, -lbl_1_data_54.z };
    PSVECNormalize(&dir, &lbl_1_data_60);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_54, &lbl_1_data_60, &lbl_1_data_6C);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DAmbColorSet(0.4f, 0.4f, 0.4f);
    work->sprAnim = HuSprAnimDataRead(MP7_DATANUM(0x8D0035));
    work->sprGrpId = HuSprGrpCreate(1);
    sprId = HuSprCreate(work->sprAnim, 50, 0);
    HuSprGrpMemberSet(work->sprGrpId, 0, sprId);
    HuSprPosSet(work->sprGrpId, 0, 288.0f, 240.0f);
    HuSprAttrReset(work->sprGrpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(work->sprGrpId, 0, HUSPR_ATTR_ADDCOL);
    HuSprScaleSet(work->sprGrpId, 0, 2.25f, 1.875f);
    HuSprTPLvlSet(work->sprGrpId, 0, 0.0f);
    HuSprGrpDrawNoSet(work->sprGrpId, 0);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_121D8();
    fn_1_11548();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
}

void fn_1_DA8(M763_WORK *work)
{
    s32 i;
    fn_1_11598();
    HuSprGrpKill(work->sprGrpId);
    Hu3DGLightKill(work->lightId);
    fn_1_B458(&work->stage);
    for (i = 0; i < 4; i++) {
        fn_1_2F14(&work->player[i]);
    }
    fn_1_2250(&work->effect);
    fn_1_99CC(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M763_WORK));
    fn_1_77C();
}

s32 fn_1_E58(M763_WORK *work, s32 arg1)
{
    M763_EFFECT *effect = &work->effect;
    M763_EFFSUB *sub = &effect->sub;
    s32 result = 0;
    s32 i;
    float t;
    HuVecF lightPos;
    HuVecF pos;
    HuVecF target;
    fn_1_99FC(&work->camera);
    fn_1_2314(&work->effect);
    fn_1_B53C(&work->stage);
    for (i = 0; i < 4; i++) {
        fn_1_2F5C(&work->player[i]);
    }
    if (MgSeqModeGet() == 2 || MgSeqModeGet() == 3 || MgSeqModeGet() == 4 || MgSeqModeGet() == 5 || MgSeqModeGet() == 6
        || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgActorExec();
    }
    if (work->mode == 4) {
        pos = (HuVecF) { 0.0f, 20000.0f, 100.0f };
        target = (HuVecF) { 0.0f, 100.0f, 0.0f };
        pos.x += work->effect.unk10;
        target.x += work->effect.unk10;
        Hu3DShadowPosSet(&pos, &lbl_1_data_48, &target);
    }
    lightPos = lbl_1_data_54;
    lightPos.x = work->effect.unk10 + lbl_1_data_54.x;
    Hu3DGLightPosSetV(work->lightId, &lightPos, &lbl_1_data_60);
    t = 1.0f - 0.5f * sub->unk410;
    Hu3DGLightColorSet(work->lightId, lbl_1_data_6C.r * t, lbl_1_data_6C.g * t, lbl_1_data_6C.b * t, 0xFF);
    Hu3DAmbColorSet(0.4f, 0.4f * t, 0.4f * t);
    fn_1_1270(work);
    if ((work->player[0].unk64 || work->player[0].unk68) && (work->player[1].unk64 || work->player[1].unk68)
        && (work->player[2].unk64 || work->player[2].unk68) && (work->player[3].unk64 || work->player[3].unk68)) {
        result = 1;
    }
    work->unkAC8++;
    return result;
}

#pragma auto_inline on
void fn_1_11CC(M763_WORK *work, s16 mdlId, float range)
{
    M763_EFFECT *effect = &work->effect;
    HuVecF pos;
    Hu3DModelPosGet(mdlId, &pos);
    if (pos.x >= effect->unk10 - range && pos.x < effect->unk10 + range) {
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
}
#pragma auto_inline reset

void fn_1_1270(M763_WORK *work)
{
    M763_EFFECT *effect = &work->effect;
    M763_STAGE *stage = &work->stage;
    s32 i;
    for (i = 0; i < 16; i++) {
        fn_1_11CC(work, effect->mdlId1C[i], 4500.0f);
    }
    for (i = 0; i < 6; i++) {
        fn_1_11CC(work, effect->objA[i].mdlIdE, 1500.0f);
    }
    for (i = 0; i < 16; i++) {
        fn_1_11CC(work, stage->mdlId6[i], 1500.0f);
    }
    for (i = 0; i < 8; i++) {
        fn_1_11CC(work, stage->mdlId26[i], 4000.0f);
    }
    fn_1_11CC(work, stage->mdlId4C, 1500.0f);
    fn_1_11CC(work, stage->mdlId4E, 1500.0f);
}

void fn_1_15D4(M763_WORK *work, s32 flag)
{
    M763_EFFECT *effect = &work->effect;
    M763_STAGE *stage = &work->stage;
    s32 i;
    if (flag) {
        Hu3DModelAttrSet(stage->mdlId46[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(stage->mdlId46[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(stage->mdlId46[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(stage->mdlId36, HU3D_ATTR_DISPOFF);
        for (i = 0; i < 16; i++) {
            Hu3DModelAttrReset(effect->mdlId1C[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrReset(effect->objA[i].mdlIdE, HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 16; i++) {
            Hu3DModelAttrReset(stage->mdlId6[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 8; i++) {
            Hu3DModelAttrReset(stage->mdlId26[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrReset(stage->mdlId4C, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId4E, HU3D_ATTR_DISPOFF);
    }
    else {
        for (i = 0; i < 16; i++) {
            Hu3DModelAttrSet(effect->mdlId1C[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrSet(effect->objA[i].mdlIdE, HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 16; i++) {
            Hu3DModelAttrSet(stage->mdlId6[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 8; i++) {
            Hu3DModelAttrSet(stage->mdlId26[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrSet(effect->objB[i].mdlIdC, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrSet(stage->mdlId4C, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(stage->mdlId4E, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId46[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId46[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId46[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId36, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(effect->mdlId1C[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(effect->mdlId1C[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(effect->mdlId1C[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId6[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId6[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId6[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId26[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(stage->mdlId26[1], HU3D_ATTR_DISPOFF);
    }
}

Quaternion fn_1_1888(Vec *a, Vec *b)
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
