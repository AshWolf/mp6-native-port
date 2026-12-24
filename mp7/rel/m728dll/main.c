#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "math.h"

typedef struct M728_CAMERA_s {
    HuVecF pos[2]; // 0x00
    HuVecF target[2]; // 0x18
    s32 mode; // 0x30
} M728_CAMERA; // size 0x34

typedef struct M728_ROCK_s {
    u16 type[2]; // 0x00
    s16 no[2]; // 0x04
    HuVecF pos; // 0x08
    HuVecF rot; // 0x14
    s16 mdlId[2]; // 0x20
    s16 shadowMdlId[2]; // 0x24
    s16 breakMdlId[2]; // 0x28
    s16 effMdlId[2]; // 0x2C
    s16 breakF[2]; // 0x30
    u16 unk34[2]; // 0x34
    u16 unk38[2]; // 0x38
} M728_ROCK; // size 0x3C

typedef struct M728_GAME_s {
    s16 num; // 0x00
    s16 num2; // 0x02
    s16 rest[2]; // 0x04
    s16 unk8[2]; // 0x08
    s16 score[2]; // 0x0C
    M728_ROCK *rock; // 0x10
    M728_ROCK *rock2; // 0x14
    s16 mdlId; // 0x18
    s16 effMdlId[2]; // 0x1A
    s16 unk1E; // 0x1E
    s16 unk20; // 0x20
    s16 linkMdlId[4]; // 0x22
    s16 linkMdlId2[4]; // 0x2A
    u8 unk32[0x34 - 0x32];
    OMOBJ *obj; // 0x34
    s16 unk38; // 0x38
    u8 unk3A[0x3C - 0x3A];
} M728_GAME; // size 0x3C

typedef struct M728_PLAYER_s {
    MGPLAYER *player; // 0x00
    HuVecF pos; // 0x04
    float unk10; // 0x10
    HuVecF ridePos; // 0x14
    s16 winF; // 0x20
    s16 no; // 0x22
    s16 startNo; // 0x24
    s16 team; // 0x26
    s16 charNo; // 0x28
    s32 motNo; // 0x2C
    s32 unk30; // 0x30
    s16 unk34; // 0x34
    s16 unk36; // 0x36
    s16 hookMdlId; // 0x38
    s16 unk3A; // 0x3A
    float motSpeed; // 0x3C
    s16 type; // 0x40
    s16 comDif; // 0x42
    M728_ROCK *unk44; // 0x44
    HuVecF unk48; // 0x48
    s16 unk54; // 0x54
    s16 unk56; // 0x56
    HuVecF unk58; // 0x58
    s16 unk64; // 0x64
    s16 unk66; // 0x66
    s16 unk68; // 0x68
    M728_ROCK *unk6C; // 0x6C
    M728_ROCK *unk70; // 0x70
} M728_PLAYER; // size 0x74

typedef struct M728_SEQ_s {
    u8 unk0[8];
    s16 time; // 0x08
    u8 unkA[2];
} M728_SEQ; // size 0xC

void fn_1_260(void);
void fn_1_284(void);
void fn_1_2FC(void);
void fn_1_300(void);
void fn_1_374(void);
void fn_1_378(void);
void fn_1_3CC(void);
void fn_1_3D0(void);
void fn_1_3D4(void);
void fn_1_3D8(void);
void fn_1_5C0(OMOBJ *obj);
void fn_1_990(OMOBJ *obj);
void fn_1_9EC(OMOBJ *obj);
void fn_1_EC0(OMOBJ *obj);
void fn_1_F58(OMOBJ *obj);
void fn_1_11D4(OMOBJ *obj);
void fn_1_183C(OMOBJ *obj);
void fn_1_1C48(OMOBJ *obj);
void fn_1_1C98(OMOBJ *obj);
void fn_1_1D64(OMOBJ *obj);
void fn_1_1DCC(OMOBJ *obj);
void fn_1_22AC(u8 *layout, M728_GAME *work);
void fn_1_2A7C(s32 flag, M728_GAME *work);
void fn_1_2BC0(M728_GAME *work);
void fn_1_2E58(M728_GAME *work);
void fn_1_37F4(OMOBJ *obj);
void fn_1_3EA8(OMOBJ *obj);
void fn_1_4074(s16 i, M728_ROCK *rock);
void fn_1_45FC(M728_PLAYER *work, s32 motNo, float shift, u32 attr);
void fn_1_4678(OMOBJ *obj);
void fn_1_4A80(M728_PLAYER *work);
void fn_1_689C(OMOBJ *obj);
void fn_1_7840(OMOBJ *obj);
void fn_1_8A9C(OMOBJ *obj);
void fn_1_7A78(OMOBJ *obj);
void fn_1_7B8C(OMOBJ *obj);
void fn_1_7BDC(OMOBJ *obj);
void fn_1_4C44(OMOBJ *obj);
void fn_1_63BC(OMOBJ *obj);
void fn_1_2F24(OMOBJ *obj);
void fn_1_4268(MGPLAYER *player);
void fn_1_44A0(MGPLAYER *player);
void fn_1_4678(OMOBJ *obj);

MGSEQ_PARAM lbl_1_data_0 = { 30, 0, (MGSEQ_FUNC)fn_1_284, (MGSEQ_FUNC)fn_1_2FC, (MGSEQ_FUNC)fn_1_300, (MGSEQ_FUNC)fn_1_374, (MGSEQ_FUNC)fn_1_378,
    (MGSEQ_FUNC)fn_1_3CC, (MGSEQ_FUNC)fn_1_3D0, (MGSEQ_FUNC)fn_1_3D4, (MGSEQ_FUNC)fn_1_3D8 };
s32 lbl_1_data_28[2] = { -1, 0 };
float lbl_1_data_30[2][4][4] = { 30.0f, 9.0f, 43.0f, 9.0f, 20.0f, 7.0f, 25.0f, 7.0f, 10.0f, 5.0f, 10.0f, 5.0f, 0.0f, 0.0f, 2.0f, 0.0f, 30.0f, 9.0f,
    45.0f, 9.0f, 20.0f, 7.0f, 27.0f, 7.0f, 10.0f, 5.0f, 13.0f, 5.0f, 5.0f, 0.0f, 6.0f, 0.0f };
float lbl_1_data_B0[4] = { 0.2f, 0.15f, 0.1f, 0.05f };
char *lbl_1_data_2F0[8][5] = { "mg728-null-01", "mg728-null-02", "mg728-null-03", "mg728-null-04", "mg728-null-05", "mg728-null-06", "mg728-null-07",
    "mg728-null-08", "mg728-null-09", "mg728-null-10", "mg728-null-11", "mg728-null-12", "mg728-null-13", "mg728-null-14", "mg728-null-15",
    "mg728-null-16", "mg728-null-17", "mg728-null-18", "mg728-null-19", "mg728-null-20", "mg728-null-21", "mg728-null-22", "mg728-null-23",
    "mg728-null-24", "mg728-null-25", "mg728-null-26", "mg728-null-27", "mg728-null-28", "mg728-null-29", "mg728-null-30", "mg728-null-31",
    "mg728-null-32", "mg728-null-33", "mg728-null-34", "mg728-null-35", "mg728-null-36", "mg728-null-37", "mg728-null-38", "mg728-null-39",
    "mg728-null-40" };
char *lbl_1_data_3FC[6] = { "mg728-ranp-Flare1", "mg728-ranp-Flare2", "mg728-ranp-Flare3", "mg728-ranp-Flare4", "mg728-ranp-Flare5",
    "mg728-ranp-Flare6" };
MGSCORE *lbl_1_data_414[2] = { NULL, NULL };
s16 lbl_1_data_41C[2] = { 0, 0 };
u32 lbl_1_data_420[20] = { 0x00040000, 0x41C80000, 0x00000000, 0x41F00000, 0x00000000, 0xBF800000, 0x00000000, 0x42200000, 0x3F333333,
    0x41200000, 0x3F733333, 0x0002FFFF, 0xFFFFFFFF, 0x40FF0000, 0x00000000, 0x0000FF80, 0x8000FF40, 0x20000000, 0x00000000, 0x00000000 };
HuVecF lbl_1_data_470 = { 0.0f, 600.0f, 1000.0f };
HuVecF lbl_1_data_47C = { 0.0f, 1039.2305f, 600.0f };
HuVecF lbl_1_data_488 = { 0.0f, 1991.8584f, 1150.0f };
HuVecF lbl_1_data_494 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4A0 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4AC = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4B8 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4C4 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4D0 = { 0.0f, 0.0f, 3300.0f };
HuVecF lbl_1_data_4DC = { 0.0f, -530.0f, 220.0f };
HuVecF lbl_1_data_4E8 = { 0.0f, 360.0f, 1800.0f };
HuVecF lbl_1_data_4F4[4] = { { 0.0f, 10.0f, 1500.0f }, { -170.0f, 10.0f, 1500.0f }, { 0.0f, 10.0f, 1500.0f }, { 170.0f, 10.0f, 1500.0f } };
float lbl_1_data_524 = 400.0f;
float lbl_1_data_528 = 1350.0f;
HuVecF lbl_1_data_52C[4] = { { 0.0f, 10.0f, 500.0f }, { -300.0f, 10.0f, 500.0f }, { 0.0f, 10.0f, 500.0f }, { 300.0f, 10.0f, 500.0f } };
char *lbl_1_data_584[4] = { "mg728-c01", "mg728-c02", "mg728-c03", "mg728-c04" };
HuVecF lbl_1_data_594[4] = { { 0.0f, 1.0f, 820.0f }, { 0.0f, 1.0f, 710.0f }, { -135.0f, 1.0f, 870.0f }, { 135.0f, 1.0f, 870.0f } };
unsigned int lbl_1_data_5C4[8] = { MP7_DATANUM(0x00AA0040), MP7_DATANUM(0x00AA0041), MP7_DATANUM(0x00AA0042), MP7_DATANUM(0x00AA006A), MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00AA0031), 0 };
MGPLAYER_MODE_FUNC lbl_1_data_5E4[18] = { fn_1_4268, 0, 0, fn_1_44A0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

s16 lbl_1_bss_74;
float lbl_1_bss_70;
float lbl_1_bss_6C;
float lbl_1_bss_68;
float lbl_1_bss_64;
float lbl_1_bss_60;
float lbl_1_bss_5C;
float lbl_1_bss_58;
float lbl_1_bss_54;
float lbl_1_bss_50;
float lbl_1_bss_4C;
float lbl_1_bss_48;
M728_GAME *lbl_1_bss_44;
void *lbl_1_bss_40;
ANIMDATA *lbl_1_bss_3C;
HU3D_PARMANID lbl_1_bss_2A[4][2];
s16 lbl_1_bss_28;
M728_PLAYER *lbl_1_bss_18[4];
s32 lbl_1_bss_14;
s16 lbl_1_bss_12;
s16 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    }
    else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
    }
    Hu3DShadowMultiTPLvlSet(0.5f, 3);
    HuPrcChildCreate(fn_1_260, 100, 0x3000, 0, (HUPROCESS *)lbl_1_bss_4);
}

void fn_1_260(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_284(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_5C0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M728_SEQ), HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(M728_SEQ));
    MgSeqModeNext();
}

void fn_1_2FC(void) { }

void fn_1_300(void)
{
    if (lbl_1_data_28[0] == -1) {
        if (lbl_1_bss_0 == 17) {
            lbl_1_data_28[0] = HuAudSStreamPlay(57);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_374(void) { }

void fn_1_378(void)
{
    if (lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 1000);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_3CC(void) { }

void fn_1_3D0(void) { }

void fn_1_3D4(void) { }

void fn_1_3D8(void) { }

const u8 lbl_1_rodata_48[4][3] = { { 0xFF, 0x0F, 0x14 }, { 0x10, 0x97, 0xFF }, { 0x00, 0xF6, 0x0C }, { 0xFC, 0xE4, 0x05 } };
const s32 lbl_1_rodata_54[5] = { MP7_DATANUM(0x6A0000), MP7_DATANUM(0x6A0001), MP7_DATANUM(0x6A0007), MP7_DATANUM(0x6A0017), MP7_DATANUM(0x6A0016) };
const u8 lbl_1_rodata_68[8][5] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

void fn_1_3DC(s16 cameraBit, HuVecF *pos, s16 seId)
{
    s16 pan;
    HuVecF out;

    Hu3D3Dto2D(pos, cameraBit, &out);
    if (cameraBit == 1) {
        if (out.x > 384.0f) {
            pan = 64;
        }
        else if (out.x < 191.0f) {
            pan = 48;
        }
        else {
            pan = 48.0f + (16.0f * (out.x - 191.0f)) / 193.0f;
        }
    }
    else {
        if (out.x > 384.0f) {
            pan = 80;
        }
        else if (out.x < 191.0f) {
            pan = 64;
        }
        else {
            pan = 64.0f + (16.0f * (out.x - 191.0f)) / 193.0f;
        }
    }
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_564(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_58C(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_5C0(OMOBJ *obj)
{
    s32 i;
    s16 mdlId2;
    s16 mdlId3;
    s16 mdlId4;
    HuVecF pos;

    fn_1_A0(60, sizeof(M728_CAMERA), fn_1_F58);
    lbl_1_bss_44 = fn_1_A0(10, sizeof(M728_GAME), fn_1_2F24);
    lbl_1_bss_14 = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_18[i] = fn_1_A0(20, sizeof(M728_PLAYER), fn_1_4678);
        lbl_1_bss_18[i]->no = i;
    }
    Hu3DReflectNoSet(2);
    lbl_1_bss_12 = -1;
    lbl_1_bss_10 = 0;
    lbl_1_bss_74 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0008), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0009), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId3 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000A), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId4 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000B), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelObjPosGet(mdlId3, "mg728-null-mapS", &pos);
    lbl_1_bss_70 = pos.x;
    lbl_1_bss_68 = pos.z;
    Hu3DModelObjPosGet(mdlId4, "mg728-null-mapE", &pos);
    lbl_1_bss_6C = pos.x;
    lbl_1_bss_64 = pos.z;
    Hu3DModelObjPosGet(lbl_1_bss_74, "mg728-null-23", &pos);
    lbl_1_bss_60 = pos.x;
    lbl_1_bss_5C = pos.z;
    Hu3DModelObjPosGet(mdlId2, "null-r", &pos);
    lbl_1_bss_58 = 10.0f + pos.z;
    lbl_1_data_4A0.x = lbl_1_data_4AC.x = lbl_1_data_4B8.x = lbl_1_data_4C4.x = lbl_1_bss_60;
    lbl_1_data_4C4.z = lbl_1_bss_5C;
    lbl_1_data_4D0.x = lbl_1_bss_60;
    lbl_1_data_4D0.z = lbl_1_bss_5C;
    lbl_1_data_4A0.z = 4100.0f;
    lbl_1_data_4AC.z = 2100.0f;
    lbl_1_data_4B8.z = 1500.0f;
    lbl_1_bss_54 = 80.0f + lbl_1_bss_70;
    lbl_1_bss_50 = lbl_1_bss_6C - 80.0f;
    lbl_1_bss_4C = 80.0f + lbl_1_bss_68;
    lbl_1_bss_48 = lbl_1_bss_64 - 80.0f;
    fn_1_140(obj, fn_1_990);
}

void fn_1_990(OMOBJ *obj)
{
    M728_SEQ *work = obj->data;

    if (MgSeqModeGet() == 2) {
        work->time = 0;
        fn_1_140(obj, fn_1_9EC);
        return;
    }
}

void fn_1_9EC(OMOBJ *obj)
{
    s32 i;
    s32 j;
    M728_SEQ *work;
    s32 num;

    work = obj->data;
    if (MgSeqModeGet() == 5 && lbl_1_bss_8 == 0) {
        lbl_1_bss_8 = 1;
        for (i = 0; i < 2; i++) {
            s32 boxPos[2][2] = { { 50, 59 }, { 528, 59 } };
            s32 scorePos[2][2] = { { 38, 59 }, { 516, 59 } };

            lbl_1_data_41C[i] = MgScoreBoxCreate(56, 48);
            MgScoreBoxPosSet(lbl_1_data_41C[i], boxPos[i][0], boxPos[i][1]);
            MgScoreBoxColorSet(lbl_1_data_41C[i], lbl_1_rodata_48[i][0], lbl_1_rodata_48[i][1], lbl_1_rodata_48[i][2]);
            lbl_1_data_414[i] = MgScoreCreate(MP7_DATANUM(0xBA001A), -1, TRUE);
            MgScoreUnitSet(lbl_1_data_414[i], 16);
            MgScoreDigitNumSet(lbl_1_data_414[i], 2);
            MgScorePosSet(lbl_1_data_414[i], scorePos[i][0], scorePos[i][1]);
            MgScoreColorSet(lbl_1_data_414[i], 255, 216, 21);
        }
    }
    if (MgSeqModeGet() == 6) {
        s32 win[4] = { -1, -1, -1, -1 };

        num = 0;
        work->time++;
        if (lbl_1_bss_C == 0 && lbl_1_bss_10 != 0) {
            lbl_1_bss_C = 1;
            if (lbl_1_bss_44->score[0] > lbl_1_bss_44->score[1]) {
                lbl_1_bss_12 = 0;
            }
            else if (lbl_1_bss_44->score[0] < lbl_1_bss_44->score[1]) {
                lbl_1_bss_12 = 1;
            }
            else {
                lbl_1_bss_12 = 2;
            }
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_12 == lbl_1_bss_18[j]->team) {
                    lbl_1_bss_18[j]->winF = 1;
                    win[num] = lbl_1_bss_18[j]->player->charNo;
                    num++;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(j) & 3].mgCoinBonus = 10;
                    }
                }
            }
            MgSeqWinSet(win[0], win[1], win[2], win[3]);
        }
    }
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_EC0);
        return;
    }
}

void fn_1_EC0(OMOBJ *obj)
{
    M728_SEQ *work = obj->data;

    work->time++;
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_12 == 2) {
            if (MgSeqFrameNoGet() == 90) {
                MgSeqModeNext();
            }
        }
        else if (MgSeqFrameNoGet() == 150) {
            MgSeqModeNext();
        }
    }
    MgSeqModeGet() == 8;
}

void fn_1_F58(OMOBJ *obj)
{
    M728_CAMERA *work = obj->data;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 10.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, -152.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraViewportSet(2, 152.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->target[0].x = lbl_1_data_4A0.x;
    work->target[0].y = 0.0f;
    work->target[0].z = lbl_1_data_4A0.z;
    work->pos[0].x = work->target[0].x + lbl_1_data_470.x;
    work->pos[0].y = work->target[0].y + lbl_1_data_470.y;
    work->pos[0].z = work->target[0].z + lbl_1_data_470.z;
    Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_494, &work->target[0]);
    work->target[1].x = lbl_1_data_4A0.x;
    work->target[1].y = 0.0f;
    work->target[1].z = lbl_1_data_4A0.z;
    work->pos[1].x = work->target[1].x + lbl_1_data_470.x;
    work->pos[1].y = work->target[1].y + lbl_1_data_470.y;
    work->pos[1].z = work->target[1].z + lbl_1_data_470.z;
    Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_494, &work->target[1]);
    Hu3DCameraScissorSet(1, 0, 0, 319, 480);
    Hu3DCameraScissorSet(2, 321, 0, 319, 480);
    work->mode = 0;
    fn_1_140(obj, fn_1_11D4);
}

void fn_1_11D4(OMOBJ *obj)
{
    float t2;
    float t;
    M728_CAMERA *work = obj->data;
    HuVecF sPos;
    HuVecF up;
    HuVecF target;

    if (work->mode == 1) {
        HuAudFXPlayVolPan(0x5CF, 127, 64);
    }
    if (work->mode == 60) {
        HuAudFXPlayVolPan(0x5D0, 127, 64);
    }
    if (work->mode <= 10) {
        MgSeqModeChangeOff();
    }
    if (work->mode <= 60) {
        t = work->mode / 60.0f;
        work->target[0].x = lbl_1_data_4A0.x + t * (lbl_1_data_4AC.x - lbl_1_data_4A0.x);
        work->target[0].y = 0.0f;
        work->target[0].z = lbl_1_data_4A0.z + t * (lbl_1_data_4AC.z - lbl_1_data_4A0.z);
        work->pos[0].x = work->target[0].x + lbl_1_data_470.x;
        work->pos[0].y = work->target[0].y + lbl_1_data_470.y;
        work->pos[0].z = work->target[0].z + lbl_1_data_470.z;
        Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_494, &work->target[0]);
        work->target[1].x = lbl_1_data_4A0.x + t * (lbl_1_data_4AC.x - lbl_1_data_4A0.x);
        work->target[1].y = 0.0f;
        work->target[1].z = lbl_1_data_4A0.z + t * (lbl_1_data_4AC.z - lbl_1_data_4A0.z);
        work->pos[1].x = work->target[1].x + lbl_1_data_470.x;
        work->pos[1].y = work->target[1].y + lbl_1_data_470.y;
        work->pos[1].z = work->target[1].z + lbl_1_data_470.z;
        Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_494, &work->target[1]);
    }
    else if (work->mode <= 120) {
        t2 = (work->mode - 60) / 60.0f;
        work->target[0].x = lbl_1_data_4AC.x + t2 * (lbl_1_data_4B8.x - lbl_1_data_4AC.x);
        work->target[0].y = 0.0f;
        work->target[0].z = lbl_1_data_4AC.z + t2 * (lbl_1_data_4B8.z - lbl_1_data_4AC.z);
        work->pos[0].x = work->target[0].x + lbl_1_data_470.x;
        work->pos[0].y = work->target[0].y + lbl_1_data_470.y + t2 * (lbl_1_data_47C.y - lbl_1_data_470.y);
        work->pos[0].z = work->target[0].z + lbl_1_data_470.z + t2 * (lbl_1_data_47C.z - lbl_1_data_470.z);
        Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_494, &work->target[0]);
        work->target[1].x = lbl_1_data_4AC.x + t2 * (lbl_1_data_4B8.x - lbl_1_data_4AC.x);
        work->target[1].y = 0.0f;
        work->target[1].z = lbl_1_data_4AC.z + t2 * (lbl_1_data_4B8.z - lbl_1_data_4AC.z);
        work->pos[1].x = work->target[1].x + lbl_1_data_470.x;
        work->pos[1].y = work->target[1].y + lbl_1_data_470.y + t2 * (lbl_1_data_47C.y - lbl_1_data_470.y);
        work->pos[1].z = work->target[1].z + lbl_1_data_470.z + t2 * (lbl_1_data_47C.z - lbl_1_data_470.z);
        Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_494, &work->target[1]);
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = work->target[0];
    sPos.x = target.x - 800.0f;
    sPos.y = 4000.0f + target.y;
    sPos.z = target.z - 800.0f;
    Hu3DShadowMultiPosSet(&sPos, &up, &target, 1);
    target = work->target[1];
    sPos.x = target.x - 800.0f;
    sPos.y = 4000.0f + target.y;
    sPos.z = target.z - 800.0f;
    Hu3DShadowMultiPosSet(&sPos, &up, &target, 2);
    work->mode++;
    if (work->mode > 300) {
        work->mode = 0;
        fn_1_140(obj, fn_1_183C);
        return;
    }
}

void fn_1_183C(OMOBJ *obj)
{
    float t;
    M728_CAMERA *work = obj->data;
    HuVecF sPos;
    HuVecF up;
    HuVecF target;

    t = work->mode / 100.0f;
    work->target[0].x = lbl_1_data_4B8.x + t * (lbl_1_data_4C4.x - lbl_1_data_4B8.x);
    work->target[0].y = 0.0f;
    work->target[0].z = lbl_1_data_4B8.z + t * (lbl_1_data_4C4.z - lbl_1_data_4B8.z);
    work->pos[0].x = work->target[0].x + lbl_1_data_47C.x;
    work->pos[0].y = work->target[0].y + lbl_1_data_47C.y + t * (lbl_1_data_488.y - lbl_1_data_47C.y);
    work->pos[0].z = work->target[0].z + lbl_1_data_47C.z + t * (lbl_1_data_488.z - lbl_1_data_47C.z);
    Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_494, &work->target[0]);
    work->target[1].x = lbl_1_data_4B8.x + t * (lbl_1_data_4C4.x - lbl_1_data_4B8.x);
    work->target[1].y = 0.0f;
    work->target[1].z = lbl_1_data_4B8.z + t * (lbl_1_data_4C4.z - lbl_1_data_4B8.z);
    work->pos[1].x = work->target[1].x + lbl_1_data_47C.x;
    work->pos[1].y = work->target[1].y + lbl_1_data_47C.y + t * (lbl_1_data_488.y - lbl_1_data_47C.y);
    work->pos[1].z = work->target[1].z + lbl_1_data_47C.z + t * (lbl_1_data_488.z - lbl_1_data_47C.z);
    Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_494, &work->target[1]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = work->target[0];
    sPos.x = target.x - 800.0f;
    sPos.y = 4000.0f + target.y;
    sPos.z = target.z - 800.0f;
    Hu3DShadowMultiPosSet(&sPos, &up, &target, 1);
    target = work->target[1];
    sPos.x = target.x - 800.0f;
    sPos.y = 4000.0f + target.y;
    sPos.z = target.z - 800.0f;
    Hu3DShadowMultiPosSet(&sPos, &up, &target, 2);
    work->mode++;
    if (work->mode > 100) {
        MgSeqModeNext();
        work->mode = 0;
        fn_1_140(obj, fn_1_1C48);
        return;
    }
}

void fn_1_1C48(OMOBJ *obj)
{
    M728_CAMERA *work;

    if (MgSeqModeGet() == 5) {
        work = obj->data;
        fn_1_140(obj, fn_1_1C98);
        return;
    }
}

void fn_1_1C98(OMOBJ *obj)
{
    M728_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 6 && lbl_1_bss_12 != -1) {
        if (lbl_1_bss_12 == 2) {
            fn_1_140(obj, NULL);
            return;
        }
        if (lbl_1_bss_12 == 0) {
            lbl_1_bss_28 = 1;
        }
        else {
            lbl_1_bss_28 = 2;
        }
        work->mode = 0;
        fn_1_140(obj, fn_1_1D64);
        return;
    }
}

void fn_1_1D64(OMOBJ *obj)
{
    M728_CAMERA *work = obj->data;

    work->mode++;
    if (MgSeqModeGet() == 7) {
        work->mode = 0;
        fn_1_140(obj, fn_1_1DCC);
        return;
    }
}

void fn_1_1DCC(OMOBJ *obj)
{
    M728_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF target;
    HuVecF sPos;
    HuVecF up;

    if (work->mode == 0) {
        WipeCreate(2, 0, 60);
    }
    else if (work->mode == 60) {
        Hu3DCameraKill(2);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        Hu3DCameraPosSetV(1, &lbl_1_data_4E8, &lbl_1_data_494, &lbl_1_data_4DC);
        Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[1], lbl_1_data_584[0], &pos);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = pos;
        sPos.x = target.x - 300.0f;
        sPos.y = 4000.0f + target.y;
        sPos.z = target.z - 300.0f;
        Hu3DShadowMultiPosSet(&sPos, &up, &target, 1);
        WipeCreate(1, 5, 60);
    }
    work->mode++;
}

void fn_1_1FA8(s32 no, s16 linkMdlId)
{
    HuVecF pos;

    pos.y = 0.0f;
    pos.z = lbl_1_data_528;
    switch (no) {
        case 1:
            pos.x = -170.0f;
            break;
        case 3:
            pos.x = 170.0f;
            break;
        default:
            pos.x = 0.0f;
            break;
    }
    lbl_1_bss_44->linkMdlId[no] = Hu3DModelLink(linkMdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[no], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[no], &pos);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[no]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[no], (no == 0) ? 1 : 2);
}

void fn_1_2108(s32 no, s16 linkMdlId)
{
    HuVecF pos;

    pos.y = 0.0f;
    pos.z = lbl_1_data_528;
    switch (no) {
        case 1:
            pos.x = -170.0f;
            break;
        case 3:
            pos.x = 170.0f;
            break;
        default:
            pos.x = 0.0f;
            break;
    }
    lbl_1_bss_44->linkMdlId2[no] = Hu3DModelLink(linkMdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId2[no], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId2[no], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(lbl_1_bss_44->linkMdlId2[no], 0);
    Hu3DMotionCalc(lbl_1_bss_44->linkMdlId2[no]);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId2[no], &pos);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId2[no], (no == 0) ? 1 : 2);
}

void fn_1_22AC(u8 *layout, M728_GAME *work)
{
    M728_ROCK *rock;
    s32 i;
    M728_ROCK *rock2;
    s16 mdlId;
    s32 x;
    s32 y;
    s16 num;
    s32 n1;
    s32 n2;
    s16 mdlIdLink;
    s32 total;
    s16 num2;
    s16 mdlId2;
    u8 *map = layout;
    HuVecF pos0;
    HuVecF pos1;
    HuVecF pos2;
    HuVecF pos3;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000D), HU_MEMNUM_OVL, HEAP_MODEL));
    work->unk1E = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000E), HU_MEMNUM_OVL, HEAP_MODEL));
    work->unk20 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000F), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A000C), HU_MEMNUM_OVL, HEAP_MODEL));
    mdlIdLink = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0012), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->unk1E, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->unk20, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlIdLink, HU3D_ATTR_DISPOFF);
    num2 = 3;
    num = 37;
    total = 40;
    work->num = num;
    work->num2 = num2;
    work->rest[1] = num;
    work->rest[0] = num;
    rock = work->rock = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(M728_ROCK), HU_MEMNUM_OVL);
    rock2 = work->rock2 = HuMemDirectMallocNum(HEAP_HEAP, num2 * sizeof(M728_ROCK), HU_MEMNUM_OVL);
    n1 = n2 = 0;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 5; x++) {
            switch (map[x + y * 5]) {
                case 1:
                    Hu3DModelObjPosGet(lbl_1_bss_74, lbl_1_data_2F0[y][x], &rock->pos);
                    rock->rot.x = rock->rot.z = 0.0f;
                    rock->rot.y = 360.0f * frandf();
                    for (i = 0; i < 2; i++) {
                        rock->type[i] = 1;
                        rock->mdlId[i] = Hu3DModelLink(mdlId);
                        rock->shadowMdlId[i] = Hu3DModelLink(mdlIdLink);
                        rock->breakMdlId[i] = 0;
                        rock->effMdlId[i] = 0;
                        rock->breakF[i] = 0;
                        rock->unk34[i] = 0;
                        Hu3DModelAttrSet(rock->mdlId[i], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(rock->mdlId[i], HU3D_ATTR_DISPOFF);
                        Hu3DModelPosSetV(rock->mdlId[i], &rock->pos);
                        Hu3DModelPosSetV(rock->shadowMdlId[i], &rock->pos);
                        Hu3DModelRotSetV(rock->mdlId[i], &rock->rot);
                        Hu3DModelShadowSet(rock->mdlId[i]);
                        Hu3DModelCameraSet(rock->mdlId[i], (i == 0) ? 1 : 2);
                        rock->no[i] = 1 + n1 + total * i;
                        work->obj->mdlId[17 + i * (s16)total + (s16)n1] = rock->shadowMdlId[i];
                    }
                    n1++;
                    rock++;
                    break;
                case 2:
                    Hu3DModelObjPosGet(lbl_1_bss_74, lbl_1_data_2F0[y][x], &rock2->pos);
                    rock2->rot.x = rock2->rot.z = 0.0f;
                    rock2->rot.y = 360.0f * frandf();
                    for (i = 0; i < 2; i++) {
                        rock2->type[i] = 0;
                        rock2->mdlId[i] = Hu3DModelLink(mdlId2);
                        rock2->shadowMdlId[i] = Hu3DModelLink(mdlIdLink);
                        Hu3DModelAttrSet(rock2->mdlId[i], HU3D_ATTR_DISPOFF);
                        Hu3DModelPosSetV(rock2->mdlId[i], &rock2->pos);
                        Hu3DModelPosSetV(rock2->shadowMdlId[i], &rock2->pos);
                        Hu3DModelRotSetV(rock2->mdlId[i], &rock2->rot);
                        Hu3DModelShadowSet(rock2->mdlId[i]);
                        Hu3DModelCameraSet(rock2->mdlId[i], (i == 0) ? 1 : 2);
                        rock2->no[i] = 1 + (s32)num * (i + 1) + n2 + (s32)num2 * i;
                        work->obj->mdlId[17 + i * (s16)total + num + (s16)n2] = rock2->shadowMdlId[i];
                    }
                    n2++;
                    rock2++;
                    break;
            }
        }
    }
    pos0.y = 0.0f;
    pos0.z = lbl_1_data_528;
    pos0.x = 0.0f;
    lbl_1_bss_44->linkMdlId[0] = Hu3DModelLink(mdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[0], &pos0);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[0]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[0], 1);
    pos1.y = 0.0f;
    pos1.z = lbl_1_data_528;
    pos1.x = -170.0f;
    lbl_1_bss_44->linkMdlId[1] = Hu3DModelLink(mdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[1], &pos1);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[1]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[1], 2);
    pos2.y = 0.0f;
    pos2.z = lbl_1_data_528;
    pos2.x = 0.0f;
    lbl_1_bss_44->linkMdlId[2] = Hu3DModelLink(mdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[2], &pos2);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[2]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[2], 2);
    pos3.y = 0.0f;
    pos3.z = lbl_1_data_528;
    pos3.x = 170.0f;
    lbl_1_bss_44->linkMdlId[3] = Hu3DModelLink(mdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[3], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[3], &pos3);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[3]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[3], 2);
}

void fn_1_2A7C(s32 flag, M728_GAME *work)
{
    M728_ROCK *rock;
    s32 x;
    s32 y;
    M728_ROCK *rock2;

    rock = work->rock;
    rock2 = work->rock2;
    if (flag == 0) {
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 5; x++) {
                if (lbl_1_rodata_68[y][x] == 1) {
                    if (y == 7) {
                        Hu3DModelAttrReset(rock->mdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(rock->mdlId[1], HU3D_ATTR_DISPOFF);
                    }
                    rock++;
                }
                else {
                    rock2++;
                }
            }
        }
    }
    else {
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 5; x++) {
                if (lbl_1_rodata_68[y][x] == 1) {
                    Hu3DModelAttrReset(rock->mdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(rock->mdlId[1], HU3D_ATTR_DISPOFF);
                    rock++;
                }
                else {
                    Hu3DModelAttrReset(rock2->mdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(rock2->mdlId[1], HU3D_ATTR_DISPOFF);
                    rock2++;
                }
            }
        }
    }
}

void fn_1_2BC0(M728_GAME *work)
{
    M728_ROCK *rock;
    s32 j;
    s32 n;
    s32 i;
    s32 num;
    s32 cnt[2];

    cnt[0] = frandmod(2) + 2;
    cnt[1] = frandmod(2) + 2;
    for (i = 0; i < 2; i++) {
        work->score[i] = 0;
        for (j = 0; j < work->num; j++) {
            rock = &work->rock[j];
            rock->unk38[i] = 0;
        }
        work->unk8[i] = 2;
        n = frandmod(14);
        rock = &work->rock[n];
        rock->unk38[i] = 2;
        n = frandmod(10);
        rock = &work->rock[n + 14];
        rock->unk38[i] = 2;
        num = cnt[0];
        for (j = 0; j < num; j++) {
            n = frandmod(14);
            while (TRUE) {
                rock = &work->rock[n];
                if (rock->unk38[i] == 0) {
                    rock->unk38[i] = 1;
                    break;
                }
                n = (n + 1) % 14;
            }
        }
        num = cnt[1];
        for (j = 0; j < num; j++) {
            n = frandmod(10);
            while (TRUE) {
                rock = &work->rock[n + 14];
                if (rock->unk38[i] == 0) {
                    rock->unk38[i] = 1;
                    break;
                }
                n = (n + 1) % 10;
            }
        }
        num = 2;
        for (j = 0; j < num; j++) {
            n = frandmod(13);
            while (TRUE) {
                rock = &work->rock[n + 24];
                if (rock->unk38[i] == 0) {
                    rock->unk38[i] = 1;
                    break;
                }
                n = (n + 1) % 13;
            }
        }
    }
}

void fn_1_2E58(M728_GAME *work)
{
    s32 i;

    MgActorColMapMaskSet(0, 3);
    for (i = 0; i < work->num; i++) {
        MgActorColMapMaskSet(work->rock[i].no[0], 1);
        MgActorColMapMaskSet(work->rock[i].no[1], 2);
    }
    for (i = 0; i < work->num2; i++) {
        MgActorColMapMaskSet(work->rock2[i].no[0], 1);
        MgActorColMapMaskSet(work->rock2[i].no[1], 2);
    }
}

void fn_1_2F24(OMOBJ *obj)
{
    M728_GAME *work = obj->data;
    s32 i;
    s32 n;
    s32 k;
    s32 j;
    s16 total;
    HU3D_MODELID mdlList[100];
    COL_ATTRPARAM colParam;
    HuVecF railPos;
    HuVecF pos;
    s16 num;
    s16 num2;

    frandom(OSGetTick());
    num2 = 3;
    num = 37;
    total = 40;
    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0013), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    work->effMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0011), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->effMdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->effMdlId[0], HU3D_ATTR_DISPOFF);
    work->effMdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0010), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->effMdlId[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->effMdlId[1], HU3D_ATTR_DISPOFF);
    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, total * 2 + 17, 0, -1, NULL);
    for (i = 0; i < 5; i++) {
        work->obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_54[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 1; i < 6; i++) {
        work->obj->mdlId[i + 4] = Hu3DModelLink(work->obj->mdlId[4]);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelObjPosGet(work->obj->mdlId[1], lbl_1_data_3FC[i], &pos);
        Hu3DModelPosSetV(work->obj->mdlId[i + 4], &pos);
        Hu3DModelCameraSet(work->obj->mdlId[i + 4], 3);
        Hu3DModelAttrSet(work->obj->mdlId[i + 4], HU3D_MOTATTR_LOOP);
    }
    Hu3DModelLightInfoSet(work->obj->mdlId[0], 1);
    Hu3DModelShadowMapSet(work->obj->mdlId[0]);
    Hu3DModelAttrSet(work->obj->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[3], HU3D_ATTR_DISPOFF);
    work->obj->mdlId[10] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0002), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelObjPosGet(work->obj->mdlId[10], "mg728-null-rail", &railPos);
    work->obj->mdlId[11] = Hu3DModelLink(work->obj->mdlId[10]);
    work->obj->mdlId[12] = Hu3DModelLink(work->obj->mdlId[10]);
    Hu3DModelShadowMapSet(work->obj->mdlId[10]);
    Hu3DModelCameraSet(work->obj->mdlId[10], 3);
    Hu3DModelShadowMapSet(work->obj->mdlId[11]);
    Hu3DModelShadowMapSet(work->obj->mdlId[12]);
    work->obj->mdlId[13] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0003), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(work->obj->mdlId[13], 1);
    work->obj->mdlId[14] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0004), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(work->obj->mdlId[14], 2);
    work->obj->mdlId[15] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0005), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(work->obj->mdlId[15], 2);
    work->obj->mdlId[16] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0006), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(work->obj->mdlId[16], 2);
    pos.y = pos.z = 0.0f;
    pos.x = -railPos.x;
    Hu3DModelPosSetV(work->obj->mdlId[11], &pos);
    Hu3DModelPosSetV(work->obj->mdlId[14], &pos);
    pos.x = railPos.x;
    Hu3DModelPosSetV(work->obj->mdlId[12], &pos);
    Hu3DModelPosSetV(work->obj->mdlId[16], &pos);
    Hu3DModelCameraSet(work->obj->mdlId[11], 2);
    Hu3DModelCameraSet(work->obj->mdlId[12], 2);
    for (i = 0; i < 4; i++) {
        Hu3DModelShadowSet(work->obj->mdlId[i + 13]);
        Hu3DModelAttrSet(work->obj->mdlId[i + 13], HU3D_MOTATTR_PAUSE);
    }
    fn_1_22AC((u8 *)lbl_1_rodata_68, work);
    fn_1_2A7C(0, work);
    fn_1_2BC0(work);
    n = 0;
    mdlList[n++] = work->obj->mdlId[2];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < total; j++) {
            mdlList[n++] = work->obj->mdlId[17 + i * total + j];
        }
    }
    MgActorColMapInit(mdlList, n, 4);
    MgActorColMapAttrParamGet(&colParam, 1);
    colParam.type = 1;
    colParam.speed = 1.0f;
    colParam.yDeviate = 0.0f;
    colParam.maxDot = 0.0f;
    colParam.attr = 0;
    MgActorColMapAttrParamSet(&colParam, 1);
    MgActorColMapMaskSet(0, 3);
    for (k = 0; k < work->num; k++) {
        MgActorColMapMaskSet(work->rock[k].no[0], 1);
        MgActorColMapMaskSet(work->rock[k].no[1], 2);
    }
    for (k = 0; k < work->num2; k++) {
        MgActorColMapMaskSet(work->rock2[k].no[0], 1);
        MgActorColMapMaskSet(work->rock2[k].no[1], 2);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(work->obj->mdlId[i + 13], HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < 4; i++) {
        for (n = 0; n < 2; n++) {
            lbl_1_bss_40 = HuDataSelHeapReadNum(MP7_DATANUM(0x2B0001), HU_MEMNUM_OVL, HEAP_MODEL);
            lbl_1_bss_3C = HuSprAnimRead(lbl_1_bss_40);
            lbl_1_bss_2A[i][n] = Hu3DParManCreate(lbl_1_bss_3C, 100, (HU3D_PARMAN_PARAM *)lbl_1_data_420);
            Hu3DParManAttrSet(lbl_1_bss_2A[i][n], 0x828);
            Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_2A[i][n]), 1);
            Hu3DParManRotSet(lbl_1_bss_2A[i][n], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_2A[i][n]), 1);
            if (i == 0) {
                Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_2A[i][n]), 1);
            }
            else {
                Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_2A[i][n]), 2);
            }
        }
    }
    work->unk38 = 0;
    fn_1_140(obj, fn_1_37F4);
}

void fn_1_37F4(OMOBJ *obj)
{
    M728_GAME *work = obj->data;
    s32 i;
    M728_ROCK *rock;
    s32 j;
    s16 pan1;
    s16 pan2;
    s16 pan3;
    s16 pan4;
    HuVecF pos;
    HuVecF out1;
    HuVecF out2;
    HuVecF out3;
    HuVecF out4;
    s16 effMdlId;
    s32 cnt;
    s16 breakMdlId;

    if (work->unk38 == 60) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 2; i++) {
                Hu3DParManAttrSet(lbl_1_bss_2A[j][i], 1);
            }
        }
    }
    if (work->unk38 == 90) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 2; i++) {
                Hu3DParManKill(lbl_1_bss_2A[j][i]);
            }
        }
    }
    if (work->unk38 == 120) {
        for (j = 0; j < 4; j++) {
            Hu3DModelKill(work->obj->mdlId[j + 13]);
        }
    }
    if (work->unk38 == 315) {
        Hu3DModelKill(work->obj->mdlId[10]);
        Hu3DModelKill(work->obj->mdlId[11]);
        Hu3DModelKill(work->obj->mdlId[12]);
    }
    if (work->unk38 == 320) {
        fn_1_2A7C(1, work);
    }
    MgSeqModeGet() == 5;
    if (MgSeqModeGet() == 7) {
        work->unk38 = 0;
        fn_1_140(obj, fn_1_3EA8);
        return;
    }
    cnt = 0;
    for (j = 0; j < work->num; j++) {
        for (i = 0; i < 2; i++) {
            rock = &work->rock[j];
            breakMdlId = rock->breakMdlId[i];
            effMdlId = rock->effMdlId[i];
            if (breakMdlId != 0) {
                cnt++;
                if (Hu3DMotionEndCheck(breakMdlId)) {
                    Hu3DModelKill(breakMdlId);
                    rock->breakMdlId[i] = 0;
                    rock->breakF[i] = 1;
                    work->rest[i]--;
                    if (rock->unk38[i] == 2) {
                        rock->unk38[i] = 0;
                        work->score[i] += 3;
                        work->unk8[i]--;
                    }
                    else if (rock->unk38[i] == 1) {
                        rock->unk38[i] = 0;
                        work->score[i]++;
                    }
                    if (lbl_1_data_414[i]) {
                        MgScoreValueIntSet(lbl_1_data_414[i], work->score[i]);
                    }
                }
            }
            if (effMdlId != 0) {
                if (Hu3DMotionTimeGet(effMdlId) == 30.0f) {
                    Hu3DModelPosGet(effMdlId, &pos);
                    if (i == 0) {
                        if (rock->unk38[i] == 1) {
                            Hu3D3Dto2D(&pos, 1, &out1);
                            if (out1.x > 384.0f) {
                                pan1 = 64;
                            }
                            else if (out1.x < 191.0f) {
                                pan1 = 48;
                            }
                            else {
                                pan1 = 48.0f + (16.0f * (out1.x - 191.0f)) / 193.0f;
                            }
                            HuAudFXPlayVolPan(0x5D4, 127, pan1);
                        }
                        else {
                            Hu3D3Dto2D(&pos, 1, &out2);
                            if (out2.x > 384.0f) {
                                pan2 = 64;
                            }
                            else if (out2.x < 191.0f) {
                                pan2 = 48;
                            }
                            else {
                                pan2 = 48.0f + (16.0f * (out2.x - 191.0f)) / 193.0f;
                            }
                            HuAudFXPlayVolPan(0x5D5, 127, pan2);
                        }
                    }
                    else {
                        if (rock->unk38[i] == 1) {
                            Hu3D3Dto2D(&pos, 2, &out3);
                            if (out3.x > 384.0f) {
                                pan3 = 80;
                            }
                            else if (out3.x < 191.0f) {
                                pan3 = 64;
                            }
                            else {
                                pan3 = 64.0f + (16.0f * (out3.x - 191.0f)) / 193.0f;
                            }
                            HuAudFXPlayVolPan(0x5D4, 127, pan3);
                        }
                        else {
                            Hu3D3Dto2D(&pos, 2, &out4);
                            if (out4.x > 384.0f) {
                                pan4 = 80;
                            }
                            else if (out4.x < 191.0f) {
                                pan4 = 64;
                            }
                            else {
                                pan4 = 64.0f + (16.0f * (out4.x - 191.0f)) / 193.0f;
                            }
                            HuAudFXPlayVolPan(0x5D5, 127, pan4);
                        }
                    }
                }
                if (Hu3DMotionEndCheck(effMdlId)) {
                    Hu3DModelKill(effMdlId);
                    rock->effMdlId[i] = 0;
                }
            }
        }
    }
    if (MgSeqModeGet() == 6 && MgSeqFrameNoGet() >= 36 && cnt == 0) {
        lbl_1_bss_10 = 1;
    }
    work->unk38++;
}

void fn_1_3EA8(OMOBJ *obj)
{
    M728_GAME *work = obj->data;
    M728_ROCK *rock;
    s32 j;
    M728_ROCK *rock2;
    s32 i;
    s16 breakMdlId;
    s16 effMdlId;

    work->unk38++;
    if (work->unk38 >= 60 && lbl_1_bss_12 != -1) {
        if (lbl_1_bss_12 != 2) {
            Hu3DModelAttrReset(work->obj->mdlId[3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->obj->mdlId[3], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(work->obj->mdlId[3], HU3D_MOTATTR_PAUSE);
            for (j = 0; j < work->num; j++) {
                rock = &work->rock[j];
                MgActorColMapMaskSet(rock->no[0], 0);
                MgActorColMapMaskSet(rock->no[1], 0);
                Hu3DModelAttrSet(rock->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(rock->mdlId[1], HU3D_ATTR_DISPOFF);
                for (i = 0; i < 2; i++) {
                    breakMdlId = rock->breakMdlId[i];
                    effMdlId = rock->effMdlId[i];
                    if (breakMdlId != 0) {
                        Hu3DModelAttrSet(breakMdlId, HU3D_ATTR_DISPOFF);
                    }
                    if (effMdlId != 0) {
                        Hu3DModelAttrSet(effMdlId, HU3D_ATTR_DISPOFF);
                    }
                }
            }
            for (j = 0; j < work->num2; j++) {
                rock2 = &work->rock2[j];
                MgActorColMapMaskSet(rock2->no[0], 0);
                MgActorColMapMaskSet(rock2->no[1], 0);
                Hu3DModelAttrSet(rock2->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(rock2->mdlId[1], HU3D_ATTR_DISPOFF);
            }
        }
        fn_1_140(obj, NULL);
        return;
    }
}

void fn_1_4074(s16 no, M728_ROCK *rock)
{
    s16 i = no;
    s32 cam;
    s32 cam2;
    s32 n;

    rock->breakMdlId[i] = Hu3DModelLink(lbl_1_bss_44->mdlId);
    Hu3DModelPosSetV(rock->breakMdlId[i], &rock->pos);
    Hu3DModelRotSetV(rock->breakMdlId[i], &rock->rot);
    Hu3DModelAttrReset(rock->breakMdlId[i], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(rock->breakMdlId[i], HU3D_ATTR_DISPOFF);
    if (i == 0) {
        cam = 1;
    }
    else {
        cam = 2;
    }
    Hu3DModelCameraSet(rock->breakMdlId[i], cam);
    n = rock->unk38[i];
    if (n > 0) {
        rock->effMdlId[i] = Hu3DModelLink(lbl_1_bss_44->effMdlId[n - 1]);
        Hu3DModelPosSetV(rock->effMdlId[i], &rock->pos);
        Hu3DModelAttrReset(rock->effMdlId[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(rock->effMdlId[i], HU3D_ATTR_DISPOFF);
        if (i == 0) {
            cam2 = 1;
        }
        else {
            cam2 = 2;
        }
        Hu3DModelCameraSet(rock->effMdlId[i], cam2);
    }
    MgActorColMapMaskSet(rock->no[i], 0);
    Hu3DModelAttrSet(rock->mdlId[i], HU3D_ATTR_DISPOFF);
    rock->type[i] = 0;
}

void fn_1_4268(MGPLAYER *player)
{
    float speed;
    s16 motNo;

    if (player->actor->colGroundAttr & 0x407F) {
        if (MgPlayerAttrCheck(player, MGPLAYER_ATTR_COMSTK) == 0 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
            MgPlayerModeSet(player, MGPLAYER_MODE_PUNCH);
        }
        else if (player->actionFlag & MGPLAYER_ACTFLAG_WALK) {
            speed = player->actor->push.x * player->actor->push.x + player->actor->push.z * player->actor->push.z;
            if (speed > 25.0f) {
                motNo = 2;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.6f;
            }
            else if (speed > 0.001) {
                motNo = 1;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.1f;
            }
            else {
                motNo = 0;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.1f;
            }
            if (player->motNo != motNo) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[motNo], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = motNo;
            }
        }
    }
    CharMotionSpeedSet(player->charNo, lbl_1_bss_18[player->playerNo]->motSpeed);
    Hu3DMotionSpeedSet(player->actor->mdlId, lbl_1_bss_18[player->playerNo]->motSpeed);
}

void fn_1_44A0(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            if (player->motNo != 3) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[3], 0.0f, 5.0f, 0);
                player->motNo = 3;
            }
            player->timer = 36.0f;
            MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            player->subMode = 1;
            break;
        case 1:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            }
            else {
                MgPlayerAttrReset(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                player->subMode = 2;
            }
            break;
        case 2:
            if (player->motNo != 0) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = 0;
            }
            MgPlayerModeSet(player, MGPLAYER_MODE_WALK);
            break;
    }
}

void fn_1_45FC(M728_PLAYER *work, s32 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_4678(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;
    s32 camBit;
    char *hook;
    MGACTOR_PARAM param = { 0.0f, 0.0f, 0, 0, NULL, 0, 0, NULL };

    work->unk30 = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->team = (GwPlayerConf[work->no].grpNo == 0) ? 0 : 1;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->unk34 = 0;
    work->winF = 0;
    camBit = (work->team == 0) ? 1 : 2;
    if (work->team == 0) {
        work->startNo = 0;
    }
    else {
        work->startNo = lbl_1_bss_14++;
    }
    param.height = 150.0f;
    param.radius = 80.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, camBit, 1, lbl_1_data_5C4);
    MgPlayerModeFuncSet(work->player, lbl_1_data_5E4);
    work->motSpeed = 1.1f;
    work->type = GwPlayerConf[work->no].type;
    work->unk44 = 0;
    work->unk66 = 0;
    work->unk68 = 0;
    work->unk6C = work->unk70 = NULL;
    MgPlayerComStkOn(work->player);
    MgActorColMaskSet(work->player->actor, (work->team == 0) ? 1 : 2);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    hook = CharModelItemHookGet(work->charNo, 4, 0);
    if (work->team == 0) {
        work->hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0014), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        work->hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x6A0015), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelHookSet(work->player->actor->mdlId, hook, work->hookMdlId);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    Hu3DModelShadowSet(work->hookMdlId);
    MgActorPosSet(work->player->actor, &lbl_1_data_4F4[work->startNo]);
    work->pos = lbl_1_data_4F4[work->startNo];
    work->pos.y = 0.0f;
    MgActorRotYSet(work->player->actor, 180.0f);
    if (work->motNo != 0) {
        work->motNo = 0;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
    }
    work->player->actor->gravity = 0.0f;
    Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_140(obj, fn_1_4C44);
}

void fn_1_4A80(M728_PLAYER *work)
{
    HuVecF pos;
    HuVecF parPos;

    Hu3DMotionCalc(lbl_1_bss_44->obj->mdlId[work->startNo + 13]);
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-null-ride01", &pos);
    pos.z += -60.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    MgActorRotYSet(work->player->actor, 180.0f);
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    work->ridePos = pos;
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-tr-tiya", &parPos);
    Hu3DParManPosSet(lbl_1_bss_2A[work->startNo][0], parPos.x, parPos.y, parPos.z);
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-tr-tiya2", &parPos);
    Hu3DParManPosSet(lbl_1_bss_2A[work->startNo][1], parPos.x, parPos.y, parPos.z);
}

static inline void fn_1_45FCInline(M728_PLAYER *work, s32 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

static inline void fn_1_3DCInline(s16 cameraBit, HuVecF *pos, s16 seId)
{
    s16 pan;
    HuVecF out;

    Hu3D3Dto2D(pos, cameraBit, &out);
    if (cameraBit == 1) {
        if (out.x > 384.0f) {
            pan = 64;
        }
        else if (out.x < 191.0f) {
            pan = 48;
        }
        else {
            pan = 48.0f + (16.0f * (out.x - 191.0f)) / 193.0f;
        }
    }
    else {
        if (out.x > 384.0f) {
            pan = 80;
        }
        else if (out.x < 191.0f) {
            pan = 64;
        }
        else {
            pan = 64.0f + (16.0f * (out.x - 191.0f)) / 193.0f;
        }
    }
    HuAudFXPlayVolPan(seId, 127, pan);
}

static inline void fn_1_1FA8Inline(s32 no, s16 linkMdlId)
{
    HuVecF pos;

    pos.y = 0.0f;
    pos.z = lbl_1_data_528;
    switch (no) {
        case 1:
            pos.x = -170.0f;
            break;
        case 3:
            pos.x = 170.0f;
            break;
        default:
            pos.x = 0.0f;
            break;
    }
    lbl_1_bss_44->linkMdlId[no] = Hu3DModelLink(linkMdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId[no], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId[no], &pos);
    Hu3DModelShadowSet(lbl_1_bss_44->linkMdlId[no]);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId[no], (no == 0) ? 1 : 2);
}

static inline void fn_1_2108Inline(s32 no, s16 linkMdlId)
{
    HuVecF pos;

    pos.y = 0.0f;
    pos.z = lbl_1_data_528;
    switch (no) {
        case 1:
            pos.x = -170.0f;
            break;
        case 3:
            pos.x = 170.0f;
            break;
        default:
            pos.x = 0.0f;
            break;
    }
    lbl_1_bss_44->linkMdlId2[no] = Hu3DModelLink(linkMdlId);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId2[no], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_44->linkMdlId2[no], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(lbl_1_bss_44->linkMdlId2[no], 0);
    Hu3DMotionCalc(lbl_1_bss_44->linkMdlId2[no]);
    Hu3DModelPosSetV(lbl_1_bss_44->linkMdlId2[no], &pos);
    Hu3DModelCameraSet(lbl_1_bss_44->linkMdlId2[no], (no == 0) ? 1 : 2);
}

static inline void fn_1_4A80Inline(M728_PLAYER *work)
{
    HuVecF pos;
    HuVecF parPos;

    Hu3DMotionCalc(lbl_1_bss_44->obj->mdlId[work->startNo + 13]);
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-null-ride01", &pos);
    pos.z += -60.0f;
    MgActorPosSetRaw(work->player->actor, &pos);
    MgActorRotYSet(work->player->actor, 180.0f);
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    work->ridePos = pos;
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-tr-tiya", &parPos);
    Hu3DParManPosSet(lbl_1_bss_2A[work->startNo][0], parPos.x, parPos.y, parPos.z);
    Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[work->startNo + 13], "mg728-tr-tiya2", &parPos);
    Hu3DParManPosSet(lbl_1_bss_2A[work->startNo][1], parPos.x, parPos.y, parPos.z);
}

static inline void fn_1_4C44SePos(s32 no, HuVecF *pos)
{
    switch (no) {
        case 1:
            pos->x = -170.0f;
            break;
        case 3:
            pos->x = 170.0f;
            break;
        default:
            pos->x = 0.0f;
            break;
    }
    pos->y = 0.0f;
    pos->z = lbl_1_data_528;
}

void fn_1_4C44(OMOBJ *obj)
{
    M728_PLAYER *work;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    HuVecF sePos;
    HuVecF parPos;
    float t;
    float mid;
    float k;
    float dx;
    float dz;
    float angle;

    work = obj->data;
    work->unk30++;
    if (work->unk30 < 60) {
        fn_1_4A80Inline(work);
    } else if (work->unk30 == 60) {
        fn_1_4A80Inline(work);
        omVibrate(work->player->playerNo, 7, 7, 3);
        work->ridePos.y += 20.0f;
        work->ridePos.z -= 10.0f;
        pos = work->ridePos;
        MgActorPosSetRaw(work->player->actor, &pos);
    } else if (work->unk30 == 61) {
        work->ridePos.y += 20.0f;
        work->ridePos.z -= 10.0f;
        pos = work->ridePos;
        MgActorPosSetRaw(work->player->actor, &pos);
    } else if (work->unk30 < 112) {
        pos.x = work->ridePos.x;
        pos.z = work->ridePos.z + ((work->unk30 - 52) * (lbl_1_data_4F4[work->startNo].z - work->ridePos.z)) / 60.0f;
        mid = (work->ridePos.z + lbl_1_data_4F4[work->startNo].z) * 0.5f;
        k = 200.0f / ((mid - lbl_1_data_4F4[work->startNo].z) * (mid - lbl_1_data_4F4[work->startNo].z));
        pos.y = 200.0f - k * ((mid - pos.z) * (mid - pos.z));
        MgActorPosSetRaw(work->player->actor, &pos);
    } else if (work->unk30 == 112) {
        omVibrate(work->player->playerNo, 4, 7, 3);
        MgActorPosSetRaw(work->player->actor, &lbl_1_data_4F4[work->startNo]);
        work->pos = lbl_1_data_4F4[work->startNo];
        work->pos.y = 0.0f;
    } else if (work->unk30 == 120) {
        MgPlayerModeSet(work->player, 3);
    } else if (work->unk30 < 300) {
        if (work->unk30 - 120 == 18) {
            Hu3DModelKill(lbl_1_bss_44->linkMdlId[work->startNo]);
            lbl_1_bss_44->linkMdlId[work->startNo] = 0;
            if (work->startNo == 0) {
                sePos.x = 0.0f;
                sePos.y = 0.0f;
                sePos.z = lbl_1_data_528;
                fn_1_3DCInline(1, &sePos, 0x5D1);
                omVibrate(work->player->playerNo, 10, 7, 3);
                fn_1_2108Inline(work->startNo, lbl_1_bss_44->mdlId);
            } else {
                fn_1_4C44SePos(work->startNo, &sePos);
                fn_1_3DCInline(2, &sePos, 0x5D2);
                omVibrate(work->player->playerNo, 5, 7, 3);
                fn_1_1FA8Inline(work->startNo, lbl_1_bss_44->unk1E);
            }
        } else if (work->unk30 - 120 == 56) {
            if (work->startNo != 0) {
                MgPlayerModeSet(work->player, 3);
            }
        } else if (work->unk30 - 120 == 74) {
            if (work->startNo != 0) {
                Hu3DModelKill(lbl_1_bss_44->linkMdlId[work->startNo]);
                lbl_1_bss_44->linkMdlId[work->startNo] = 0;
                fn_1_4C44SePos(work->startNo, &sePos);
                fn_1_3DCInline(2, &sePos, 0x5D2);
                omVibrate(work->player->playerNo, 5, 7, 3);
                fn_1_1FA8Inline(work->startNo, lbl_1_bss_44->unk20);
            }
        } else if (work->unk30 - 120 == 112) {
            if (work->startNo != 0) {
                MgPlayerModeSet(work->player, 3);
            }
        } else if (work->unk30 - 120 == 130) {
            if (work->startNo != 0) {
                Hu3DModelKill(lbl_1_bss_44->linkMdlId[work->startNo]);
                lbl_1_bss_44->linkMdlId[work->startNo] = 0;
                fn_1_4C44SePos(work->startNo, &sePos);
                fn_1_3DCInline(2, &sePos, 0x5D1);
                omVibrate(work->player->playerNo, 10, 7, 3);
                fn_1_2108Inline(work->startNo, lbl_1_bss_44->mdlId);
            }
        }
        if (lbl_1_bss_44->linkMdlId2[work->startNo] != 0 && Hu3DMotionEndCheck(lbl_1_bss_44->linkMdlId2[work->startNo])) {
            Hu3DModelKill(lbl_1_bss_44->linkMdlId2[work->startNo]);
            lbl_1_bss_44->linkMdlId2[work->startNo] = 0;
        }
    } else if (work->unk30 == 300) {
        MgActorColAttrSet(work->player->actor, 6);
        fn_1_45FCInline(work, 1, 1.0f, HU3D_MOTATTR_LOOP);
    } else if (work->unk30 <= 400) {
        if (work->unk30 < 340) {
            t = (work->unk30 - 300) / 40.0f;
            pos.z = lbl_1_data_4F4[work->startNo].z - lbl_1_data_524 * t;
            pos.x = lbl_1_data_4F4[work->startNo].x;
            MgActorPosSetRaw(work->player->actor, &pos);
            work->pos = pos;
        } else {
            t = (work->unk30 - 340) / 60.0f;
            pos.z = (lbl_1_data_4F4[work->startNo].z - lbl_1_data_524)
                + t * (lbl_1_data_52C[work->startNo].z - (lbl_1_data_4F4[work->startNo].z - lbl_1_data_524));
            pos.x = lbl_1_data_4F4[work->startNo].x + t * (lbl_1_data_52C[work->startNo].x - lbl_1_data_4F4[work->startNo].x);
            MgActorPosSetRaw(work->player->actor, &pos);
            work->pos = pos;
            dx = lbl_1_data_52C[work->startNo].x - lbl_1_data_4F4[work->startNo].x;
            dz = lbl_1_data_52C[work->startNo].z - (lbl_1_data_4F4[work->startNo].z - lbl_1_data_524);
            angle = atan2(dz, dx);
            MgActorRotYSet(work->player->actor, 90.0 + 180.0 * (-angle / M_PI));
        }
        if (work->unk30 == 400) {
            MgActorRotYSet(work->player->actor, 180.0f);
            fn_1_45FCInline(work, 0, 5.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (MgSeqModeGet() == 5) {
        MgActorColAttrReset(work->player->actor, 6);
        work->player->actor->gravity = 150.0f;
        work->unk30 = 0;
        fn_1_140(obj, fn_1_63BC);
    }
}

void fn_1_63BC(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        MgPlayerComStkOff(work->player);
        fn_1_140(obj, fn_1_689C);
        return;
    }
}

void fn_1_7B8C(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_7BDC);
        return;
    }
}

void fn_1_7BDC(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;

    if (work->winF) {
        if (work->motNo != 5) {
            work->motNo = 5;
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
        }
    }
    else {
        if (work->motNo != 6) {
            work->motNo = 6;
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
        }
    }
}

void fn_1_7CB0(M728_PLAYER *work, M728_ROCK *val)
{
    if (work->unk6C != NULL) {
        if (work->unk70 != NULL) {
            work->unk6C = work->unk70;
            work->unk70 = val;
        }
        else {
            work->unk70 = val;
        }
    }
    else {
        if (work->unk70 != NULL) {
            work->unk6C = work->unk70;
            work->unk70 = val;
        }
        else {
            work->unk6C = val;
        }
    }
}

#pragma auto_inline on
s16 fn_1_7D10(M728_PLAYER *work, M728_ROCK *val)
{
    if (work->unk6C == val || work->unk70 == val) {
        return TRUE;
    }
    else {
        return FALSE;
    }
}

void fn_1_7D38(M728_PLAYER *work)
{
    work->unk6C = work->unk70 = NULL;
}

M728_ROCK *fn_1_6418(M728_PLAYER *work)
{
    M728_ROCK *rock;
    HuVecF *actorPos;
    s32 i;
    float rotY;
    float dx;
    float dz;
    HuVecF pos;

    actorPos = &work->player->actor->pos;
    rotY = work->player->actor->rotY;
    pos.x = 80.0 * HuSin(rotY);
    pos.y = 0.0f;
    pos.z = 80.0 * HuCos(rotY);
    pos.x += actorPos->x;
    pos.y += actorPos->y;
    pos.z += actorPos->z;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[work->team] != 0) {
            dx = pos.x - rock->pos.x;
            dz = pos.z - rock->pos.z;
            if (dx < 10.0f + lbl_1_bss_58 && -dx < 10.0f + lbl_1_bss_58 && dz < 10.0f + lbl_1_bss_58 && -dz < 10.0f + lbl_1_bss_58) {
                return rock;
            }
        }
    }
    return NULL;
}

M728_ROCK *fn_1_6664(M728_PLAYER *work)
{
    M728_ROCK *rock;
    HuVecF *actorPos;
    s32 i;
    float rotY;
    float dx;
    float dz;
    HuVecF pos;

    actorPos = &work->player->actor->pos;
    rotY = work->player->actor->rotY;
    pos.x = 80.0 * HuSin(rotY);
    pos.y = 0.0f;
    pos.z = 80.0 * HuCos(rotY);
    pos.x += actorPos->x;
    pos.y += actorPos->y;
    pos.z += actorPos->z;
    for (i = 0; i < lbl_1_bss_44->num2; i++) {
        rock = &lbl_1_bss_44->rock2[i];
        dx = pos.x - rock->pos.x;
        dz = pos.z - rock->pos.z;
        if (dx < 10.0f + lbl_1_bss_58 && -dx < 10.0f + lbl_1_bss_58 && dz < 10.0f + lbl_1_bss_58 && -dz < 10.0f + lbl_1_bss_58) {
            return rock;
        }
    }
    return NULL;
}

static inline M728_ROCK *fn_1_6418Inline(M728_PLAYER *work)
{
    M728_ROCK *rock;
    HuVecF *actorPos;
    s32 i;
    float rotY;
    float dx;
    float dz;
    HuVecF pos;

    actorPos = &work->player->actor->pos;
    rotY = work->player->actor->rotY;
    pos.x = 80.0 * HuSin(rotY);
    pos.y = 0.0f;
    pos.z = 80.0 * HuCos(rotY);
    pos.x += actorPos->x;
    pos.y += actorPos->y;
    pos.z += actorPos->z;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[work->team] != 0) {
            dx = pos.x - rock->pos.x;
            dz = pos.z - rock->pos.z;
            if (dx < 10.0f + lbl_1_bss_58 && -dx < 10.0f + lbl_1_bss_58 && dz < 10.0f + lbl_1_bss_58 && -dz < 10.0f + lbl_1_bss_58) {
                return rock;
            }
        }
    }
    return NULL;
}

static inline M728_ROCK *fn_1_6664Inline(M728_PLAYER *work)
{
    M728_ROCK *rock;
    HuVecF *actorPos;
    s32 i;
    float rotY;
    float dx;
    float dz;
    HuVecF pos;

    actorPos = &work->player->actor->pos;
    rotY = work->player->actor->rotY;
    pos.x = 80.0 * HuSin(rotY);
    pos.y = 0.0f;
    pos.z = 80.0 * HuCos(rotY);
    pos.x += actorPos->x;
    pos.y += actorPos->y;
    pos.z += actorPos->z;
    for (i = 0; i < lbl_1_bss_44->num2; i++) {
        rock = &lbl_1_bss_44->rock2[i];
        dx = pos.x - rock->pos.x;
        dz = pos.z - rock->pos.z;
        if (dx < 10.0f + lbl_1_bss_58 && -dx < 10.0f + lbl_1_bss_58 && dz < 10.0f + lbl_1_bss_58 && -dz < 10.0f + lbl_1_bss_58) {
            return rock;
        }
    }
    return NULL;
}

static inline void fn_1_689CBreak(s16 no, M728_ROCK *rock)
{
    s32 effNo;

    rock->breakMdlId[no] = Hu3DModelLink(lbl_1_bss_44->mdlId);
    Hu3DModelPosSetV(rock->breakMdlId[no], &rock->pos);
    Hu3DModelRotSetV(rock->breakMdlId[no], &rock->rot);
    Hu3DModelAttrReset(rock->breakMdlId[no], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(rock->breakMdlId[no], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(rock->breakMdlId[no], (no == 0) ? 1 : 2);
    if ((effNo = rock->unk38[no]) > 0) {
        rock->effMdlId[no] = Hu3DModelLink(lbl_1_bss_44->effMdlId[effNo - 1]);
        Hu3DModelPosSetV(rock->effMdlId[no], &rock->pos);
        Hu3DModelAttrReset(rock->effMdlId[no], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(rock->effMdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(rock->effMdlId[no], (no == 0) ? 1 : 2);
    }
    MgActorColMapMaskSet(rock->no[no], 0);
    Hu3DModelAttrSet(rock->mdlId[no], HU3D_ATTR_DISPOFF);
    rock->type[no] = 0;
}

void fn_1_689C(OMOBJ *obj)
{
    M728_PLAYER *work;
    M728_ROCK *rock;
    M728_ROCK *rock2;
    s32 idx;
    s32 idx2;
    s16 camBit;
    float rotY;
    HuVecF hitPos;
    HuVecF hitRot;
    HuVecF pos;

    work = obj->data;
    if (work->player->mode == 3) {
        if (work->unk34 == 0) {
            work->unk34 = 2;
            work->unk36 = 0;
        }
        else if (work->unk34 == 2) {
            if (work->unk36 == 18) {
                rock = fn_1_6418Inline(work);
                if (rock != NULL) {
                    if (work->startNo == 0) {
                        idx = 0;
                        rock->unk34[idx] = 3;
                    }
                    else {
                        idx = 1;
                        rock->unk34[idx]++;
                    }
                    if (rock->unk34[idx] >= 3) {
                        if (work->team == 0) {
                            fn_1_3DCInline(1, &rock->pos, 0x5D1);
                        }
                        else {
                            fn_1_3DCInline(2, &rock->pos, 0x5D1);
                        }
                        fn_1_689CBreak(work->team, rock);
                        omVibrate(work->player->playerNo, 10, 7, 3);
                        work->unk34 = 1;
                    }
                    else if (rock->unk34[idx] >= 1) {
                        fn_1_3DCInline(2, &rock->pos, 0x5D2);
                        omVibrate(work->player->playerNo, 5, 7, 3);
                        Hu3DModelKill(rock->mdlId[idx]);
                        if (rock->unk34[idx] == 1) {
                            rock->mdlId[idx] = Hu3DModelLink(lbl_1_bss_44->unk1E);
                        }
                        else {
                            rock->mdlId[idx] = Hu3DModelLink(lbl_1_bss_44->unk20);
                        }
                        Hu3DModelAttrSet(rock->mdlId[idx], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(rock->mdlId[idx], HU3D_ATTR_DISPOFF);
                        Hu3DModelPosSetV(rock->mdlId[idx], &rock->pos);
                        Hu3DModelRotSetV(rock->mdlId[idx], &rock->rot);
                        Hu3DModelShadowSet(rock->mdlId[idx]);
                        Hu3DModelCameraSet(rock->mdlId[idx], (idx == 0) ? 1 : 2);
                    }
                }
            }
            if (work->unk36 == 14) {
                rock2 = fn_1_6664Inline(work);
                if (rock2 != NULL) {
                    if (work->startNo == 0) {
                        idx2 = 0;
                    }
                    else {
                        idx2 = 1;
                    }
                    if (work->team == 0) {
                        fn_1_3DCInline(1, &rock2->pos, 0x5D3);
                    }
                    else {
                        fn_1_3DCInline(2, &rock2->pos, 0x5D3);
                    }
                    omVibrate(work->player->playerNo, 15, 7, 3);
                    CharModelAttrSet(work->player->charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrSet(work->player->charNo, HU3D_MOTATTR_REV);
                    CharModelAttrReset(work->player->charNo, HU3D_MOTATTR_PAUSE);
                    if (work->startNo == 0) {
                        camBit = 1;
                    }
                    else {
                        camBit = 2;
                    }
                    MgActorPosGet(work->player->actor, &hitPos);
                    hitPos.y = 200.0f;
                    MgActorRotYGet(work->player->actor, &rotY);
                    hitPos.x += 80.0 * HuSin(rotY);
                    hitPos.z += 80.0 * HuCos(rotY);
                    hitRot.z = 0.0f;
                    hitRot.y = 180.0f + rotY;
                    hitRot.x = 0.0f;
                    CharEffectHitCreate(camBit, &hitPos, &hitRot);
                }
            }
            work->unk36++;
        }
    }
    else {
        work->unk34 = 0;
        work->unk36 = 0;
        if (work->type != 0) {
            fn_1_8A9C(obj);
        }
    }
    MgActorPosGet(work->player->actor, &pos);
    if (work->pos.z < pos.z && pos.z > lbl_1_bss_48) {
        pos.z = lbl_1_bss_48 - 5.0f;
    }
    if (work->pos.z > pos.z && pos.z < lbl_1_bss_4C) {
        pos.z = 5.0f + lbl_1_bss_4C;
    }
    if (work->pos.x < pos.x && pos.x > lbl_1_bss_50) {
        pos.x = lbl_1_bss_50 - 5.0f;
    }
    if (work->pos.x > pos.x && pos.x < lbl_1_bss_54) {
        pos.x = 5.0f + lbl_1_bss_54;
    }
    work->pos = pos;
    MgActorPosSetRaw(work->player->actor, &pos);
    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        MgActorRotYGet(work->player->actor, &work->unk10);
        fn_1_45FCInline(work, 0, 1.0f, HU3D_MOTATTR_LOOP);
        work->unk30 = 0;
        fn_1_140(obj, fn_1_7840);
    }
}

void fn_1_7A78(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;
    HuVecF pos;

    work->unk30++;
    if (work->unk30 == 60) {
        if (work->winF) {
            Hu3DModelCameraSet(work->player->actor->mdlId, 1);
            Hu3DModelObjPosGet(lbl_1_bss_44->obj->mdlId[1], lbl_1_data_584[work->startNo], &pos);
            MgActorPosSet(work->player->actor, &pos);
        }
        else {
            Hu3DModelCameraSet(work->player->actor->mdlId, 2);
        }
        MgActorRotYSet(work->player->actor, 0.0f);
    }
    if (MgSeqModeGet() == 8) {
        MgPlayerDespawn(work->player);
        fn_1_140(obj, fn_1_7BDC);
        return;
    }
}

M728_ROCK *fn_1_7D48(M728_PLAYER *work)
{
    M728_ROCK *rock = NULL;
    s16 i;
    s16 no;

    for (i = 0; i < 32; i++) {
        no = frandmod(lbl_1_bss_44->num);
        if (no < lbl_1_bss_44->num) {
            rock = &lbl_1_bss_44->rock[no];
            if (fn_1_7D10(work, rock)) {
                rock = NULL;
            }
            else if (rock->type[work->team] != 0) {
                break;
            }
        }
    }
    return rock;
}

M728_ROCK *fn_1_7E30(M728_PLAYER *work)
{
    M728_ROCK *rock;
    float minDist;
    float dist;
    HuVecF dir;
    M728_ROCK *best;
    s16 i;

    best = NULL;
    minDist = 3.4028235e38f;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[0] == 0) {
            continue;
        }
        if (work->unk44 == rock) {
            continue;
        }
        if (fn_1_7D10(work, rock)) {
            continue;
        }
        VECSubtract(&rock->pos, &work->pos, &dir);
        dir.y = 0.0f;
        dist = VECSquareMag(&dir);
        if (dist < minDist) {
            minDist = dist;
            best = rock;
        }
    }
    return best;
}

s32 fn_1_812C(M728_PLAYER *work)
{
    return lbl_1_data_30[work->team][work->comDif][0] + (s16)(lbl_1_data_30[work->team][work->comDif][0] * (0.5f - frandf()));
}

s32 fn_1_81F8(M728_PLAYER *work)
{
    return lbl_1_data_30[work->team][work->comDif][2] + (s16)(lbl_1_data_30[work->team][work->comDif][2] * (0.5f - frandf()));
}

M728_ROCK *fn_1_7F5C(M728_PLAYER *work)
{
    M728_ROCK *rock;
    float minDist;
    float dist;
    HuVecF dir;
    s16 j;
    M728_ROCK *best;
    s16 i;
    s16 taken;

    best = NULL;
    minDist = 3.4028235e38f;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[1] == 0) {
            continue;
        }
        taken = FALSE;
        if (work->unk44 == rock) {
            continue;
        }
        if (fn_1_7D10(work, rock)) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_18[j]->team != 0 && work->startNo != lbl_1_bss_18[j]->startNo && lbl_1_bss_18[j]->unk44 == rock) {
                taken = TRUE;
                break;
            }
        }
        if (taken) {
            continue;
        }
        VECSubtract(&rock->pos, &work->pos, &dir);
        dir.y = 0.0f;
        dist = VECSquareMag(&dir);
        if (dist < minDist) {
            minDist = dist;
            best = rock;
        }
    }
    return best;
}

s32 fn_1_8858(M728_PLAYER *work)
{
    HuVecF pos;
    HuVecF other;
    HuVecF dir;
    s32 i;

    if (work->team == 0) {
        return FALSE;
    }
    pos = work->pos;
    pos.y = 0.0f;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i]->team != 0 && work->startNo != lbl_1_bss_18[i]->startNo) {
            other = lbl_1_bss_18[i]->pos;
            other.y = 0.0f;
            VECSubtract(&pos, &other, &dir);
            if (VECSquareMag(&dir) < 7225.0f) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

M728_ROCK *fn_1_8994(M728_PLAYER *work)
{
    s16 i;
    M728_ROCK *rock;
    float minDist;
    float dist;
    HuVecF dir;
    M728_ROCK *best;

    best = NULL;
    minDist = 3.4028235e38f;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[work->team] == 0) {
            continue;
        }
        VECSubtract(&rock->pos, &work->pos, &dir);
        dir.y = 0.0f;
        dist = VECSquareMag(&dir);
        if (dist < minDist) {
            minDist = dist;
            best = rock;
        }
    }
    return best;
}

void fn_1_7840(OMOBJ *obj)
{
    M728_PLAYER *work = obj->data;
    s16 camBit;
    HuVecF pos;

    work->unk30++;
    if (work->unk30 == 1) {
        if (work->motNo != 1) {
            work->motNo = 1;
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[1], 0.0f, 1.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (work->unk30 <= 45) {
        MgActorRotYSet(work->player->actor, (work->unk10 * (45 - work->unk30)) / 45.0f);
    }
    if (work->unk30 == 60) {
        if (work->startNo == 0) {
            camBit = 1;
        }
        else {
            camBit = 2;
        }
        Hu3DModelObjPosGet(work->player->actor->mdlId, "f-itemhook-r", &pos);
        pos.y += 100.0f;
        CharEffectSmokeCreateScale(camBit, &pos, 1.0f);
        Hu3DModelHookReset(work->player->actor->mdlId);
        Hu3DModelAttrSet(work->hookMdlId, HU3D_ATTR_DISPOFF);
    }
    if (work->unk30 == 70) {
        if (work->motNo != 4) {
            work->motNo = 4;
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[4], 0.0f, 2.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (MgSeqModeGet() == 7) {
        work->unk30 = 0;
        if (lbl_1_bss_12 != 2) {
            fn_1_140(obj, fn_1_7A78);
            return;
        }
        else {
            fn_1_140(obj, fn_1_7B8C);
            return;
        }
    }
}

void fn_1_82C4(M728_PLAYER *work, s16 flag)
{
    HuVecF dir;
    HuVecF dir2;

    if (flag) {
        s32 team = work->team;
        MgActorPosGet(work->player->actor, &work->unk48);
        work->unk48.y = 0.0f;
        switch (flag) {
            case 1:
                if (work->unk48.x < (lbl_1_bss_6C + lbl_1_bss_70) / 2.0f) {
                    work->unk48.x += 2.0f * lbl_1_bss_58;
                }
                else {
                    work->unk48.x -= 2.0f * lbl_1_bss_58;
                }
                if (work->unk48.x < lbl_1_bss_70 - 100.0f) {
                    work->unk48.x = lbl_1_bss_70 - 100.0f;
                }
                else if (work->unk48.x > 100.0f + lbl_1_bss_6C) {
                    work->unk48.x = 100.0f + lbl_1_bss_6C;
                }
                if (work->unk48.z < (lbl_1_bss_64 + lbl_1_bss_68) / 2.0f) {
                    work->unk48.z += 2.0f * lbl_1_bss_58;
                }
                else {
                    work->unk48.z -= 2.0f * lbl_1_bss_58;
                }
                if (work->unk48.z < lbl_1_bss_68 - 100.0f) {
                    work->unk48.z = lbl_1_bss_68 - 100.0f;
                }
                else if (work->unk48.z > 100.0f + lbl_1_bss_64) {
                    work->unk48.z = 100.0f + lbl_1_bss_64;
                }
                break;
        }
        VECSubtract(&work->unk48, &work->player->actor->pos, &dir);
        work->unk54 = (s32)(1.4f * (VECMag(&dir) / 5.6f));
        work->unk56 = 0;
    }
    else {
        if (frandf() < lbl_1_data_B0[work->comDif]) {
            work->unk44 = fn_1_7D48(work);
        }
        else if (work->team == 0) {
            work->unk44 = fn_1_7E30(work);
        }
        else {
            work->unk44 = fn_1_7F5C(work);
        }
        if (work->unk44 != NULL) {
            VECSubtract(&work->unk44->pos, &work->player->actor->pos, &dir2);
            work->unk54 = (s32)(1.4f * (VECMag(&dir2) / 5.6f));
            work->unk56 = 0;
        }
    }
    work->unk68 = flag;
}

static inline s16 fn_1_812CInline(M728_PLAYER *work)
{
    return lbl_1_data_30[work->team][work->comDif][0] + (s16)(lbl_1_data_30[work->team][work->comDif][0] * (0.5f - frandf()));
}

static inline s16 fn_1_81F8Inline(M728_PLAYER *work)
{
    return lbl_1_data_30[work->team][work->comDif][2] + (s16)(lbl_1_data_30[work->team][work->comDif][2] * (0.5f - frandf()));
}

static inline void fn_1_7CB0Inline(M728_PLAYER *work, M728_ROCK *val)
{
    if (work->unk6C != NULL) {
        if (work->unk70 != NULL) {
            work->unk6C = work->unk70;
            work->unk70 = val;
        }
        else {
            work->unk70 = val;
        }
    }
    else {
        if (work->unk70 != NULL) {
            work->unk6C = work->unk70;
            work->unk70 = val;
        }
        else {
            work->unk6C = val;
        }
    }
}

static inline void fn_1_7D38Inline(M728_PLAYER *work)
{
    work->unk6C = work->unk70 = NULL;
}

static inline s32 fn_1_8858Inline(M728_PLAYER *work)
{
    HuVecF pos;
    HuVecF other;
    HuVecF dir;
    s32 i;

    if (work->team == 0) {
        return FALSE;
    }
    pos = work->pos;
    pos.y = 0.0f;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i]->team != 0 && work->startNo != lbl_1_bss_18[i]->startNo) {
            other = lbl_1_bss_18[i]->pos;
            other.y = 0.0f;
            VECSubtract(&pos, &other, &dir);
            if (VECSquareMag(&dir) < 7225.0f) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

static inline M728_ROCK *fn_1_8994Inline(M728_PLAYER *work)
{
    s16 i;
    M728_ROCK *rock;
    float minDist;
    float dist;
    HuVecF dir;
    M728_ROCK *best;

    best = NULL;
    minDist = 3.4028235e37f;
    for (i = 0; i < lbl_1_bss_44->num; i++) {
        rock = &lbl_1_bss_44->rock[i];
        if (rock->type[work->team] == 0) {
            continue;
        }
        VECSubtract(&rock->pos, &work->pos, &dir);
        dir.y = 0.0f;
        dist = VECSquareMag(&dir);
        if (dist < minDist) {
            minDist = dist;
            best = rock;
        }
    }
    return best;
}

void fn_1_8A9C(OMOBJ *obj)
{
    M728_PLAYER *work;
    u16 mesh;
    HuVecF pos;
    HuVecF dir;
    HuVecF rockPos;
    HuVecF move;

    work = obj->data;
    if (work->unk64 > 0) {
        work->unk64--;
        return;
    }
    if (work->unk68 != 0) {
        pos = work->player->actor->pos;
        pos.y = 0.0f;
        VECSubtract(&pos, &work->unk48, &dir);
        if (VECSquareMag(&dir) < 3600.0f) {
            work->unk68++;
            if (work->unk68 >= 3) {
                work->unk44 = NULL;
                work->unk68 = 0;
                return;
            }
            fn_1_82C4(work, work->unk68);
            return;
        }
        work->unk54--;
        if (work->unk54 <= 0) {
            work->unk64 = fn_1_812CInline(work);
            fn_1_82C4(work, 1);
            work->unk66 = 0;
            return;
        }
        if (work->player->actor->colGroundAttr & 0x100) {
            mesh = work->player->actor->colMesh;
            if (work->team == 1) {
                mesh -= 40;
            }
            if (mesh >= 1 && mesh < lbl_1_bss_44->num + 1) {
                work->unk44 = &lbl_1_bss_44->rock[mesh - 1];
                VECSubtract(&work->unk44->pos, &work->player->actor->pos, &dir);
                work->unk54 = (s32)(1.4f * (VECMag(&dir) / 5.6f));
                work->unk56 = 0;
                work->unk66 = 0;
                work->unk68 = 0;
                return;
            }
        }
        if (fn_1_8858Inline(work)) {
            fn_1_82C4(work, 1);
            work->unk66 = 0;
            return;
        }
        VECSubtract(&pos, &work->unk58, &move);
        move.y = 0.0f;
        if (VECSquareMag(&move) < 50.0f) {
            work->unk56++;
            if (work->unk56 > 10) {
                work->unk64 = fn_1_812CInline(work);
                fn_1_82C4(work, 1);
                work->unk66 = 0;
                return;
            }
        }
        else {
            work->unk58 = pos;
            work->unk56 = 0;
        }
        VECNormalize(&dir, &dir);
        VECScale(&dir, &dir, 80.0f);
        MgPlayerPadSet(work->player, -dir.x, dir.z, 0, 0);
        return;
    }
    if (work->unk44 == NULL) {
        fn_1_82C4(work, 0);
        work->unk66 = 1;
        return;
    }
    if (work->unk44->type[work->team] == 0) {
        work->unk44 = NULL;
        return;
    }
    rockPos = work->unk44->pos;
    pos = work->player->actor->pos;
    pos.y = 0.0f;
    rockPos.y = 0.0f;
    VECSubtract(&pos, &rockPos, &dir);
    if (dir.x < 80.0f + lbl_1_bss_58 && -dir.x < 80.0f + lbl_1_bss_58 && dir.z < 80.0f + lbl_1_bss_58 && -dir.z < 80.0f + lbl_1_bss_58) {
        if (fn_1_8994Inline(work) == work->unk44) {
            VECNormalize(&dir, &dir);
            VECScale(&dir, &dir, 80.0f);
            if (work->player->actor->colGroundAttr & 0x100) {
                mesh = work->player->actor->colMesh;
                if (work->team == 1) {
                    mesh -= 40;
                }
                if (mesh >= 1 && mesh < lbl_1_bss_44->num + 1) {
                    MgPlayerPadSet(work->player, -dir.x, dir.z, 0x100, 0x100);
                    work->unk64 = fn_1_81F8Inline(work);
                    if (work->unk66) {
                        fn_1_7D38Inline(work);
                    }
                    return;
                }
                MgPlayerPadSet(work->player, -dir.x, dir.z, 0, 0);
                return;
            }
            MgPlayerPadSet(work->player, -dir.x, dir.z, 0, 0);
            return;
        }
        work->unk44 = fn_1_8994Inline(work);
        rockPos = work->unk44->pos;
        VECSubtract(&pos, &rockPos, &dir);
        VECNormalize(&dir, &dir);
        VECScale(&dir, &dir, 80.0f);
        MgPlayerPadSet(work->player, -dir.x, dir.z, 0x100, 0x100);
        work->unk64 = fn_1_81F8Inline(work);
        if (work->unk66) {
            fn_1_7D38Inline(work);
        }
        return;
    }
    work->unk54--;
    if (work->unk54 <= 0) {
        work->unk64 = fn_1_812CInline(work);
        if (work->unk44 != NULL) {
            fn_1_7CB0Inline(work, work->unk44);
        }
        fn_1_82C4(work, 1);
        work->unk66 = 0;
        return;
    }
    if (work->player->actor->colGroundAttr & 0x100) {
        mesh = work->player->actor->colMesh;
        if (work->team == 1) {
            mesh -= 40;
        }
        if (mesh >= 1 && mesh < lbl_1_bss_44->num + 1) {
            work->unk44 = &lbl_1_bss_44->rock[mesh - 1];
            VECSubtract(&work->unk44->pos, &work->player->actor->pos, &dir);
            work->unk54 = (s32)(1.4f * (VECMag(&dir) / 5.6f));
            work->unk56 = 0;
            work->unk66 = 0;
            work->unk68 = 0;
            return;
        }
    }
    if (fn_1_8858Inline(work)) {
        fn_1_82C4(work, 1);
        work->unk66 = 0;
        return;
    }
    VECSubtract(&pos, &work->unk58, &move);
    move.y = 0.0f;
    if (VECSquareMag(&move) < 50.0f) {
        work->unk56++;
        if (work->unk56 > 10) {
            work->unk64 = fn_1_812CInline(work);
            if (work->unk44 != NULL) {
                fn_1_7CB0Inline(work, work->unk44);
            }
            fn_1_82C4(work, 1);
            work->unk66 = 0;
            return;
        }
    }
    else {
        work->unk58 = pos;
        work->unk56 = 0;
    }
    VECNormalize(&dir, &dir);
    VECScale(&dir, &dir, 80.0f);
    MgPlayerPadSet(work->player, -dir.x, dir.z, 0, 0);
}
