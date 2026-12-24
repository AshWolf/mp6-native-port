/* math.h is kept out: its sqrtf static doubles are not in game.c's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/m714dll.h"

typedef struct M714_PLAYER_s M714_PLAYER;
typedef struct M714_KART_s M714_KART;
typedef struct M714_MAIN_s M714_MAIN;
typedef struct M714_WORK_s M714_WORK;
typedef struct M714_STAGE_s M714_STAGE;
typedef struct M714_LEAF_s M714_LEAF;


struct M714_PLAYER_s {
    s16 no; // 0x0
    s16 unk2; // 0x2
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    s16 unk8[4]; // 0x8
    s16 unk10[10]; // 0x10
    s16 unk24[15]; // 0x24
    s16 unk42[15]; // 0x42
    s32 unk60; // 0x60
    s32 unk64; // 0x64
    float unk68; // 0x68
    float unk6C; // 0x6C
    u32 unk70; // 0x70
    u32 unk74; // 0x74
    u32 unk78; // 0x78
    s16 unk7C; // 0x7C
    s16 unk7E; // 0x7E
    HuVecF unk80; // 0x80
    float unk8C; // 0x8C
    s16 unk90; // 0x90
    s16 unk92; // 0x92
    s32 unk94; // 0x94
    float unk98; // 0x98
    float unk9C; // 0x9C
    float unkA0; // 0xA0
    HuVecF unkA4; // 0xA4
    float unkB0; // 0xB0
    float unkB4; // 0xB4
    float unkB8; // 0xB8
    float unkBC; // 0xBC
    HuVecF unkC0; // 0xC0
    float unkCC; // 0xCC
    MGACTOR* actor; // 0xD0
    s32 unkD4; // 0xD4
    s32 unkD8; // 0xD8
    float unkDC; // 0xDC
    u32 unkE0; // 0xE0
    float unkE4; // 0xE4
    s16 unkE8; // 0xE8
    s16 unkEA; // 0xEA
    u32 unkEC; // 0xEC
    u32 unkF0; // 0xF0
    s32 unkF4; // 0xF4
    s32 unkF8; // 0xF8
}; // M714_PLAYER size 0xFC

struct M714_KART_s {
    MGPLAYER* player; // 0x0
    s16 unk4; // 0x4
    s16 no; // 0x6
    s16 slot; // 0x8
    s16 grpNo; // 0xA
    s16 charNo; // 0xC
    s16 padNo; // 0xE
    s32 motNo; // 0x10
    s32 time; // 0x14
    float speed; // 0x18
    float unk1C; // 0x1C
    float unk20; // 0x20
    s16 type; // 0x24
    s16 comDif; // 0x26
    s16 unk28; // 0x28
    u8 unk2A[0x2];
}; // M714_KART size 0x2C

struct M714_MAIN_s {
    HuVecF pos; // 0x0
    HuVecF target; // 0xC
    float unk18; // 0x18
    float unk1C; // 0x1C
    u8 unk20[0x18];
    s32 unk38; // 0x38
    s16 unk3C; // 0x3C
    s16 unk3E; // 0x3E
    s16 unk40; // 0x40
    u8 unk42[0x2];
}; // M714_MAIN size 0x44

struct M714_WORK_s {
    u8 unk0[0x4];
    s32 unk4; // 0x4
    u8 unk8[0x4];
}; // M714_WORK size 0xC

struct M714_STAGE_s {
    OMOBJ* obj; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
}; // M714_STAGE size 0x8

struct M714_LEAF_s {
    HuVecF pos; // 0x0
    float unkC; // 0xC
    float unk10; // 0x10
    float unk14; // 0x14
    HuVecF rot; // 0x18
    u8 unk24[0x4];
    s16 unk28; // 0x28
    s16 mdlId; // 0x2A
}; // M714_LEAF size 0x2C

float fn_1_380(float angle);
s32 fn_1_3D4(s16 cameraBit, HuVecF *pos, s16 seId);
void fn_1_560(s16 cameraBit, HuVecF *pos, s32 seNo);
void fn_1_6FC(s32 seNo);
void fn_1_724(s16 pan, s16 seId);
void fn_1_758(s32 no);
void fn_1_B04(OMOBJ *obj);
void fn_1_C44(OMOBJ *obj);
void fn_1_29AC(OMOBJ *obj);
void fn_1_3C38(OMOBJ *obj);
void fn_1_5AF4(OMOBJ *obj);
void fn_1_9E20(OMOBJ *obj);
void fn_1_4E30(OMOBJ *obj);
void fn_1_4358(OMOBJ *obj);
void fn_1_2B9C(OMOBJ *obj);
void fn_1_2D8C(OMOBJ *obj);
void fn_1_2E58(OMOBJ *obj);
void fn_1_2F6C(OMOBJ *obj);
void fn_1_2FC8(OMOBJ *obj);
void fn_1_2B18(OMOBJ *obj);
void fn_1_259C(M714_MAIN *cam, HuVecF *target, float angle, HuVecF *ofs);
void fn_1_2698(HuVecF *pos, HuVecF *target);
void fn_1_2434(OMOBJ *obj);
void fn_1_5D8C(OMOBJ *obj);
void fn_1_5DF4(OMOBJ *obj);
void fn_1_5FB4(OMOBJ *obj);
void fn_1_6160(OMOBJ *obj);
void fn_1_630C(OMOBJ *obj);
void fn_1_64E8(OMOBJ *obj);
void fn_1_6620(OMOBJ *obj);
void fn_1_6660(OMOBJ *obj);
void fn_1_A9A8(s16 mode, s16 no);
void fn_1_A770(OMOBJ *obj);
void fn_1_B320(OMOBJ *obj);
void fn_1_BC50(OMOBJ *obj);

const u8 lbl_1_rodata_20[4][3] = { { 0xFF, 0x0F, 0x14 }, { 0x10, 0x97, 0xFF }, { 0x00, 0xF6, 0x0C }, { 0xFC, 0xE4, 0x05 } };
const s32 lbl_1_rodata_2C[4] = { 120, 80, 65, 40 };
const float lbl_1_rodata_3C[4] = { 5.8f, 3.5f, 2.8f, 2.0f };
const float lbl_1_rodata_4C[4] = { 24.32f, 34.96f, 38.0f, 38.0f };
const s16 lbl_1_rodata_5C[4] = { 0x56A, 0x56B, 0x56C, 0x56D };
const s16 lbl_1_rodata_64[4] = { 0x56F, 0x570, 0x571, 0x572 };
const s32 lbl_1_rodata_6C[4] = { MP7_DATANUM(0x005D0001), MP7_DATANUM(0x005D0000), MP7_DATANUM(0x005D000A), MP7_DATANUM(0x005D0011) };
const s32 lbl_1_rodata_7C[4] = { MP7_DATANUM(0x005D0002), MP7_DATANUM(0x005D0004), MP7_DATANUM(0x005D0003), MP7_DATANUM(0x005D0005) };
const float lbl_1_rodata_8C[14][4] = {
    { 0.0f, -18.0f, 0.0f, 1.1f }, { 0.0f, -18.0f, 0.0f, 1.1f }, { 5.0f, -20.0f, 5.0f, 0.9f }, { 8.0f, -12.0f, -7.0f, 1.3f },
    { 0.0f, 5.0f, 0.0f, 1.3f }, { 0.0f, -24.0f, 7.0f, 0.9f }, { 0.0f, -18.0f, 0.0f, 1.0f }, { 8.0f, -16.0f, -8.0f, 1.1f },
    { 0.0f, 0.0f, 0.0f, 1.0f }, { 8.0f, -16.0f, -8.0f, 1.1f }, { 10.0f, -12.0f, -6.0f, 1.2f }, { 0.0f, -12.0f, -2.0f, 1.1f },
    { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }
};
const float lbl_1_rodata_16C[14][2] = {
    { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, -5.0f }, { 0.0f, 0.0f }, { 0.0f, -5.0f }, { 0.0f, -5.0f }, { 0.0f, 0.0f },
    { 0.0f, 0.0f }, { -15.0f, 20.0f }, { 0.0f, 0.0f }, { 10.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }
};
const s32 lbl_1_rodata_1DC[10] = { MP7_DATANUM(0x005D0012), MP7_DATANUM(0x005D0013), MP7_DATANUM(0x005D0014), MP7_DATANUM(0x005D0015), MP7_DATANUM(0x005D0016), MP7_DATANUM(0x005D0017), MP7_DATANUM(0x005D0018), MP7_DATANUM(0x005D0019), MP7_DATANUM(0x005D001A), MP7_DATANUM(0x005D001B) };

s32 lbl_1_data_30[4][2] = { { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 } };
s16 lbl_1_data_50[4] = { -1, -1, -1, -1 };
s16 lbl_1_data_58[4][2] = { { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 } };
char lbl_1_data_68[] = "mg714-c_null";
char *lbl_1_data_78 = lbl_1_data_68;
char lbl_1_data_7C[] = "mg714-handle-null";
char *lbl_1_data_90 = lbl_1_data_7C;
char lbl_1_data_94[] = "mg714-fr-null";
char lbl_1_data_A2[] = "mg714-fl-null";
char lbl_1_data_B0[] = "mg714-rr-null";
char lbl_1_data_BE[] = "mg714-rl-null";
char *lbl_1_data_CC[] = { lbl_1_data_94, lbl_1_data_A2, lbl_1_data_B0, lbl_1_data_BE };
char lbl_1_data_DC[] = "mg714-dust1-null";
char lbl_1_data_ED[] = "mg714-dust2-null";
char lbl_1_data_FE[] = "mg714-dust2-null-b";
char *lbl_1_data_114[] = { lbl_1_data_DC, lbl_1_data_ED, lbl_1_data_FE };
char lbl_1_data_120[] = "stage-01-null";
char lbl_1_data_12E[] = "stage-02-null";
char lbl_1_data_13C[] = "stage-03-null";
char lbl_1_data_14A[] = "stage-04-null";
char *lbl_1_data_158[] = { lbl_1_data_120, lbl_1_data_12E, lbl_1_data_13C, lbl_1_data_14A };
char lbl_1_data_168[] = "stage-car-null";
char *lbl_1_data_178 = lbl_1_data_168;
char lbl_1_data_17C[] = "nulls-start_Null01";
char lbl_1_data_18F[] = "nulls-start_Null02";
char lbl_1_data_1A2[] = "nulls-start_Null03";
char lbl_1_data_1B5[] = "nulls-start_Null04";
char *lbl_1_data_1C8[] = { lbl_1_data_17C, lbl_1_data_18F, lbl_1_data_1A2, lbl_1_data_1B5 };
char lbl_1_data_1D8[] = "nulls-road_Null01";
char lbl_1_data_1EA[] = "nulls-road_Null02";
char lbl_1_data_1FC[] = "nulls-road_Null03";
char lbl_1_data_20E[] = "nulls-road_Null04";
char lbl_1_data_220[] = "nulls-road_Null05";
char lbl_1_data_232[] = "nulls-road_Null06";
char lbl_1_data_244[] = "nulls-road_Null07";
char lbl_1_data_256[] = "nulls-road_Null08";
char lbl_1_data_268[] = "nulls-road_Null09";
char lbl_1_data_27A[] = "nulls-road_Null10";
char lbl_1_data_28C[] = "nulls-road_Null11";
char lbl_1_data_29E[] = "nulls-road_Null12";
char lbl_1_data_2B0[] = "nulls-road_Null13";
char lbl_1_data_2C2[] = "nulls-road_Null14";
char lbl_1_data_2D4[] = "nulls-road_Null15";
char lbl_1_data_2E6[] = "nulls-road_Null16";
char lbl_1_data_2F8[] = "nulls-road_Null17";
char lbl_1_data_30A[] = "nulls-road_Null18";
char lbl_1_data_31C[] = "nulls-road_Null19";
char lbl_1_data_32E[] = "nulls-road_Null20";
char lbl_1_data_340[] = "nulls-road_Null21";
char lbl_1_data_352[] = "nulls-road_Null22";
char lbl_1_data_364[] = "nulls-road_Null23";
char lbl_1_data_376[] = "nulls-road_Null24";
char lbl_1_data_388[] = "nulls-road_Null25";
char lbl_1_data_39A[] = "nulls-road_Null26";
char lbl_1_data_3AC[] = "nulls-road_Null27";
char lbl_1_data_3BE[] = "nulls-road_Null28";
char lbl_1_data_3D0[] = "nulls-road_Null29";
char lbl_1_data_3E2[] = "nulls-road_Null30";
char lbl_1_data_3F4[] = "nulls-road_Null31";
char lbl_1_data_406[] = "nulls-road_Null32";
char lbl_1_data_418[] = "nulls-road_Null33";
char lbl_1_data_42A[] = "nulls-road_Null34";
char lbl_1_data_43C[] = "nulls-road_Null35";
char lbl_1_data_44E[] = "nulls-road_Null36";
char lbl_1_data_460[] = "nulls-road_Null37";
char lbl_1_data_472[] = "nulls-road_Null38";
char lbl_1_data_484[] = "nulls-road_Null39";
char lbl_1_data_496[] = "nulls-road_Null40";
char lbl_1_data_4A8[] = "nulls-road_Null41";
char lbl_1_data_4BA[] = "nulls-road_Null42";
char lbl_1_data_4CC[] = "nulls-road_Null43";
char lbl_1_data_4DE[] = "nulls-road_Null44";
char lbl_1_data_4F0[] = "nulls-road_Null45";
char lbl_1_data_502[] = "nulls-road_Null46";
char lbl_1_data_514[] = "nulls-road_Null47";
char lbl_1_data_526[] = "nulls-road_Null48";
char lbl_1_data_538[] = "nulls-road_Null49";
char lbl_1_data_54A[] = "nulls-road_Null50";
char *lbl_1_data_55C[] = { lbl_1_data_1D8, lbl_1_data_1EA, lbl_1_data_1FC, lbl_1_data_20E, lbl_1_data_220, lbl_1_data_232, lbl_1_data_244, lbl_1_data_256, lbl_1_data_268, lbl_1_data_27A, lbl_1_data_28C, lbl_1_data_29E, lbl_1_data_2B0, lbl_1_data_2C2, lbl_1_data_2D4, lbl_1_data_2E6, lbl_1_data_2F8, lbl_1_data_30A, lbl_1_data_31C, lbl_1_data_32E, lbl_1_data_340, lbl_1_data_352, lbl_1_data_364, lbl_1_data_376, lbl_1_data_388, lbl_1_data_39A, lbl_1_data_3AC, lbl_1_data_3BE, lbl_1_data_3D0, lbl_1_data_3E2, lbl_1_data_3F4, lbl_1_data_406, lbl_1_data_418, lbl_1_data_42A, lbl_1_data_43C, lbl_1_data_44E, lbl_1_data_460, lbl_1_data_472, lbl_1_data_484, lbl_1_data_496, lbl_1_data_4A8, lbl_1_data_4BA, lbl_1_data_4CC, lbl_1_data_4DE, lbl_1_data_4F0, lbl_1_data_502, lbl_1_data_514, lbl_1_data_526, lbl_1_data_538, lbl_1_data_54A };
char lbl_1_data_624[] = "mg714_all-kuri-null1";
char lbl_1_data_639[] = "mg714_all-kuri-null2";
char lbl_1_data_64E[] = "mg714_all-kuri-null3";
char lbl_1_data_663[] = "mg714_all-kuri-null4";
char lbl_1_data_678[] = "mg714_all-kuri-null5";
char lbl_1_data_68D[] = "mg714_all-kuri-null6";
char lbl_1_data_6A2[] = "mg714_all-kuri-null7";
char lbl_1_data_6B7[] = "mg714_all-kuri-null8";
char lbl_1_data_6CC[] = "mg714_all-kuri-null9";
char lbl_1_data_6E1[] = "mg714_all-kuri-null10";
char lbl_1_data_6F7[] = "mg714_all-kuri-null11";
char *lbl_1_data_710[] = { lbl_1_data_624, lbl_1_data_639, lbl_1_data_64E, lbl_1_data_663, lbl_1_data_678, lbl_1_data_68D, lbl_1_data_6A2, lbl_1_data_6B7, lbl_1_data_6CC, lbl_1_data_6E1, lbl_1_data_6F7 };
char lbl_1_data_73C[] = "mg714_all-heyho-null";
char *lbl_1_data_754 = lbl_1_data_73C;
char lbl_1_data_758[] = "stage-kuri-null1";
char lbl_1_data_769[] = "stage-kuri-null2";
char lbl_1_data_77A[] = "stage-kuri-null3";
char lbl_1_data_78B[] = "stage-kuri-null4";
char lbl_1_data_79C[] = "stage-kuri-null5";
char *lbl_1_data_7B0[] = { lbl_1_data_758, lbl_1_data_769, lbl_1_data_77A, lbl_1_data_78B, lbl_1_data_79C };
char lbl_1_data_7C4[] = "stage-heyho-null1";
char *lbl_1_data_7D8[] = { lbl_1_data_7C4 };
s16 lbl_1_data_7DC[4] = { 0, 0, 0, 0 };
MGTIMER *lbl_1_data_7E4[4] = { NULL, NULL, NULL, NULL };
s32 lbl_1_data_7F4 = 18000;
float lbl_1_data_7F8[3] = { 0.0f, 5000.0f, 3000.0f };
HuVecF lbl_1_data_804 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_810 = { 982.0f, 549.0f, -961.0f };
HuVecF lbl_1_data_81C = { 238.0f, 1260.0f, -947.0f };
HuVecF lbl_1_data_828 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_834 = { 0.0f, 136.0f, -73.0f };
HuVecF lbl_1_data_840 = { 0.0f, 344.0f, 1048.0f };
HuVecF lbl_1_data_84C[8] = { { -300.0f, 100.0f, 300.0f }, { -200.0f, 100.0f, 300.0f }, { -100.0f, 100.0f, 300.0f }, { 100.0f, 100.0f, 300.0f }, { 0.0f, 1.0f, 1420.0f }, { 0.0f, 1.0f, 1310.0f }, { -135.0f, 1.0f, 1470.0f }, { 135.0f, 1.0f, 1470.0f } };
unsigned int lbl_1_data_8AC[6] = { MP7_DATANUM(0x00AA001F), MP7_DATANUM(0x00AA005A), MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00B00007), 0 };
char lbl_1_data_8C4[] = "nulls-number_null";
char lbl_1_data_8D6[] = "handle-null";
char lbl_1_data_8E2[] = "c_null";

/* .bss is laid out in reverse declaration order. */
s16 lbl_1_bss_48DA[4];
s16 lbl_1_bss_48D8;
s32 lbl_1_bss_48D4;
HuVecF lbl_1_bss_467C[50];
float lbl_1_bss_45B4[50];
HuVecF lbl_1_bss_4584[4];
float lbl_1_bss_4574[4];
s16 lbl_1_bss_455E[11];
s16 lbl_1_bss_4548[11];
s16 lbl_1_bss_4546[1];
s16 lbl_1_bss_4544;
s32 lbl_1_bss_4540;
s32 lbl_1_bss_453C;
s32 lbl_1_bss_4538;
s32 lbl_1_bss_4534;
M714_STAGE *lbl_1_bss_4530;
s16 lbl_1_bss_4528[4];
M714_LEAF lbl_1_bss_68[400];
M714_MAIN *lbl_1_bss_64;
s16 lbl_1_bss_60;
M714_KART *lbl_1_bss_50[4];
s32 lbl_1_bss_4C;
s16 lbl_1_bss_48;
M714_PLAYER *lbl_1_bss_38[4];
s16 lbl_1_bss_18[4][4];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
MGTIMER *lbl_1_bss_C;
MGTIMER *lbl_1_bss_8;

#pragma auto_inline on
float fn_1_380(float angle)
{
    if (angle > M_PI) {
        angle -= 2 * M_PI;
    }
    if (angle < -M_PI) {
        angle += 2 * M_PI;
    }
    return angle;
}

s32 fn_1_3D4(s16 cameraBit, HuVecF *pos, s16 seId)
{
    HuVecF pos2D;
    s16 pan;
    u8 vol;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > 540.0f) {
            pan = 80;
        } else if (pos2D.x < 30.0f) {
            pan = 48;
        } else {
            pan = 48.0f + 32.0f * (pos2D.x - 30.0f) / 510.0f;
        }
    }
    if (pos2D.x > 380.0f) {
        vol = 127;
    } else if (pos2D.x < 60.0f) {
        vol = 104;
    } else {
        vol = 104.0f + 23.0f * (pos2D.y - 60.0f) / 320.0f;
    }
    return HuAudFXPlayVolPan(seId, vol, pan);
}

void fn_1_560(s16 cameraBit, HuVecF *pos, s32 seNo)
{
    HuVecF pos2D;
    s16 pan;
    u8 vol;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > 540.0f) {
            pan = 80;
        } else if (pos2D.x < 30.0f) {
            pan = 48;
        } else {
            pan = 48.0f + 32.0f * (pos2D.x - 30.0f) / 510.0f;
        }
    }
    if (pos2D.x > 380.0f) {
        vol = 127;
    } else if (pos2D.x < 60.0f) {
        vol = 104;
    } else {
        vol = 104.0f + 23.0f * (pos2D.y - 60.0f) / 320.0f;
    }
    HuAudFXPanning(seNo, pan);
    HuAudFXVolSet(seNo, vol);
}

void fn_1_6FC(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_724(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_758(s32 no)
{
    s32 i;
    s32 num;
    s32 last;
    float t;

    num = lbl_1_bss_38[no]->unk70;
    if (num > 5) {
        num = 5;
    }
    for (i = 0; i < num; i++) {
        HuSprScaleSet(lbl_1_bss_4528[no], i, 1.0f, 1.0f);
        HuSprTPLvlSet(lbl_1_bss_4528[no], i, 1.0f);
        HuSprAttrReset(lbl_1_bss_4528[no], i, HUSPR_ATTR_DISPOFF);
    }
    for (; i < 5; i++) {
        HuSprAttrSet(lbl_1_bss_4528[no], i, HUSPR_ATTR_DISPOFF);
    }
    if (lbl_1_bss_38[no]->unk78) {
        lbl_1_bss_38[no]->unk78--;
        last = num - 1;
        t = lbl_1_bss_38[no]->unk78 / 15.0f;
        HuSprScaleSet(lbl_1_bss_4528[no], last, 1.0f + 1.5f * t, 1.0f + 1.5f * t);
        HuSprTPLvlSet(lbl_1_bss_4528[no], last, 1.0f - t);
    }
}

void fn_1_9A0(OMOBJ *obj)
{
    s32 i;

    lbl_1_bss_64 = fn_1_A0(60, 0x44, fn_1_29AC);
    lbl_1_bss_4530 = fn_1_A0(10, 8, fn_1_3C38);
    lbl_1_bss_4C = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_50[i] = fn_1_A0(30, 0x2C, fn_1_5AF4);
        lbl_1_bss_50[i]->no = i;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_38[i] = fn_1_A0(20, 0xFC, fn_1_9E20);
        lbl_1_bss_38[i]->no = i;
    }
    lbl_1_data_7F4 = GWMgRecordGet(3);
    Hu3DReflectNoSet(4);
    lbl_1_bss_48 = -1;
    fn_1_140(obj, fn_1_B04);
}

void fn_1_B04(OMOBJ *obj)
{
    M714_WORK *work;

    work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        if (!_CheckFlag(MP7_DATANUM(0x30002))) {
                lbl_1_bss_8 = MgTimerCreate(1);
                MgTimerParamSet(lbl_1_bss_8, 0, 18000, lbl_1_data_7F4);
                MgTimerPosSet(lbl_1_bss_8, 292.0f, 74.0f);
            MgTimerRecordDispOn(lbl_1_bss_8);
        } else {
                lbl_1_bss_8 = MgTimerCreate(2);
                MgTimerParamSet(lbl_1_bss_8, 0, 18000, 0);
                MgTimerPosSet(lbl_1_bss_8, 292.0f, 62.0f);
                MgTimerRecordDispOn(lbl_1_bss_8);
            }
        fn_1_140(obj, fn_1_C44);
        return;
    }
}

static inline void fn_1_ScoreSet(s32 playerNo, s32 score)
{
    *(s32 *)((u8 *)&GwPlayer[playerNo] + 0x34) = score;
}

void fn_1_C44(OMOBJ *obj)
{
    ANIMDATA *anim2;
    ANIMDATA *anim1;
    M714_WORK *work;
    s32 i;
    s32 j;
    s32 cnt;
    s32 k;
    HUSPRID sprId;
    s32 sum;
    s32 num;

    work = obj->data;
    if (_CheckFlag(MP7_DATANUM(0x30002))) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_38[i]->unk90 == 1 && lbl_1_bss_38[i]->unk92 > 0) {
                lbl_1_bss_38[i]->unk92--;
            }
        }
    }
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_14 == 0) {
            MgSeqModeChangeOff();
            lbl_1_bss_14 = 1;
            for (i = 0; i < 4; i++) {
                s32 sizeX = 0x98;
                s32 boxPos[4][2] = { { 94, 59 }, { 482, 59 }, { 94, 421 }, { 482, 421 } };
                s32 grpPos[4][2] = { { 74, 58 }, { 462, 58 }, { 74, 420 }, { 462, 420 } };
                s32 timerPos[4][2] = { { 122, 66 }, { 510, 66 }, { 122, 428 }, { 510, 428 } };
                u8 charNo[1];

                charNo[0] = lbl_1_bss_50[i]->charNo;
                lbl_1_data_7DC[i] = MgScoreBoxCreateCharMulti(sizeX, 0x30, 1, charNo);
                MgScoreBoxPosSet(lbl_1_data_7DC[i], boxPos[i][0], boxPos[i][1]);
                MgScoreBoxColorSet(lbl_1_data_7DC[i], lbl_1_rodata_20[i][0], lbl_1_rodata_20[i][1], lbl_1_rodata_20[i][2]);
                anim1 = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0xBA000E), HU_MEMNUM_OVL, HEAP_MODEL));
                anim2 = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0xBA000F), HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_4528[i] = HuSprGrpCreate(10);
                for (j = 0; j < 5; j++) {
                    sprId = HuSprCreate(anim1, 0x30, 0);
                    HuSprGrpMemberSet(lbl_1_bss_4528[i], j, sprId);
                    HuSprPosSet(lbl_1_bss_4528[i], j, 20.0f * j, 0.0f);
                    sprId = HuSprCreate(anim2, 0x31, 0);
                    HuSprGrpMemberSet(lbl_1_bss_4528[i], j + 5, sprId);
                    HuSprPosSet(lbl_1_bss_4528[i], j + 5, 20.0f * j, 0.0f);
                }
                HuSprGrpPosSet(lbl_1_bss_4528[i], grpPos[i][0], grpPos[i][1]);
                HuSprGrpDrawNoSet(lbl_1_bss_4528[i], 0);
                HuSprGrpAttrSet(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                if (_CheckFlag(MP7_DATANUM(0x30002))) {
                    lbl_1_data_7E4[i] = MgTimerCreate(2);
                    MgTimerParamSet(lbl_1_data_7E4[i], 0, 0x1518, 0);
                    MgTimerPosSet(lbl_1_data_7E4[i], timerPos[i][0], timerPos[i][1]);
                    MgTimerModeOnSet(lbl_1_data_7E4[i], 2);
                    MgScoreBoxDispSet(lbl_1_data_7E4[i]->winGrpId, 0);
                    lbl_1_data_7E4[i]->winDispF = 0;
                    MgTimerRecordDispOff(lbl_1_data_7E4[i]);
                }
            }
            MgTimerModeOnSet(lbl_1_bss_8, 0);
        } else {
            if (!_CheckFlag(MP7_DATANUM(0x30002))) {
                for (i = 0; i < 4; i++) {
                    HuSprGrpAttrReset(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                    fn_1_758(i);
                }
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
            } else {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_38[i]->unk92 > 0) {
                        HuSprGrpAttrReset(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                        fn_1_758(i);
                        MgTimerRecordDispOff(lbl_1_data_7E4[i]);
                    } else {
                        HuSprGrpAttrSet(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                        MgTimerRecordDispOn(lbl_1_data_7E4[i]);
                    }
                }
            }
            if (!_CheckFlag(MP7_DATANUM(0x30002))) {
                if (lbl_1_bss_38[0]->unk70 >= 5 || lbl_1_bss_38[1]->unk70 >= 5 || lbl_1_bss_38[2]->unk70 >= 5 || lbl_1_bss_38[3]->unk70 >= 5) {
                    for (i = 0; i < 4; i++) {
                        cnt = 0;
                        if (lbl_1_bss_38[i]->unk70 >= 5) {
                            lbl_1_bss_48 = i;
                            cnt = 1;
                            for (j = i + 1; j < 4; j++) {
                                if (lbl_1_bss_38[j]->unk70 >= 5) {
                                    cnt++;
                                }
                            }
                        }
                        if (cnt == 1) {
                            break;
                        }
                        if (cnt > 1) {
                            cnt = frandmod(cnt);
                            if (cnt == 0) {
                                break;
                            }
                            for (j = i + 1; j < 4; j++) {
                                if (lbl_1_bss_38[j]->unk70 >= 5) {
                                    cnt--;
                                }
                                if (cnt == 0) {
                                    lbl_1_bss_48 = j;
                                    break;
                                }
                            }
                            break;
                        }
                    }
                    if (MgTimerValueGet(lbl_1_bss_8) < lbl_1_data_7F4) {
                        if (GwPlayerConf[lbl_1_bss_38[lbl_1_bss_48]->unk2].type == 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                            lbl_1_bss_10 = 1;
                            lbl_1_data_7F4 = MgTimerValueGet(lbl_1_bss_8);
                            MgSeqRecordSet(lbl_1_data_7F4);
                        }
                    }
                    MgTimerModeOffSet(lbl_1_bss_8);
                    MgSeqModeNext();
                }
            } else {
                sum = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_38[i]->unk90 == 0) {
                        if (lbl_1_bss_38[i]->unk70 >= 5) {
                            lbl_1_bss_38[i]->unk90 = 1;
                            if (!lbl_1_data_7E4[i]->stopF) {
                                lbl_1_data_7E4[i]->stopF = TRUE;
                                lbl_1_data_7E4[i]->mode = 1;
                            }
                            lbl_1_bss_38[i]->unk94 = MgTimerValueGet(lbl_1_data_7E4[i]);
                        } else if (MgTimerValueGet(lbl_1_bss_8) == 0x1518) {
                            lbl_1_bss_38[i]->unk90 = 1;
                            lbl_1_bss_38[i]->unk94 = 0x1518;
                            if (!lbl_1_data_7E4[i]->stopF) {
                                lbl_1_data_7E4[i]->stopF = TRUE;
                                lbl_1_data_7E4[i]->mode = 1;
                            }
                        }
                    }
                    sum += lbl_1_bss_38[i]->unk90;
                }
                if (sum == 4) {
                    MgTimerModeOffSet(lbl_1_bss_8);
                    MgSeqModeNext();
                }
            }
        }
    }
    if (MgSeqModeGet() == 6) {
        if (!_CheckFlag(MP7_DATANUM(0x30002))) {
            for (i = 0; i < 4; i++) {
                HuSprGrpAttrReset(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                fn_1_758(i);
            }
            if (MgSeqFrameNoGet() == 0) {
                s32 win[4] = { -1, -1, -1, -1 };
                num = 0;
                if (lbl_1_bss_C != NULL && !lbl_1_bss_C->stopF) {
                    lbl_1_bss_C->stopF = TRUE;
                    lbl_1_bss_C->mode = 1;
                }
                for (k = 0; k < 4; k++) {
                    if (lbl_1_bss_48 == lbl_1_bss_50[k]->no) {
                        lbl_1_bss_50[k]->unk4 = 1;
                        win[num] = lbl_1_bss_50[k]->player->charNo;
                        num++;
                        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                            GwPlayer[(k) & 3].mgCoinBonus = 10;
                        }
                    }
                }
                MgSeqWinSet(win[0], win[1], win[2], win[3]);
                MgTimerModeOffSet(lbl_1_bss_8);
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_38[i]->unk92 > 0) {
                    HuSprGrpAttrReset(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                    fn_1_758(i);
                } else {
                    HuSprGrpAttrSet(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
                    MgTimerRecordDispOn(lbl_1_data_7E4[i]);
                }
            }
        }
    }
    if (MgSeqModeGet() == 7) {
        if (!_CheckFlag(MP7_DATANUM(0x30002))) {
            work->unk4 = 0;
            fn_1_140(obj, fn_1_2434);
        } else {
            for (i = 0; i < 4; i++) {
                fn_1_ScoreSet(i, lbl_1_bss_38[i]->unk94);
            }
            MgSeqModeSet(9);
        }
    }
}

void fn_1_2434(OMOBJ *obj)
{
    M714_WORK *work;
    s32 i;

    work = obj->data;
    work->unk4++;
    if (work->unk4 > 60 && lbl_1_bss_10) {
        MgTimerRecordSet(lbl_1_bss_8, -1);
    }
    if (work->unk4 == 60) {
        for (i = 0; i < 4; i++) {
            MgScoreBoxDispSet(lbl_1_data_7DC[i], 0);
            HuSprGrpAttrSet(lbl_1_bss_4528[i], HUSPR_ATTR_DISPOFF);
        }
    }
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_48 == -1) {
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
    MgSeqModeGet() == 10;
}

void fn_1_259C(M714_MAIN *cam, HuVecF *target, float angle, HuVecF *ofs)
{
    cam->target.x = target->x;
    cam->target.y = target->y;
    cam->target.z = target->z;
    cam->pos.x = ofs->x + (cam->target.x - 500.0 * cos(angle));
    cam->pos.y = 500.0f + cam->target.y;
    cam->pos.z = ofs->z + (cam->target.z + 500.0 * sin(angle));
    Hu3DCameraPosSetV(1, &cam->pos, &lbl_1_data_804, &cam->target);
}

void fn_1_2698(HuVecF *pos, HuVecF *target)
{
    s16 i;
    float maxX;
    float minX;
    float maxZ;
    float minZ;
    float dist;
    float ofs;
    HuVecF actorPos;
    HuVecF size;

    maxX = 0.0f;
    minX = 0.0f;
    maxZ = 0.0f;
    minZ = 0.0f;
    for (i = 0; i < 4; i++) {
        MgActorPosGet(lbl_1_bss_38[i]->actor, &actorPos);
        if (actorPos.x > maxX) {
            maxX = actorPos.x;
        }
        if (actorPos.x < minX) {
            minX = actorPos.x;
        }
        if (actorPos.z > maxZ) {
            maxZ = actorPos.z;
        }
        if (actorPos.z < minZ) {
            minZ = actorPos.z;
        }
    }
    if (maxX > 2040.0f) {
        maxX = 2040.0f;
    }
    if (minX < -1980.0f) {
        minX = -1980.0f;
    }
    target->x = (maxX + minX) / 2.0f;
    target->y = 0.0f;
    target->z = (maxZ + minZ) / 2.0f;
    size.x = maxX - minX;
    size.y = 0.0f;
    size.z = 3100.0f;
    dist = size.x;
    size.z *= 0.9f;
    if (size.z > dist) {
        dist = size.z;
    }
    if (dist < 1500.0f) {
        dist = 1500.0f;
    }
    dist += 1125.0f;
    target->y += 100.0f;
    if (size.x > size.z) {
        ofs = 0.1f * (size.x - size.z);
    }
    target->z -= ofs;
    target->z += 200.0f;
    target->z = 300.0f;
    pos->x = target->x;
    pos->y = target->y + dist * cos(M_PI / 6);
    pos->z = target->z + dist * sin(M_PI / 6);
}

void fn_1_29AC(OMOBJ *obj)
{
    M714_MAIN *work;

    work = obj->data;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->target.x = lbl_1_data_810.x;
    work->target.y = lbl_1_data_810.y;
    work->target.z = lbl_1_data_810.z;
    work->pos.x = lbl_1_data_81C.x;
    work->pos.y = lbl_1_data_81C.y;
    work->pos.z = lbl_1_data_81C.z;
    Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_804, &work->target);
    work->unk3C = 0;
    work->unk3E = 1;
    work->unk40 = 2;
    work->unk38 = 0;
    fn_1_140(obj, fn_1_2B18);
}

#pragma auto_inline off
void fn_1_2B18(OMOBJ *obj)
{
    M714_MAIN *work;

    work = obj->data;
    work->unk38++;
    if (work->unk38 <= 10) {
        MgSeqModeChangeOff();
    }
    if (lbl_1_bss_38[3]->unk7C == 2) {
        work->unk38 = 0;
        fn_1_140(obj, fn_1_2B9C);
        return;
    }
}

void fn_1_2B9C(OMOBJ *obj)
{
    M714_MAIN *work;
    float t;
    HuVecF pos;
    HuVecF target;

    work = obj->data;
    t = work->unk38 / 60.0f;
    fn_1_2698(&pos, &target);
    work->target.x = lbl_1_data_810.x + t * (target.x - lbl_1_data_810.x);
    work->target.y = lbl_1_data_810.y + t * (target.y - lbl_1_data_810.y);
    work->target.z = lbl_1_data_810.z + t * (target.z - lbl_1_data_810.z);
    work->pos.x = lbl_1_data_81C.x + t * (pos.x - lbl_1_data_81C.x);
    work->pos.y = lbl_1_data_81C.y + t * (pos.y - lbl_1_data_81C.y);
    work->pos.z = lbl_1_data_81C.z + t * (pos.z - lbl_1_data_81C.z);
    Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_804, &work->target);
    work->unk18 = target.x;
    work->unk1C = target.z;
    work->unk38++;
    if (work->unk38 > 60) {
        work->unk38 = 0;
        MgSeqModeNext();
        fn_1_140(obj, fn_1_2D8C);
        return;
    }
}

void fn_1_2D8C(OMOBJ *obj)
{
    M714_MAIN *work;
    HuVecF pos;
    HuVecF target;

    work = obj->data;
    fn_1_2698(&pos, &target);
    Hu3DCameraPosSetV(1, &pos, &lbl_1_data_804, &target);
    work->unk18 = target.x;
    work->unk1C = target.z;
    if (MgSeqModeGet() == 5) {
        void *data = obj->data;

        Hu3DMotionShiftSet(lbl_1_bss_4546[0], lbl_1_bss_4538, 0.0f, 4.0f, 0);
        fn_1_140(obj, fn_1_2E58);
        return;
    }
}

void fn_1_2E58(OMOBJ *obj)
{
    M714_MAIN *work;
    HuVecF pos;
    HuVecF target;

    work = obj->data;
    if (work->unk3C == 0) {
        fn_1_2698(&pos, &target);
        Hu3DCameraPosSetV(1, &pos, &lbl_1_data_804, &target);
    }
    if (MgSeqModeGet() == 6 && lbl_1_bss_48 != -1) {
        lbl_1_bss_60 = 1;
        work->unk38 = 0;
        fn_1_140(obj, fn_1_2F6C);
        return;
    }
    if (MgSeqModeGet() == 5 && Hu3DMotionEndCheck(lbl_1_bss_4546[0])) {
        Hu3DMotionShiftSet(lbl_1_bss_4546[0], lbl_1_bss_453C, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_2F6C(OMOBJ *obj)
{
    M714_MAIN *work;

    work = obj->data;
    if (MgSeqModeGet() == 7) {
        work->unk38 = 0;
        fn_1_140(obj, fn_1_2FC8);
        return;
    }
}

void fn_1_2FC8(OMOBJ *obj)
{
    M714_MAIN *work;
    HuVecF target;
    HuVecF pos;
    HuVecF up;

    work = obj->data;
    if (work->unk38 == 0) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    } else if (work->unk38 == 60) {
        work->target.x = lbl_1_data_834.x;
        work->target.y = lbl_1_data_834.y;
        work->target.z = lbl_1_data_834.z;
        work->pos.x = work->target.x + lbl_1_data_840.x;
        work->pos.y = work->target.y + lbl_1_data_840.y;
        work->pos.z = work->target.z + lbl_1_data_840.z;
        Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_804, &work->target);
        Hu3DShadowMultiCreate(30.0f, 20.0f, 5000.0f, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target.x = lbl_1_data_834.x;
        target.y = lbl_1_data_834.y;
        target.z = lbl_1_data_834.z;
        pos.x = target.x - 100.0f;
        pos.y = 3000.0f + target.y;
        pos.z = target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
        WipeCreate(WIPE_MODE_IN, 5, 60);
    }
    work->unk38++;
}
#pragma auto_inline on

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

static inline float fn_1_AngleGet(HuVecF *a, HuVecF *b)
{
    float dz = b->z - a->z;
    return atan2(dz, b->x - a->x);
}

static inline float fn_1_AngleGet2(float x1, float z1, float x2, float z2)
{
    return atan2(z2 - z1, x2 - x1);
}

void fn_1_31D4(s32 no1, s32 no2)
{
    float distSq;
    float ax;
    float az;
    float bx;
    float bz;
    float angle1;
    float angle2;
    float diff;
    HuVecF pos1;
    HuVecF pos2;

    ax = lbl_1_bss_38[no1]->unkB0;
    az = lbl_1_bss_38[no1]->unkB8;
    bx = lbl_1_bss_38[no2]->unkB0;
    bz = lbl_1_bss_38[no2]->unkB8;
    distSq = (bx - ax) * (bx - ax) + (bz - az) * (bz - az);
    if (distSq > 36.0f) {
        if (MgSeqModeGet() == 5) {
            if (lbl_1_bss_48DA[no1] == 0) {
                fn_1_3D4(1, &lbl_1_bss_38[no1]->unkA4, 0x573);
                lbl_1_bss_48DA[no1] = 30;
            }
            if (lbl_1_bss_38[no1]->unkF0 == 0) {
                omVibrate(lbl_1_bss_38[no1]->unk2, 8.0f + fn_1_sqrtf(distSq) / 16.0f, 7, 3);
                lbl_1_bss_38[no1]->unkF0 = 45;
            }
            if (lbl_1_bss_38[no2]->unkF0 == 0) {
                omVibrate(lbl_1_bss_38[no2]->unk2, 8.0f + fn_1_sqrtf(distSq) / 16.0f, 7, 3);
                lbl_1_bss_38[no2]->unkF0 = 45;
            }
        }
        pos1 = lbl_1_bss_38[no1]->unkA4;
        pos2 = lbl_1_bss_38[no2]->unkA4;
        angle1 = fn_1_AngleGet(&pos1, &pos2);
        angle2 = fn_1_AngleGet2(ax, az, bx, bz);
        diff = fn_1_380(angle2 - angle1);
        if (diff > 0.0f) {
            lbl_1_bss_38[no1]->unk98 += 0.061086523819801536;
        } else {
            lbl_1_bss_38[no1]->unk98 -= 0.061086523819801536;
        }
        lbl_1_bss_38[no1]->unkB0 = 0.45f * ax + 0.55f * bx;
        lbl_1_bss_38[no1]->unkB8 = 0.45f * az + 0.55f * bz;
    }
}

void fn_1_3980(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_18[i][j] = 0;
        }
    }
}

void fn_1_39E4(void)
{
    s32 i;
    s32 j;
    float dy;
    float dx;
    float dz;

    fn_1_3980();
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            dy = lbl_1_bss_38[i]->unkA4.y - lbl_1_bss_38[j]->unkA4.y;
            if (dy > -100.0f && dy < 100.0f) {
                dx = lbl_1_bss_38[i]->unkA4.x - lbl_1_bss_38[j]->unkA4.x;
                dz = lbl_1_bss_38[i]->unkA4.z - lbl_1_bss_38[j]->unkA4.z;
                if (dx * dx + dz * dz < 25600.0f) {
                    lbl_1_bss_18[i][j] = lbl_1_bss_18[j][i] = 1;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (lbl_1_bss_18[i][j]) {
                fn_1_31D4(i, j);
            }
        }
    }
}

void fn_1_3C38(OMOBJ *obj)
{
    M714_STAGE *work;
    s32 i;
    float maxTime;
    HU3D_MODELID mdlList[100];
    Mtx mtx;
    COL_ATTRPARAM colParam;
    HuVecF pos;
    HuVecF rot;

    work = obj->data;
    frandom(OSGetTick());
    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 4, 0, -1, NULL);
    for (i = 0; i < 4; i++) {
        work->obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_6C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->obj->mdlId[3], HU3D_ATTR_DISPOFF);
    mdlList[0] = work->obj->mdlId[1];
    MgActorColMapInit(mdlList, 1, 8);
    MgActorColMapAttrParamGet(&colParam, 0x101);
    colParam.type = 1;
    colParam.speed = 1.0f;
    colParam.yDeviate = 0.0f;
    colParam.maxDot = 0.0f;
    colParam.attr = 0;
    MgActorColMapAttrParamSet(&colParam, 0x101);
    MgActorColMapMaskSet(1, 1);
    lbl_1_bss_455E[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D000B), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4548[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D001D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(lbl_1_bss_4548[0], 0.8f, 1.0f, 0.8f);
    lbl_1_bss_4540 = Hu3DJointMotion(lbl_1_bss_455E[0], HuDataSelHeapReadNum(MP7_DATANUM(0x5D000C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_455E[0], lbl_1_bss_4540);
    maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_455E[0]);
    Hu3DMotionTimeSet(lbl_1_bss_455E[0], maxTime * frandf());
    Hu3DModelAttrSet(lbl_1_bss_455E[0], HU3D_MOTATTR_LOOP);
    Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_710[0], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelPosSetV(lbl_1_bss_455E[0], &pos);
    Hu3DModelRotSetV(lbl_1_bss_455E[0], &rot);
    Hu3DModelCameraSet(lbl_1_bss_455E[0], 1);
    pos.y += 10.0f;
    Hu3DModelPosSetV(lbl_1_bss_4548[0], &pos);
    Hu3DModelLayerSet(lbl_1_bss_4548[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_4548[0], 1);
    for (i = 1; i < 11; i++) {
        lbl_1_bss_455E[i] = Hu3DModelLink(lbl_1_bss_455E[0]);
        lbl_1_bss_4548[i] = Hu3DModelLink(lbl_1_bss_4548[0]);
        Hu3DModelScaleSet(lbl_1_bss_4548[i], 0.8f, 1.0f, 0.8f);
        Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_710[i], mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        Hu3DModelPosSetV(lbl_1_bss_455E[i], &pos);
        Hu3DModelRotSetV(lbl_1_bss_455E[i], &rot);
        Hu3DModelCameraSet(lbl_1_bss_455E[i], 1);
        Hu3DMotionTimeSet(lbl_1_bss_455E[i], maxTime * frandf());
        pos.y += 10.0f;
        Hu3DModelPosSetV(lbl_1_bss_4548[i], &pos);
        Hu3DModelLayerSet(lbl_1_bss_4548[i], 1);
        Hu3DModelCameraSet(lbl_1_bss_4548[i], 1);
    }
    lbl_1_bss_4546[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D000D), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4544 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D001D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(lbl_1_bss_4544, 1.0f, 1.0f, 1.0f);
    lbl_1_bss_453C = Hu3DJointMotion(lbl_1_bss_4546[0], HuDataSelHeapReadNum(MP7_DATANUM(0x5D0010), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4538 = Hu3DJointMotion(lbl_1_bss_4546[0], HuDataSelHeapReadNum(MP7_DATANUM(0x5D000E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_4546[0], lbl_1_bss_453C);
    Hu3DModelAttrSet(lbl_1_bss_4546[0], HU3D_MOTATTR_LOOP);
    Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_754, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelPosSetV(lbl_1_bss_4546[0], &pos);
    Hu3DModelRotSetV(lbl_1_bss_4546[0], &rot);
    Hu3DModelCameraSet(lbl_1_bss_4546[0], 1);
    pos.y += 10.0f;
    Hu3DModelPosSetV(lbl_1_bss_4544, &pos);
    Hu3DModelLayerSet(lbl_1_bss_4544, 1);
    Hu3DModelCameraSet(lbl_1_bss_4544, 1);
    work->unk4 = 0;
    fn_1_140(obj, fn_1_4358);
}

void fn_1_4358(OMOBJ *obj)
{
    M714_STAGE *work;

    work = obj->data;
    fn_1_39E4();
    MgSeqModeGet() == 5;
    if (MgSeqModeGet() == 7) {
        work->unk4 = 0;
        fn_1_140(obj, fn_1_4E30);
    } else {
        work->unk4++;
    }
}

void fn_1_43D8(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_68[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_1DC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelScaleSet(lbl_1_bss_68[i].mdlId, 0.75f, 1.0f, 0.75f);
    }
    for (; i < 400; i++) {
        lbl_1_bss_68[i].mdlId = Hu3DModelLink(lbl_1_bss_68[i % 10].mdlId);
        Hu3DModelScaleSet(lbl_1_bss_68[i].mdlId, 0.75f, 1.0f, 0.75f);
    }
    for (i = 0; i < 400; i++) {
        lbl_1_bss_68[i].pos.x = 320.0f * (frandf() - 0.5f);
        lbl_1_bss_68[i].pos.z = -150.0f + 300.0f * (frandf() - 0.5f);
        lbl_1_bss_68[i].pos.y = 90.0f + 2410.0f * frandf();
        lbl_1_bss_68[i].pos.y += 400.0f;
        lbl_1_bss_68[i].rot.x = 360.0f * frandf();
        lbl_1_bss_68[i].rot.y = 360.0f * frandf();
        lbl_1_bss_68[i].rot.z = 360.0f * frandf();
        lbl_1_bss_68[i].unkC = lbl_1_bss_68[i].unk14 = 0.0f;
        lbl_1_bss_68[i].unk10 = 0.9f;
        lbl_1_bss_68[i].unk28 = 0;
        Hu3DModelCameraSet(lbl_1_bss_68[i].mdlId, 1);
    }
}

void fn_1_4710(void)
{
    s32 i;

    for (i = 0; i < 400; i++) {
        if (lbl_1_bss_68[i].unk28 == 0) {
            if (lbl_1_bss_68[i].pos.y < 400.0f) {
                lbl_1_bss_68[i].unkC += 0.5f * (frandf() - 0.5f);
                if (lbl_1_bss_68[i].unkC < -lbl_1_bss_68[i].unk10) {
                    lbl_1_bss_68[i].unkC = -lbl_1_bss_68[i].unk10;
                } else if (lbl_1_bss_68[i].unkC > lbl_1_bss_68[i].unk10) {
                    lbl_1_bss_68[i].unkC = lbl_1_bss_68[i].unk10;
                }
                lbl_1_bss_68[i].unk14 += 0.5f * (frandf() - 0.5f);
                if (lbl_1_bss_68[i].unk14 < -0.9f) {
                    lbl_1_bss_68[i].unk14 = -0.9f;
                } else if (lbl_1_bss_68[i].unk14 > 0.9f) {
                    lbl_1_bss_68[i].unk14 = 0.9f;
                }
            }
            if (lbl_1_bss_68[i].pos.y < 2500.0f && lbl_1_bss_68[i].pos.y > 90.0f) {
                lbl_1_bss_68[i].unk10 += 0.01f;
            }
            if (lbl_1_bss_68[i].pos.y < 400.0f) {
                lbl_1_bss_68[i].pos.x += lbl_1_bss_68[i].unkC;
            }
            lbl_1_bss_68[i].pos.y -= 0.9f + lbl_1_bss_68[i].unk10;
            if (lbl_1_bss_68[i].pos.y < 400.0f) {
                if (lbl_1_bss_68[i].pos.y > 90.0f) {
                    lbl_1_bss_68[i].pos.z += lbl_1_bss_68[i].unk14;
                } else {
                    lbl_1_bss_68[i].pos.z += 2.0f;
                }
            }
            lbl_1_bss_68[i].rot.x += 0.05f * (5.0f + 110.0f * frandf());
            if (lbl_1_bss_68[i].rot.x > 180.0f) {
                lbl_1_bss_68[i].rot.x -= 360.0f;
            }
            lbl_1_bss_68[i].rot.y += 0.1f * (5.0f + 110.0f * frandf());
            if (lbl_1_bss_68[i].rot.y > 180.0f) {
                lbl_1_bss_68[i].rot.y -= 360.0f;
            }
            if (lbl_1_bss_68[i].pos.z <= -50.0f && lbl_1_bss_68[i].pos.y <= 90.0f) {
                lbl_1_bss_68[i].pos.y = 100.0f;
                lbl_1_bss_68[i].rot.x = lbl_1_bss_68[i].rot.y = lbl_1_bss_68[i].rot.z = 0.0f;
                lbl_1_bss_68[i].unk28 = 1;
            }
            if (lbl_1_bss_68[i].pos.y <= 0.0f) {
                lbl_1_bss_68[i].pos.y = 10.0f;
                lbl_1_bss_68[i].rot.x = lbl_1_bss_68[i].rot.y = lbl_1_bss_68[i].rot.z = 0.0f;
                lbl_1_bss_68[i].unk28 = 1;
            }
        }
        Hu3DModelPosSetV(lbl_1_bss_68[i].mdlId, &lbl_1_bss_68[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_68[i].mdlId, &lbl_1_bss_68[i].rot);
    }
}

void fn_1_4E30(OMOBJ *obj)
{
    M714_STAGE *work;
    s32 i;
    s32 j;
    HU3D_MODEL *model;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;

    work = obj->data;
    fn_1_39E4();
    work->unk4++;
    if (work->unk4 == 60 && lbl_1_bss_48 != -1) {
        Hu3DModelKill(lbl_1_bss_4546[0]);
    }
    if (work->unk4 >= 60 && work->unk4 <= 60 && lbl_1_bss_48 != -1) {
        for (i = 0; i < 1; i++) {
            lbl_1_bss_4546[i] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D000D), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_453C = Hu3DJointMotion(lbl_1_bss_4546[i], HuDataSelHeapReadNum(MP7_DATANUM(0x5D0010), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(lbl_1_bss_4546[i], lbl_1_bss_453C);
            Hu3DModelAttrSet(lbl_1_bss_4546[i], HU3D_MOTATTR_LOOP);
        }
    }
    if (work->unk4 == 60 && lbl_1_bss_48 != -1) {
        fn_1_43D8();
        Hu3DModelShadowMapSet(work->obj->mdlId[3]);
        if (lbl_1_bss_10) {
            GWMgRecordSet(3, lbl_1_data_7F4);
        }
    }
    if (work->unk4 == 60 && lbl_1_bss_48 != -1) {
        Hu3DModelAttrSet(work->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(work->obj->mdlId[3], HU3D_ATTR_DISPOFF);
        for (i = 0; i < 11; i++) {
            Hu3DModelAttrSet(lbl_1_bss_455E[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_4548[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 5; i++) {
            Hu3DModelObjMtxGet(work->obj->mdlId[3], lbl_1_data_7B0[i], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(lbl_1_bss_455E[i], &pos);
            Hu3DModelRotSetV(lbl_1_bss_455E[i], &rot);
            Hu3DModelShadowSet(lbl_1_bss_455E[i]);
            Hu3DModelAttrReset(lbl_1_bss_455E[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 1; i++) {
            Hu3DModelObjMtxGet(work->obj->mdlId[3], lbl_1_data_7D8[i], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(lbl_1_bss_4546[i], &pos);
            Hu3DModelRotSetV(lbl_1_bss_4546[i], &rot);
            Hu3DModelShadowSet(lbl_1_bss_4546[i]);
            Hu3DModelAttrReset(lbl_1_bss_4546[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrSet(lbl_1_bss_38[i]->unk4, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_38[i]->unk6, HU3D_ATTR_DISPOFF);
            for (j = 0; j < 4; j++) {
                Hu3DModelAttrSet(lbl_1_bss_38[i]->unk8[j], HU3D_ATTR_DISPOFF);
            }
        }
        Hu3DModelObjMtxGet(work->obj->mdlId[3], lbl_1_data_158[0], mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        model = &Hu3DData[lbl_1_bss_50[lbl_1_bss_48]->player->actor->mdlId];
        mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
        mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
        Hu3DModelPosSetV(lbl_1_bss_50[lbl_1_bss_48]->player->actor->mdlId, &pos);
        for (j = 0, i = 1; i < 4; j++, i++) {
            if (j == lbl_1_bss_48) {
                j++;
            }
            Hu3DModelObjMtxGet(work->obj->mdlId[3], lbl_1_data_158[i], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            model = &Hu3DData[lbl_1_bss_50[j]->player->actor->mdlId];
            mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
            mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
            Hu3DModelPosSetV(lbl_1_bss_50[j]->player->actor->mdlId, &pos);
        }
        Hu3DModelObjMtxGet(work->obj->mdlId[3], lbl_1_data_178, mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        Hu3DModelPosSetV(lbl_1_bss_38[lbl_1_bss_48]->unk4, &pos);
        Hu3DModelRotSetV(lbl_1_bss_38[lbl_1_bss_48]->unk4, &rot);
        Hu3DModelAttrReset(lbl_1_bss_38[lbl_1_bss_48]->unk4, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_38[lbl_1_bss_48]->unk6, HU3D_ATTR_DISPOFF);
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrReset(lbl_1_bss_38[lbl_1_bss_48]->unk8[j], HU3D_ATTR_DISPOFF);
        }
    }
    if (work->unk4 >= 60 && lbl_1_bss_48 != -1) {
        fn_1_4710();
    }
}

void fn_1_5904(M714_KART *kart, s32 motNo, float shift, u32 attr)
{
    if (kart->motNo != motNo) {
        kart->motNo = motNo;
        CharMotionShiftSet(kart->charNo, kart->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_5980(M714_KART *kart)
{
    float start;

    if (kart->unk1C > kart->unk20) {
        if (kart->unk1C > 1.0f + kart->unk20) {
            kart->unk1C -= 1.0f;
        } else {
            kart->unk1C = kart->unk20;
        }
        if (kart->unk1C < -7.5f) {
            kart->unk1C = -7.5f;
        }
    } else if (kart->unk1C < kart->unk20) {
        if (kart->unk1C < kart->unk20 - 1.0f) {
            kart->unk1C += 1.0f;
        } else {
            kart->unk1C = kart->unk20;
        }
        if (kart->unk1C > 7.5f) {
            kart->unk1C = 7.5f;
        }
    }
    start = 7.5f - kart->unk1C;
    CharMotionShiftSet(kart->charNo, kart->player->omObj->mtnId[1], start, 0.0f, 0);
}

void fn_1_5AF4(OMOBJ *obj)
{
    M714_KART *work = obj->data;
    MGACTOR_PARAM param = { 0 };

    work->time = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->grpNo = GwPlayerConf[work->no].grpNo;
    work->padNo = GwPlayerConf[work->no].padNo;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->unk4 = 0;
    work->slot = work->no;
    lbl_1_bss_38[work->no]->unk2 = work->no;
    param.height = 100.0f;
    param.radius = 50.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, 1, 1, lbl_1_data_8AC);
    work->speed = 1.0f;
    work->type = GwPlayerConf[work->no].type;
    work->unk28 = 0;
    work->unk20 = work->unk1C = 0.0f;
    MgPlayerComStkOn(work->player);
    if (work->motNo != 0) {
        work->motNo = 0;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 1.0f, 0);
    }
    MgPlayerDespawn(work->player);
    MgActorPosSet(work->player->actor, &lbl_1_data_84C[work->slot]);
    work->player->actor->gravity = 0.0f;
    Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_140(obj, fn_1_5D8C);
}

void fn_1_5D8C(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    fn_1_A9A8(0, work->no);
    if (MgSeqModeGet() == 2) {
        work->time = 0;
        fn_1_140(obj, fn_1_5DF4);
        return;
    }
}

void fn_1_5DF4(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    work->time++;
    fn_1_5980(work);
    fn_1_A9A8(0, work->no);
    if (MgSeqModeGet() == 5) {
        work->time = 0;
        fn_1_140(obj, fn_1_5FB4);
        return;
    }
}

void fn_1_5FB4(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    fn_1_5980(work);
    fn_1_A9A8(0, work->no);
    if (MgSeqModeGet() == 5) {
        fn_1_140(obj, fn_1_6160);
        return;
    }
}

void fn_1_6160(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    fn_1_5980(work);
    fn_1_A9A8(0, work->no);
    if (MgSeqModeGet() == 6) {
        fn_1_140(obj, fn_1_630C);
        return;
    }
}

void fn_1_630C(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    fn_1_5980(work);
    fn_1_A9A8(0, work->no);
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        if (lbl_1_bss_48 != -1) {
            fn_1_140(obj, fn_1_64E8);
            return;
        } else {
            fn_1_140(obj, fn_1_6620);
            return;
        }
    }
}

void fn_1_64E8(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    if (lbl_1_bss_48 == -1) {
        fn_1_A9A8(0, work->no);
    } else if (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60)) {
        if (work->unk4 != 0) {
            fn_1_A9A8(1, work->no);
        }
    } else {
        fn_1_A9A8(0, work->no);
    }
    work->time++;
    if (work->time == 60) {
        Hu3DModelShadowSet(work->player->actor->mdlId);
        fn_1_5904(work, 2, 4.0f, 0);
    }
    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_6660);
        return;
    }
}

void fn_1_6620(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    fn_1_A9A8(0, work->no);
}

void fn_1_6660(OMOBJ *obj)
{
    M714_KART *work = obj->data;

    if (work->unk4 != 0) {
        fn_1_5904(work, 3, 4.0f, 0);
        fn_1_A9A8(1, work->no);
    } else {
        fn_1_5904(work, 4, 4.0f, 0);
    }
}

void fn_1_6740(M714_PLAYER *player)
{
    float dist;
    float min;
    HuVecF pos;
    s32 i;

    min = 100000000.0f;
    pos = player->unkA4;
    for (i = 0; i < lbl_1_bss_48D4; i++) {
        dist = (lbl_1_bss_467C[i].x - pos.x) * (lbl_1_bss_467C[i].x - pos.x) + (lbl_1_bss_467C[i].z - pos.z) * (lbl_1_bss_467C[i].z - pos.z);
        if (dist < min) {
            min = dist;
            player->unkD8 = i;
        }
    }
    player->unkD8 = (lbl_1_bss_48D4 + player->unkD8 + 2) % (u32)lbl_1_bss_48D4;
}

void fn_1_6878(M714_PLAYER *player)
{
    HuVecF pos;
    float dist;

    pos = player->unkA4;
    dist = (lbl_1_bss_467C[player->unkD8].x - pos.x) * (lbl_1_bss_467C[player->unkD8].x - pos.x) + (lbl_1_bss_467C[player->unkD8].z - pos.z) * (lbl_1_bss_467C[player->unkD8].z - pos.z);
    if (dist < 360000.0f) {
        player->unkD8 = (lbl_1_bss_48D4 + player->unkD8 + 1) % (u32)lbl_1_bss_48D4;
    } else if (dist > 1440000.0f) {
        player->unkD8 = (lbl_1_bss_48D4 + player->unkD8 - 1) % (u32)lbl_1_bss_48D4;
    }
}

static inline float fn_1_Atan2Inner(float dz, float dx)
{
    return atan2(dz, dx);
}

static inline float fn_1_Atan2DXZ(float dz, float dx)
{
    return fn_1_Atan2Inner(dz, dx);
}

void fn_1_69CC(M714_PLAYER *player)
{
    float angle1;
    float angle2;
    float diff;
    float rate;
    u32 next;

    angle1 = fn_1_Atan2DXZ(lbl_1_bss_467C[player->unkD8].z - player->unkA4.z, lbl_1_bss_467C[player->unkD8].x - player->unkA4.x);
    next = (lbl_1_bss_48D4 + player->unkD8 + 1) % (u32)lbl_1_bss_48D4;
    angle2 = fn_1_Atan2DXZ(lbl_1_bss_467C[next].z - player->unkA4.z, lbl_1_bss_467C[next].x - player->unkA4.x);
    diff = fn_1_380(angle1 - angle2);
    rate = 0.0f;
    player->unkDC = fn_1_380(angle1 + diff * rate);
}

float fn_1_6C84(M714_PLAYER *player, s32 mode)
{
    float stick;
    float diff;
    float angle;

    if (_CheckFlag(MP7_DATANUM(0x30002)) && player->unk90 == 1) {
        return 0.0f;
    }
    angle = player->unk98;
    diff = fn_1_380(player->unkDC - angle);
    if (diff > 1.5707963267948966 || diff < -1.5707963267948966) {
        stick = 57.29577951308232 * (diff / 2.8f);
        if (stick > 2.5f) {
            stick = 2.5f;
        }
        if (stick < -2.5f) {
            stick = -2.5f;
        }
        return stick;
    }
    switch (mode) {
        case 1:
        case 3:
            angle = player->unk98;
            diff = fn_1_380(player->unkDC - angle);
            stick = 57.29577951308232 * (diff / 2.8f);
            if (stick > 1.0f) {
                stick = 1.0f;
            }
            if (stick < -1.0f) {
                stick = -1.0f;
            }
            if (player->unkBC > 14.0f) {
                if (player->unkE0 != 0) {
                    player->unkE0--;
                } else {
                    player->unkE4 = lbl_1_rodata_3C[lbl_1_bss_50[player->unk2]->comDif] * (0.5f - frandf());
                    player->unkE0 = lbl_1_rodata_2C[lbl_1_bss_50[player->unk2]->comDif];
                }
            } else {
                player->unkE4 = 0.0f;
                player->unkE0 = 0;
            }
            if (MgSeqModeGet() == 5) {
                stick += player->unkE4;
            }
            if (stick > 1.0f) {
                stick = 1.0f;
            }
            if (stick < -1.0f) {
                stick = -1.0f;
            }
            return stick;
        case 2:
            angle = player->unk98;
            diff = fn_1_380(player->unkDC - angle);
            stick = 57.29577951308232 * (diff / 2.8f);
            if (stick > 1.0f) {
                stick = 1.0f;
            }
            if (stick < -1.0f) {
                stick = -1.0f;
            }
            return stick;
        default:
            return HuPadStkXf[lbl_1_bss_50[player->unk2]->padNo];
    }
}

s32 fn_1_7184(M714_PLAYER *player, s32 mode)
{
    if (_CheckFlag(MP7_DATANUM(0x30002)) && player->unk90 == 1) {
        return 0;
    }
    switch (mode) {
        case 1:
            if (player->unkBC > lbl_1_rodata_4C[lbl_1_bss_50[player->unk2]->comDif]) {
                return 0;
            }
            return 1;
        case 2:
        case 3:
            return 1;
        default:
            return HuPadBtnRep[lbl_1_bss_50[player->unk2]->padNo] & PAD_BUTTON_A;
    }
}

s32 fn_1_727C(M714_PLAYER *player, s32 mode)
{
    float diff;
    float speed;

    if (_CheckFlag(MP7_DATANUM(0x30002)) && player->unk90 == 1) {
        return 1;
    }
    switch (mode) {
        case 1:
            diff = fn_1_380(player->unkDC - player->unk98);
            speed = player->unkBC / 38.0f;
            if (speed > 0.9f && (diff < -0.39269908169872414 || diff > 0.39269908169872414)) {
                player->unkF8++;
                return 1;
            }
            return 0;
        case 2:
        case 3:
            return 0;
        default:
            return 0;
    }
}

void fn_1_7408(M714_PLAYER *player)
{
    if (player->unkBC > 6.0f) {
        if (lbl_1_data_30[player->no][0] != -1) {
            fn_1_6FC(lbl_1_data_30[player->no][0]);
            lbl_1_data_30[player->no][0] = -1;
            lbl_1_data_58[0][0] = -1;
        }
        if (lbl_1_data_50[player->no] == 0 && lbl_1_data_58[player->no][1] == -1) {
            lbl_1_data_58[player->no][1] = 5;
        }
    } else {
        if (lbl_1_data_30[player->no][1] != -1) {
            fn_1_6FC(lbl_1_data_30[player->no][1]);
            lbl_1_data_30[player->no][1] = -1;
            lbl_1_data_58[player->no][1] = -1;
        }
        if (lbl_1_data_50[player->no] == 1 && lbl_1_data_58[player->no][0] == -1) {
            lbl_1_data_58[player->no][0] = 5;
        }
    }
    if (lbl_1_data_58[player->no][1] > 0) {
        lbl_1_data_58[player->no][1]--;
    }
    if (lbl_1_data_58[player->no][1] == 0) {
        lbl_1_data_30[player->no][1] = fn_1_3D4(1, &player->unkA4, lbl_1_rodata_64[player->no]);
        lbl_1_data_50[player->no] = 1;
        lbl_1_data_58[player->no][1]--;
    }
    if (lbl_1_data_58[player->no][0] > 0) {
        lbl_1_data_58[player->no][0]--;
    }
    if (lbl_1_data_58[player->no][0] == 0) {
        lbl_1_data_30[player->no][0] = fn_1_3D4(1, &player->unkA4, lbl_1_rodata_5C[player->no]);
        lbl_1_data_50[player->no] = 0;
        lbl_1_data_58[player->no][0]--;
    }
    if (lbl_1_data_50[player->no] == 1) {
        fn_1_560(1, &player->unkA4, lbl_1_data_30[player->no][1]);
    }
    if (lbl_1_data_50[player->no] == 0) {
        fn_1_560(1, &player->unkA4, lbl_1_data_30[player->no][0]);
    }
}

void fn_1_7D20(M714_PLAYER *player, s32 mode)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF diff;
    HuVecF pos1;
    HuVecF pos2;
    u32 code;
    float angle;
    float stick;
    float mag;
    float scale;
    s32 i;

    fn_1_6878(player);
    fn_1_69CC(player);
    stick = fn_1_6C84(player, mode);
    lbl_1_bss_50[player->unk2]->unk20 = 7.5f * stick;
    if (fn_1_727C(player, mode)) {
        stick *= 2.0f;
        stick += 0.2f * fn_1_380(player->unk98 - player->unk9C);
    }
    if (fn_1_7184(player, mode)) {
        stick *= 1.5f;
        stick += 0.01f * fn_1_380(player->unk98 - player->unk9C);
    }
    player->unk98 = fn_1_380(player->unk98 + M_PI * (2.8f * stick) / 180.0);
    MgActorRotYSet(player->actor, 90.0 - 180.0f * player->unk98 / M_PI);
    if (mode != 3) {
        if (fn_1_727C(player, mode)) {
            player->unkA0 += -0.1f;
        }
        if (fn_1_7184(player, mode)) {
            player->unkA0 += 0.4f;
        }
        player->unkA0 += -0.1f;
        if (player->unkA0 > 3.6f) {
            player->unkA0 = 3.6f;
        }
        if (player->unkA0 < 0.0f) {
            player->unkA0 = 0.0f;
        }
    }
    mag = player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8;
    if (mag < 56.25f) {
        if (mode != 3 && fn_1_7184(player, mode)) {
            player->unkB0 += 2.5 * cos(player->unk98);
            player->unkB8 += 2.5 * sin(player->unk98);
        }
    } else if (mag < 256.0f) {
        if (mode != 3 && fn_1_7184(player, mode)) {
            player->unkB0 += 1.5 * cos(player->unk98);
            player->unkB8 += 1.5 * sin(player->unk98);
        }
    } else {
        player->unkB0 += player->unkA0 * cos(player->unk98);
        player->unkB8 += player->unkA0 * sin(player->unk98);
    }
    if (fn_1_727C(player, mode)) {
        mag = player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8;
        if (mag < 4.0f) {
            player->unkB0 = 0.0f;
            player->unkB8 = 0.0f;
        } else {
            mag = fn_1_sqrtf(mag);
            scale = (mag - 2.0f) / mag;
            player->unkB0 *= scale;
            player->unkB8 *= scale;
        }
    }
    mag = player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8;
    if (mag < 36.0f) {
        player->unk9C = player->unk98;
    } else {
        player->unk9C = fn_1_Atan2DXZ(player->unkB8, player->unkB0);
    }
    if (mag > 1444.0f) {
        mag = fn_1_sqrtf(mag);
        player->unkB0 *= 38.0f / mag;
        player->unkB8 *= 38.0f / mag;
    }
    if (MgActorColCodeSet(player->actor, &code) && (code & 0x100) != 0) {
        player->unkF4++;
        player->unkA0 += -0.35f;
        mag = player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8;
        if (mag > 36.0f && MgSeqModeGet() == 5) {
            if (lbl_1_bss_48DA[player->no] == 0) {
                fn_1_3D4(1, &player->unkA4, 0x573);
                lbl_1_bss_48DA[player->no] = 30;
            }
            if (player->unkEC == 0) {
                omVibrate(player->unk2, 6.0f + fn_1_sqrtf(mag) / 12.0f, 4, 4);
                player->unkEC = 18;
            }
        }
        if (mag < 2.25f) {
            player->unkB0 = 0.0f;
            player->unkB8 = 0.0f;
        } else {
            mag = fn_1_sqrtf(mag);
            scale = (mag - 1.5f) / mag;
            player->unkB0 *= scale;
            player->unkB8 *= scale;
        }
    }
    MgActorPosGet(player->actor, &pos);
    player->unkC0 = pos;
    pos.x += player->unkB0;
    pos.z += player->unkB8;
    player->unkA4 = pos;
    vel.x = player->unkB0;
    vel.y = 0.0f;
    vel.z = player->unkB8;
    for (i = 0; i < 4; i++) {
        if (i != player->no && lbl_1_bss_18[player->no][i] != 0) {
            pos1 = player->unkA4;
            pos2 = lbl_1_bss_38[i]->unkA4;
            angle = fn_1_AngleGet(&pos1, &pos2);
            vel.x -= (160.2f * cos(angle) - (pos2.x - pos1.x)) / 2.0;
            vel.z -= (160.2f * sin(angle) - (pos2.z - pos1.z)) / 2.0;
        }
    }
    MgActorVelSet(player->actor, &vel);
    VECSubtract(&player->unkC0, &pos, &diff);
    VECScale(&diff, &diff, 20.0f);
    player->unkC0 = diff;
    mag = player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8;
    if (mag < 0.64000005f) {
        player->unkB0 = 0.0f;
        player->unkB8 = 0.0f;
    } else {
        mag = fn_1_sqrtf(mag);
        scale = (mag - 0.8f) / mag;
        player->unkB0 *= scale;
        player->unkB8 *= scale;
    }
    player->unkBC = fn_1_sqrtf(player->unkB0 * player->unkB0 + player->unkB8 * player->unkB8);
    fn_1_7408(player);
    if (lbl_1_bss_48DA[player->no] > 0) {
        lbl_1_bss_48DA[player->no]--;
    }
}

void fn_1_982C(M714_PLAYER *player, s32 i)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HU3D_MODEL *model;
    float scale;

    if (lbl_1_bss_48 != -1 && (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60))) {
        Hu3DModelAttrSet(player->unk10[i], HU3D_ATTR_DISPOFF);
        return;
    }
    Hu3DModelObjMtxGet(player->unk4, lbl_1_data_114[0], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[player->unk10[i]];
    mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(player->unk10[i], &pos);
    Hu3DMotionTimeSet(player->unk10[i], 0.0f);
    scale = 0.5f + 0.3f * player->unkA0 / 3.6f;
    scale *= 1.0f + 0.5f * (0.5f - frandf());
    Hu3DModelScaleSet(player->unk10[i], scale, scale, scale);
    Hu3DModelAttrReset(player->unk10[i], HU3D_ATTR_DISPOFF);
}

void fn_1_9A24(M714_PLAYER *player, s32 i)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HU3D_MODEL *model;
    float scale;

    if (lbl_1_bss_48 != -1 && (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60))) {
        Hu3DModelAttrSet(player->unk24[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(player->unk42[i], HU3D_ATTR_DISPOFF);
        return;
    }
    Hu3DModelObjMtxGet(player->unk4, lbl_1_data_114[1], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[player->unk24[i]];
    mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(player->unk24[i], &pos);
    scale = 1.6f * (player->unkBC - 12.0f) / 38.0f;
    scale *= 1.0f + 0.5f * (0.5f - frandf());
    Hu3DModelScaleSet(player->unk24[i], scale, scale, scale);
    Hu3DMotionTimeSet(player->unk24[i], 0.0f);
    Hu3DModelAttrReset(player->unk24[i], HU3D_ATTR_DISPOFF);
    Hu3DModelObjMtxGet(player->unk4, lbl_1_data_114[2], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[player->unk42[i]];
    mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(player->unk42[i], &pos);
    scale = 1.6f * (player->unkBC - 12.0f) / 38.0f;
    scale *= 1.0f + 0.5f * (0.5f - frandf());
    Hu3DModelScaleSet(player->unk42[i], scale, scale, scale);
    Hu3DMotionTimeSet(player->unk42[i], 0.0f);
    Hu3DModelAttrReset(player->unk42[i], HU3D_ATTR_DISPOFF);
}

void fn_1_9D8C(M714_PLAYER *player)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(player->unk10[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 15; i++) {
        Hu3DModelAttrSet(player->unk24[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(player->unk42[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_9E20(OMOBJ *obj)
{
    M714_PLAYER *player = obj->data;
    Mtx mtx;
    MGACTOR_PARAM param = { 0 };
    HuVecF pos;
    HuVecF rot;
    s32 i;
    s32 idx;

    player->unkD4 = 0;
    player->unk4 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_7C[player->no], HU_MEMNUM_OVL, HEAP_MODEL));
    player->unkCC = 80.0f;
    param.height = 250.0f;
    param.radius = player->unkCC;
    param.param = player->no + 4;
    param.type = 5;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    player->actor = MgActorCreate(&param, player->unk4);
    MgActorColMaskSet(player->actor, 1);
    Hu3DModelLayerSet(player->unk4, 1);
    MgActorGravitySet(player->actor, 150.0f);
    player->unk7C = 0;
    player->unk70 = player->unk74 = player->unk78 = 0;
    player->unkE0 = 0;
    player->unkE4 = 0.0f;
    player->unkEA = player->unkE8 = 0;
    player->unkF4 = player->unkF8 = 0;
    player->unk90 = 0;
    player->unk92 = 15;
    player->unk94 = 0;
    player->unkA0 = 0.0f;
    player->unkB0 = 0.0f;
    player->unkB4 = 0.0f;
    player->unkB8 = 0.0f;
    MgActorColAttrSet(player->actor, 4);
    player->unk6 = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D0006), HU_MEMNUM_OVL, HEAP_MODEL));
    player->unk8[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D0007), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 1; i < 4; i++) {
        player->unk8[i] = Hu3DModelLink(player->unk8[0]);
    }
    player->unk10[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D0008), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(player->unk10[0], 3.0f);
    Hu3DModelLayerSet(player->unk10[0], 2);
    Hu3DModelCameraSet(player->unk10[0], 1);
    for (i = 1; i < 10; i++) {
        player->unk10[i] = Hu3DModelLink(player->unk10[0]);
        Hu3DMotionSpeedSet(player->unk10[i], 3.0f);
        Hu3DModelLayerSet(player->unk10[i], 2);
        Hu3DModelCameraSet(player->unk10[i], 1);
    }
    player->unk24[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D0009), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(player->unk24[0], 2.0f);
    Hu3DModelLayerSet(player->unk24[0], 1);
    Hu3DModelCameraSet(player->unk24[0], 1);
    player->unk42[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5D0009), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(player->unk42[0], 2.0f);
    Hu3DModelLayerSet(player->unk42[0], 1);
    Hu3DModelCameraSet(player->unk42[0], 1);
    for (i = 1; i < 15; i++) {
        player->unk24[i] = Hu3DModelLink(player->unk24[0]);
        Hu3DMotionSpeedSet(player->unk24[i], 2.0f);
        Hu3DModelLayerSet(player->unk24[i], 1);
        Hu3DModelCameraSet(player->unk24[i], 1);
        Hu3DModelAttrSet(player->unk24[i], HU3D_ATTR_DISPOFF);
        player->unk42[i] = Hu3DModelLink(player->unk42[0]);
        Hu3DMotionSpeedSet(player->unk42[i], 2.0f);
        Hu3DModelLayerSet(player->unk42[i], 1);
        Hu3DModelCameraSet(player->unk42[i], 1);
        Hu3DModelAttrSet(player->unk42[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelObjPosGet(lbl_1_bss_4530->obj->mdlId[2], lbl_1_data_8C4, &pos);
    lbl_1_bss_48D4 = 0.1f + pos.x;
    for (i = 0; i < lbl_1_bss_48D4; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_4530->obj->mdlId[2], lbl_1_data_55C[i], mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        lbl_1_bss_467C[i] = pos;
        lbl_1_bss_45B4[i] = M_PI * (90.0f + rot.y) / 180.0;
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_4530->obj->mdlId[2], lbl_1_data_1C8[i], mtx);
        Hu3DMtxTransGet(mtx, &lbl_1_bss_4584[i]);
        Hu3DMtxRotGet(mtx, &rot);
        lbl_1_bss_4574[i] = M_PI * (90.0f + rot.y) / 180.0;
    }
    player->unkA4 = lbl_1_bss_467C[lbl_1_bss_48D4 * 3 / 5 - lbl_1_bss_48D4 * player->no / 8];
    player->unkA4.y += 50.0f;
    player->unk98 = player->unk9C = lbl_1_bss_45B4[lbl_1_bss_48D4 * 3 / 5 - lbl_1_bss_48D4 * player->no / 8];
    MgActorPosSet(player->actor, &player->unkA4);
    MgActorRotYSet(player->actor, 90.0 - 180.0f * player->unk98 / M_PI);
    fn_1_6740(player);
    player->unk68 = frandf();
    player->unk60 = 0;
    player->unk6C = frandf();
    player->unk64 = 0;
    player->unkEC = player->unkF0 = 0;
    lbl_1_data_50[player->no] = -1;
    lbl_1_bss_48DA[player->no] = 0;
    fn_1_140(obj, fn_1_A770);
}

void fn_1_A770(OMOBJ *obj)
{
    M714_PLAYER *player = obj->data;
    float scale;
    HU3D_MODEL *model;
    HSF_DATA *hsf;
    HSF_OBJECT *root;
    HSF_OBJECT *child;
    u32 i;

    scale = lbl_1_rodata_8C[lbl_1_bss_50[player->unk2]->charNo][3];
    Hu3DModelScaleSet(player->unk6, scale, scale, scale);
    model = &Hu3DData[player->unk4];
    hsf = model->hsf;
    root = hsf->root;
    for (i = 0; i < root->mesh.childNum; i++) {
        child = root->mesh.child[i];
        if (strcmp(lbl_1_data_8D6, child->name) == 0) {
            child->mesh.base.pos.y += lbl_1_rodata_8C[lbl_1_bss_50[player->unk2]->charNo][0];
            child->mesh.base.pos.z += lbl_1_rodata_8C[lbl_1_bss_50[player->unk2]->charNo][1];
            child->mesh.base.rot.x += lbl_1_rodata_8C[lbl_1_bss_50[player->unk2]->charNo][2];
        }
        if (strcmp(lbl_1_data_8E2, child->name) == 0) {
            child->mesh.base.pos.y += lbl_1_rodata_16C[lbl_1_bss_50[player->unk2]->charNo][0];
            child->mesh.base.pos.z += lbl_1_rodata_16C[lbl_1_bss_50[player->unk2]->charNo][1];
        }
    }
    fn_1_140(obj, fn_1_B320);
}

void fn_1_A9A8(s16 mode, s16 no)
{
    Mtx mtx;
    Mtx mtx2;
    HuVecF trans;
    HuVecF rot;
    HuVecF rot2;
    HuVecF trans2;
    s32 charNo;
    float diff;
    HU3D_MODEL *model;
    HU3D_MODEL *model2;
    M714_PLAYER *player;
    s32 idx;
    s32 i;
    float scale;

    charNo = lbl_1_bss_50[lbl_1_bss_38[no]->unk2]->charNo;
    if (mode == 0) {
        Hu3DModelObjMtxGet(lbl_1_bss_38[no]->unk4, lbl_1_data_78, mtx);
        Hu3DMtxTransGet(mtx, &trans);
        Hu3DMtxRotGet(mtx, &rot);
        model = &Hu3DData[lbl_1_bss_50[lbl_1_bss_38[no]->unk2]->player->actor->mdlId];
        mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
        mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
        Hu3DModelPosSetV(lbl_1_bss_50[lbl_1_bss_38[no]->unk2]->player->actor->mdlId, &trans);
        Hu3DModelAttrReset(lbl_1_bss_50[lbl_1_bss_38[no]->unk2]->player->actor->mdlId, 1);
    }
    Hu3DModelObjMtxGet(lbl_1_bss_38[no]->unk4, lbl_1_data_90, mtx);
    Hu3DMtxTransGet(mtx, &trans);
    Hu3DMtxRotGet(mtx, &rot);
    model = &Hu3DData[lbl_1_bss_38[no]->unk6];
    mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
    if (0.0f == rot.z && rot.x < 0.0f) {
        rot.x = -rot.x;
    }
    mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
    Hu3DModelPosSetV(lbl_1_bss_38[no]->unk6, &trans);
    if (mode == 0) {
        Hu3DModelAttrReset(lbl_1_bss_38[no]->unk6, 1);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_38[no]->unk4, lbl_1_data_CC[i], mtx);
        Hu3DMtxTransGet(mtx, &trans);
        Hu3DMtxRotGet(mtx, &rot);
        model = &Hu3DData[lbl_1_bss_38[no]->unk8[i]];
        mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
        mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
        Hu3DModelPosSetV(lbl_1_bss_38[no]->unk8[i], &trans);
        if (mode == 0) {
            Hu3DModelAttrReset(lbl_1_bss_38[no]->unk8[i], 1);
        }
    }
    lbl_1_bss_38[no]->unk68 += 0.5f + 0.5f * lbl_1_bss_38[no]->unkA0 / 3.6f;
    if (lbl_1_bss_38[no]->unk68 >= 1.0f) {
        idx = lbl_1_bss_38[no]->unk60;
        player = lbl_1_bss_38[no];
        if (lbl_1_bss_48 != -1 && (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60))) {
            Hu3DModelAttrSet(player->unk10[idx], 1);
        }
        else {
            Hu3DModelObjMtxGet(player->unk4, lbl_1_data_114[0], mtx2);
            Hu3DMtxTransGet(mtx2, &trans2);
            Hu3DMtxRotGet(mtx2, &rot2);
            model2 = &Hu3DData[player->unk10[idx]];
            mtxRot(model2->mtx, 0.0f, 0.0f, 0.0f);
            mtxRotCat(model2->mtx, rot2.x, rot2.y, rot2.z);
            Hu3DModelPosSetV(player->unk10[idx], &trans2);
            Hu3DMotionTimeSet(player->unk10[idx], 0.0f);
            scale = 0.5f + 0.3f * player->unkA0 / 3.6f;
            scale *= 1.0f + 0.5f * (0.5f - frandf());
            Hu3DModelScaleSet(player->unk10[idx], scale, scale, scale);
            Hu3DModelAttrReset(player->unk10[idx], 1);
        }
        lbl_1_bss_38[no]->unk60 = (lbl_1_bss_38[no]->unk60 + 1) % 10u;
        lbl_1_bss_38[no]->unk68 = 0.0f;
    }
    diff = fn_1_380(lbl_1_bss_38[no]->unk9C - lbl_1_bss_38[no]->unk98);
    if (lbl_1_bss_38[no]->unkBC >= 12.0f) {
        lbl_1_bss_38[no]->unk6C += 1.0f;
        if (lbl_1_bss_38[no]->unk6C >= 1.0f) {
            fn_1_9A24(lbl_1_bss_38[no], lbl_1_bss_38[no]->unk64);
            lbl_1_bss_38[no]->unk64 = (lbl_1_bss_38[no]->unk64 + 1) % 15u;
            lbl_1_bss_38[no]->unk6C = 0.0f;
        }
    }
}

static inline void fn_1_B320Nearest(M714_PLAYER *player)
{
    float dist;
    float minDist;
    HuVecF pos;
    s32 i;

    minDist = 100000000.0f;
    pos = player->unkA4;
    for (i = 0; i < lbl_1_bss_48D4; i++) {
        dist = (lbl_1_bss_467C[i].x - pos.x) * (lbl_1_bss_467C[i].x - pos.x) + (lbl_1_bss_467C[i].z - pos.z) * (lbl_1_bss_467C[i].z - pos.z);
        if (dist < minDist) {
            minDist = dist;
            player->unkD8 = i;
        }
    }
}

void fn_1_B320(OMOBJ *obj)
{
    M714_PLAYER *player = obj->data;
    HuVecF actorPos;
    HuVecF vel;
    HuVecF vel2;
    float t;
    float ofs;
    s32 i;

    if (MgSeqModeGet() == 2 && MgSeqFrameNoGet() == 5) {
        lbl_1_data_30[player->no][1] = fn_1_3D4(1, &player->unkA4, lbl_1_rodata_64[player->no]);
        lbl_1_data_50[player->no] = 1;
    }
    if (MgSeqModeGet() < 5) {
        if (player->unk7C == 0) {
            fn_1_7D20(player, 2);
            if ((u32)player->unkD8 == lbl_1_bss_48D4 % lbl_1_bss_48D4) {
                player->unk7C = 1;
                MgActorPosGet(player->actor, &actorPos);
                player->unk80 = actorPos;
                player->unk8C = player->unk98;
                player->unk7E = 60;
            }
        }
        else {
            if (player->unk7E >= 0) {
                t = (float)player->unk7E * (float)player->unk7E / 3600.0f;
                ofs = 500.0f * t * (1.0f - t);
                player->unkA4.x = lbl_1_bss_4584[player->no].x + t * (player->unk80.x - lbl_1_bss_4584[player->no].x);
                player->unkA4.z = lbl_1_bss_4584[player->no].z + t * (player->unk80.z - lbl_1_bss_4584[player->no].z) - ofs;
                player->unkA4.y = 1.0f + lbl_1_bss_4584[player->no].y;
                player->unk98 = player->unk9C = lbl_1_bss_4574[player->no] + t * fn_1_380(player->unk8C - lbl_1_bss_4574[player->no]);
                MgActorRotYSet(player->actor, 90.0 - 180.0f * player->unk98 / M_PI);
                MgActorPosSetRaw(player->actor, &player->unkA4);
                player->unkBC = 38.0f * player->unk7E / 60.0f;
                if (player->unk7E < 16) {
                    lbl_1_bss_50[player->unk2]->unk20 /= 1.5f;
                }
                player->unk7E--;
            }
            else {
                lbl_1_bss_50[player->unk2]->unk20 = lbl_1_bss_50[player->unk2]->unk1C = 0.0f;
                player->unk7C = 2;
                MgActorGravitySet(player->actor, 150.0f);
                player->unk98 = player->unk9C = lbl_1_bss_4574[player->no];
                MgActorRotYSet(player->actor, 90.0 - 180.0f * player->unk98 / M_PI);
                vel.x = vel.y = vel.z = 0.0f;
                MgActorVelSet(player->actor, &vel);
                player->actor->push.x = player->actor->push.y = player->actor->push.x = 0.0f;
                player->unkA0 = 0.0f;
                player->unkB0 = 0.0f;
                player->unkB4 = 0.0f;
                player->unkB8 = 0.0f;
                player->unkBC = 0.0f;
            }
            fn_1_7408(player);
        }
    }
    if (MgSeqModeGet() == 5) {
        MgActorGravitySet(player->actor, 150.0f);
        vel2.x = vel2.y = vel2.z = 0.0f;
        MgActorVelSet(player->actor, &vel2);
        player->actor->push.x = player->actor->push.y = player->actor->push.x = 0.0f;
        player->unk98 = player->unk9C = lbl_1_bss_4574[player->no];
        MgActorRotYSet(player->actor, 90.0 - 180.0f * player->unk98 / M_PI);
        fn_1_B320Nearest(player);
        player->unkD8 = (lbl_1_bss_48D4 + player->unkD8 + 2) % (u32)lbl_1_bss_48D4;
        player->unkA0 = 0.0f;
        player->unkB0 = 0.0f;
        player->unkB4 = 0.0f;
        player->unkB8 = 0.0f;
        fn_1_7408(player);
        player->unkD4 = 0;
        fn_1_140(obj, fn_1_BC50);
        return;
    }
}

void fn_1_BC50(OMOBJ *obj)
{
    M714_PLAYER *player = obj->data;
    s32 seNo;
    s32 i;

    player->unkD4++;
    if (MgSeqModeGet() >= 7) {
        if (lbl_1_bss_48 == -1) {
            fn_1_7D20(player, 3);
        }
        else {
            if (MgSeqModeGet() == 7 && MgSeqFrameNoGet() == 60) {
                MgPlayerDespawnSet(player->actor);
                seNo = lbl_1_data_30[player->no][lbl_1_data_50[player->no]];
                HuAudFXStop(seNo);
                for (i = 0; i < 10; i++) {
                    Hu3DModelAttrSet(player->unk10[i], 1);
                }
                for (i = 0; i < 15; i++) {
                    Hu3DModelAttrSet(player->unk24[i], 1);
                    Hu3DModelAttrSet(player->unk42[i], 1);
                }
            }
            if (MgSeqModeGet() == 7 && MgSeqFrameNoGet() <= 60) {
                fn_1_7D20(player, 3);
            }
        }
    }
    else if (MgSeqModeGet() == 6) {
        fn_1_7D20(player, 3);
    }
    else if (MgSeqModeGet() == 5) {
        if ((u32)player->unkD8 == lbl_1_bss_48D4 / 3) {
            if (player->unk74 == 0) {
                player->unk74++;
            }
            else if (player->unk74 == 2) {
                player->unk74--;
            }
        }
        if ((u32)player->unkD8 == lbl_1_bss_48D4 * 2 / 3) {
            if (player->unk74 == 1) {
                player->unk74++;
            }
            else if (player->unk74 == 0) {
                player->unk74--;
            }
        }
        if ((u32)player->unkD8 >= (lbl_1_bss_48D4 + 1) % lbl_1_bss_48D4 && (u32)player->unkD8 <= (lbl_1_bss_48D4 + 3) % lbl_1_bss_48D4
            && player->unkA4.x < lbl_1_bss_4584[0].x) {
            if (player->unk74 == 2) {
                player->unk74++;
                if (player->unk74 == 3) {
                    player->unk70++;
                    player->unk74 = 0;
                    player->unk78 = 15;
                    if (player->no == 0 || player->no == 2) {
                        HuAudFXPlayVolPan(0x574, 127, 64);
                    }
                    else {
                        HuAudFXPlayVolPan(0x575, 127, 64);
                    }
                }
            }
            else if (player->unk74 == 1) {
                player->unk74--;
            }
        }
        fn_1_7D20(player, lbl_1_bss_50[player->unk2]->type);
        if (player->unkEC != 0) {
            player->unkEC--;
        }
        if (player->unkF0 != 0) {
            player->unkF0--;
        }
    }
}
