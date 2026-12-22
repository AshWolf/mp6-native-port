#include "REL/m707Dll.h"

void fn_1_18BC(OMOBJ *obj)
{
    M707_STAGE *work;
    s32 i;
    HSF_MATERIAL *mat;
    HSF_MATERIAL *mat2;
    s32 j;
    s32 j2;
    s32 num;
    s32 num2;
    HuVecF pos;
    HuVecF pos2;

    work = lbl_1_bss_1D0[0]->data;
    work[0].mdl0 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 8));
    Hu3DModelShadowMapSet(work[0].mdl0);
    Hu3DModelLayerSet(work[0].mdl0, 0);
    Hu3DModelAttrSet(work[0].mdl0, HU3D_MOTATTR_PAUSE);
    work[0].mdl14 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 6));
    work[0].mdlA = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 7));
    work[0].mdlC = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 4));
    work[0].mdlE = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 11));
    work[0].mdl10 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 3));
    work[0].mdl12 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 5));
    work[0].mdl16 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 0));
    work[0].mdl18 = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 12));
    work[0].mdl1A = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 10));
    Hu3DMotionTimeSet(work[0].mdl12, 248.0f);
    Hu3DModelLayerSet(work[0].mdl12, 0);
    Hu3DModelLayerSet(work[0].mdl1A, 0);
    Hu3DModelLayerSet(work[0].mdl14, 1);
    Hu3DModelLayerSet(work[0].mdlE, 2);
    Hu3DModelLayerSet(work[0].mdl10, 3);
    Hu3DModelLayerSet(work[0].mdlC, 4);
    Hu3DModelLayerSet(work[0].mdlA, 5);
    Hu3DModelLayerSet(work[0].mdl16, 6);
    Hu3DModelLayerSet(work[0].mdl18, 6);
    Hu3DModelAttrSet(work[0].mdlC, HU3D_ATTR_ZWRITE_OFF);
    Hu3DModelAttrSet(work[0].mdlC, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work[0].mdlE, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work[0].mdl10, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work[0].mdl14, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work[0].mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work[0].mdl12, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            work[0].camMdl[i] = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 9));
        }
        else {
            work[0].camMdl[i] = Hu3DModelLink(work[0].camMdl[0]);
        }
        Hu3DModelCameraSet(work[0].camMdl[i], 1 << i);
        Hu3DModelAttrSet(work[0].camMdl[i], HU3D_MOTATTR_PAUSE);
    }
    Hu3DModelPosGet(work[0].mdl16, &pos);
    pos.y = 106.0f;
    Hu3DModelPosSetV(work[0].mdl16, &pos);
    fn_1_2E98(&pos);
    Hu3DModelPosSetV(work[0].mdl18, &pos);
    Hu3DModelCameraSet(work[0].mdl0, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdl14, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdlC, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdlE, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdl10, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdl12, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdl16, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelCameraSet(work[0].mdl18, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    work[1].mdl0 = Hu3DModelLink(work[0].mdl0);
    Hu3DModelAttrSet(work[1].mdl0, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl0, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(work[1].mdl0, 0.0f);
    Hu3DModelShadowMapSet(work[1].mdl0);
    work[1].mdl14 = Hu3DModelLink(work[0].mdl14);
    work[1].mdlA = Hu3DModelLink(work[0].mdlA);
    work[1].mdlC = Hu3DModelLink(work[0].mdlC);
    work[1].mdlE = Hu3DModelLink(work[0].mdlE);
    work[1].mdl10 = Hu3DModelLink(work[0].mdl10);
    work[1].mdl12 = Hu3DModelLink(work[0].mdl12);
    work[1].mdl16 = Hu3DModelLink(work[0].mdl16);
    work[1].mdl1A = Hu3DModelCreateData(DATA_MAKE_NUM(0x56, 10));
    Hu3DModelLayerSet(work[1].mdl14, 0);
    Hu3DModelLayerSet(work[1].mdl12, 0);
    Hu3DModelLayerSet(work[1].mdl1A, 0);
    Hu3DModelLayerSet(work[1].mdl10, 3);
    Hu3DModelLayerSet(work[1].mdlC, 4);
    Hu3DModelLayerSet(work[1].mdlE, 2);
    Hu3DModelLayerSet(work[1].mdlA, 5);
    Hu3DModelLayerSet(work[1].mdl16, 6);
    mat = Hu3DData[work[1].mdl16].hsf->material;
    num = Hu3DData[work[1].mdl16].hsf->materialNum;
    for (j = 0; j < num; j++, mat++) {
        mat->vtxMode = 1;
    }
    Hu3DModelAttrSet(work[1].mdl14, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdlA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdl12, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdlC, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdlE, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdl10, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work[1].mdl16, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl14, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdl12, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdlC, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdlE, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdl10, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work[1].mdl16, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(work[1].mdl14, 240.0f);
    Hu3DMotionTimeSet(work[1].mdlA, 240.0f);
    Hu3DMotionTimeSet(work[1].mdl12, 320.0f);
    Hu3DMotionTimeSet(work[1].mdlC, 14.0f);
    Hu3DMotionTimeSet(work[1].mdlE, 14.0f);
    Hu3DMotionTimeSet(work[1].mdl10, 240.0f);
    Hu3DMotionTimeSet(work[1].mdl16, 82.0f);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            work[1].camMdl[i] = Hu3DModelLink(work[0].camMdl[0]);
        }
        else {
            work[1].camMdl[i] = Hu3DModelLink(work[1].camMdl[0]);
        }
        Hu3DModelCameraSet(work[1].camMdl[i], 1 << i);
        Hu3DMotionTimeSet(work[1].camMdl[i], 42.0f);
        Hu3DModelAttrSet(work[1].camMdl[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work[1].camMdl[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(work[1].camMdl[i], HU3D_MOTATTR_LOOP);
        fn_1_2974(1, i, 0);
        mat2 = Hu3DData[work[1].camMdl[i]].hsf->material;
        num2 = Hu3DData[work[1].camMdl[i]].hsf->materialNum;
        for (j2 = 0; j2 < num2; j2++, mat2++) {
            mat2->vtxMode = 1;
        }
    }
    Hu3DModelPosGet(work[1].mdl16, &pos2);
    pos2.y = 106.0f;
    Hu3DModelPosSetV(work[1].mdl16, &pos2);
    Hu3DModelAttrSet(work[1].mdl0, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdl14, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdlA, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdlC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdlE, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdl10, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdl12, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdl16, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work[1].mdl1A, HU3D_ATTR_DISPOFF);
    work[0].mode = 0;
    work[1].mode = 3;
    M707_SE_ADD(0, 0.0f, 0.0f);
    obj->objFunc = fn_1_21A8;
}

void fn_1_21A8(OMOBJ *obj)
{
    M707_STAGE *work;
    s32 i;
    M707_STAGE *stage;

    work = obj->data;
    fn_1_25B8();
    fn_1_29AC();
    for (i = 0; i < 4; i++) {
        stage = work;
        if (Hu3DMotionTimeGet(stage->mdl14) >= 240.0f) {
            Hu3DMotionTimeSet(stage->mdl14, 0.0f);
        }
        if (Hu3DMotionTimeGet(stage->mdlA) >= 240.0f) {
            Hu3DMotionTimeSet(stage->mdlA, 0.0f);
        }
        if (Hu3DMotionTimeGet(stage->mdl12) >= 320.0f) {
            Hu3DMotionTimeSet(stage->mdl12, 0.0f);
        }
        if (Hu3DMotionTimeGet(stage->mdlC) >= 14.0f) {
            Hu3DMotionTimeSet(stage->mdlC, 0.0f);
        }
        if (Hu3DMotionTimeGet(stage->mdlE) >= 14.0f) {
            Hu3DMotionTimeSet(stage->mdlE, 0.0f);
        }
        if (Hu3DMotionTimeGet(stage->mdl10) >= 240.0f) {
            Hu3DMotionTimeSet(stage->mdl10, 0.0f);
        }
    }
}

void fn_1_2344(void)
{
    lbl_1_bss_1D0[0] = omAddObjEx(lbl_1_bss_170, 102, 0, 0, -1, fn_1_18BC);
    lbl_1_bss_1D0[0]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_STAGE) * 2, HU_MEMNUM_OVL);
    {
    HuVecF lightPos = { 0.0f, 1000.0f, 1000.0f };
    HuVecF lightAim = { 0.0f, -1.0f, -1.0f };
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    Hu3DLighInit();
    lbl_1_bss_1CC = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_1CC, &lightPos, &lightAim);
    Hu3DGLightStaticSet(lbl_1_bss_1CC, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_1CC);
    Hu3DGLightColorSet(lbl_1_bss_1CC, 192, 192, 192, 255);
    shadowPos.x = 0.0f;
    shadowPos.y = 10000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = 5.0f;
    Hu3DShadowMultiCreate(8.0f, 5000.0f, 13000.0f, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    }
}

static inline void fn_1_StageModeSet(s32 no, s32 mode)
{
    M707_STAGE *work = lbl_1_bss_1D0[0]->data;
    work[no].mode = mode;
}

static inline void fn_1_StageCamStateSet(s32 no, s32 cam, s32 state)
{
    M707_STAGE *work = lbl_1_bss_1D0[0]->data;
    work[no].camState[cam] = state;
}

void fn_1_2588(s32 no, s32 mode)
{
    fn_1_StageModeSet(no, mode);
}

void fn_1_25B8(void)
{
    M707_STAGE *work;
    s32 i;
    HU3D_MODELID mdlB;
    HU3D_MODELID mdlA;
    float max;
    HuVecF pos;

    work = lbl_1_bss_1D0[0]->data;
    fn_1_2E98(&pos);
    Hu3DModelPosSetV(work->mdl18, &pos);
    for (i = 0; i < 2; i++) {
        mdlA = work[i].mdl16;
        mdlB = work[i].mdl18;
        switch (work[i].mode) {
            case 0:
                Hu3DMotionTimeSet(mdlA, 0.0f);
                Hu3DModelAttrSet(mdlA, HU3D_MOTATTR_PAUSE);
                if (i == 0) {
                    Hu3DMotionTimeSet(mdlB, 0.0f);
                    Hu3DModelAttrSet(mdlB, HU3D_MOTATTR_PAUSE);
                }
                break;
            case 1:
                Hu3DModelAttrReset(mdlA, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(mdlA, HU3D_MOTATTR_LOOP);
                if (i == 0) {
                    Hu3DModelAttrReset(mdlB, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(mdlB, HU3D_MOTATTR_LOOP);
                }
                if (Hu3DMotionTimeGet(mdlA) >= 30.0f) {
                    work[i].mode = 2;
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(mdlA) >= 44.0f) {
                    Hu3DMotionTimeSet(mdlA, 30.0f);
                }
                if (i == 0) {
                    if (Hu3DMotionTimeGet(mdlB) >= 152.0f) {
                        Hu3DMotionTimeSet(mdlB, 30.0f);
                    }
                }
                break;
            case 3:
                if (Hu3DMotionTimeGet(mdlA) >= 82.0f) {
                    Hu3DMotionTimeSet(mdlA, 84.0f);
                    Hu3DModelAttrSet(mdlA, HU3D_MOTATTR_PAUSE);
                }
                if (i == 0) {
                    if (Hu3DMotionTimeGet(mdlB) >= 188.0f) {
                        Hu3DMotionTimeSet(mdlB, Hu3DMotionMaxTimeGet(mdlB));
                        Hu3DModelAttrSet(mdlB, HU3D_MOTATTR_PAUSE);
                    }
                    else if (Hu3DMotionTimeGet(mdlB) < 152.0f) {
                        Hu3DMotionTimeSet(mdlB, 152.0f);
                        Hu3DModelAttrReset(mdlB, HU3D_MOTATTR_LOOP);
                    }
                }
                break;
            case 4:
                max = Hu3DMotionMaxTimeGet(mdlA);
                if (Hu3DMotionTimeGet(mdlA) >= max) {
                    Hu3DMotionTimeSet(mdlA, Hu3DMotionMaxTimeGet(mdlA));
                    Hu3DModelAttrSet(mdlA, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(mdlA, HU3D_MOTATTR_LOOP);
                }
                else {
                    Hu3DModelAttrReset(mdlA, HU3D_MOTATTR_PAUSE);
                }
                if (i == 0) {
                    max = Hu3DMotionMaxTimeGet(mdlB);
                    if (Hu3DMotionTimeGet(mdlB) >= max) {
                        Hu3DMotionTimeSet(mdlB, Hu3DMotionMaxTimeGet(mdlB));
                        Hu3DModelAttrSet(mdlB, HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(mdlB, HU3D_MOTATTR_LOOP);
                    }
                    else {
                        Hu3DModelAttrReset(mdlB, HU3D_MOTATTR_PAUSE);
                    }
                }
                break;
        }
    }
}

void fn_1_2974(s32 no, s32 cam, s32 state)
{
    fn_1_StageCamStateSet(no, cam, state);
}

void fn_1_29AC(void)
{
    s32 i;
    M707_STAGE *work;
    s32 j;
    HU3D_MODELID mdl;
    float max;

    work = lbl_1_bss_1D0[0]->data;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            mdl = work[i].camMdl[j];
            switch (work[i].camState[j]) {
                case 0:
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
                    break;
                case 1:
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
                    work[i].camState[j] = 2;
                    break;
                case 2:
                    if (Hu3DMotionTimeGet(mdl) >= 42.0f) {
                        work[i].camState[j] = 0;
                    }
                    break;
                case 3:
                    max = Hu3DMotionMaxTimeGet(mdl);
                    if (Hu3DMotionTimeGet(mdl) >= max) {
                        Hu3DMotionTimeSet(mdl, Hu3DMotionMaxTimeGet(mdl));
                        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
                    }
                    else {
                        if (Hu3DMotionTimeGet(mdl) < 42.0f) {
                            Hu3DMotionTimeSet(mdl, 42.0f);
                        }
                        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    }
                    break;
            }
        }
    }
}

void fn_1_2BB4(u32 *flags)
{
    M707_STAGE *work;
    s32 i;
    u16 mask = 0;
    u16 inv = 0;

    work = lbl_1_bss_1D0[0]->data;
    for (i = 0; i < 8; i++) {
        if (flags[i]) {
            mask |= 1 << GwPlayerConf[i].grpNo;
        }
    }
    inv = ~mask & 0xF;
    fn_1_StageModeSet(1, 4);
    for (i = 0; i < 4; i++) {
        if (inv & (1 << i)) {
            Hu3DModelAttrSet(work[0].camMdl[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work[1].camMdl[i], HU3D_ATTR_DISPOFF);
            fn_1_StageCamStateSet(1, i, 3);
        }
    }
    Hu3DModelAttrReset(work[1].mdl0, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl14, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdlA, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdlC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdlE, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl10, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl12, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl16, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl1A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work[1].mdl0, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl14, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdlA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdlC, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdlE, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl10, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl12, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl16, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(work[1].mdl1A, HU3D_MOTATTR_PAUSE);
    Hu3DModelCameraSet(work[0].mdl0, mask);
    Hu3DModelCameraSet(work[0].mdl14, mask);
    Hu3DModelCameraSet(work[0].mdlA, mask);
    Hu3DModelCameraSet(work[0].mdlC, mask);
    Hu3DModelCameraSet(work[0].mdlE, mask);
    Hu3DModelCameraSet(work[0].mdl10, mask);
    Hu3DModelCameraSet(work[0].mdl12, mask);
    Hu3DModelCameraSet(work[0].mdl16, mask);
    Hu3DModelCameraSet(work[1].mdl0, inv);
    Hu3DModelCameraSet(work[1].mdl14, inv);
    Hu3DModelCameraSet(work[1].mdlA, inv);
    Hu3DModelCameraSet(work[1].mdlC, inv);
    Hu3DModelCameraSet(work[1].mdlE, inv);
    Hu3DModelCameraSet(work[1].mdl10, inv);
    Hu3DModelCameraSet(work[1].mdl12, inv);
    Hu3DModelCameraSet(work[1].mdl16, inv);
}

void fn_1_2E98(HuVecF *pos)
{
    M707_STAGE *work = lbl_1_bss_1D0[0]->data;
    Hu3DModelObjPosGet(work->mdl16, "mg707-mark", &lbl_1_bss_1C0);
    *pos = lbl_1_bss_1C0;
}

s32 fn_1_2F10(void)
{
    M707_STAGE *work = lbl_1_bss_1D0[0]->data;
    return work->mode;
}

s16 fn_1_2F38(HU3D_MODELID mdl);

s16 fn_1_2F38(HU3D_MODELID mdl)
{
    HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
    HuVecF aim = { 0.0f, -1.0f, -1.0f };
    GXColor color = { 192, 192, 192, 255 };
    s32 light;

    light = Hu3DLLightCreateV(mdl, &pos, &aim, &color);
    Hu3DLLightPosAimSetV(mdl, light, &pos, &aim);
    Hu3DLLightInfinitytSet(mdl, light);
    Hu3DLLightStaticSet(mdl, light, TRUE);
    return light;
}

void fn_1_301C(OMOBJ *obj)
{
    obj->objFunc = NULL;
}
