#ifndef M764DLL_H
#define M764DLL_H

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

typedef struct M764_COM_s M764_COM;
typedef struct M764_PAD_s M764_PAD;
typedef struct M764_PLAYER_s M764_PLAYER;
typedef struct M764_OBJECT_s M764_OBJECT;
typedef struct M764_CPU_s M764_CPU;
typedef struct M764_CPUEFF_s M764_CPUEFF;
typedef struct M764_EFFECT_s M764_EFFECT;
typedef struct M764_STAGE_s M764_STAGE;
typedef struct M764_CAMERA_s M764_CAMERA;
typedef struct M764_WORK_s M764_WORK;


struct M764_COM_s {
    M764_PAD* pad; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    u8 unkA[0x2];
    s32 wait; // 0xC
    float stkX; // 0x10
    float stkY; // 0x14
}; // M764_COM size 0x18

struct M764_PAD_s {
    M764_PLAYER* player; // 0x0
    M764_COM com; // 0x4
    s32 padNo; // 0x1C
    s32 btn; // 0x20
    s32 btnDown; // 0x24
    s8 stkX; // 0x28
    s8 stkY; // 0x29
    u16 btnRep; // 0x2A
    s8 subStkX; // 0x2C
    s8 subStkY; // 0x2D
    u8 trigL; // 0x2E
    u8 trigR; // 0x2F
    u8 dStk; // 0x30
    u8 dStkDown; // 0x31
    u8 unk32[0x2];
}; // M764_PAD size 0x34

struct M764_PLAYER_s {
    M764_WORK* work; // 0x0
    s16 mode; // 0x4
    s16 unk6; // 0x6
    s32 time; // 0x8
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 charNo; // 0x14
    s16 mdlId; // 0x18
    u8 unk1A[0x12];
    OMOBJ* obj; // 0x2C
    s16 unk30; // 0x30
    u8 unk32[0x2];
    HuVecF unk34; // 0x34
    HuVecF unk40; // 0x40
    float rotY; // 0x4C
    float unk50; // 0x50
    s16 motNo; // 0x54
    s16 motNoNext; // 0x56
    s32 motLoop; // 0x58
    float walkDist; // 0x5C
    M764_PLAYER* nearest; // 0x60
    float nearDist; // 0x64
    M764_PLAYER* hitPlayer; // 0x68
    s32 unk6C; // 0x6C
    s32 unk70; // 0x70
    s32 unk74; // 0x74
    u8 unk78[0xC];
    M764_PAD pad; // 0x84
}; // M764_PLAYER size 0xB8

struct M764_OBJECT_s {
    M764_EFFECT* effect; // 0x0
    s16 mdlId; // 0x4
    s16 no; // 0x6
    s32 time; // 0x8
    HuVecF pos; // 0xC
}; // M764_OBJECT size 0x18

struct M764_CPUEFF_s {
    M764_CPU* cpu; // 0x0
    s32 time; // 0x4
    s32 fireTime; // 0x8
    s32 fire; // 0xC
    s32 active; // 0x10
    s32 on; // 0x14
    s32 visible; // 0x18
    s16 particleId; // 0x1C
    u8 unk1E[0x2];
    HuVecF pos; // 0x20
    float angle; // 0x2C
    s16 cnt[24]; // 0x30
    float cntAngle[24]; // 0x60
    s32 seNo; // 0xC0
}; // M764_CPUEFF size 0xC4

struct M764_CPU_s {
    M764_EFFECT* effect; // 0x0
    s16 mode; // 0x4
    s16 unk6; // 0x6
    s32 time; // 0x8
    s32 unkC; // 0xC
    s16 no; // 0x10
    s16 mdlId0; // 0x12
    HuVecF pos; // 0x14
    HuVecF oldPos; // 0x20
    HuVecF goal; // 0x2C
    s16 unk38; // 0x38
    u8 unk3A[0x2];
    HuVecF lookAt; // 0x3C
    float unk48; // 0x48
    float unk4C; // 0x4C
    float unk50; // 0x50
    s16 mdlId1; // 0x54
    u8 unk56[0x2];
    s32 unk58; // 0x58
    s32 unk5C; // 0x5C
    M764_CPUEFF eff; // 0x60
    s16 unk124; // 0x124
    u8 unk126[0x2];
    HuVecF unk128; // 0x128
    M764_PLAYER* target; // 0x134
    s16 mdlId3; // 0x138
    u8 unk13A[0x2];
    HuVecF unk13C; // 0x13C
    HuVecF unk148; // 0x148
    s32 unk154; // 0x154
    float unk158; // 0x158
    float unk15C; // 0x15C
    s16 unk160; // 0x160
    u8 unk162[0x2];
}; // M764_CPU size 0x164

struct M764_EFFECT_s {
    M764_WORK* work; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s16 phase; // 0xC
    u8 unkE[0x2];
    s32 phaseTime; // 0x10
    s32 cpuFlag; // 0x14
    float unk18; // 0x18
    s16 mdlId[6]; // 0x1C
    ANIMDATA* anim; // 0x28
    s32 unk2C; // 0x2C
    s16 lightId; // 0x30
    u8 unk32[0x2];
    float lightPower; // 0x34
    M764_CPU cpu[3]; // 0x38
    M764_OBJECT object[11]; // 0x464
    s16 particleId; // 0x56C
    s16 unk56E[128]; // 0x56E
    u8 unk66E[0x2];
    HuVecF unk670[128]; // 0x670
}; // M764_EFFECT size 0xC70

struct M764_STAGE_s {
    M764_WORK* work; // 0x0
    s16 mdlId0; // 0x4
    s16 mdlId3; // 0x6
    s16 mdlId; // 0x8
    s16 motId[7]; // 0xA
    s16 mdlId2; // 0x18
    u8 unk1A[0x2];
}; // M764_STAGE size 0x1C

struct M764_CAMERA_s {
    M764_WORK* work; // 0x0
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
}; // M764_CAMERA size 0xA4

struct M764_WORK_s {
    OMOBJMAN* objman; // 0x0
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
    M764_PLAYER player[4]; // 0x28
    M764_EFFECT effect; // 0x308
    M764_STAGE stage; // 0xF78
    M764_CAMERA camera; // 0xF94
    HuVecF unk1038; // 0x1038
    s32 unk1044; // 0x1044
    s32 unk1048; // 0x1048
}; // M764_WORK size 0x104C

extern M764_WORK *lbl_1_bss_0;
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

void fn_1_9B4(M764_WORK *work, OMOBJMAN *objman);
void fn_1_DAC(M764_WORK *work);
s32 fn_1_E50(M764_WORK *work, s32 arg1);
void fn_1_BE28(M764_WORK *work);
s32 fn_1_C27C(M764_WORK *work);
void fn_1_C710(M764_WORK *work);
s32 fn_1_C810(M764_WORK *work);
s32 fn_1_C8AC(M764_WORK *work);
s32 fn_1_CB14(M764_WORK *work);
void fn_1_CD5C(M764_WORK *work);

HuVecF fn_1_1540(Vec *a, Vec *b);
void fn_1_15BC(Vec *a, Vec *b);
void fn_1_16B4(Vec *a, Vec *b, Vec *c, Vec *out);
s32 fn_1_189C(Vec *n, float d, Vec *a, Vec *b, u16 *flag);
Quaternion fn_1_11D0(Vec *a, Vec *b);
void fn_1_1148(M764_WORK *work, s32 hide);
void fn_1_1A60(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_1AA0(M764_EFFECT *effect, M764_WORK *work);
void fn_1_1E08(M764_EFFECT *effect);
s32 fn_1_1EBC(M764_EFFECT *effect);
void fn_1_38A8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_3054(M764_EFFECT *effect, HuVecF *pos);
s32 fn_1_327C(M764_EFFECT *effect, HuVecF *pos, HuVecF *out);
void fn_1_7F2C(M764_CPU *cpu, s16 no, M764_EFFECT *effect);
void fn_1_8328(M764_CPU *cpu);
s32 fn_1_8388(M764_CPU *cpu);
void fn_1_4238(M764_STAGE *stage, M764_WORK *work);
void fn_1_4600(M764_STAGE *stage);
void fn_1_4684(M764_STAGE *stage);
void fn_1_47D4(M764_CAMERA *camera, M764_WORK *work);
void fn_1_49F8(M764_CAMERA *camera);
void fn_1_4A28(M764_CAMERA *camera);
void fn_1_4928(M764_CAMERA *camera, s32 cameraBit);
void fn_1_4D68(M764_CAMERA *camera);
void fn_1_4F14(M764_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_4F40(M764_CAMERA *camera);
void fn_1_5C8C(M764_PLAYER *player, s32 no, M764_WORK *work);
void fn_1_5F5C(M764_PLAYER *player);
s32 fn_1_5FD4(M764_PLAYER *player);
void fn_1_6828(M764_PLAYER *player);
s32 fn_1_6AA8(M764_PLAYER *player);
s32 fn_1_6CAC(M764_PLAYER *player);
void fn_1_6EB0(M764_PAD *pad, s32 no, M764_PLAYER *player);
void fn_1_6F20(M764_PAD *pad);
void fn_1_6F60(M764_PAD *pad);
s32 fn_1_714C(HuVecF *pos, s32 first);
void fn_1_7218(M764_COM *com, M764_PAD *pad);
void fn_1_7310(M764_COM *com);
void fn_1_7340(M764_COM *com);
s16 fn_1_3104(M764_EFFECT *effect, HuVecF *pos);
void fn_1_BC64(M764_OBJECT *object, s32 no, M764_EFFECT *effect);
void fn_1_BDD8(M764_OBJECT *object);
void fn_1_BE18(M764_OBJECT *object);

#endif
