#ifndef M710DLL_H
#define M710DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/score.h"

typedef struct M710_PARTICLE_s {
    HU3D_MODELID mdlId;
    s16 num;
    void *work;
    s16 unk8;
    s16 unkA;
    float unkC;
    float unk10;
    s32 unk14;
} M710_PARTICLE;

typedef struct M710_PLAYER_s {
    s32 unk0;
    s32 charNo;
    s32 grpNo;
    s32 padNo;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId[9];
    HU3D_MOTIONID motNo;
    s16 unk26;
    HuVecF pos;
    HuVecF unk34;
    HuVecF rot;
    HuVecF unk4C;
    HuVecF unk58;
    HuVecF unk64;
    HuVecF unk70;
    u8 unk7C;
    s16 unk7E;
    s16 unk80;
    HU3D_MODELID unk82;
    HU3D_MODELID unk84;
    s16 unk86;
    s32 score;
    s16 scoreBox;
    s16 unk8E;
    MGSCORE *scoreP;
    s32 com;
    s32 comDif;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    HuVecF unkA4;
    s16 unkB0;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 mode;
} M710_PLAYER;

typedef struct M710_GAME_s {
    s32 mode;
    s32 unk4;
    s16 time;
    s16 maxTime;
    s16 unkC;
    s16 unkE;
    s32 state;
} M710_GAME;

typedef struct M710_STAGE_s {
    HU3D_MODELID mdlId[4];
    s16 time;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} M710_STAGE;

typedef struct M710_RUMBLE_s {
    s16 time;
    s16 wait;
    s16 num;
} M710_RUMBLE;

typedef struct M710_ITEM_s {
    HU3D_MODELID mdlId[3];
    HuVecF pos;
    s16 time;
    s16 maxTime;
    s32 state;
} M710_ITEM;

typedef struct M710_PROP_s {
    M710_ITEM item[10];
    HU3D_MODELID mdlId;
} M710_PROP;

typedef struct M710_HOOKDATA_s {
    HuVecF pos[10];
    float dist[10][10];
} M710_HOOKDATA;

typedef struct M710_SE_s {
    s32 num;
    float x[3];
    float z[3];
    s32 seId;
} M710_SE;

extern M710_PARTICLE lbl_1_bss_9B0;
extern M710_SE lbl_1_bss_5C[4];
extern OMOBJMAN *lbl_1_bss_F8;
extern OMOBJ *lbl_1_bss_F4;
extern OMOBJ *lbl_1_bss_E0[4];
extern OMOBJ *lbl_1_bss_9D0;
extern OMOBJ *lbl_1_bss_9C8;
extern s32 lbl_1_bss_58;
extern s32 lbl_1_bss_4;
extern HuVecF lbl_1_data_3BC;
extern OMOBJ *lbl_1_bss_A54;
extern s16 lbl_1_bss_9D8;
extern M710_HOOKDATA lbl_1_data_5A8;
extern s16 lbl_1_data_7B0;
extern HuVecF lbl_1_bss_9DC[10];
extern OMOBJ *lbl_1_bss_100;
extern HuVecF lbl_1_bss_104[185];

#define M710SeAdd(se, posX, posZ)               \
    if ((se)->num < 3) {                          \
        (se)->x[(se)->num] = (posX);              \
        (se)->z[(se)->num] = (posZ);              \
        (se)->num++;                              \
    }

void fn_1_5FAC(void);

void fn_1_601C(void);
void fn_1_61FC(void);
void fn_1_6240(s32 parManId, s16 time);
void fn_1_63E4(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);

void fn_1_6634(OMOBJ *obj);
void fn_1_681C(OMOBJ *obj);
void fn_1_6E4C(void);
void fn_1_6EBC(OMOBJ *obj);
void fn_1_72FC(OMOBJ *obj);
void fn_1_7544(OMOBJ *obj);
void fn_1_7F08(void);
void fn_1_7108(OMOBJ *obj);
void fn_1_728C(void);

#endif
