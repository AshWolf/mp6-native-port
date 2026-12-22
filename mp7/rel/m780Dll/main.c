#include "REL/m780Dll.h"
#include "math.h"
#include "game/flag.h"
#include "game/mg/seqman.h"
#include "game/mg/score.h"
#include "game/gamemes.h"
#include "game/charman.h"
#include "game/wipe.h"
#include "game/gamework.h"

typedef struct M780_SOUND_s {
    s32 num; // 0x00
    float x[8]; // 0x04
    float z[8]; // 0x24
    s32 seNo; // 0x44
} M780_SOUND; // Size 0x48

void fn_1_5CA8(s16 mode, s16 frameNo);
void fn_1_5CC8(s16 mode, s16 frameNo);
void fn_1_5EE4(s16 mode, s16 frameNo);
void fn_1_5F24(s16 mode, s16 frameNo);
void fn_1_5F28(s16 mode, s16 frameNo);
void fn_1_5F68(s16 mode, s16 frameNo);
void fn_1_5F6C(s16 mode, s16 frameNo);
void fn_1_5F70(s16 mode, s16 frameNo);
void fn_1_5FA0(s16 mode, s16 frameNo);

const float lbl_1_rodata_10[3] = { 20.0f, 30.0f, 40.0f };
const float lbl_1_rodata_1C[4] = { 20.0f, 15.0f, 10.0f, 5.0f };
const float lbl_1_rodata_2C[3] = { 10.0f, 20.0f / 3.0f, 5.0f };

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_5CA8, fn_1_5CC8, fn_1_5EE4, fn_1_5F24, fn_1_5F28, fn_1_5F68, fn_1_5F6C, fn_1_5F70, fn_1_5FA0 };
s32 lbl_1_data_28[8] = { 0 };
HuVecF lbl_1_data_48 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_54 = { -0.1f, -1.0f, -0.4f };
u32 lbl_1_data_60[12] = {
    DATA_MAKE_NUM(0xAF, 0), DATA_MAKE_NUM(0x4E, 0), DATA_MAKE_NUM(0xE0, 0), DATA_MAKE_NUM(0x10C, 0),
    DATA_MAKE_NUM(0x104, 0), DATA_MAKE_NUM(0x23, 0), DATA_MAKE_NUM(0xFD, 0), DATA_MAKE_NUM(0x47, 0),
    DATA_MAKE_NUM(0xED, 0), DATA_MAKE_NUM(0x40, 0), DATA_MAKE_NUM(0x1C, 0), DATA_MAKE_NUM(0x39, 0),
};
u32 lbl_1_data_90[12] = {
    DATA_MAKE_NUM(0x9E, 0x00), DATA_MAKE_NUM(0x9E, 0x01), DATA_MAKE_NUM(0x9E, 0x02), DATA_MAKE_NUM(0x9E, 0x03),
    DATA_MAKE_NUM(0x9E, 0x04), DATA_MAKE_NUM(0x9E, 0x05), DATA_MAKE_NUM(0x9E, 0x06), DATA_MAKE_NUM(0x9E, 0x07),
    DATA_MAKE_NUM(0x9E, 0x08), DATA_MAKE_NUM(0x9E, 0x09), DATA_MAKE_NUM(0x9E, 0x0A), DATA_MAKE_NUM(0x9E, 0x0B),
};
HuVecF lbl_1_data_C0[8] = {
    { -700.0f, 0.0f, 0.0f },
    { -500.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
    { 500.0f, 0.0f, 0.0f },
    { 700.0f, 0.0f, 0.0f },
};

#define M780_MOT(dir) { DATA_MAKE_NUM(dir, 0x00), DATA_MAKE_NUM(dir, 0x06), DATA_MAKE_NUM(dir - 6, 0x31) }

u32 lbl_1_data_120[12][3] = {
    M780_MOT(0xB0),
    M780_MOT(0x4F),
    M780_MOT(0xE1),
    M780_MOT(0x10D),
    M780_MOT(0x105),
    M780_MOT(0x24),
    M780_MOT(0xFE),
    M780_MOT(0x48),
    M780_MOT(0xEE),
    M780_MOT(0x41),
    M780_MOT(0x1D),
    M780_MOT(0x3A),
};
float lbl_1_data_1B0[4] = { 25.0f, 35.0f, 40.0f, 40.0f };
float lbl_1_data_1C0[4] = { 95.0f, 95.0f, 95.0f, 95.0f };
float lbl_1_data_1D0[8][2] = {
    { 100.0f, 414.0f },
    { 100.0f, 364.0f },
    { 100.0f, 314.0f },
    { 100.0f, 264.0f },
    { 100.0f, 214.0f },
    { 100.0f, 164.0f },
    { 100.0f, 114.0f },
    { 100.0f, 64.0f },
};
char *lbl_1_data_258[8] = {
    "m780_01-charahook",
    "m780_01-charahook",
    "m780_02-charahook",
    "m780_02-charahook",
    "m780_03-charahook",
    "m780_03-charahook",
    "m780_04-charahook",
    "m780_04-charahook",
};
u32 lbl_1_data_278[8] = {
    DATA_MAKE_NUM(0x9E, 0x0C), DATA_MAKE_NUM(0x9E, 0x0C), DATA_MAKE_NUM(0x9E, 0x11), DATA_MAKE_NUM(0x9E, 0x11),
    DATA_MAKE_NUM(0x9E, 0x16), DATA_MAKE_NUM(0x9E, 0x16), DATA_MAKE_NUM(0x9E, 0x1B), DATA_MAKE_NUM(0x9E, 0x1B),
};

#define M780_HOOKMOT(n) { DATA_MAKE_NUM(0x9E, n), DATA_MAKE_NUM(0x9E, n + 1), DATA_MAKE_NUM(0x9E, n + 2), DATA_MAKE_NUM(0x9E, n + 3) }

u32 lbl_1_data_298[8][4] = {
    M780_HOOKMOT(0x0D),
    M780_HOOKMOT(0x0D),
    M780_HOOKMOT(0x12),
    M780_HOOKMOT(0x12),
    M780_HOOKMOT(0x17),
    M780_HOOKMOT(0x17),
    M780_HOOKMOT(0x1C),
    M780_HOOKMOT(0x1C),
};
M780_RAIN lbl_1_data_318[5] = {
    { { -900.0f, 0.0f, 0.0f }, { 900.0f, 3000.0f, 10000.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 750, NULL, 5000.0f, 32, 1 },
    { { 1000.0f, -850.0f, -2500.0f }, { 3000.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 500, NULL, 5000.0f, 32, 1 },
    { { -1000.0f, -850.0f, 10000.0f }, { 1000.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 250, NULL, 5000.0f, 32, 1 },
    { { -900.0f, 0.0f, -2500.0f }, { 900.0f, 3000.0f, 0.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 750, NULL, 5000.0f, 32, 0 },
    { { -1200.0f, -850.0f, -2500.0f }, { -900.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 250, NULL, 5000.0f, 32, 0 },
};
M780_RAIN lbl_1_data_444[5] = {
    { { -900.0f, 0.0f, 0.0f }, { 900.0f, 3000.0f, 10000.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 750, NULL, 800.0f, 128, 0 },
    { { 1000.0f, -850.0f, -2500.0f }, { 3000.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 500, NULL, 800.0f, 128, 0 },
    { { -1000.0f, -850.0f, 10000.0f }, { 1000.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 250, NULL, 800.0f, 128, 0 },
    { { -900.0f, 0.0f, -2500.0f }, { 900.0f, 3000.0f, 0.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 750, NULL, 800.0f, 128, 0 },
    { { -1200.0f, -850.0f, -2500.0f }, { -900.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 250, NULL, 800.0f, 128, 0 },
};
u8 lbl_1_data_570[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
OM_CAMERA_VIEW lbl_1_data_578[8] = {
    { { 820.0f, -219.0f, 3896.0f }, { -38.0f, -47.0f, 0.0f }, 29000.0f },
    { { 544.64325f, -835.71533f, 9337.123f }, { -38.72727f, -44.88623f, 0.0f }, 7450.0f },
    { { 185.0f, 1700.0f, -1713.0f }, { -28.0f, -35.0f, 0.0f }, 5000.0f },
    { { 800.0f, -800.0f, -1300.0f }, { -42.0f, -35.0f, 0.0f }, 7150.0f },
    { { 800.0f, -800.0f, 10000.0f }, { -42.0f, -90.0f, 0.0f }, 7150.0f },
    { { 800.0f, -800.0f, 0.0f }, { -42.0f, -90.0f, 0.0f }, 7000.0f },
    { { 800.0f, -800.0f, 10000.0f }, { -42.0f, -90.0f, 0.0f }, 7000.0f },
    { { 0.0f, 0.0f, 10000.0f }, { 0.0f, 0.0f, 0.0f }, 7200.0f },
};
s32 lbl_1_data_658 = 250;

s32 lbl_1_bss_374;
OMOBJMAN *lbl_1_bss_370;
OMOBJ *lbl_1_bss_368[2];
OMOBJ *lbl_1_bss_364;
OMOBJ *lbl_1_bss_344[8];
OMOBJ *lbl_1_bss_324[8];
OMOBJ *lbl_1_bss_320;
s32 lbl_1_bss_31C;
s32 lbl_1_bss_318;
s32 lbl_1_bss_314;
s32 lbl_1_bss_310;
s32 lbl_1_bss_2F0[8];
float lbl_1_bss_2D0[8];
s32 lbl_1_bss_2CC;
M780_SOUND lbl_1_bss_44[9];
OMOBJ *lbl_1_bss_40;
s32 lbl_1_bss_3C;
HuVecF lbl_1_bss_30;
HuVecF lbl_1_bss_24;
HuVecF lbl_1_bss_18;
u8 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_4[2];
s32 lbl_1_bss_0;

void fn_1_0(HuVecF *pos)
{
    lbl_1_bss_30.x = pos->x;
    lbl_1_bss_30.y = pos->y;
    lbl_1_bss_30.z = pos->z;
}

void fn_1_34(HuVecF *up)
{
    lbl_1_bss_24.x = up->x;
    lbl_1_bss_24.y = up->y;
    lbl_1_bss_24.z = up->z;
}

void fn_1_68(HuVecF *target)
{
    lbl_1_bss_18.x = target->x;
    lbl_1_bss_18.y = target->y;
    lbl_1_bss_18.z = target->z;
}

void fn_1_9C(void)
{
    Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
}

void fn_1_D4(HuVecF *pos)
{
    lbl_1_bss_30.x = pos->x;
    lbl_1_bss_30.y = pos->y;
    lbl_1_bss_30.z = pos->z;
    lbl_1_bss_18.x = pos->x;
    lbl_1_bss_18.y = -100.0f;
    lbl_1_bss_18.z = pos->z - 150.0;
    Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
}

void fn_1_194(s32 *data, s32 a, s32 b)
{
    s32 temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

void fn_1_1C8(float *data, s32 a, s32 b)
{
    float temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

void fn_1_204(s32 *idx, float *key, s32 num)
{
    s32 pivot = num > 0 ? rand8() % num : 0;
    s32 last;
    s32 i;

    if (num <= 1) {
        return;
    }
    fn_1_194(idx, 0, pivot);
    fn_1_1C8(key, 0, pivot);
    last = 0;
    for (i = 1; i < num; i++) {
        if (key[i] < key[0]) {
            last++;
            fn_1_194(idx, last, i);
            fn_1_1C8(key, last, i);
        }
    }
    fn_1_194(idx, 0, last);
    fn_1_1C8(key, 0, last);
    fn_1_204(idx, key, last);
    fn_1_204(idx + last + 1, key + last + 1, num - last - 1);
}

void fn_1_598(void)
{
    float stkX = HuPadStkXf[0];
    float stkY = HuPadStkYf[0];
    float subStkX = HuPadSubStkXf[0];
    float subStkY = HuPadSubStkYf[0];

    if ((HuPadBtn[0] & PAD_BUTTON_LEFT) || (HuPadBtn[0] & PAD_BUTTON_RIGHT)) {
        stkX = ((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0);
    }
    Center.x += 25.0 * stkX * cos(M_PI * CRot.y / 180.0);
    Center.y += 25.0 * stkY;
    Center.z += 25.0 * -stkX * sin(M_PI * CRot.y / 180.0);
    CZoom += 25.0 * (-((HuPadBtn[0] & PAD_BUTTON_UP) != 0) + ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CRot.x += -subStkY;
    CRot.y += subStkX;
}

void fn_1_864(s32 no)
{
    CZoom = lbl_1_data_578[no].zoom;
    Center.x = lbl_1_data_578[no].center.x;
    Center.y = lbl_1_data_578[no].center.y;
    Center.z = lbl_1_data_578[no].center.z;
    CRot.x = lbl_1_data_578[no].rot.x;
    CRot.y = lbl_1_data_578[no].rot.y;
    CRot.z = lbl_1_data_578[no].rot.z;
}

void fn_1_948(s32 no)
{
    omCameraViewMove(&lbl_1_data_578[no], 60, 3);
}

void fn_1_988(void)
{
}

void fn_1_98C(OMOBJ *obj)
{
    s32 i;
    s32 seNo;
    s16 pan;

    for (i = 0; i < 9; i++) {
        s32 seTbl[9] = { 0x78D, 0x78E, 0x78F, 0x791, 0x792, 0x13, 0x17, 0x14, 0x793 };
        if (lbl_1_bss_44[i].num > 8) {
            lbl_1_bss_44[i].num = 8;
        }
        if (lbl_1_bss_44[i].num > 0) {
            if (seTbl[i] != -1) {
                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_44[i].seNo = seNo;
                if (i == 3 || i == 4) {
                    HuVecF pos = { 0.0f, 0.0f, 0.0f };
                    HuVecF pos2d;
                    pos.x = lbl_1_bss_44[i].x[lbl_1_bss_44[i].num - 1];
                    pos.z = lbl_1_bss_44[i].z[lbl_1_bss_44[i].num - 1];
                    Hu3D3Dto2D(&pos, 1, &pos2d);
                    pan = 64.0f + 63.0f * (0.25f * (2.0f * (pos2d.x / 576.0f) - 1.0f)) + 0.5;
                    HuAudFXPanning(seNo, pan);
                }
            }
            lbl_1_bss_44[i].num--;
        }
    }
}

void fn_1_CF0(OMOBJ *obj);
void fn_1_ED8(OMOBJ *obj);

void fn_1_C08(OMOBJ *obj)
{
    fn_1_864(0);
    lbl_1_bss_318 = 0;
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    obj->objFunc = fn_1_CF0;
}

typedef struct M780_PLAYER_s {
    s32 no; // 0x00
    s32 partner; // 0x04
    s32 charNo; // 0x08
    s32 team; // 0x0C
    s32 padNo; // 0x10
    s32 btn; // 0x14
    s16 mdlId; // 0x18
    s16 charMdl; // 0x1A
    s16 mot[3]; // 0x1C
    s16 curMot; // 0x22
    s16 hookNo; // 0x24
    s32 unk28; // 0x28
    HuVecF pos; // 0x2C
    u8 unk38[0x60 - 0x38];
    HuVecF rot; // 0x60
    float score; // 0x6C
    s16 scoreBox; // 0x70
    MGSCORE *score1; // 0x74
    MGSCORE *score2; // 0x78
    u8 unk7C[0xA0 - 0x7C];
    s32 com; // 0xA0
    s32 comDif; // 0xA4
    float unkA8; // 0xA8
    float unkAC; // 0xAC
    float unkB0; // 0xB0
    s32 unkB4; // 0xB4
    s32 unkB8; // 0xB8
} M780_PLAYER; // Size 0xBC

typedef struct M780_HOOK_s {
    s16 mdlId; // 0x00
    s16 *mot; // 0x04
    s16 motNo; // 0x08
    char *name; // 0x0C
    s16 player; // 0x10
    u8 unk12[6];
    HuVecF pos; // 0x18
    HuVecF unk24; // 0x24
    u8 unk30[0x48 - 0x30];
    HuVecF rot; // 0x48
    u8 unk54[4];
    s16 parman; // 0x58
    s16 mdlId2; // 0x5A
    u8 unk5C[0x80 - 0x5C];
} M780_HOOK; // Size 0x80

typedef struct M780_CAMWORK_s {
    OM_CAMERA_VIEW view; // 0x00
    u8 unk1C; // 0x1C
    s32 unk20; // 0x20
    u8 unk24; // 0x24
    float unk28; // 0x28
    float unk2C; // 0x2C
} M780_CAMWORK; // Size 0x30

#define M780_SE_ADD(n, px, pz)                                     \
    if (lbl_1_bss_44[n].num < 8) {                                 \
        lbl_1_bss_44[n].x[lbl_1_bss_44[n].num] = px;               \
        lbl_1_bss_44[n].z[lbl_1_bss_44[n].num] = pz;               \
        lbl_1_bss_44[n].num++;                                     \
    }

void fn_1_CF0(OMOBJ *obj)
{
    M780_HOOK *h[8];
    M780_PLAYER *p[8];
    s32 i;
    M780_CAMWORK *work = lbl_1_bss_364->data;

    for (i = 0; i < 8; i++) {
        p[i] = lbl_1_bss_344[i]->data;
        h[i] = lbl_1_bss_324[p[i]->hookNo]->data;
    }
    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_31C == 5) {
        work->unk28 = -1.0f;
        work->unk2C = -1.0f;
        for (i = 0; i < 8; i++) {
            if (p[i]->unkB4 == 0) {
                work->unk28 = (work->unk28 < h[i]->pos.z) ? h[i]->pos.z : work->unk28;
                work->unk2C = (work->unk2C < h[i]->unk24.z) ? h[i]->unk24.z : work->unk2C;
            }
        }
        if (lbl_1_bss_318 == 8) {
            MgSeqModeNext();
            obj->objFunc = fn_1_ED8;
        }
    }
}

void fn_1_ED8(OMOBJ *obj)
{
    M780_PLAYER *p[8];
    M780_HOOK *h[8];
    s32 i;
    s32 j;
    s32 team;
    HSF_MATERIAL *mat;
    s32 matNum;
    void *rain;

    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    for (i = 0; i < 8; i++) {
        p[i] = lbl_1_bss_344[i]->data;
        h[i] = lbl_1_bss_324[p[i]->hookNo]->data;
        if (p[i]->unkB8) {
            mat = Hu3DData[p[i]->charMdl].hsf->material;
            matNum = Hu3DData[p[i]->charMdl].hsf->materialNum;
            for (j = 0; j < matNum; j++, mat++) {
                mat->color[0] = 0xC0;
                mat->color[1] = 0xC0;
                mat->color[2] = 0;
                mat->litColor[0] = 0x40;
                mat->litColor[1] = 0x40;
                mat->litColor[2] = 0;
                mat->shadowColor[0] = 0x10;
                mat->shadowColor[1] = 0x10;
                mat->shadowColor[2] = 0;
            }
        }
    }
    rain = lbl_1_bss_320->data;
    if (lbl_1_bss_31C == 7) {
        if (lbl_1_bss_314 == 8) {
            if (lbl_1_bss_0 == 0) {
                MgSeqModeNext();
                MgSeqWinSet(-1, -1, -1, -1);
            }
        } else if (lbl_1_bss_0 == 0) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            switch (lbl_1_bss_3C) {
                case 1:
                    if (lbl_1_bss_44[1].seNo != -1) {
                        HuAudFXFadeOut(lbl_1_bss_44[1].seNo, 1000);
                    }
                    break;
                case 2:
                    if (lbl_1_bss_44[2].seNo != -1) {
                        HuAudFXFadeOut(lbl_1_bss_44[2].seNo, 1000);
                    }
                    break;
            }
        } else if (lbl_1_bss_0 == 60) {
            for (i = 0; i < 8; i++) {
                Hu3DModelPosSetV(p[i]->charMdl, &h[i]->pos);
                p[i]->rot.y = -90.0f;
                Hu3DModelRotSetV(p[i]->charMdl, &p[i]->rot);
                Hu3DModelAttrReset(p[i]->charMdl, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(p[i]->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(h[i]->mdlId, HU3D_ATTR_DISPOFF);
                MgScoreBoxDispSet(p[i]->scoreBox, TRUE);
                if (p[i]->unkB8) {
                    MgScoreBoxTPLvlSet(p[i]->scoreBox, 0.35f);
                }
                lbl_1_bss_2D0[i] = floor(100.0 * (0.005 + p[i]->score));
                p[i]->score = lbl_1_bss_2D0[i] / 100.0;
                lbl_1_bss_2F0[i] = p[i]->no;
            }
            fn_1_204(&lbl_1_bss_2F0[0], &lbl_1_bss_2D0[0], 8);
            CZoom = lbl_1_data_578[5].zoom;
            Center.x = lbl_1_data_578[5].center.x;
            Center.y = lbl_1_data_578[5].center.y;
            Center.z = lbl_1_data_578[5].center.z;
            CRot.x = lbl_1_data_578[5].rot.x;
            CRot.y = lbl_1_data_578[5].rot.y;
            CRot.z = lbl_1_data_578[5].rot.z;
        } else if (lbl_1_bss_0 == 120) {
            float min = 10100.0f;
            for (i = 0; i < 8; i++) {
                if (min > lbl_1_bss_2D0[i]) {
                    min = lbl_1_bss_2D0[i];
                }
            }
            for (i = 0; i < 8; i++) {
                if (10100.0 != min && min == lbl_1_bss_2D0[i] && !lbl_1_data_28[p[lbl_1_bss_2F0[i]]->no]) {
                    lbl_1_data_28[p[lbl_1_bss_2F0[i]]->no] = 1;
                    if (lbl_1_bss_374) {
                        lbl_1_data_28[p[lbl_1_bss_2F0[i]]->partner] = 1;
                        lbl_1_bss_310 += 2;
                    } else {
                        lbl_1_bss_310++;
                    }
                }
            }
            WipeCreate(WIPE_MODE_IN, 5, 60);
        } else if (lbl_1_bss_0 == 180) {
            MgSeqModeChangeOff();
            M780_SE_ADD(5, 0.0f, 0.0f);
            if (lbl_1_bss_314 != 8) {
                float z = 1.0 + p[lbl_1_bss_2F0[0]]->pos.z;
                lbl_1_data_658 = lbl_1_data_658 * (1.0 - (lbl_1_data_578[6].center.z - z) / lbl_1_data_578[6].center.z);
                if (lbl_1_data_658 < 60) {
                    lbl_1_data_658 = 60;
                }
                lbl_1_data_578[6].center.z = z;
            }
            omCameraViewMove(&lbl_1_data_578[6], lbl_1_data_658, 0);
        } else if (lbl_1_bss_0 > 180 && lbl_1_bss_0 <= lbl_1_data_658 + 180) {
            u8 mask = 0;
            for (i = 0; i < 8; i++) {
                if (100.0 * (100.0 - p[i]->score) <= Center.z && p[i]->score < 101.0) {
                    HuVecF pos = p[i]->pos;
                    pos.y += CharModelHeightGet(p[i]->charNo);
                    Hu3D3Dto2D(&pos, 1, &pos);
                    MgScorePosSet(p[i]->score2, pos.x, pos.y);
                    MgScoreValueSet(p[i]->score2, (p[i]->score > 99.99) ? 99.99 : p[i]->score);
                    MgScoreDispOn(p[i]->score2);
                    MgScoreValueSet(p[i]->score1, (p[i]->score > 99.99) ? 99.99 : p[i]->score);
                    MgScoreDispOn(p[i]->score1);
                    if (lbl_1_bss_2F0[0] != p[i]->no) {
                        mask |= 1 << i;
                    } else {
                        lbl_1_bss_C = 1;
                    }
                } else if (!p[i]->unkB8) {
                    MgScoreValueSet(p[i]->score1, (100.0 - Center.z / 100.0f > 99.99) ? 99.99 : 100.0 - Center.z / 100.0f);
                    MgScoreDispOn(p[i]->score1);
                }
            }
            if (mask != lbl_1_bss_14) {
                M780_SE_ADD(6, 0.0f, 0.0f);
                lbl_1_bss_14 = mask;
            }
            if (lbl_1_bss_C && !lbl_1_bss_10) {
                M780_SE_ADD(7, 0.0f, 0.0f);
                if (lbl_1_bss_44[5].seNo != -1) {
                    HuAudFXStop(lbl_1_bss_44[5].seNo);
                }
                lbl_1_bss_10 = 1;
            }
        } else if (lbl_1_bss_0 == lbl_1_data_658 + 210) {
            for (i = 0; i < 8; i++) {
                M780_PLAYER *player = lbl_1_bss_344[i]->data;
                M780_HOOK *hook = lbl_1_bss_324[player->hookNo]->data;
                s32 vol = -1;
                HuVecF pos;
                HuVecF pos2d;
                float x;
                s16 pan;
                Hu3DModelPosGet(hook->mdlId, &pos);
                Hu3D3Dto2D(&pos, 1, &pos2d);
                x = pos2d.x;
                vol = (x < 0.0f || x > 576.0f) ? 88 : -1;
                pan = 64.0f + 63.0f * (0.25f * (2.0f * (x / 576.0f) - 1.0f)) + 0.5;
                CharModelVoicePanSet(player->charNo, pan);
                if (vol != -1) {
                    CharModelVoiceVolSet(player->charNo, vol);
                }
            }
            MgSeqModeChangeOn();
            if (lbl_1_bss_0 < 240) {
                MgSeqModeNext();
            }
            if (lbl_1_bss_310 == 8 || lbl_1_bss_310 == 0) {
                MgSeqWinSet(-1, -1, -1, -1);
                for (i = 0; i < 8; i++) {
                    CharMotionShiftSet(p[i]->charNo, p[i]->mot[2], 0.0f, 4.0f, 0);
                    p[i]->curMot = p[i]->mot[2];
                }
            } else if (lbl_1_bss_374) {
                s16 num = 0;
                s16 winner[7];
                for (i = 0; i < 8; i++) {
                    if (lbl_1_data_28[p[i]->no]) {
                        CharMotionShiftSet(p[i]->charNo, p[i]->mot[1], 0.0f, 4.0f, 0);
                        p[i]->curMot = p[i]->mot[1];
                        {
                            s32 playerNo = p[i]->no;
                            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                                GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                            }
                        }
                    } else {
                        CharMotionShiftSet(p[i]->charNo, p[i]->mot[2], 0.0f, 4.0f, 0);
                        p[i]->curMot = p[i]->mot[2];
                    }
                }
                for (team = 0; team < 4; team++) {
                    for (i = 0; i < 8; i++) {
                        if (team == p[i]->team) {
                            if (lbl_1_data_28[p[i]->no]) {
                                if (p[i]->no < p[i]->partner) {
                                    winner[num++] = p[i]->charNo;
                                    winner[num++] = p[p[i]->partner]->charNo;
                                } else {
                                    winner[num++] = p[p[i]->partner]->charNo;
                                    winner[num++] = p[i]->charNo;
                                }
                            }
                            break;
                        }
                    }
                }
                switch (num) {
                    case 2:
                        MgSeq8PWinSet(winner[0], winner[1], -1, -1, -1, -1, -1, -1);
                        break;
                    case 4:
                        MgSeq8PWinSet(winner[0], winner[1], winner[2], winner[3], -1, -1, -1, -1);
                        break;
                    case 6:
                        MgSeq8PWinSet(winner[0], winner[1], winner[2], winner[3], winner[4], winner[5], -1, -1);
                        break;
                }
            } else {
                s16 winner[7] = { -1, -1, -1, -1, -1, -1, -1 };
                s16 num = 0;
                for (i = 0; i < 8; i++) {
                    if (lbl_1_data_28[p[i]->no]) {
                        CharMotionShiftSet(p[i]->charNo, p[i]->mot[1], 0.0f, 4.0f, 0);
                        p[i]->curMot = p[i]->mot[1];
                        {
                            s32 playerNo = p[i]->no;
                            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                                GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                            }
                        }
                    } else {
                        CharMotionShiftSet(p[i]->charNo, p[i]->mot[2], 0.0f, 4.0f, 0);
                        p[i]->curMot = p[i]->mot[2];
                    }
                }
                for (team = 0; team < 4; team++) {
                    for (i = 0; i < 8; i++) {
                        if (team == p[i]->team && lbl_1_data_28[i]) {
                            winner[num++] = p[i]->charNo;
                        }
                    }
                }
                MgSeq8PWinSet(winner[0], winner[1], winner[2], winner[3], winner[4], winner[5], winner[6], -1);
            }
        }
    }
}

static inline float M780ScoreGet(float z)
{
    return 100.0 - z / 100.0f;
}

static inline float M780RandRange(float range)
{
    return range * (frandf() - 0.5);
}

static inline BOOL M780MotionEndCheck(s16 mdlId)
{
    float maxTime = Hu3DMotionMaxTimeGet(mdlId);
    return Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= maxTime;
}

void fn_1_2BD0(OMOBJ *obj);

void fn_1_2484(OMOBJ *obj)
{
    M780_PLAYER *player = obj->data;
    s32 i;
    M780_PLAYER *other;
    HuVecF pos;

    player->unkB4 = 0;
    player->unkB8 = 0;
    player->unk28 = 0;
    player->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_90[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    player->charMdl = CharModelCreate(player->charNo, 16);
    CharEffectLayerSet(7);
    Hu3DModelAttrSet(player->charMdl, HU3D_ATTR_NOCULL);
    for (i = 0; i < 3; i++) {
        player->mot[i] = CharMotionCreate(player->charNo, lbl_1_data_120[player->charNo][i]);
    }
    CharMotionSet(player->charNo, player->mot[0]);
    Hu3DModelAttrSet(player->charMdl, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_344[i]->data;
        if (player->no != other->no && player->team == other->team) {
            player->partner = other->no;
            other->partner = player->no;
            if (player->no < other->no) {
                player->btn = PAD_BUTTON_TRIGGER_L;
                other->btn = PAD_BUTTON_TRIGGER_R;
            } else {
                player->btn = PAD_BUTTON_TRIGGER_R;
                other->btn = PAD_BUTTON_TRIGGER_L;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (player->team == i) {
            if (player->no < player->partner) {
                player->hookNo = player->team * 2;
            } else {
                player->hookNo = player->team * 2 + 1;
            }
            player->pos = lbl_1_data_C0[player->hookNo];
            break;
        }
    }
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    Hu3DModelLayerSet(player->mdlId, 0);
    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(player->mdlId);
    Hu3DModelShadowSet(player->charMdl);
    if (player->com) {
        switch (player->comDif) {
            case 0:
            case 1:
            case 2:
                do {
                    player->unkA8 = 100.0 * frandf();
                } while ((100.0 - lbl_1_rodata_1C[player->comDif] - lbl_1_rodata_10[lbl_1_bss_3C] <= player->unkA8
                             && player->unkA8 <= 100.0 - lbl_1_rodata_1C[player->comDif])
                    || player->unkA8 < lbl_1_data_1B0[player->comDif] || player->unkA8 > lbl_1_data_1C0[player->comDif]);
                player->unkA8 *= 100.0f;
                player->unkAC = 0.0f;
                player->unkB0 = 0.0f;
                break;
            case 3:
                player->unkA8 = 100.0 * (100.0 - lbl_1_rodata_10[lbl_1_bss_3C]);
                player->unkAC = 100.0f * M780RandRange(lbl_1_rodata_10[lbl_1_bss_3C] / 2.0f);
                player->unkB0 = 100.0 * -(9.0 * (lbl_1_rodata_10[lbl_1_bss_3C] / 4.0f) / 10.0);
                break;
        }
    }
    player->score = 100.0f;
    player->scoreBox = MgScoreBoxCreateChar(155, 48, player->charNo);
    MgScoreBoxPosSet(player->scoreBox, lbl_1_data_1D0[player->hookNo][0], lbl_1_data_1D0[player->hookNo][1]);
    MgScoreBoxCharColorSet(player->scoreBox, player->team);
    MgScoreBoxTPLvlSet(player->scoreBox, 1.0f);
    MgScoreBoxDispSet(player->scoreBox, FALSE);
    player->score1 = MgScoreCreate(DATA_MAKE_NUM(0xBA, 0x19), DATA_MAKE_NUM(0xBA, 0x1E), FALSE);
    MgScoreDigitNumSet(player->score1, 4);
    MgScorePosSet(player->score1, lbl_1_data_1D0[player->hookNo][0] - 28.0f, lbl_1_data_1D0[player->hookNo][1]);
    MgScoreSpeedSet(player->score1, 2);
    MgScoreColorSet(player->score1, 255, 216, 21);
    MgScoreValueSet(player->score1, player->score);
    MgScoreDispOff(player->score1);
    player->score2 = MgScoreCreate(DATA_MAKE_NUM(0xBA, 0x1C), DATA_MAKE_NUM(0xBA, 0x20), FALSE);
    MgScoreDigitNumSet(player->score2, 4);
    MgScoreSpeedSet(player->score2, 2);
    MgScoreScaleSet(player->score2, 0.75f, 0.75f);
    MgScoreValueSet(player->score2, player->score);
    MgScoreColorSet(player->score2, 255, 255, 255);
    MgScoreDigitWidthSet(player->score2, 18.0f);
    MgScorePriSet(player->score2, player->hookNo + 0x7FF7);
    MgScoreDispOff(player->score2);
    pos = player->pos;
    pos.y += CharModelHeightGet(player->charNo);
    Hu3D3Dto2D(&pos, 1, &pos);
    MgScorePosSet(player->score2, pos.x, pos.y);
    obj->objFunc = fn_1_2BD0;
}

void fn_1_2BD0(OMOBJ *obj)
{
    M780_PLAYER *player = obj->data;
    M780_HOOK *hook = lbl_1_bss_324[player->hookNo]->data;

    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_31C == 2 && lbl_1_bss_0 == 0) {
        Hu3DModelHookSet(hook->mdlId, hook->name, player->mdlId);
        hook->player = player->hookNo;
        obj->objFunc = NULL;
    }
}

void fn_1_2C90(OMOBJ *obj)
{
}

void fn_1_2EBC(OMOBJ *obj);

void fn_1_2C94(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;
    s32 no = obj->work[0];
    s32 i;

    hook->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_278[no], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(hook->mdlId);
    hook->mot = HuMemDirectMallocNum(HEAP_HEAP, 8, HU_MEMNUM_OVL);
    for (i = 0; i < 4; i++) {
        hook->mot[i] = Hu3DJointMotion(hook->mdlId, HuDataSelHeapReadNum(lbl_1_data_298[no][i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(hook->mdlId, hook->mot[0]);
    Hu3DModelAttrSet(hook->mdlId, HU3D_MOTATTR_PAUSE);
    hook->name = lbl_1_data_258[no];
    hook->pos = lbl_1_data_C0[no];
    Hu3DModelPosSetV(hook->mdlId, &hook->pos);
    hook->unk24.x = hook->unk24.y = 0.0f;
    hook->unk24.z = 2000.0f;
    hook->rot.x = hook->rot.y = hook->rot.z = 0.0f;
    switch (lbl_1_bss_3C) {
        case 0:
            hook->parman = fn_1_7910(0);
            break;
        case 1:
            hook->parman = fn_1_7910(1);
            break;
        case 2:
            hook->parman = fn_1_7910(2);
            break;
    }
    hook->mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(hook->mdlId2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(hook->mdlId2, HU3D_MOTATTR_PAUSE);
    obj->objFunc = fn_1_2EBC;
}

void fn_1_2F38(OMOBJ *obj);

void fn_1_2EBC(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;

    lbl_1_bss_31C = MgSeqModeGet();
    if (lbl_1_bss_31C == 5) {
        Hu3DModelAttrReset(hook->mdlId, HU3D_MOTATTR_PAUSE);
        hook->motNo = 0;
        obj->objFunc = fn_1_2F38;
    }
}

void fn_1_3368(OMOBJ *obj);
void fn_1_362C(OMOBJ *obj);
void fn_1_3B9C(OMOBJ *obj);
void fn_1_3EA8(OMOBJ *obj);

void fn_1_2F38(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;
    M780_PLAYER *player;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (hook->player == ((M780_PLAYER *)lbl_1_bss_344[i]->data)->hookNo) {
            player = lbl_1_bss_344[i]->data;
        }
    }
    if (hook->motNo == 0) {
        Hu3DMotionCalc(hook->mdlId);
        if (Hu3DMotionEndCheck(hook->mdlId)) {
            Hu3DMotionSet(hook->mdlId, hook->mot[1]);
            hook->motNo = 1;
        }
        if (!player->com && (HuPadBtnDown[player->padNo] & player->btn)) {
            {
                M780_CAMWORK *work = lbl_1_bss_364->data;
                work->unk1C |= lbl_1_data_570[hook->player];
                work->unk24 |= lbl_1_data_570[hook->player];
            }
            player->unk28 = 1;
            M780_SE_ADD(3, hook->pos.x, hook->pos.z);
            obj->objFunc = fn_1_3368;
        }
    } else if (hook->motNo == 1) {
        hook->pos.z += 0.016666668f * hook->unk24.z;
        Hu3DModelPosSetV(hook->mdlId, &hook->pos);
        player->pos = hook->pos;
        player->score = M780ScoreGet(hook->pos.z);
    }
    if ((!player->com && hook->motNo == 1 && (HuPadBtnDown[player->padNo] & player->btn))
        || (player->com && hook->pos.z >= player->unkA8 + player->unkAC + player->unkB0)) {
        Hu3DMotionShiftSet(hook->mdlId, hook->mot[2], 0.0f, 4.0f, 0);
        hook->motNo = 2;
        {
            M780_CAMWORK *work = lbl_1_bss_364->data;
            work->unk1C |= lbl_1_data_570[hook->player];
        }
        M780_SE_ADD(3, hook->pos.x, hook->pos.z);
        obj->objFunc = fn_1_362C;
    }
    if (hook->pos.z > 10000.0) {
        Hu3DMotionShiftSet(hook->mdlId, hook->mot[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        hook->motNo = 2;
        obj->objFunc = fn_1_3B9C;
    }
}

void fn_1_3368(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;
    M780_PLAYER *player;
    s32 i;
    s16 mdlId;
    BOOL end;
    BOOL end2;

    for (i = 0; i < 8; i++) {
        if (hook->player == ((M780_PLAYER *)lbl_1_bss_344[i]->data)->hookNo) {
            player = lbl_1_bss_344[i]->data;
        }
    }
    Hu3DMotionCalc(hook->mdlId);
    mdlId = hook->mdlId;
    end = Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= Hu3DMotionMaxTimeGet(mdlId);
    end2 = end;
    if (!end2) {
        if (Hu3DData[hook->mdlId].motWork.speed > 0.1) {
            Hu3DData[hook->mdlId].motWork.speed -= 0.9 / 60.0;
        } else {
            Hu3DData[hook->mdlId].motWork.speed = 0.0f;
            hook->unk24.z = 0.0f;
            player->pos = hook->pos;
            player->score = M780ScoreGet(hook->pos.z);
            hook->motNo = 3;
            obj->objFunc = fn_1_3EA8;
        }
    } else {
        hook->unk24.z = 800.0f;
        player->pos = hook->pos;
        player->score = M780ScoreGet(hook->pos.z);
        hook->motNo = 3;
        obj->objFunc = fn_1_3EA8;
    }
}

#define M780_DT (1.0f / 60.0f)

void fn_1_362C(OMOBJ *obj)
{
    float dt = M780_DT;
    float dtHalf = M780_DT / 2.0f;
    float dtSixth = M780_DT / 6.0f;
    M780_HOOK *hook = obj->data;
    M780_PLAYER *player;
    s32 i;
    float a1, a2, a3;
    float v1, v2, v3, v4;
    float a4;

    for (i = 0; i < 8; i++) {
        if (hook->player == ((M780_PLAYER *)lbl_1_bss_344[i]->data)->hookNo) {
            player = lbl_1_bss_344[i]->data;
        }
    }
    v1 = M780_DT * hook->unk24.z;
    a1 = M780_DT * (100.0f * -lbl_1_rodata_2C[lbl_1_bss_3C]);
    v2 = M780_DT * (hook->unk24.z + 0.5 * a1);
    a2 = M780_DT * (100.0f * -lbl_1_rodata_2C[lbl_1_bss_3C]);
    v3 = M780_DT * (hook->unk24.z + 0.5 * a2);
    a3 = M780_DT * (100.0f * -lbl_1_rodata_2C[lbl_1_bss_3C]);
    v4 = M780_DT * (hook->unk24.z + a3);
    a4 = M780_DT * (100.0f * -lbl_1_rodata_2C[lbl_1_bss_3C]);
    hook->unk24.z += (1.0f / 6.0f) * a1 + (1.0f / 3.0f) * a2 + (1.0f / 3.0f) * a3 + (1.0f / 6.0f) * a4;
    if (fabs(hook->unk24.z) <= M780_DT * (100.0f * lbl_1_rodata_2C[lbl_1_bss_3C])) {
        hook->unk24.z = 0.0f;
        obj->objFunc = fn_1_3EA8;
        fn_1_7B6C(hook->parman);
    } else {
        hook->pos.z += (1.0f / 6.0f) * v1 + (1.0f / 3.0f) * v2 + (1.0f / 3.0f) * v3 + (1.0f / 6.0f) * v4;
        Hu3DModelPosSetV(hook->mdlId, &hook->pos);
        fn_1_7B18(hook->parman, hook->pos.x, hook->pos.y, hook->pos.z);
    }
    if (hook->pos.z > 10000.0) {
        if (hook->motNo != 2) {
            Hu3DMotionShiftSet(hook->mdlId, hook->mot[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            hook->motNo = 2;
        }
        if (hook->unk24.z < 700.0) {
            hook->unk24.z = 700.0f;
        }
        fn_1_7B6C(hook->parman);
        obj->objFunc = fn_1_3B9C;
    }
    player->pos = hook->pos;
    player->score = M780ScoreGet(hook->pos.z);
}

void fn_1_3B9C(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;
    M780_PLAYER *player;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (hook->player == ((M780_PLAYER *)lbl_1_bss_344[i]->data)->hookNo) {
            player = lbl_1_bss_344[i]->data;
        }
    }
    if (hook->motNo != 2) {
        Hu3DMotionShiftSet(hook->mdlId, hook->mot[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        hook->motNo = 2;
    } else if (M780MotionEndCheck(hook->mdlId)) {
        Hu3DModelAttrSet(hook->mdlId, HU3D_MOTATTR_PAUSE);
    }
    hook->unk24.y += -8000.0 * M780_DT;
    hook->pos.y += M780_DT * hook->unk24.y;
    hook->pos.z += M780_DT * hook->unk24.z;
    Hu3DModelPosSetV(hook->mdlId, &hook->pos);
    player->pos = hook->pos;
    player->score = 101.0f;
    if (hook->pos.y < -1000.0) {
        hook->unk24.x = hook->unk24.y = hook->unk24.z = 0.0f;
        hook->pos.y = -1000.0f;
        Hu3DModelPosSet(hook->mdlId2, hook->pos.x, -950.0f, hook->pos.z);
        Hu3DModelAttrReset(hook->mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(hook->mdlId2, HU3D_MOTATTR_PAUSE);
        Hu3DModelShadowReset(hook->mdlId);
        Hu3DModelShadowReset(player->mdlId);
        M780_SE_ADD(4, hook->pos.x, hook->pos.z);
        player->unkB8 = 1;
        lbl_1_bss_314++;
        hook->rot.z = 1.0f;
        Hu3DModelRotSetV(hook->mdlId, &hook->rot);
        obj->objFunc = fn_1_3EA8;
    }
}

void fn_1_3EA8(OMOBJ *obj)
{
    M780_HOOK *hook = obj->data;
    M780_PLAYER *player;
    HSF_MATERIAL *mat;
    s32 i;
    s32 j;
    s16 mdlId;
    s32 matNum;
    BOOL end;
    BOOL end2;
    HuVecF pos;

    for (i = 0; i < 8; i++) {
        if (hook->player == ((M780_PLAYER *)lbl_1_bss_344[i]->data)->hookNo) {
            player = lbl_1_bss_344[i]->data;
        }
    }
    lbl_1_bss_31C = MgSeqModeGet();
    if (!player->unkB4) {
        if (hook->motNo != 3) {
            Hu3DMotionShiftSet(hook->mdlId, hook->mot[3], 0.0f, 4.0f, 0);
            hook->motNo = 3;
        }
        player->unkB4 = 1;
        lbl_1_bss_318++;
    }
    if (player->unkB8) {
        Hu3DModelPosGet(hook->mdlId, &pos);
        pos.y -= (pos.y <= -1065.0) ? 0.0 : 0.5;
        Hu3DModelPosSetV(hook->mdlId, &pos);
        if (Hu3DMotionTimeGet(hook->mdlId2) >= Hu3DMotionMaxTimeGet(hook->mdlId2) / 3.0) {
            mat = Hu3DData[player->mdlId].hsf->material;
            matNum = Hu3DData[player->mdlId].hsf->materialNum;
            for (j = 0; j < matNum; j++, mat++) {
                mat->color[0] = 0xC0;
                mat->color[1] = 0xC0;
                mat->color[2] = 0;
                mat->litColor[0] = 0x40;
                mat->litColor[1] = 0x40;
                mat->litColor[2] = 0;
                mat->shadowColor[0] = 0x10;
                mat->shadowColor[1] = 0x10;
                mat->shadowColor[2] = 0;
            }
        }
    }
    if (player->unk28) {
        if (hook->motNo == 3) {
            hook->motNo = 0;
        }
        if (hook->motNo == 0) {
            mdlId = hook->mdlId;
            end = Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= Hu3DMotionMaxTimeGet(mdlId);
            end2 = end;
            if (!end2) {
                if (Hu3DData[hook->mdlId].motWork.speed < 0.4) {
                    Hu3DData[hook->mdlId].motWork.speed += 1.0 / 240.0;
                }
            } else {
                Hu3DMotionSet(hook->mdlId, hook->mot[1]);
                hook->motNo = 1;
                hook->unk24.z = 800.0f;
            }
        } else if (hook->motNo == 1) {
            if (lbl_1_bss_31C == 5 || lbl_1_bss_31C == 6 || (lbl_1_bss_31C == 7 && WipeCheckEnd())) {
                if (hook->unk24.z > 0.1) {
                    hook->pos.z += M780_DT * hook->unk24.z;
                    Hu3DModelPosSetV(hook->mdlId, &hook->pos);
                    player->pos = hook->pos;
                    player->score = M780ScoreGet(hook->pos.z);
                    hook->unk24.z *= 0.875;
                } else {
                    Hu3DModelPosSetV(hook->mdlId, &hook->pos);
                    player->pos = hook->pos;
                    player->score = M780ScoreGet(hook->pos.z);
                    hook->unk24.z = 0.0f;
                }
            }
        }
    }
}

typedef struct M780_STAGE_s {
    s16 mdlId[5]; // 0x00
    s16 hookId; // 0x0A
    s16 *rain; // 0x0C
} M780_STAGE; // Size 0x10

void fn_1_4858(OMOBJ *obj);
void fn_1_49B4(OMOBJ *obj);

void fn_1_43E8(OMOBJ *obj)
{
    M780_STAGE *work = obj->data;
    u32 i;

    switch (lbl_1_bss_3C) {
        case 0:
            work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x20), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05a-road01");
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05a-yajirushi");
            work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x21), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x23), HU_MEMNUM_OVL, HEAP_MODEL));
            break;
        case 1:
            work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x26), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x24), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05b-road01");
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05b-yajirushi");
            work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x25), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x27), HU_MEMNUM_OVL, HEAP_MODEL));
            break;
        case 2:
            work->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x2A), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x28), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05c-road01");
            Hu3DModelShadowMapObjSet(work->mdlId[1], "m780_05c-shirushi");
            work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x29), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x2B), HU_MEMNUM_OVL, HEAP_MODEL));
            break;
    }
    Hu3DModelAttrSet(work->mdlId[2], HU3D_MOTATTR_PAUSE);
    work->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x9E, 0x2C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->mdlId[3], HU3D_ATTR_MOTION_OFF);
    Hu3DModelAttrSet(work->mdlId[3], HU3D_MOTATTR_PAUSE);
    Hu3DModelShadowSet(work->mdlId[3]);
    Hu3DModelShadowMapObjSet(work->mdlId[4], "doronuma1");
    switch (lbl_1_bss_3C) {
        case 0:
            break;
        case 1:
            work->hookId = Hu3DHookFuncCreate(lbl_1_data_780);
            work->rain = HuMemDirectMallocNum(HEAP_HEAP, 10, HU_MEMNUM_OVL);
            for (i = 0; i < 5; i++) {
                M780_RAIN rain = lbl_1_data_318[i];
                M780_RAIN *rainP = &rain;
                work->rain[i] = fn_1_67DC(rainP);
            }
            break;
        case 2:
            work->hookId = Hu3DHookFuncCreate(lbl_1_data_780);
            work->rain = HuMemDirectMallocNum(HEAP_HEAP, 10, HU_MEMNUM_OVL);
            for (i = 0; i < 5; i++) {
                M780_RAIN rain = lbl_1_data_444[i];
                M780_RAIN *rainP = &rain;
                work->rain[i] = fn_1_67DC(rainP);
            }
            break;
    }
    obj->objFunc = fn_1_4858;
}

void fn_1_4858(OMOBJ *obj)
{
    M780_STAGE *work = obj->data;
    s32 i;

    lbl_1_bss_31C = MgSeqModeGet();
    if (lbl_1_bss_31C == 5) {
        M780_SE_ADD(0, 0.0f, 0.0f);
        Hu3DModelAttrReset(work->mdlId[2], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(work->mdlId[3], HU3D_MOTATTR_PAUSE);
        obj->objFunc = fn_1_49B4;
    }
    switch (lbl_1_bss_3C) {
        case 0:
            break;
        case 1:
        case 2:
            for (i = 0; i < 5; i++) {
                fn_1_6CF4(work->rain[i]);
            }
            break;
    }
}

void fn_1_49B4(OMOBJ *obj)
{
    s32 i;
    M780_STAGE *work = obj->data;

    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    switch (lbl_1_bss_3C) {
        case 0:
            break;
        case 1:
        case 2:
            for (i = 0; i < 5; i++) {
                fn_1_6CF4(work->rain[i]);
            }
            break;
    }
}

static inline void M780ShadowPosSet(HuVecF pos)
{
    lbl_1_bss_30.x = pos.x;
    lbl_1_bss_30.y = pos.y;
    lbl_1_bss_30.z = pos.z;
    lbl_1_bss_18.x = pos.x;
    lbl_1_bss_18.y = -100.0f;
    lbl_1_bss_18.z = pos.z - 150.0;
    Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
}

void fn_1_4C38(OMOBJ *obj);
void fn_1_4F44(OMOBJ *obj);

void fn_1_4A58(OMOBJ *obj)
{
    M780_CAMWORK *work = obj->data;

    work->unk1C &= ~0xFF;
    work->unk24 &= ~0xFF;
    work->unk20 = 1;
    work->unk28 = -1.0f;
    work->unk2C = -1.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 40000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    fn_1_864(3);
    omOutView(0);
    obj->objFunc = fn_1_4C38;
}

void fn_1_4C38(OMOBJ *obj)
{
    M780_CAMWORK *work = obj->data;

    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_31C == 2) {
        if (lbl_1_bss_0 == 0) {
            fn_1_864(1);
        }
        else if (lbl_1_bss_0 == 60) {
            omCameraViewMove(&lbl_1_data_578[3], 120, 1);
        }
        else if (lbl_1_bss_0 == 180) {
            omCameraViewMove(&lbl_1_data_578[2], 50, 0);
        }
        else if (lbl_1_bss_0 >= 230 && omCameraViewCheck(1) && lbl_1_bss_4[0] == 0) {
            MgSeqModeNext();
        }
    }
    else {
        if (lbl_1_bss_4[0]) {
            omCameraViewMove(&lbl_1_data_578[3], 90, 2);
        }
        obj->objFunc = fn_1_4F44;
    }
    if (lbl_1_bss_31C == 2 && lbl_1_bss_0 == 0) {
        HuVecF pos;
        pos.x = 0.0f;
        pos.y = 9000.0f;
        pos.z = -1500.0f;
        M780ShadowPosSet(pos);
    }
    omOutView(0);
}

void fn_1_4F44(OMOBJ *obj)
{
    M780_CAMWORK *work = obj->data;
    float ofs;
    HuVecF target;

    lbl_1_bss_31C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_31C == 5) {
        if (lbl_1_bss_0 == 0 && lbl_1_bss_4[0] == 0) {
            omCameraViewMove(&lbl_1_data_578[3], 90, 2);
        }
        if (work->unk24 != 0xFF) {
            if (lbl_1_bss_0 == 89) {
                omCameraViewMove(&lbl_1_data_578[4], 270, 2);
            }
            if (work->unk1C == 0xFF) {
                if (work->unk20) {
                    work->unk20 = 0;
                    work->view.center = Center;
                    work->view.rot = CRot;
                    work->view.zoom = CZoom;
                    omCameraViewMove(&work->view, 0, 2);
                }
                else {
                    work->view.center.z += M780_DT * work->unk2C;
                    if (work->view.center.z >= 10000.0) {
                        work->view.center.z = 10000.0f;
                    }
                    Center.z = work->view.center.z;
                }
            }
        }
    }
    if (lbl_1_bss_31C == 5) {
        ofs = 0.12 * work->unk28 - 1000.0;
        if (lbl_1_bss_0 > 0 && lbl_1_bss_0 < 90) {
            lbl_1_bss_30.z += 1000.0 * M780_DT;
            lbl_1_bss_18.z += 1000.0 * M780_DT;
            Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
        }
        else if (lbl_1_bss_0 == 90) {
            HuVecF pos;
            pos.x = 0.0f;
            pos.y = 14000.0f;
            pos.z = 0.0f;
            M780ShadowPosSet(pos);
        }
        if (work->unk24 != 0xFF && lbl_1_bss_0 > 90 && lbl_1_bss_0 <= 390.0) {
            if (work->unk20) {
                lbl_1_bss_30.z += 2000.0 * M780_DT;
                lbl_1_bss_18.z += 2000.0 * M780_DT;
                target = lbl_1_bss_18;
                target.z += ofs;
            }
            else {
                lbl_1_bss_30.z += M780_DT * work->unk2C;
                lbl_1_bss_18.z = 200.0 + work->view.center.z;
                target = lbl_1_bss_18;
            }
            Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &target);
        }
    }
    else if (lbl_1_bss_31C == 7) {
        if (lbl_1_bss_0 == 60) {
            HuVecF pos;
            pos.x = 0.0f;
            pos.y = 14000.0f;
            pos.z = 200.0f;
            M780ShadowPosSet(pos);
        }
        else if (lbl_1_bss_0 > 60) {
            HuVecF pos;
            pos.x = 0.0f;
            pos.y = 14000.0f;
            pos.z = 200.0 + Center.z;
            M780ShadowPosSet(pos);
        }
    }
    omOutView(0);
}

static inline void M780VecSet(HuVecF *dst, HuVecF src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;
    M780_PLAYER *player;
    HU3D_LIGHTID lightId;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    lbl_1_bss_370 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_370);
    lbl_1_bss_374 = (_CheckFlag(0x30005) == 0) ? TRUE : FALSE;
    OSReport("***\n*** M780 : Running as %s mode.\n***\n", lbl_1_bss_374 ? "TAG MATCH" : "SINGLE");
    lbl_1_bss_368[0] = omAddObjEx(lbl_1_bss_370, 103, 0, 0, -1, fn_1_C08);
    for (i = 0; i < 8; i++) {
        obj = lbl_1_bss_344[i] = omAddObjEx(lbl_1_bss_370, 102, 0, 0, -1, fn_1_2484);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M780_PLAYER), HU_MEMNUM_OVL);
        player = obj->data;
        player->no = i;
        obj->work[0] = i;
        player->charNo = GwPlayerConf[player->no].charNo;
        player->team = GwPlayerConf[player->no].grpNo;
        player->padNo = GwPlayerConf[player->no].padNo;
        player->com = GwPlayerConf[player->no].type;
        player->comDif = GwPlayerConf[player->no].comDif;
    }
    for (i = 0; i < 8; i++) {
        M780_HOOK *hook;
        obj = lbl_1_bss_324[i] = omAddObjEx(lbl_1_bss_370, 101, 0, 0, -1, fn_1_2C94);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M780_HOOK), HU_MEMNUM_OVL);
        hook = obj->data;
        obj->work[0] = i;
    }
    lbl_1_bss_320 = omAddObjEx(lbl_1_bss_370, 100, 0, 0, -1, fn_1_43E8);
    lbl_1_bss_320->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M780_STAGE), HU_MEMNUM_OVL);
    lbl_1_bss_364 = omAddObjEx(lbl_1_bss_370, 32730, 0, 0, -1, fn_1_4A58);
    lbl_1_bss_364->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M780_CAMWORK), HU_MEMNUM_OVL);
    pos.x = pos.y = pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = target.y = target.z = 0.0f;
    M780VecSet(&lbl_1_bss_30, pos);
    M780VecSet(&lbl_1_bss_24, up);
    M780VecSet(&lbl_1_bss_18, target);
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowCreate(15.0f, 1.0f, 15300.0f);
    Hu3DShadowSizeSet(480);
    Hu3DShadowTPLvlSet(0.4f);
    switch (frandmod(3)) {
        case 0:
            lbl_1_bss_3C = 0;
            break;
        case 1:
            lbl_1_bss_3C = 1;
            break;
        case 2:
            lbl_1_bss_3C = 2;
            break;
    }
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lightId, &lbl_1_data_48, &lbl_1_data_54);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    switch (lbl_1_bss_3C) {
        case 0:
        case 2:
            Hu3DGLightColorSet(lightId, 255, 255, 255, 255);
            break;
        case 1:
            Hu3DGLightColorSet(lightId, 127, 127, 127, 255);
            break;
    }
    frandom(OSGetTime() & 0xFFFFFFFF);
    lbl_1_bss_40 = omAddObjEx(lbl_1_bss_370, 104, 0, 0, -1, fn_1_98C);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_5CA8(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_5CC8(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        switch (lbl_1_bss_3C) {
            case 1:
                M780_SE_ADD(1, 0.0f, 0.0f);
                break;
            case 2:
                M780_SE_ADD(2, 0.0f, 0.0f);
                break;
        }
        M780_SE_ADD(8, 0.0f, 0.0f);
    }
    if (lbl_1_bss_4[0]) {
        if (frameNo == 230) {
            MgSeqModeChangeOff();
        }
        else if (frameNo == 480) {
            MgSeqModeChangeOn();
            MgSeqModeSet(5);
        }
    }
}

void fn_1_5EE4(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_2CC = HuAudBGMPlay(0x41);
    }
}

void fn_1_5F24(s16 mode, s16 frameNo)
{
}

void fn_1_5F28(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_2CC, 1000);
    }
}

void fn_1_5F68(s16 mode, s16 frameNo)
{
}

void fn_1_5F6C(s16 mode, s16 frameNo)
{
}

void fn_1_5F70(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_5FA0(s16 mode, s16 frameNo)
{
    s32 i;

    HuAudSStreamFadeOut(lbl_1_bss_2CC, 1000);
    for (i = 0; i < 9; i++) {
        if (lbl_1_bss_44[i].seNo != -1) {
            HuAudFXFadeOut(lbl_1_bss_44[i].seNo, 1000);
        }
    }
    MgSeqModeNext();
    omOvlReturnEx(1, 1);
}

M780_RAIN lbl_1_data_708[2] = {
    { { -2000.0f, 0.0f, -2500.0f }, { 2000.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 1000, NULL, 5000.0f, 32, 1 },
    { { -2000.0f, 0.0f, -2500.0f }, { 2000.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 1000, NULL, 800.0f, 128, 0 },
};
