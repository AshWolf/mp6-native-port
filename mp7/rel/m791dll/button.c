#include "REL/m791dll.h"

void fn_1_4040(OMOBJ *obj);
void fn_1_40A4(M791_BUTTON *work);
void fn_1_43DC(M791_BUTTON *work);
void fn_1_46D8(M791_BUTTON *work);
void fn_1_47AC(M791_BUTTON *work);
void fn_1_4890(M791_BUTTON *work);
void fn_1_4A34(M791_BUTTON *work);
void fn_1_4C14(M791_BUTTON *work);
void fn_1_4D8C(M791_BUTTON *work);
void fn_1_4F98(M791_BUTTON *work);
void fn_1_5138(M791_BUTTON *work);
void fn_1_52B0(M791_BUTTON *work);
void fn_1_5384(M791_BUTTON *work);
void fn_1_5468(M791_BUTTON *work);
void fn_1_560C(M791_BUTTON *work);
void fn_1_57EC(M791_BUTTON *work);
void fn_1_5964(M791_BUTTON *work);
void fn_1_5B70(M791_BUTTON *work);
void fn_1_5D10(M791_BUTTON *work);
void fn_1_5E88(M791_BUTTON *work);
void fn_1_5F5C(M791_BUTTON *work);
void fn_1_6040(M791_BUTTON *work);
void fn_1_61E4(M791_BUTTON *work);
void fn_1_63C4(M791_BUTTON *work);
void fn_1_653C(M791_BUTTON *work);
void fn_1_6748(M791_BUTTON *work);
void fn_1_68E8(M791_BUTTON *work);
void fn_1_6A60(M791_BUTTON *work);
void fn_1_6AB8(M791_PLAYER *work);
void fn_1_6BD0(M791_PLAYER *work);
void fn_1_7114(M791_EFFECT *work);

s32 lbl_1_data_1D8[8] = { DATA_MAKE_NUM(0xA9, 9), DATA_MAKE_NUM(0xA9, 10), DATA_MAKE_NUM(0xA9, 11), DATA_MAKE_NUM(0xA9, 12), DATA_MAKE_NUM(0xA9, 13), DATA_MAKE_NUM(0xA9, 14), DATA_MAKE_NUM(0xA9, 15), DATA_MAKE_NUM(0xA9, 16) };
s32 lbl_1_data_1F8[8] = { DATA_MAKE_NUM(0xA9, 18), DATA_MAKE_NUM(0xA9, 19), DATA_MAKE_NUM(0xA9, 20), DATA_MAKE_NUM(0xA9, 21), DATA_MAKE_NUM(0xA9, 22), DATA_MAKE_NUM(0xA9, 23), DATA_MAKE_NUM(0xA9, 24), DATA_MAKE_NUM(0xA9, 25) };
s32 lbl_1_data_218[8] = { DATA_MAKE_NUM(0xA9, 27), DATA_MAKE_NUM(0xA9, 28), DATA_MAKE_NUM(0xA9, 29), DATA_MAKE_NUM(0xA9, 30), DATA_MAKE_NUM(0xA9, 31), DATA_MAKE_NUM(0xA9, 32), DATA_MAKE_NUM(0xA9, 33), DATA_MAKE_NUM(0xA9, 34) };

void fn_1_3A9C(s32 no)
{
    M791_BUTTON *work;
    s32 i = 0;
    OMOBJ *obj;

    OSReport("BUTTONINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x102, 0, 0, 2, fn_1_4040);
    lbl_1_bss_28[no] = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M791_BUTTON), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M791_BUTTON));
    work->no = no;
    work->func = fn_1_40A4;
    work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 8), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 17), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 26), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    switch (no % 4) {
        case 0:
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 35), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(work->mdlId[4], 0x40000002);
            break;
        case 1:
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 36), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(work->mdlId[4], 0x40000002);
            break;
        case 2:
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 37), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(work->mdlId[4], 0x40000002);
            break;
        case 3:
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA9, 38), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(work->mdlId[4], 0x40000002);
            break;
    }
    for (i = 0; i < 8; i++) {
        work->motId[0][i] = Hu3DJointMotion(work->mdlId[0], HuDataSelHeapReadNum(lbl_1_data_1D8[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->motId[1][i] = Hu3DJointMotion(work->mdlId[1], HuDataSelHeapReadNum(lbl_1_data_1F8[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->motId[2][i] = Hu3DJointMotion(work->mdlId[2], HuDataSelHeapReadNum(lbl_1_data_218[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(work->mdlId[0], work->motId[0][7]);
    work->flags |= 0x100;
    Hu3DMotionSet(work->mdlId[1], work->motId[1][7]);
    work->flags |= 0x20000;
    Hu3DMotionSet(work->mdlId[2], work->motId[2][7]);
    work->flags |= 0x4000000;
    Hu3DModelLayerSet(work->mdlId[0], 1);
    Hu3DModelLayerSet(work->mdlId[1], 1);
    Hu3DModelLayerSet(work->mdlId[2], 1);
    Hu3DModelLayerSet(work->mdlId[3], 1);
    Hu3DModelAttrSet(work->mdlId[0], 0x4000);
    Hu3DModelAttrSet(work->mdlId[1], 0x4000);
    Hu3DModelAttrSet(work->mdlId[2], 0x4000);
    Hu3DModelAttrSet(work->mdlId[3], 0x4000);
    Hu3DModelCameraSet(work->mdlId[0], 1);
    Hu3DModelCameraSet(work->mdlId[1], 1);
    Hu3DModelCameraSet(work->mdlId[2], 1);
    Hu3DModelCameraSet(work->mdlId[3], 1);
    if (no < 4) {
        work->pos.x = (no % 2) ? 185.0f : -510.0f;
        work->pos.y = (no / 2) ? 0.0f : 430.0f;
        work->pos.z = 0.0f;
    } else {
        work->pos.x = ((no - 4) % 2) ? 510.0f : -185.0f;
        work->pos.y = ((no - 4) / 2) ? 0.0f : 430.0f;
        work->pos.z = 0.0f;
    }
    work->speed = 1.0f;
    work->syncSpeed = 1.0f;
    work->mode = 0;
    Hu3DModelPosSet(work->mdlId[0], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[1], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[2], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[4], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelPosSet(work->mdlId[3], work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_4040(OMOBJ *obj)
{
    M791_BUTTON *work;
    M791_BUTTON_FUNC func;

    work = obj->data;
    if (work && work->func) {
        func = work->func;
        func(work);
    }
}

void fn_1_40A4(M791_BUTTON *work)
{
    M791_PLAYER *player;

    player = lbl_1_bss_8[work->no]->data;
    if (work->flags & 0x2010080) {
        fn_1_5E88(work);
        fn_1_52B0(work);
        fn_1_46D8(work);
    }
    if ((work->flags & 0x1) && (work->flags & 0x100)) {
        fn_1_5F5C(work);
    }
    if ((work->flags & 0x200) && (work->flags & 0x20000)) {
        fn_1_5384(work);
    }
    if ((work->flags & 0x40000) && (work->flags & 0x4000000)) {
        fn_1_47AC(work);
    }
    if (work->flags & 0x2) {
        fn_1_6040(work);
    }
    if (work->flags & 0x400) {
        fn_1_5468(work);
    }
    if (work->flags & 0x80000) {
        fn_1_4890(work);
    }
    if (work->flags & 0x4) {
        fn_1_61E4(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x800) {
        fn_1_560C(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x100000) {
        fn_1_4A34(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x8) {
        fn_1_63C4(work);
    }
    if (work->flags & 0x1000) {
        fn_1_57EC(work);
    }
    if (work->flags & 0x200000) {
        fn_1_4C14(work);
    }
    if (work->flags & 0x10) {
        fn_1_653C(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x2000) {
        fn_1_5964(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x400000) {
        fn_1_4D8C(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x40) {
        fn_1_68E8(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x8000) {
        fn_1_5D10(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x1000000) {
        fn_1_5138(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x8000000) {
        fn_1_6A60(work);
        player->flags |= 0x40;
    }
    if (work->flags & 0x804020) {
        fn_1_43DC(work);
    }
}

void fn_1_43DC(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    if ((work->flags & 0x40) || (work->flags & 0x8000) || (work->flags & 0x1000000)) {
        work->flags &= ~0x804020;
        work->flags &= ~0x4020100;
    }
    if ((work->flags & 0x4) || (work->flags & 0x800) || (work->flags & 0x100000)) {
        work->flags &= ~0x804020;
        work->flags &= ~0x4020100;
    }
    if ((work->flags & 0x804020) && (work->flags & 0x4020100)) {
        if ((work->flags & 0x20) && (work->flags & 0x100)) {
            fn_1_6748(work);
        }
        if ((work->flags & 0x4000) && (work->flags & 0x20000)) {
            fn_1_5B70(work);
        }
        if ((work->flags & 0x800000) && (work->flags & 0x4000000)) {
            fn_1_4F98(work);
        }
        return;
    } else if (Hu3DMotionEndCheck(work->mdlId[2]) && work->motId[2][5] == Hu3DMotionIDGet(work->mdlId[2])
        && Hu3DMotionEndCheck(work->mdlId[0]) && work->motId[0][5] == Hu3DMotionIDGet(work->mdlId[0])
        && Hu3DMotionEndCheck(work->mdlId[1]) && work->motId[1][5] == Hu3DMotionIDGet(work->mdlId[1])) {
        effect = lbl_1_bss_48[work->no]->data;
        effect->type = 3;
        effect->func = fn_1_7114;
        seNo = HuAudFXPlay(0x7EA);
        fn_1_96DC(seNo, &work->pos, 1);
        player = lbl_1_bss_8[work->no]->data;
        if (!(player->flags & 0x8)) {
            player->rot.y = 0.0f;
            player->flags |= 0x20;
            player->flags |= 0x40;
            player->func = fn_1_6AB8;
            work->func = NULL;
        }
        work->sub[2] = work->sub[0] = work->sub[1] = 0;
        work->flags &= ~0x804020;
    }
}

void fn_1_46D8(M791_BUTTON *work)
{
    if (work->motId[2][7] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][7] != Hu3DMotionIDGet(work->mdlId[2])) {
        Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][7], 0.0f, 0.0f, 0x40000001);
    }
    Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
    work->flags &= ~0x800000;
    work->flags &= ~0x2000000;
    work->flags &= ~0x200000;
    work->flags &= ~0x40000;
    work->flags |= 0x4000000;
    work->sub[2] = 0;
}

void fn_1_47AC(M791_BUTTON *work)
{
    if ((work->flags & 0x400000) || (work->flags & 0x100000)) {
        work->flags &= ~0x4000000;
        work->flags &= ~0x40000;
    } else if (!(work->flags & 0x80000)) {
        if (work->motId[2][0] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][0] != Hu3DMotionIDGet(work->mdlId[2])) {
                Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][0], 0.0f, 0.0f, 0);
            }
        Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
        work->flags &= ~0x4000000;
    }
}

void fn_1_4890(M791_BUTTON *work)
{
    if ((work->flags & 0x400000) || (work->flags & 0x100000)) {
        work->flags |= 0x4000000;
        work->flags &= ~0x40000;
        work->flags &= ~0x80000;
        work->sub[2] = 0;
    } else {
        switch (work->sub[2]) {
            case 0:
                if (work->motId[2][1] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][1] != Hu3DMotionIDGet(work->mdlId[2])) {
                    Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][1], 0.0f, 0.0f, 0);
                }
                Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
                work->flags &= ~0x40000;
                work->flags |= 0x4000000;
                work->sub[2]++;
                break;
            case 1:
                if (Hu3DMotionEndCheck(work->mdlId[2])) {
                    if (work->motId[2][7] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][7] != Hu3DMotionIDGet(work->mdlId[2])) {
                        Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][7], 0.0f, 0.0f, 0x40000001);
                    }
                    work->flags &= ~0x80000;
                    work->sub[2] = 0;
                }
                break;
        }
    }
}

void fn_1_4A34(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[2]) {
        case 0:
            if (work->motId[2][2] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][2] != Hu3DMotionIDGet(work->mdlId[2])) {
                Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][2], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
            if (work->flags & 0x200) {
                work->flags |= 0x1000;
            }
            if (work->flags & 0x1) {
                work->flags |= 0x8;
            }
            work->flags &= ~0x40000;
            work->sub[2]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[2])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 2;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x100000;
                work->sub[2] = 0;
            }
            break;
    }
}

void fn_1_4C14(M791_BUTTON *work)
{
    switch (work->sub[2]) {
        case 0:
            if (work->motId[2][3] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][3] != Hu3DMotionIDGet(work->mdlId[2])) {
                Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][3], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
            work->flags &= ~0x40000;
            work->flags |= 0x4000000;
            work->sub[2]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[2])) {
                if (work->motId[2][7] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][7] != Hu3DMotionIDGet(work->mdlId[2])) {
                    Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][7], 0.0f, 0.0f, 0x40000001);
                }
                work->flags &= ~0x200000;
                work->sub[2] = 0;
            }
            break;
    }
    if (work->flags & 0x800000) {
        work->flags &= ~0x200000;
        work->sub[2] = 0;
    }
}

void fn_1_4D8C(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[2]) {
        case 0:
            if ((work->flags & 0x800) || (work->flags & 0x4)) {
                work->flags &= ~0x400000;
                work->sub[2] = 0;
                break;
            }
            if (work->motId[2][4] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][4] != Hu3DMotionIDGet(work->mdlId[2])) {
                Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][4], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
            if (work->flags & 0x200) {
                work->flags |= 0x1000;
            }
            if (work->flags & 0x1) {
                work->flags |= 0x8;
            }
            work->sub[2]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[2])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 2;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x400000;
                work->sub[2] = 0;
            }
            break;
    }
}

void fn_1_4F98(M791_BUTTON *work)
{
    float time;
    float time2;

    if (!(work->flags & 0x80000)) {
        if (work->motId[0][5] == Hu3DMotionIDGet(work->mdlId[0])) {
            time = Hu3DMotionTimeGet(work->mdlId[0]);
        } else if (work->motId[0][5] == Hu3DMotionShiftIDGet(work->mdlId[0])) {
            time = Hu3DMotionShiftTimeGet(work->mdlId[0]);
        } else {
            time = 0.0f;
        }
        if (work->motId[1][5] == Hu3DMotionIDGet(work->mdlId[1])) {
            time2 = Hu3DMotionTimeGet(work->mdlId[1]);
        } else if (work->motId[1][5] == Hu3DMotionShiftIDGet(work->mdlId[1])) {
            time2 = Hu3DMotionShiftTimeGet(work->mdlId[1]);
        } else {
            time2 = 0.0f;
        }
        time = (time <= time2) ? time : time2;
        if (time >= 1.0f) {
            time += work->syncSpeed;
        }
        Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][5], time, 0.0f, 0);
        Hu3DMotionShiftSpeedSet(work->mdlId[2], work->syncSpeed);
        work->flags &= ~0x4000000;
        work->flags &= ~0x40000;
    }
}

void fn_1_5138(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;

    switch (work->sub[2]) {
        case 0:
            if (work->motId[2][6] != Hu3DMotionShiftIDGet(work->mdlId[2]) && work->motId[2][6] != Hu3DMotionIDGet(work->mdlId[2])) {
                Hu3DMotionShiftSet(work->mdlId[2], work->motId[2][6], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[2], work->speed);
            work->sub[2]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[2])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 2;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                work->func = NULL;
                work->flags &= ~0x1000000;
                work->sub[2] = 0;
            }
            break;
    }
}

void fn_1_52B0(M791_BUTTON *work)
{
    if (work->motId[1][7] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][7] != Hu3DMotionIDGet(work->mdlId[1])) {
        Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][7], 0.0f, 0.0f, 0x40000001);
    }
    Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
    work->flags &= ~0x4000;
    work->flags &= ~0x10000;
    work->flags &= ~0x1000;
    work->flags &= ~0x200;
    work->flags |= 0x20000;
    work->sub[1] = 0;
}

void fn_1_5384(M791_BUTTON *work)
{
    if ((work->flags & 0x2000) || (work->flags & 0x800)) {
        work->flags &= ~0x20000;
        work->flags &= ~0x200;
    } else if (!(work->flags & 0x400)) {
        if (work->motId[1][0] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][0] != Hu3DMotionIDGet(work->mdlId[1])) {
                Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][0], 0.0f, 0.0f, 0);
            }
        Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
        work->flags &= ~0x20000;
    }
}

void fn_1_5468(M791_BUTTON *work)
{
    if ((work->flags & 0x2000) || (work->flags & 0x800)) {
        work->flags |= 0x20000;
        work->flags &= ~0x200;
        work->flags &= ~0x400;
        work->sub[1] = 0;
    } else {
        switch (work->sub[1]) {
            case 0:
                if (work->motId[1][1] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][1] != Hu3DMotionIDGet(work->mdlId[1])) {
                    Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][1], 0.0f, 0.0f, 0);
                }
                Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
                work->flags &= ~0x200;
                work->flags |= 0x20000;
                work->sub[1]++;
                break;
            case 1:
                if (Hu3DMotionEndCheck(work->mdlId[1])) {
                    if (work->motId[1][7] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][7] != Hu3DMotionIDGet(work->mdlId[1])) {
                        Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][7], 0.0f, 0.0f, 0x40000001);
                    }
                    work->flags &= ~0x400;
                    work->sub[1] = 0;
                }
                break;
        }
    }
}

void fn_1_560C(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[1]) {
        case 0:
            if (work->motId[1][2] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][2] != Hu3DMotionIDGet(work->mdlId[1])) {
                Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][2], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
            if (work->flags & 0x1) {
                work->flags |= 0x8;
            }
            if (work->flags & 0x40000) {
                work->flags |= 0x200000;
            }
            work->flags &= ~0x200;
            work->sub[1]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[1])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 1;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x800;
                work->sub[1] = 0;
            }
            break;
    }
}

void fn_1_57EC(M791_BUTTON *work)
{
    switch (work->sub[1]) {
        case 0:
            if (work->motId[1][3] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][3] != Hu3DMotionIDGet(work->mdlId[1])) {
                Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][3], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
            work->flags &= ~0x200;
            work->flags |= 0x20000;
            work->sub[1]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[1])) {
                if (work->motId[1][7] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][7] != Hu3DMotionIDGet(work->mdlId[1])) {
                    Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][7], 0.0f, 0.0f, 0x40000001);
                }
                work->flags &= ~0x1000;
                work->sub[1] = 0;
            }
            break;
    }
    if (work->flags & 0x4000) {
        work->flags &= ~0x1000;
        work->sub[2] = 0;
    }
}

void fn_1_5964(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[1]) {
        case 0:
            if ((work->flags & 0x100000) || (work->flags & 0x4)) {
                work->flags &= ~0x2000;
                work->sub[1] = 0;
                break;
            }
            if (work->motId[1][4] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][4] != Hu3DMotionIDGet(work->mdlId[1])) {
                Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][4], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
            if (work->flags & 0x1) {
                work->flags |= 0x8;
            }
            if (work->flags & 0x40000) {
                work->flags |= 0x200000;
            }
            work->sub[1]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[1])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 1;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x2000;
                work->sub[1] = 0;
            }
            break;
    }
}

void fn_1_5B70(M791_BUTTON *work)
{
    float time;
    float time2;

    if (!(work->flags & 0x400)) {
        if (work->motId[0][5] == Hu3DMotionIDGet(work->mdlId[0])) {
            time = Hu3DMotionTimeGet(work->mdlId[0]);
        } else if (work->motId[0][5] == Hu3DMotionShiftIDGet(work->mdlId[0])) {
            time = Hu3DMotionShiftTimeGet(work->mdlId[0]);
        } else {
            time = 0.0f;
        }
        if (work->motId[2][5] == Hu3DMotionIDGet(work->mdlId[2])) {
            time2 = Hu3DMotionTimeGet(work->mdlId[2]);
        } else if (work->motId[2][5] == Hu3DMotionShiftIDGet(work->mdlId[2])) {
            time2 = Hu3DMotionShiftTimeGet(work->mdlId[2]);
        } else {
            time2 = 0.0f;
        }
        time = (time <= time2) ? time : time2;
        if (time >= 1.0f) {
            time += work->syncSpeed;
        }
        Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][5], time, 0.0f, 0);
        Hu3DMotionShiftSpeedSet(work->mdlId[1], work->syncSpeed);
        work->flags &= ~0x20000;
        work->flags &= ~0x200;
    }
}

void fn_1_5D10(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;

    switch (work->sub[1]) {
        case 0:
            if (work->motId[1][6] != Hu3DMotionShiftIDGet(work->mdlId[1]) && work->motId[1][6] != Hu3DMotionIDGet(work->mdlId[1])) {
                Hu3DMotionShiftSet(work->mdlId[1], work->motId[1][6], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[1], work->speed);
            work->sub[1]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[1])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 1;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                work->func = NULL;
                work->flags &= ~0x8000;
                work->sub[1] = 0;
            }
            break;
    }
}

void fn_1_5E88(M791_BUTTON *work)
{
    if (work->motId[0][7] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][7] != Hu3DMotionIDGet(work->mdlId[0])) {
        Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][7], 0.0f, 0.0f, 0x40000001);
    }
    Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
    work->flags &= ~0x20;
    work->flags &= ~0x80;
    work->flags &= ~0x8;
    work->flags &= ~0x1;
    work->flags |= 0x100;
    work->sub[0] = 0;
}

void fn_1_5F5C(M791_BUTTON *work)
{
    if ((work->flags & 0x10) || (work->flags & 0x4)) {
        work->flags &= ~0x100;
        work->flags &= ~0x1;
    } else if (!(work->flags & 0x2)) {
        if (work->motId[0][0] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][0] != Hu3DMotionIDGet(work->mdlId[0])) {
                Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][0], 0.0f, 0.0f, 0);
            }
        Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
        work->flags &= ~0x100;
    }
}

void fn_1_6040(M791_BUTTON *work)
{
    if ((work->flags & 0x10) || (work->flags & 0x4)) {
        work->flags |= 0x100;
        work->flags &= ~0x1;
        work->flags &= ~0x2;
        work->sub[0] = 0;
    } else {
        switch (work->sub[0]) {
            case 0:
                if (work->motId[0][1] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][1] != Hu3DMotionIDGet(work->mdlId[0])) {
                    Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][1], 0.0f, 0.0f, 0);
                }
                Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
                work->flags &= ~0x1;
                work->flags |= 0x100;
                work->sub[0]++;
                break;
            case 1:
                if (Hu3DMotionEndCheck(work->mdlId[0])) {
                    if (work->motId[0][7] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][7] != Hu3DMotionIDGet(work->mdlId[0])) {
                        Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][7], 0.0f, 0.0f, 0x40000001);
                    }
                    work->flags &= ~0x2;
                    work->sub[0] = 0;
                }
                break;
        }
    }
}

void fn_1_61E4(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[0]) {
        case 0:
            if (work->motId[0][2] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][2] != Hu3DMotionIDGet(work->mdlId[0])) {
                Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][2], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
            if (work->flags & 0x200) {
                work->flags |= 0x1000;
            }
            if (work->flags & 0x40000) {
                work->flags |= 0x200000;
            }
            work->flags &= ~0x1;
            work->sub[0]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[0])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 0;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x4;
                work->sub[0] = 0;
            }
            break;
    }
}

void fn_1_63C4(M791_BUTTON *work)
{
    switch (work->sub[0]) {
        case 0:
            if (work->motId[0][3] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][3] != Hu3DMotionIDGet(work->mdlId[0])) {
                Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][3], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
            work->flags &= ~0x1;
            work->flags |= 0x100;
            work->sub[0]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[0])) {
                if (work->motId[0][7] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][7] != Hu3DMotionIDGet(work->mdlId[0])) {
                    Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][7], 0.0f, 0.0f, 0x40000001);
                }
                work->flags &= ~0x8;
                work->sub[0] = 0;
            }
            break;
    }
    if (work->flags & 0x20) {
        work->flags &= ~0x8;
        work->sub[2] = 0;
    }
}

void fn_1_653C(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;
    s32 seNo;

    switch (work->sub[0]) {
        case 0:
            if ((work->flags & 0x100000) || (work->flags & 0x800)) {
                work->flags &= ~0x10;
                work->sub[0] = 0;
                break;
            }
            if (work->motId[0][4] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][4] != Hu3DMotionIDGet(work->mdlId[0])) {
                Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][4], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
            if (work->flags & 0x200) {
                work->flags |= 0x1000;
            }
            if (work->flags & 0x40000) {
                work->flags |= 0x200000;
            }
            work->sub[0]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[0])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 0;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                seNo = HuAudFXPlay(0x7EA);
                fn_1_96DC(seNo, &work->pos, 1);
                work->func = NULL;
                work->flags &= ~0x10;
                work->sub[0] = 0;
            }
            break;
    }
}

void fn_1_6748(M791_BUTTON *work)
{
    float time;
    float time2;

    if (!(work->flags & 0x2)) {
        if (work->motId[2][5] == Hu3DMotionIDGet(work->mdlId[2])) {
            time = Hu3DMotionTimeGet(work->mdlId[2]);
        } else if (work->motId[2][5] == Hu3DMotionShiftIDGet(work->mdlId[2])) {
            time = Hu3DMotionShiftTimeGet(work->mdlId[2]);
        } else {
            time = 0.0f;
        }
        if (work->motId[1][5] == Hu3DMotionIDGet(work->mdlId[1])) {
            time2 = Hu3DMotionTimeGet(work->mdlId[1]);
        } else if (work->motId[1][5] == Hu3DMotionShiftIDGet(work->mdlId[1])) {
            time2 = Hu3DMotionShiftTimeGet(work->mdlId[1]);
        } else {
            time2 = 0.0f;
        }
        time = (time <= time2) ? time : time2;
        if (time >= 1.0f) {
            time += work->syncSpeed;
        }
        Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][5], time, 0.0f, 0);
        Hu3DMotionShiftSpeedSet(work->mdlId[0], work->syncSpeed);
        work->flags &= ~0x100;
        work->flags &= ~0x1;
    }
}

void fn_1_68E8(M791_BUTTON *work)
{
    M791_PLAYER *player;
    M791_EFFECT *effect;

    switch (work->sub[0]) {
        case 0:
            if (work->motId[0][6] != Hu3DMotionShiftIDGet(work->mdlId[0]) && work->motId[0][6] != Hu3DMotionIDGet(work->mdlId[0])) {
                Hu3DMotionShiftSet(work->mdlId[0], work->motId[0][6], 0.0f, 0.0f, 0);
            }
            Hu3DMotionShiftSpeedSet(work->mdlId[0], work->speed);
            work->sub[0]++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId[0])) {
                effect = lbl_1_bss_48[work->no]->data;
                effect->type = 0;
                effect->func = fn_1_7114;
                player = lbl_1_bss_8[work->no]->data;
                player->rot.y = 0.0f;
                player->flags |= 0x20;
                player->func = fn_1_6AB8;
                work->func = NULL;
                work->flags &= ~0x40;
                work->sub[0] = 0;
            }
            break;
    }
}

void fn_1_6A60(M791_BUTTON *work)
{
    if (work->flags & 0x1) {
        work->flags |= 0x4;
    }
    if (work->flags & 0x200) {
        work->flags |= 0x800;
    }
    if (work->flags & 0x40000) {
        work->flags |= 0x100000;
    }
}

void fn_1_6AB8(M791_PLAYER *work)
{
    M791_BUTTON *button;

    button = lbl_1_bss_28[work->no]->data;
    CharMotionShiftSet(work->charNo, work->motId[5], 0.0f, 4.0f, 0x40000001);
    Hu3DModelAttrReset(work->mdl2, 1);
    Hu3DLLightColorSet(work->mdlId, work->lightId, 0, 0, 0, 0xFF);
    Hu3DModelAmbSet(work->mdlId, 0.5f, 0.5f, 0.5f);
    work->flags &= ~0xF;
    work->flags |= 0x10;
    work->mode = 0;
    work->time = 0.0f;
    work->func = fn_1_6BD0;
    button->mode = 1;
}

void fn_1_6BD0(M791_PLAYER *work)
{
    M791_BUTTON *button;
    s32 seNo;

    button = lbl_1_bss_28[work->no]->data;
    switch (work->mode) {
        case 0:
            if (work->time > 60.0f) {
                Hu3DModelAmbSet(work->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DLLightColorSet(work->mdlId, work->lightId, 0xC0, 0xC0, 0xC0, 0xFF);
                Hu3DModelAttrSet(work->mdl2, 1);
                CharMotionShiftSet(work->charNo, work->motId[6], 0.0f, 4.0f, 0x40000001);
                work->mode++;
            }
            break;
        case 1:
            if (work->time > 120.0f) {
                Hu3DModelAttrReset(button->mdlId[4], 0x40000002);
                seNo = HuAudFXPlay(0x7EB);
                fn_1_96DC(seNo, &button->pos, 1);
                work->mode++;
            }
            break;
        case 2:
            button->mode = 0;
            work->func = NULL;
            work->mode = 0;
            work->time = 0.0f;
            break;
    }
    work->time += 1.0f;
}
