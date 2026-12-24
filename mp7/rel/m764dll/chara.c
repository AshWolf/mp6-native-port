/* The original passes an s32 charNo to CharFXPlay with no extsh. */
#define CharFXPlay CharFXPlay_s16
#include "REL/m764dll.h"
#undef CharFXPlay

typedef struct M764_AREA_s {
    HuVecF min;
    HuVecF max;
    s16 dirX;
    s16 dirY;
} M764_AREA;

M764_AREA lbl_1_data_138[13] = {
    { { -675.0f, -675.0f, 0.0f }, { 675.0f, 652.5f, 0.0f }, 0, 1 },
    { { -675.0f, 555.0f, 0.0f }, { 675.0f, 892.5f, 0.0f }, 2, 0 },
    { { 120.0f, 555.0f, 0.0f }, { 675.0f, 1207.5f, 0.0f }, 0, 1 },
    { { -675.0f, 1132.5f, 0.0f }, { 675.0f, 1567.5f, 0.0f }, -1, 0 },
    { { -675.0f, 1132.5f, 0.0f }, { -120.0f, 1834.2856f, 0.0f }, 0, 1 },
    { { -675.0f, 1807.5f, 0.0f }, { -60.0f, 2194.2856f, 0.0f }, 2, 0 },
    { { -240.0f, 1807.5f, 0.0f }, { 240.0f, 2340.0f, 0.0f }, 0, 1 },
    { { -675.0f, 2314.2856f, 0.0f }, { 0.0f, 2700.0f, 0.0f }, -2, 1 },
    { { 0.0f, 2314.2856f, 0.0f }, { 675.0f, 2700.0f, 0.0f }, 2, 1 },
    { { -675.0f, 2700.0f, 0.0f }, { 0.0f, 2965.7144f, 0.0f }, 3, 1 },
    { { 0.0f, 2700.0f, 0.0f }, { 675.0f, 2965.7144f, 0.0f }, -3, 1 },
    { { -240.0f, 2820.0f, 0.0f }, { 240.0f, 3495.0f, 0.0f }, 0, 2 },
    { { -675.0f, 3255.0f, 0.0f }, { 675.0f, 4050.0f, 0.0f }, 0, 1 },
};

s32 fn_1_6AA8(M764_PLAYER *player)
{
    switch (player->unk6) {
        case 0:
            omVibrate(player->unk10, 30, 20, 0);
            CharFXPlay(player->charNo, 0x1FE);
            player->motNoNext = 7;
            player->motLoop = 1;
            player->unk50 = sqrtf(1200.0f);
            player->unk6C = 1;
            player->unk6++;
            player->unkC = 0;
        case 1:
            player->unk50 -= 1.5f;
            player->unk34.y += player->unk50;
            player->unk34.z += 5.0f;
            if (player->unkC >= 120) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNoNext = 0;
                player->motLoop = 1;
                return 1;
            }
    }
    player->unkC++;
    return 0;
}

s32 fn_1_6CAC(M764_PLAYER *player)
{
    switch (player->unk6) {
        case 0:
            omVibrate(player->unk10, 30, 20, 0);
            CharFXPlay(player->charNo, 0x1FE);
            player->motNoNext = 4;
            player->motLoop = 1;
            player->unk50 = sqrtf(1200.0f);
            player->unk6C = 1;
            player->unk6++;
            player->unkC = 0;
        case 1:
            player->unk50 -= 1.5f;
            player->unk34.y += player->unk50;
            player->unk34.z += 5.0f;
            if (player->unkC >= 120) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNoNext = 0;
                player->motLoop = 1;
                return 1;
            }
    }
    player->unkC++;
    return 0;
}

void fn_1_6EB0(M764_PAD *pad, s32 no, M764_PLAYER *player)
{
    memset(pad, 0, sizeof(M764_PAD));
    pad->player = player;
    pad->padNo = GwPlayerConf[no].padNo;
    fn_1_7218(&pad->com, pad);
}

void fn_1_6F20(M764_PAD *pad)
{
    fn_1_7310(&pad->com);
    memset(pad, 0, sizeof(M764_PAD));
}

void fn_1_6F60(M764_PAD *pad)
{
    if (pad->com.type) {
        fn_1_7340(&pad->com);
    }
    else {
        pad->btn = HuPadBtn[pad->padNo];
        pad->btnDown = HuPadBtnDown[pad->padNo];
        pad->btnRep = HuPadBtnRep[pad->padNo];
        pad->stkX = HuPadStkX[pad->padNo];
        pad->stkX = (((pad->stkX >= 0) ? pad->stkX : -pad->stkX) < 10) ? 0 : pad->stkX;
        pad->stkY = HuPadStkY[pad->padNo];
        pad->stkY = (((pad->stkY >= 0) ? pad->stkY : -pad->stkY) < 10) ? 0 : pad->stkY;
        pad->subStkX = HuPadSubStkX[pad->padNo];
        pad->subStkY = HuPadSubStkY[pad->padNo];
        pad->trigL = HuPadTrigL[pad->padNo];
        pad->trigR = HuPadTrigR[pad->padNo];
        pad->dStk = HuPadDStk[pad->padNo];
        pad->dStkDown = HuPadDStkDown[pad->padNo];
    }
}

#pragma auto_inline on
s32 fn_1_714C(HuVecF *pos, s32 first)
{
    s32 result = -1;
    s32 i;
    for (i = 0; i < 13; i++) {
        if (pos->x >= lbl_1_data_138[i].min.x && pos->x < lbl_1_data_138[i].max.x && pos->y >= lbl_1_data_138[i].min.y && pos->y < lbl_1_data_138[i].max.y) {
            result = i;
            if (first) {
                break;
            }
        }
    }
    return result;
}
#pragma auto_inline reset

void fn_1_7218(M764_COM *com, M764_PAD *pad)
{
    M764_PAD *pad2 = pad;
    M764_PLAYER *player = pad2->player;
    memset(com, 0, sizeof(M764_COM));
    com->pad = pad;
    com->type = GwPlayerConf[player->unk10].type;
    com->dif = (GwPlayerConf[player->unk10].comDif == 3) ? 0 : (GwPlayerConf[player->unk10].comDif == 2) ? 1 : (GwPlayerConf[player->unk10].comDif == 1) ? 2 : 3;
}

void fn_1_7310(M764_COM *com)
{
    memset(com, 0, sizeof(M764_COM));
}

void fn_1_7340(M764_COM *com)
{
    M764_PAD *pad = com->pad;
    M764_PLAYER *player = pad->player;
    M764_WORK *work = player->work;
    M764_EFFECT *effect = &work->effect;
    M764_PLAYER *hit;
    s32 area;
    float rate;
    float x;
    float y;
    HuVecF dir;
    HuVecF pos;
    HuVecF move;
    HuVecF out;

    x = y = 0.0f;
    pad->btnDown = 0;
    move = (HuVecF) { 0.0f, 0.0f, 0.0f };
    dir = move;
    if (player->unk34.y < effect->unk18 - (75.0f * player->unk30) && com->wait == 0) {
        com->wait = (com->dif == 0) ? 40 : ((com->dif == 1) ? 30 : ((com->dif == 3) ? 10 : 20));
        com->wait += frand() % 20;
    }
    if ((hit = player->hitPlayer) != 0) {
        if (fn_1_714C(&player->unk34, 1) > fn_1_714C(&hit->unk34, 1)
            || (fn_1_714C(&player->unk34, 1) == fn_1_714C(&hit->unk34, 1) && player->unk34.y >= hit->unk34.y)) {
            hit->pad.com.wait = 0;
            com->wait = (frand() % 20) + 40;
        }
    }
    pos = player->unk34;
    pos.y += 75.0f;
    if (com->wait) {
        area = fn_1_714C(&player->unk34, 1);
        if (area >= 0) {
            dir.x += lbl_1_data_138[area].dirX;
            dir.y += lbl_1_data_138[area].dirY;
            if (area == 6) {
                dir.x += (player->unk10 & 1) ? -0.5f : 0.5f;
            }
        }
        else {
            dir.x += (player->unk34.x < 0.0f) ? 1.0f : -1.0f;
        }
        area = fn_1_714C(&player->unk34, 0);
        if (area >= 0) {
            dir.x += lbl_1_data_138[area].dirX;
            dir.y += lbl_1_data_138[area].dirY;
        }
        else {
            dir.x += (player->unk34.x < 0.0f) ? 1.0f : -1.0f;
        }
        if (dir.x != 0.0f || dir.y != 0.0f) {
            VECNormalize(&dir, &dir);
            VECAdd(&move, &dir, &move);
        }
        com->wait--;
    }
    if (fn_1_327C(effect, &pos, &out)) {
        rate = (com->dif == 0) ? 1.0f : ((com->dif == 1) ? 0.75f : ((com->dif == 3) ? 0.45f : 0.55f));
        move.x = (move.x * (1.0f - rate)) + (out.x * rate);
        move.y = (move.y * (1.0f - rate)) + (out.y * rate);
        move.z = (move.z * (1.0f - rate)) + (out.z * rate);
    }
    x = move.x;
    y = move.y;
    com->stkX += 0.2f * (x - com->stkX);
    com->stkY += 0.2f * (y - com->stkY);
    com->stkX = (com->stkX > 1.0f) ? 1.0f : ((com->stkX < -1.0f) ? -1.0f : com->stkX);
    com->stkY = (com->stkY > 1.0f) ? 1.0f : ((com->stkY < -1.0f) ? -1.0f : com->stkY);
    pad->stkX = 56.0f * com->stkX;
    pad->stkY = 56.0f * com->stkY;
}
