#include "REL/m734dll.h"

typedef struct M734_MAIN_s {
    u8 unk0[8];
    s16 unk8; // 0x08
    u8 unkA[0xA];
    float unk14; // 0x14
    s32 grpId; // 0x18
    s32 sizeX; // 0x1C
    HuVecF pos[3]; // 0x20
} M734_MAIN; // size 0x44

typedef struct M734_STAGE_s {
    OMOBJ *obj; // 0x00
    s16 unk4; // 0x04
    s16 unk6; // 0x06
    s16 time; // 0x08
    u8 unkA[2];
} M734_STAGE; // size 0xC

typedef struct M734_CAMERA_s {
    HuVecF pos[2]; // 0x00
    HuVecF target[2]; // 0x18
    float fov; // 0x30
    s32 time; // 0x34
} M734_CAMERA; // size 0x38

typedef struct M734_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 unk4; // 0x04
    s16 no; // 0x06
    s16 slot; // 0x08
    s16 grpNo; // 0x0A
    s16 charNo; // 0x0C
    s16 padNo; // 0x0E
    s32 motNo; // 0x10
    s32 time; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    s16 type; // 0x20
    s16 comDif; // 0x22
    float unk24; // 0x24
} M734_PLAYER; // size 0x28

typedef struct M734_TEAM_s {
    s16 no; // 0x00
    s16 mdlId; // 0x02
    float unk4; // 0x04
    float unk8; // 0x08
    u8 unkC[2];
    s16 playerNo[2]; // 0x0E
    u8 unk12[2];
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s16 unk1C; // 0x1C
    float unk20; // 0x20
    s32 unk24; // 0x24
    float unk28; // 0x28
    s32 unk2C; // 0x2C
    float unk30; // 0x30
} M734_TEAM; // size 0x34

extern s32 lbl_1_bss_334[4];
extern M734_STAGE *lbl_1_bss_330;
extern M734_CAMERA *lbl_1_bss_3C;
extern M734_TEAM *lbl_1_bss_34[2];
extern M734_PLAYER *lbl_1_bss_24[4];
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_1C;
extern s16 lbl_1_bss_18;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_10;
extern MGTIMER *lbl_1_bss_C;
extern MGTIMER *lbl_1_bss_8;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void fn_1_448(s32 seNo);
void fn_1_470(s16 pan, s16 seId);

void fn_1_7C0(OMOBJ *obj);
void fn_1_8DC(OMOBJ *obj);
void fn_1_F74(OMOBJ *obj);
void fn_1_1404(OMOBJ *obj);
void fn_1_15D4(OMOBJ *obj);
void fn_1_17F8(OMOBJ *obj);
void fn_1_1BD8(OMOBJ *obj);
void fn_1_1D44(OMOBJ *obj);
void fn_1_1E88(OMOBJ *obj);
void fn_1_2114(OMOBJ *obj);
void fn_1_31E8(M734_STAGE *work, s32 no);
void fn_1_53DC(OMOBJ *obj);
void fn_1_55E4(OMOBJ *obj);
void fn_1_5CE0(OMOBJ *obj);
void fn_1_601C(OMOBJ *obj);
void fn_1_6560(OMOBJ *obj);
void fn_1_6AA0(OMOBJ *obj);
void fn_1_7000(OMOBJ *obj);
void fn_1_75D0(OMOBJ *obj);
void fn_1_79BC(OMOBJ *obj);
void fn_1_7D9C(OMOBJ *obj);
void fn_1_824C(OMOBJ *obj);
void fn_1_8FFC(OMOBJ *obj);
void fn_1_910C(OMOBJ *obj);
void fn_1_93A0(OMOBJ *obj);
void fn_1_9C5C(OMOBJ *obj);

typedef struct M734_BLOCK_s {
    s16 col; // 0x00
    s16 lane; // 0x02
    float unk4; // 0x04
    float unk8; // 0x08
    s16 unkC; // 0x0C
    s16 unkE; // 0x0E
} M734_BLOCK; // size 0x10

extern s32 lbl_1_bss_328[2];
extern float lbl_1_bss_40[31][6];

s16 lbl_1_data_30[4] = { 20, 15, 10, 5 };
float lbl_1_data_38[4][3] = {
    { 0.65f, 0.85f, 0.95f },
    { 0.75f, 0.9f, 1.0f },
    { 0.8f, 0.95f, 1.0f },
    { 0.88f, 0.96f, 1.0f }
};
float lbl_1_data_68[23] = { 1.0f, 0.8f, 0.6f, 0.4f, 0.2f, 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.15f, 0.1f, 0.05f, 0.8f, 0.85f, 0.9f, 0.95f };
s32 lbl_1_data_C4 = 0x4650;
s32 lbl_1_data_C8[2] = { 0, 0 };
M734_BLOCK lbl_1_data_D0[] = {
    { -3, -5, 0.0f, 0.0f, 0, 0 },
    { 3, -5, 0.0f, 0.0f, 1, 0 },
    { -5, -4, 0.0f, 0.0f, 0, 0 },
    { 5, -4, 0.0f, 0.0f, 1, 0 },
    { -6, -3, 0.0f, 0.0f, 0, 0 },
    { 0, -3, 0.0f, 0.0f, 1, 0 },
    { 6, -3, 0.0f, 0.0f, 2, 0 },
    { -5, -2, 0.0f, 0.0f, 0, 0 },
    { 5, -2, 0.0f, 0.0f, 1, 0 },
    { -5, -1, 0.0f, 0.0f, 0, 0 },
    { -3, -1, 0.0f, 0.0f, 1, 0 },
    { 3, -1, 0.0f, 0.0f, 2, 0 },
    { 5, -1, 0.0f, 0.0f, 3, 0 },
    { -6, 0, 0.0f, 0.0f, 0, 0 },
    { 6, 0, 0.0f, 0.0f, 1, 0 },
    { -3, 1, 0.0f, 0.0f, 0, 0 },
    { 3, 1, 0.0f, 0.0f, 1, 0 },
    { -5, 2, 0.0f, 0.0f, 0, 0 },
    { 5, 2, 0.0f, 0.0f, 1, 0 },
    { 0, 3, 0.0f, 0.0f, 0, 0 },
    { -4, 4, 0.0f, 0.0f, 0, 0 },
    { 4, 4, 0.0f, 0.0f, 1, 0 },
    { -5, 5, 0.0f, 0.0f, 0, 0 },
    { 0, 5, 0.0f, 0.0f, 1, 0 },
    { 5, 5, 0.0f, 0.0f, 2, 0 },
    { -5, 6, 0.0f, 0.0f, 0, 0 },
    { -3, 6, 0.0f, 0.0f, 1, 0 },
    { 3, 6, 0.0f, 0.0f, 2, 0 },
    { 5, 6, 0.0f, 0.0f, 3, 0 },
    { -2, 7, 0.0f, 0.0f, 0, 0 },
    { 0, 7, 0.0f, 0.0f, 1, 0 },
    { 2, 7, 0.0f, 0.0f, 2, 0 },
    { -6, 8, 0.0f, 0.0f, 0, 0 },
    { 6, 8, 0.0f, 0.0f, 1, 0 },
    { -5, 9, 0.0f, 0.0f, 0, 0 },
    { 0, 9, 0.0f, 0.0f, 1, 0 },
    { 5, 9, 0.0f, 0.0f, 2, 0 },
    { -6, 10, 0.0f, 0.0f, 0, 0 },
    { -4, 10, 0.0f, 0.0f, 1, 0 },
    { -2, 10, 0.0f, 0.0f, 2, 0 },
    { 0, 10, 0.0f, 0.0f, 3, 0 },
    { 0, 11, 0.0f, 0.0f, 0, 0 },
    { 2, 11, 0.0f, 0.0f, 1, 0 },
    { 4, 11, 0.0f, 0.0f, 2, 0 },
    { 6, 11, 0.0f, 0.0f, 3, 0 },
    { -6, 12, 0.0f, 0.0f, 0, 0 },
    { -4, 12, 0.0f, 0.0f, 1, 0 },
    { -2, 12, 0.0f, 0.0f, 2, 0 },
    { 0, 12, 0.0f, 0.0f, 3, 0 },
    { 0, 13, 0.0f, 0.0f, 0, 0 },
    { 2, 13, 0.0f, 0.0f, 1, 0 },
    { 4, 13, 0.0f, 0.0f, 2, 0 },
    { 6, 13, 0.0f, 0.0f, 3, 0 },
    { -5, 14, 0.0f, 0.0f, 0, 0 },
    { -2, 14, 0.0f, 0.0f, 1, 0 },
    { 2, 14, 0.0f, 0.0f, 2, 0 },
    { 5, 14, 0.0f, 0.0f, 3, 0 },
    { -3, 15, 0.0f, 0.0f, 0, 0 },
    { 0, 15, 0.0f, 0.0f, 1, 0 },
    { 3, 15, 0.0f, 0.0f, 2, 0 },
    { -6, 16, 0.0f, 0.0f, 0, 0 },
    { -3, 16, 0.0f, 0.0f, 1, 0 },
    { 3, 16, 0.0f, 0.0f, 2, 0 },
    { 6, 16, 0.0f, 0.0f, 3, 0 },
    { -6, 17, 0.0f, 0.0f, 0, 0 },
    { -4, 17, 0.0f, 0.0f, 1, 0 },
    { -1, 17, 0.0f, 0.0f, 2, 0 },
    { 2, 17, 0.0f, 0.0f, 3, 0 },
    { -6, 18, 0.0f, 0.0f, 0, 0 },
    { -3, 18, 0.0f, 0.0f, 1, 0 },
    { 3, 18, 0.0f, 0.0f, 2, 0 },
    { 6, 18, 0.0f, 0.0f, 3, 0 },
    { -6, 19, 0.0f, 0.0f, 0, 0 },
    { -4, 19, 0.0f, 0.0f, 1, 0 },
    { -1, 19, 0.0f, 0.0f, 2, 0 },
    { 2, 19, 0.0f, 0.0f, 3, 0 },
    { -5, 20, 0.0f, 0.0f, 0, 0 },
    { -1, 20, 0.0f, 0.0f, 1, 0 },
    { 6, 20, 0.0f, 0.0f, 2, 0 },
    { -3, 21, 0.0f, 0.0f, 0, 0 },
    { 1, 21, 0.0f, 0.0f, 1, 0 },
    { 4, 21, 0.0f, 0.0f, 2, 0 },
    { -4, 22, 0.0f, 0.0f, 0, 0 },
    { -2, 22, 0.0f, 0.0f, 1, 0 },
    { 2, 22, 0.0f, 0.0f, 2, 0 },
    { 4, 22, 0.0f, 0.0f, 3, 0 },
    { -6, 23, 0.0f, 0.0f, 0, 0 },
    { 0, 23, 0.0f, 0.0f, 1, 0 },
    { 5, 23, 0.0f, 0.0f, 2, 0 },
    { -6, 24, 0.0f, 0.0f, 0, 0 },
    { -3, 24, 0.0f, 0.0f, 1, 0 },
    { 1, 24, 0.0f, 0.0f, 2, 0 },
    { 4, 24, 0.0f, 0.0f, 3, 0 },
    { -5, 25, 0.0f, 0.0f, 0, 0 },
    { 0, 25, 0.0f, 0.0f, 1, 0 },
    { 5, 25, 0.0f, 0.0f, 2, 0 }
};
s16 lbl_1_data_6D0 = 96;
s32 lbl_1_data_6D4[11] = { 0, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5 };
HuVecF lbl_1_data_700 = { 0.0f, 100.0f, 1500.0f };
HuVecF lbl_1_data_70C = { 0.0f, 1.0f, 0.0f };
float lbl_1_data_718[2] = { 100.0f, 100.0f };
float lbl_1_data_720 = 1.0f;
float lbl_1_data_724[129] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 5.0f, 10.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
    10.0f, 5.0f, 0.0f, 0.0f, -5.0f, -10.0f, -15.0f, -15.0f, -15.0f, -15.0f, -15.0f, -15.0f,
    -10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 1500.0f,
    -170.0f, 10.0f, 1500.0f, 0.0f, 10.0f, 1500.0f, 170.0f, 10.0f, 1500.0f
};
s16 lbl_1_data_928[4] = { 1, 0, 3, 2 };
unsigned int lbl_1_data_930[5] = { MP7_DATANUM(0xAA001F), MP7_DATANUM(0xAA005A), MP7_DATANUM(0xAA005B), MP7_DATANUM(0xAA001F), 0 };
char lbl_1_data_944[] = "mg734-null-ride01";
char lbl_1_data_956[] = "mg734-null-ride02";
char lbl_1_data_968[] = "null-ride01";

void fn_1_4A4(OMOBJ *obj)
{
    M734_MAIN *work;
    s32 i;
    HuVecF *pos;
    ANIMDATA *anim;
    s32 grpId;
    s32 j;
    s32 prio;
    s32 bank;

    work = obj->data;
    lbl_1_bss_3C = fn_1_A0(40, 0x38, fn_1_1404);
    lbl_1_bss_330 = fn_1_A0(10, 0xC, fn_1_2114);
    lbl_1_bss_20 = 0;
    lbl_1_bss_1C = 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_24[i] = fn_1_A0(30, sizeof(M734_PLAYER), fn_1_5CE0);
        lbl_1_bss_24[i]->no = i;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_34[i] = fn_1_A0(20, sizeof(M734_TEAM), fn_1_8FFC);
        lbl_1_bss_34[i]->no = i;
    }
    work->unk14 = 0.0f;
    grpId = HuSprGrpCreate(3);
    work->grpId = grpId;
    HuSprGrpPosSet(grpId, 288.0f, 0.0f);
    prio = 200;
    bank = 0;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x700014), HU_MEMNUM_OVL, HEAP_MODEL));
    work->sizeX = anim->pat->sizeX;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, prio + 1, bank));
    pos = &work->pos[0];
    pos->x = 0.0f;
    pos->y = 240.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x700015), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim, prio, bank));
    pos = &work->pos[1];
    pos->x = -8.0f;
    pos->y = 360.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x700016), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(anim, prio, bank));
    pos = &work->pos[2];
    pos->x = 8.0f;
    pos->y = 360.0f;
    for (j = 0; j < 3; j++) {
        HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
    }
    lbl_1_data_C4 = GWMgRecordGet(4);
    Hu3DReflectNoSet(4);
    lbl_1_bss_18 = -1;
    fn_1_140(obj, fn_1_7C0);
}

void fn_1_7C0(OMOBJ *obj)
{
    M734_MAIN *work;
    s32 seNo;
    s32 seNo2;

    work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        lbl_1_bss_8 = MgTimerCreate(1);
        MgTimerParamSet(lbl_1_bss_8, 0, 18000, lbl_1_data_C4);
        MgTimerPosSet(lbl_1_bss_8, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_8);
        seNo = HuAudFXPlayVolPan(0x602, 127, 64);
        lbl_1_bss_334[0] = seNo;
        seNo2 = HuAudFXPlayVolPan(0x603, 127, 64);
        lbl_1_bss_334[1] = seNo2;
        work->unk8 = 0;
        fn_1_140(obj, fn_1_8DC);
        return;
    }
}

void fn_1_8DC(OMOBJ *obj)
{
    M734_MAIN *work;
    s32 i;
    s32 j;
    s32 grpId;
    HuVecF *pos;
    s32 num;
    s32 se0;
    s32 se1;
    HuVecF pos0;
    HuVecF pos1;

    work = obj->data;
    work->unk8++;
    if (work->unk8 > 180 && work->unk8 <= 200) {
        work->unk14 = (work->unk8 - 180) / 20.0f;
    } else if (work->unk8 > 200) {
        work->unk14 = 1.0f;
    }
    grpId = work->grpId;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    work->pos[1].y = 360.0f + -240.0f * (pos0.z / -204000.0f);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->pos[2].y = 360.0f + -240.0f * (pos1.z / -204000.0f);
    for (i = 0; i < 3; i++) {
        if (work->unk14 == 0.0) {
            HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
        } else {
            HuSprAttrReset(grpId, i, HUSPR_ATTR_DISPOFF);
            pos = &work->pos[i];
            HuSprPosSet(grpId, i, pos->x, pos->y);
            HuSprScaleSet(grpId, i, work->unk14, 1.0f);
        }
    }
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_14 == 0) {
            MgSeqModeChangeOff();
            lbl_1_bss_14 = 1;
            MgTimerModeOnSet(lbl_1_bss_8, 0);
        } else {
            if (MgTimerValueGet(lbl_1_bss_8) == 0x3F48) {
                lbl_1_bss_C = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_C, 0x708, 0, 0);
                MgTimerPosSet(lbl_1_bss_C, 288.0f, 418.0f);
                MgTimerRecordDispOn(lbl_1_bss_C);
                MgTimerModeOnSet(lbl_1_bss_C, 1);
            }
            if (MgTimerValueGet(lbl_1_bss_8) == 0x4650) {
                MgSeqModeNext();
            }
            if (pos0.z <= -204000.0f || pos1.z <= -204000.0f) {
                if (pos0.z < pos1.z) {
                    lbl_1_bss_18 = 0;
                } else if (pos0.z > pos1.z) {
                    lbl_1_bss_18 = 1;
                } else if (frandf() >= 0.5) {
                    lbl_1_bss_18 = 0;
                } else {
                    lbl_1_bss_18 = 1;
                }
                if (MgTimerValueGet(lbl_1_bss_8) < lbl_1_data_C4) {
                    if ((GwPlayerConf[lbl_1_bss_34[lbl_1_bss_18]->playerNo[0]].type == 0 || GwPlayerConf[lbl_1_bss_34[lbl_1_bss_18]->playerNo[1]].type == 0) && !_CheckFlag(FLAG_MG_PRACTICE)) {
                        lbl_1_bss_10 = 1;
                        lbl_1_data_C4 = MgTimerValueGet(lbl_1_bss_8);
                        MgSeqRecordSet(lbl_1_data_C4);
                    }
                }
                MgTimerModeOffSet(lbl_1_bss_8);
                MgSeqModeNext();
            }
        }
    }
    if (MgSeqModeGet() == 6) {
        if (MgSeqFrameNoGet() == 0) {
            s32 win[4] = { -1, -1, -1, -1 };
            num = 0;
            if (lbl_1_bss_C != NULL && !lbl_1_bss_C->stopF) {
                lbl_1_bss_C->stopF = TRUE;
                lbl_1_bss_C->mode = 1;
            }
            se0 = lbl_1_bss_334[0];
            HuAudFXStop(se0);
            se1 = lbl_1_bss_334[1];
            HuAudFXStop(se1);
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_18 == lbl_1_bss_24[j]->grpNo) {
                    lbl_1_bss_24[j]->unk4 = 1;
                    win[num] = lbl_1_bss_24[j]->player->charNo;
                    num++;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(j) & 3].mgCoinBonus = 10;
                    }
                }
            }
            MgSeqWinSet(win[0], win[1], win[2], win[3]);
            MgTimerModeOffSet(lbl_1_bss_8);
        }
        MgSeqFrameNoGet() == 60;
    }
    if (MgSeqModeGet() == 7) {
        work->unk8 = 0;
        fn_1_140(obj, fn_1_F74);
        return;
    }
}

void fn_1_F74(OMOBJ *obj)
{
    M734_MAIN *work;
    s32 i;
    s32 grpId;
    s32 se2;
    s32 se3;
    s32 se0;
    s32 se1;

    work = obj->data;
    work->unk8++;
    if (work->unk8 > 60 && lbl_1_bss_10) {
        MgTimerRecordSet(lbl_1_bss_8, -1);
    }
    if (work->unk8 == 60 && lbl_1_bss_18 != -1) {
        grpId = work->grpId;
        work->unk14 = 0.0f;
        for (i = 0; i < 3; i++) {
            HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
        }
        se0 = HuAudFXPlayVolPan(0x604, 127, 64);
        lbl_1_bss_334[2] = se0;
        se1 = HuAudFXPlayVolPan(0x607, 127, 64);
        lbl_1_bss_334[3] = se1;
    }
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_18 == -1) {
            if (MgSeqFrameNoGet() == 60) {
                MgSeqModeNext();
            }
        } else if (lbl_1_bss_10) {
            if (MgSeqFrameNoGet() == 270) {
                MgSeqModeNext();
            }
        } else if (MgSeqFrameNoGet() == 150) {
            MgSeqModeNext();
        }
    }
    MgSeqModeGet() == 8;
    if (MgSeqModeGet() == 10) {
        se2 = lbl_1_bss_334[2];
        HuAudFXStop(se2);
        se3 = lbl_1_bss_334[3];
        HuAudFXStop(se3);
    }
}

void fn_1_1134(M734_CAMERA *work, HuVecF pos0, HuVecF pos1, HuVecF ofs, s16 mode)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (mode != 1) {
        Hu3DCameraPerspectiveSet(1, work->fov, 50.0f, 50000.0f, 1.2f);
        work->target[0].x = pos0.x;
        work->target[0].y = lbl_1_data_718[0];
        work->target[0].z = pos0.z;
        work->pos[0].x = work->target[0].x + ofs.x;
        work->pos[0].y = work->target[0].y + ofs.y;
        work->pos[0].z = work->target[0].z + ofs.z;
        Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_70C, &work->target[0]);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->target[0];
        pos.x = 500.0f + target.x;
        pos.y = 3200.0f + target.y;
        pos.z = 1200.0f + target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    }
    if (mode != 0) {
        Hu3DCameraPerspectiveSet(2, work->fov, 50.0f, 50000.0f, 1.2f);
        work->target[1].x = pos1.x;
        work->target[1].y = lbl_1_data_718[1];
        work->target[1].z = pos1.z;
        work->pos[1].x = work->target[1].x + ofs.x;
        work->pos[1].y = work->target[1].y + ofs.y;
        work->pos[1].z = work->target[1].z + ofs.z;
        Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_70C, &work->target[1]);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->target[1];
        pos.x = 500.0f + target.x;
        pos.y = 3200.0f + target.y;
        pos.z = 1200.0f + target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, 2);
    }
}

void fn_1_1404(OMOBJ *obj)
{
    M734_CAMERA *work;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;

    work = obj->data;
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 50.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(3, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    ofs.x = lbl_1_data_700.x;
    ofs.y = lbl_1_data_700.y;
    ofs.z = lbl_1_data_700.z;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->fov = 22.5f;
    fn_1_1134(work, pos0, pos1, ofs, 0);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    work->time = 0;
    fn_1_140(obj, fn_1_15D4);
}

void fn_1_15D4(OMOBJ *obj)
{
    M734_CAMERA *work;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;
    float t;

    work = obj->data;
    if (work->time < 80) {
        t = work->time / 80.0f;
        ofs.x = lbl_1_data_700.x;
        ofs.y = 300.0f + (lbl_1_data_700.y - 300.0f) * t;
        ofs.z = 100.0f + (lbl_1_data_700.z - 100.0f) * t;
    } else {
        ofs.x = lbl_1_data_700.x;
        ofs.y = lbl_1_data_700.y;
        ofs.z = lbl_1_data_700.z;
    }
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->fov = 22.5f;
    fn_1_1134(work, pos0, pos1, ofs, 0);
    if (work->time <= 10) {
        MgSeqModeChangeOff();
    }
    work->time++;
    if (work->time > 120) {
        work->time = 0;
        fn_1_140(obj, fn_1_17F8);
        return;
    }
}

void fn_1_17F8(OMOBJ *obj)
{
    M734_CAMERA *work = obj->data;
    float t = work->time / 60.0f;
    float split = 640.0f + -320.0f * t;
    float width = 640.0f * t;
    float x1 = (640.0f + -304.0f * t) / 2 - 320.0f;
    float x2 = 640.0f - 3.0f * width / 4 - 8.0f * t;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;

    ofs.x = lbl_1_data_700.x;
    ofs.y = lbl_1_data_700.y;
    ofs.z = lbl_1_data_700.z;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->fov = 22.5f + 27.5f * t;
    fn_1_1134(work, pos0, pos1, ofs, 2);
    Hu3DCameraViewportSet(1, x1, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (split > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)split - 1, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (work->time >= 1) {
        Hu3DCameraViewportSet(2, x2, 0.0f, width, 480.0f, 0.0f, 1.0f);
        if (split > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)split + 1, 0, 639 - (u32)split, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    work->time++;
    if (work->time > 60) {
        MgSeqModeNext();
        work->time = 0;
        fn_1_140(obj, fn_1_1BD8);
        return;
    }
}

void fn_1_1BD8(OMOBJ *obj)
{
    M734_CAMERA *work;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;

    work = obj->data;
    ofs.x = lbl_1_data_700.x;
    ofs.y = lbl_1_data_700.y;
    ofs.z = lbl_1_data_700.z;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->fov = 50.0f;
    fn_1_1134(work, pos0, pos1, ofs, 2);
    if (MgSeqModeGet() == 5) {
        MgSeqFrameNoGet() == 1;
    }
    if (MgSeqModeGet() == 6 && lbl_1_bss_18 != -1) {
        work->time = 0;
        fn_1_140(obj, fn_1_1D44);
        return;
    }
}

void fn_1_1D44(OMOBJ *obj)
{
    M734_CAMERA *work;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;

    work = obj->data;
    ofs.x = lbl_1_data_700.x;
    ofs.y = lbl_1_data_700.y;
    ofs.z = lbl_1_data_700.z;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    work->fov = 50.0f;
    fn_1_1134(work, pos0, pos1, ofs, 2);
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_1E88);
        return;
    }
    work->time++;
}

void fn_1_1E88(OMOBJ *obj)
{
    M734_CAMERA *work;
    HuVecF ofs;
    HuVecF pos0;
    HuVecF pos1;

    work = obj->data;
    Hu3DModelPosGet(lbl_1_bss_34[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_34[1]->mdlId, &pos1);
    if (work->time == 0) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    } else if (work->time == 60) {
        if (lbl_1_bss_18 == 0) {
            Hu3DCameraScissorSet(2, 0, 0, 0, 0);
            Hu3DCameraKill(2);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        } else {
            Hu3DCameraScissorSet(1, 0, 0, 0, 0);
            Hu3DCameraKill(1);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 640, 480);
        }
        WipeCreate(WIPE_MODE_IN, 5, 60);
    }
    if (work->time < 60) {
        ofs.x = lbl_1_data_700.x;
        ofs.y = lbl_1_data_700.y;
        ofs.z = lbl_1_data_700.z;
        work->fov = 50.0f;
        fn_1_1134(work, pos0, pos1, ofs, 2);
    }
    work->time++;
}

void fn_1_2114(OMOBJ *obj)
{
    M734_STAGE *work = obj->data;
    s32 i;
    s32 n;
    void *file;
    HU3D_MOTIONID motId;
    HU3D_MODELID colMdlId[100];

    frandom(OSGetTick());
    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 0x1D1, 0, -1, NULL);
    for (i = 0; i < 15; i++) {
        work->obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_5C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(work->obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    work->obj->mdlId[0x1CF] = Hu3DModelLink(work->obj->mdlId[14]);
    Hu3DModelAttrSet(work->obj->mdlId[14], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[0x1CF], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(work->obj->mdlId[14], 1);
    Hu3DModelCameraSet(work->obj->mdlId[0x1CF], 2);
    for (i = 0; i < 2; i++) {
        work->obj->mdlId[i + 0x1D0] = Hu3DModelLink(work->obj->mdlId[0]);
        Hu3DModelAttrSet(work->obj->mdlId[i + 0x1D0], HU3D_ATTR_DISPOFF);
        if (i == 0) {
            Hu3DModelCameraSet(work->obj->mdlId[i + 0x1D0], 1);
        } else {
            Hu3DModelCameraSet(work->obj->mdlId[i + 0x1D0], 2);
        }
        file = HuDataSelHeapReadNum(DATA_MAKE_NUM(0x70, 0x13), HU_MEMNUM_OVL, HEAP_MODEL);
        motId = Hu3DJointMotion(work->obj->mdlId[i + 0x1D0], file);
        Hu3DMotionSet(work->obj->mdlId[i + 0x1D0], motId);
    }
    n = 15;
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[5]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrReset(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[5]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrReset(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[6]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[6]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[7]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[7]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[8]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[8]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 20; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[0]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[2]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[4]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
    }
    for (i = 0; i < 30; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[1]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[3]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[4]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 1);
    }
    for (i = 0; i < 20; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[0]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[2]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[4]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
    }
    for (i = 0; i < 30; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[1]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[3]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[4]);
        Hu3DModelAttrSet(work->obj->mdlId[n], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(work->obj->mdlId[n++], 2);
    }
    for (i = 0; i < 2; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[13]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrReset(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[13]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrReset(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[12]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[11]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[10]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[9]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 1);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[12]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[11]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[10]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 12; i++) {
        work->obj->mdlId[n] = Hu3DModelLink(work->obj->mdlId[9]);
        Hu3DModelCameraSet(work->obj->mdlId[n], 2);
        Hu3DModelAttrSet(work->obj->mdlId[n++], HU3D_ATTR_DISPOFF);
    }
    work->unk4 = Hu3DMotionCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x70, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
    n = 0;
    MgActorColMapInit(colMdlId, n, 4);
    for (i = 0; i < lbl_1_data_6D0; i++) {
        lbl_1_data_D0[i].unk4 = -300.0f + 400.0f * frandf();
        lbl_1_data_D0[i].unk8 = 360.0f * frandf();
    }
    for (i = 0; i < 31; i++) {
        for (n = 0; n < 1; n++) {
            lbl_1_bss_40[i][n] = 13.0f * (frandf() - 0.5f);
            lbl_1_bss_40[i][n + 1] = 8000.0f * (1.0f + 2.0f * frandf()) / 4;
            lbl_1_bss_40[i][n + 2] = 360.0f * frandf();
        }
        for (n = 0; n < 1; n++) {
            lbl_1_bss_40[i][n + 3] = 13.0f * (frandf() - 0.5f);
            lbl_1_bss_40[i][n + 4] = 8000.0f * (1.0f + 2.0f * frandf()) / 4;
            lbl_1_bss_40[i][n + 5] = 360.0f * frandf();
        }
    }
    work->time = 0;
    fn_1_140(obj, fn_1_53DC);
}

void fn_1_31E8(M734_STAGE *work, s32 no)
{
    HuVecF pos;
    float x;
    float z;
    float xOfs;
    float t;
    float f24;
    float f25;
    float f26;
    float y;
    s32 zIdx;
    s32 a, b, c, d, e, f, g;
    s32 n0, n1, n2;
    s32 i, j, kk, row;
    s32 k;
    s32 base;
    s32 baseRow;
    s32 r22, r24, r26, r30;
    s32 col;
    s32 c21;
    s16 mdl;

    Hu3DModelPosGet(lbl_1_bss_34[no]->mdlId, &pos);
    if (no == 0) {
        Hu3DModelPosSet(work->obj->mdlId[14], pos.x, 0.0f, 300.0f + pos.z);
    } else {
        Hu3DModelPosSet(work->obj->mdlId[463], pos.x, 0.0f, 300.0f + pos.z);
    }
    if (no == 0) {
        a = 15;
        b = 27;
        c = 39;
        d = 51;
        e = 363;
        f = 367;
        g = 403;
    } else {
        a = 21;
        b = 33;
        c = 45;
        d = 57;
        e = 365;
        f = 415;
        g = 451;
    }
    if (-208000.0f > pos.z) {
        zIdx = (s32)((208000.0f + pos.z) / 40000.0f) - 1;
    } else {
        zIdx = (s32)((208000.0f + pos.z) / 40000.0f);
    }
    if (pos.x >= 0.0f) {
        xOfs = 16000.0f * (s32)((8000.0f + pos.x) / 16000.0f);
    } else {
        xOfs = 16000.0f * (s32)((pos.x - 8000.0f) / 16000.0f);
    }
    n1 = n0 = n2 = 0;
    if (lbl_1_bss_18 != -1 && (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60))) {
        for (i = 0; i < 6; i++) {
            Hu3DModelAttrSet(work->obj->mdlId[a + i], HU3D_ATTR_DISPOFF);
        }
    } else {
        for (i = -1; i <= 1; i++) {
            z = -208000.0f + 40000.0f * zIdx;
            if (zIdx >= 1) {
                Hu3DModelPosSet(work->obj->mdlId[a + n0++], xOfs + 16000.0f * i, 0.0f, z);
            }
            z = -208000.0f + 40000.0f * (zIdx + 1);
            if (zIdx >= 0) {
                Hu3DModelPosSet(work->obj->mdlId[a + n0++], xOfs + 16000.0f * i, 0.0f, z);
            }
            if (zIdx < 1) {
                Hu3DModelAttrReset(work->obj->mdlId[b + n1], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(work->obj->mdlId[b + n1++], xOfs + 16000.0f * i, 0.0f, -208000.0f);
            }
            if (-196000.0f > pos.z) {
                z = -208000.0f;
                Hu3DModelAttrReset(work->obj->mdlId[c + n2], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(work->obj->mdlId[c + n2], xOfs + 16000.0f * i, 0.0f, z);
                Hu3DModelAttrReset(work->obj->mdlId[d + n2], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(work->obj->mdlId[d + n2++], xOfs + 16000.0f * i, 0.0f, z);
                z = -248000.0f;
                Hu3DModelAttrReset(work->obj->mdlId[c + n2], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(work->obj->mdlId[c + n2], xOfs + 16000.0f * i, 0.0f, z);
                Hu3DModelAttrReset(work->obj->mdlId[d + n2], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(work->obj->mdlId[d + n2++], xOfs + 16000.0f * i, 0.0f, z);
            }
        }
    }
    Hu3DModelAttrSet(work->obj->mdlId[no + 464], HU3D_ATTR_DISPOFF);
    if (lbl_1_bss_18 != -1 && (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60))) {
        Hu3DModelPosSet(work->obj->mdlId[e], pos.x, 0.0f, pos.z);
        Hu3DModelPosSet(work->obj->mdlId[e + 1], pos.x - 60000.0f, 0.0f, pos.z);
    } else {
        t = pos.x / 60000.0f;
        if (t >= 0.0f) {
            t = 60000.0f * (s32)t;
        } else {
            t = 60000.0f * ((s32)t - 1);
        }
        Hu3DModelPosSet(work->obj->mdlId[e], t, 0.0f, pos.z);
        Hu3DModelPosSet(work->obj->mdlId[e + 1], 60000.0f + t, 0.0f, pos.z);
    }
    k = (s32)(pos.x / 250.0f);
    if (k >= 0) {
        xOfs = ((k + 7) / 14) * 14;
    } else {
        xOfs = ((k - 7) / 14) * 14;
    }
    base = no == 0 ? 63 : 213;
    baseRow = (s32)((80000.0f + (-400.0f - pos.z)) / 8000.0f) - 9;
    r26 = r24 = 0;
    for (i = 0; i < 36; i++) {
        Hu3DModelAttrSet(work->obj->mdlId[f + i], HU3D_ATTR_DISPOFF);
    }
    for (row = baseRow + 5; row < baseRow + 7; row++) {
        if (row >= 31) {
            break;
        }
        if (row == baseRow + 5) {
            if (row >= 21) {
                r22 = f + 24;
            } else if (row >= 11) {
                r22 = f + 12;
            } else {
                r22 = f;
            }
            for (j = 0; j < 1; j++) {
                if (r24 >= 12) {
                    break;
                }
                f25 = xOfs + lbl_1_bss_40[row][j];
                for (kk = 0; kk < 3; kk++) {
                    f26 = f25 + (float)(lbl_1_data_6D4[kk] * 14);
                    if (f26 > (float)(k - 12) && f26 < (float)(k + 12)) {
                        x = 250.0f * f26;
                        z = 8000.0f * -(float)baseRow + lbl_1_bss_40[row][j + 1];
                        Hu3DModelPosSet(work->obj->mdlId[r22 + r24], x, 0.0f, z);
                        Hu3DModelRotSet(work->obj->mdlId[r22 + r24], 0.0f, lbl_1_bss_40[row][j + 2], 0.0f);
                        Hu3DModelAttrReset(work->obj->mdlId[r22 + r24], HU3D_ATTR_DISPOFF);
                        r24++;
                    }
                    if (r24 >= 12) {
                        break;
                    }
                }
            }
            for (j = 0; j < 1; j++) {
                if (r26 >= 12) {
                    break;
                }
                f25 = xOfs + lbl_1_bss_40[row][j + 3];
                for (kk = 0; kk < 3; kk++) {
                    f26 = f25 + (float)(lbl_1_data_6D4[kk] * 14);
                    if (f26 > (float)(k - 12) && f26 < (float)(k + 12)) {
                        x = 250.0f * f26;
                        z = 8000.0f * -(float)baseRow + lbl_1_bss_40[row][j + 4];
                        Hu3DModelPosSet(work->obj->mdlId[g + r26], x, 0.0f, z);
                        Hu3DModelRotSet(work->obj->mdlId[g + r26], 0.0f, lbl_1_bss_40[row][j + 5], 0.0f);
                        Hu3DModelAttrReset(work->obj->mdlId[g + r26], HU3D_ATTR_DISPOFF);
                        r26++;
                    }
                    if (r26 >= 12) {
                        break;
                    }
                }
            }
        } else if (row == baseRow + 6) {
            if (row >= 21) {
                r22 = f + 24;
            } else if (row >= 11) {
                r22 = f + 12;
            } else {
                r22 = f;
            }
            for (j = 0; j < 1; j++) {
                if (r24 >= 12) {
                    break;
                }
                f25 = xOfs + lbl_1_bss_40[row][j];
                for (kk = 0; kk < 5; kk++) {
                    f26 = f25 + (float)(lbl_1_data_6D4[kk] * 14);
                    if (f26 > (float)(k - 24) && f26 < (float)(k + 24)) {
                        x = 250.0f * f26;
                        z = 8000.0f * -(float)(baseRow + 1) + lbl_1_bss_40[row][j + 1];
                        Hu3DModelPosSet(work->obj->mdlId[r22 + r24], x, 0.0f, z);
                        Hu3DModelRotSet(work->obj->mdlId[r22 + r24], 0.0f, lbl_1_bss_40[row][j + 2], 0.0f);
                        Hu3DModelAttrReset(work->obj->mdlId[r22 + r24], HU3D_ATTR_DISPOFF);
                        r24++;
                    }
                    if (r24 >= 12) {
                        break;
                    }
                }
            }
            for (j = 0; j < 1; j++) {
                if (r26 >= 12) {
                    break;
                }
                f25 = xOfs + lbl_1_bss_40[row][j + 3];
                for (kk = 0; kk < 5; kk++) {
                    f26 = f25 + (float)(lbl_1_data_6D4[kk] * 14);
                    if (f26 > (float)(k - 24) && f26 < (float)(k + 24)) {
                        x = 250.0f * f26;
                        z = 8000.0f * -(float)(baseRow + 1) + lbl_1_bss_40[row][j + 4];
                        Hu3DModelPosSet(work->obj->mdlId[g + r26], x, 0.0f, z);
                        Hu3DModelRotSet(work->obj->mdlId[g + r26], 0.0f, lbl_1_bss_40[row][j + 5], 0.0f);
                        Hu3DModelAttrReset(work->obj->mdlId[g + r26], HU3D_ATTR_DISPOFF);
                        r26++;
                    }
                    if (r26 >= 12) {
                        break;
                    }
                }
            }
        }
    }
    while (r26 < 12) {
        Hu3DModelAttrSet(work->obj->mdlId[g + r26], HU3D_ATTR_DISPOFF);
        r26++;
    }
    if (lbl_1_data_C8[no] > 0) {
        lbl_1_data_C8[no]--;
    } else {
        Hu3DModelAttrSet(work->obj->mdlId[no + 464], HU3D_ATTR_DISPOFF);
    }
    r30 = 0;
    r26 = 20;
    f24 = (float)((s32)(799600.0f - pos.z) % 8000) / 8000.0f;
    for (i = 0; i < lbl_1_data_6D0; i++) {
        if (lbl_1_data_D0[i].lane < baseRow) {
            continue;
        }
        if (lbl_1_data_D0[i].lane < baseRow + 1) {
            col = (s32)(xOfs + (float)lbl_1_data_D0[i].col);
            for (kk = 0; kk < 3; kk++) {
                c21 = col + lbl_1_data_6D4[kk] * 14;
                if (c21 > k - 12 && c21 < k + 12) {
                    x = 250.0f * (float)c21;
                    z = 8000.0f * -(float)lbl_1_data_D0[i].lane;
                    y = lbl_1_data_D0[i].unk4;
                    if (lbl_1_data_C8[no] > 0 && kk == 0 && i == lbl_1_bss_328[no]) {
                        mdl = no + 464;
                        Hu3DModelAttrSet(work->obj->mdlId[base + r30 * 3], HU3D_ATTR_DISPOFF);
                    } else {
                        mdl = base + r30 * 3;
                    }
                    Hu3DModelPosSet(work->obj->mdlId[mdl], x, y, z);
                    Hu3DModelRotSet(work->obj->mdlId[mdl], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[mdl], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[mdl], 1.0f);
                    Hu3DModelPosSet(work->obj->mdlId[base + r30 * 3 + 1], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r30 * 3 + 1], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r30 * 3 + 1], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r30 * 3 + 1], 1.0f);
                    Hu3DModelPosSet(work->obj->mdlId[base + r30 * 3 + 2], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r30 * 3 + 2], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r30 * 3 + 2], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r30 * 3 + 2], 1.0f);
                    r30++;
                    if (r30 >= 50) {
                        return;
                    }
                }
            }
        } else if (lbl_1_data_D0[i].lane < baseRow + 2) {
            col = (s32)(xOfs + (float)lbl_1_data_D0[i].col);
            for (kk = 0; kk < 5; kk++) {
                c21 = col + lbl_1_data_6D4[kk] * 14;
                if (c21 > k - 24 && c21 < k + 24) {
                    x = 250.0f * (float)c21;
                    z = 8000.0f * -(float)lbl_1_data_D0[i].lane;
                    y = lbl_1_data_D0[i].unk4;
                    Hu3DModelPosSet(work->obj->mdlId[base + r30 * 3], x, y, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r30 * 3], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r30 * 3], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r30 * 3], 1.0f);
                    Hu3DModelPosSet(work->obj->mdlId[base + r30 * 3 + 1], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r30 * 3 + 1], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r30 * 3 + 1], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r30 * 3 + 1], 1.0f);
                    Hu3DModelPosSet(work->obj->mdlId[base + r30 * 3 + 2], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r30 * 3 + 2], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r30 * 3 + 2], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r30 * 3 + 2], 1.0f);
                    r30++;
                    if (r30 >= 50) {
                        return;
                    }
                }
            }
        } else if (lbl_1_data_D0[i].lane == baseRow + 2) {
            if (r30 >= r26) {
                r26 = r30 + 1;
            }
            col = (s32)(xOfs + (float)lbl_1_data_D0[i].col);
            for (kk = 0; kk < 7; kk++) {
                c21 = col + lbl_1_data_6D4[kk] * 14;
                if (c21 > k - 36 && c21 < k + 36) {
                    x = 250.0f * (float)c21;
                    z = 8000.0f * -(float)lbl_1_data_D0[i].lane;
                    y = lbl_1_data_D0[i].unk4;
                    Hu3DModelPosSet(work->obj->mdlId[base + r26 * 3], x, y, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r26 * 3], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r26 * 3], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r26 * 3], f24);
                    Hu3DModelPosSet(work->obj->mdlId[base + r26 * 3 + 1], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r26 * 3 + 1], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r26 * 3 + 1], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r26 * 3 + 1], f24);
                    Hu3DModelPosSet(work->obj->mdlId[base + r26 * 3 + 2], x, 0.0f, z);
                    Hu3DModelRotSet(work->obj->mdlId[base + r26 * 3 + 2], 0.0f, lbl_1_data_D0[i].unk8, 0.0f);
                    Hu3DModelAttrReset(work->obj->mdlId[base + r26 * 3 + 2], HU3D_ATTR_DISPOFF);
                    Hu3DModelTPLvlSet(work->obj->mdlId[base + r26 * 3 + 2], f24);
                    r26++;
                    if (r26 >= 50) {
                        return;
                    }
                }
            }
        }
    }
    while (r30 < 20) {
        Hu3DModelAttrSet(work->obj->mdlId[base + r30 * 3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->obj->mdlId[base + r30 * 3 + 1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->obj->mdlId[base + r30 * 3 + 2], HU3D_ATTR_DISPOFF);
        r30++;
    }
    while (r26 < 50) {
        Hu3DModelAttrSet(work->obj->mdlId[base + r26 * 3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->obj->mdlId[base + r26 * 3 + 1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->obj->mdlId[base + r26 * 3 + 2], HU3D_ATTR_DISPOFF);
        r26++;
    }
}

void fn_1_53DC(OMOBJ *obj)
{
    M734_STAGE *work;

    work = obj->data;
    fn_1_31E8(work, 0);
    fn_1_31E8(work, 1);
    if (MgSeqModeGet() == 5) {
        if (MgSeqFrameNoGet() == 0) {
            Hu3DMotionTimeSet(work->obj->mdlId[14], 0.0f);
            Hu3DMotionTimeSet(work->obj->mdlId[463], 0.0f);
            Hu3DModelAttrReset(work->obj->mdlId[14], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->obj->mdlId[463], HU3D_ATTR_DISPOFF);
        }
        if (MgSeqFrameNoGet() == 60) {
            Hu3DModelAttrSet(work->obj->mdlId[14], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->obj->mdlId[463], HU3D_ATTR_DISPOFF);
        }
    }
    if (MgSeqModeGet() == 6 && MgSeqFrameNoGet() == 0) {
        if (lbl_1_bss_18 == 0) {
            Hu3DMotionTimeSet(work->obj->mdlId[14], 0.0f);
        } else if (lbl_1_bss_18 == 1) {
            Hu3DMotionTimeSet(work->obj->mdlId[463], 0.0f);
        }
    }
    if (MgSeqModeGet() == 6) {
        if (lbl_1_bss_18 == 0) {
            Hu3DModelAttrReset(work->obj->mdlId[14], HU3D_ATTR_DISPOFF);
        } else if (lbl_1_bss_18 == 1) {
            Hu3DModelAttrReset(work->obj->mdlId[463], HU3D_ATTR_DISPOFF);
        }
    }
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_55E4);
    } else {
        work->time++;
    }
}

void fn_1_55E4(OMOBJ *obj)
{
    M734_STAGE *work;
    u16 camBit;

    work = obj->data;
    if (work->time < 60) {
        fn_1_31E8(work, 0);
        fn_1_31E8(work, 1);
    }
    work->time++;
    if (work->time == 60 && lbl_1_bss_18 != -1) {
        if (lbl_1_bss_10) {
            GWMgRecordSet(4, lbl_1_data_C4);
        }
        if (lbl_1_bss_18 == 0) {
            camBit = 1;
        } else {
            camBit = 2;
        }
        work->unk6 = Hu3DModelCameraCreate(work->unk4, camBit);
        Hu3DCameraMotionOn(work->unk6, camBit);
        Hu3DCameraMotionStart(work->unk6, camBit);
        Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_A0[0], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_A0[1], HU_MEMNUM_OVL, HEAP_MODEL)), 0x40000001);
    }
    work->time > (s16)60;
}

#pragma push
#pragma auto_inline on
void fn_1_5748(s16 teamNo)
{
    float angle;
    HU3D_MODEL *model;
    Mtx mtx;
    HuVecF trans;
    HuVecF rot;

    angle = 20.0f * lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[0]]->unk1C / 7.5f;
    Hu3DModelObjMtxGet(lbl_1_bss_34[teamNo]->mdlId, lbl_1_data_944, mtx);
    Hu3DMtxTransGet(mtx, &trans);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[0]]->player->actor->mdlId];
    mtxRot(model->mtx, 0.0f, 180.0f, -angle);
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[0]]->player->actor->mdlId, &trans);
    Hu3DModelAttrReset(lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[0]]->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    angle = 20.0f * lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[1]]->unk1C / 7.5f;
    Hu3DModelObjMtxGet(lbl_1_bss_34[teamNo]->mdlId, lbl_1_data_956, mtx);
    Hu3DMtxTransGet(mtx, &trans);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[1]]->player->actor->mdlId];
    mtxRot(model->mtx, 0.0f, 180.0f, -angle);
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[1]]->player->actor->mdlId, &trans);
    Hu3DModelAttrReset(lbl_1_bss_24[lbl_1_bss_34[teamNo]->playerNo[1]]->player->actor->mdlId, HU3D_ATTR_DISPOFF);
}
#pragma pop

void fn_1_5AE8(M734_PLAYER *player, s32 motNo, float end, u32 attr, float start)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[motNo], start, end, attr);
    }
}

#pragma push
#pragma auto_inline on
void fn_1_5B60(M734_PLAYER *player)
{
    float limit;
    float time;

    limit = 7.5f * player->unk18;
    if (player->unk1C > limit) {
        if (player->unk1C > 1.0f + limit) {
            player->unk1C -= 1.0f;
        } else {
            player->unk1C = limit;
        }
        if (player->unk1C < -7.5f) {
            player->unk1C = -7.5f;
        }
    } else if (player->unk1C < limit) {
        if (player->unk1C < limit - 1.0f) {
            player->unk1C += 1.0f;
        } else {
            player->unk1C = limit;
        }
        if (player->unk1C > 7.5f) {
            player->unk1C = 7.5f;
        }
    }
    time = 7.5f - player->unk1C;
    CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[1], time, 0.0f, 0);
}
#pragma pop

void fn_1_5CE0(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;
    s32 camBit;
    s32 flag;
    MGACTOR_PARAM param = { 0 };

    work->time = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    flag = 1;
    if (GwPlayerConf[work->no].grpNo != 0 && GwPlayerConf[work->no].grpNo != 2) {
        flag = 0;
    }
    work->grpNo = (flag) ? 0 : 1;
    work->padNo = GwPlayerConf[work->no].padNo;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->unk4 = 0;
    camBit = (work->grpNo == 0) ? 1 : 2;
    if (work->grpNo == 0) {
        lbl_1_bss_34[0]->playerNo[lbl_1_bss_20] = work->no;
        lbl_1_data_928[1 - lbl_1_bss_20] = work->no;
        work->slot = lbl_1_bss_20++;
    } else {
        lbl_1_bss_34[1]->playerNo[lbl_1_bss_1C - 2] = work->no;
        lbl_1_data_928[5 - lbl_1_bss_1C] = work->no;
        work->slot = lbl_1_bss_1C++;
    }
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 16, camBit, 1, lbl_1_data_930);
    work->type = GwPlayerConf[work->no].type;
    work->unk1C = 0.0f;
    MgPlayerComStkOn(work->player);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    MgPlayerDespawn(work->player);
    work->motNo = 1;
    fn_1_140(obj, fn_1_601C);
}

void fn_1_601C(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    work->time++;
    fn_1_5B60(work);
    fn_1_5748(work->grpNo);
    if (MgSeqModeGet() == 5) {
        work->time = 0;
        fn_1_140(obj, fn_1_6560);
        return;
    }
}

void fn_1_6560(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    fn_1_5B60(work);
    fn_1_5748(work->grpNo);
    if (MgSeqModeGet() == 5) {
        MgPlayerComStkOff(work->player);
        work->time = 0;
        fn_1_140(obj, fn_1_6AA0);
        return;
    }
}

void fn_1_6AA0(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    work->time++;
    if (work->type) {
        fn_1_824C(obj);
    }
    fn_1_5B60(work);
    fn_1_5748(work->grpNo);
    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        work->time = 0;
        fn_1_140(obj, fn_1_7000);
        return;
    }
}

void fn_1_7000(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    work->time++;
    if (work->time < 5) {
        fn_1_5B60(work);
    }
    fn_1_5748(work->grpNo);
    if (work->time == 5 && work->motNo) {
        work->motNo = 0;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 1.0f, 0x40000001);
    }
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        if (lbl_1_bss_18 != -1) {
            fn_1_140(obj, fn_1_75D0);
            return;
        } else {
            fn_1_140(obj, fn_1_79BC);
            return;
        }
    }
}

void fn_1_75D0(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    fn_1_5748(work->grpNo);
    work->time++;
    if (MgSeqModeGet() == 8) {
        work->time = 0;
        fn_1_140(obj, fn_1_7D9C);
        return;
    }
}

void fn_1_79BC(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    fn_1_5748(work->grpNo);
    if (MgSeqModeGet() == 8) {
        work->time = 0;
        fn_1_140(obj, fn_1_7D9C);
        return;
    }
}

void fn_1_7D9C(OMOBJ *obj)
{
    M734_PLAYER *work = obj->data;

    fn_1_5748(work->grpNo);
    if (work->unk4) {
        if (work->time <= 1) {
            if (work->motNo != 2) {
                work->motNo = 2;
                CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[2], 0.0f, 4.0f, 0);
            }
        } else if (Hu3DMotionEndCheck(work->player->actor->mdlId)) {
            Hu3DMotionTimeSet(work->player->actor->mdlId, 10.0f);
        }
    } else if (work->motNo != 3) {
        work->motNo = 3;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[3], 0.0f, 4.0f, 0);
    }
    work->time++;
}

/* math.h's sqrtf without its static doubles: game.c has only the 0.5/3.0 literals. */
static inline float fn_1_sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_824C(OMOBJ *obj)
{
    M734_PLAYER *work;
    float rnd;
    HuVecF pos;
    float edge[20];
    float gap[20];
    s32 order[20];
    float dist;
    float dist2;
    float speed;
    float speed2;
    float t;
    float stopDist;
    float extra;
    float dir;
    float min;
    float max;
    float tmp;
    s32 sel;
    s32 n;
    s32 lane;
    s32 col;
    s32 base;
    s32 cnt;
    s32 i;
    s32 j;
    s32 k;
    s32 ofs;
    s32 bx;
    s32 minIdx;
    s32 maxIdx;
    s32 tmpIdx;

    sel = 0;
    work = obj->data;
    if (lbl_1_bss_24[lbl_1_data_928[work->slot]]->type == 0) {
        work->unk24 = lbl_1_bss_24[lbl_1_data_928[work->slot]]->unk24;
    } else if (work->time % lbl_1_data_30[work->comDif] == 0 && lbl_1_bss_34[work->grpNo]->unk1C == 0) {
        Hu3DModelPosGet(lbl_1_bss_34[work->grpNo]->mdlId, &pos);
        if (-208000.0f > pos.z) {
            work->unk24 = 0.0f;
            return;
        }
        dist = (s32)(800000.0f + pos.z) % 8000;
        dist2 = 2.0f * dist;
        speed = lbl_1_bss_34[work->grpNo]->unk4;
        speed2 = 2.0f * speed;
        t = (177.77777f - speed) / 1.4814814f;
        stopDist = speed * t + 1.4814814f * (t * (t - 1.0f)) / 2;
        if (dist >= stopDist) {
            extra = (dist - stopDist) / 177.77777f;
            n = t + extra;
        } else {
            n = (1.4814814f + (fn_1_sqrtf((speed2 - 1.4814814f) * (speed2 - 1.4814814f) - 5.9259257f * (speed2 - dist2)) - speed2)) / 2.9629629f;
        }
        if (n != 0) {
            lane = -(s32)(pos.z / 8000.0f) + 1;
            col = pos.x / 250.0f;
            if (col >= 0) {
                base = ((col + 7) / 14) * 14;
            } else {
                base = ((col - 7) / 14) * 14;
            }
            cnt = 0;
            edge[cnt++] = pos.x - 30.0f * n - 400.0f;
            for (j = 0; j < lbl_1_data_6D0; j++) {
                if (lane == lbl_1_data_D0[j].lane) {
                    k = base + lbl_1_data_D0[j].col;
                    for (ofs = -1; ofs <= 1; ofs++) {
                        bx = 250.0f * (k + ofs * 14);
                        if (bx > pos.x - 30.0f * n - 400.0f && bx < 400.0f + (pos.x + 30.0f * n)) {
                            edge[cnt++] = bx;
                        }
                    }
                }
            }
            edge[cnt++] = 400.0f + (pos.x + 30.0f * n);
            for (i = 0; i < cnt - 1; i++) {
                min = edge[i];
                minIdx = i;
                for (j = i + 1; j < cnt; j++) {
                    if (edge[j] < min) {
                        min = edge[j];
                        minIdx = j;
                    }
                }
                tmp = edge[i];
                edge[i] = min;
                edge[minIdx] = tmp;
            }
            for (i = 0; i < cnt; i++) {
                order[i] = i;
            }
            for (i = 0; i < cnt - 1; i++) {
                gap[i] = edge[i + 1] - edge[i];
            }
            for (i = 0; i < cnt - 2; i++) {
                max = gap[order[i]];
                maxIdx = i;
                for (j = i + 1; j < cnt - 1; j++) {
                    if (gap[order[j]] > max) {
                        max = gap[order[j]];
                        maxIdx = j;
                    }
                }
                tmpIdx = order[i];
                order[i] = order[maxIdx];
                order[maxIdx] = tmpIdx;
            }
            rnd = lbl_1_data_68[n / 5] + frandf();
            switch (work->comDif) {
                case 0:
                    if (cnt >= 4) {
                        if (frandf() > lbl_1_data_38[0][2]) {
                            sel = 3;
                        } else if (frandf() > lbl_1_data_38[0][1]) {
                            sel = 2;
                        } else if (frandf() > lbl_1_data_38[0][0]) {
                            sel = 1;
                        }
                    } else if (cnt >= 3) {
                        if (frandf() > lbl_1_data_38[0][1]) {
                            sel = 2;
                        } else if (frandf() > lbl_1_data_38[0][0]) {
                            sel = 1;
                        }
                    } else if (cnt >= 2) {
                        if (frandf() > lbl_1_data_38[0][0]) {
                            sel = 1;
                        }
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    if (cnt >= 3) {
                        if (frandf() > lbl_1_data_38[work->comDif][1]) {
                            sel = 2;
                        } else if (frandf() > lbl_1_data_38[work->comDif][0]) {
                            sel = 1;
                        }
                    } else if (cnt >= 2) {
                        if (frandf() > lbl_1_data_38[work->comDif][0]) {
                            sel = 1;
                        }
                    }
                    break;
            }
            dir = ((edge[order[sel]] + edge[order[sel] + 1]) / 2 - pos.x) / n / 30.0f;
            if (gap[order[sel]] < 800.0f && n <= 5) {
                if (dir > 0.0f) {
                    dir = 1.0f;
                }
                if (dir < 0.0f) {
                    dir = -1.0f;
                }
            }
            if (dir > 1.0f) {
                dir = 1.0f;
            }
            if (dir < -1.0f) {
                dir = -1.0f;
            }
            work->unk24 = dir;
        }
    }
}

void fn_1_8FFC(OMOBJ *obj)
{
    M734_TEAM *work = obj->data;
    s32 camBit;

    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_98[work->no], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(work->mdlId);
    if (work->no == 0) {
        camBit = 1;
    } else {
        camBit = 2;
    }
    Hu3DModelCameraSet(work->mdlId, camBit);
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 56888.887f);
    work->unk8 = 0.0f;
    work->unk4 = 177.77777f;
    work->unk1C = 0;
    work->unk30 = 0.0f;
    work->unk14 = 0;
    fn_1_140(obj, fn_1_910C);
}

void fn_1_910C(OMOBJ *obj)
{
    M734_TEAM *work = obj->data;
    HU3D_MODEL *model = &Hu3DData[work->mdlId];
    HSF_DATA *hsf = model->hsf;
    HSF_OBJECT *root = hsf->root;
    HSF_OBJECT *child;
    u32 i;
    float ofs;

    for (i = 0; i < root->mesh.childNum; i++) {
        child = root->mesh.child[i];
        if (strcmp(lbl_1_data_968, child->name) == 0) {
            if (lbl_1_bss_24[work->playerNo[0]]->charNo == 8) {
                ofs = -20.0f;
            }
            child->mesh.base.pos.y += ofs;
        }
    }
    work->unk14 = 0;
    fn_1_140(obj, fn_1_93A0);
}

#pragma push
#pragma auto_inline on
void fn_1_9200(M734_TEAM *work)
{
    float val = work->unk4;
    float speed;

    if (val < -1.4814814f) {
        speed = 0.0f;
    } else {
        speed = 12.0f * val / 177.77777f;
        speed += 2.0f * (0.5f * (0.5f - frandf()));
    }
    Hu3DMotionSpeedSet(work->mdlId, speed);
    if (Hu3DMotionEndCheck(work->mdlId)) {
        Hu3DMotionTimeSet(work->mdlId, 0.0f);
    }
}

float fn_1_92F8(float cur, float target, float x)
{
    if (x < 0.0f) {
        x = -x;
    }
    if (target > cur) {
        cur += (2.0f + x / 30.0f) * lbl_1_data_720;
        if (cur > target) {
            cur = target;
        }
    } else {
        cur -= (2.0f + x / 30.0f) * lbl_1_data_720;
        if (cur < target) {
            cur = target;
        }
    }
    return cur;
}
#pragma pop

void fn_1_93A0(OMOBJ *obj)
{
    M734_TEAM *work = obj->data;
    HuVecF pos;
    float val;
    float target;

    lbl_1_data_720 = 0.5f;
    Hu3DModelPosGet(work->mdlId, &pos);
    val = lbl_1_data_724[(work->unk14 * 45) / 320];
    if (val > 0.0f) {
        lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = 0.7f;
    } else if (val < 0.0f) {
        lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = -0.7f;
    }
    target = 0.7f * (90.0f * -(val / 30.0f));
    work->unk8 = fn_1_92F8(work->unk8, target, val);
    Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, work->unk8);
    pos.x += val;
    work->unk18 += frandmod(8);
    pos.y = 60.0 * sin(M_PI * work->unk18 / 200.0);
    pos.z -= work->unk4;
    Hu3DModelPosSetV(work->mdlId, &pos);
    fn_1_9200(work);
    work->unk14++;
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        work->unk14 = 0;
        fn_1_140(obj, fn_1_9C5C);
        return;
    }
}

s32 fn_1_97E0(M734_TEAM *work, HuVecF pos, float speed, float rot, s32 *dir, float *rate, float *x, float *z)
{
    s32 lane;
    s32 rem;
    float range;
    float width;
    s32 col;
    s32 base;
    s32 i;
    s32 n;
    s32 j;
    float blockX;

    lane = -(s32)(pos.z / 8000.0f) + 1;
    rem = 8000 - ((s32)(80000.0f - pos.z) % 8000);
    if (rem <= 204.0f + speed) {
        range = 400.0 * cos(M_PI * rot / 180.0);
        width = 150.0f;
        col = pos.x / 250.0f;
        if (col >= 0) {
            base = ((col + 7) / 14) * 14;
        } else {
            base = ((col - 7) / 14) * 14;
        }
        for (i = 0; i < lbl_1_data_6D0; i++) {
            if (lane == lbl_1_data_D0[i].lane) {
                n = base + lbl_1_data_D0[i].col;
                for (j = -1; j <= 1; j++) {
                    blockX = 250.0f * (n + j * 14);
                    if (pos.x - width <= blockX && pos.x + width >= blockX) {
                        *x = blockX;
                        *z = 80.0f + (pos.z - 204.0f);
                        lbl_1_bss_328[work->no] = i;
                        lbl_1_data_C8[work->no] = 90;
                        Hu3DMotionTimeSet(lbl_1_bss_330->obj->mdlId[work->no + 0x1D0], 0.0f);
                        return 2;
                    }
                    if (pos.x - range <= blockX && pos.x + range >= blockX) {
                        *z = 80.0f + (pos.z - 204.0f);
                        if (pos.x <= blockX) {
                            *dir = -1;
                            *x = pos.x + (blockX - pos.x) / 2;
                        } else {
                            *dir = 1;
                            *x = pos.x + (blockX - pos.x) / 2;
                        }
                        if (pos.x > blockX) {
                            *rate = pos.x - blockX;
                        } else {
                            *rate = blockX - pos.x;
                        }
                        if (0.0f != range) {
                            *rate /= range;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#pragma push
#pragma auto_inline on
float fn_1_9C40(s32 i)
{
    return lbl_1_bss_24[i]->unk24;
}
#pragma pop

#pragma push
#pragma auto_inline on
static inline s32 fn_1_PlaySe(s32 seId)
{
    return HuAudFXPlayVolPan(seId, 127, 64);
}

static inline void fn_1_StopSe(s32 seNo)
{
    HuAudFXStop(seNo);
}
#pragma pop

void fn_1_9C5C(OMOBJ *obj)
{
    M734_TEAM *work = obj->data;
    HuVecF pos;
    HuVecF effPos;
    HuVecF effRot;
    float rate;
    float hitX;
    float hitZ;
    s32 dir;
    float stick0;
    float stick1;
    float diff;
    float move;
    float target;
    s16 hit;
    s16 camBit;

    lbl_1_data_720 = 1.0f;
    work->unk14++;
    fn_1_9200(work);
    if (work->no == lbl_1_bss_18) {
        if (MgSeqModeGet() > MGSEQ_MODE_PREWIN || (MgSeqModeGet() == MGSEQ_MODE_PREWIN && MgSeqFrameNoGet() >= 60)) {
            if (MgSeqModeGet() == MGSEQ_MODE_PREWIN && MgSeqFrameNoGet() == 60) {
                Hu3DModelPosSet(work->mdlId, 815.0f, -3101.0f, -10108.0f);
                work->unk4 = 52.491665f;
            } else {
                Hu3DModelPosGet(work->mdlId, &pos);
                pos.x += 12.15f;
                pos.y += 1.2729167f;
                pos.z += -52.491665f;
                Hu3DModelPosSetV(work->mdlId, &pos);
            }
            return;
        }
    }
    if (MgSeqModeGet() >= MGSEQ_MODE_MAIN) {
        Hu3DModelPosGet(work->mdlId, &pos);
        if (work->unk1C == 2) {
            work->unk4 += work->unk20;
            if (work->unk4 >= 0.0f) {
                work->unk4 = 0.0f;
                work->unk1C = 0;
                if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    if (work->no == 0) {
                        lbl_1_bss_334[0] = fn_1_PlaySe(0x602);
                    } else {
                        lbl_1_bss_334[1] = fn_1_PlaySe(0x603);
                    }
                }
            }
            pos.z -= work->unk4;
            lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = 0.0f;
        } else if (work->unk1C == 1) {
            pos.x += 5.0f * work->unk24 * work->unk28;
            pos.z -= work->unk4;
            target = 0.7f * (90.0f * -(5.0f * work->unk24 / 30.0f));
            work->unk8 = fn_1_92F8(work->unk8, target, 5.0f * work->unk24);
            Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, work->unk8);
            work->unk2C--;
            if (work->unk2C <= 0) {
                work->unk1C = 0;
                if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    if (work->no == 0) {
                        lbl_1_bss_334[0] = fn_1_PlaySe(0x602);
                    } else {
                        lbl_1_bss_334[1] = fn_1_PlaySe(0x603);
                    }
                }
            }
            lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = 0.0f;
        } else {
            if (lbl_1_bss_24[work->playerNo[0]]->type) {
                stick0 = fn_1_9C40(work->playerNo[0]);
            } else {
                stick0 = HuPadStkXf[lbl_1_bss_24[work->playerNo[0]]->padNo];
                lbl_1_bss_24[work->playerNo[0]]->unk24 = stick0;
            }
            if (lbl_1_bss_24[work->playerNo[1]]->type) {
                stick1 = fn_1_9C40(work->playerNo[1]);
            } else {
                stick1 = HuPadStkXf[lbl_1_bss_24[work->playerNo[1]]->padNo];
                lbl_1_bss_24[work->playerNo[1]]->unk24 = stick1;
            }
            if (MgSeqModeGet() >= MGSEQ_MODE_PREWIN) {
                if (work->no == lbl_1_bss_18) {
                    if (work->unk4 > 35.555553f) {
                        work->unk4 -= 3.7037036f;
                    }
                    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN && MgSeqFrameNoGet() == 60) {
                        pos.z = -224000.0f;
                    }
                }
                move = 0.0f;
                lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = 0.0f;
            } else if (MgSeqModeGet() >= MGSEQ_MODE_FINISH) {
                if (work->no == lbl_1_bss_18) {
                    if (work->unk4 > 35.555553f) {
                        work->unk4 -= 3.7037036f;
                    }
                } else if (work->unk4 > 17.777777f) {
                    work->unk4 -= 4.444444f;
                }
                move = 0.0f;
                lbl_1_bss_24[work->playerNo[0]]->unk18 = lbl_1_bss_24[work->playerNo[1]]->unk18 = 0.0f;
            } else {
                work->unk4 += 1.4814814f;
                if (work->unk4 > 177.77777f) {
                    work->unk4 = 177.77777f;
                }
                diff = stick0 - stick1;
                if (diff < 0.0f) {
                    diff = -diff;
                }
                work->unk4 -= 0.5925926f * diff;
                work->unk4 *= 1.0f - 0.005f * diff;
                move = 10.0f * (stick0 + stick1);
                if (stick0 * stick1 > 0.0f) {
                    move *= 1.5f;
                }
                lbl_1_bss_24[work->playerNo[0]]->unk18 = stick0;
                lbl_1_bss_24[work->playerNo[1]]->unk18 = stick1;
            }
            target = 0.7f * (90.0f * -(move / 30.0f));
            work->unk8 = fn_1_92F8(work->unk8, target, move);
            Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, work->unk8);
            pos.x += move;
            pos.z -= work->unk4;
            hit = fn_1_97E0(work, pos, work->unk4, target, &dir, &rate, &hitX, &hitZ);
            if (hit == 2) {
                if (work->no == 0) {
                    fn_1_StopSe(lbl_1_bss_334[0]);
                    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                        HuAudFXPlayVolPan(0x605, 127, 64);
                    }
                } else {
                    fn_1_StopSe(lbl_1_bss_334[1]);
                    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                        HuAudFXPlayVolPan(0x606, 127, 64);
                    }
                }
                if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    omVibrate(work->playerNo[0], 20, 7, 3);
                    omVibrate(work->playerNo[1], 20, 7, 3);
                }
                work->unk1C = 2;
                work->unk2C = 60;
                work->unk20 = work->unk4 / 60.0f;
                if (work->unk4 > 29.62963f) {
                    work->unk4 = -work->unk4;
                } else {
                    work->unk4 = -29.62963f;
                }
                if (work->no == 0) {
                    camBit = 1;
                } else {
                    camBit = 2;
                }
                effPos.x = hitX;
                effPos.y = 200.0f + pos.y;
                effPos.z = hitZ;
                effRot.z = 100.0f;
                effRot.y = 0.0f;
                effRot.x = 0.0f;
                CharEffectHitCreate(camBit, &effPos, &effRot);
                effPos.y -= 50.0f;
                effPos.x += 50.0f;
                CharEffectHitCreate(camBit, &effPos, &effRot);
                effPos.x -= 100.0f;
                CharEffectHitCreate(camBit, &effPos, &effRot);
                CharEffectLayerSet(1);
            } else if (hit == 1) {
                if (work->no == 0) {
                    fn_1_StopSe(lbl_1_bss_334[0]);
                    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                        HuAudFXPlayVolPan(0x605, 127, 64);
                    }
                } else {
                    fn_1_StopSe(lbl_1_bss_334[1]);
                    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                        HuAudFXPlayVolPan(0x606, 127, 64);
                    }
                }
                if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    omVibrate(work->playerNo[0], 10, 7, 3);
                    omVibrate(work->playerNo[1], 10, 7, 3);
                }
                work->unk1C = 1;
                work->unk2C = 30;
                work->unk4 = 0.2f * work->unk4 * (0.5f + rate / 2);
                if (work->unk4 < 7.4074073f) {
                    work->unk4 = 7.4074073f;
                }
                work->unk24 = dir;
                work->unk28 = 1.0f - 0.8f * rate;
                if (work->no == 0) {
                    camBit = 1;
                } else {
                    camBit = 2;
                }
                if (0.0 != cos(M_PI * work->unk8 / 180.0)) {
                    effPos.x = hitX;
                    effPos.y = 100.0 + (pos.y + (hitX - pos.x) * sin(M_PI * work->unk8 / 180.0) / cos(M_PI * work->unk8 / 180.0));
                    effPos.z = hitZ;
                    effRot.z = 100.0f;
                    effRot.y = 0.0f;
                    effRot.x = 0.0f;
                    CharEffectHitCreate(camBit, &effPos, &effRot);
                    CharEffectLayerSet(1);
                }
            }
        }
        work->unk18 += frandmod(8);
        pos.y = 60.0 * sin(M_PI * work->unk18 / 200.0);
        lbl_1_data_718[work->no] = 100.0f + work->unk30;
        Hu3DModelPosSetV(work->mdlId, &pos);
    }
}
