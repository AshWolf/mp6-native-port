#ifndef _REL_M706DLL_H
#define _REL_M706DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"

/* Random value in [0, 1) and in [-1, 1) */
#define M706_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M706_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

#include "game/mg/colman.h"
#include "REL/camlib.h"

/* math.h pieces for files that include REL/nomath.h */
#ifdef _REL_NOMATH_H
extern int __float_nan[];
extern int __float_huge[];

static inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

static inline int __fpclassifyf(float x)
{
    switch ((*(s32 *)&x) & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 1;
            }
            else {
                return 2;
            }
        case 0:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 5;
            }
            else {
                return 3;
            }
    }
    return 4;
}

static inline float atan2f(float y, float x)
{
    return (float)atan2(y, x);
}

#endif

#define M706_ISNAN(x) (__fpclassifyf(x) == 1)
#define M706_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M706ColBody_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    u8 pad24[0xC];
    u32 attr;
    u8 pad34[0x1C];
    s16 pointNum;
    COLBODY_POINT point[5];
} M706_COLBODY;

typedef struct M706ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M706_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M706_COLPARAM;

typedef struct M706ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M706_COLSEG;

typedef struct M706Col_s M706_COL;
typedef void (*M706_COLHOOK)(M706_COL *col, M706_COL *other);

struct M706Col_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    union {
        struct {
            M706_COLHOOK hook;
            HuVecF *pos;
            HuVecF *vel;
            HuVecF oldPos;
            HuVecF oldVel;
            float radius;
            float unk4C;
            float height;
            float weight;
            s32 unk58;
            s32 unk5C;
            s32 colOn;
            s32 colNo;
            M706_COLPARAM param;
            void *ground;
            void *oldGround;
            u16 meshNo;
            HuVecF colOfs;
            HuVecF normal;
            u32 attr;
        } actor;
        struct {
            HuVecF center;
            float radius;
            s32 inside;
        } cyl;
        struct {
            s32 axis;
            s32 init;
            s32 closed;
            float unk30;
            M706_COLSEG *seg;
            s32 segNum;
            HuVecF unk3C;
            HuVecF unk48;
            HuVecF unk54;
        } poly;
        struct {
            s32 mdlNo;
            u32 mask;
            s32 mdlId;
        } map;
    } u;
};

typedef struct M706ColWork_s {
    M706_COL *actor[20];
    M706_COL *obj[300];
} M706_COLWORK;

typedef struct M706PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8; /* 0x8 */
    float unkC; /* 0xC */
    float unk10; /* 0x10 */
    float grav; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    s32 motIdle; /* 0x20 */
    s32 mot[9]; /* 0x24 */
    s32 charParam; /* 0x48 */
} M706_PLAYERPARAM;

typedef struct M706SubCol_s {
    M706_COL col;
    u8 pad[0x200 - sizeof(M706_COL)];
} M706_SUBCOL;

typedef struct M706Player_s {
    M706_COL col; /* 0x0 */
    u8 padCol[0x200 - sizeof(M706_COL)];
    M706_SUBCOL subCol[2]; /* 0xF0 */
    u32 no; /* 0x2D0 */
    u32 side; /* 0x2D4 */
    u32 idx; /* 0x2D8 */
    s32 fc; /* 0x2DC */
    u32 camBit; /* 0x2E0 */
    HuVecF pos; /* 0x2E4 */
    HuVecF vel; /* 0x2F0 */
    HuVecF rot; /* 0x2FC */
    u32 btnDown; /* 0x308 */
    u32 btn; /* 0x30C */
    float stickAngle; /* 0x310 */
    float stickMag; /* 0x314 */
    s32 motNo; /* 0x318 */
    s32 motTime; /* 0x31C */
    s32 motReq; /* 0x320 */
    float motSpeed; /* 0x324 */
    s32 mode; /* 0x328 */
    s32 time; /* 0x32C */
    HuVecF startPos; /* 0x330 */
    s32 com; /* 0x33C */
    u32 comDif; /* 0x340 */
    s32 comMode; /* 0x344 */
    s32 comTime; /* 0x348 */
    float comAngle; /* 0x34C */
    s32 motWait; /* 0x350 */
    s32 unk354; /* 0x354 */
    s32 unk358; /* 0x358 */
    s32 unk35C; /* 0x35C */
    s32 unk360; /* 0x360 */
    HuVecF subPos[2]; /* 0x364 */
    s32 subMdlId; /* 0x37C */
    s32 mdlId2; /* 0x380 */
    u32 motAttr; /* 0x384 */
    s32 unk388; /* 0x388 */
    s32 unk38C; /* 0x38C */
    s32 unk390; /* 0x390 */
    s32 unk394; /* 0x394 */
    float unk398; /* 0x398 */
    M706_PLAYERPARAM param; /* 0x39C */
} M706_PLAYER;

typedef struct M706PlayerWork_s {
    M706_PLAYER player;
    s32 playerNo; /* 0x3E8 */
    s32 charNo; /* 0x3EC */
    s32 mode; /* 0x3F0 */
    s32 unk3F4; /* 0x3F4 */
    s32 unk3F8; /* 0x3F8 */
    s32 unk3FC; /* 0x3FC */
} M706_PLAYERWORK;

typedef struct M706CharParam_s {
    s32 charNo;
    s32 value;
} M706_CHARPARAM;

typedef struct M706MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M706_MOTDATA;

typedef struct M706ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M706_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M706_OBJDATA;

typedef struct M706Shadow_s {
    s32 active; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M706_SHADOW;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M706ColInit_s {
    M706_COL col;
    u8 pad[0x18];
} M706_COLINIT;

typedef struct M706ObjWork_s {
    M706_PLAYER player;
    M706_OBJDATA *data; /* 0x3E8 */
    s32 no; /* 0x3EC */
    s32 time; /* 0x3F0 */
    HuVecF basePos; /* 0x3F4 */
    s32 unk400;
    s32 unk404;
    u8 unk408[0x4BC - 0x408];
    void *unk4BC; /* 0x4BC */
} M706_OBJWORK;

typedef struct M706Item_s {
    s32 kind; /* 0x0 */
    s32 mode; /* 0x4 */
    s32 timer; /* 0x8 */
    s32 timer2; /* 0xC */
    float t; /* 0x10 */
    s32 owner; /* 0x14 */
    s32 disp; /* 0x18 */
    s32 hit; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float scale; /* 0x38 */
    HuVecF startPos; /* 0x3C */
    HuVecF endPos; /* 0x48 */
    s32 mdlId; /* 0x54 */
    M706_COL col; /* 0x58 */
    u8 pad130[0x18];
} M706_ITEM;


/* b.c */

/* f.c (colman) */



#include "game/mg/score.h"

typedef struct M706ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M706_SCOREPLAYER;

typedef struct M706ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M706_SCOREBTN;

typedef struct M706ScoreWork_s {
    s32 mode;
    M706_SCOREPLAYER player[4];
    s32 unk84;
    M706_SCOREBTN btn[4];
} M706_SCOREWORK;

void fn_1_FF70(OMOBJMAN *objman);
void fn_1_FFF8(void);
void fn_1_FFFC(OMOBJ *obj);
void fn_1_10038(OMOBJ *obj);
void fn_1_101F0(OMOBJ *obj);
s32 fn_1_10A0C(M706_COL *a, M706_COL *b);
s32 fn_1_10E14(M706_COL *a, M706_COL *b);
s32 fn_1_110F4(M706_COL *a, M706_COL *b);
s32 fn_1_112CC(M706_COL *a, M706_COL *b);
void fn_1_11980(M706_COL *col);
void fn_1_11B58(M706_COLBODY *body, void *user);
s32 fn_1_11C64(M706_COL *col);
s32 fn_1_11CDC(M706_COL *col);
void fn_1_11D54(s32 no);
M706_COL *fn_1_11DB8(s32 no);
M706_COL *fn_1_11E28(u32 id, s32 no);
/* b.c */
void fn_1_6848(HuVecF *a, HuVecF *b, float t, HuVecF *out);

#endif
