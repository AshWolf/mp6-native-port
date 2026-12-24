#include "REL/m710Dll.h"

typedef struct M710_FISH_s {
    HU3D_MODELID mdlId;
    HuVecF pos;
    HuVecF p0;
    HuVecF p1;
    HuVecF tan;
    HuVecF t0;
    HuVecF t1;
    HuVecF rot;
    s16 time;
    s16 maxTime;
    s16 unk5C;
    s16 unk5E;
    s32 state;
    u8 side;
    u8 tblNo;
    s32 playerNo;
    s32 unk6C;
} M710_FISH;

HuVecF lbl_1_data_260[14] = {
    { -877.0f, 536.0f, -238.0f },
    { -833.0f, 522.0f, -327.0f },
    { -891.0f, 476.0f, -185.0f },
    { -858.0f, 462.0f, -271.0f },
    { -825.0f, 449.0f, -359.0f },
    { -905.0f, 416.0f, -131.0f },
    { -873.0f, 402.0f, -217.0f },
    { -840.0f, 388.0f, -304.0f },
    { -807.0f, 375.0f, -390.0f },
    { -887.0f, 342.0f, -162.0f },
    { -854.0f, 328.0f, -249.0f },
    { -821.0f, 315.0f, -336.0f },
    { -869.0f, 268.0f, -194.0f },
    { -836.0f, 254.0f, -283.0f },
};

HuVecF lbl_1_data_308[14] = {
    { 877.0f, 536.0f, -238.0f },
    { 833.0f, 522.0f, -327.0f },
    { 891.0f, 476.0f, -185.0f },
    { 858.0f, 462.0f, -271.0f },
    { 825.0f, 449.0f, -359.0f },
    { 905.0f, 416.0f, -131.0f },
    { 873.0f, 402.0f, -217.0f },
    { 840.0f, 388.0f, -304.0f },
    { 807.0f, 375.0f, -390.0f },
    { 887.0f, 342.0f, -162.0f },
    { 854.0f, 328.0f, -249.0f },
    { 821.0f, 315.0f, -336.0f },
    { 869.0f, 268.0f, -194.0f },
    { 836.0f, 254.0f, -283.0f },
};

void fn_1_4008(HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1, float t, HuVecF *out)
{
    HuVecF tmp;
    float t2 = t * t;
    float h = t2 * (3.0f - 2.0f * t);
    float k = t2 - t;

    PSVECScale(p0, out, 1.0f - h);
    PSVECScale(p1, &tmp, h);
    PSVECAdd(out, &tmp, out);
    PSVECScale(t0, &tmp, (t - 1.0f) * k);
    PSVECAdd(out, &tmp, out);
    PSVECScale(t1, &tmp, t * k);
    PSVECAdd(out, &tmp, out);
}

void fn_1_413C(M710_FISH *fish, s16 num)
{
    s32 i;
    M710_FISH *item;

    for (i = 0; i < num; i++) {
        item = &fish[i];
        if (i == 0) {
            item->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x590003), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            item->mdlId = Hu3DModelLink(fish->mdlId);
        }
        Hu3DModelScaleSet(item->mdlId, 1.15f, 1.15f, 1.0f);
    }
}

void fn_1_41E4(M710_FISH *item, HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1, s16 maxTime)
{
    Hu3DModelAttrSet(item->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(item->mdlId, frandmod(4));
    item->state = 1;
    item->p0 = *p0;
    item->p1 = *p1;
    item->t0 = *t0;
    item->t1 = *t1;
    item->pos = item->p0;
    item->tan = item->t0;
    Hu3DModelPosSetV(item->mdlId, &item->pos);
    item->rot.x = item->rot.z = 0.0f;
    item->rot.y = (p1->x - p0->x > 0.0) ? 0.0 : 180.0;
    Hu3DModelRotSetV(item->mdlId, &item->rot);
    item->time = 0;
    item->maxTime = maxTime;
    item->unk5C = 0;
    item->unk5E = 0;
}

void fn_1_4378(M710_FISH *item, HuVecF *p1, HuVecF *t1, s16 maxTime)
{
    item->p0 = item->pos;
    item->t0 = item->t1;
    item->p1 = *p1;
    item->t1 = *t1;
    item->time = 0;
    item->maxTime = maxTime;
    item->pos = item->p0;
    item->tan = item->t0;
    Hu3DModelPosSetV(item->mdlId, &item->pos);
    item->rot.x = item->rot.z = 0.0f;
    item->rot.y = (item->p1.x - item->p0.x > 0.0) ? 0.0 : 180.0;
    Hu3DModelRotSetV(item->mdlId, &item->rot);
}

void fn_1_44A0(M710_FISH *item)
{
    float t = (float)item->time / item->maxTime;

    fn_1_4008(&item->p0, &item->p1, &item->t0, &item->t1, t, &item->pos);
    Hu3DModelPosSetV(item->mdlId, &item->pos);
    item->time++;
}

void fn_1_4C5C(OMOBJ *obj);

void fn_1_460C(OMOBJ *obj)
{
    s32 i;
    M710_FISH *item;
    s32 num;
    M710_FISH *work;
    s16 maxTime;
    s32 cnt[4];

    work = obj->data;
    for (i = 0; i < 185; i++) {
        lbl_1_bss_104[i].x = 1400.0f * frandf() - 700.0f;
        lbl_1_bss_104[i].y = 500.0f + 350.0f * frandf();
        lbl_1_bss_104[i].z = 500.0f + -1000.0f * frandf();
    }
    fn_1_413C(work, 185);
    do {
        cnt[0] = cnt[1] = cnt[2] = cnt[3] = num = 0;
        for (i = 0; i < 185; i++) {
            HuVecF t0 = { 0.0f, 0.0f, 0.0f };
            HuVecF t1 = { 0.0f, 0.0f, 0.0f };

            item = &work[i];

            item->side = i % 2;
            item->tblNo = frandmod(14);
            if (item->side == 0) {
                item->p0 = lbl_1_data_260[item->tblNo];
                item->p1 = lbl_1_data_260[item->tblNo];
            } else {
                item->p0 = lbl_1_data_308[item->tblNo];
                item->p1 = lbl_1_data_308[item->tblNo];
            }
            maxTime = frandmod(60) + 30;
            fn_1_41E4(item, &item->p0, &item->p1, &t0, &t1, maxTime);
            item->state = 0;
            if (frandmod(185) < 40) {
                item->playerNo = frandmod(4);
                cnt[item->playerNo]++;
            } else {
                item->playerNo = -1;
            }
            if (frandmod(185) < 10 && item->playerNo != -1) {
                item->p0 = lbl_1_data_3BC;
                item->p1 = lbl_1_data_3BC;
                item->p1.x -= frandf();
                maxTime = frandmod(60) + 30;
                fn_1_41E4(item, &item->p0, &item->p1, &t0, &t1, maxTime);
                item->state = 4;
                num++;
            }
        }
    } while (cnt[0] < 8 || cnt[1] < 8 || cnt[2] < 8 || cnt[3] < 8 || num < 5);
    for (i = 0; i < 185; i++, work++) {
        if (work->state == 4) {
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    obj->objFunc = fn_1_4C5C;
}

void fn_1_4C5C(OMOBJ *obj)
{
    M710_FISH *work;
    M710_GAME *game;
    M710_PLAYER *player[4];
    s32 i;
    s32 j;
    M710_FISH *item;
    s32 time;
    HuVecF vec;
    HuVecF pos;
    HuVecF vec2;
    HuVecF pos3;
    HuVecF vec3;
    HuVecF pos4;
    HuVecF vec4;
    HuVecF pos5;
    HuVecF vec5;
    HuVecF vec6;
    HuVecF pos7;
    HuVecF vec7;

    work = obj->data;
    game = lbl_1_bss_F4->data;
    for (j = 0; j < 4; j++) {
        player[j] = lbl_1_bss_E0[j]->data;
    }
    lbl_1_bss_58 = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    for (i = 0, item = work; i < 185; item++, i++) {
        switch (item->state) {
            case 1:
                if (item->time < item->maxTime) {
                    fn_1_44A0(item);
                } else {
                    PSVECSubtract(&lbl_1_bss_104[frandmod(185)], &item->p1, &vec);
                    fn_1_4378(item, &lbl_1_bss_104[frandmod(185)], &vec, frandmod(60) + 30);
                }
                if (item->playerNo != -1) {
                    for (j = 0; j < 4; j++) {
                        time = frandmod(10) + 10;
                        if (player[j]->mode == 6 && j == item->playerNo) {
                            Hu3DModelPosGet(((M710_PLAYER *)lbl_1_bss_E0[item->playerNo]->data)->mdlId, &pos);
                            pos.y += CharModelHeightGet(((M710_PLAYER *)lbl_1_bss_E0[item->playerNo]->data)->charNo);
                            pos.x += (float)(50.0 * (frandf() - 0.5));
                            pos.y += (float)(50.0 * (frandf() - 0.5));
                            PSVECSubtract(&pos, &item->p1, &vec2);
                            item->state = 3;
                            fn_1_4378(item, &pos, &vec2, time);
                        }
                    }
                }
                if (game->state == 4 || game->state == 3) {
                    break;
                }
                pos3 = (item->side == 0) ? lbl_1_data_260[item->tblNo] : lbl_1_data_308[item->tblNo];
                PSVECSubtract(&pos3, &item->p1, &vec3);
                item->state = 2;
                fn_1_4378(item, &pos3, &vec3, frandmod(60) + 30);
                break;
            case 3:
                if (item->time < item->maxTime) {
                    fn_1_44A0(item);
                } else {
                    Hu3DModelPosGet(((M710_PLAYER *)lbl_1_bss_E0[item->playerNo]->data)->mdlId, &pos4);
                    pos4.y += CharModelHeightGet(((M710_PLAYER *)lbl_1_bss_E0[item->playerNo]->data)->charNo);
                    pos4.x += (float)(200.0 * (frandf() - 0.5));
                    pos4.y += (float)(200.0 * (frandf() - 0.5));
                    pos4.z += (float)(200.0 * (frandf() - 0.5));
                    PSVECSubtract(&pos4, &item->p1, &vec4);
                    fn_1_4378(item, &pos4, &vec4, frandmod(10) + 10);
                }
                if (game->state != 4 && game->state != 3 && item->unk5C == 0) {
                    item->unk5E = 130;
                }
                if (game->state == 4 || game->state == 3) {
                    break;
                }
                if (item->unk5C >= item->unk5E) {
                    item->unk5C = 0;
                    pos5 = (item->side == 0) ? lbl_1_data_260[item->tblNo] : lbl_1_data_308[item->tblNo];
                    PSVECSubtract(&pos5, &item->p1, &vec5);
                    item->state = 2;
                    fn_1_4378(item, &pos5, &vec5, frandmod(60) + 30);
                    if (lbl_1_bss_5C[1].seId != -1) {
                        HuAudFXStop(lbl_1_bss_5C[1].seId);
                    }
                } else {
                    item->unk5C++;
                }
                break;
            case 2:
                if (item->time < item->maxTime) {
                    fn_1_44A0(item);
                } else {
                    Hu3DModelAttrSet(item->mdlId, HU3D_ATTR_DISPOFF);
                    fn_1_4378(item, &item->p1, &item->t1, 0);
                    item->state = 0;
                }
                break;
            case 0:
                if (game->state == 4 || game->state == 3) {
                    PSVECSubtract(&lbl_1_bss_104[frandmod(185)], &item->p1, &vec6);
                    Hu3DModelAttrReset(item->mdlId, HU3D_ATTR_DISPOFF);
                    fn_1_4378(item, &lbl_1_bss_104[frandmod(185)], &vec6, frandmod(60) + 30);
                    item->t0 = vec6;
                    item->state = 1;
                }
                break;
            case 4:
                if (lbl_1_bss_58 == 7 && lbl_1_bss_4 == 60) {
                    Hu3DModelAttrReset(item->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelScaleSet(item->mdlId, 0.9f, 0.9f, 0.9f);
                }
                if (item->time < item->maxTime) {
                    if (lbl_1_bss_58 >= 7) {
                        fn_1_44A0(item);
                    }
                } else {
                    time = frandmod(12) + 12;
                    Hu3DModelPosGet(((HU3D_MODELID *)lbl_1_bss_9C8->data)[3], &pos7);
                    pos7.y += 50.0f + (float)(200.0 * (frandf() - 0.5));
                    PSVECSubtract(&pos7, &item->p1, &vec7);
                    fn_1_4378(item, &pos7, &vec7, time);
                }
                break;
        }
    }
}

void fn_1_5FAC(void)
{
    lbl_1_bss_100 = omAddObjEx(lbl_1_bss_F8, 104, 0, 0, 3, fn_1_460C);
    lbl_1_bss_100->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M710_FISH) * 185, HU_MEMNUM_OVL);
}

HuVecF lbl_1_bss_104[185];
HuVecF lbl_1_bss_9DC[10];
OMOBJ *lbl_1_bss_100;
OMOBJ *lbl_1_bss_A54;
