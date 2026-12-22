#include "math.h"
#include "REL/m791dll.h"

void fn_1_734(OMOBJ *obj);
void fn_1_A5C(M791_PLAYER *work);
void fn_1_14F4(M791_PLAYER *work);
void fn_1_1858(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_18B0(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_1908(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_1960(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_19A0(OMOBJ *obj);
void fn_1_1A34(M791_PLAYER *work);
void fn_1_2188(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_2254(M791_PLAYER *work);
#define M791_COM_BUTTON_STK(work, button) \
    if (button->flags & 0x1) { \
        work->stk.x = -1.0f; \
        work->stk.z = 0.0f; \
    } \
    if (button->flags & 0x200) { \
        work->stk.x = 1.0f; \
        work->stk.z = 0.0f; \
    } \
    if (button->flags & 0x40000) { \
        work->stk.x = 0.0f; \
        work->stk.z = -1.0f; \
    } \
    if (button->flags & 0x804020) { \
        work->stk.x = 0.0f; \
        work->stk.z = 1.0f; \
    }

#define M791_COM_RAND_STK(work) \
    switch ((s32)frandmod(5)) { \
        case 0: \
            work->stk.x = -1.0f; \
            work->stk.z = 0.0f; \
            break; \
        case 1: \
            work->stk.x = 1.0f; \
            work->stk.z = 0.0f; \
            break; \
        case 2: \
            work->stk.x = 0.0f; \
            work->stk.z = -1.0f; \
            break; \
        case 3: \
            work->stk.x = 0.0f; \
            work->stk.z = 1.0f; \
            break; \
    }


void fn_1_2338(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_2848(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_2E64(M791_PLAYER *work, M791_BUTTON *button);
void fn_1_3480(M791_PLAYER *work, M791_BUTTON *button);

s32 lbl_1_data_68[12][7] = {
    { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B0001F), MP7_DATANUM(0x00B00005), MP7_DATANUM(0x00B0000C), MP7_DATANUM(0x00AA0054), MP7_DATANUM(0x00AA006B), MP7_DATANUM(0x00B00015) },
    { MP7_DATANUM(0x004F0000), MP7_DATANUM(0x004F001F), MP7_DATANUM(0x004F0005), MP7_DATANUM(0x004F000C), MP7_DATANUM(0x00490054), MP7_DATANUM(0x0049006B), MP7_DATANUM(0x004F0015) },
    { MP7_DATANUM(0x00E10000), MP7_DATANUM(0x00E1001F), MP7_DATANUM(0x00E10005), MP7_DATANUM(0x00E1000C), MP7_DATANUM(0x00DB0054), MP7_DATANUM(0x00DB006B), MP7_DATANUM(0x00E10015) },
    { MP7_DATANUM(0x010D0000), MP7_DATANUM(0x010D0006), MP7_DATANUM(0x010D0005), MP7_DATANUM(0x010D000C), MP7_DATANUM(0x01070054), MP7_DATANUM(0x0107006B), MP7_DATANUM(0x010D0015) },
    { MP7_DATANUM(0x01050000), MP7_DATANUM(0x0105001F), MP7_DATANUM(0x01050005), MP7_DATANUM(0x0105000C), MP7_DATANUM(0x00FF0054), MP7_DATANUM(0x00FF006B), MP7_DATANUM(0x01050015) },
    { MP7_DATANUM(0x00240000), MP7_DATANUM(0x0024001F), MP7_DATANUM(0x00240005), MP7_DATANUM(0x0024000C), MP7_DATANUM(0x001E0054), MP7_DATANUM(0x001E006B), MP7_DATANUM(0x00240015) },
    { MP7_DATANUM(0x00FE0000), MP7_DATANUM(0x00FE001F), MP7_DATANUM(0x00FE0005), MP7_DATANUM(0x00FE000C), MP7_DATANUM(0x00F80054), MP7_DATANUM(0x00F8006B), MP7_DATANUM(0x00FE0015) },
    { MP7_DATANUM(0x00480000), MP7_DATANUM(0x0048001F), MP7_DATANUM(0x00480005), MP7_DATANUM(0x0048000C), MP7_DATANUM(0x00420054), MP7_DATANUM(0x0042006B), MP7_DATANUM(0x00480015) },
    { MP7_DATANUM(0x00EE0000), MP7_DATANUM(0x00EE001F), MP7_DATANUM(0x00EE0005), MP7_DATANUM(0x00EE000C), MP7_DATANUM(0x00E80054), MP7_DATANUM(0x00E8006B), MP7_DATANUM(0x00EE0015) },
    { MP7_DATANUM(0x00410000), MP7_DATANUM(0x0041001F), MP7_DATANUM(0x00410005), MP7_DATANUM(0x0041000C), MP7_DATANUM(0x003B0054), MP7_DATANUM(0x003B006B), MP7_DATANUM(0x00410015) },
    { MP7_DATANUM(0x001D0000), MP7_DATANUM(0x001D001F), MP7_DATANUM(0x001D0005), MP7_DATANUM(0x001D000C), MP7_DATANUM(0x00170054), MP7_DATANUM(0x0017006B), MP7_DATANUM(0x001D0015) },
    { MP7_DATANUM(0x003A0000), MP7_DATANUM(0x003A001F), MP7_DATANUM(0x003A0005), MP7_DATANUM(0x003A000C), MP7_DATANUM(0x00340054), MP7_DATANUM(0x0034006B), MP7_DATANUM(0x003A0015) },
};

void (*lbl_1_data_1B8[4])(M791_PLAYER *work, M791_BUTTON *button) = { fn_1_2338, fn_1_2848, fn_1_2E64, fn_1_3480 };

void fn_1_2CC(s32 no)
{
    M791_PLAYER *work;
    s32 i = 0;
    OMOBJ *obj;

    OSReport("PLAYERINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x101, 0, 0, 1, fn_1_734);
    lbl_1_bss_8[no] = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M791_PLAYER), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M791_PLAYER));
    work->no = no;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->padNo = GwPlayerConf[work->no].padNo;
    work->grpNo = GwPlayerConf[work->no].grpNo;
    work->type = GwPlayerConf[work->no].type;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->mdlId = CharModelCreate(work->charNo, 4);
    work->mdl2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 7), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdl3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    work->flags = 0;
    work->flags |= 0x10;
    work->func = fn_1_A5C;
    for (i = 0; i < 7; i++) {
        work->motId[i] = CharMotionCreate(work->charNo, lbl_1_data_68[work->charNo][i]);
    }
    CharMotionSet(work->charNo, work->motId[0]);
    Hu3DModelAttrSet(work->mdlId, 0x40000001);
    CharMotionVoiceOnSet(work->charNo, lbl_1_data_68[work->charNo][2], FALSE);
    CharMotionUpdateSet(work->charNo, lbl_1_data_68[work->charNo][2], FALSE);
    work->lightId = Hu3DLLightCreate(work->mdlId, 2000.0f, 1000.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(work->mdlId, work->lightId);
    Hu3DLLightStaticSet(work->mdlId, work->lightId, TRUE);
    Hu3DModelAmbSet(work->mdlId, 0.1f, 0.1f, 0.1f);
    Hu3DModelAmbSet(work->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(work->mdl2, 1);
    Hu3DModelScaleSet(work->mdl2, 2.5f, 2.5f, 2.5f);
    Hu3DModelAttrSet(work->mdl2, 0x40000001);
    Hu3DModelAttrSet(work->mdl2, 1);
    Hu3DModelAttrSet(work->mdl2, 0x4000);
    Hu3DModelCameraSet(work->mdl2, 1);
    Hu3DModelLayerSet(work->mdl3, 4);
    Hu3DModelScaleSet(work->mdl3, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrSet(work->mdl3, 0x40000002);
    Hu3DModelAttrSet(work->mdl3, 1);
    Hu3DModelAttrSet(work->mdl3, 0x4000);
    Hu3DModelCameraSet(work->mdl3, 1);
    Hu3DModelLayerSet(work->mdlId, 2);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelAttrSet(work->mdlId, 0x4000);
    Hu3DModelCameraSet(work->mdlId, 1);
    CharEffectLayerSet(4);
}

void fn_1_734(OMOBJ *obj)
{
    M791_PLAYER *work;
    M791_PLAYER *other;
    s32 i = 0;

    work = obj->data;
    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_8[i]->data;
        if (work != other && work->grpNo == other->grpNo) {
            work->partner = other->no;
            other->partner = work->no;
            if (work->no < other->no) {
                work->side = 0;
                other->side = 1;
            } else {
                work->side = 1;
                other->side = 0;
            }
        }
    }
    other = lbl_1_bss_8[work->partner]->data;
    if (work->no < other->no) {
        work->pos.x = (work->grpNo % 2) ? 185.0f : -510.0f;
        other->pos.x = (other->grpNo % 2) ? 510.0f : -185.0f;
        work->pos.y = (work->grpNo / 2) ? 50.0f : 480.0f;
        other->pos.y = (other->grpNo / 2) ? 50.0f : 480.0f;
        work->pos.z = other->pos.z = 0.0f;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdl2, work->pos.x, 100.0f + work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdl3, work->pos.x, 100.0f + work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelPosSet(other->mdlId, other->pos.x, other->pos.y, other->pos.z);
    Hu3DModelPosSet(other->mdl2, other->pos.x, 100.0f + other->pos.y, other->pos.z);
    Hu3DModelPosSet(other->mdl3, other->pos.x, 100.0f + other->pos.y, other->pos.z);
    Hu3DModelRotSet(other->mdlId, other->rot.x, other->rot.y, other->rot.z);
    obj->objFunc = fn_1_19A0;
}

void fn_1_A5C(M791_PLAYER *work)
{
    M791_BUTTON *button;
    float angle;
    float lenX;
    float lenZ;
    HuVecF vec;
    HuVecF dir;

    if (MgSeqModeGet() == 5) {
        if (work->type) {
            button = lbl_1_bss_28[work->no]->data;
            lbl_1_data_1B8[work->comDif](work, button);
        } else if (work->side == 0) {
            work->stk.x = HuPadStkXf[work->padNo];
            work->stk.y = 0.0f;
            work->stk.z = -HuPadStkYf[work->padNo];
        } else {
            work->stk.x = HuPadSubStkX[work->padNo];
            work->stk.y = 0.0f;
            work->stk.z = -HuPadSubStkY[work->padNo];
        }
        lenX = sqrt(work->stk.x * work->stk.x);
        lenZ = sqrt(work->stk.z * work->stk.z);
        if (lenX > 0.0f || lenZ > 0.0f) {
            vec.x = work->stk.x;
            vec.y = 0.0f;
            vec.z = work->stk.z;
            PSVECNormalize(&vec, &dir);
            if (dir.z > 1.0f) {
                dir.z = 1.0f;
            }
            if (dir.z < -1.0f) {
                dir.z = -1.0f;
            }
            angle = acosf(dir.z);
            if (dir.x < 0.0f) {
                angle = -angle;
            }
            work->angle = 57.29578f * angle;
        }
        if ((work->flags & 0x10) || (work->flags & 0x100)) {
            work->stk.x = 0.0f;
            work->stk.y = 0.0f;
            work->stk.z = 0.0f;
            work->angle = 0.0f;
        }
        if (work->flags & 0x8) {
            work->stk.x = 0.0f;
            work->stk.y = 0.0f;
            work->stk.z = 1.0f;
            work->angle = 0.0f;
        }
        if (work->stk.x <= 0.6f && work->stk.x >= -0.6f && work->stk.z <= 0.6f && work->stk.z >= -0.6f) {
            if (work->motId[0] != Hu3DMotionShiftIDGet(work->mdlId) && work->motId[0] != Hu3DMotionIDGet(work->mdlId)) {
                work->rot.y = 0.0f;
                CharMotionShiftSet(work->charNo, work->motId[0], 0.0f, 4.0f, 0x40000001);
                Hu3DMotionShiftSpeedSet(work->mdlId, 1.0f);
            }
            return;
        }
        if (work->angle >= -45.0f && work->angle <= 45.0f) {
            if (work->motId[4] != Hu3DMotionShiftIDGet(work->mdlId) && work->motId[4] != Hu3DMotionIDGet(work->mdlId)) {
                work->rot.y = 0.0f;
                CharMotionShiftSet(work->charNo, work->motId[4], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSpeedSet(work->mdlId, 2.0f);
                work->func = fn_1_14F4;
                work->flags |= 0x100;
                work->subMode = 1;
            }
        } else if (work->angle <= -135.0f || work->angle >= 135.0f) {
            if (work->motId[3] != Hu3DMotionShiftIDGet(work->mdlId) && work->motId[3] != Hu3DMotionIDGet(work->mdlId)) {
                work->rot.y = 0.0f;
                CharMotionShiftSet(work->charNo, work->motId[3], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSpeedSet(work->mdlId, 1.0f);
                work->func = fn_1_14F4;
                work->flags |= 0x100;
                work->subMode = 2;
            }
        } else if (work->angle > 46.0f && work->angle < 135.0f) {
            if (work->motId[2] != Hu3DMotionShiftIDGet(work->mdlId) && work->motId[2] != Hu3DMotionIDGet(work->mdlId)) {
                work->rot.y = 90.0f;
                CharMotionShiftSet(work->charNo, work->motId[2], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSpeedSet(work->mdlId, 2.0f);
                work->func = fn_1_14F4;
                work->flags |= 0x100;
                work->subMode = 3;
            }
        } else if (work->angle < -46.0f && work->angle > -135.0f) {
            if (work->motId[2] != Hu3DMotionShiftIDGet(work->mdlId) && work->motId[2] != Hu3DMotionIDGet(work->mdlId)) {
                work->rot.y = -90.0f;
                CharMotionShiftSet(work->charNo, work->motId[2], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSpeedSet(work->mdlId, 2.0f);
                work->func = fn_1_14F4;
                work->flags |= 0x100;
                work->subMode = 4;
            }
        }
    }
}

void fn_1_14F4(M791_PLAYER *work)
{
    s32 seNo;
    M791_BUTTON *button;

    button = lbl_1_bss_28[work->no]->data;
    work->time += 1.0f;
    if (6.0f == work->time) {
        work->flags |= 0x10;
        if (work->subMode == 4) {
            work->flags |= 0x1;
            fn_1_1858(work, button);
            Hu3DModelAttrReset(work->mdl3, 0x40000002);
            Hu3DModelAttrReset(work->mdl3, 1);
            seNo = HuAudFXPlay(0x7E9);
            fn_1_96DC(seNo, &work->pos, 1);
            Hu3DModelPosSet(work->mdl3, work->pos.x - 100.0f, 50.0f + work->pos.y, work->pos.z);
        }
        if (work->subMode == 3) {
            work->flags |= 0x2;
            fn_1_18B0(work, button);
            Hu3DModelAttrReset(work->mdl3, 0x40000002);
            Hu3DModelAttrReset(work->mdl3, 1);
            seNo = HuAudFXPlay(0x7E9);
            fn_1_96DC(seNo, &work->pos, 1);
            Hu3DModelPosSet(work->mdl3, 100.0f + work->pos.x, 50.0f + work->pos.y, work->pos.z);
        }
        if (work->subMode == 2) {
            work->flags |= 0x4;
            fn_1_1908(work, button);
            Hu3DModelAttrReset(work->mdl3, 0x40000002);
            Hu3DModelAttrReset(work->mdl3, 1);
            seNo = HuAudFXPlay(0x7E9);
            fn_1_96DC(seNo, &work->pos, 1);
            Hu3DModelPosSet(work->mdl3, work->pos.x, 210.0f + work->pos.y, work->pos.z);
        }
        if (work->subMode == 1) {
            work->flags |= 0x8;
            fn_1_1960(work, button);
        }
    }
    if (work->time >= 15.0f) {
        work->rot.y = 0.0f;
        work->time = 0.0f;
        work->func = fn_1_A5C;
        Hu3DModelAttrSet(work->mdl3, 0x40000002);
        Hu3DModelAttrSet(work->mdl3, 1);
        Hu3DMotionTimeSet(work->mdl3, 0.0f);
        Hu3DMotionSpeedSet(work->mdl3, 1.0f);
        if (!(work->flags & 0x8)) {
            CharMotionShiftSet(work->charNo, work->motId[0], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionShiftSpeedSet(work->mdlId, 1.0f);
            work->flags &= ~0xF;
        }
    }
}

void fn_1_1858(M791_PLAYER *work, M791_BUTTON *button)
{
    if (button->flags & 0x1) {
        button->flags |= 0x2;
    }
    if (button->flags & 0x100) {
        button->flags |= 0x10;
    }
    if (button->flags & 0x20) {
        button->flags |= 0x40;
    }
}

void fn_1_18B0(M791_PLAYER *work, M791_BUTTON *button)
{
    if (button->flags & 0x200) {
        button->flags |= 0x400;
    }
    if (button->flags & 0x20000) {
        button->flags |= 0x2000;
    }
    if (button->flags & 0x4000) {
        button->flags |= 0x8000;
    }
}

void fn_1_1908(M791_PLAYER *work, M791_BUTTON *button)
{
    if (button->flags & 0x40000) {
        button->flags |= 0x80000;
    }
    if (button->flags & 0x4000000) {
        button->flags |= 0x400000;
    }
    if (button->flags & 0x800000) {
        button->flags |= 0x1000000;
    }
}

void fn_1_1960(M791_PLAYER *work, M791_BUTTON *button)
{
    if (!(button->flags & 0x20) || !(button->flags & 0x4000) || !(button->flags & 0x800000)) {
        button->flags |= 0x8000000;
    }
}

void fn_1_19A0(OMOBJ *obj)
{
    M791_PLAYER *work;
    M791_PLAYER_FUNC func;

    work = obj->data;
    if (work && work->func) {
        fn_1_1A34(work);
        func = work->func;
        func(work);
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_1A34(M791_PLAYER *work)
{
    float angle;
    float lenX;
    float lenZ;
    HuVecF vec;
    HuVecF dir;
    HuVecF stk;

    if (work->flags & 0x100) {
        if (work->type) {
            work->flags &= ~0x100;
        } else if (work->side == 0) {
            stk.x = HuPadStkXf[work->padNo];
            stk.y = 0.0f;
            stk.z = -HuPadStkYf[work->padNo];
        } else {
            stk.x = HuPadSubStkX[work->padNo];
            stk.y = 0.0f;
            stk.z = -HuPadSubStkY[work->padNo];
        }
        if (stk.x <= 0.2f && stk.x >= -0.2f && stk.z <= 0.2f && stk.z >= -0.2f) {
            work->flags &= ~0x100;
        }
        lenX = sqrt(stk.x * stk.x);
        lenZ = sqrt(stk.z * stk.z);
        if (lenX > 0.0f || lenZ > 0.0f) {
            vec.x = stk.x;
            vec.y = 0.0f;
            vec.z = stk.z;
            PSVECNormalize(&vec, &dir);
            if (dir.z > 1.0f) {
                dir.z = 1.0f;
            }
            if (dir.z < -1.0f) {
                dir.z = -1.0f;
            }
            angle = acosf(dir.z);
            if (dir.x < 0.0f) {
                angle = -angle;
            }
            angle = 57.29578f * angle;
        }
        switch (work->subMode) {
            case 1:
                if (!(angle >= -45.0f && angle <= 45.0f)) {
                    work->flags &= ~0x100;
                }
                break;
            case 2:
                if (!(angle <= -135.0f || angle >= 135.0f)) {
                    work->flags &= ~0x100;
                }
                break;
            case 3:
                if (!(angle > 46.0f && angle < 135.0f)) {
                    work->flags &= ~0x100;
                }
                break;
            case 4:
                if (!(angle < -46.0f && angle > -135.0f)) {
                    work->flags &= ~0x100;
                }
                break;
        }
    }
}

void fn_1_2188(M791_PLAYER *work, M791_BUTTON *button)
{
    if (button->flags & 0x1) {
        work->stk.x = -1.0f;
        work->stk.z = 0.0f;
    }
    if (button->flags & 0x200) {
        work->stk.x = 1.0f;
        work->stk.z = 0.0f;
    }
    if (button->flags & 0x40000) {
        work->stk.x = 0.0f;
        work->stk.z = -1.0f;
    }
    if (button->flags & 0x804020) {
        work->stk.x = 0.0f;
        work->stk.z = 1.0f;
    }
}

void fn_1_2254(M791_PLAYER *work)
{
    switch ((s32)frandmod(5)) {
        case 0:
            work->stk.x = -1.0f;
            work->stk.z = 0.0f;
            break;
        case 1:
            work->stk.x = 1.0f;
            work->stk.z = 0.0f;
            break;
        case 2:
            work->stk.x = 0.0f;
            work->stk.z = -1.0f;
            break;
        case 3:
            work->stk.x = 0.0f;
            work->stk.z = 1.0f;
            break;
    }
}

void fn_1_2338(M791_PLAYER *work, M791_BUTTON *button)
{
    M791_GAME *game;

    game = lbl_1_bss_70->data;
    work->stk.x = 0.0f;
    work->stk.y = 0.0f;
    work->stk.z = 0.0f;
    if (work->comTime >= 20.0f) {
        if (game->count < 4) {
            if ((s32)frandmod(40) >= 38 || game->maxTime < 10.0f + game->time) {
                M791_COM_BUTTON_STK(work, button);
                work->comTime = 0.0f;
            }
        } else if (game->count > 8) {
            if ((s32)frandmod(40) >= 38) {
                M791_COM_RAND_STK(work);
                work->comTime = 0.0f;
            }
        } else if ((s32)(work->comTime - 15.0f) % 5 == 0 && (s32)frandmod(400) > 350) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
        } else if ((s32)(work->comTime - 15.0f) % 30 == 0) {
            M791_COM_RAND_STK(work);
            work->comTime = 0.0f;
        }
    }
    if (!(work->flags & 0x10)) {
        work->comTime += 1.0f;
    }
}

void fn_1_2848(M791_PLAYER *work, M791_BUTTON *button)
{
    M791_GAME *game;

    game = lbl_1_bss_70->data;
    work->stk.x = 0.0f;
    work->stk.y = 0.0f;
    work->stk.z = 0.0f;
    if (work->comTime >= 15.0f) {
        if (game->count < 15) {
            if ((s32)frandmod(40) >= 38 || game->maxTime < 10.0f + game->time) {
                M791_COM_BUTTON_STK(work, button);
                work->comTime = 0.0f;
        } else if (game->subMode == 3 && game->maxTime < 70.0f + game->time) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
            }
        } else if (game->count > 25) {
            if ((s32)frandmod(40) >= 38) {
                M791_COM_RAND_STK(work);
                work->comTime = 0.0f;
            }
        } else if ((s32)(work->comTime - 15.0f) % 5 == 0 && (s32)frandmod(400) > 200) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
        } else if ((s32)(work->comTime - 15.0f) % 30 == 0) {
            M791_COM_RAND_STK(work);
            work->comTime = 0.0f;
        }
    }
    if (!(work->flags & 0x10)) {
        work->comTime += 1.0f;
    }
}

void fn_1_2E64(M791_PLAYER *work, M791_BUTTON *button)
{
    M791_GAME *game;

    game = lbl_1_bss_70->data;
    work->stk.x = 0.0f;
    work->stk.y = 0.0f;
    work->stk.z = 0.0f;
    if (work->comTime >= 15.0f) {
        if (game->count < 25) {
            if ((s32)frandmod(40) >= 38 || game->maxTime < 10.0f + game->time) {
                M791_COM_BUTTON_STK(work, button);
                work->comTime = 0.0f;
        } else if (game->subMode == 3 && game->maxTime < 70.0f + game->time) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
            }
        } else if (game->count > 35) {
            if ((s32)frandmod(40) >= 10) {
                M791_COM_RAND_STK(work);
                work->comTime = 0.0f;
            }
        } else if ((s32)(work->comTime - 15.0f) % 5 == 0 && (s32)frandmod(400) > 100) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
        } else if ((s32)(work->comTime - 15.0f) % 30 == 0) {
            M791_COM_RAND_STK(work);
            work->comTime = 0.0f;
        }
    }
    if (!(work->flags & 0x10)) {
        work->comTime += 1.0f;
    }
}

void fn_1_3480(M791_PLAYER *work, M791_BUTTON *button)
{
    M791_GAME *game;

    game = lbl_1_bss_70->data;
    work->stk.x = 0.0f;
    work->stk.y = 0.0f;
    work->stk.z = 0.0f;
    if (work->comTime >= 15.0f) {
        if (game->count < 35) {
            if ((s32)frandmod(40) >= 38 || game->maxTime < 10.0f + game->time) {
                M791_COM_BUTTON_STK(work, button);
                work->comTime = 0.0f;
        } else if (game->subMode == 3 && game->maxTime < 70.0f + game->time) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
            }
        } else if (game->count > 42) {
            if ((s32)frandmod(40) >= 10) {
                M791_COM_RAND_STK(work);
                work->comTime = 0.0f;
            }
        } else if ((s32)(work->comTime - 15.0f) % 5 == 0 && (s32)frandmod(400) > 100) {
            M791_COM_BUTTON_STK(work, button);
            work->comTime = 0.0f;
        } else if ((s32)(work->comTime - 15.0f) % 30 == 0) {
            M791_COM_RAND_STK(work);
            work->comTime = 0.0f;
        }
    }
    if (!(work->flags & 0x10)) {
        work->comTime += 1.0f;
    }
}
