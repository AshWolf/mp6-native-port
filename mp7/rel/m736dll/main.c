#include "REL/m736dll.h"

typedef struct M736_PLAYER_s {
    MGPLAYER *player; // 0x00
    HuVecF unk4; // 0x04
    HuVecF pos; // 0x10
    s16 unk1C; // 0x1C
    s16 no; // 0x1E
    s16 slot; // 0x20
    s16 grpNo; // 0x22
    s16 charNo; // 0x24
    s16 padNo; // 0x26
    s32 motNo; // 0x28
    s16 unk2C; // 0x2C
    s16 unk2E; // 0x2E
    s32 time; // 0x30
    float speed; // 0x34
    float rotY; // 0x38
    u32 unk3C; // 0x3C
    HuVecF unk40; // 0x40
    float unk4C; // 0x4C
    u8 unk50[4];
    float unk54; // 0x54
    s16 type; // 0x58
    s16 comDif; // 0x5A
    s16 unk5C; // 0x5C
    s16 unk5E; // 0x5E
    s16 unk60; // 0x60
    s16 unk62; // 0x62
    s16 unk64; // 0x64
    s16 unk66; // 0x66
    s16 unk68; // 0x68
    u8 unk6A[2];
    HuVecF lastPos; // 0x6C
    float unk78; // 0x78
} M736_PLAYER; // size 0x7C

typedef struct M736_ROCKET_s {
    s16 no; // 0x00
    s16 mdlId; // 0x02
    HuVecF pos; // 0x04
    HuVecF unk10; // 0x10
    HuVecF unk1C[16]; // 0x1C
    HuVecF unkDC[16]; // 0xDC
    HuVecF unk19C; // 0x19C
    HuVecF unk1A8; // 0x1A8
    HuVecF unk1B4; // 0x1B4
    HuVecF unk1C0; // 0x1C0
    float unk1CC; // 0x1CC
    float unk1D0; // 0x1D0
    float rotY; // 0x1D4
    float unk1D8; // 0x1D8
    s16 playerNo[2]; // 0x1DC
    s32 unk1E0; // 0x1E0
    s32 time; // 0x1E4
    s32 unk1E8; // 0x1E8
    float unk1EC; // 0x1EC
    float unk1F0; // 0x1F0
    float unk1F4; // 0x1F4
    float unk1F8; // 0x1F8
} M736_ROCKET; // size 0x1FC

typedef struct M736_STAGE_s {
    OMOBJ *mdlObj; // 0x00
    s16 mdlId; // 0x04
    s16 motId[2]; // 0x06
    s16 time; // 0x0A
} M736_STAGE; // size 0xC

void fn_1_2CC(void);
void fn_1_6C8(OMOBJ *obj);
void fn_1_840(OMOBJ *obj);
void fn_1_964(OMOBJ *obj);
void fn_1_E58(OMOBJ *obj);
void fn_1_158C(OMOBJ *obj);
void fn_1_179C(OMOBJ *obj);
void fn_1_1804(OMOBJ *obj);
void fn_1_1920(OMOBJ *obj);
void fn_1_1CC0(OMOBJ *obj);
void fn_1_1ED0(OMOBJ *obj);
void fn_1_20F4(OMOBJ *obj);
void fn_1_215C(OMOBJ *obj);
void fn_1_27A8(OMOBJ *obj);
void fn_1_2838(OMOBJ *obj);
void fn_1_2604(OMOBJ *obj);
void fn_1_2CA0(OMOBJ *obj);
void fn_1_316C(OMOBJ *obj);
void fn_1_363C(OMOBJ *obj);
void fn_1_3780(OMOBJ *obj);
void fn_1_37D0(OMOBJ *obj);
void fn_1_3AB4(OMOBJ *obj);
void fn_1_3B58(OMOBJ *obj);
void fn_1_3D3C(OMOBJ *obj);
void fn_1_3E70(OMOBJ *obj);
void fn_1_40E0(OMOBJ *obj);
void fn_1_52F8(OMOBJ *obj);
void fn_1_7AEC(OMOBJ *obj);
void fn_1_9474(OMOBJ *obj);
void fn_1_9558(void);

typedef struct M736_ZONE_s {
    s16 type;
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} M736_ZONE;

typedef struct M736_BRANCH_s {
    s16 unk0;
    s16 unk2;
    s16 sel[4];
    s16 next[2];
} M736_BRANCH;

typedef struct M736_ROUTE_s {
    s16 unk0;
    s16 unk2;
    s16 list[4];
} M736_ROUTE;


M736_STAGE *lbl_1_bss_50;
s16 lbl_1_bss_4C;
M736_ROCKET *lbl_1_bss_44[2];
M736_PLAYER *lbl_1_bss_34[4];
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s16 lbl_1_bss_28;
s32 lbl_1_bss_24;
s16 lbl_1_bss_20;
s32 lbl_1_bss_1C;
float lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
MGTIMER *lbl_1_bss_C;
MGTIMER *lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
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
    HU3D_LIGHTID lightId;

    lbl_1_bss_4 = MgActorObjectSetup();
    lightId = Hu3DGLightCreate(-1000.0f, 8000.0f, -1000.0f, 1.0f, -8.0f, 1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -1000.0f, 8000.0f, -1000.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.6f, 3);
    }
    HuPrcChildCreate(fn_1_2CC, 100, 0x3000, 0, lbl_1_bss_4);
}

static const s8 lbl_1_rodata_54[16] = { 0, 0, 0, 0, -1, 15, 20, 16, -105, -1, 0, -10, 12, -4, -28, 5 };
static const s32 lbl_1_rodata_64[4] = { 60, 42, 34, 16 };
static const s32 lbl_1_rodata_74[4] = { 80, 60, 40, 10 };
static const s32 lbl_1_rodata_84[6] = { DATA_MAKE_NUM(0x72, 0x00), DATA_MAKE_NUM(0x72, 0x02), DATA_MAKE_NUM(0x72, 0x09), DATA_MAKE_NUM(0x72, 0x0B), DATA_MAKE_NUM(0x72, 0x0A), DATA_MAKE_NUM(0x72, 0x03) };
static const s32 lbl_1_rodata_9C[5] = { DATA_MAKE_NUM(0x72, 0x05), DATA_MAKE_NUM(0x72, 0x04), DATA_MAKE_NUM(0x72, 0x08), DATA_MAKE_NUM(0x72, 0x07), DATA_MAKE_NUM(0x72, 0x06) };

void fn_1_2F4(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_370(s16 mode, s16 frameNo);
void fn_1_3E4(s16 mode, s16 frameNo);
void fn_1_3E8(s16 mode, s16 frameNo);
void fn_1_43C(s16 mode, s16 frameNo);
void fn_1_440(s16 mode, s16 frameNo);
void fn_1_444(s16 mode, s16 frameNo);
void fn_1_448(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 0, 1, fn_1_2F4, fn_1_36C, fn_1_370, fn_1_3E4, fn_1_3E8, fn_1_43C, fn_1_440, fn_1_444, fn_1_448 };
s32 lbl_1_data_28[2] = { -1, 0 };
s32 lbl_1_data_30 = 0x4650;
s16 lbl_1_data_34[][19] = {
    { -245, 3604, 150, 3252, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -265, 3170, 265, 3170, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -598, 3374, -136, 3095, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -615, 3383, -240, 2995, 0, 0, 0, 40, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -473, 3282, -169, 2836, 1, 0, 0, 40, 80, 12, 0, 0, 2435, 2840, 0, 0, 0, 0, 0 },
    { -146, 2774, 276, 2439, 1, 0, 0, 0, 0, 12, 0, 0, 2435, 2480, 0, 0, 0, 0, 0 },
    { -68, 2679, 425, 2461, 1, 0, 0, 0, 0, 12, 0, 0, 2435, 2480, 8, 0, 0, 0, 3000 },
    { 90, 2451, 625, 2522, 0, 0, 0, 0, 0, 8, 0, 0, 0, 2680, 0, 0, 0, 0, 0 },
    { -25, 2374, 481, 2559, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2680, 12, 0, 0, 2055, 2460 },
    { -252, 2122, 190, 2432, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2680, 12, 0, 0, 2055, 2460 },
    { -555, 2042, -37, 2195, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2680, 12, 0, 0, 2055, 2460 },
    { -625, 2149, -89, 2088, 0, 0, 0, 0, 0, 8, 0, 0, 0, 2680, 0, 0, 0, 0, 0 },
    { -351, 2180, 117, 1912, 1, 0, 0, 0, 0, 13, 170, 0, 1685, 2110, 0, 0, 0, 0, 0 },
    { -200, 2064, 218, 1723, 1, 0, 0, 0, 0, 13, 170, 0, 1685, 2110, 0, 0, 0, 0, 0 },
    { 19, 1823, 542, 1688, 1, 0, 0, 0, 0, 13, 170, 0, 1685, 2110, 0, 0, 0, 0, 0 },
    { 91, 1681, 618, 1799, 0, 0, 0, 0, 0, 9, 170, 0, 0, 2110, 0, 0, 0, 0, 0 },
    { -73, 1566, 407, 1810, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2110, 8, 0, 0, 0, 1700 },
    { -151, 1293, 122, 1758, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2110, 8, 0, 0, 0, 1700 },
    { -195, 1021, -66, 1545, 1, 0, 0, 0, 0, 8, 0, 0, 0, 2110, 8, 0, 0, 0, 1700 },
    { -65, 677, -140, 1211, 0, 0, 0, 0, 0, 8, 0, 0, 0, 2110, 0, 0, 0, 0, 0 },
    { -65, 692, -293, 1182, 1, 0, 0, 0, 0, 10, 0, -270, 0, 1189, 0, 0, 0, 0, 0 },
    { -60, 805, -441, 1186, 1, 0, 0, 0, 0, 10, 0, -270, 0, 1189, 0, 0, 0, 0, 0 },
    { -60, 965, -550, 1190, 1, 0, 0, 0, 0, 10, 0, -270, 0, 1189, 0, 0, 0, 0, 0 },
    { -56, 1181, -596, 1155, 0, 0, 0, 0, 0, 8, 0, 0, 0, 1189, 0, 0, 0, 0, 0 },
    { 40, 1180, -499, 1180, 1, 0, 2, 0, 2, 8, 0, 0, 0, 1189, 12, 0, 0, 1100, 1189 },
    { 625, 1180, 85, 1180, 0, 0, 0, 0, 0, 8, 0, 0, 0, 1189, 12, 0, 0, 1100, 1189 },
    { 320, 647, 212, 1176, 1, 0, 0, 0, 0, 1, 50, 0, 0, 0, 3, 190, 310, 0, 0 },
    { 226, 354, 267, 894, 1, 0, 0, 0, 0, 1, 180, 0, 0, 0, 3, 190, 310, 0, 0 },
    { 374, -533, 189, -25, 1, 0, 0, 0, 0, 1, 180, 0, 0, 0, 3, 190, 310, 0, 0 },
    { 501, -665, 170, -239, 1, 0, 0, 0, 0, 1, 180, 0, 0, 0, 1, 190, 0, 0, 0 },
    { 528, -628, 141, -251, 0, 0, 0, 0, 0, 1, 180, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 481, -462, 0, -216, 1, 0, 0, 0, 0, 8, 0, 0, 0, -185, 0, 0, 0, 0, 0 },
    { 334, -313, -192, -193, 1, 0, 0, 0, 0, 10, 0, 190, 0, -185, 0, 0, 0, 0, 0 },
    { 165, -315, -325, -92, 1, 0, 0, 0, 0, 2, 0, 190, 0, 0, 0, 0, 0, 0, 0 },
    { -73, -337, -361, 118, 0, 0, 0, 0, 0, 2, 0, 190, 0, 0, 0, 0, 0, 0, 0 },
    { -94, -684, -140, -156, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, -40, 0, 0 },
    { -190, -1189, -66, -674, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, -40, 0, 0 },
    { -340, -1338, -65, -885, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, -40, 0, 0 },
    { -507, -1373, -40, -1103, 0, 0, 0, 0, 0, 8, 0, 0, 0, -1060, 0, 0, 0, 0, 0 },
    { -447, -1304, 51, -1098, 1, 0, 0, 0, 0, 8, 0, 0, 0, -1060, 0, 0, 0, 0, 0 },
    { -308, -1161, 229, -1120, 1, 0, 0, 0, 0, 9, 60, 0, 0, -1060, 0, 0, 0, 0, 0 },
    { -31, -1173, 488, -1029, 1, 0, 0, 0, 0, 1, 60, 0, 0, -810, 0, 0, 0, 0, 0 },
    { 275, -1238, 578, -791, 0, 0, 0, 0, 0, -9, 60, 0, 0, -810, 0, 0, 0, 0, 0 },
    { 220, -1483, 375, -965, 1, 0, 0, 0, 0, 12, 0, 0, -2600, -810, 1, 185, 0, 0, 0 },
    { 318, -2492, 201, -1965, 1, 0, 0, 0, 0, 12, 0, 0, -2600, -810, 1, 185, 0, 0, 0 },
    { 511, -2564, 184, -2135, 1, 0, 0, 0, 0, 12, 0, 0, -2600, -1060, 0, 0, 0, 0, 0 },
    { 609, -2558, 140, -2291, 0, 0, 0, 0, 0, 12, 0, 0, -2600, -1060, 0, 0, 0, 0, 0 },
    { 428, -2419, -66, -2204, 1, 0, 0, 0, 0, 12, 0, 0, -2600, -2185, 0, 0, 0, 0, 0 },
    { 139, -2306, -337, -2054, 1, 0, 0, 0, 0, 12, 0, 0, -2600, -2185, 0, 0, 0, 0, 0 },
    { -170, -2263, -439, -1807, 0, 0, 0, 0, 0, 12, 0, 0, -2600, -1800, 0, 0, 0, 0, 0 },
    { -170, -2430, -316, -1910, 1, 0, 0, 0, 0, 8, 0, 0, 0, -1800, 2, 0, -150, 0, 0 },
    { -209, -2460, -305, -1929, 1, 0, 0, 0, 0, 8, 0, 0, 0, -1800, 2, 0, -150, 0, 0 },
    { -180, -3399, -264, -2865, 1, 0, 0, 0, 0, 8, 0, 0, 0, -1800, 2, 0, -150, 0, 0 },
    { 270, -3550, -270, -3550, 0, 0, 0, 0, 0, 8, 0, 0, 0, -2500, 0, 0, 0, 0, 0 },
    { -576, 3188, -190, 2809, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -195, 2832, 185, 2449, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -168, 2833, 184, 2425, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -131, 2817, 157, 2361, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -154, 2829, 240, 2460, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -68, 2679, 425, 2461, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 90, 2451, 625, 2522, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -25, 2374, 481, 2559, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -252, 2122, 190, 2432, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -175, 2037, 110, 2495, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -119, 1954, 50, 2467, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -191, 2115, 163, 2521, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -284, 2079, 153, 2395, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -625, 2149, -89, 2088, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -25, 2374, 481, 2559, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -252, 2122, 190, 2432, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -625, 1741, -286, 2161, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -602, 1115, -591, 1655, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -603, 1649, -376, 2139, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -623, 1915, -169, 2208, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -625, 2149, -89, 2088, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -351, 2180, 117, 1912, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -200, 2064, 218, 1723, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -103, 2130, 156, 1656, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -54, 2099, 120, 1588, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -129, 2181, 102, 1693, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -26, 1867, 484, 1692, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 93, 1681, 620, 1801, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -77, 1572, 407, 1810, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -151, 1293, 122, 1758, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -195, 1021, -66, 1545, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -176, 355, -180, 895, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -164, 666, -191, 1205, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -65, 677, -140, 1211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 560, 655, 236, 1087, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 622, 332, 217, 689, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 320, 647, 212, 1176, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 225, 323, 220, 863, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 377, -533, 190, -26, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 501, -665, 170, -239, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 528, -628, 141, -251, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 560, 655, 236, 1087, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 182, 364, 586, 722, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 63, 367, 596, 451, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -677, 424, -143, 343, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 126, 344, 623, 557, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 235, 294, 243, 834, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 375, -534, 189, -27, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 501, -665, 170, -239, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 528, -628, 141, -251, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 666, -871, 410, -395, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 630, -911, 426, -411, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 671, -786, 363, -342, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 481, -462, 0, -216, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 314, -291, -216, -192, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 133, -306, -348, -63, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -126, -275, -419, 177, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 342, -323, -176, -173, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 314, -204, -214, -313, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 266, -93, -166, -416, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 314, -271, -220, -202, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 233, -322, -271, -132, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 166, -316, -325, -92, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -73, -337, -361, 118, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -643, -1769, -419, -1277, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -627, -1789, -430, -1286, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -658, -1612, -323, -1188, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -447, -1304, 51, -1097, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -308, -1162, 228, -1114, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -35, -1173, 485, -1033, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 275, -1238, 578, -791, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -447, -1305, 51, -1097, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -212, -1048, 309, -1185, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -128, -995, 314, -1303, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -213, -1149, 326, -1145, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -76, -1152, 455, -1062, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 73, -1181, 563, -954, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 275, -1238, 578, -791, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 107, -1395, 467, -992, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { -432, -1964, -74, -1559, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 117, -1387, 473, -981, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 192, -1458, 395, -957, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 192, -1612, 311, -1086, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 378, -2533, 192, -2026, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 568, -2559, 124, -2251, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 166, -1338, 538, -947, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 192, -1612, 311, -1086, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 310, -2697, 304, -2157, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 310, -2548, 303, -2008, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 532, -2557, 175, -2152, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 570, -2559, 125, -2253, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
s16 lbl_1_data_15BA = 145;
M736_BRANCH lbl_1_data_15BC[] = {
    { 0, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 1, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 2, 1, { -1, -1, 0, 0 }, { 15, -1 } },
    { 3, 2, { -1, -1, 0, 0 }, { 19, 17 } },
    { 4, 1, { -1, -1, 0, 0 }, { 21, -1 } },
    { 5, 1, { -1, -1, 0, 0 }, { 23, -1 } },
    { 6, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 7, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 8, 2, { -1, -1, 0, 0 }, { 27, 25 } },
    { 9, 2, { -1, -1, 0, 0 }, { 31, 29 } },
    { 10, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 11, 2, { -1, -1, 0, 0 }, { 35, 33 } },
    { 12, 2, { -1, -1, 0, 0 }, { 39, 37 } },
    { 13, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 14, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 16, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 18, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 20, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 22, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 24, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 26, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 28, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 30, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 32, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 34, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 36, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 38, 0, { -1, -1, 0, 0 }, { -1, -1 } },
    { 40, 0, { -1, -1, 0, 0 }, { -1, -1 } },
};
s16 lbl_1_data_177C = 28;
M736_ROUTE lbl_1_data_177E[] = {
    { 1, 1, { 0, -1, -1, -1 } },
    { 2, 3, { 2, -1, -1, -1 } },
    { 3, 7, { 4, 5, 6, -1 } },
    { 4, 11, { 8, 9, 10, -1 } },
    { 5, 15, { 12, 13, 14, -1 } },
    { 6, 19, { 16, 17, 18, -1 } },
    { 7, 23, { 20, 21, 22, -1 } },
    { 8, 25, { 24, -1, -1, -1 } },
    { 9, 30, { 26, 27, 28, 29 } },
    { 10, 34, { 31, 32, 33, -1 } },
    { 11, 38, { 35, 36, 37, -1 } },
    { 12, 42, { 39, 40, 41, -1 } },
    { 13, 46, { 43, 44, 45, -1 } },
    { 14, 49, { 47, 48, -1, -1 } },
    { -1, 53, { 50, 51, 52, -1 } },
    { 15, 57, { 54, 55, 56, -1 } },
    { 3, 60, { 58, 59, -1, -1 } },
    { 16, 64, { 61, 62, 63, -1 } },
    { 4, 67, { 65, 66, -1, -1 } },
    { 17, 71, { 68, 69, 70, -1 } },
    { 4, 74, { 72, 73, -1, -1 } },
    { 18, 78, { 75, 76, 77, -1 } },
    { 5, 81, { 79, 80, -1, -1 } },
    { 19, 85, { 82, 83, 84, -1 } },
    { 6, 87, { 86, -1, -1, -1 } },
    { 20, 89, { 88, -1, -1, -1 } },
    { 9, 94, { 90, 91, 92, 93 } },
    { 21, 98, { 95, 96, 97, -1 } },
    { 9, 103, { 99, 100, 101, 102 } },
    { 22, 105, { 104, -1, -1, -1 } },
    { 10, 110, { 106, 107, 108, 109 } },
    { 23, 113, { 111, 112, -1, -1 } },
    { 10, 117, { 114, 115, 116, -1 } },
    { 24, 119, { 118, -1, -1, -1 } },
    { 12, 124, { 120, 121, 122, 123 } },
    { 25, 127, { 125, 126, -1, -1 } },
    { 12, 131, { 128, 129, 130, -1 } },
    { 26, 133, { 132, -1, -1, -1 } },
    { 13, 138, { 134, 135, 136, 137 } },
    { 27, 141, { 139, 140, -1, -1 } },
    { 13, 144, { 142, 143, -1, -1 } },
};
M736_ZONE lbl_1_data_196A[7] = {
    { 0, 60, 2600, 0, 2800, 2, 6, 2, 2 },
    { 3, -70, 2200, 100, 2400, 3, 10, 3, 2 },
    { 0, 60, 1800, 0, 2000, 4, 14, 4, 2 },
    { 3, -70, 1400, 100, 1700, 5, 18, 5, 2 },
    { 2, 200, 0, -100, -500, 9, 33, 9, 2 },
    { 0, 200, -1000, -100, -1200, 11, 41, 11, 2 },
    { 2, 200, -2000, -100, -2500, 13, 48, 13, 1 },
};
HuVecF lbl_1_data_19E8 = { 0.0f, 1200.0f, 750.0f };
HuVecF lbl_1_data_19F4 = { 0.0f, 2800.0f, 1750.0f };
HuVecF lbl_1_data_1A00[2] = {
    { 0.0f, 600.0f, 1800.0f },
    { 0.0f, 400.0f, 900.0f }
};
HuVecF lbl_1_data_1A18 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1A24[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 3175.0f }
};
HuVecF lbl_1_data_1A3C[4] = {
    { -620.0f, 10.0f, 4029.0f },
    { -250.0f, 10.0f, 3650.0f },
    { -620.0f, 10.0f, 4029.0f },
    { -250.0f, 10.0f, 3650.0f }
};
HuVecF lbl_1_data_1A6C[4] = {
    { -270.0f, 10.0f, 3175.0f },
    { 270.0f, 10.0f, 3175.0f },
    { -270.0f, 10.0f, 3175.0f },
    { 270.0f, 10.0f, 3175.0f }
};
HuVecF lbl_1_data_1A9C[4] = {
    { 0.0f, 1.0f, 1420.0f },
    { 0.0f, 1.0f, 1310.0f },
    { -135.0f, 1.0f, 1470.0f },
    { 135.0f, 1.0f, 1470.0f }
};
s16 lbl_1_data_1ACC[4] = { 1, 0, 3, 2 };
unsigned int lbl_1_data_1AD4[6] = { MP7_DATANUM(0x00AA0089), MP7_DATANUM(0x00AA008B), MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00006), MP7_DATANUM(0x00B00007), 0x00000000 };

void fn_1_2CC(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        fn_1_9558();
        HuPrcVSleep();
    }
}

void fn_1_2F4(s16 mode, s16 frameNo)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_6C8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M736_MAIN), HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(M736_MAIN));
    MgSeqModeNext();
}

void fn_1_36C(s16 mode, s16 frameNo)
{
}

void fn_1_370(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28[0] = HuAudSStreamPlay(0x35);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_3E4(s16 mode, s16 frameNo)
{
}

void fn_1_3E8(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 1000);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_43C(s16 mode, s16 frameNo)
{
}

void fn_1_440(s16 mode, s16 frameNo)
{
}

void fn_1_444(s16 mode, s16 frameNo)
{
}

void fn_1_448(s16 mode, s16 frameNo)
{
}

void fn_1_44C(s16 cameraBit, HuVecF *pos, s16 seId)
{
    HuVecF pos2D;
    s16 pan;
    u8 vol;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > 316.0f) {
            pan = 64;
        } else if (pos2D.x < 16.0f) {
            pan = 48;
        } else {
            pan = 48.0f + 16.0f * (pos2D.x - 16.0f) / 300.0f;
        }
    } else {
        if (pos2D.x > 624.0f) {
            pan = 80;
        } else if (pos2D.x < 324.0f) {
            pan = 64;
        } else {
            pan = 64.0f + 16.0f * (pos2D.x - 324.0f) / 300.0f;
        }
    }
    if (pos2D.x > 400.0f) {
        vol = 127;
    } else if (pos2D.x < 40.0f) {
        vol = 104;
    } else {
        vol = 104.0f + 23.0f * (pos2D.y - 40.0f) / 360.0f;
    }
    HuAudFXPlayVolPan(seId, vol, pan);
}

void fn_1_66C(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_694(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_6C8(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;
    s32 i;

    fn_1_A0(60, sizeof(M736_CAMERA), fn_1_158C);
    lbl_1_bss_50 = fn_1_A0(10, sizeof(M736_STAGE), fn_1_2604);
    lbl_1_bss_30 = 0;
    lbl_1_bss_2C = 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_34[i] = fn_1_A0(20, sizeof(M736_PLAYER), fn_1_2CA0);
        lbl_1_bss_34[i]->no = i;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_44[i] = fn_1_A0(30, sizeof(M736_ROCKET), fn_1_52F8);
        lbl_1_bss_44[i]->no = i;
    }
    lbl_1_data_30 = GWMgRecordGet(5);
    Hu3DReflectNoSet(2);
    lbl_1_bss_28 = -1;
    fn_1_140(obj, fn_1_840);
}

void fn_1_840(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;

    if (MgSeqModeGet() == 2 && MgSeqFrameNoGet() == 1) {
        lbl_1_bss_8 = MgTimerCreate(1);
        MgTimerParamSet(lbl_1_bss_8, 0, 0x4650, lbl_1_data_30);
        MgTimerPosSet(lbl_1_bss_8, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_8);
    }
    if (MgSeqModeGet() == 2 && MgSeqFrameNoGet() == 5) {
        HuAudFXPlayVolPan(0x60C, 127, 64);
    }
    if (MgSeqModeGet() >= 2 && lbl_1_bss_34[0]->unk62 >= 2) {
        work->time = 0;
        fn_1_140(obj, fn_1_964);
        return;
    }
}

void fn_1_964(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;
    s32 i;
    s32 num;
    HuVecF pos0;
    HuVecF pos1;

    work->time++;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_44[1]->mdlId, &pos1);
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_24 == 0) {
            MgSeqModeChangeOff();
            lbl_1_bss_24 = 1;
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
            if (pos0.z <= -3150.0f || pos1.z <= -3150.0f) {
                if (pos0.z < pos1.z) {
                    lbl_1_bss_28 = 0;
                } else if (pos0.z > pos1.z) {
                    lbl_1_bss_28 = 1;
                } else if (frandf() >= 0.5f) {
                    lbl_1_bss_28 = 0;
                } else {
                    lbl_1_bss_28 = 1;
                }
                if (MgTimerValueGet(lbl_1_bss_8) < lbl_1_data_30) {
                    if ((GwPlayerConf[lbl_1_bss_44[lbl_1_bss_28]->playerNo[0]].type == 0 || GwPlayerConf[lbl_1_bss_44[lbl_1_bss_28]->playerNo[1]].type == 0) && !_CheckFlag(FLAG_MG_PRACTICE)) {
                        lbl_1_bss_10 = 1;
                        lbl_1_data_30 = MgTimerValueGet(lbl_1_bss_8);
                        MgSeqRecordSet(lbl_1_data_30);
                    }
                }
                MgTimerModeOffSet(lbl_1_bss_8);
                MgSeqModeNext();
            }
        }
    }
    if (MgSeqModeGet() == 6 && MgSeqFrameNoGet() == 0) {
        s32 win[4] = { -1, -1, -1, -1 };
        num = 0;
        if (lbl_1_bss_C != NULL && !lbl_1_bss_C->stopF) {
            lbl_1_bss_C->stopF = TRUE;
            lbl_1_bss_C->mode = 1;
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_28 == lbl_1_bss_34[i]->grpNo) {
                lbl_1_bss_34[i]->unk1C = 1;
                win[num] = lbl_1_bss_34[i]->player->charNo;
                num++;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(i) & 3].mgCoinBonus = 10;
                }
            }
        }
        MgSeqWinSet(win[0], win[1], win[2], win[3]);
        MgTimerModeOffSet(lbl_1_bss_8);
    }
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_E58);
        return;
    }
}

void fn_1_E58(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;

    work->time++;
    if (work->time > 60 && lbl_1_bss_10) {
        MgTimerRecordSet(lbl_1_bss_8, -1);
    }
    work->time == (s16)60;
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_28 == -1) {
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
}

void fn_1_F68(M736_CAMERA *cam, HuVecF target1, HuVecF target2, HuVecF ofs, float zoom)
{
    HuVecF target;
    HuVecF pos;
    HuVecF up;

    if (MgSeqModeGet() < 5) {
        cam->z[0] = target1.z;
    } else {
        if (target1.z > 20.0f + cam->z[0]) {
            cam->z[0] += 4.0f;
        }
        if (target1.z < cam->z[0] - 20.0f) {
            cam->z[0] -= 4.0f;
        }
    }
    cam->target[0].x = target1.x;
    cam->target[0].y = target1.y;
    cam->target[0].z = cam->z[0];
    cam->pos[0].x = cam->target[0].x + ofs.x;
    cam->pos[0].y = cam->target[0].y + ofs.y;
    cam->pos[0].z = cam->target[0].z + ofs.z;
    Hu3DCameraPosSetV(1, &cam->pos[0], &lbl_1_data_1A18, &cam->target[0]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[0];
    pos.x = target.x - 1000.0f * zoom / 4000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f;
    pos.z = target.z - 1000.0f * zoom / 4000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    if (MgSeqModeGet() < 5) {
        cam->z[1] = target2.z;
    } else {
        if (target2.z > 20.0f + cam->z[1]) {
            cam->z[1] += 4.0f;
        }
        if (target2.z < cam->z[1] - 20.0f) {
            cam->z[1] -= 4.0f;
        }
    }
    cam->target[1].x = target2.x;
    cam->target[1].y = target2.y;
    cam->target[1].z = cam->z[1];
    cam->pos[1].x = cam->target[1].x + ofs.x;
    cam->pos[1].y = ofs.y;
    cam->pos[1].z = cam->target[1].z + ofs.z;
    Hu3DCameraPosSetV(2, &cam->pos[1], &lbl_1_data_1A18, &cam->target[1]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[1];
    pos.x = target.x - 1000.0f * zoom / 4000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f;
    pos.z = target.z - 1000.0f * zoom / 4000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 2);
}

#pragma push
#pragma auto_inline on
void fn_1_1350(M736_CAMERA *cam, HuVecF target1, HuVecF target2, HuVecF ofs, float zoom)
{
    HuVecF target;
    HuVecF pos;
    HuVecF up;
    HuVecF mdlPos;

    cam->target[0].x = target1.x;
    cam->target[0].y = target1.y;
    cam->target[0].z = target1.z;
    cam->pos[0].x = cam->target[0].x + ofs.x;
    cam->pos[0].y = cam->target[0].y + ofs.y;
    cam->pos[0].z = cam->target[0].z + ofs.z;
    Hu3DCameraPosSetV(1, &cam->pos[0], &lbl_1_data_1A18, &cam->target[0]);
    Hu3DModelPosGet(lbl_1_bss_50->mdlObj->mdlId[2], &mdlPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[0];
    pos.x = target.x - 400.0f * zoom / 4000.0f - 400.0f * (2.0f * mdlPos.y) / 8000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f + 2.0f * mdlPos.y;
    pos.z = target.z - 400.0f * zoom / 4000.0f - 400.0f * (2.0f * mdlPos.y) / 8000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
}

#pragma pop

void fn_1_158C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 400.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(3, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    lbl_1_data_1A24[0].x = (lbl_1_data_1A3C[0].x + lbl_1_data_1A3C[1].x) / 2.0f;
    lbl_1_data_1A24[0].z = (lbl_1_data_1A3C[0].z + lbl_1_data_1A3C[1].z) / 2.0f;
    cam->z[0] = lbl_1_data_1A24[0].z;
    cam->z[1] = lbl_1_data_1A24[0].z;
    fn_1_F68(cam, lbl_1_data_1A24[0], lbl_1_data_1A24[0], lbl_1_data_19E8, lbl_1_data_19E8.y);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    cam->time = 0;
    fn_1_140(obj, fn_1_179C);
}

void fn_1_179C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    cam->time++;
    if (cam->time > 30) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1804);
        return;
    }
}

void fn_1_1804(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos;

    if (cam->time <= 10) {
        MgSeqModeChangeOff();
    }
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.y = 0.0f;
    fn_1_F68(cam, pos, pos, lbl_1_data_19E8, lbl_1_data_19E8.y);
    if (lbl_1_bss_34[0]->unk62 >= 2) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1920);
        return;
    }
}

void fn_1_1920(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    float scissorW;
    float t;
    float vpW;
    float vpX1;
    float vpX2;
    HuVecF pos;

    t = cam->time / 60.0f;
    scissorW = 640.0f + -320.0f * t;
    vpW = 640.0f * t;
    vpX1 = (640.0f + -304.0f * t) / 2.0f - 320.0f;
    vpX2 = 640.0f - 3.0f * vpW / 4.0f - 8.0f * t;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    fn_1_F68(cam, pos, pos, lbl_1_data_19E8, lbl_1_data_19E8.y);
    Hu3DCameraViewportSet(1, vpX1, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (scissorW > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)scissorW - 1, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (cam->time >= 1) {
        Hu3DCameraViewportSet(2, vpX2, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
        if (scissorW > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)scissorW + 1, 0, 639 - (u32)scissorW, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    cam->time++;
    if (cam->time > 60) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1CC0);
        return;
    }
}

void fn_1_1CC0(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    float t;
    HuVecF pos;
    HuVecF ofs;

    t = cam->time / 80.0f;
    cam->time++;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.z += -300.0f * t;
    pos.x = 0.0f;
    pos.y = 0.0f;
    ofs.x = lbl_1_data_19E8.x + t * (lbl_1_data_19F4.x - lbl_1_data_19E8.x);
    ofs.y = lbl_1_data_19E8.y + t * (lbl_1_data_19F4.y - lbl_1_data_19E8.y);
    ofs.z = lbl_1_data_19E8.z + t * (lbl_1_data_19F4.z - lbl_1_data_19E8.z);
    fn_1_F68(cam, pos, pos, ofs, ofs.y);
    if (cam->time > 80) {
        MgSeqModeNext();
        cam->time = 0;
        fn_1_140(obj, fn_1_1ED0);
        return;
    }
}

void fn_1_1ED0(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos0;
    HuVecF pos1;

    if (MgSeqModeGet() == 6) {
        if (lbl_1_bss_28 == -1) {
            fn_1_140(obj, NULL);
            return;
        }
        if (lbl_1_bss_28 == 0) {
            lbl_1_bss_4C = 1;
        } else {
            lbl_1_bss_4C = 2;
        }
        cam->time = 0;
        fn_1_140(obj, fn_1_20F4);
        return;
    }
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos0);
    pos0.z += -300.0f;
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    if (pos0.z > 2875.0f) {
        pos0.z = 2875.0f;
    }
    Hu3DModelPosGet(lbl_1_bss_44[1]->mdlId, &pos1);
    pos1.z += -300.0f;
    pos1.x = 0.0f;
    pos1.y = 0.0f;
    if (pos1.z > 2875.0f) {
        pos1.z = 2875.0f;
    }
    fn_1_F68(cam, pos0, pos1, lbl_1_data_19F4, lbl_1_data_19F4.y);
}

void fn_1_20F4(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    if (MgSeqModeGet() == 7) {
        cam->time = 0;
        fn_1_140(obj, fn_1_215C);
    } else {
        cam->time++;
    }
}

void fn_1_215C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos;
    HuVecF ofs;
    float zoom;

    if (cam->time == 0) {
        WipeCreate(2, 0, 60);
    } else if (cam->time == 60) {
        Hu3DCameraKill(2);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        WipeCreate(1, 5, 60);
    }
    if (cam->time >= 60) {
        if (lbl_1_bss_20 == 1) {
            lbl_1_bss_20++;
            cam->unk3C = 0;
        } else if (lbl_1_bss_20 > 1) {
            cam->unk3C++;
        }
        if (lbl_1_bss_28 == 0) {
            Hu3DModelPosGet(lbl_1_bss_34[lbl_1_bss_44[0]->playerNo[0]]->player->actor->mdlId, &pos);
        } else {
            Hu3DModelPosGet(lbl_1_bss_34[lbl_1_bss_44[1]->playerNo[0]]->player->actor->mdlId, &pos);
        }
        ofs = lbl_1_data_1A00[0];
        pos.y = 400.0f;
        pos.x = 0.0f;
        zoom = 1000.0f + (ofs.y + pos.y);
        fn_1_1350(cam, pos, pos, ofs, zoom);
    }
    cam->time++;
}

void fn_1_25DC(void)
{
    MgActorColMapMaskSet(0, 7);
}

void fn_1_2604(OMOBJ *obj)
{
    M736_STAGE *work = obj->data;
    s32 i;
    s32 num;
    HU3D_MODELID mdlList[100];

    frandom(OSGetTick());
    work->mdlObj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 6, 0, -1, NULL);
    for (i = 0; i < 6; i++) {
        work->mdlObj->mdlId[i] = Hu3DModelCreateData(lbl_1_rodata_84[i]);
    }
    Hu3DModelShadowMapSet(work->mdlObj->mdlId[0]);
    Hu3DModelAttrSet(work->mdlObj->mdlId[5], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(work->mdlObj->mdlId[3], 1);
    work->motId[0] = Hu3DJointMotion(work->mdlObj->mdlId[2], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x72, 0x0C), HU_MEMNUM_OVL, HEAP_MODEL));
    work->motId[1] = Hu3DJointMotion(work->mdlObj->mdlId[2], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x72, 0x0D), HU_MEMNUM_OVL, HEAP_MODEL));
    num = 0;
    mdlList[num++] = work->mdlObj->mdlId[5];
    MgActorColMapInit(mdlList, num, 4);
    MgActorColMapMaskSet(0, 7);
    work->time = 0;
    fn_1_140(obj, fn_1_27A8);
}

void fn_1_27A8(OMOBJ *obj)
{
    M736_STAGE *work = obj->data;

    MgSeqModeGet() == 5;
    MgSeqModeGet() == 6;
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_2838);
    } else {
        work->time++;
    }
}

void fn_1_2838(OMOBJ *obj)
{
    M736_STAGE *work = obj->data;
    HU3D_MODELID mdlId;
    HuVecF pos;

    work->time++;
    if (work->time == 60 && lbl_1_bss_28 != -1) {
        if (lbl_1_bss_10) {
            GWMgRecordSet(5, lbl_1_data_30);
        }
        Hu3DMotionSet(work->mdlObj->mdlId[2], work->motId[0]);
        Hu3DModelShadowSet(work->mdlObj->mdlId[2]);
        Hu3DModelAttrSet(work->mdlObj->mdlId[3], HU3D_ATTR_DISPOFF);
        mdlId = Hu3DModelCreateData(lbl_1_rodata_9C[2]);
        Hu3DModelShadowMapSet(mdlId);
        work->mdlId = Hu3DModelCreateData(lbl_1_rodata_9C[lbl_1_bss_28 + 3]);
        HuAudFXPlayVolPan(0x60B, 127, 64);
    }
    if (work->time >= 60 && lbl_1_bss_28 != -1) {
        if (Hu3DMotionEndCheck(work->mdlObj->mdlId[2])) {
            lbl_1_bss_20++;
            Hu3DMotionSet(work->mdlObj->mdlId[2], work->motId[1]);
            Hu3DMotionTimeSet(work->mdlObj->mdlId[2], 0.0f);
        }
        Hu3DModelObjPosGet(work->mdlObj->mdlId[2], "mg736_rocket_move-null1", &pos);
        Hu3DModelPosSetV(work->mdlId, &pos);
    }
    if ((MgSeqModeGet() == 8 && MgSeqFrameNoGet() >= 60) || MgSeqModeGet() > 8) {
        Hu3DModelPosGet(work->mdlObj->mdlId[2], &pos);
        pos.y += 2.0f * lbl_1_bss_18;
        Hu3DModelPosSetV(work->mdlObj->mdlId[2], &pos);
        Hu3DModelPosGet(work->mdlObj->mdlId[4], &pos);
        pos.y += 2.0f * lbl_1_bss_18;
        Hu3DModelPosSetV(work->mdlObj->mdlId[4], &pos);
        lbl_1_bss_18 += 0.03f;
        Hu3DModelObjPosGet(work->mdlObj->mdlId[2], "mg736_rocket_move-null1", &pos);
        Hu3DModelPosSetV(work->mdlId, &pos);
    }
}

#pragma push
#pragma auto_inline on
void fn_1_2B30(M736_PLAYER *player, s32 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_2BAC(M736_PLAYER *player)
{
    s16 motNo;

    if (player->unk2E == 0) {
        motNo = 0;
        player->speed = 1.0f;
    } else {
        motNo = 1;
        player->speed = 1.5f;
    }
    if (player->motNo != motNo) {
        fn_1_2B30(player, motNo, 5.0f, 0x40000001);
    }
    CharMotionSpeedSet(player->charNo, player->speed);
    Hu3DMotionSpeedSet(player->player->actor->mdlId, player->speed);
}

void fn_1_2CA0(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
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
    work->unk1C = 0;
    camBit = (work->grpNo == 0) ? 1 : 2;
    if (work->grpNo == 0) {
        lbl_1_bss_44[0]->playerNo[lbl_1_bss_30] = work->no;
        lbl_1_data_1ACC[1 - lbl_1_bss_30] = work->no;
        work->unk2C = work->slot = lbl_1_bss_30++;
    } else {
        lbl_1_bss_44[1]->playerNo[lbl_1_bss_2C - 2] = work->no;
        lbl_1_data_1ACC[5 - lbl_1_bss_2C] = work->no;
        work->unk2C = work->slot = lbl_1_bss_2C++;
    }
    param.height = 150.0f;
    param.radius = 26.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, camBit, 1, lbl_1_data_1AD4);
    work->speed = 1.0f;
    work->type = GwPlayerConf[work->no].type;
    work->unk5C = 0;
    work->unk5E = 0;
    work->unk60 = 0;
    work->unk62 = 0;
    work->unk78 = 0.0f;
    work->unk64 = -1;
    work->unk3C = 0;
    work->unk4C = work->unk54 = 0.0f;
    MgPlayerComStkOn(work->player);
    MgActorColMaskSet(work->player->actor, (work->grpNo == 0) ? 1 : 2);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    MgPlayerDespawn(work->player);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    Hu3DModelPosSetV(work->player->actor->mdlId, &lbl_1_data_1A3C[work->slot]);
    work->pos = lbl_1_data_1A3C[work->slot];
    work->pos.y = 0.0f;
    if ((work->slot & 1) == 0) {
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 90.0f, 0.0f);
    } else {
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, -90.0f, 0.0f);
    }
    Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_140(obj, fn_1_316C);
}

void fn_1_316C(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 2) {
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        work->time = 0;
        fn_1_140(obj, fn_1_363C);
        return;
    }
}
#pragma pop

void fn_1_31E0(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    float mag;
    float speed;
    HuVecF pos;
    HuVecF dir;
    HuVecF target;
    HuVecF pos2;

    Hu3DModelPosGet(work->player->actor->mdlId, &pos);
    pos.y = 0.0f;
    if (work->unk62 < 2) {
        if (work->slot == 0 || work->slot == 2) {
            target.x = lbl_1_data_34[work->unk62][0];
            target.z = lbl_1_data_34[work->unk62][1];
        } else {
            target.x = lbl_1_data_34[work->unk62][2];
            target.z = lbl_1_data_34[work->unk62][3];
        }
        target.y = 0.0f;
        VECSubtract(&pos, &target, &dir);
        mag = VECSquareMag(&dir);
        if (mag < 256.0f) {
            if (work->unk60 == -1) {
                work->unk5C = lbl_1_data_177E[work->unk5E].unk0;
                work->unk5E = lbl_1_data_15BC[work->unk5C].unk0;
                work->unk60 = 0;
                work->unk62 = lbl_1_data_177E[work->unk5E].list[work->unk60];
            } else {
                work->unk60++;
                if (lbl_1_data_177E[work->unk5E].list[work->unk60] == -1) {
                    work->unk62 = lbl_1_data_177E[work->unk5E].unk2;
                    work->unk60 = -1;
                } else {
                    work->unk62 = lbl_1_data_177E[work->unk5E].list[work->unk60];
                }
            }
            if (work->unk62 >= 2) {
                CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[0], 0.0f, 5.0f, 0x40000001);
            }
            return;
        } else {
            VECNormalize(&dir, &dir);
            if (mag < 6400.0f) {
                speed = 10.0f + 70.0f * (mag / 6400.0f);
            } else {
                speed = 80.0f;
            }
            if (speed > 10.0f + work->unk78) {
                work->unk78 += 10.0f;
            } else {
                work->unk78 = speed;
            }
            VECScale(&dir, &dir, work->unk78);
            Hu3DModelPosGet(work->player->actor->mdlId, &pos2);
            pos2.x = pos2.x - 0.125f * dir.x;
            pos2.y = 0.0f;
            pos2.z = pos2.z - 0.125f * dir.z;
            Hu3DModelPosSetV(work->player->actor->mdlId, &pos2);
        }
    }
}

void fn_1_363C(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    HuVecF vel;

    work->time++;
    vel.x = vel.y = vel.z = 0.0f;
    if (work->time >= 60) {
        if (work->time == 60) {
            fn_1_2B30(work, 1, 1.0f, 0x40000001);
        }
        fn_1_31E0(obj);
    }
    if (work->time == 260) {
        if (work->motNo != 0) {
            work->motNo = 0;
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 5.0f, 0x40000001);
        }
    }
    if (MgSeqModeGet() == 5) {
        work->time = 0;
        fn_1_140(obj, fn_1_3780);
        return;
    }
}

void fn_1_3780(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        fn_1_140(obj, fn_1_37D0);
        return;
    }
}

void fn_1_37D0(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    float stkX;
    float stkY;
    HuVecF pos;

    work->time++;
    work->unk2E = 0;
    work->unk4C = work->unk54 = 0.0f;
    if (work->type) {
        fn_1_40E0(obj);
    } else {
        stkX = HuPadStkXf[work->padNo];
        stkY = HuPadStkYf[work->padNo];
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        pos.x += 10.0f * stkX;
        pos.y = 0.0f;
        pos.z -= 10.0f * stkY;
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
        work->unk4C = 10.0f * stkX;
        work->unk54 = 10.0f * -stkY;
        work->unk4 = pos;
        if (0.0f != stkX || 0.0f != stkY) {
            work->unk2E = 1;
        }
    }
    fn_1_2BAC(work);
    if (MgSeqModeGet() == 6) {
        fn_1_2B30(work, 0, 1.0f, 0);
        fn_1_140(obj, fn_1_3AB4);
        return;
    }
}

void fn_1_3AB4(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    HuVecF rot;

    if (MgSeqModeGet() == 7) {
        work->time = 0;
        if (lbl_1_bss_28 != -1) {
            fn_1_140(obj, fn_1_3B58);
            return;
        }
        Hu3DModelRotGet(work->player->actor->mdlId, &rot);
        work->rotY = rot.y;
        fn_1_140(obj, fn_1_3D3C);
        return;
    }
}

void fn_1_3B58(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    HuVecF pos;

    if (work->time >= 60) {
        if (work->slot == 0 || work->slot == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_50->mdlObj->mdlId[4], "null1", &pos);
        } else {
            Hu3DModelObjPosGet(lbl_1_bss_50->mdlObj->mdlId[4], "null2", &pos);
        }
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    }
    work->time++;
    if (work->time == 60) {
        if (work->unk1C) {
            Hu3DModelCameraSet(work->player->actor->mdlId, 1);
            Hu3DModelPosSetV(work->player->actor->mdlId, &lbl_1_data_1A9C[work->slot]);
        } else {
            Hu3DModelCameraSet(work->player->actor->mdlId, 2);
        }
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 0.0f, 0.0f);
        fn_1_2B30(work, 2, 1.0f, 0);
    }
    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_3E70);
        return;
    }
}

void fn_1_3D3C(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;

    work->time++;
    if (work->time == 60) {
        fn_1_2B30(work, 2, 5.0f, 0x40000001);
    }
    if (work->time <= 90) {
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, work->rotY * (90 - work->time) / 30.0f, 0.0f);
    }
    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_3E70);
        return;
    }
}

void fn_1_3E70(OMOBJ *obj)
{
    M736_PLAYER *work = obj->data;
    HuVecF pos;

    if (lbl_1_bss_28 != -1) {
        if (work->slot == 0 || work->slot == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_50->mdlObj->mdlId[4], "null1", &pos);
        } else {
            Hu3DModelObjPosGet(lbl_1_bss_50->mdlObj->mdlId[4], "null2", &pos);
        }
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    }
    if (work->unk1C) {
        fn_1_2B30(work, 3, 4.0f, 0);
    } else {
        fn_1_2B30(work, 4, 4.0f, 0);
    }
}

#pragma push
#pragma auto_inline on
s16 fn_1_3FDC(M736_PLAYER *work)
{
    if (lbl_1_bss_34[lbl_1_data_1ACC[work->slot]]->type) {
        return lbl_1_rodata_64[work->comDif] + frandmod(4) + 1;
    } else {
        return lbl_1_rodata_74[work->comDif] + frandmod(4) + 1;
    }
}

s16 fn_1_4098(M736_PLAYER *work)
{
    switch (work->comDif) {
        case 0:
            return 3;
        case 1:
            return 2;
        case 2:
            return 1;
        default:
            return 0;
    }
}
#pragma pop

void fn_1_40E0(OMOBJ *obj)
{
    s16 ok = 1;
    M736_PLAYER *work = obj->data;
    M736_PLAYER *partner;
    s16 idx;
    float mag;
    float speed;
    HuVecF pos;
    HuVecF dir;
    HuVecF diff;
    HuVecF target;
    HuVecF pos2;

    partner = lbl_1_bss_34[lbl_1_data_1ACC[work->slot]];
    if (partner->type && work->unk66 > 0) {
        work->unk66--;
        return;
    }
    Hu3DModelPosGet(work->player->actor->mdlId, &pos);
    pos.y = 0.0f;
    if (work->unk62 == -1) {
        return;
    }
    if (work->unk64 == partner->unk62 && partner->type) {
        return;
    }
    if (work->unk2C == 0 || work->unk2C == 2) {
        target.x = lbl_1_data_34[work->unk62][0];
        target.z = lbl_1_data_34[work->unk62][1];
    } else {
        target.x = lbl_1_data_34[work->unk62][2];
        target.z = lbl_1_data_34[work->unk62][3];
    }
    target.y = 0.0f;
    VECSubtract(&pos, &target, &dir);
    mag = VECSquareMag(&dir);
    if (work->unk2C == 0 || work->unk2C == 2) {
        if (ok == 1 && lbl_1_data_34[work->unk62][5] > 0 && (pos.x < target.x - lbl_1_data_34[work->unk62][5] || pos.x > target.x + lbl_1_data_34[work->unk62][5])) {
            ok = 0;
        }
        if (ok == 1 && lbl_1_data_34[work->unk62][6] > 0 && (pos.z < target.z - lbl_1_data_34[work->unk62][6] || pos.z > target.z + lbl_1_data_34[work->unk62][6])) {
            ok = 0;
        }
    } else {
        if (ok == 1 && lbl_1_data_34[work->unk62][7] > 0 && (pos.x < target.x - lbl_1_data_34[work->unk62][7] || pos.x > target.x + lbl_1_data_34[work->unk62][7])) {
            ok = 0;
        }
        if (ok == 1 && lbl_1_data_34[work->unk62][8] > 0 && (pos.z < target.z - lbl_1_data_34[work->unk62][8] || pos.z > target.z + lbl_1_data_34[work->unk62][8])) {
            ok = 0;
        }
    }
    if (ok == 1 && ((partner->type && mag > 256.0f) || (!partner->type && mag > 40000.0f))) {
        ok = 0;
    }
    if (ok == 1) {
        if ((work->unk66 = lbl_1_data_34[work->unk62][4]) <= 0) {
            work->unk66 = fn_1_3FDC(work);
        } else {
            work->unk66 = fn_1_4098(work);
        }
        work->unk64 = work->unk62;
        if (work->unk60 == -1) {
            work->unk5C = lbl_1_data_177E[work->unk5E].unk0;
            if (work->unk5C == -1) {
                work->unk62 = -1;
                return;
            }
            idx = lbl_1_data_15BC[work->unk5C].sel[work->grpNo];
            if (idx != -1) {
                work->unk5E = lbl_1_data_15BC[work->unk5C].next[idx];
            } else {
                work->unk5E = lbl_1_data_15BC[work->unk5C].unk0;
            }
            work->unk60 = 0;
            work->unk62 = lbl_1_data_177E[work->unk5E].list[0];
        } else {
            work->unk60++;
            if (work->unk60 >= 4 || lbl_1_data_177E[work->unk5E].list[work->unk60] == -1) {
                work->unk62 = lbl_1_data_177E[work->unk5E].unk2;
                work->unk60 = -1;
            } else {
                work->unk62 = lbl_1_data_177E[work->unk5E].list[work->unk60];
            }
        }
        return;
    }
    if (!partner->type) {
        if (work->unk2C & 1) {
            if ((lbl_1_data_34[work->unk62][14] & 1) && lbl_1_data_34[work->unk62][15] > partner->pos.x) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][14] & 2) && lbl_1_data_34[work->unk62][16] < partner->pos.x) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][14] & 4) && lbl_1_data_34[work->unk62][17] > partner->pos.z) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][14] & 8) && lbl_1_data_34[work->unk62][18] < partner->pos.z) {
                return;
            }
        } else {
            if ((lbl_1_data_34[work->unk62][9] & 1) && lbl_1_data_34[work->unk62][10] > partner->pos.x) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][9] & 2) && lbl_1_data_34[work->unk62][11] < partner->pos.x) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][9] & 4) && lbl_1_data_34[work->unk62][12] > partner->pos.z) {
                return;
            }
            if ((lbl_1_data_34[work->unk62][9] & 8) && lbl_1_data_34[work->unk62][13] < partner->pos.z) {
                return;
            }
        }
    }
    if (!partner->type && work->unk66 > 0) {
        work->unk66--;
        return;
    }
    VECSubtract(&pos, &work->lastPos, &diff);
    diff.y = 0.0f;
    if (VECSquareMag(&diff) < 4.0f) {
        work->unk68++;
        if (work->unk68 > 4) {
            work->unk66 = 12;
            return;
        }
    } else {
        work->lastPos = pos;
        work->unk68 = 0;
    }
    VECNormalize(&dir, &dir);
    if (mag < 6400.0f) {
        speed = 10.0f + 70.0f * (mag / 6400.0f);
    } else {
        speed = 80.0f;
    }
    if (speed > 10.0f + work->unk78) {
        work->unk78 += 10.0f;
    } else {
        work->unk78 = speed;
    }
    VECScale(&dir, &dir, work->unk78);
    Hu3DModelPosGet(work->player->actor->mdlId, &pos2);
    pos2.x = pos2.x - dir.x / 8.0f;
    pos2.y = 0.0f;
    pos2.z = pos2.z - dir.z / 8.0f;
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos2);
    work->unk4C = -dir.x / 8.0f;
    work->unk54 = -dir.z / 8.0f;
    work->unk4 = pos2;
    if (0.0f != dir.x || 0.0f != dir.z) {
        work->unk2E = 1;
    }
}

void fn_1_4F48(M736_ROCKET *work, HuVecF *posA, HuVecF *posB, HuVecF *outA, HuVecF *outB, s32 flag)
{
    HuVecF center;
    float dz;
    float dx;
    float angle;
    float ofs;
    float t0;
    float t1;
    s32 i;

    center.x = (posA->x + posB->x) / 2.0f;
    center.z = (posA->z + posB->z) / 2.0f;
    center.y = 0.0f;
    work->pos = center;
    dx = posA->x - posB->x;
    dz = posA->z - posB->z;
    t0 = atan2(dz, dx);
    t1 = t0;
    angle = t1;
    work->rotY = angle;
    ofs = 270.0 * cos(angle);
    posA->x = center.x + ofs;
    posB->x = center.x - ofs;
    ofs = 270.0 * sin(angle);
    posA->z = center.z + ofs;
    posB->z = center.z - ofs;
    ofs = 296.0 * cos(angle);
    outA->x = center.x + ofs;
    outB->x = center.x - ofs;
    ofs = 296.0 * sin(angle);
    outA->z = center.z + ofs;
    outB->z = center.z - ofs;
    work->unk19C = *outA;
    work->unk1A8 = *outB;
    if (!flag) {
        for (i = 0; i < 16; i++) {
            ofs = (296.0f * (i + 1) / 17.0f) * cos(angle);
            work->unk1C[i].x = center.x + ofs;
            work->unkDC[i].x = center.x - ofs;
            ofs = (296.0f * (i + 1) / 17.0f) * sin(angle);
            work->unk1C[i].z = center.z + ofs;
            work->unkDC[i].z = center.z - ofs;
        }
    }
    work->unk1D8 = 90.0 + 180.0 * (-angle / M_PI);
    Hu3DModelPosSet(work->mdlId, center.x, center.y, center.z);
}

void fn_1_52F8(OMOBJ *obj)
{
    M736_ROCKET *work = obj->data;
    float unused[8] = { 0 };
    HuVecF posA;
    HuVecF posB;
    HuVecF outA;
    HuVecF outB;
    s16 num;
    s16 total;
    s16 i;
    s16 r;
    s16 j;
    s16 k;
    s16 w;

    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_9C[work->no], HU_MEMNUM_OVL, HEAP_MODEL));
    work->unk1E0 = 0;
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelCameraSet(work->mdlId, (work->no == 0) ? 1 : 2);
    posA = lbl_1_data_1A6C[lbl_1_bss_34[work->playerNo[0]]->slot];
    posB = lbl_1_data_1A6C[lbl_1_bss_34[work->playerNo[1]]->slot];
    fn_1_4F48(work, &posA, &posB, &outA, &outB, 1);
    if (lbl_1_bss_34[work->playerNo[0]]->type && lbl_1_bss_34[work->playerNo[1]]->type) {
        num = 6 - lbl_1_bss_34[work->playerNo[0]]->comDif - lbl_1_bss_34[work->playerNo[1]]->comDif;
        total = 0;
        for (i = 0; i < lbl_1_data_177C; i++) {
            total += lbl_1_data_15BC[i].unk2;
        }
        for (i = 0; i < num; i++) {
            r = frandmod(total);
            k = j = 0;
            do {
                w = lbl_1_data_15BC[k].unk2;
                if (w > 0) {
                    if (r >= w) {
                        r -= w;
                        k++;
                    } else if (lbl_1_data_15BC[k].sel[work->no] == -1) {
                        lbl_1_data_15BC[k].sel[work->no] = r;
                        break;
                    } else {
                        r++;
                    }
                } else {
                    k++;
                    if (k == lbl_1_data_177C) {
                        k = 0;
                        j++;
                    }
                }
            } while (j < 2);
        }
    }
    fn_1_140(obj, fn_1_7AEC);
}

s32 fn_1_5654(M736_ROCKET *work, float ofsX, float ofsZ, s32 p0, s32 p1, s32 ret, HuVecF posA, HuVecF posB, s32 side, s32 unused)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF ptA;
    HuVecF ptB;
    HuVecF normal;
    HuVecF hit;
    float distA;
    float distB;
    float t;
    float kA;
    float kB;

    ptA.x = posA.x + ofsX;
    ptA.z = posA.z + ofsZ;
    ptB.x = posB.x + ofsX;
    ptB.z = posB.z + ofsZ;
    if (MgActorColMapPolyGet(&ptA, &ptB, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        hit = poly.pos;
        distA = sqrtf((hit.x - ptA.x) * (hit.x - ptA.x) + (hit.z - ptA.z) * (hit.z - ptA.z));
        distB = sqrtf((hit.x - ptB.x) * (hit.x - ptB.x) + (hit.z - ptB.z) * (hit.z - ptB.z));
        if (!side) {
            t = distA / (distA + distB);
            if (t < 0.25f) {
                kA = 1.0f + (2.0f * t) / 3.0f;
                kB = 2.0f * t;
            } else if (t < 0.5f) {
                kA = 1.3333334f - (2.0f * t) / 3.0f;
                kB = 2.0f * t;
            } else if (t < 0.75f) {
                kA = 2.0f - 2.0f * t;
                kB = 0.6666667f + (2.0f * t) / 3.0f;
            } else {
                kA = 2.0f - 2.0f * t;
                kB = 1.6666666f - (2.0f * t) / 3.0f;
            }
        } else {
            t = distB / (distA + distB);
            if (t < 0.25f) {
                kB = 1.0f + (2.0f * t) / 3.0f;
                kA = 2.0f * t;
            } else if (t < 0.5f) {
                kB = 1.3333334f - (2.0f * t) / 3.0f;
                kA = 2.0f * t;
            } else if (t < 0.75f) {
                kB = 2.0f - 2.0f * t;
                kA = 0.6666667f + (2.0f * t) / 3.0f;
            } else {
                kB = 2.0f - 2.0f * t;
                kA = 1.6666666f - (2.0f * t) / 3.0f;
            }
        }
        work->unk1EC += 3.0f * (normal.x * kA);
        work->unk1F0 += 3.0f * (normal.z * kA);
        work->unk1F4 += 3.0f * (normal.x * kB);
        work->unk1F8 += 3.0f * (normal.z * kB);
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        lbl_1_bss_34[p0]->unk40.x += normal.x * kA;
        lbl_1_bss_34[p0]->unk40.z += normal.z * kA;
        lbl_1_bss_34[p1]->unk40.x += normal.x * kB;
        lbl_1_bss_34[p1]->unk40.z += normal.z * kB;
        lbl_1_bss_34[p0]->unk3C = 2;
        lbl_1_bss_34[p1]->unk3C = 2;
        work->unk1E8++;
        ret = 1;
    }
    return ret;
}

s32 fn_1_5F10(M736_ROCKET *work, float ofsX, float ofsZ, s32 p0, s32 p1, s32 ret, HuVecF pos, s32 side)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF ptA;
    HuVecF ptB;
    HuVecF normal;

    ptA.x = pos.x + ofsX;
    ptA.z = pos.z + ofsZ;
    ptB.x = pos.x - ofsX;
    ptB.z = pos.z - ofsZ;
    if (MgActorColMapPolyGet(&ptA, &ptB, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        if (!side) {
            work->unk1EC += 3.0f * normal.x;
            work->unk1F0 += 3.0f * normal.z;
            lbl_1_bss_34[p0]->unk40.x += normal.x;
            lbl_1_bss_34[p0]->unk40.z += normal.z;
            lbl_1_bss_34[p0]->unk3C = 2;
        } else {
            work->unk1F4 += 3.0f * normal.x;
            work->unk1F8 += 3.0f * normal.z;
            lbl_1_bss_34[p1]->unk40.x += normal.x;
            lbl_1_bss_34[p1]->unk40.z += normal.z;
            lbl_1_bss_34[p1]->unk3C = 2;
        }
        work->unk1E8++;
        ret = 1;
    }
    return ret;
}

s32 fn_1_6218(M736_ROCKET *work, float ofsX, float ofsZ, s32 p0, s32 p1, s32 ret, HuVecF pos, s32 n, s32 unused)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF ptA;
    HuVecF ptB;
    HuVecF normal;
    float distA;
    float distB;
    float t;
    float kA;
    float kB;

    ptA.x = pos.x + ofsX;
    ptA.z = pos.z + ofsZ;
    ptB.x = pos.x - ofsX;
    ptB.z = pos.z - ofsZ;
    if (MgActorColMapPolyGet(&ptA, &ptB, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        distA = (17 - n) / 17;
        distB = 1.0f - distA;
        if (n >= 0) {
            t = distA / (distA + distB);
            if (t < 0.25f) {
                kA = 1.0f + (2.0f * t) / 3.0f;
                kB = 2.0f * t;
            } else if (t < 0.5f) {
                kA = 1.3333334f - (2.0f * t) / 3.0f;
                kB = 2.0f * t;
            } else if (t < 0.75f) {
                kA = 2.0f - 2.0f * t;
                kB = 0.6666667f + (2.0f * t) / 3.0f;
            } else {
                kA = 2.0f - 2.0f * t;
                kB = 1.6666666f - (2.0f * t) / 3.0f;
            }
        } else {
            t = distB / (distA + distB);
            if (t < 0.25f) {
                kB = 1.0f + (2.0f * t) / 3.0f;
                kA = 2.0f * t;
            } else if (t < 0.5f) {
                kB = 1.3333334f - (2.0f * t) / 3.0f;
                kA = 2.0f * t;
            } else if (t < 0.75f) {
                kB = 2.0f - 2.0f * t;
                kA = 0.6666667f + (2.0f * t) / 3.0f;
            } else {
                kB = 2.0f - 2.0f * t;
                kA = 1.6666666f - (2.0f * t) / 3.0f;
            }
        }
        work->unk1EC += 3.0f * (normal.x * kA);
        work->unk1F0 += 3.0f * (normal.z * kA);
        work->unk1F4 += 3.0f * (normal.x * kB);
        work->unk1F8 += 3.0f * (normal.z * kB);
        lbl_1_bss_34[p0]->unk40.x += normal.x * kA;
        lbl_1_bss_34[p0]->unk40.z += normal.z * kA;
        lbl_1_bss_34[p1]->unk40.x += normal.x * kB;
        lbl_1_bss_34[p1]->unk40.z += normal.z * kB;
        lbl_1_bss_34[p0]->unk3C = 2;
        lbl_1_bss_34[p1]->unk3C = 2;
        work->unk1E8++;
        ret = 1;
    }
    return ret;
}

s32 fn_1_68BC(M736_ROCKET *work, float ofsX, float ofsZ, s32 p0, s32 p1, s32 ret, HuVecF pos, HuVecF end, s32 side, s32 unused)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF ptA;
    HuVecF ptB;
    HuVecF normal;
    HuVecF normal2;

    ptA.x = pos.x + ofsX;
    ptA.z = pos.z + ofsZ;
    ptB.x = end.x;
    ptB.z = end.z;
    if (MgActorColMapPolyGet(&ptA, &ptB, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        if (!side) {
            work->unk1EC += 3.0f * normal.x;
            work->unk1F0 += 3.0f * normal.z;
            lbl_1_bss_34[p0]->unk40.x += normal.x;
            lbl_1_bss_34[p0]->unk40.z += normal.z;
            lbl_1_bss_34[p0]->unk3C = 2;
        } else {
            work->unk1F4 += 3.0f * normal.x;
            work->unk1F8 += 3.0f * normal.z;
            lbl_1_bss_34[p1]->unk40.x += normal.x;
            lbl_1_bss_34[p1]->unk40.z += normal.z;
            lbl_1_bss_34[p1]->unk3C = 2;
        }
        work->unk1E8++;
        ret = 1;
    }
    if (MgActorColMapPolyGet(&ptB, &ptA, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal2 = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        if (!side) {
            work->unk1EC += 3.0f * normal2.x;
            work->unk1F0 += 3.0f * normal2.z;
            lbl_1_bss_34[p0]->unk40.x += normal2.x;
            lbl_1_bss_34[p0]->unk40.z += normal2.z;
            lbl_1_bss_34[p0]->unk3C = 2;
        } else {
            work->unk1F4 += 3.0f * normal2.x;
            work->unk1F8 += 3.0f * normal2.z;
            lbl_1_bss_34[p1]->unk40.x += normal2.x;
            lbl_1_bss_34[p1]->unk40.z += normal2.z;
            lbl_1_bss_34[p1]->unk3C = 2;
        }
        work->unk1E8++;
        ret = 1;
    }
    return ret;
}

void fn_1_6E08(M736_ROCKET *work, HuVecF a, HuVecF b)
{
    s32 i;
    s32 hit;

    for (i = 0; i < 7; i++) {
        hit = 0;
        switch (lbl_1_data_196A[i].type) {
            case 0:
                if (a.x > lbl_1_data_196A[i].x0 && a.z < lbl_1_data_196A[i].z0 && b.x < lbl_1_data_196A[i].x1 && b.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 1;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 0;
                    hit = 1;
                }
                if (b.x > lbl_1_data_196A[i].x0 && b.z < lbl_1_data_196A[i].z0 && a.x < lbl_1_data_196A[i].x1 && a.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 0;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 1;
                    hit = 2;
                }
                break;
            case 1:
                if (a.x < lbl_1_data_196A[i].x0 && a.z < lbl_1_data_196A[i].z0 && b.x > lbl_1_data_196A[i].x1 && b.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 1;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 0;
                    hit = 1;
                }
                if (b.x < lbl_1_data_196A[i].x0 && b.z < lbl_1_data_196A[i].z0 && a.x > lbl_1_data_196A[i].x1 && a.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 0;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 1;
                    hit = 2;
                }
                break;
            case 2:
                if (a.x > lbl_1_data_196A[i].x0 && a.z < lbl_1_data_196A[i].z0 && b.x < lbl_1_data_196A[i].x1 && b.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 0;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 1;
                    hit = 1;
                }
                if (b.x > lbl_1_data_196A[i].x0 && b.z < lbl_1_data_196A[i].z0 && a.x < lbl_1_data_196A[i].x1 && a.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 1;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 0;
                    hit = 2;
                }
                break;
            case 3:
                if (a.x < lbl_1_data_196A[i].x0 && a.z < lbl_1_data_196A[i].z0 && b.x > lbl_1_data_196A[i].x1 && b.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 0;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 1;
                    hit = 1;
                }
                if (b.x < lbl_1_data_196A[i].x0 && b.z < lbl_1_data_196A[i].z0 && a.x > lbl_1_data_196A[i].x1 && a.z > lbl_1_data_196A[i].z1) {
                    lbl_1_bss_34[work->playerNo[0]]->unk2C = 1;
                    lbl_1_bss_34[work->playerNo[1]]->unk2C = 0;
                    hit = 2;
                }
                break;
        }
        if (hit) {
            lbl_1_bss_34[work->playerNo[0]]->unk5C = lbl_1_data_196A[i].unkA;
            lbl_1_bss_34[work->playerNo[1]]->unk5C = lbl_1_data_196A[i].unkA;
            lbl_1_bss_34[work->playerNo[0]]->unk62 = lbl_1_data_196A[i].unkC;
            lbl_1_bss_34[work->playerNo[1]]->unk62 = lbl_1_data_196A[i].unkC;
            lbl_1_bss_34[work->playerNo[0]]->unk5E = lbl_1_data_196A[i].unkE;
            lbl_1_bss_34[work->playerNo[1]]->unk5E = lbl_1_data_196A[i].unkE;
            lbl_1_bss_34[work->playerNo[0]]->unk60 = lbl_1_data_196A[i].unk10;
            lbl_1_bss_34[work->playerNo[1]]->unk60 = lbl_1_data_196A[i].unk10;
            lbl_1_bss_34[work->playerNo[0]]->unk64 = -1;
            lbl_1_bss_34[work->playerNo[1]]->unk64 = -1;
        }
    }
}

static inline s32 fn_1_5F10Inline(M736_ROCKET *work, float ofsX, float ofsZ, s32 p0, s32 p1, s32 ret, HuVecF pos, s32 side)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF ptA;
    HuVecF ptB;
    HuVecF normal;

    ptA.x = pos.x + ofsX;
    ptA.z = pos.z + ofsZ;
    ptB.x = pos.x - ofsX;
    ptB.z = pos.z - ofsZ;
    if (MgActorColMapPolyGet(&ptA, &ptB, (work->no == 0) ? 3 : 4, &poly) == TRUE) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        if (!ret) {
            lbl_1_bss_34[p0]->unk40.x = 0.0f;
            lbl_1_bss_34[p0]->unk40.z = 0.0f;
            lbl_1_bss_34[p1]->unk40.x = 0.0f;
            lbl_1_bss_34[p1]->unk40.z = 0.0f;
        }
        if (!side) {
            work->unk1EC += 3.0f * normal.x;
            work->unk1F0 += 3.0f * normal.z;
            lbl_1_bss_34[p0]->unk40.x += normal.x;
            lbl_1_bss_34[p0]->unk40.z += normal.z;
            lbl_1_bss_34[p0]->unk3C = 2;
        } else {
            work->unk1F4 += 3.0f * normal.x;
            work->unk1F8 += 3.0f * normal.z;
            lbl_1_bss_34[p1]->unk40.x += normal.x;
            lbl_1_bss_34[p1]->unk40.z += normal.z;
            lbl_1_bss_34[p1]->unk3C = 2;
        }
        work->unk1E8++;
        ret = 1;
    }
    return ret;
}

void fn_1_7AEC(OMOBJ *obj)
{
    M736_ROCKET *work = obj->data;
    HuVecF posA;
    HuVecF posB;
    HuVecF unkC;
    HuVecF unkD;
    HuVecF outA;
    HuVecF outB;
    float s;
    float c;
    s32 p0;
    s32 p1;
    s32 ret;
    s32 i;
    s32 unused;

    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_9474);
        return;
    }
    p0 = work->playerNo[0];
    Hu3DModelPosGet(lbl_1_bss_34[p0]->player->actor->mdlId, &posA);
    p1 = work->playerNo[1];
    Hu3DModelPosGet(lbl_1_bss_34[p1]->player->actor->mdlId, &posB);
    if ((lbl_1_bss_34[p0]->type && !lbl_1_bss_34[p1]->type) || (!lbl_1_bss_34[p0]->type && lbl_1_bss_34[p1]->type)) {
        fn_1_6E08(work, posA, posB);
    }
    {
        float ax = posA.x - 0.1f * (posB.x - lbl_1_bss_34[p1]->pos.x);
        float az = posA.z - 0.1f * (posB.z - lbl_1_bss_34[p1]->pos.z);
        float bx = posB.x - 0.1f * (posA.x - lbl_1_bss_34[p0]->pos.x);
        float bz = posB.z - 0.1f * (posA.z - lbl_1_bss_34[p0]->pos.z);
        posA.x = ax;
        posA.z = az;
        posB.x = bx;
        posB.z = bz;
    }
    if (lbl_1_bss_34[p0]->unk3C) {
        lbl_1_bss_34[p0]->unk3C--;
        posA.x += lbl_1_bss_34[p0]->unk40.x;
        posA.z += lbl_1_bss_34[p0]->unk40.z;
    } else {
        lbl_1_bss_34[p0]->unk40.x = 0.0f;
        lbl_1_bss_34[p0]->unk40.z = 0.0f;
    }
    if (lbl_1_bss_34[p1]->unk3C) {
        lbl_1_bss_34[p1]->unk3C--;
        posB.x += lbl_1_bss_34[p1]->unk40.x;
        posB.z += lbl_1_bss_34[p1]->unk40.z;
    } else {
        lbl_1_bss_34[p1]->unk40.x = 0.0f;
        lbl_1_bss_34[p1]->unk40.z = 0.0f;
    }
    if (MgSeqModeGet() == 5) {
        if (posA.z > 3560.0f) {
            posA.z = 3560.0f;
        }
        if (posB.z > 3560.0f) {
            posB.z = 3560.0f;
        }
    }
    fn_1_4F48(work, &posA, &posB, &outA, &outB, 0);
    unused = ret = 0;
    work->unk1E8 = 0;
    work->unk1EC = work->unk1F4 = work->unk1F0 = work->unk1F8 = 0.0f;
    unkC.y = unkD.y = 65.0f;

    s = 58.0 * sin(work->rotY);
    c = 58.0 * cos(work->rotY);
    ret = fn_1_5654(work, -s, c, p0, p1, ret, outA, outB, 0, 0);
    ret = fn_1_5654(work, s, -c, p0, p1, ret, outB, outA, 1, 1);
    ret = fn_1_5654(work, -s, c, p0, p1, ret, outB, outA, 1, 2);
    ret = fn_1_5654(work, s, -c, p0, p1, ret, outA, outB, 0, 3);
    ret = fn_1_5F10Inline(work, s, -c, p0, p1, ret, outA, 0);
    ret = fn_1_5F10Inline(work, -s, c, p0, p1, ret, outB, 1);
    ret = fn_1_5F10Inline(work, -s, c, p0, p1, ret, outA, 0);
    ret = fn_1_5F10Inline(work, s, -c, p0, p1, ret, outB, 1);
    ret = fn_1_6218(work, s, -c, p0, p1, ret, work->pos, 0, 4);
    ret = fn_1_6218(work, -s, c, p0, p1, ret, work->pos, 0, 5);
    ret = fn_1_68BC(work, s, -c, p0, p1, ret, outA, posA, 0, 0);
    ret = fn_1_68BC(work, -s, c, p0, p1, ret, outB, posB, 1, 1);
    ret = fn_1_68BC(work, -s, c, p0, p1, ret, outA, posA, 0, 2);
    ret = fn_1_68BC(work, s, -c, p0, p1, ret, outB, posB, 1, 3);

    s = 46.400001525878906 * sin(work->rotY);
    c = 46.400001525878906 * cos(work->rotY);
    ret = fn_1_5654(work, -s, c, p0, p1, ret, outA, outB, 0, 0);
    ret = fn_1_5654(work, s, -c, p0, p1, ret, outB, outA, 1, 1);
    ret = fn_1_5654(work, -s, c, p0, p1, ret, outB, outA, 1, 2);
    ret = fn_1_5654(work, s, -c, p0, p1, ret, outA, outB, 0, 3);

    s = 58.0 * sin(work->rotY);
    c = 58.0 * cos(work->rotY);
    for (i = 0; i < 16; i++) {
        outA = work->unk1C[i];
        outB = work->unkDC[i];
        ret = fn_1_6218(work, s, -c, p0, p1, ret, outA, i + 1, 0);
        ret = fn_1_6218(work, -s, c, p0, p1, ret, outB, -(i + 1), 1);
        ret = fn_1_6218(work, -s, c, p0, p1, ret, outA, i + 1, 2);
        ret = fn_1_6218(work, s, -c, p0, p1, ret, outB, -(i + 1), 3);
    }
    if (ret == TRUE) {
        work->unk1E0++;
        posA.x = lbl_1_bss_34[p0]->pos.x + (posA.x - lbl_1_bss_34[p0]->pos.x) / (1.0f + (u32)work->unk1E0);
        posA.z = lbl_1_bss_34[p0]->pos.z + (posA.z - lbl_1_bss_34[p0]->pos.z) / (1.0f + (u32)work->unk1E0);
        posB.x = lbl_1_bss_34[p1]->pos.x + (posB.x - lbl_1_bss_34[p1]->pos.x) / (1.0f + (u32)work->unk1E0);
        posB.z = lbl_1_bss_34[p1]->pos.z + (posB.z - lbl_1_bss_34[p1]->pos.z) / (1.0f + (u32)work->unk1E0);
        posA.x += work->unk1EC / (u32)work->unk1E8;
        posA.z += work->unk1F0 / (u32)work->unk1E8;
        posB.x += work->unk1F4 / (u32)work->unk1E8;
        posB.z += work->unk1F8 / (u32)work->unk1E8;
        fn_1_4F48(work, &posA, &posB, &outA, &outB, 1);
    } else {
        work->unk1E0 = 0;
    }
    Hu3DModelPosSetV(lbl_1_bss_34[p0]->player->actor->mdlId, &posA);
    Hu3DModelPosSetV(lbl_1_bss_34[p1]->player->actor->mdlId, &posB);
    lbl_1_bss_34[p0]->pos = posA;
    lbl_1_bss_34[p1]->pos = posB;
    work->unk1B4 = work->unk19C;
    work->unk1C0 = work->unk1A8;
    work->unk1CC = work->rotY;
    work->unk1D0 = work->unk1D8;
    work->time++;
}

void fn_1_9474(OMOBJ *obj)
{
    M736_ROCKET *work = obj->data;
    HuVecF pos;

    work->time++;
    if (work->time == 60 && lbl_1_bss_28 != -1) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_140(obj, NULL);
    } else if (work->time > 60 && lbl_1_bss_28 == -1) {
        Hu3DModelPosGet(work->mdlId, &pos);
        if (pos.y > -65.0f) {
            pos.y -= 5.0f;
            Hu3DModelPosSetV(work->mdlId, &pos);
        }
    }
}

void fn_1_9558(void)
{
    if ((MgSeqModeGet() != 7 || MgSeqFrameNoGet() < 60) && MgSeqModeGet() >= 2 && MgSeqModeGet() <= 7 && (MgSeqModeGet() != 2 || MgSeqFrameNoGet() >= 3)) {
        Hu3DModelRotSet(lbl_1_bss_34[lbl_1_bss_44[0]->playerNo[0]]->player->actor->mdlId, 0.0f, 180.0f + lbl_1_bss_44[0]->unk1D8, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_34[lbl_1_bss_44[0]->playerNo[1]]->player->actor->mdlId, 0.0f, lbl_1_bss_44[0]->unk1D8, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_34[lbl_1_bss_44[1]->playerNo[0]]->player->actor->mdlId, 0.0f, 180.0f + lbl_1_bss_44[1]->unk1D8, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_34[lbl_1_bss_44[1]->playerNo[1]]->player->actor->mdlId, 0.0f, lbl_1_bss_44[1]->unk1D8, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_44[0]->mdlId, 0.0f, lbl_1_bss_44[0]->unk1D8 - 90.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_44[1]->mdlId, 0.0f, lbl_1_bss_44[1]->unk1D8 - 90.0f, 0.0f);
    }
}
