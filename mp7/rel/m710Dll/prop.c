#include "REL/nomath.h"
#include "REL/m710Dll.h"

char *lbl_1_data_580[10] = { "itemhook1", "itemhook2", "itemhook3", "itemhook4", "itemhook5", "itemhook6", "itemhook7",
    "itemhook8", "itemhook9", "itemhook10" };
M710_HOOKDATA lbl_1_data_5A8 = {
    {
        { 69.0f, 0.0f, 468.0f },
        { -205.0f, 0.0f, 338.0f },
        { 279.0f, 0.0f, 164.0f },
        { 5.2e+02f, 0.0f, 237.0f },
        { -358.0f, 0.0f, 135.0f },
        { 426.0f, 0.0f, -171.0f },
        { -124.0f, 0.0f, -134.0f },
        { -539.0f, 0.0f, -162.0f },
        { 2.0f, 0.0f, -5.1e+02f },
        { 2.2e+02f, 0.0f, -361.0f },
    },
    {
        { 0.0f, 303.27545f, 369.4807f, 506.7169f, 541.4961f, 731.9631f, 632.18115f, 875.53644f, 980.2924f, 842.6399f },
        { 303.27545f, 0.0f, 514.3268f, 732.00134f, 254.2007f, 810.7046f, 478.89978f, 601.2952f, 872.89923f, 818.06226f },
        { 369.4807f, 514.3268f, 0.0f, 251.8134f, 637.65985f, 365.8333f, 501.21155f, 880.568f, 728.70087f, 528.3048f },
        { 506.7169f, 732.00134f, 251.8134f, 0.0f, 883.905f, 418.68842f, 743.2207f, 1131.6721f, 909.02856f, 669.0321f },
        { 541.4961f, 254.2007f, 637.65985f, 883.905f, 0.0f, 841.6008f, 356.53473f, 347.80743f, 738.6643f, 761.64294f },
        { 731.9631f, 810.7046f, 365.8333f, 418.68842f, 841.6008f, 0.0f, 551.2431f, 965.04193f, 542.86f, 280.24277f },
        { 632.18115f, 478.89978f, 501.21155f, 743.2207f, 356.53473f, 551.2431f, 0.0f, 415.9435f, 396.55008f, 412.14682f },
        { 875.53644f, 601.2952f, 880.568f, 1131.6721f, 347.80743f, 965.04193f, 415.9435f, 0.0f, 643.26117f, 784.65405f },
        { 980.2924f, 872.89923f, 728.70087f, 909.02856f, 738.6643f, 542.86f, 396.55008f, 643.26117f, 0.0f, 264.0549f },
        { 842.6399f, 818.06226f, 528.3048f, 669.0321f, 761.64294f, 280.24277f, 412.14682f, 784.65405f, 264.0549f, 0.0f },
    },
};
s16 lbl_1_data_7B0 = 30;

void fn_1_72FC(OMOBJ *obj)
{
    s32 i;
    M710_PROP *work = obj->data;
    HuVecF pos;

    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590001), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 10; i++) {
        if (i == 0) {
            work->item[i].mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590009), HU_MEMNUM_OVL, HEAP_MODEL));
            work->item[i].mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x59000B), HU_MEMNUM_OVL, HEAP_MODEL));
            work->item[i].mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x59000A), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            work->item[i].mdlId[0] = Hu3DModelLink(work->item[0].mdlId[0]);
            work->item[i].mdlId[1] = Hu3DModelLink(work->item[0].mdlId[1]);
            work->item[i].mdlId[2] = Hu3DModelLink(work->item[0].mdlId[2]);
        }
        work->item[i].state = 0;
        Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelObjPosGet(work->mdlId, lbl_1_data_580[(u32)i % 10], &pos);
        lbl_1_bss_9DC[i] = pos;
        Hu3DModelPosSetV(work->item[i].mdlId[0], &pos);
        pos.y = 0.0f;
        Hu3DModelPosSetV(work->item[i].mdlId[2], &pos);
        pos.y = 2.5f;
        Hu3DModelPosSetV(work->item[i].mdlId[1], &pos);
        Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(work->item[i].mdlId[2], HU3D_MOTATTR_PAUSE);
        work->item[i].time = 0;
        work->item[i].maxTime = (s32)(double)(frandmod(270) + 30);
    }
    obj->objFunc = fn_1_7544;
}

void fn_1_7544(OMOBJ *obj)
{
    s32 i;
    s32 j;
    M710_PROP *work = obj->data;
    s16 num;
    HuVecF pos;
    M710_PLAYER *player[4];
    HuVecF vec;

    for (j = 0; j < 4; j++) {
        player[j] = lbl_1_bss_E0[j]->data;
    }
    lbl_1_bss_58 = MgSeqModeGet();
    if (lbl_1_bss_58 == 5 || lbl_1_bss_58 == 6) {
        if (lbl_1_bss_58 == 6 && lbl_1_bss_9D8 < lbl_1_data_7B0) {
            lbl_1_bss_9D8++;
        }
        for (i = 0; i < 10; i++) {
            Hu3DModelObjPosGet(work->mdlId, lbl_1_data_580[(u32)i % 10], &pos);
            if (lbl_1_bss_58 == 6 && lbl_1_bss_9D8 <= lbl_1_data_7B0) {
                Hu3DModelTPLvlSet(work->item[i].mdlId[0], 1.0 - (float)lbl_1_bss_9D8 / lbl_1_data_7B0);
                if (lbl_1_bss_9D8 == lbl_1_data_7B0) {
                    Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
                }
            }
            switch (work->item[i].state) {
                case 0:
                    if (lbl_1_bss_58 < 7 && work->item[i].time == work->item[i].maxTime) {
                        work->item[i].state = 1;
                        work->item[i].time = 0;
                        work->item[i].maxTime = 60;
                    } else {
                        work->item[i].time++;
                    }
                    break;
                case 1:
                    if (work->item[i].time == 0) {
                        Hu3DModelAttrReset(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(work->item[i].mdlId[0], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionSpeedSet(work->item[i].mdlId[0], 0.5f);
                        if (lbl_1_bss_58 <= 5) {
                            Hu3DModelAttrReset(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
                            Hu3DModelTPLvlSet(work->item[i].mdlId[1], 0.5f);
                        }
                        Hu3DMotionTimeSet(work->item[i].mdlId[2], 0.0f);
                        Hu3DModelAttrSet(work->item[i].mdlId[2], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(work->item[i].mdlId[2], HU3D_ATTR_DISPOFF);
                        work->item[i].time++;
                    } else if (work->item[i].time == work->item[i].maxTime) {
                        work->item[i].state = 2;
                        Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_MOTATTR_PAUSE);
                        work->item[i].time = 0;
                        work->item[i].maxTime = 75;
                    } else {
                        work->item[i].time++;
                    }
                    break;
                case 2:
                    Hu3DModelPosGet(work->item[i].mdlId[0], &work->item[i].pos);
                    if (work->item[i].pos.y >= 0.0f) {
                        if (lbl_1_bss_58 == 5 && work->item[i].pos.y <= 150.0f && !(Hu3DModelAttrGet(work->item[i].mdlId[0]) & HU3D_ATTR_DISPOFF)) {
                            s32 hit[4] = { 0 };

                            num = 0;
                            for (j = 0; j < 4; j++) {
                                if (player[j]->mode != 7 && player[j]->mode != 8) {
                                    vec = pos;
                                    vec.y = 0.0f;
                                    PSVECSubtract(&player[j]->unk4C, &vec, &vec);
                                    if (PSVECMag(&vec) < 81.25) {
                                        hit[j] = 1;
                                        num++;
                                    }
                                }
                            }
                            if (num == 1) {
                                for (j = 0; j < 4; j++) {
                                    if (hit[j]) {
                                        if (lbl_1_bss_58 == 5) {
                                            if (player[j]->score < 99) {
                                                player[j]->score++;
                                            }
                                            MgScoreValueIntSet(player[j]->scoreP, player[j]->score);
                                            Hu3DMotionTimeSet(player[j]->unk82, (player[j]->score * 4 > 60) ? 60 : player[j]->score * 5);
                                            Hu3DModelAttrReset(player[j]->unk84, HU3D_ATTR_DISPOFF);
                                            Hu3DMotionTimeSet(player[j]->unk84, 0.0f);
                                            Hu3DMotionSpeedSet(player[j]->unk84, 2.0f);
                                            Hu3DModelAttrReset(player[j]->unk84, HU3D_MOTATTR_PAUSE);
                                            M710SeAdd(&lbl_1_bss_5C[3], player[j]->pos.x, player[j]->pos.z);
                                        }
                                        Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
                                        Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
                                        break;
                                    }
                                }
                            } else if (num > 1) {
                                do {
                                    j = frandmod(4);
                                } while (!hit[j]);
                                if (lbl_1_bss_58 == 5) {
                                    if (player[j]->score < 99) {
                                        player[j]->score++;
                                    }
                                    MgScoreValueIntSet(player[j]->scoreP, player[j]->score);
                                    Hu3DMotionTimeSet(player[j]->unk82, (player[j]->score * 4 >= 60) ? 60 : player[j]->score * 5);
                                    Hu3DModelAttrReset(player[j]->unk84, HU3D_ATTR_DISPOFF);
                                    Hu3DMotionTimeSet(player[j]->unk84, 0.0f);
                                    Hu3DMotionSpeedSet(player[j]->unk84, 2.0f);
                                    Hu3DModelAttrReset(player[j]->unk84, HU3D_MOTATTR_PAUSE);
                                    M710SeAdd(&lbl_1_bss_5C[3], player[j]->pos.x, player[j]->pos.z);
                                }
                                Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
                                Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
                            }
                        }
                        work->item[i].pos.y = pos.y * sin(M_PI / 2 + M_PI / 2 * ((float)work->item[i].time / work->item[i].maxTime));
                        Hu3DModelPosSetV(work->item[i].mdlId[0], &work->item[i].pos);
                        if (lbl_1_bss_58 <= 5) {
                            Hu3DModelTPLvlSet(work->item[i].mdlId[1], 0.5 + 0.5 * work->item[i].time / work->item[i].maxTime);
                        } else {
                            Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
                        }
                        work->item[i].time++;
                    } else {
                        work->item[i].state = 3;
                        work->item[i].time = 0;
                    }
                    break;
                case 3:
                    work->item[i].state = 0;
                    Hu3DModelPosSetV(work->item[i].mdlId[0], &pos);
                    Hu3DMotionTimeSet(work->item[i].mdlId[0], 0.0f);
                    Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_MOTATTR_PAUSE);
                    if (!(Hu3DModelAttrGet(work->item[i].mdlId[0]) & HU3D_ATTR_DISPOFF)) {
                        Hu3DModelAttrReset(work->item[i].mdlId[2], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(work->item[i].mdlId[2], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
                        M710SeAdd(&lbl_1_bss_5C[2], work->item[i].pos.x, work->item[i].pos.z);
                    }
                    work->item[i].time = 0;
                    work->item[i].maxTime = (s32)(double)(frandmod(270) + 30);
                    break;
            }
        }
    } else if (lbl_1_bss_58 == 7 && lbl_1_bss_4 == 0) {
        for (i = 0; i < 10; i++) {
            Hu3DModelAttrSet(work->item[i].mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->item[i].mdlId[1], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_7F08(void)
{
    lbl_1_bss_A54 = omAddObjEx(lbl_1_bss_F8, 103, 0, 0, 2, fn_1_72FC);
    lbl_1_bss_A54->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_PROP), HU_MEMNUM_OVL);
}
