#ifndef M757DLL_H
#define M757DLL_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"
#include "game/flag.h"

typedef struct M757_CELL_s {
    s16 mdlId; // 0x00
    s16 mot[2]; // 0x02
    s16 animId; // 0x06
    s16 mdlId2; // 0x08
    s32 motNo; // 0x0C
    s32 timer; // 0x10
    s32 wait; // 0x14
    s32 interval; // 0x18
    s32 fallF; // 0x1C
} M757_CELL; // size 0x20

typedef struct M757_COM_s {
    s32 comDif; // 0x00
    s32 type; // 0x04
    s32 chaseTime; // 0x08
    s32 wait; // 0x0C
    s32 target; // 0x10
    s32 returnF; // 0x14
    s32 unk18; // 0x18
    s32 stkX; // 0x1C
    s32 stkY; // 0x20
    s32 btnDown; // 0x24
    s32 btn; // 0x28
    s32 unk2C; // 0x2C
} M757_COM; // size 0x30

typedef struct M757_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 mot[6]; // 0x08
    s16 unk14; // 0x14
    s32 rank; // 0x18
    s32 state; // 0x1C
    s32 unk20; // 0x20
    s32 timer; // 0x24
    HuVecF fallPos; // 0x28
    HuVecF returnPos; // 0x34
    u8 unk40[0x10]; // 0x40
    s32 padNo; // 0x50
    s32 unk54; // 0x54
    s32 unk58; // 0x58
    s32 area; // 0x5C
    s16 mdlId2; // 0x60
    s16 mot2[3]; // 0x62
    HuVecF pos2; // 0x68
    s16 mdlId3; // 0x74
    HuVecF pos3; // 0x78
} M757_PLAYER; // size 0x84

void fn_1_3C0(void);
s32 fn_1_488(void);
void fn_1_5AC(void);
void fn_1_B78(void);
void fn_1_DD4(void);
s32 fn_1_EA4(void);
void fn_1_218C(void);
void fn_1_2190(void);

void fn_1_21C0(void);
void fn_1_2394(void);
void fn_1_2398(void);
void fn_1_23C8(void);
void fn_1_23CC(s32 no);
void fn_1_2760(void);
void fn_1_2FC8(void);
void fn_1_3024(void);
void fn_1_3070(void);
s32 fn_1_3090(s16 *mdlId);
void fn_1_3A58(void);
void fn_1_3A5C(void);
void fn_1_3A60(s32 playerNo);
void fn_1_4904(M757_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);
s32 fn_1_4918(s32 skip);
s32 fn_1_49CC(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo);
s32 fn_1_4B10(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo);
void fn_1_4C54(void);
void fn_1_5338(void);
void fn_1_5BFC(void);
void fn_1_5DF4(void);

extern HUPROCESS *lbl_1_bss_474;
extern MGTIMER *lbl_1_bss_470;
extern s16 lbl_1_bss_46C;
extern HuVecF lbl_1_bss_460;
extern HuVecF lbl_1_bss_454;
extern GXColor lbl_1_bss_450;
extern s32 lbl_1_bss_444[3];
extern OM_CAMERA_VIEW lbl_1_bss_428;
extern s16 lbl_1_bss_424;
extern s16 lbl_1_bss_422;
extern s16 lbl_1_bss_420;
extern s16 lbl_1_bss_41E;
extern s16 lbl_1_bss_41C;
extern s16 lbl_1_bss_41A;
extern s16 lbl_1_bss_416[2];
extern s16 lbl_1_bss_414;
extern M757_PLAYER lbl_1_bss_204[4];
extern M757_COM lbl_1_bss_144[4];
extern M757_CELL lbl_1_bss_24[9];
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_C;
extern s32 lbl_1_bss_8;
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_0;

#endif
