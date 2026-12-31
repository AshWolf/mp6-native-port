#include "REL/nomath.h"
#include "REL/m706Dll.h"
#include "game/mg/seqman.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/frand.h"
#include "game/data.h"
#include "humath.h"

/* A collision polygon's first 0x60 bytes, copied from a template */
typedef struct M706ColPolyInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 axis;
    s32 init;
    s32 closed;
    float unk30;
    M706_COLSEG *seg;
    s32 segNum;
    HuVecF unk3C;
    HuVecF unk48;
    HuVecF unk54;
} M706_COLPOLYINIT;

/* One lane piece: its position and model, two wall outlines and their collision */
typedef struct M706Lane_s {
    HuVecF pos;
    s32 mdlId;
    M706_COLSEG seg[2][5];
    struct {
        M706_COL col;
        u8 pad[0x200 - sizeof(M706_COL)];
    } col[2];
} M706_LANE;

/* A cylinder collision's first 0x38 bytes, copied from a template */
typedef struct M706ColCylInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    HuVecF center;
    float radius;
    s32 inside;
} M706_COLCYLINIT;

/* A post: its position and model, and its cylinder collision */
typedef struct M706Post_s {
    HuVecF pos;
    s32 mdlId;
    struct {
        M706_COL col;
        u8 pad[0x200 - sizeof(M706_COL)];
    } col;
} M706_POST;

/* A model kind: its data, its motion, and whether it comes from the shared list */
typedef struct M706MdlData_s {
    s32 dataNum;
    s32 motData;
    s32 shared;
} M706_MDLDATA;

/* A fan in the stands: its model, position, facing and shadow */
typedef struct M706Fan_s {
    s32 mdlId;
    HuVecF pos;
    float rotY;
    M706_SHADOW shadow;
} M706_FAN;

s32 fn_1_1AF0(s32 no);
s32 fn_1_615C(s32 dataNum);
s32 fn_1_6264(s32 mdlId, s32 dataNum);
void fn_1_AF7C(OMOBJMAN *objman);
void fn_1_B064(void);
void fn_1_B068(OMOBJ *obj);
void fn_1_B094(OMOBJ *obj);
void fn_1_B0A8(OMOBJMAN *objman, M706_OBJDATA *data);
void fn_1_B300(OMOBJ *obj);
OMOBJ *fn_1_B354(s32 kind, s32 no);
void fn_1_B3DC(OMOBJ *obj, s32 motNo);
s32 fn_1_B53C(OMOBJ *obj);
void fn_1_B5D0(OMOBJ *obj);
void fn_1_B6AC(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_B758(OMOBJ *obj);
void fn_1_B75C(OMOBJ *obj);
s32 fn_1_B818(s32 bit, HuVecF *pos, HuVecF *camPos);
s32 fn_1_B8D0(s32 bit, HuVecF *pos, float dz);
u32 fn_1_BA70(u32 bits, HuVecF *pos, float dz);
void fn_1_BC58(OMOBJ *obj);
void fn_1_C028(OMOBJ *obj);
void fn_1_C0A0(OMOBJ *obj);
void fn_1_C134(OMOBJ *obj);
void fn_1_C410(OMOBJ *obj);
void fn_1_C534(OMOBJ *obj);
void fn_1_C724(OMOBJ *obj);
void fn_1_C848(OMOBJ *obj);
void fn_1_C964(OMOBJ *obj);
s32 fn_1_C968(void);
void fn_1_C9C8(OMOBJ *obj);
void fn_1_CD3C(OMOBJ *obj);
void fn_1_CE34(OMOBJ *obj);
void fn_1_D020(OMOBJ *obj);
void fn_1_D188(OMOBJ *obj);
void fn_1_D41C(float z, float dist, HuVecF *out);
void fn_1_F920(s32 no, HuVecF *pos, float angle, float alpha);
void fn_1_A7BC(M706_PLAYER *player);
void fn_1_6848(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_F890(M706_SHADOW *shadow);
u32 fn_1_1B5C(s32 no);
u32 fn_1_1DA0(u32 bits, HuVecF *pos, HuVecF *size, float a, float b, float c);
float fn_1_D350(float z);
void fn_1_2480(s32 mdlId, char *name, s32 flag);
void fn_1_3AF4(s32 camBit, s32 mdlId);
u32 fn_1_35F0(void);
CAMLIB_CAM *fn_1_3618(u32 camBit);

extern OMOBJ *lbl_1_bss_8A4[128];
extern OMOBJ *lbl_1_bss_AA4;
extern s32 lbl_1_bss_878[11];
extern M706_COLINIT lbl_1_bss_3C8[5];

extern M706_MOTDATA lbl_1_data_370[];

M706_OBJDATA lbl_1_data_3D0[] = {
    { 1, 0, 4, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_C848 },
    { 1, 0, 2, 0, 6, 0, 0, MP7_DATANUM(0x55000C), NULL, NULL, 0.0f, fn_1_C134 },
    { 1, 0, 3, 0, 6, 0, 0, -1, NULL, NULL, 0.0f, fn_1_C534 },
    { 1, 0, 0, 0, 0, 0x40000002, 0, -1, NULL, NULL, 0.0f, fn_1_B75C },
    { 1, 0, 1, 0, 1, 0x40000001, 2, MP7_DATANUM(0x550012), NULL, NULL, 0.0f, fn_1_C028 },
    { 1, 1, 5, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_C9C8 },
    { 2, 0, 6, 0, 2, 0, 0, MP7_DATANUM(0x55001D), lbl_1_data_370, NULL, 0.0f, fn_1_CE34 },
    { -1, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, 0.0f, NULL },
};
s32 lbl_1_data_530[11] = { MP7_DATANUM(0x550001), MP7_DATANUM(0x550002), MP7_DATANUM(0x550003), MP7_DATANUM(0x550004), MP7_DATANUM(0x550005), MP7_DATANUM(0x550006), MP7_DATANUM(0x550007), MP7_DATANUM(0x550008), MP7_DATANUM(0x550009), MP7_DATANUM(0x55000A), MP7_DATANUM(0x55000B) };
float lbl_1_data_55C[12] = { 5000.0f, 0.0f, -5000.0f, -10000.0f, -15000.0f, -20000.0f, -25000.0f, -30000.0f, -35000.0f, -40000.0f, -45000.0f, -54300.0f };
s32 lbl_1_data_58C[23] = { 0, 1, 2, 1, 0, 3, 0, 1, 2, 3, 2, 3, 2, 3, 2, 3, 2, 3, 2, 3, 2, 3, 2 };
s32 lbl_1_data_5E8[4] = { MP7_DATANUM(0x55000D), MP7_DATANUM(0x55000E), MP7_DATANUM(0x55000F), MP7_DATANUM(0x550010) };
M706_COLSEG lbl_1_data_5F8[5] = {
    { { -22.0f, 0.0f, 0.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 30.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_6E8[5] = {
    { { 680.0f, 0.0f, -192.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 434.0f, 0.0f, -92.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 404.0f, 0.0f, -42.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 404.0f, 0.0f, 8.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 680.0f, 0.0f, 146.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_7D8[5] = {
    { { -680.0f, 0.0f, 146.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -404.0f, 0.0f, 8.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -404.0f, 0.0f, -42.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -434.0f, 0.0f, -92.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -680.0f, 0.0f, -192.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_8C8[5] = {
    { { -30.0f, 0.0f, 0.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 22.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_9B8[5] = {
    { { -22.0f, 0.0f, 0.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 30.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_AA8[5] = {
    { { 680.0f, 0.0f, -192.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 358.0f, 0.0f, -92.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 328.0f, 0.0f, -42.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 328.0f, 0.0f, 8.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 680.0f, 0.0f, 172.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_B98[5] = {
    { { -680.0f, 0.0f, 172.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -308.0f, 0.0f, 8.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -308.0f, 0.0f, -42.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -338.0f, 0.0f, -92.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -680.0f, 0.0f, -192.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_C88[5] = {
    { { -30.0f, 0.0f, 0.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 22.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG *lbl_1_data_D78[4] = { lbl_1_data_5F8, lbl_1_data_7D8, lbl_1_data_9B8, lbl_1_data_B98 };
M706_COLSEG *lbl_1_data_D88[4] = { lbl_1_data_6E8, lbl_1_data_8C8, lbl_1_data_AA8, lbl_1_data_C88 };
char lbl_1_data_D98[] = "%da";
HuVecF lbl_1_data_D9C = { 0.0f, 100.0f, 80.0f };
HuVecF lbl_1_data_DA8[3] = { { -1050.0f, 0.0f, -11500.0f }, { -1050.0f, 0.0f, -20500.0f }, { -1050.0f, 0.0f, -24500.0f } };
HuVecF lbl_1_data_DCC = { 0.0f, 50.0f, 0.0f };
M706_COLSEG lbl_1_data_DD8[11] = {
    { { 0.0f, 400.0f, 8000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 400.0f, 2000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, 1000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, -21000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 150.0f, -21956.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, -22003.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, -31000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 87.0f, -31996.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 347.0f, -32969.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, -33001.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 0.0f, 0.0f, -140000.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_FE8[4] = {
    { { -740.0f, 0.0f, -42000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -740.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -1360.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -1360.0f, 0.0f, -42000.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_10A8[4] = {
    { { -40.0f, 0.0f, -42000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -40.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -660.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { -660.0f, 0.0f, -42000.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_1168[4] = {
    { { 660.0f, 0.0f, -42000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 660.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 40.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 40.0f, 0.0f, -42000.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG lbl_1_data_1228[4] = {
    { { 1360.0f, 0.0f, -42000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 1360.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 740.0f, 0.0f, 5000.0f }, 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { { 740.0f, 0.0f, -42000.0f }, 0, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
M706_COLSEG *lbl_1_data_12E8[4] = { lbl_1_data_FE8, lbl_1_data_10A8, lbl_1_data_1168, lbl_1_data_1228 };
s32 lbl_1_data_12F8[10] = { 0, 0, 1, 0, 0, 0, 0, 1, 0, 0 };
s32 lbl_1_data_1320[9] = { 0, 0, 1, 0, 0, 0, 0, 0, 0 };
s32 lbl_1_data_1344[8] = { 0, 1, 0, 0, 1, 0, 1, 0 };
s32 lbl_1_data_1364[2] = { 0, 0 };
s32 lbl_1_data_136C[2] = { 1, 0 };
s32 *lbl_1_data_1374[5] = { lbl_1_data_12F8, lbl_1_data_1320, lbl_1_data_1344, lbl_1_data_1364, lbl_1_data_136C };
s32 lbl_1_data_1388[5] = { 10, 9, 8, 2, 2 };
HuVecF lbl_1_data_139C[2] = { { -839.0f, 438.0f, -1003.0f }, { 839.0f, 438.0f, -1003.0f } };
HuVecF lbl_1_data_13B4[2] = { { -840.0f, 360.0f, -856.0f }, { 837.0f, 360.0f, -856.0f } };
HuVecF lbl_1_data_13CC[2] = { { -840.0f, 275.0f, -706.0f }, { 837.0f, 275.0f, -706.0f } };
HuVecF lbl_1_data_13E4[2] = { { -550.0f, 0.0f, -250.0f }, { -520.0f, 0.0f, -50.0f } };
HuVecF lbl_1_data_13FC[2] = { { 550.0f, 0.0f, -250.0f }, { 520.0f, 0.0f, -50.0f } };
HuVecF *lbl_1_data_1414[5] = { lbl_1_data_139C, lbl_1_data_13B4, lbl_1_data_13CC, lbl_1_data_13E4, lbl_1_data_13FC };
float lbl_1_data_1428[5] = { 0.0f, 0.0f, 0.0f, 30.0f, 330.0f };
M706_MDLDATA lbl_1_data_143C[2] = { { MP7_DATANUM(0x550019), MP7_DATANUM(0x55001A), 1 }, { MP7_DATANUM(0x55001B), MP7_DATANUM(0x55001C), 0 } };
HuVecF lbl_1_data_1454 = { 0.0f, 70.0f, 0.0f };

void fn_1_AF7C(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M706_OBJDATA *data;
    for (list = lbl_1_bss_8A4, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_B068);
    lbl_1_bss_AA4 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_3D0; data->num != -1; data++) {
        fn_1_B0A8(objman, data);
    }
}

void fn_1_B064(void) { }

void fn_1_B068(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_B094;
}

void fn_1_B094(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_B0A8(OMOBJMAN *objman, M706_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M706_MOTDATA *mot;
    M706_PLAYER *player;
    s32 mdlId;
    M706_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 6, 0, data->func);
        fn_1_B300(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M706_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 6; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_615C(data->dataNum);
            }
            else {
                mdlId = Hu3DModelCreateData(data->dataNum);
            }
        }
        else {
            mdlId = -1;
        }
        obj->mdlId[0] = mdlId;
        mot = data->mot;
        if (mot != NULL) {
            for (j = 0; j < 6; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_6264(mdlId, motId);
                }
            }
        }
        if (data->pos != NULL) {
            player->pos = *data->pos;
        }
        work->basePos = player->pos;
        player->rot.y = data->rotY;
        if (mdlId >= 0) {
            Hu3DModelLayerSet(mdlId, data->layer);
            Hu3DModelAttrSet(mdlId, data->attr);
            switch (data->shadow) {
                case 1:
                    Hu3DModelShadowSet(mdlId);
                    break;
                case 2:
                    Hu3DModelShadowMapSet(mdlId);
                    break;
            }
        }
    }
}

void fn_1_B300(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_8A4, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_B354(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M706_OBJWORK *work;
    for (list = lbl_1_bss_8A4, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->data->kind == kind && work->no == no) {
                return obj;
            }
        }
    }
    return NULL;
}

static inline void M706MotionSet(OMOBJ *obj, s32 motNo)
{
    M706_PLAYER *player;
    M706_MOTDATA *mot;
    u32 attr;
    M706_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 6) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
        }
        else {
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            mdlId = obj->mdlId[0];
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_1AF0(4)) {
                Hu3DMotionSet(mdlId, motId);
                if (attr != 0) {
                    Hu3DModelAttrSet(mdlId, attr);
                }
            }
            else {
                Hu3DMotionShiftSet(mdlId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & 0x40000004) {
                Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            player->motNo = motNo;
        }
    }
}

void fn_1_B3DC(OMOBJ *obj, s32 motNo)
{
    M706_PLAYER *player;
    M706_MOTDATA *mot;
    u32 attr;
    M706_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 6) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
        }
        else {
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            mdlId = obj->mdlId[0];
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_1AF0(4)) {
                Hu3DMotionSet(mdlId, motId);
                if (attr != 0) {
                    Hu3DModelAttrSet(mdlId, attr);
                }
            }
            else {
                Hu3DMotionShiftSet(mdlId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & 0x40000004) {
                Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            player->motNo = motNo;
        }
    }
}

s32 fn_1_B53C(OMOBJ *obj)
{
    M706_PLAYER *player;
    s32 mdlId;
    M706_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (player->motNo == -1) {
        return 1;
    }
    if (Hu3DMotionEndCheck(mdlId) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_B5D0(OMOBJ *obj)
{
    s32 mdlId;
    M706_OBJWORK *work;
    M706_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_B6AC(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
{
    HSF_OBJECT *hsfObj = Hu3DModelObjPtrGet(mdlId, name);
    if (hsfObj != NULL) {
        if (pos != NULL) {
            pos->x = hsfObj->mesh.base.pos.x;
            pos->y = hsfObj->mesh.base.pos.y;
            pos->z = hsfObj->mesh.base.pos.z;
        }
        if (rot != NULL) {
            rot->x = hsfObj->mesh.base.rot.x;
            rot->y = hsfObj->mesh.base.rot.y;
            rot->z = hsfObj->mesh.base.rot.z;
        }
    }
}

void fn_1_B758(OMOBJ *obj) { }

void fn_1_B75C(OMOBJ *obj)
{
    s32 i;
    s32 mdlId;
    M706_PLAYER *player;
    M706_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    player->camBit = 0xFFFF;
    for (i = 0; i < 11; i++) {
        mdlId = fn_1_615C(lbl_1_data_530[i]);
        lbl_1_bss_878[i] = mdlId;
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_NOCULL);
        Hu3DModelAttrSet(mdlId, 0x40000002);
    }
    obj->objFunc = fn_1_BC58;
}

static inline s32 M706OnScreen(s16 bit, HuVecF *pos, HuVecF *camPos)
{
    HuVecF out;
    if (pos->z > 800.0 + camPos->z) {
        return 1;
    }
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return -1;
    }
    if (out.y > 480.0f) {
        return 1;
    }
    return 0;
}

s32 fn_1_B818(s32 bit, HuVecF *pos, HuVecF *camPos)
{
    HuVecF out;
    if (pos->z > 800.0 + camPos->z) {
        return 1;
    }
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return -1;
    }
    if (out.y > 480.0f) {
        return 1;
    }
    return 0;
}

static inline s32 M706OnScreenAny(s32 bit, HuVecF *pos, float dz)
{
    s32 a;
    s32 b;
    CAMLIB_CAM *cam;
    HuVecF tmp;
    cam = fn_1_3618(bit);
    if (cam != NULL) {
        tmp.x = pos->x;
        tmp.y = pos->y;
        tmp.z = pos->z + dz;
        a = M706OnScreen(bit, &tmp, &cam->pos);
        tmp.z = pos->z - dz;
        b = M706OnScreen(bit, &tmp, &cam->pos);
        if (a * b <= 0) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_B8D0(s32 bit, HuVecF *pos, float dz)
{
    s32 a;
    s32 b;
    CAMLIB_CAM *cam;
    HuVecF tmp;
    cam = fn_1_3618(bit);
    if (cam != NULL) {
        tmp.x = pos->x;
        tmp.y = pos->y;
        tmp.z = pos->z + dz;
        a = M706OnScreen(bit, &tmp, &cam->pos);
        tmp.z = pos->z - dz;
        b = M706OnScreen(bit, &tmp, &cam->pos);
        if (a * b <= 0) {
            return 1;
        }
    }
    return 0;
}

static inline u32 M706OnScreenBits(u32 bits, HuVecF *pos, float dz)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_35F0();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M706OnScreenAny(bit, pos, dz)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

u32 fn_1_BA70(u32 bits, HuVecF *pos, float dz)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_35F0();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M706OnScreenAny(bit, pos, dz)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

void fn_1_BC58(OMOBJ *obj)
{
    s32 i;
    M706_OBJWORK *work;
    M706_PLAYER *player;
    u32 bits;
    float half;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    switch (work->unk404) {
        case 0:
            if (MgSeqModeGet() == 5) {
                Hu3DModelAttrReset(lbl_1_bss_878[0], 0x40000002);
                HuAudFXPlay(0x509);
                work->unk404++;
            }
        case 1:
            if (!fn_1_1AF0(3)) {
                pos.x = 0.0f;
                for (i = 0; i < 11; i++) {
                    half = 0.5 * (lbl_1_data_55C[i] - lbl_1_data_55C[i + 1]);
                    pos.z = lbl_1_data_55C[i] - half;
                    pos.y = fn_1_D350(pos.z);
                    bits = M706OnScreenBits(player->camBit, &pos, 1000.0 + half);
                    Hu3DModelCameraSet(lbl_1_bss_878[i], bits);
                    if (bits == 0) {
                        Hu3DModelAttrSet(lbl_1_bss_878[i], HU3D_ATTR_DISPOFF);
                    }
                    else {
                        Hu3DModelAttrReset(lbl_1_bss_878[i], HU3D_ATTR_DISPOFF);
                    }
                }
            }
            else {
                for (i = 0; i < 11; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_878[i], HU3D_ATTR_DISPOFF);
                }
                work->unk404++;
            }
            break;
    }
}

void fn_1_C028(OMOBJ *obj)
{
    M706_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    if (work->no == 0) {
        fn_1_2480(mdlId, NULL, 1);
    }
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    obj->objFunc = fn_1_C0A0;
}

void fn_1_C0A0(OMOBJ *obj)
{
    M706_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    switch (work->unk404) {
        case 0:
            if (fn_1_1AF0(3)) {
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                if (work->no == 0) {
                    fn_1_3AF4(1, mdlId);
                }
                work->unk404++;
            }
            break;
    }
}

static inline void M706ObjPosGet(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
{
    HSF_OBJECT *hsfObj = Hu3DModelObjPtrGet(mdlId, name);
    if (hsfObj != NULL) {
        if (pos != NULL) {
            pos->x = hsfObj->mesh.base.pos.x;
            pos->y = hsfObj->mesh.base.pos.y;
            pos->z = hsfObj->mesh.base.pos.z;
        }
        if (rot != NULL) {
            rot->x = hsfObj->mesh.base.rot.x;
            rot->y = hsfObj->mesh.base.rot.y;
            rot->z = hsfObj->mesh.base.rot.z;
        }
    }
}

void fn_1_C134(OMOBJ *obj)
{
    static const M706_COLPOLYINIT colInit = { 1, 0x40, 4, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.5f };
    M706_LANE *lane;
    M706_COL *col;
    M706_COLSEG *seg;
    s32 i;
    s32 j;
    s32 k;
    s32 type;
    s32 n;
    s32 count;
    M706_OBJWORK *work;
    M706_COLSEG *src;
    s32 size;
    s32 lineMdl;
    s32 mdlId;
    float x;
    char name[16];
    HuVecF pos;
    work = obj->data;
    mdlId = obj->mdlId[0];
    count = 0;
    size = sizeof(M706_LANE) * 92;
    lane = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->unk4BC = lane;
    memset(lane, 0, size);
    for (i = 0; i < 23; i++) {
        sprintf(name, lbl_1_data_D98, i + 1);
        M706ObjPosGet(mdlId, name, &pos, NULL);
        x = -1050.0f;
        type = lbl_1_data_58C[i];
        for (j = 0; j < 4; j++) {
            lane->mdlId = lineMdl = fn_1_615C(lbl_1_data_5E8[type]);
            Hu3DModelLayerSet(lineMdl, 6);
            Hu3DModelPosSetV(lineMdl, &pos);
            lane->pos = pos;
            lane->pos.x = x;
            for (k = 0; k < 2; k++) {
                if (k == 0) {
                    col = &lane->col[0].col;
                    seg = lane->seg[0];
                    src = lbl_1_data_D78[type];
                }
                else {
                    col = &lane->col[1].col;
                    seg = lane->seg[1];
                    src = lbl_1_data_D88[type];
                }
                *(M706_COLPOLYINIT *)col = colInit;
                col->no += count;
                col->mask |= fn_1_1B5C(j);
                col->u.poly.seg = seg;
                memcpy(seg, src, sizeof(M706_COLSEG) * 5);
                for (n = 0; n < 5; n++, seg++) {
                    PSVECAdd(&seg->pos, &pos, &seg->pos);
                    if (!seg->valid) {
                        break;
                    }
                }
                fn_1_11CDC(col);
                count++;
            }
            pos.x += 700.0;
            x += 700.0;
            lane++;
        }
    }
    obj->objFunc = fn_1_C410;
}

void fn_1_C410(OMOBJ *obj)
{
    M706_LANE *lane;
    s32 i;
    M706_OBJWORK *work;
    u32 bits;
    work = obj->data;
    switch (work->unk404) {
        case 0:
            for (lane = work->unk4BC, i = 0; i < 92; i++, lane++) {
                bits = fn_1_1DA0(0xFFFF, &lane->pos, &lbl_1_data_D9C, 500.0f, 200.0f, 200.0f);
                Hu3DModelCameraSet(lane->mdlId, bits);
                if (bits == 0) {
                    Hu3DModelAttrSet(lane->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(lane->mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            if (fn_1_1AF0(3)) {
                for (lane = work->unk4BC, i = 0; i < 92; i++, lane++) {
                    Hu3DModelAttrSet(lane->mdlId, HU3D_ATTR_DISPOFF);
                }
                work->unk404++;
            }
            break;
    }
}

void fn_1_C534(OMOBJ *obj)
{
    static const M706_COLCYLINIT cylInit = { 3, 0x40, 5, 0, 10, NULL, NULL, NULL, 0, { 0.0f, 0.0f, 0.0f }, 82.5f, 0 };
    M706_POST *post;
    M706_COL *col;
    s32 j;
    s32 i;
    s32 count;
    M706_OBJWORK *work;
    s32 size;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    count = 0;
    size = sizeof(M706_POST) * 12;
    work->unk4BC = post = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(post, 0, size);
    for (i = 0; i < 3; i++) {
        pos = lbl_1_data_DA8[i];
        pos.y = fn_1_D350(pos.z);
        for (j = 0; j < 4; j++) {
            post->mdlId = mdlId = fn_1_615C(MP7_DATANUM(0x550011));
            Hu3DModelLayerSet(mdlId, 2);
            Hu3DModelPosSetV(mdlId, &pos);
            post->pos = pos;
            col = &post->col.col;
            *(M706_COLCYLINIT *)col = cylInit;
            col->no += count;
            col->mask |= fn_1_1B5C(j);
            col->u.cyl.center = post->pos;
            fn_1_11CDC(col);
            count++;
            pos.x += 700.0;
            post++;
        }
    }
    obj->objFunc = fn_1_C724;
}

void fn_1_C724(OMOBJ *obj)
{
    M706_POST *post;
    s32 i;
    M706_OBJWORK *work;
    u32 bits;
    work = obj->data;
    switch (work->unk404) {
        case 0:
            for (post = work->unk4BC, i = 0; i < 12; i++, post++) {
                bits = fn_1_1DA0(0xFFFF, &post->pos, &lbl_1_data_DCC, 200.0f, 150.0f, 200.0f);
                Hu3DModelCameraSet(post->mdlId, bits);
                if (bits == 0) {
                    Hu3DModelAttrSet(post->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(post->mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            if (fn_1_1AF0(3)) {
                for (post = work->unk4BC, i = 0; i < 12; i++, post++) {
                    Hu3DModelAttrSet(post->mdlId, HU3D_ATTR_DISPOFF);
                }
                work->unk404++;
            }
            break;
    }
}

void fn_1_C848(OMOBJ *obj)
{
    static const M706_COLPOLYINIT wallInit = { 1, 0x4F, 3, 0, 11, NULL, NULL, NULL, 0, 0, 0, 0, 0.0f, lbl_1_data_DD8 };
    static const M706_COLPOLYINIT lineInit = { 1, 0x40, 2, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.25f, lbl_1_data_FE8 };
    M706_COLINIT *col;
    s32 i;
    col = lbl_1_bss_3C8;
    memset(col, 0, sizeof(lbl_1_bss_3C8));
    *(M706_COLPOLYINIT *)col = wallInit;
    col->col.user = obj;
    fn_1_11CDC(&(col++)->col);
    for (i = 0; i < 4; i++) {
        *(M706_COLPOLYINIT *)col = lineInit;
        col->col.mask |= fn_1_1B5C(i);
        col->col.no += i;
        col->col.u.poly.seg = lbl_1_data_12E8[i];
        fn_1_11CDC(&(col++)->col);
    }
    obj->objFunc = fn_1_C964;
}

void fn_1_C964(OMOBJ *obj) { }

s32 fn_1_C968(void)
{
    s32 i;
    s32 total;
    s32 *num;
    s32 n;
    for (num = lbl_1_data_1388, n = 5, total = 0, i = 0; i < n; i++) {
        total += *num++;
    }
    return total;
}

static inline s32 M706FanNum(void)
{
    s32 i;
    s32 total;
    s32 *num;
    s32 n;
    for (num = lbl_1_data_1388, n = 5, total = 0, i = 0; i < n; i++) {
        total += *num++;
    }
    return total;
}

void fn_1_C9C8(OMOBJ *obj)
{
    M706_FAN *fan;
    M706_MDLDATA *mdl;
    M706_SHADOW *shadow;
    s32 g;
    M706_PLAYER *player;
    s32 j;
    M706_OBJWORK *work;
    HuVecF *line;
    s32 size;
    s32 num;
    s32 *kind;
    HuVecF *end;
    s32 groupNum;
    s32 count;
    s32 k;
    s32 motId;
    float rotY;
    work = obj->data;
    player = &work->player;
    groupNum = 5;
    player->camBit = 1;
    count = M706FanNum();
    size = count * sizeof(M706_FAN);
    work->unk4BC = fan = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(fan, 0, size);
    for (g = 0; g < groupNum; g++) {
        num = lbl_1_data_1388[g];
        kind = lbl_1_data_1374[g];
        line = lbl_1_data_1414[g];
        end = &line[1];
        rotY = lbl_1_data_1428[g];
        for (j = 0; j < num; j++) {
            k = *kind++;
            mdl = &lbl_1_data_143C[k];
            fn_1_6848(line, end, (float)j / (num - 1), &fan->pos);
            fan->rotY = rotY;
            if (mdl->shared) {
                fan->mdlId = fn_1_615C(mdl->dataNum);
            }
            else {
                fan->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(mdl->dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            motId = fn_1_6264(fan->mdlId, mdl->motData);
            Hu3DMotionSet(fan->mdlId, motId);
            Hu3DMotionTimeSet(fan->mdlId, (1.0 / 65536.0) * (float)(s32)(frand() & 0xFFFF) * (Hu3DMotionMaxTimeGet(fan->mdlId) - 1.0));
            Hu3DModelPosSetV(fan->mdlId, &fan->pos);
            Hu3DModelRotSet(fan->mdlId, 0.0f, fan->rotY, 0.0f);
            Hu3DModelAttrSet(fan->mdlId, 0x40000002);
            Hu3DModelAttrSet(fan->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(fan->mdlId, player->camBit);
            shadow = &fan->shadow;
            shadow->active = 0;
            shadow->radius = 50.0f;
            shadow->pos = &fan->pos;
            fan->pos.y += 3.0;
            fn_1_F890(shadow);
            fan++;
        }
    }
    obj->objFunc = fn_1_CD3C;
}

void fn_1_CD3C(OMOBJ *obj)
{
    M706_FAN *fan;
    M706_OBJWORK *work;
    s32 i;
    s32 num;
    M706_PLAYER *player;
    work = obj->data;
    player = &work->player;
    switch (work->unk404) {
        case 0:
            if (fn_1_1AF0(3)) {
                num = M706FanNum();
                for (fan = work->unk4BC, i = 0; i < num; i++, fan++) {
                    Hu3DModelAttrReset(fan->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(fan->mdlId, 0x40000002);
                    Hu3DModelAttrSet(fan->mdlId, 0x40000001);
                    fan->shadow.active = 1;
                }
                work->unk404++;
            }
            break;
    }
}

void fn_1_CE34(OMOBJ *obj)
{
    static const HuVecF startPos[2] = { { -1750.0f, 30.0f, -2000.0f }, { 1750.0f, 30.0f, -12000.0f } };
    M706_PLAYER *player;
    M706_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->camBit = 0xFFFF;
    player->pos = startPos[work->no];
    player->rot.y = 180.0f;
    player->col.u.actor.radius = 40.0f;
    M706MotionSet(obj, 1);
    player->subMdlId = fn_1_615C(MP7_DATANUM(0x550018));
    Hu3DModelLayerSet(player->subMdlId, 2);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(player->subMdlId, HU3D_ATTR_DISPOFF);
    obj->objFunc = fn_1_D020;
}

void fn_1_D020(OMOBJ *obj)
{
    M706_PLAYER *player;
    M706_OBJWORK *work;
    s32 mdlId;
    float speed;
    float angle;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    speed = 40.0f / 3.0f;
    switch (work->unk404) {
        case 0:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->unk404++;
        case 1:
            if (fn_1_1AF0(3)) {
                work->unk404++;
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(player->subMdlId, HU3D_ATTR_DISPOFF);
                break;
            }
            angle = player->rot.y;
            player->vel.x = speed * HuSin(angle);
            player->vel.z = speed * HuCos(angle);
            PSVECAdd(&player->pos, &player->vel, &player->pos);
            fn_1_D188(obj);
            break;
    }
}

static inline void M706ObjUpdate(OMOBJ *obj)
{
    s32 mdlId;
    M706_OBJWORK *work;
    M706_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_D188(OMOBJ *obj)
{
    M706_PLAYER *player;
    M706_OBJWORK *work;
    s32 mdlId;
    u32 bits;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    bits = fn_1_1DA0(player->camBit, &player->pos, &lbl_1_data_1454, 200.0f, 200.0f, 200.0f);
    Hu3DModelCameraSet(mdlId, bits);
    Hu3DModelCameraSet(player->subMdlId, bits);
    if (bits == 0) {
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(player->subMdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(player->subMdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelPosSetV(player->subMdlId, &player->pos);
    Hu3DModelRotSetV(player->subMdlId, &player->rot);
    fn_1_F920(work->no + 4, &player->pos, 180.0f, 1.0f);
    fn_1_A7BC(player);
    M706ObjUpdate(obj);
}

float fn_1_D350(float z)
{
    M706_COLSEG *seg;
    float y0;
    float z0;
    float y1;
    float z1;
    seg = lbl_1_data_DD8;
    if (!seg->valid) {
        return seg->pos.y;
    }
    for (; seg[1].valid; seg++) {
        if (seg[1].pos.z < z) {
            break;
        }
    }
    y0 = seg->pos.y;
    z0 = seg->pos.z;
    if (z0 <= z) {
        return y0;
    }
    seg++;
    y1 = seg->pos.y;
    z1 = seg->pos.z;
    return y0 + (y1 - y0) * ((z - z0) / (z1 - z0));
}

static inline OMOBJ *M706ObjFind(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M706_OBJWORK *work;
    for (list = lbl_1_bss_8A4, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->data->kind == kind && work->no == no) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_D41C(float z, float dist, HuVecF *out)
{
    static const float laneX[4] = { 40.0f, -40.0f, 70.0f, -70.0f };
    OMOBJ *obj;
    M706_LANE *lane;
    s32 i;
    M706_POST *post;
    s32 j;
    M706_OBJWORK *work;
    M706_OBJWORK *work2;
    float laneZ;
    float z1;
    float z2;
    float x1;
    float x2;
    x1 = 0.0f;
    z1 = -40000.0f;
    x2 = 0.0f;
    z2 = -40000.0f;
    obj = M706ObjFind(2, 0);
    if (obj != NULL) {
        work = obj->data;
        for (lane = work->unk4BC, i = 0; i < 23; i++, lane += 4) {
            laneZ = lane->pos.z;
            if (laneZ > z1 && laneZ < z && laneZ > z - dist) {
                x1 = laneX[lbl_1_data_58C[i]];
                z1 = laneZ;
            }
        }
    }
    obj = M706ObjFind(3, 0);
    if (obj != NULL) {
        work2 = obj->data;
        for (post = work2->unk4BC, j = 0; j < 3; j++, post += 4) {
            laneZ = post->pos.z;
            if (laneZ > z2 && laneZ < z && laneZ > z - dist) {
                x2 = -200.0f;
                z2 = laneZ;
            }
        }
    }
    if (z1 >= z2) {
        out->x = x1;
        out->y = 0.0f;
        out->z = z1;
    }
    else {
        out->x = x2;
        out->y = 0.0f;
        out->z = z2;
    }
}
