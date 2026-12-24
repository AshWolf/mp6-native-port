#ifndef M746DLL_H
#define M746DLL_H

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


typedef struct M746_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 mot[6]; // 0x08
    s16 unk14; // 0x14
    s16 unk16; // 0x16
    s32 state; // 0x18
    s32 unk1C; // 0x1C
    u8 unk20[0x30]; // 0x20
    float scale; // 0x50
    s32 padNo; // 0x54
    s32 unk58; // 0x58
    s32 unk5C; // 0x5C
    s32 result; // 0x60
    s32 unk64; // 0x64
    s32 area; // 0x68
} M746_PLAYER; // size 0x6C

typedef struct M746_COM_s {
    s32 comDif; // 0x00
    s32 type; // 0x04
    s32 state; // 0x08
    s32 unkC; // 0x0C
    s32 target; // 0x10
    s32 moveF; // 0x14
    s32 unk18; // 0x18
    s32 stkX; // 0x1C
    s32 stkY; // 0x20
    s32 btnDown; // 0x24
    s32 btn; // 0x28
    s32 unk2C; // 0x2C
    s32 routeF; // 0x30
    s32 routeNum; // 0x34
    s32 routeOn; // 0x38
    s32 route[4]; // 0x3C
} M746_COM; // size 0x4C

typedef struct M746_OBJ_s {
    s16 mdlId; // 0x00
    s16 mot[3]; // 0x02
    u8 unk8[0xC]; // 0x08
    s32 timer; // 0x14
} M746_OBJ; // size 0x18

extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_0;

void fn_1_3C4(void);
s32 fn_1_4A0(void);
void fn_1_638(void);
void fn_1_73C(void);
void fn_1_850(void);
s32 fn_1_AE8(void);
void fn_1_1370(void);
void fn_1_1374(void);
void fn_1_1378(void);
void fn_1_13A4(void);
void fn_1_157C(void);
void fn_1_1578(void);
void fn_1_15AC(void);
void fn_1_15B0(s32 no);
void fn_1_1944(void);
void fn_1_1FB4(void);
s32 fn_1_3A28(s32 playerNo, s32 mode);
void fn_1_3BB8(s32 playerNo);
void fn_1_408C(void);
void fn_1_40D8(void);
s32 fn_1_40F8(s16 *mdlId);
void fn_1_50F8(void);
void fn_1_50FC(void);
void fn_1_5100(s32 playerNo);
void fn_1_5CB4(M746_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);
s32 fn_1_5CC8(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo);
s32 fn_1_5E60(s32 seId, s16 mdlId, s16 cameraBit, s32 seNo);
void fn_1_5FF8(void);
void fn_1_6124(void);
void fn_1_71C0(s32 *a, s32 *b);
void fn_1_7294(s32 *a, s32 *b);
void fn_1_746C(s32 *a, s32 *b);

#endif
