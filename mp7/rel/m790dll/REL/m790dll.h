#ifndef REL_M790DLL_H
#define REL_M790DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"

typedef struct M790_EFF_s M790_EFF;
typedef struct M790_THROW_s M790_THROW;
typedef struct M790_JUGEM_s M790_JUGEM;
typedef struct M790_ITEM_s M790_ITEM;
typedef struct M790_PL_s M790_PL;
typedef struct M790_CAM_s M790_CAM;
typedef struct M790_MAP_s M790_MAP;
typedef struct M790_COLWORK_s M790_COLWORK;
typedef struct M790_WORK_s M790_WORK;
typedef void (*M790_THROWFUNC)(struct M790_THROW_s *thr);
typedef void (*M790_JUGEMFUNC)(struct M790_JUGEM_s *jugem, s32 no);
typedef void (*M790_ITEMFUNC)(struct M790_ITEM_s *item, s32 no);
typedef void (*M790_PLFUNC)(struct M790_PL_s *pl);
typedef void (*M790_CAMFUNC)(s32 no);
typedef s32 (*M790_COMFUNC)(struct M790_PL_s *pl);

typedef struct M790_MOTDATA_s {
    u32 dataNum; // 0x0
    u32 attr; // 0x4
} M790_MOTDATA; // size 0x8

typedef struct M790_GOAL_s {
    char *name; // 0x0
    HuVecF pos; // 0x4
} M790_GOAL; // size 0x10

struct M790_EFF_s {
    s16 unk0; // 0x0
    s16 unk2; // 0x2
    s16 mdlId; // 0x4
    s16 unk6; // 0x6
    s32 camBit; // 0x8
    u8 unkC[0x8]; // 0xC
    ANIMDATA *anim; // 0x14
    HuVecF pos; // 0x18
    HuVecF rot; // 0x24
}; // M790_EFF size 0x30

struct M790_THROW_s {
    s32 camBit; // 0x0
    s32 unk4; // 0x4
    s32 mode; // 0x8
    s16 hookMdl; // 0xC
    s16 mdlId; // 0xE
    s16 shadowMdl; // 0x10
    float time; // 0x14
    float vy; // 0x18
    HuVecF pos; // 0x1C
    HuVecF rot; // 0x28
    HuVecF dir; // 0x34
    HuVecF goal; // 0x40
    HuVecF scale; // 0x4C
    M790_THROWFUNC func; // 0x58
    M790_EFF *lite; // 0x5C
    M790_EFF *eff60; // 0x60
}; // M790_THROW size 0x64

struct M790_JUGEM_s {
    s16 camBit; // 0x0
    s16 unk2; // 0x2
    s16 mode; // 0x4
    s16 mdlId; // 0x6
    s16 unk8; // 0x8
    s16 motId; // 0xA
    HuVecF pos; // 0xC
    HuVecF hookPos; // 0x18
    HuVecF target; // 0x24
    HuVecF vel; // 0x30
    HuVecF rot; // 0x3C
    float time; // 0x48
    M790_JUGEMFUNC func; // 0x4C
    M790_MOTDATA *motData; // 0x50
    M790_EFF *mark; // 0x54
}; // M790_JUGEM size 0x58

struct M790_ITEM_s {
    s32 mode; // 0x0
    s16 camBit; // 0x4
    s16 mdlId; // 0x6
    s16 shadowMdl; // 0x8
    s16 mot[4]; // 0xA
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    u8 unk2C[0xC]; // 0x2C
    M790_ITEMFUNC func; // 0x38
    float time; // 0x3C
    M790_MOTDATA *motData; // 0x40
}; // M790_ITEM size 0x44

struct M790_PL_s {
    s32 mode; // 0x0
    s32 camBit; // 0x4
    s32 no; // 0x8
    s32 partner; // 0xC
    s32 goalNo; // 0x10
    s32 side; // 0x14
    s32 done; // 0x18
    s32 comStop; // 0x1C
    s16 unk20; // 0x20
    s16 active; // 0x22
    s16 mdlId; // 0x24
    s16 shadowMdl; // 0x26
    s16 camNo; // 0x28
    s16 padNo; // 0x2A
    s16 charNo; // 0x2C
    s16 type; // 0x2E
    s16 comDif; // 0x30
    s16 no2; // 0x32
    s16 subStk; // 0x34
    s16 unk36; // 0x36
    s16 mot[13]; // 0x38
    float unk54; // 0x54
    float unk58; // 0x58
    float oldStkX; // 0x5C
    float oldStkY; // 0x60
    float vy; // 0x64
    float timer; // 0x68
    float fallTime; // 0x6C
    float comTime; // 0x70
    HuVecF pos; // 0x74
    HuVecF goalPos; // 0x80
    HuVecF oldPos; // 0x8C
    HuVecF rot; // 0x98
    u32 *ground; // 0xA4
    M790_PLFUNC func; // 0xA8
    M790_EFF *unkAC; // 0xAC
    M790_EFF *mark; // 0xB0
}; // M790_PL size 0xB4

struct M790_CAM_s {
    s32 bit; // 0x0
    s16 mode; // 0x4
    s16 unk6; // 0x6
    float vw; // 0x8
    float vh; // 0xC
    float unk10; // 0x10
    float fov; // 0x14
    float time; // 0x18
    float vx; // 0x1C
    float vy; // 0x20
    HuVecF pos; // 0x24
    HuVecF up; // 0x30
    HuVecF target; // 0x3C
    HuVecF unk48; // 0x48
    HuVecF vel; // 0x54
    u8 unk60[0xC]; // 0x60
    M790_CAMFUNC func; // 0x6C
}; // M790_CAM size 0x70

struct M790_MAP_s {
    s16 mdl[9]; // 0x0
    u8 unk12[0x2]; // 0x12
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    u8 unk2C[0x4]; // 0x2C
}; // M790_MAP size 0x30

typedef COLBODY_PARAM M790_COLPARAM; // size 0x30

typedef struct M790_COLENT_s {
    s32 unk0; // 0x0
    s32 actorNo; // 0x4
    M790_COLPARAM param; // 0x8
    COL_ATTRPARAM attrParam; // 0x38
    COLBODY *body; // 0x4C
    HuVecF *pos; // 0x50
    HuVecF *rot; // 0x54
    s32 unk58; // 0x58
} M790_COLENT; // size 0x5C

typedef struct M790_COLMDL_s {
    s16 mdlId; // 0x0
    u8 unk2[0xC]; // 0x2
    s16 colNo; // 0xE
    u8 unk10[0x4]; // 0x10
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    u8 unk2C[0x4]; // 0x2C
} M790_COLMDL; // size 0x30

struct M790_COLWORK_s {
    M790_COLENT ent[8]; // 0x0
    M790_COLMDL mdl[2]; // 0x2E0
}; // M790_COLWORK size 0x340

struct M790_WORK_s {
    s16 streamNo; // 0x0
    u8 unk2[0x6]; // 0x2
    s32 unk8; // 0x8
    float time; // 0xC
    M790_MAP *map; // 0x10
    M790_THROW *throwA[4]; // 0x14
    M790_THROW *throwB[4]; // 0x24
    M790_THROW *hook[4]; // 0x34
    M790_JUGEM *jugem[4]; // 0x44
    M790_ITEM *item[4]; // 0x54
    M790_PL *pl[8]; // 0x64
    M790_CAM *cam[4]; // 0x84
    M790_COLWORK *col; // 0x94
    s32 unk98; // 0x98
    OMOBJMAN *objman; // 0x9C
}; // M790_WORK size 0xA0

void fn_800821B0(void);

#define M790_PARTNER(p) (lbl_1_bss_28->pl[(p)->partner])

extern HuVecF lbl_1_data_0;
extern s32 lbl_1_data_C;
extern M790_GOAL lbl_1_data_3A4[51];
extern OMOBJ *lbl_1_bss_0;
extern OMOBJ *lbl_1_bss_4;
extern OMOBJ *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_10;
extern OMOBJ *lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_24;
extern M790_WORK *lbl_1_bss_28;

void fn_1_230(s16 mode, s16 frameNo);
void fn_1_264(s16 mode, s16 frameNo);
void fn_1_3AC(s16 mode, s16 frameNo);
void fn_1_424(s16 mode, s16 frameNo);
void fn_1_49C(s16 mode, s16 frameNo);
void fn_1_598(s16 mode, s16 frameNo);
void fn_1_704(s16 mode, s16 frameNo);
void fn_1_770(s16 mode, s16 frameNo);
void fn_1_7DC(s16 mode, s16 frameNo);
void fn_1_A24(void);
void fn_1_A68(void);
void fn_1_FC4(OMOBJ *obj);
void fn_1_11A4(OMOBJ *obj);
void fn_1_124C(s32 no);
void fn_1_1538(s32 no);
void fn_1_1680(s32 no);
void fn_1_192C(s32 no);
void fn_1_1DE0(s32 no);
void fn_1_2014(s32 no);
void fn_1_2248(s32 bit, HuVecF *pos, HuVecF *up, HuVecF *target);
void fn_1_22BC(void);
void fn_1_2380(void);
void fn_1_279C(void);
void fn_1_29C4(OMOBJ *obj);
void fn_1_2C70(OMOBJ *obj);
void fn_1_2D50(void);
void fn_1_2E38(M790_PL *pl);
void fn_1_2FB4(void);
void fn_1_31C8(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_39A0(void);
void fn_1_3F18(M790_PL *pl);
void fn_1_4948(M790_PL *pl);
void fn_1_4A30(M790_PL *pl);
void fn_1_4F8C(M790_PL *pl);
void fn_1_4F90(M790_PL *pl);
void fn_1_5380(OMOBJ *obj);
void fn_1_5448(M790_PL *pl);
void fn_1_5A98(M790_PL *pl);
void fn_1_7860(M790_PL *pl);
void fn_1_7C14(M790_PL *pl);
void fn_1_8AFC(M790_PL *pl);
void fn_1_8B38(M790_PL *pl);
void fn_1_985C(void);
void fn_1_9C38(M790_PL *pl);
void fn_1_A178(M790_PL *pl);
s32 fn_1_A480(M790_PL *pl);
s32 fn_1_A658(M790_PL *pl);
s32 fn_1_A818(M790_PL *pl);
s32 fn_1_A9D8(M790_PL *pl);
void fn_1_AB88(void);
void fn_1_AE24(OMOBJ *obj);
void fn_1_AEB4(M790_JUGEM *jugem, s32 no);
void fn_1_B864(void);
void fn_1_BABC(OMOBJ *obj);
void fn_1_BB4C(M790_ITEM *item, s32 no);
void fn_1_BD74(void);
M790_EFF *fn_1_BDA0(s32 no);
void fn_1_BEF4(M790_JUGEM *jugem);
void fn_1_BFE0(M790_PL *pl);
void fn_1_C0A0(s32 camNo);
void fn_1_C14C(M790_PL *pl);
M790_EFF *fn_1_C1DC(s32 no);
void fn_1_C354(s32 no);
void fn_1_C45C(s32 no);
M790_EFF *fn_1_C510(s32 no);
void fn_1_C65C(s32 camNo);
M790_EFF *fn_1_C6E0(s32 no);
void fn_1_C838(s32 camNo);
M790_EFF *fn_1_C8CC(s32 no);
void fn_1_CA44(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_CF28(void);
void fn_1_CFAC(OMOBJ *obj);
void fn_1_D1CC(void);
void fn_1_D4E4(M790_THROW *thr);
void fn_1_D718(M790_THROW *thr);
void fn_1_D8EC(M790_THROW *thr);
void fn_1_DB88(M790_THROW *thr);
void fn_1_DCD0(void);
void fn_1_E1C0(M790_THROW *thr);
void fn_1_E39C(M790_THROW *thr);
void fn_1_E588(M790_THROW *thr);
void fn_1_E6D0(void);
float fn_1_E8C0(float a, float b, float c);
#endif
