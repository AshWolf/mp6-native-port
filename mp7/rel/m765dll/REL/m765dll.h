#ifndef M765DLL_H
#define M765DLL_H

#include "math.h"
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
#include "game/mg/timer.h"

typedef struct M765_PLAYER_s M765_PLAYER;
typedef struct M765_WORK_s M765_WORK;
typedef struct M765_EFFECT_s M765_EFFECT;
typedef struct M765_STAGE_s M765_STAGE;
typedef struct M765_CAMERA_s M765_CAMERA;

typedef struct M765_EFFWORK_s {
    u32 flag; // 0x0
    GXColor color; // 0x4
    GXColor colorEnd; // 0x8
    HuVecF vel; // 0xC
    HuVecF decay; // 0x18
    float gravity; // 0x24
    float unk28; // 0x28
    float scaleSpeed; // 0x2C
    float alphaSpeed; // 0x30
    float colorSpeed; // 0x34
    s16 no; // 0x38
} M765_EFFWORK; // size 0x3C

typedef struct M765_PAD_s {
    M765_PLAYER *player; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    s16 mode; // 0xA
    s16 subMode; // 0xC
    u8 unkE[0x2];
    s32 time; // 0x10
    s32 time2; // 0x14
    s16 wait; // 0x18
    s16 nextRail; // 0x1A
    float target; // 0x1C
    HuVecF goal; // 0x20
    s32 flag; // 0x2C
    s32 near; // 0x30
    float dirX; // 0x34
    float dirZ; // 0x38
    s32 stkX; // 0x3C
    s32 stkY; // 0x40
    s32 btn; // 0x44
    s32 btnDown; // 0x48
} M765_PAD; // size 0x4C

struct M765_PLAYER_s {
    M765_WORK *work; // 0x0
    s16 mode; // 0x4
    s16 subMode; // 0x6
    s32 modeTime; // 0x8
    s32 time; // 0xC
    struct MgPlayer_s *mgPlayer; // 0x10
    s16 no; // 0x14
    u8 unk16[0x2];
    s32 charNo; // 0x18
    s16 mdlId; // 0x1C
    s16 motId[12]; // 0x1E
    u8 unk36[0x2];
    HuVecF *pos; // 0x38
    HuVecF *rot; // 0x3C
    float unk40; // 0x40
    s16 motNoNext; // 0x44
    s16 motNo; // 0x46
    s32 motLoop; // 0x48
    float velY; // 0x4C
    HuVecF vel; // 0x50
    s32 unk5C; // 0x5C
    HuVecF *unk60; // 0x60
    float *unk64; // 0x64
    M765_PLAYER *nearest; // 0x68
    float nearDist; // 0x6C
    s16 unk70; // 0x70
    s16 unk72; // 0x72
    s32 unk74; // 0x74
    s32 unk78; // 0x78
    s32 unk7C; // 0x7C
    u8 unk80[0x8];
    s32 unk88; // 0x88
    s32 unk8C; // 0x8C
    s32 unk90; // 0x90
    u8 unk94[0x44];
    HuVecF unkD8; // 0xD8
}; // M765_PLAYER size 0xE4

typedef struct M765_CPU_s {
    M765_EFFECT *effect; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    u8 unkC[0x4];
    s32 time2; // 0x10
    s16 no; // 0x14
    s16 unk16; // 0x16
    char name[0x10]; // 0x18
    s16 mdlId0; // 0x28
    s16 mdlId1; // 0x2A
    s16 mdlId2; // 0x2C
    u8 unk2E[0x2];
    float unk30; // 0x30
    HuVecF pos; // 0x34
    HuVecF prevPos; // 0x40
    float speed; // 0x4C
    s16 dir; // 0x50
    u8 unk52[0x2];
    M765_PLAYER *target; // 0x54
    HuVecF pos58; // 0x58
    s16 mdlId3; // 0x64
    u8 unk66[0x2];
    HuVecF pos2; // 0x68
    HuVecF pos2Prev; // 0x74
    s32 active; // 0x80
    float hitY; // 0x84
    s16 dispCnt; // 0x88
    u8 unk8A[0x2];
    s32 unk8C; // 0x8C
} M765_CPU; // size 0x90

typedef struct M765_RAIL_s {
    s32 active; // 0x0
    s16 mdlId; // 0x4
    s16 linkMdlId; // 0x6
    HuVecF pos; // 0x8
    HuVecF rot; // 0x14
    s16 next[2]; // 0x20
} M765_RAIL; // size 0x24

typedef struct M765_OBJECT_s {
    struct M765_EFFECT_s *effect; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s32 active; // 0xC
    s16 no; // 0x10
    s16 mdlId; // 0x12
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    HuVecF vel; // 0x2C
    struct M765_CPU_s *cpu; // 0x38
    MGACTOR *col; // 0x3C
    s16 no2; // 0x40
    u8 unk42[0x2];
} M765_OBJECT; // size 0x44

struct M765_EFFECT_s {
    M765_WORK *work; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s32 unkC; // 0xC
    s16 mdlId10; // 0x10
    u8 unk12[0x2];
    HuVecF unk14; // 0x14
    M765_CPU cpu[3]; // 0x20
    M765_OBJECT object[9]; // 0x1D0
    s16 mdlIdA[12]; // 0x434
    s16 mdlIdB[12]; // 0x44C
    s16 mdlIdD[12]; // 0x464
    s16 mdlIdE[12]; // 0x47C
    M765_RAIL railA[50]; // 0x494
    M765_RAIL railB[50]; // 0xB9C
    s16 mdlId12A4; // 0x12A4
    s16 mdlIdC; // 0x12A6
    ANIMDATA *anim; // 0x12A8
    s16 particleId; // 0x12AC
    u8 unk12AE[0x2];
    HuVecF blastPos[4]; // 0x12B0
    s16 cnt[80]; // 0x12E0
    s16 hitCnt; // 0x1380
    u8 unk1382[2];
    HuVecF hitPos; // 0x1384
    s16 blastTime[4]; // 0x1390
    s16 blastMdlId[4]; // 0x1398
    float unk13A0; // 0x13A0
    s16 lightId; // 0x13A4
    u8 unk13A6[0x2];
}; // M765_EFFECT size 0x13A8

struct M765_STAGE_s {
    M765_WORK *work; // 0x0
    s16 mdlId4; // 0x4
    s16 mdlId6; // 0x6
    s16 mdlId8; // 0x8
    s16 mdlIdA; // 0xA
    s16 mdlIdC; // 0xC
    u8 unkE[0x2];
    s16 mdlId10[2]; // 0x10
    u8 unk14[0x2];
    s16 mdlId16[2]; // 0x16
    s16 mdlId1A; // 0x1A
    s16 mdlId1C[10]; // 0x1C
    s16 mdlId30; // 0x30
    s16 mdlId32[3]; // 0x32
    s16 mdlId38; // 0x38
    s16 mdlId3A[2]; // 0x3A
    s16 mdlId3E[2]; // 0x3E
    s16 mdlId42; // 0x42
    s16 mdlId44; // 0x44
    s16 motId[7]; // 0x46
}; // M765_STAGE size 0x54

struct M765_CAMERA_s {
    M765_WORK *work; // 0x0
    s32 cameraBit; // 0x4
    s16 unk8; // 0x8
    u8 unkA[0x2];
    HuVecF unkC; // 0xC
    HuVecF unk18; // 0x18
    HuVecF unk24; // 0x24
    HuVecF unk30; // 0x30
    HuVecF unk3C; // 0x3C
    HuVecF unk48; // 0x48
    HuVecF unk54; // 0x54
    HuVecF unk60; // 0x60
    HuVecF unk6C; // 0x6C
    float unk78; // 0x78
    float unk7C; // 0x7C
    float unk80; // 0x80
    s32 unk84; // 0x84
    s32 unk88; // 0x88
    u16 unk8C; // 0x8C
    u8 unk8E[0x2];
    s32 unk90; // 0x90
    float unk94; // 0x94
    float unk98; // 0x98
    float unk9C; // 0x9C
    float unkA0; // 0xA0
}; // M765_CAMERA size 0xA4

struct M765_WORK_s {
    OMOBJMAN *objman; // 0x0
    u8 unk4[0x4];
    s16 mode; // 0x8
    u8 unkA[0x2];
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    s32 mesId; // 0x18
    s32 bgmNo; // 0x1C
    s32 seNo; // 0x20
    s16 lightId; // 0x24
    u8 unk26[0x2];
    M765_PLAYER player[4]; // 0x28
    M765_EFFECT effect; // 0x3B8
    M765_STAGE stage; // 0x1760
    M765_CAMERA camera; // 0x17B4
    HuVecF unk1858; // 0x1858
    s32 unk1864; // 0x1864
    s32 unk1868; // 0x1868
    s16 colList[0x6E]; // 0x186C
    s16 colNum; // 0x1948
    u8 unk194A[0x2];
}; // M765_WORK size 0x194C

extern M765_WORK *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;

s32 fn_1_5DC(int seNo);
void fn_1_604(int seNo);
void fn_1_62C(int seNo, s32 speed);
void fn_1_65C(int seNo, s16 pan);
void fn_1_68C(int seNo, s16 vol);
void fn_1_6BC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_714(s16 streamId);
void fn_1_73C(s32 streamNo, s32 speed);
void fn_1_76C(void);
s32 fn_1_78C(s16 streamId);
s32 fn_1_7B4(s16 streamId);
s32 fn_1_7DC(s16 streamId, s16 chanNo);
void fn_1_80C(int seNo, HuVecF *pos, s32 vol, s32 pan);

void fn_1_9B4(M765_WORK *work, OMOBJMAN *objman);
void fn_1_D4C(M765_WORK *work);
s32 fn_1_DF4(M765_WORK *work, s32 arg1);
void fn_1_98FC(M765_PLAYER *player, s32 spawn, s16 motNo);
void fn_1_B928(M765_WORK *work);
s32 fn_1_BD0C(M765_WORK *work);
void fn_1_C464(M765_WORK *work);
s32 fn_1_C554(M765_WORK *work);

void fn_1_1978(M765_EFFECT *effect, M765_WORK *work);
void fn_1_28E0(M765_EFFECT *effect);
s32 fn_1_2AA4(M765_EFFECT *effect);
void fn_1_581C(M765_OBJECT *object, s16 no, M765_EFFECT *effect);
void fn_1_4E3C(M765_EFFECT *effect);
void fn_1_5998(M765_OBJECT *object);
void fn_1_5A08(M765_OBJECT *object);
void fn_1_D3D8(HuVecF *pos, s16 no, Mtx mtx);
void fn_1_9E78(M765_CPU *cpu, s16 no, M765_EFFECT *effect);
void fn_1_A2B0(M765_CPU *cpu);
s32 fn_1_A308(M765_CPU *cpu);
void fn_1_B8B4(M765_CPU *cpu, s16 no, char *name);
void fn_1_5FA0(M765_STAGE *stage, M765_WORK *work);
void fn_1_7060(M765_STAGE *stage);
void fn_1_71D8(M765_STAGE *stage);
void fn_1_7294(M765_CAMERA *camera, M765_WORK *work);
void fn_1_74B8(M765_CAMERA *camera);
void fn_1_73E8(M765_CAMERA *camera, s32 cameraBit);
void fn_1_74E8(M765_CAMERA *camera);
void fn_1_77F4(M765_CAMERA *camera);
void fn_1_79A0(M765_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_79CC(M765_CAMERA *camera);
void fn_1_8810(M765_PLAYER *player, s32 no, M765_WORK *work);
void fn_1_8AD4(M765_PLAYER *player);
s32 fn_1_8B14(M765_PLAYER *player);
void fn_1_D2E4(void);
void fn_1_D33C(void);
void fn_1_DCD0(void);
Quaternion fn_1_10A8(Vec *a, Vec *b);
HuVecF fn_1_1418(Vec *a, Vec *b);
void fn_1_1494(Vec *a, Vec *b);
void fn_1_158C(Vec *a, Vec *b, Vec *c, Vec *out);
s32 fn_1_1774(Vec *n, float d, Vec *a, Vec *b, u16 *flag);
void fn_1_1938(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

s32 fn_1_C5AC(M765_WORK *work);
s32 fn_1_C7B8(M765_WORK *work);

#endif
