#include "REL/m703Dll.h"
#include "math.h"
#include "stdio.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/hsfex.h"
#include "game/mg/actman.h"

typedef struct M703_PLAYER_s {
    s32 no; // 0x00
    s32 unk4; // 0x04
    s32 charNo; // 0x08
    s32 unkC; // 0x0C
    s32 mdlId; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    s32 unk28; // 0x28
    s32 unk2C; // 0x2C
    s32 unk30; // 0x30
    HuVecF pos; // 0x34
    HuVecF unk40; // 0x40
    HuVecF unk4C; // 0x4C
    float motTime; // 0x58
    s16 motId; // 0x5C
    float gravity; // 0x60
    s32 unk64; // 0x64
    s32 unk68; // 0x68
    float unk6C; // 0x6C
    float unk70; // 0x70
    float unk74; // 0x74
    float unk78; // 0x78
    float unk7C; // 0x7C
    float unk80; // 0x80
    float unk84; // 0x84
    float unk88; // 0x88
    float unk8C[4]; // 0x8C
    float unk9C; // 0x9C
    s16 unkA0; // 0xA0
    s16 unkA2; // 0xA2
    s32 unkA4; // 0xA4
    s16 unkA8; // 0xA8
    s16 unkAA; // 0xAA
} M703_PLAYER;

typedef struct M703_HURDLE_s {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
    s32 unkC; // 0x0C
    HuVecF rot; // 0x10
    float unk1C; // 0x1C
    float speed; // 0x20
    float alpha; // 0x24
    HuVecF pos; // 0x28
    float unk34; // 0x34
    float velY; // 0x38
    float unk3C; // 0x3C
    s16 mdlId[5]; // 0x40
} M703_HURDLE; // size 0x4C

typedef struct M703_HURDLEGEN_s {
    s32 state; // 0x00
    s32 unk4; // 0x04
    float time; // 0x08
    float maxTime; // 0x0C
    float speed; // 0x10
    float next; // 0x14
    s32 idx; // 0x18
} M703_HURDLEGEN;

typedef struct M703_SPEEDTBL_s {
    float speed;
    s32 lo;
    s32 hi;
} M703_SPEEDTBL;

typedef struct M703_GAPTBL_s {
    s32 lo;
    s32 hi;
    s32 min;
    s32 max;
    float rate;
} M703_GAPTBL;

typedef struct M703_RECORD_s {
    s32 num; // 0x00
    float a[3]; // 0x04
    float b[3]; // 0x10
    s32 unk1C; // 0x1C
    s16 unk20; // 0x20
} M703_RECORD; // size 0x24

typedef struct M703_GAME_s {
    s32 unk0;
    float unk4;
    float speed;
} M703_GAME;

typedef struct M703_MODEL_s {
    s32 unk0;
    float time;
    float maxTime;
    s16 mdlId;
} M703_MODEL; // size 0x10

typedef struct M703_UNKB90_s {
    s32 unk0;
    s32 unk4;
    u8 unk8[0xC];
    s16 mdlId;
    s16 unk16;
} M703_UNKB90; // size 0x18

#define FLT_TO_RATE (1.0f / 60.0f)

s32 lbl_1_bss_C58;
OMOBJMAN *lbl_1_bss_C54;
OMOBJ *lbl_1_bss_C50;
OMOBJ *lbl_1_bss_C4C;
OMOBJ *lbl_1_bss_C3C[4];
OMOBJ *lbl_1_bss_C38;
MGPLAYER *lbl_1_bss_C28[4];
M703_GAME lbl_1_bss_C1C;
M703_HURDLEGEN lbl_1_bss_C00;
M703_MODEL lbl_1_bss_BF0;
M703_UNKB90 lbl_1_bss_B90[4];
M703_HURDLE lbl_1_bss_210[32];
M703_MODEL lbl_1_bss_1D0[4];
s32 lbl_1_bss_1CC;
M703_RECORD lbl_1_bss_D0[7];
s16 lbl_1_bss_48[0x44];
s32 lbl_1_bss_44;
s32 lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
u32 lbl_1_bss_14;
u32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;
extern s32 lbl_1_data_150;
extern s32 lbl_1_data_154;
extern HuVecF lbl_1_data_D4;
extern HuVecF lbl_1_data_E0[2];
extern HuVecF lbl_1_data_F8[3];
extern HuVecF lbl_1_data_11C[4];
extern char lbl_1_data_244[];
extern char lbl_1_data_263[];
extern char lbl_1_data_27E[];

// Mario Party 7 keeps a 32-bit decathlon score at 0x34 of GW_PLAYER
#define M703_GW_DECASCORE(playerNo) (*(s32 *)&GwPlayer[playerNo].capsuleUseNum)
extern MGSEQ_PARAM lbl_1_data_158;
void fn_1_7F10(s16 mode, s16 frameNo);
extern char lbl_1_data_1B8[];
extern unsigned int lbl_1_data_1BC[];
extern MGPLAYER_MODE_FUNC lbl_1_data_1FC[];
extern HuVecF lbl_1_data_74[4];
extern HuVecF lbl_1_data_A4[4];
extern s32 lbl_1_data_14C;
extern s32 lbl_1_data_180;
extern s32 lbl_1_data_184;
extern s32 lbl_1_data_188;
extern s32 lbl_1_data_18C;

void fn_1_22F8(OMOBJ *obj);
void fn_1_43A0(void);
void fn_1_1AFC(OMOBJ *obj);
void fn_1_1484(OMOBJ *obj);
void fn_1_2064(OMOBJ *obj);

const M703_SPEEDTBL lbl_1_rodata_10[6] = {
    { 4.0f, 1, 300 },
    { 5.0f, 301, 600 },
    { 6.0f, 601, 900 },
    { 7.0f, 901, 1200 },
    { 8.0f, 1201, 1500 },
    { 9.0f, 1501, 1800 },
};
const M703_GAPTBL lbl_1_rodata_58[4] = {
    { 0, 600, 90, 120, 0.3f },
    { 601, 1200, 60, 90, 0.3f },
    { 1201, 1500, 30, 60, 0.5f },
    { 1501, 1740, 30, 40, 0.6f },
};
const float lbl_1_rodata_A8[7] = { 25.0f, 85.0f, 120.0f, 80.0f, 70.0f, 60.0f, 50.0f };

float lbl_1_data_0[4] = { -300.0f, -100.0f, 100.0f, 300.0f };
float lbl_1_data_10[4] = { -1100.0f, -1100.0f, -1100.0f, -1100.0f };
OM_CAMERA_VIEW lbl_1_data_20[3] = {
    { { 0.0f, 275.0f, 0.0f }, { -4.6825f, 1.5625f, 0.0f }, 1500.0f },
    { { 325.0f, 400.0f, 0.0f }, { -38.1575f, 40.4375f, 0.0f }, 3725.0f },
    { { -300.0f, 100.0f, -435.0f }, { -17.1875f, 90.0f, 0.0f }, 2375.0f },
};

HuVecF lbl_1_data_74[4] = { { -900.0f, 100.0f, -750.0f }, { -900.0f, 100.0f, -540.0f }, { -900.0f, 100.0f, -330.0f }, { -900.0f, 100.0f, -120.0f } };
HuVecF lbl_1_data_A4[4] = { { -665.0f, -60.0f, -750.0f }, { -665.0f, -60.0f, -540.0f }, { -665.0f, -60.0f, -330.0f }, { -665.0f, -60.0f, -120.0f } };
HuVecF lbl_1_data_D4 = { -100.0f, 0.0f, -435.0f };
HuVecF lbl_1_data_E0[2] = { { -100.0f, 0.0f, -335.0f }, { -100.0f, 0.0f, -535.0f } };
HuVecF lbl_1_data_F8[3] = { { -100.0f, 0.0f, -235.0f }, { -100.0f, 0.0f, -435.0f }, { -100.0f, 0.0f, -635.0f } };
HuVecF lbl_1_data_11C[4] = { { -100.0f, 0.0f, -135.0f }, { -100.0f, 0.0f, -335.0f }, { -100.0f, 0.0f, -535.0f }, { -100.0f, 0.0f, -735.0f } };
s32 lbl_1_data_14C = -1;
s32 lbl_1_data_150 = -1;
s32 lbl_1_data_154 = -1;

void fn_1_69E4(s16 mode, s16 frameNo);
void fn_1_6B38(s16 mode, s16 frameNo);
void fn_1_6D84(s16 mode, s16 frameNo);
void fn_1_6DC4(s16 mode, s16 frameNo);
void fn_1_73BC(s16 mode, s16 frameNo);
void fn_1_74DC(s16 mode, s16 frameNo);
void fn_1_7E98(s16 mode, s16 frameNo);
void fn_1_7E9C(s16 mode, s16 frameNo);
void fn_1_7ECC(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_158 = { 30, 3, fn_1_69E4, fn_1_6B38, fn_1_6D84, fn_1_6DC4, fn_1_73BC, fn_1_74DC, fn_1_7E98, fn_1_7E9C, fn_1_7ECC };
s32 lbl_1_data_180 = 30;
s32 lbl_1_data_184 = 30;
s32 lbl_1_data_188 = 30;
s32 lbl_1_data_18C = 30;

void fn_1_A0(void)
{
    Center.x += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x += HuPadSubStkY[0] / -32.0;
}

void fn_1_314(s32 no)
{
    CZoom = lbl_1_data_20[no].zoom;
    Center.x = lbl_1_data_20[no].center.x;
    Center.y = lbl_1_data_20[no].center.y;
    Center.z = lbl_1_data_20[no].center.z;
    CRot.x = lbl_1_data_20[no].rot.x;
    CRot.y = lbl_1_data_20[no].rot.y;
    CRot.z = lbl_1_data_20[no].rot.z;
}

void fn_1_3F8(s32 no)
{
    omCameraViewMove(&lbl_1_data_20[no], 60, 3);
}

static inline void fn_1_VelUpdate(M703_PLAYER *work, MGPLAYER *player)
{
    int mesh;
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    work->pos = pos;
    if (work->unk14 != 0 || (pos.y > -1000.0 && pos.y <= 1.0)) {
        player->actor->vel.z = FLT_TO_RATE * (100.0 * (lbl_1_bss_C1C.speed + ((work->unk24 != 0) ? 0.5 : 0.0)));
    }
    else {
        player->actor->vel.z = 0.0f;
    }
    if (MgActorModeSet(player->actor, &mesh) && mesh != 0 && mesh != 1 && mesh != 0x42U) {
        player->actor->vel.z = FLT_TO_RATE * (100.0f * lbl_1_bss_C1C.speed);
        if ((mesh - 2) % 2 == 0) {
            work->unk14 = 0;
        }
        else {
            work->unk14 = 1;
        }
    }
}

void fn_1_438(M703_PLAYER *work, MGPLAYER *player)
{
    fn_1_VelUpdate(work, player);
}

double exp(double x);

static inline float fn_1_Sigmoid(float x)
{
    return 1.0 / (1.0 + exp(-x));
}

void fn_1_5FC(M703_PLAYER *work, MGPLAYER *player)
{
    float v;
    float lo;
    float hi;
    float dist;
    float sig;
    float sig2;
    float ax;
    float ay;
    s32 i;
    s32 stkX;
    s32 stkY;
    s32 sinV;
    s32 cosV;
    s32 btnDown;
    s32 btn;
    s32 flag;
    float arrA[8];
    float arrB[8];
    HuVecF pos;

    sinV = 56.0 * sin(M_PI * CRot.y / 180.0);
    cosV = 56.0 * cos(M_PI * CRot.y / 180.0);
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    MgActorPosGet(player->actor, &pos);
    work->pos = pos;
    if (work->unk24 != 0) {
        stkX = 0;
        stkY = 0;
        btnDown = 0;
        btn = 0;
        return;
    }
    work->unk6C = 2000.0f;
    for (i = 0; i < 32; i++) {
        if (i % 4 == 0) {
            arrA[i / 4] = lbl_1_data_10[work->no];
            arrB[i / 4] = -1.0 * lbl_1_data_10[work->no];
        }
        if (lbl_1_bss_210[i].unk0) {
            dist = work->pos.z - lbl_1_bss_210[i].pos.z;
            if (i % 4 == 0) {
                arrA[i / 4] = -(double)lbl_1_bss_210[i].pos.z;
            }
            if (dist > 0.0 && dist < work->unk6C) {
                work->unk6C = dist;
                flag = lbl_1_bss_210[i].unk4 ? 1 : 0;
            }
        }
    }
    if (0.0 == player->actor->velY) {
        if (lbl_1_bss_C1C.speed < 8.0) {
            float x;
            float y;
            sig = fn_1_Sigmoid(4.0 * (pos.z + work->unk70) / work->unk70);
            x = sinV * sig;
            y = cosV * sig;
            stkX = x;
            stkY = y;
        }
        else {
            stkX = sinV;
            stkY = cosV;
        }
        work->unkA0++;
    }
    if (player->actor->velY < 0.0) {
        if (lbl_1_bss_C1C.speed < 6.0) {
            float x;
            float y;
            sig2 = fn_1_Sigmoid(4.0 * (pos.z + work->unk70) / work->unk70);
            x = sinV * sig2;
            y = cosV * sig2;
            stkX = x;
            stkY = y;
        }
        else if ((work->unk68 == 2 || work->unk68 == 3) && 6.0 <= lbl_1_bss_C1C.speed && lbl_1_bss_C1C.speed < 8.0) {
            v = work->unk6C;
            hi = work->unk74 + work->unk78;
            lo = work->unk74 - work->unk78 / 3.0f;
            if (v > hi) {
                v = hi;
            }
            if (v < lo) {
                v = lo;
            }
            ax = 2.0 * sinV / (hi - lo) * (v - lo) - sinV;
            ay = 2.0 * cosV / (hi - lo) * (v - lo) - cosV;
            stkX = (ax < 0.0f) ? 0.0f : ax;
            stkY = (ay < 0.0f) ? 0.0f : ay;
        }
        else if (flag) {
            stkX = 0;
            stkY = 0;
        }
        else {
            stkX = sinV / 4;
            stkY = cosV / 4;
        }
    }
    if (player->actor->velY > 0.0) {
        stkX = sinV / ((1.0 + lbl_1_bss_C1C.speed) / 2.0);
        stkY = cosV / ((1.0 + lbl_1_bss_C1C.speed) / 2.0);
        if (work->unk9C >= work->unk8C[(lbl_1_bss_C1C.speed <= 8.0) ? 2 : 1]) {
            btnDown = btn = 0;
            work->unk9C = 0.0f;
            work->unkA0 = 0;
        }
        else {
            btnDown = btn = PAD_BUTTON_A;
            work->unk9C += 1.0f;
        }
    }
    if (0.0 == player->actor->velY) {
        if (work->unk6C < work->unk74
            || ((work->unk68 == 0 || work->unk68 == 1) && work->pos.z > -20.0 + 20.0 * frandf() && work->unkA0 >= 180)) {
            if (!work->unkA4 || work->unkA0 >= work->unkAA) {
                work->unk9C = 1.0f;
                btn = btnDown = PAD_BUTTON_A;
                work->unkA0 = 0;
            }
        }
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown | (HuPadBtnDown[player->padNo] & ~PAD_BUTTON_A), btn | (HuPadBtn[player->padNo] & ~PAD_BUTTON_A));
}

void fn_1_104C(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (lbl_1_bss_1CC == 2) {
        MgPlayerAttrSet(player, 1);
        if (lbl_1_bss_4 == 140) {
            lbl_1_bss_C1C.speed = 4.0f;
            lbl_1_bss_C1C.unk0 = 1;
            Hu3DMotionSpeedSet(lbl_1_bss_C38->mdlId[6], lbl_1_bss_C1C.speed);
            if (work->no == 0 && lbl_1_bss_D0[4].num < 3) {
                lbl_1_bss_D0[4].a[lbl_1_bss_D0[4].num] = 0.0f;
                lbl_1_bss_D0[4].b[lbl_1_bss_D0[4].num] = 0.0f;
                lbl_1_bss_D0[4].num++;
            }
        }
        if (lbl_1_bss_4 >= 0 && lbl_1_bss_4 < 140) {
            MgActorColMapMaskSet(1, 0);
        }
        else if (lbl_1_bss_4 == 140) {
            MgActorColMapMaskSet(1, -1);
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        }
        else if (lbl_1_bss_4 > 140 && lbl_1_bss_4 < 230) {
            MgActorPosGet(player->actor, &pos);
            if (pos.z > -350.0f) {
                pos.z -= 7.4074077937338085;
                MgActorPosSetRaw(player->actor, &pos);
            }
        }
        else if (lbl_1_bss_4 == 230) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            MgPlayerModeSet(player, 1);
        }
    }
    else if (lbl_1_bss_1CC == 3) {
        if (0.0 == player->actor->velY) {
            MgPlayerPadSet(player, 0, 0, 0, 0);
            if (player->omObj->mtnId[4] == Hu3DMotionIDGet(obj->mdlId[0]) && 6.0f == Hu3DMotionTimeGet(obj->mdlId[0])) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 16.0f, 16.0f, HU3D_MOTATTR_LOOP);
                MgActorPosGet(player->actor, &work->unk4C);
                MgPlayerDespawn(player);
            }
        }
    }
    else if (lbl_1_bss_1CC == 5) {
        if (lbl_1_bss_4 == 0) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            MgPlayerSpawn(player, &work->unk4C);
            MgPlayerAttrReset(player, 1);
            obj->objFunc = fn_1_22F8;
        }
    }
}

void fn_1_1484(OMOBJ *obj)
{
    s32 lane;
    u32 elapsed;
    u32 len;
    u32 start;
    u32 end;
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    float dx;
    float dy;
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (!work->unk24) {
        work->unk24 = 1;
        omVibrate(work->no, 20, 7, 3);
        work->unk28 = lbl_1_bss_C;
        lbl_1_bss_C++;
        work->unk30 = lbl_1_data_14C;
        work->unk1C = 0;
        Hu3DModelAttrReset(work->mdlId, 1);
        Hu3DModelShadowReset(work->mdlId);
        MgPlayerModeSet(player, 6);
        if (lbl_1_bss_C58) {
            fn_1_8154(work->no);
        }
    }
    else {
        if (pos.y < -1000.0) {
            HuVecF vel = { 0.0f, 0.0f, 0.0f };
            MgActorVelSet(player->actor, &vel);
            MgActorGravitySet(player->actor, 0.0f);
            MgActorVelYSet(player->actor, 0.0f);
            MgActorPosSet(player->actor, &lbl_1_data_74[work->unk28]);
            MgActorRotYSet(player->actor, 90.0f);
            Hu3DModelAttrSet(lbl_1_bss_B90[work->no].mdlId, 1);
            lbl_1_bss_BF0.unk0 = 1;
            if (lbl_1_bss_D0[2].num < 3) {
                lbl_1_bss_D0[2].a[lbl_1_bss_D0[2].num] = 0.0f;
                lbl_1_bss_D0[2].b[lbl_1_bss_D0[2].num] = 0.0f;
                lbl_1_bss_D0[2].num++;
            }
        }
        else if (Hu3DMotionIDGet(work->mdlId) == player->omObj->mtnId[13]) {
            CharModelCryCreate(work->charNo, 1.0f, 1.0f);
        }
        if (!work->unk2C) {
            HuVecF jumpPos;
            start = work->unk30 + 120;
            end = 24.0 + start;
            len = end - start;
            elapsed = lbl_1_data_14C - start;
            dx = lbl_1_data_A4[0].x - lbl_1_data_74[0].x;
            dy = lbl_1_data_A4[0].y - lbl_1_data_74[0].y;
            jumpPos.x = lbl_1_data_74[0].x + dx * ((float)elapsed / (float)len);
            jumpPos.y = lbl_1_data_A4[0].y - dy * cos(M_PI * ((float)elapsed * (90.0f / (float)len)) / 180.0);
            jumpPos.z = pos.z;
            if (elapsed == 0) {
                CharMotionSet(player->charNo, player->omObj->mtnId[14]);
                Hu3DModelShadowSet(work->mdlId);
            }
            else if (elapsed == 1) {
                lane = 0;
                if (jumpPos.z == lbl_1_data_A4[0].z) {
                    lane = 0;
                }
                else if (jumpPos.z == lbl_1_data_A4[1].z) {
                    lane = 1;
                }
                else if (jumpPos.z == lbl_1_data_A4[2].z) {
                    lane = 2;
                }
                else {
                    lane = 3;
                }
                lbl_1_bss_1D0[lane].unk0 = 1;
                Hu3DMotionSpeedSet(lbl_1_bss_1D0[lane].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_1D0[lane].mdlId, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_1D0[lane].mdlId, 0x40000002);
                if (lbl_1_bss_D0[3].num < 3) {
                    lbl_1_bss_D0[3].a[lbl_1_bss_D0[3].num] = 0.0f;
                    lbl_1_bss_D0[3].b[lbl_1_bss_D0[3].num] = 0.0f;
                    lbl_1_bss_D0[3].num++;
                }
            }
            else if (elapsed < len) {
                MgActorPosSet(player->actor, &jumpPos);
            }
            else if (elapsed == len) {
                CharModelLandDustCreate(player->charNo, &jumpPos);
                work->unk2C = 1;
            }
        }
    }
    if (lbl_1_bss_1CC == 7 && work->unk2C) {
        obj->objFunc = fn_1_1AFC;
    }
}

void fn_1_1AFC(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];

    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (!lbl_1_bss_C58) {
        if (lbl_1_bss_1CC == 7 && lbl_1_bss_4 == 120) {
            player->actor->rotY = 90.0f;
            if (lbl_1_bss_C != 4) {
                CharMotionSet(player->charNo, player->omObj->mtnId[0]);
            }
        }
        if (lbl_1_bss_1CC == 8 && lbl_1_bss_4 == 0 && lbl_1_bss_8) {
            if (work->unk24) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            else {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[5], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
        }
    }
}

#define FLASH_FUNC(name, idx, counter, maxCount) \
    void name(void) \
    { \
        M703_PLAYER *work = lbl_1_bss_C3C[idx]->data; \
        if (counter >= maxCount) { \
            counter = 0; \
            work->unk18 = 0; \
            Hu3DModelAttrReset(work->mdlId, 1); \
            HuPrcEnd(); \
        } \
        else { \
            work->unk14 = 0; \
            if (counter % 2 == 0) { \
                Hu3DModelAttrSet(work->mdlId, 1); \
            } \
            else { \
                Hu3DModelAttrReset(work->mdlId, 1); \
            } \
            counter++; \
        } \
        HuPrcVSleep(); \
    }

FLASH_FUNC(fn_1_1C94, 0, lbl_1_bss_1C, lbl_1_data_180)
FLASH_FUNC(fn_1_1D88, 1, lbl_1_bss_20, lbl_1_data_184)
FLASH_FUNC(fn_1_1E7C, 2, lbl_1_bss_24, lbl_1_data_188)
FLASH_FUNC(fn_1_1F70, 3, lbl_1_bss_28, lbl_1_data_18C)

void fn_1_2064(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    fn_1_VelUpdate(work, player);
    if (lbl_1_bss_1CC == 5 && work->unk64) {
        fn_1_5FC(work, player);
    }
    if (!work->unk24 && pos.z > 200.0) {
        obj->objFunc = fn_1_1484;
    }
    else {
        if (!work->unk1C) {
            MgPlayerModeSet(player, 7);
        }
        work->unk1C++;
    }
}

void fn_1_22F8(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    if (lbl_1_bss_0) {
        Hu3DModelAttrReset(obj->mdlId[0], 1);
        work->unk1C = 0;
        work->unk14 = 0;
        obj->objFunc = fn_1_1AFC;
        return;
    }
    if ((lbl_1_bss_1CC == 5 || lbl_1_bss_1CC == 6) && !work->unk24) {
        fn_1_VelUpdate(work, player);
    }
    if (lbl_1_bss_1CC == 5 && work->unk64) {
        fn_1_5FC(work, player);
    }
    if (work->unk14 && !work->unk18) {
        obj->objFunc = fn_1_2064;
    }
    else if (!work->unk24 && lbl_1_bss_1CC != 2 && pos.y < -75.0f && pos.z > 0.0) {
        obj->objFunc = fn_1_1484;
    }
    else if (1.0f == player->timer && 0.0f == player->actor->velY && lbl_1_bss_1CC == 5 && (player->actor->colGroundAttr & 1)
        && 1.0f != player->actor->colNorm.y) {
        player->actor->colNorm.x = 0.0f;
        player->actor->colNorm.y = 1.0f;
        player->actor->colNorm.z = 0.0f;
    }
}

static inline BOOL M703MotionEndCheck(s16 mdlId)
{
    float maxTime = Hu3DMotionMaxTimeGet(mdlId);
    return Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= maxTime;
}

void fn_1_26D8(OMOBJ *obj)
{
    M703_PLAYER *players[4];
    s32 i;
    s32 mdl0;
    s32 mdl1;
    s32 mdl2;
    float f;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C3C[i]->data;
    }
    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    lbl_1_data_14C++;
    if (lbl_1_bss_C1C.unk0 == 1) {
        Hu3DMotionSpeedSet(obj->mdlId[6], 2.0f * lbl_1_bss_C1C.speed);
    }
    else {
        Hu3DMotionSpeedSet(obj->mdlId[6], 0.0f);
    }
    if (lbl_1_bss_BF0.unk0 == 1) {
        Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
        if (M703MotionEndCheck(obj->mdlId[2])) {
            Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
            Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
            lbl_1_bss_BF0.unk0 = 0;
        }
    }
    if ((lbl_1_bss_1CC == 5 && lbl_1_bss_4 == (s32)lbl_1_bss_C00.next) || (lbl_1_bss_1CC == 2 && lbl_1_bss_4 == 10)) {
        lbl_1_bss_44 = 1;
        lbl_1_bss_C00.state = 1;
        lbl_1_bss_C00.speed = (0.0 == lbl_1_bss_C1C.speed) ? 1.0f : lbl_1_bss_C1C.speed / 2.0f;
        Hu3DMotionSpeedSet(obj->mdlId[3], lbl_1_bss_C00.speed);
        Hu3DMotionTimeSet(obj->mdlId[3], 0.0f);
        Hu3DModelAttrReset(obj->mdlId[3], 0x40000002);
        if (lbl_1_bss_1CC != 2) {
            lbl_1_bss_C00.next += lbl_1_rodata_58[lbl_1_bss_C00.idx].min
                + (lbl_1_rodata_58[lbl_1_bss_C00.idx].max - lbl_1_rodata_58[lbl_1_bss_C00.idx].min) * frandf();
        }
        if (lbl_1_bss_D0[1].num < 3) {
            lbl_1_bss_D0[1].a[lbl_1_bss_D0[1].num] = 0.0f;
            lbl_1_bss_D0[1].b[lbl_1_bss_D0[1].num] = 0.0f;
            lbl_1_bss_D0[1].num++;
        }
    }
    if (lbl_1_bss_C00.state == 1) {
        lbl_1_bss_C00.time = Hu3DMotionTimeGet(obj->mdlId[3]);
        if (lbl_1_bss_C00.time >= lbl_1_bss_C00.maxTime) {
            lbl_1_bss_44 = 0;
            lbl_1_bss_C00.speed = 0.0f;
            lbl_1_bss_C00.state = 0;
            Hu3DMotionSpeedSet(obj->mdlId[3], lbl_1_bss_C00.speed);
        }
        else {
            if (lbl_1_bss_1CC == 2) {
                if ((0.0 == lbl_1_bss_C1C.speed && 15.0f == lbl_1_bss_C00.time) || (4.0 == lbl_1_bss_C1C.speed && 16.0f == lbl_1_bss_C00.time)
                    || (5.0 == lbl_1_bss_C1C.speed && 15.0f == lbl_1_bss_C00.time) || (6.0 == lbl_1_bss_C1C.speed && 12.0f == lbl_1_bss_C00.time)
                    || (7.0 == lbl_1_bss_C1C.speed && 14.0f == lbl_1_bss_C00.time) || (8.0 == lbl_1_bss_C1C.speed && 16.0f == lbl_1_bss_C00.time)
                    || (9.0 == lbl_1_bss_C1C.speed && 18.0f == lbl_1_bss_C00.time)) {
                    Hu3DMotionSpeedSet(obj->mdlId[5], 1.0f);
                    Hu3DMotionTimeSet(obj->mdlId[5], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[5], 0x40000002);
                }
            }
            if ((0.0 == lbl_1_bss_C1C.speed && 25.0f == lbl_1_bss_C00.time) || (4.0 == lbl_1_bss_C1C.speed && 24.0f == lbl_1_bss_C00.time)
                || (5.0 == lbl_1_bss_C1C.speed && 25.0f == lbl_1_bss_C00.time) || (6.0 == lbl_1_bss_C1C.speed && 24.0f == lbl_1_bss_C00.time)
                || (7.0 == lbl_1_bss_C1C.speed && 21.0f == lbl_1_bss_C00.time) || (8.0 == lbl_1_bss_C1C.speed && 24.0f == lbl_1_bss_C00.time)
                || (9.0 == lbl_1_bss_C1C.speed && 27.0f == lbl_1_bss_C00.time)) {
                if (lbl_1_bss_1CC == 2 && GWVibrateGet() == TRUE) {
                    for (i = 0; i < 4; i++) {
                        if (!players[i]->unk64) {
                            HuPadRumbleSet(players[i]->unkC, 20, 7, 3);
                        }
                    }
                }
                lbl_1_bss_C00.unk4 = 1;
                if (lbl_1_bss_1CC != 2) {
                    Hu3DMotionSpeedSet(obj->mdlId[4], 1.0f);
                    Hu3DMotionTimeSet(obj->mdlId[4], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[4], 0x40000002);
                }
            }
        }
    }
    if (lbl_1_bss_C00.unk4) {
        f = (lbl_1_bss_1CC != 5) ? 1.0 : frandf();
        if (f < lbl_1_rodata_58[lbl_1_bss_C00.idx].rate) {
            for (i = 0; i < 4; i++) {
                if (!lbl_1_bss_210[lbl_1_bss_34 + i].unk0) {
                    lbl_1_bss_210[lbl_1_bss_34 + i].unk4 = 1;
                    lbl_1_bss_210[lbl_1_bss_34 + i].unk0 = 1;
                }
            }
        }
        else {
            for (i = 0; i < 4; i++) {
                if (!lbl_1_bss_210[lbl_1_bss_34 + i].unk0) {
                    lbl_1_bss_210[lbl_1_bss_34 + i].unk4 = 0;
                    lbl_1_bss_210[lbl_1_bss_34 + i].unk0 = 1;
                }
            }
        }
        if (lbl_1_bss_3C < 32) {
            lbl_1_bss_34 = (lbl_1_bss_34 + 4) % 32;
            lbl_1_bss_3C += 4;
            lbl_1_bss_C00.unk4 = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_210[i].unk4) {
            mdl0 = lbl_1_bss_210[i].mdlId[1];
            mdl1 = lbl_1_bss_210[i].mdlId[3];
            mdl2 = lbl_1_bss_210[i].mdlId[4];
            Hu3DModelAttrReset(mdl2, 1);
        }
        else {
            mdl0 = lbl_1_bss_210[i].mdlId[0];
            mdl1 = lbl_1_bss_210[i].mdlId[2];
        }
        if (lbl_1_bss_210[i].unk0) {
            if (!lbl_1_bss_210[i].unk8 && !lbl_1_bss_210[i].unkC) {
                lbl_1_bss_210[i].unk8 = 1;
            }
            Hu3DModelAttrReset(mdl0, 1);
            if (lbl_1_bss_C1C.unk0 && lbl_1_bss_210[i].unk8 && !lbl_1_bss_210[i].unkC) {
                lbl_1_bss_210[i].speed = lbl_1_bss_C1C.speed;
                lbl_1_bss_210[i].pos.z += FLT_TO_RATE * (100.0f * lbl_1_bss_210[i].speed);
                Hu3DModelPosSetV(mdl0, &lbl_1_bss_210[i].pos);
                Hu3DModelPosSetV(mdl1, &lbl_1_bss_210[i].pos);
                if (lbl_1_bss_210[i].unk4) {
                    Hu3DModelPosSetV(mdl2, &lbl_1_bss_210[i].pos);
                }
                if (lbl_1_bss_210[i].pos.z > 0.0f) {
                    lbl_1_bss_210[i].unk8 = 0;
                    lbl_1_bss_210[i].unkC = 1;
                }
            }
            if (lbl_1_bss_210[i].unkC) {
                Hu3DModelRotGet(mdl0, &lbl_1_bss_210[i].rot);
                lbl_1_bss_210[i].rot.x += 180.0 * FLT_TO_RATE;
                lbl_1_bss_210[i].rot.z += lbl_1_bss_210[i].unk1C * frandf();
                Hu3DModelRotSetV(mdl0, &lbl_1_bss_210[i].rot);
                Hu3DModelRotSetV(mdl1, &lbl_1_bss_210[i].rot);
                lbl_1_bss_210[i].pos.y += FLT_TO_RATE * lbl_1_bss_210[i].velY;
                lbl_1_bss_210[i].velY += -2000.0 * FLT_TO_RATE;
                lbl_1_bss_210[i].pos.z += FLT_TO_RATE * (100.0f * ((lbl_1_bss_210[i].speed >= 3.0) ? 3.0 : lbl_1_bss_210[i].speed));
                Hu3DModelPosSetV(mdl0, &lbl_1_bss_210[i].pos);
                Hu3DModelPosSetV(mdl1, &lbl_1_bss_210[i].pos);
                if (lbl_1_bss_210[i].unk4) {
                    Hu3DModelRotSetV(mdl2, &lbl_1_bss_210[i].rot);
                    Hu3DModelPosSetV(mdl2, &lbl_1_bss_210[i].pos);
                    lbl_1_bss_210[i].alpha -= (lbl_1_bss_210[i].alpha > 0.0) ? (1.0 / 30.0) : 0.0;
                    Hu3DModelTPLvlSet(mdl2, lbl_1_bss_210[i].alpha);
                }
                if (lbl_1_bss_210[i].pos.y < -1000.0) {
                    lbl_1_bss_210[i].rot.x = lbl_1_bss_210[i].rot.y = lbl_1_bss_210[i].rot.z = 0.0f;
                    Hu3DModelRotSet(mdl0, 0.0f, 0.0f, 0.0f);
                    Hu3DModelRotSet(mdl1, 0.0f, 0.0f, 0.0f);
                    lbl_1_bss_210[i].unkC = 0;
                    lbl_1_bss_210[i].unk0 = 0;
                    lbl_1_bss_210[i].velY = 0.0f;
                    lbl_1_bss_210[i].pos.y = 0.0f;
                    lbl_1_bss_210[i].pos.z = lbl_1_data_10[0];
                    Hu3DModelAttrSet(mdl0, 1);
                    Hu3DModelPosSetV(mdl0, &lbl_1_bss_210[i].pos);
                    Hu3DModelPosSetV(mdl1, &lbl_1_bss_210[i].pos);
                    if (lbl_1_bss_210[i].unk4) {
                        Hu3DModelRotSet(mdl2, 0.0f, 0.0f, 0.0f);
                        Hu3DModelPosSetV(mdl2, &lbl_1_bss_210[i].pos);
                        Hu3DModelAttrSet(mdl2, 1);
                        lbl_1_bss_210[i].alpha = 1.0f;
                        Hu3DModelTPLvlSet(mdl2, lbl_1_bss_210[i].alpha);
                    }
                    lbl_1_bss_38 = (lbl_1_bss_38 + 1) % 32;
                    lbl_1_bss_3C--;
                    lbl_1_bss_BF0.unk0 = 1;
                    if (lbl_1_bss_D0[2].num < 3) {
                        lbl_1_bss_D0[2].a[lbl_1_bss_D0[2].num] = 0.0f;
                        lbl_1_bss_D0[2].b[lbl_1_bss_D0[2].num] = 0.0f;
                        lbl_1_bss_D0[2].num++;
                    }
                }
            }
        }
        else {
            Hu3DModelAttrSet(mdl0, 1);
            Hu3DModelAttrSet(mdl1, 1);
            if (lbl_1_bss_210[i].unk4) {
                Hu3DModelAttrSet(mdl2, 1);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D0[i].unk0 == 1) {
            lbl_1_bss_1D0[i].time = Hu3DMotionTimeGet(lbl_1_bss_1D0[i].mdlId);
            if (lbl_1_bss_1D0[i].time >= lbl_1_bss_1D0[i].maxTime) {
                lbl_1_bss_1D0[i].unk0 = 0;
                Hu3DMotionSpeedSet(lbl_1_bss_1D0[i].mdlId, 0.0f);
            }
        }
    }
}

void fn_1_3C74(OMOBJ *obj)
{
    s32 i;
    HU3D_MODEL *model;
    s32 vol;
    s32 vol2;
    s32 seNo;
    HuVecF pos[4];
    M703_PLAYER *players[4];

    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C3C[i]->data;
    }
    MgActorExec();
    for (i = 0; i < 4; i++) {
        model = &Hu3DData[lbl_1_bss_C3C[i]->mdlId[0]];
        MgActorPosGet(lbl_1_bss_C28[i]->actor, &pos[i]);
        if (pos[i].z < -910.0) {
            pos[i].z = -910.0f;
        }
        lbl_1_bss_C3C[i]->trans.x = pos[i].x;
        lbl_1_bss_C3C[i]->trans.y = pos[i].y;
        lbl_1_bss_C3C[i]->trans.z = pos[i].z;
        lbl_1_bss_C3C[i]->rot.y = lbl_1_bss_C28[i]->actor->rotY;
        lbl_1_bss_C3C[i]->scale.x = model->scale.x;
        lbl_1_bss_C3C[i]->scale.y = model->scale.y;
        lbl_1_bss_C3C[i]->scale.z = model->scale.z;
        MgActorPosSetRaw(lbl_1_bss_C28[i]->actor, &pos[i]);
    }
    for (i = 0; i < 7; i++) {
        s32 seTbl[7] = { 0x4F9, 0x4FA, 0x4FB, 0x4FC, 0x4FD, 0x4FE, 0x4FF };
        if (lbl_1_bss_D0[i].num > 3) {
            lbl_1_bss_D0[i].num = 3;
        }
        if (lbl_1_bss_D0[i].num > 0) {
            if (seTbl[i] != -1) {
                float x = lbl_1_bss_D0[i].a[lbl_1_bss_D0[i].num - 1];
                float z = lbl_1_bss_D0[i].b[lbl_1_bss_D0[i].num - 1];
                lbl_1_bss_D0[i].unk1C = seNo = HuAudFXPlay(seTbl[i]);
                HuAudFXPanning(seNo, 64.0f + 63.0f * (0.25f * (x / 300.0f)) + 0.5);
                vol = 104.0f + 23.0f * ((1100.0f + z) / 1100.0f) + 0.5;
                vol = (vol < 0) ? 0 : ((vol >= 127) ? 127 : vol);
                HuAudFXVolSet(seNo, vol);
            }
            lbl_1_bss_D0[i].num--;
        }
    }
    for (i = 0; i < 4; i++) {
        HuVecF mdlPos;
        float x;
        float z;
        Hu3DModelPosGet(players[i]->mdlId, &mdlPos);
        x = mdlPos.x;
        z = mdlPos.z;
        vol2 = 104.0f + 23.0f * ((1100.0f + z) / 1100.0f) + 0.5;
        vol2 = (vol2 < 0) ? 0 : ((vol2 >= 127) ? 127 : vol2);
        CharModelVoicePanSet(players[i]->charNo, 64.0f + 63.0f * (0.25f * (x / 300.0f)) + 0.5);
        CharModelVoiceVolSet(players[i]->charNo, vol2);
    }
    HuAudFXPitchSet(lbl_1_bss_D0[6].unk1C, lbl_1_bss_D0[6].unk20);
}

#pragma push
#pragma auto_inline on
void fn_1_42D4(s32 mdlId)
{
    HuVecF pos = { 500.0f, 0.0f, -500.0f };
    HuVecF dir = { -1.0f, 0.0f, 0.0f };
    GXColor color = { 0x10, 0x10, 0x10, 0xFF };
    s32 light;

    light = Hu3DLLightCreateV(mdlId, &pos, &dir, &color);
    Hu3DLLightInfinitytSet(mdlId, light);
    Hu3DLLightStaticSet(mdlId, light, TRUE);
}
#pragma pop

#pragma push
#pragma auto_inline on
void fn_1_43A0(void)
{
    HuVecF pos = { 0.0f, 5000.0f, 0.0f };
    HuVecF dir = { -0.1f, -1.0f, -0.4f };
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    s32 light;

    light = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightInfinitytSet(light);
    Hu3DGLightStaticSet(light, TRUE);
}
#pragma pop


void fn_1_4454(OMOBJ *obj)
{
    s32 mdlNo;
    s32 j;
    s32 i;
    HSF_OBJECT *hsfObj;
    HSF_OBJECT *objP;
    s32 k;
    s32 objNum;
    M703_PLAYER *players[4];
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C3C[i]->data;
    }
    lbl_1_bss_44 = 0;
    fn_1_43A0();
    mdlNo = 6;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520001), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], lbl_1_data_1B8);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
    Hu3DMotionSpeedSet(obj->mdlId[mdlNo], 0.0f);
    lbl_1_bss_C1C.unk0 = 0;
    lbl_1_bss_C1C.unk4 = 60.0f;
    lbl_1_bss_C1C.speed = 0.0f;
    mdlNo = 7;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520000), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, -1600.0f, 0.0f);
    lbl_1_bss_48[0] = obj->mdlId[mdlNo];
    mdlNo = 8;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000A), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 1);
    lbl_1_bss_48[1] = obj->mdlId[mdlNo];
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 1);
    mdlNo = 0;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520004), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(obj->mdlId[mdlNo]);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    mdlNo = 1;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520005), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    mdlNo = 10;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520008), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelShadowMapSet(obj->mdlId[mdlNo]);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    mdlNo = 9;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelTPLvlSet(obj->mdlId[mdlNo], 0.0f);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    Hu3DModelPosGet(obj->mdlId[mdlNo], &pos);
    pos.z -= 100.0f;
    Hu3DModelPosSetV(obj->mdlId[mdlNo], &pos);
    lbl_1_bss_48[0x42] = obj->mdlId[mdlNo];
    {
    char *hookName[4] = { "itemhook1", "itemhook2", "itemhook3", "itemhook4" };
    for (i = 0; i < 4; i++) {
        mdlNo = i + 15;
        if (i == 0) {
            lbl_1_bss_1D0[i].mdlId = obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520009), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_1D0[i].mdlId = obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[15]);
        }
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
        Hu3DMotionSpeedSet(obj->mdlId[mdlNo], 0.0f);
        Hu3DModelHookSet(obj->mdlId[1], hookName[i], obj->mdlId[mdlNo]);
        lbl_1_bss_1D0[i].unk0 = 0;
        lbl_1_bss_1D0[i].time = 0.0f;
        lbl_1_bss_1D0[i].maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[mdlNo]);
    }
    }
    mdlNo = 2;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    lbl_1_bss_BF0.unk0 = 0;
    lbl_1_bss_BF0.time = 0.0f;
    lbl_1_bss_BF0.maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[mdlNo]);
    mdlNo = 3;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520002), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    Hu3DMotionSpeedSet(obj->mdlId[mdlNo], 0.0f);
    lbl_1_bss_C00.state = 0;
    lbl_1_bss_C00.time = 0.0f;
    lbl_1_bss_C00.maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[mdlNo]);
    lbl_1_bss_C00.unk4 = 0;
    lbl_1_bss_C00.next = lbl_1_rodata_58[0].lo;
    mdlNo = 4;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    Hu3DMotionSpeedSet(obj->mdlId[mdlNo], 0.0f);
    mdlNo = 5;
    obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520010), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
    Hu3DMotionSpeedSet(obj->mdlId[mdlNo], 0.0f);
    for (i = 0; i < 4; i++) {
        mdlNo = i + 11;
        if (i == 0) {
            lbl_1_bss_B90[0].mdlId = obj->mdlId[mdlNo] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520011), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_B90[i].mdlId = obj->mdlId[mdlNo] = Hu3DModelLink(lbl_1_bss_B90[0].mdlId);
        }
        Hu3DModelLayerSet(lbl_1_bss_B90[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_B90[i].mdlId, MP7_DATANUM(0x400001));
        lbl_1_bss_B90[i].unk4 = 0;
        Hu3DModelScaleSet(lbl_1_bss_B90[i].mdlId, 3.0f, 3.0f, 3.0f);
    }
    for (j = 0; j < 32; j++) {
        if (j == 0) {
            lbl_1_bss_210[0].mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520006), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_210[0].mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x520007), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_210[0].mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000B), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_210[0].mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000C), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_210[0].mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x52000E), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_210[j].mdlId[0] = Hu3DModelLink(lbl_1_bss_210[0].mdlId[0]);
            lbl_1_bss_210[j].mdlId[1] = Hu3DModelLink(lbl_1_bss_210[0].mdlId[1]);
            lbl_1_bss_210[j].mdlId[2] = Hu3DModelLink(lbl_1_bss_210[0].mdlId[2]);
            lbl_1_bss_210[j].mdlId[3] = Hu3DModelLink(lbl_1_bss_210[0].mdlId[3]);
            lbl_1_bss_210[j].mdlId[4] = Hu3DModelLink(lbl_1_bss_210[0].mdlId[4]);
        }
        Hu3DModelShadowSet(lbl_1_bss_210[j].mdlId[0]);
        Hu3DModelShadowSet(lbl_1_bss_210[j].mdlId[1]);
        objNum = Hu3DData[lbl_1_bss_210[0].mdlId[4]].hsf->objectNum;
        objP = Hu3DData[lbl_1_bss_210[0].mdlId[4]].hsf->object;
        for (k = 0; k < objNum; k++, objP++) {
            hsfObj = objP;
            if (hsfObj->type == 2) {
                hsfObj->flags |= 0x400000;
            }
        }
        Hu3DBloomSet(TRUE);
        Hu3DBloomFadeSet(TRUE);
        Hu3DBloomPowerSet(0.45f);
        Hu3DModelPosSet(lbl_1_bss_210[j].mdlId[0], lbl_1_data_0[j % 4], 0.0f, lbl_1_data_10[j % 4]);
        Hu3DModelPosSet(lbl_1_bss_210[j].mdlId[1], lbl_1_data_0[j % 4], 0.0f, lbl_1_data_10[j % 4]);
        Hu3DModelPosSet(lbl_1_bss_210[j].mdlId[2], lbl_1_data_0[j % 4], 0.0f, lbl_1_data_10[j % 4]);
        Hu3DModelPosSet(lbl_1_bss_210[j].mdlId[3], lbl_1_data_0[j % 4], 0.0f, lbl_1_data_10[j % 4]);
        Hu3DModelPosSet(lbl_1_bss_210[j].mdlId[4], lbl_1_data_0[j % 4], 0.0f, lbl_1_data_10[j % 4]);
        Hu3DModelLayerSet(lbl_1_bss_210[j].mdlId[0], 3);
        Hu3DModelLayerSet(lbl_1_bss_210[j].mdlId[1], 3);
        Hu3DModelLayerSet(lbl_1_bss_210[j].mdlId[2], 3);
        Hu3DModelLayerSet(lbl_1_bss_210[j].mdlId[3], 3);
        Hu3DModelLayerSet(lbl_1_bss_210[j].mdlId[4], 3);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[1], 1);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[2], 1);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[3], 1);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_210[j].mdlId[4], 0x40000001);
        Hu3DModelClusterAttrSet(lbl_1_bss_210[j].mdlId[4], 0, 0xC0000001);
        lbl_1_bss_210[j].alpha = 1.0f;
        lbl_1_bss_210[j].unk0 = 0;
        lbl_1_bss_210[j].unk4 = 0;
        lbl_1_bss_210[j].unk8 = 0;
        lbl_1_bss_210[j].unkC = 0;
        lbl_1_bss_210[j].speed = 1.0f;
        lbl_1_bss_210[j].pos.x = lbl_1_data_0[j % 4];
        lbl_1_bss_210[j].pos.y = 0.0f;
        lbl_1_bss_210[j].pos.z = lbl_1_data_10[j % 4];
        lbl_1_bss_210[j].unk34 = 0.0f;
        lbl_1_bss_210[j].velY = 0.0f;
        lbl_1_bss_210[j].unk3C = 0.0f;
        lbl_1_bss_210[j].rot.x = 0.0f;
        lbl_1_bss_210[j].rot.y = 0.0f;
        lbl_1_bss_210[j].rot.z = 0.0f;
        lbl_1_bss_210[j].unk1C = (rand8() % 2 == 0) ? 1.0 : -1.0;
        lbl_1_bss_48[j * 2 + 2] = lbl_1_bss_210[j].mdlId[2];
        lbl_1_bss_48[j * 2 + 3] = lbl_1_bss_210[j].mdlId[3];
    }
    MgActorColMapInit(lbl_1_bss_48, 0x43, 0x80);
    obj->objFunc = fn_1_26D8;
}

void fn_1_570C(OMOBJ *obj)
{
    M703_PLAYER *work;
    s16 pattern;
    MGACTOR_PARAM param;

    work = obj->data;
    memset(work, 0, sizeof(M703_PLAYER));
    work->no = obj->work[0];
    work->unk4 = GwPlayerConf[work->no].grpNo;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->unkC = GwPlayerConf[work->no].padNo;
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    lbl_1_bss_C28[work->no] = MgPlayerCreate(work->no, &param, 4, 1, 0xFFFFFFE3, lbl_1_data_1BC);
    work->mdlId = obj->mdlId[0] = lbl_1_bss_C28[work->no]->actor->mdlId;
    CharEffectLayerSet(2);
    MgPlayerModeFuncSet(lbl_1_bss_C28[work->no], lbl_1_data_1FC);
    {
        s32 posX[4] = { -300, -100, 100, 300 };
        s32 posZ[4] = { 1050, 1050, 1050, 1050 };
        lbl_1_bss_C28[work->no]->actor->pos.x = posX[work->no];
        lbl_1_bss_C28[work->no]->actor->pos.y = 0.0f;
        lbl_1_bss_C28[work->no]->actor->pos.z = posZ[work->no];
    }
    MgActorRotYSet(lbl_1_bss_C28[work->no]->actor, 180.0f);
    Hu3DModelLayerSet(obj->mdlId[0], 0);
    Hu3DModelShadowSet(obj->mdlId[0]);
    fn_1_42D4(obj->mdlId[0]);
    work->unk24 = 0;
    work->unk2C = 0;
    work->unk14 = 0;
    work->unk18 = 0;
    work->unk1C = 0;
    work->unk20 = 60;
    work->unk6C = 2000.0f;
    work->unk64 = GwPlayerConf[work->no].type;
    work->unk68 = GwPlayerConf[work->no].comDif;
    work->unkA0 = work->unkA2 = 0;
    work->unkA4 = 0;
    switch (work->unk68) {
        case 0:
            work->unkA8 = 90;
            work->unkAA = 180;
            break;
        case 1:
            work->unkA8 = 60;
            work->unkAA = 60;
            break;
        case 2:
            work->unkA8 = 60;
            work->unkAA = 45;
            break;
        case 3:
            work->unkA8 = 60;
            work->unkAA = 30;
            break;
    }
    switch (work->unk68) {
        case 0: {
            float r = 120.0f * frandf() - 60.0f;
            work->unk70 = 250.0f + r;
            if (frandmod(3) == 0) {
                pattern = 1;
            }
            else {
                pattern = 0;
            }
            break;
        }
        case 1: {
            float r = 200.0f * frandf() - 100.0f;
            work->unk70 = 450.0f + r;
            switch (frandmod(6)) {
                case 0:
                case 1:
                    pattern = 0;
                    break;
                case 2:
                case 3:
                case 4:
                    pattern = 1;
                    break;
                case 5:
                    pattern = 2;
                    break;
            }
            break;
        }
        case 2: {
            float r = 200.0f * frandf() - 100.0f;
            work->unk70 = 650.0f + r;
            switch (frandmod(6)) {
                case 0:
                case 1:
                    pattern = 1;
                    break;
                case 2:
                case 3:
                case 4:
                    pattern = 2;
                    break;
                case 5:
                    pattern = 3;
                    break;
            }
            break;
        }
        case 3: {
            float r = 200.0f * frandf() - 100.0f;
            work->unk70 = 900.0f + r;
            if (frandmod(2) == 0) {
                pattern = 2;
            }
            else {
                pattern = 3;
            }
            break;
        }
    }
    switch (pattern) {
        case 0:
            work->unk74 = 200.0f + 120.0f * frandf();
            work->unk78 = 20.0f;
            work->unk7C = 250.0f;
            work->unk80 = 250.0f;
            work->unk84 = 250.0f;
            work->unk88 = 250.0f;
            work->unk8C[0] = 10.0f;
            work->unk8C[1] = 10.0f;
            work->unk8C[2] = 10.0f;
            work->unk8C[3] = 10.0f;
            break;
        case 1:
            work->unk74 = 200.0f + 80.0f * frandf();
            work->unk78 = 30.0f;
            work->unk7C = 210.0f;
            work->unk80 = 210.0f;
            work->unk84 = 250.0f;
            work->unk88 = 250.0f;
            work->unk8C[0] = 8.0f;
            work->unk8C[1] = 8.0f;
            work->unk8C[2] = 10.0f;
            work->unk8C[3] = 10.0f;
            break;
        case 2:
            work->unk74 = 200.0f + 35.0f * frandf();
            work->unk78 = 30.0f;
            work->unk7C = 100.0f;
            work->unk80 = 210.0f;
            work->unk84 = 210.0f;
            work->unk88 = 250.0f;
            work->unk8C[0] = 3.0f;
            work->unk8C[1] = 8.0f;
            work->unk8C[2] = 8.0f;
            work->unk8C[3] = 10.0f;
            break;
        case 3:
            work->unk74 = 200.0f;
            work->unk78 = 60.0f;
            work->unk7C = 100.0f;
            work->unk80 = 190.0f;
            work->unk84 = 210.0f;
            work->unk88 = 250.0f;
            work->unk8C[0] = 3.0f;
            work->unk8C[1] = 6.0f;
            work->unk8C[2] = 8.0f;
            work->unk8C[3] = 10.0f;
            break;
    }
    obj->objFunc = fn_1_104C;
}

void fn_1_60C4(MGPLAYER *player)
{
    M703_PLAYER *work = lbl_1_bss_C3C[player->playerNo]->data;
    HuVecF pos;
    HuVecF hookPos;

    MgActorPosGet(player->actor, &pos);
    switch (player->subMode) {
        case 0:
            if (0.0 == player->actor->gravity) {
                player->actor->gravity = work->gravity;
            }
            MgPlayerAttrSet(player, 1);
            if (player->motNo != 13) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[13], 0.0f, 4.0f, 0x40000001);
            }
            player->timer = 1.0f;
            player->subMode = 1;
            break;
        case 1:
            Hu3DModelObjPosGet(work->mdlId, CharModelItemHookGet(work->charNo, 4, 4), &hookPos);
            Hu3DModelPosSetV(lbl_1_bss_B90[work->no].mdlId, &hookPos);
            break;
    }
}

void fn_1_6210(MGPLAYER *player)
{
    M703_PLAYER *work = lbl_1_bss_C3C[player->playerNo]->data;
    HuVecF pos;
    HuVecF hookPos;
    HuVecF hookPos2;

    MgActorPosGet(player->actor, &pos);
    switch (player->subMode) {
        case 0:
            work->unk4C = pos;
            work->motTime = CharMotionTimeGet(player->charNo);
            work->motId = Hu3DMotionIDGet(work->mdlId);
            work->gravity = player->actor->gravity;
            player->actor->gravity = 0.0f;
            player->actor->velY = 0.0f;
            MgPlayerAttrSet(player, 1);
            Hu3DModelAttrReset(lbl_1_bss_B90[work->no].mdlId, 1);
            Hu3DModelAttrSet(lbl_1_bss_B90[work->no].mdlId, 0x40000001);
            Hu3DModelObjPosGet(work->mdlId, CharModelItemHookGet(work->charNo, 4, 4), &hookPos);
            Hu3DModelPosSetV(lbl_1_bss_B90[work->no].mdlId, &hookPos);
            if (lbl_1_bss_D0[5].num < 3) {
                lbl_1_bss_D0[5].a[lbl_1_bss_D0[5].num] = hookPos.x;
                lbl_1_bss_D0[5].b[lbl_1_bss_D0[5].num] = hookPos.z;
                lbl_1_bss_D0[5].num++;
            }
            omVibrate(work->no, 20, 7, 3);
            if (player->motNo != 12) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[12], 0.0f, 4.0f, 0x40000001);
            }
            player->timer = 1.0f;
            player->subMode = 1;
            break;
        case 1:
            Hu3DModelObjPosGet(work->mdlId, CharModelItemHookGet(work->charNo, 4, 4), &hookPos2);
            Hu3DModelPosSetV(lbl_1_bss_B90[work->no].mdlId, &hookPos2);
            if (player->timer == work->unk20) {
                player->subMode = 2;
            }
            else {
                player->timer += 1.0f;
            }
            break;
        case 2:
            work->unk1C = 0;
            work->unk14 = 0;
            work->unk18 = 1;
            MgPlayerAttrReset(player, 1);
            player->actor->gravity = work->gravity;
            Hu3DModelAttrSet(lbl_1_bss_B90[work->no].mdlId, 1);
            switch (work->no) {
                case 0:
                    HuPrcChildCreate(fn_1_1C94, 0x2000, 0x2000, 0, lbl_1_bss_C54);
                    break;
                case 1:
                    HuPrcChildCreate(fn_1_1D88, 0x2000, 0x2000, 0, lbl_1_bss_C54);
                    break;
                case 2:
                    HuPrcChildCreate(fn_1_1E7C, 0x2000, 0x2000, 0, lbl_1_bss_C54);
                    break;
                case 3:
                    HuPrcChildCreate(fn_1_1F70, 0x2000, 0x2000, 0, lbl_1_bss_C54);
                    break;
            }
            lbl_1_bss_C3C[player->playerNo]->objFunc = fn_1_22F8;
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[player->motNo], work->motTime, 10.0f, 0x40000001);
            MgPlayerModeSet(player, 0);
            break;
    }
}

void fn_1_6694(OMOBJ *obj)
{
    obj->objFunc = fn_1_3C74;
}

char lbl_1_data_1B8[] = "bc1";
unsigned int lbl_1_data_1BC[] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00001), MP7_DATANUM(0xB00002), MP7_DATANUM(0xB00003), MP7_DATANUM(0xB00004), MP7_DATANUM(0xB00006), MP7_DATANUM(0xAA0031), MP7_DATANUM(0xB00008), MP7_DATANUM(0xB0000A), MP7_DATANUM(0xB00009), MP7_DATANUM(0xB00018), MP7_DATANUM(0xB00017),
    MP7_DATANUM(0xB0001A), MP7_DATANUM(0xB0001B), MP7_DATANUM(0xB00015), 0 };
MGPLAYER_MODE_FUNC lbl_1_data_1FC[MGPLAYER_MODE_MAX] = { NULL, NULL, NULL, NULL, NULL, NULL, fn_1_60C4, fn_1_6210 };

void ObjectSetup(void)
{
    s32 i;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    for (i = 0; i < 7; i++) {
        lbl_1_bss_D0[i].num = 0;
        lbl_1_bss_D0[i].unk1C = -1;
    }
    lbl_1_bss_C54 = MgActorObjectSetup();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    CZoom = lbl_1_data_20[0].zoom;
    Center.x = lbl_1_data_20[0].center.x;
    Center.y = lbl_1_data_20[0].center.y;
    Center.z = lbl_1_data_20[0].center.z;
    CRot.x = lbl_1_data_20[0].rot.x;
    CRot.y = lbl_1_data_20[0].rot.y;
    CRot.z = lbl_1_data_20[0].rot.z;
    omOutView(NULL);
    Hu3DLighInit();
    pos.x = 0.0f;
    pos.y = 10000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -350.0f;
    Hu3DShadowCreate(10.0f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
    lbl_1_data_150 = -1;
    lbl_1_bss_40 = 0;
    lbl_1_bss_C58 = (_CheckFlag(MP7_DATANUM(0x30002)) == 0) ? 0 : 1;
    if (lbl_1_bss_C58) {
        lbl_1_data_158.maxTime = 0;
        fn_1_7F44(lbl_1_bss_C54);
    }
    MgSeqCreate(&lbl_1_data_158);
    MgSeqModeHookAdd(4, fn_1_7F10);
}

void fn_1_69E4(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_C38 = omAddObjEx(lbl_1_bss_C54, 100, 115, 2, 1, fn_1_4454);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_C3C[i] = omAddObjEx(lbl_1_bss_C54, 102, 1, 0, 0, fn_1_570C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M703_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_C4C = omAddObjEx(lbl_1_bss_C54, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_C50 = omAddObjEx(lbl_1_bss_C54, 103, 0, 0, -1, fn_1_6694);
    frandom(OSGetTime() & 0xFFFFFFFF);
    MgSeqModeNext();
}

void fn_1_6B38(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        omCameraViewSet(&lbl_1_data_20[0]);
    }
    if (frameNo == 60) {
        omCameraViewMove(&lbl_1_data_20[1], 60, 1);
    }
    if (frameNo == 60) {
        Hu3DModelAttrReset(lbl_1_bss_C38->mdlId[10], 0x40000002);
        Hu3DModelAttrReset(lbl_1_bss_C38->mdlId[9], 0x40000002);
        if (lbl_1_bss_D0[0].num < 3) {
            lbl_1_bss_D0[0].a[lbl_1_bss_D0[0].num] = 0.0f;
            lbl_1_bss_D0[0].b[lbl_1_bss_D0[0].num] = 0.0f;
            lbl_1_bss_D0[0].num++;
        }
    }
    if (frameNo == 200) {
        Hu3DModelAttrReset(lbl_1_bss_C38->mdlId[10], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_C38->mdlId[10], 0x40000004);
        Hu3DModelAttrReset(lbl_1_bss_C38->mdlId[9], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_C38->mdlId[9], 0x40000004);
        if (lbl_1_bss_D0[0].num < 3) {
            lbl_1_bss_D0[0].a[lbl_1_bss_D0[0].num] = 0.0f;
            lbl_1_bss_D0[0].b[lbl_1_bss_D0[0].num] = 0.0f;
            lbl_1_bss_D0[0].num++;
        }
    }
}

void fn_1_6D84(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_data_154 = HuAudBGMPlay(0x34);
    }
}

void fn_1_6DC4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 num;
    s16 cand;
    float scale;
    float level;
    M703_PLAYER *players[4];
    s16 list[4];

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C3C[i]->data;
    }
    if (lbl_1_bss_44) {
        lbl_1_bss_40++;
    }
    else {
        if (lbl_1_bss_10 < 6 && frameNo >= lbl_1_bss_40 + lbl_1_rodata_10[lbl_1_bss_10].lo - 1) {
            lbl_1_bss_C1C.speed = lbl_1_rodata_10[lbl_1_bss_10].speed;
            lbl_1_bss_C1C.unk0 = 1;
            lbl_1_bss_10++;
            if (lbl_1_bss_D0[4].unk1C != -1) {
                HuAudFXStop(lbl_1_bss_D0[4].unk1C);
            }
            if (lbl_1_bss_D0[6].unk1C != -1) {
                HuAudFXStop(lbl_1_bss_D0[6].unk1C);
            }
            if (lbl_1_bss_D0[6].num < 3) {
                lbl_1_bss_D0[6].a[lbl_1_bss_D0[6].num] = 0.0f;
                lbl_1_bss_D0[6].b[lbl_1_bss_D0[6].num] = 0.0f;
                lbl_1_bss_D0[6].num++;
            }
            scale = 682.0f;
            level = (s32)lbl_1_bss_10;
            lbl_1_bss_D0[6].unk20 = (s32)(scale * level) * 2;
        }
        lbl_1_bss_40 = 0;
    }
    if (lbl_1_bss_14 < 4 && frameNo == lbl_1_rodata_58[lbl_1_bss_14].lo) {
        lbl_1_bss_C00.idx = lbl_1_bss_14;
        lbl_1_bss_14++;
    }
    if (frameNo >= 600 && (players[0]->unk64 || players[1]->unk64 || players[2]->unk64 || players[3]->unk64)) {
        s16 list[4] = { -1, -1, -1, -1 };
        num = 0;
        for (i = 0; i < 4; i++) {
            if (!players[i]->unk24 && players[i]->unk64 && (frameNo % players[i]->unkA8) == 0) {
                list[num++] = i;
            }
        }
        if (num > 0) {
            cand = list[frandmod(num)];
            for (i = 0; i < 4; i++) {
                if (cand == players[i]->no) {
                    players[i]->unkA4 = 1;
                }
                else {
                    players[i]->unkA4 = 0;
                }
            }
        }
    }
    if (lbl_1_bss_C58) {
        if (fn_1_80CC() || (players[0]->unk24 && players[1]->unk24 && players[2]->unk24 && players[3]->unk24)) {
            fn_1_8090();
            MgSeqModeNext();
        }
    }
    else {
        if (frameNo == lbl_1_rodata_10[5].hi - 1) {
            lbl_1_bss_C1C.speed = 0.0f;
            lbl_1_bss_C1C.unk0 = 0;
            lbl_1_bss_C00.unk4 = 0;
            lbl_1_bss_C00.speed = 0.0f;
            lbl_1_bss_C00.state = 0;
        }
        if (frameNo == lbl_1_rodata_10[5].hi) {
            MgSeqModeNext();
        }
        else if ((players[0]->unk24 && players[1]->unk24 && players[2]->unk24 && players[3]->unk24) || lbl_1_bss_C == 3) {
            MgSeqModeNext();
        }
    }
}

void fn_1_73BC(s16 mode, s16 frameNo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(lbl_1_bss_C28[i], 1);
    }
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_data_154, 1000);
        if (lbl_1_bss_D0[4].unk1C != -1) {
            HuAudFXStop(lbl_1_bss_D0[4].unk1C);
        }
        if (lbl_1_bss_D0[6].unk1C != -1) {
            HuAudFXStop(lbl_1_bss_D0[6].unk1C);
        }
        lbl_1_bss_C1C.speed = 0.0f;
        lbl_1_bss_C1C.unk0 = 0;
        lbl_1_bss_C00.unk4 = 0;
        lbl_1_bss_C00.speed = 0.0f;
        lbl_1_bss_C00.state = 0;
    }
}

char lbl_1_data_244[] = "*** Decathlon Mode Result ***\n";
char lbl_1_data_263[] = "*** Player %d : % 4d pts.\n";
char lbl_1_data_27E[] = "*** \n";

void fn_1_74DC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;
    s32 score;
    s32 playerNo;
    float limit;
    M703_PLAYER *players[4];

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C3C[i]->data;
    }
    MgSeqModeChangeOff();
    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(lbl_1_bss_C28[i], 1);
    }
    if (lbl_1_bss_C58) {
        if (frameNo == 0) {
            OSReport(lbl_1_data_244);
            for (i = 0; i < 4; i++) {
                OSReport(lbl_1_data_263, i, fn_1_8108(i));
                score = fn_1_8108(i);
                M703_GW_DECASCORE(i) = score;
            }
            OSReport(lbl_1_data_27E);
        }
        else if (frameNo == 180) {
            MgSeqModeSet(9);
            MgSeqModeChangeOn();
        }
    }
    else if (!lbl_1_bss_0) {
        limit = 20.0f;
        if (((lbl_1_bss_C28[0]->actor->pos.z > limit && lbl_1_bss_C28[0]->actor->pos.y >= -1000.0)
                || (lbl_1_bss_C28[1]->actor->pos.z > limit && lbl_1_bss_C28[1]->actor->pos.y >= -1000.0)
                || (lbl_1_bss_C28[2]->actor->pos.z > limit && lbl_1_bss_C28[2]->actor->pos.y >= -1000.0)
                || (lbl_1_bss_C28[3]->actor->pos.z > limit && lbl_1_bss_C28[3]->actor->pos.y >= -1000.0)
                || 0.0f != lbl_1_bss_C28[0]->actor->velY || 0.0f != lbl_1_bss_C28[1]->actor->velY
                || 0.0f != lbl_1_bss_C28[2]->actor->velY || 0.0f != lbl_1_bss_C28[3]->actor->velY)
            && frameNo < 240) {
            MgSeqModeChangeOff();
        }
        else {
            MgSeqModeChangeOn();
            MgSeqFrameNoSet(0);
            lbl_1_bss_0 = 1;
        }
    }
    else if (frameNo == 60) {
        if (lbl_1_bss_C != 4) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        }
    }
    else if (frameNo == 120) {
        if (lbl_1_data_150 == -1) {
            s32 win[4] = { -1, -1, -1, -1 };
            lbl_1_bss_8 = 0;
            for (i = 0; i < 4; i++) {
                if (!players[i]->unk24) {
                    win[lbl_1_bss_8] = i;
                    lbl_1_bss_8++;
                }
            }
            lbl_1_data_150 = lbl_1_bss_8;
            if (lbl_1_data_150) {
                MgSeqWinSet(win[0] == -1 ? -1 : players[win[0]]->charNo, win[1] == -1 ? -1 : players[win[1]]->charNo,
                    win[2] == -1 ? -1 : players[win[2]]->charNo, win[3] == -1 ? -1 : players[win[3]]->charNo);
            }
            else {
                MgSeqWinSet(-1, -1, -1, -1);
            }
            if (lbl_1_data_150) {
                for (i = 0; i < 4; i++) {
                    if (win[i] != -1) {
                        playerNo = players[win[i]]->no;
                        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                            GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                        }
                    }
                }
            }
        }
        if (lbl_1_bss_C != 4) {
            omCameraViewSet(&lbl_1_data_20[2]);
            for (i = 0; i < 32; i++) {
                Hu3DModelPosSet(lbl_1_bss_210[i].mdlId[2], 0.0f, 0.0f, 0.0f);
                Hu3DModelPosSet(lbl_1_bss_210[i].mdlId[3], 0.0f, 0.0f, 0.0f);
                lbl_1_bss_210[i].unk0 = 0;
            }
            for (i = 0; i < 4; i++) {
                if (players[i]->unk24) {
                    Hu3DModelPosSetV(lbl_1_bss_C28[i]->omObj->mdlId[0], &lbl_1_data_A4[players[i]->unk28]);
                }
                CharMotionShiftSet(lbl_1_bss_C28[i]->charNo, lbl_1_bss_C28[i]->omObj->mtnId[0], 0.0f, 0.0f, 0x40000001);
                Hu3DModelAttrSet(lbl_1_bss_1D0[i].mdlId, 0x40000002);
                Hu3DMotionTimeSet(lbl_1_bss_1D0[i].mdlId, 0.0f);
            }
        }
    }
    else if (frameNo == 121) {
        switch (lbl_1_bss_8) {
            case 1:
                for (i = 0; i < 4; i++) {
                    if (!players[i]->unk24) {
                        MgActorPosSet(lbl_1_bss_C28[i]->actor, &lbl_1_data_D4);
                        break;
                    }
                }
                break;
            case 2:
                for (i = 0, j = 0; i < 4; i++) {
                    if (!players[i]->unk24) {
                        MgActorPosSet(lbl_1_bss_C28[i]->actor, &lbl_1_data_E0[j]);
                        j++;
                    }
                }
                break;
            case 3:
                for (i = 0, j = 0; i < 4; i++) {
                    if (!players[i]->unk24) {
                        MgActorPosSet(lbl_1_bss_C28[i]->actor, &lbl_1_data_F8[j]);
                        j++;
                    }
                }
                break;
            case 4:
                for (i = 0, j = 0; i < 4; i++) {
                    if (!players[i]->unk24) {
                        MgActorPosSet(lbl_1_bss_C28[i]->actor, &lbl_1_data_11C[j]);
                        j++;
                    }
                }
                break;
        }
        if (lbl_1_bss_C != 4) {
            WipeCreate(WIPE_MODE_IN, 5, 60);
        }
    }
    else if (frameNo == 180) {
        MgSeqModeChangeOn();
        MgSeqModeNext();
    }
}

void fn_1_7E98(s16 mode, s16 frameNo)
{
}

void fn_1_7E9C(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_7ECC(s16 mode, s16 frameNo)
{
    s32 ret = 1;

    MgSeqModeNext();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(ret, 1);
}

void fn_1_7F10(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_C58) {
        fn_1_7FB0();
    }
}
