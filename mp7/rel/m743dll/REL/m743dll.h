#ifndef M743DLL_H
#define M743DLL_H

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
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"

struct M743_CPU_s;
struct M743_PLAYER_s;

typedef struct M743_INFO_s {
    s16 no; // 0x00
    s16 charNo; // 0x02
    s32 com; // 0x04
    s16 model; // 0x08
    u8 unkA[2];
    s16 *mot; // 0x0C
    s16 team; // 0x10
    s16 teamNo; // 0x12
    struct M743_CPU_s *cpu; // 0x14
} M743_INFO; // size 0x18

typedef struct M743_HOOK_s {
    u16 no; // 0x00
    s16 model[4]; // 0x02
    u8 unkA[2];
    s32 unkC; // 0x0C
    s32 unk10; // 0x10
    HuVecF pos; // 0x14
    float unk20; // 0x20
    float unk24; // 0x24
    float unk28; // 0x28
    float unk2C; // 0x2C
    float unk30; // 0x30
    HuVecF start; // 0x34
    HuVecF mid; // 0x40
    HuVecF end; // 0x4C
    u8 unk58[0x24];
    HuVecF vel; // 0x7C
    MGACTOR *actor; // 0x88
    struct M743_PLAYER_s *player; // 0x8C
} M743_HOOK; // size 0x90

typedef struct M743_PLAYER_s {
    s16 no; // 0x00
    s16 team; // 0x02
    s16 teamNo; // 0x04
    u8 unk6[2];
    HuVecF basePos; // 0x08
    s16 model[4]; // 0x14
    s16 parMdl; // 0x1C
    u8 unk1E[2];
    float unk20; // 0x20
    float unk24; // 0x24
    float unk28; // 0x28
    s16 cannonMdl; // 0x2C
    u8 unk2E[2];
    HuVecF pos; // 0x30
    HuVecF rot; // 0x3C
    M743_INFO *info; // 0x48
    M743_HOOK hook[2]; // 0x4C
    s32 unk16C; // 0x16C
    s16 unk170; // 0x170
    u8 unk172[2];
    s32 unk174; // 0x174
    s32 unk178; // 0x178
    float unk17C; // 0x17C
} M743_PLAYER; // size 0x180

typedef struct M743_CPU_s {
    s32 type; // 0x00
    s32 dif; // 0x04
    s32 stkX; // 0x08
    s32 stkY; // 0x0C
    s32 btn; // 0x10
    M743_INFO *info; // 0x14
    M743_PLAYER *player; // 0x18
    struct M743_CPU_s *partner; // 0x1C
    s32 mode; // 0x20
    s32 unk24; // 0x24
    s32 wait; // 0x28
    float dist[17]; // 0x2C
    s16 itemNo[17]; // 0x70
    s16 skip[17]; // 0x92
    s32 num; // 0xB4
    s32 found; // 0xB8
    s32 target; // 0xBC
    HuVecF targetPos; // 0xC0
    float angle; // 0xCC
    float len; // 0xD0
    s32 time; // 0xD4
} M743_CPU; // size 0xD8

typedef struct M743_ITEM_s {
    s16 no; // 0x00
    s16 model[3]; // 0x02
    s16 *jointMot; // 0x08
    s16 unkC; // 0x0C
    u8 unkE[2];
    s32 mode; // 0x10
    u8 unk14[4];
    s32 unk18; // 0x18
    s16 unk1C; // 0x1C
    s16 team; // 0x1E
    MGACTOR *actor; // 0x20
    HuVecF pos; // 0x24
    s32 unk30; // 0x30
} M743_ITEM; // size 0x34

typedef struct M743_TEAM_s {
    s16 no; // 0x00
    s16 model; // 0x02
    s16 model2; // 0x04
    u8 unk6[2];
    HuVecF pos; // 0x08
    HuVecF ofs; // 0x14
    s32 flag; // 0x20
    s16 shakeTime; // 0x24
    u8 unk26[2];
    s32 unk28; // 0x28
    s16 scoreBox; // 0x2C
    s16 motMode; // 0x2E
    s32 motCnt; // 0x30
    s16 score; // 0x34
    s16 spr[3]; // 0x36
    s16 spr2[3]; // 0x3C
    s16 sprGrp; // 0x42
    s16 sprMode; // 0x44
    s16 sprTime; // 0x46
    M743_PLAYER *player[2]; // 0x48
    M743_INFO *info[2]; // 0x50
    s16 slot[17]; // 0x58
    s16 unk7A; // 0x7A
    s16 unk7C; // 0x7C
    u8 unk7E[2];
} M743_TEAM; // size 0x80

typedef struct M743_SEQ_s {
    s32 mode; // 0x00
    s32 time; // 0x04
    s32 count; // 0x08
    s32 unkC; // 0x0C
    s32 unk10; // 0x10
} M743_SEQ; // size 0x14

typedef struct M743_WORK_s {
    OMOBJMAN *objman; // 0x00
    s16 light; // 0x04
    u8 unk6[2];
    HuVecF lightPos; // 0x08
    HuVecF lightDir; // 0x14
    GXColor lightCol; // 0x20
    OM_CAMERA_VIEW cam; // 0x24
    s16 model[28]; // 0x40
    s16 colMdl[2]; // 0x78
    s16 mot[4][7]; // 0x7C
    s16 jointMot[6]; // 0xB4
    ANIMDATA *anim[3]; // 0xC0
    M743_INFO info[4]; // 0xCC
    M743_CPU cpu[4]; // 0x12C
    M743_PLAYER player[4]; // 0x48C
    M743_ITEM item[34]; // 0xA8C
    M743_TEAM team[2]; // 0x1174
    M743_SEQ seq; // 0x1274
    s32 round; // 0x1288
    s32 state; // 0x128C
    MGTIMER *timer; // 0x1290
    s32 unk1294; // 0x1294
    s16 roundCfg[5][2]; // 0x1298
    s32 winner; // 0x12AC
    s32 roundTeam; // 0x12B0
} M743_WORK; // size 0x12B4

void fn_1_9DA8(M743_CPU *cpu, s32 btn);
void fn_1_9DB0(M743_CPU *cpu, s32 x, s32 y);
void fn_1_9DBC(M743_CPU *cpu, float angle);
void fn_1_9E88(M743_WORK *work, M743_CPU *cpu);
s32 fn_1_9FC4(M743_WORK *work, M743_CPU *cpu, s32 target);
s32 fn_1_A008(M743_WORK *work, M743_CPU *cpu);
void fn_1_A2C4(M743_WORK *work, M743_CPU *cpu);
s32 fn_1_A444(M743_WORK *work, M743_CPU *cpu);
float fn_1_A4B4(M743_WORK *work, M743_CPU *cpu);
M743_HOOK *fn_1_A5DC(M743_WORK *work, M743_CPU *cpu);

HuVecF fn_1_3C5C(s16 team, HuVecF pos);

#endif
