#include "REL/nomath.h"
#include "REL/m789Dll.h"

s16 fn_1_5540(HU3D_MODELID modelId);

void fn_1_4D04(OMOBJ *obj);

void fn_1_4AF0(OMOBJ *obj)
{
    M789_STAGE *work;

    work = lbl_1_bss_264->data;
    work->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA70000), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA70001), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(work->mdl[0]);
    Hu3DModelShadowMapObjReset(work->mdl[0], "set01.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum01.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum02.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum03.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum04.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum05.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum06.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "drum07.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "spotlight.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "set02a.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "set02b.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box01.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box02.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box03.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box04.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box05.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box06.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box07.obj");
    Hu3DModelShadowMapObjReset(work->mdl[0], "box08.obj");
    Hu3DModelShadowMapSet(work->mdl[1]);
    Hu3DModelShadowMapObjReset(work->mdl[1], "kumo.obj");
    Hu3DModelLayerSet(work->mdl[0], 0);
    Hu3DModelLayerSet(work->mdl[1], 0);
    Hu3DModelAttrSet(work->mdl[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->mdl[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->mdl[1], HU3D_ATTR_DISPOFF);
    obj->objFunc = fn_1_4D04;
}

void fn_1_4D04(OMOBJ *obj)
{
    M789_STAGE *work;
    s32 i;
    M789_PLAYER *player2;
    M789_PLAYER *player3;
    u32 frame;
    M789_PLAYER *player1;
    s32 mode;
    float time;
    float time2;

    work = obj->data;
    mode = MgSeqModeGet();
    frame = MgSeqFrameNoGet();
    switch (mode) {
        case 2:
            if (frame == 60) {
                Hu3DModelAttrReset(work->mdl[0], HU3D_MOTATTR_PAUSE);
                M789_SE_ADD(0, 0.0f, 0.0f);
            }
            else if (frame == 139) {
                Hu3DModelAttrSet(work->mdl[0], HU3D_MOTATTR_PAUSE);
            }
            else if (frame == 199) {
                Hu3DModelAttrReset(work->mdl[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(work->mdl[0], 80.0f);
                M789_SE_ADD(7, 0.0f, 0.0f);
                for (i = 0; i < 8; i++) {
                    player1 = lbl_1_bss_234[i]->data;
                    player1->light = fn_1_5540(player1->mdl);
                }
            }
            break;
        case 3:
        case 5:
        case 6:
            switch (lbl_1_bss_4C) {
                case 0:
                    if (Hu3DMotionTimeGet(work->mdl[0]) > 179.0) {
                        Hu3DMotionTimeSet(work->mdl[0], 179.0f);
                        Hu3DModelAttrSet(work->mdl[0], HU3D_MOTATTR_PAUSE);
                    }
                    break;
                case 1:
                    if (Hu3DMotionTimeGet(work->mdl[0]) < 180.0) {
                        M789_SE_ADD(6, 0.0f, 0.0f);
                        Hu3DModelAttrReset(work->mdl[0], HU3D_MOTATTR_PAUSE);
                        for (i = 0; i < 8; i++) {
                            player2 = lbl_1_bss_234[i]->data;
                            fn_1_5708(player2->mdl, player2->light);
                            player2->light = fn_1_5624(player2->mdl);
                        }
                    }
                    else if (Hu3DMotionTimeGet(work->mdl[0]) > 299.0) {
                        Hu3DMotionTimeSet(work->mdl[0], 299.0f);
                        Hu3DModelAttrSet(work->mdl[0], HU3D_MOTATTR_PAUSE);
                    }
                    break;
                case 2:
                    if (Hu3DMotionTimeGet(work->mdl[0]) < 300.0) {
                        M789_SE_ADD(6, 0.0f, 0.0f);
                        Hu3DModelAttrReset(work->mdl[0], HU3D_MOTATTR_PAUSE);
                        for (i = 0; i < 8; i++) {
                            player3 = lbl_1_bss_234[i]->data;
                            fn_1_5708(player3->mdl, player3->light);
                            player3->light = fn_1_5624(player3->mdl);
                        }
                    }
                    else if (Hu3DMotionTimeGet(work->mdl[0]) >= 509.0) {
                        Hu3DMotionTimeSet(work->mdl[0], 420.0f);
                    }
                    break;
            }
            break;
        case 7:
            time = Hu3DMotionTimeGet(work->mdl[1]);
            if (frame == 60) {
                Hu3DModelAttrSet(work->mdl[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdl[1], HU3D_ATTR_DISPOFF);
            }
            else if (frame == 180) {
                Hu3DModelAttrReset(work->mdl[1], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(work->mdl[1], HU3D_MOTATTR_LOOP);
            }
            if (time >= Hu3DMotionMaxTimeGet(work->mdl[1]) - 1.0f) {
                Hu3DMotionTimeSet(work->mdl[1], 60.0f);
            }
            break;
        case 8:
        case 9:
            time2 = Hu3DMotionTimeGet(work->mdl[1]);
            if (time2 >= Hu3DMotionMaxTimeGet(work->mdl[1]) - 1.0f) {
                Hu3DMotionTimeSet(work->mdl[1], 60.0f);
            }
            break;
    }
}

void fn_1_52F4(void)
{
    lbl_1_bss_264 = omAddObjEx(lbl_1_bss_54, 101, 0, 0, -1, fn_1_4AF0);
    lbl_1_bss_264->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M789_STAGE), HU_MEMNUM_OVL);
    {
        HuVecF lightPos = { 0.0f, 1000.0f, 1000.0f };
        HuVecF lightAim = { 0.0f, -1.0f, -1.0f };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;
        Hu3DLighInit();
        lbl_1_bss_260 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        Hu3DGLightPosAimSetV(lbl_1_bss_260, &lightPos, &lightAim);
        Hu3DGLightStaticSet(lbl_1_bss_260, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_bss_260);
        Hu3DGLightColorSet(lbl_1_bss_260, 127, 127, 127, 255);
        shadowPos.x = 0.0f;
        shadowPos.y = 15000.0f;
        shadowPos.z = 0.0f;
        shadowUp.x = 0.0f;
        shadowUp.y = 1.0f;
        shadowUp.z = 0.0f;
        shadowTarget.x = 0.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = 5.0f;
        Hu3DShadowCreate(5.0f, 8000.0f, 18000.0f);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowTPLvlSet(0.4f);
    }
}
