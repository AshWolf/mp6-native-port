#ifndef M791DLL_H
#define M791DLL_H

/* Only main.c's object has math.h's sqrtf constants (0.5, 3.0) in .rodata, so the other
   files were built without math.h: they skip it and declare the little they use. */
#ifndef M791DLL_MAIN
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double sqrt(double x);
#endif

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
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M791_MAIN_s {
    u8 unk0[4];
    s16 streamNo; // 0x04
} M791_MAIN;

typedef struct M791_PLAYER_s M791_PLAYER;
typedef void (*M791_PLAYER_FUNC)(M791_PLAYER *work);

struct M791_PLAYER_s {
    s8 mode; // 0x00
    s8 subMode; // 0x01
    s16 flags; // 0x02
    s16 grpNo; // 0x04
    s16 padNo; // 0x06
    s16 charNo; // 0x08
    s16 side; // 0x0A
    s16 type; // 0x0C
    s16 comDif; // 0x0E
    s16 mdlId; // 0x10
    s16 mdl2; // 0x12
    s16 mdl3; // 0x14
    s16 lightId; // 0x16
    s16 motId[7]; // 0x18
    float angle; // 0x28
    float time; // 0x2C
    float comTime; // 0x30
    s32 no; // 0x34
    s32 partner; // 0x38
    HuVecF stk; // 0x3C
    HuVecF pos; // 0x48
    HuVecF rot; // 0x54
    M791_PLAYER_FUNC func; // 0x60
}; // size 0x64

typedef struct M791_BUTTON_s M791_BUTTON;
typedef void (*M791_BUTTON_FUNC)(M791_BUTTON *work);

/* The three buttons each have a group of nine flag bits, nine bits apart. */
struct M791_BUTTON_s {
    s8 no; // 0x00
    s8 mode; // 0x01
    s8 sub[3]; // 0x02
    s32 flags; // 0x08
    s16 mdlId[5]; // 0x0C
    s16 motId[3][8]; // 0x16
    float speed; // 0x48
    float syncSpeed; // 0x4C
    HuVecF pos; // 0x50
    u8 unk5C[0xC]; // 0x5C
    M791_BUTTON_FUNC func; // 0x68
}; // size 0x6C

typedef struct M791_EFFECT_s M791_EFFECT;
typedef void (*M791_EFFECT_FUNC)(M791_EFFECT *work);

struct M791_EFFECT_s {
    s8 type; // 0x00
    s16 mdlId[4]; // 0x02
    float time; // 0x0C
    HuVecF pos; // 0x10
    u8 unk1C[0xC]; // 0x1C
    M791_EFFECT_FUNC func; // 0x28
}; // size 0x2C

typedef struct M791_GAME_s {
    s8 mode; // 0x00
    s8 subMode; // 0x01
    s8 winGrp; // 0x02
    u8 unk3[5];
    s32 count; // 0x08
    s32 level; // 0x0C
    s32 bonusNum; // 0x10
    s32 flags; // 0x14
    float time; // 0x18
    float maxTime; // 0x1C
} M791_GAME; // size 0x20

typedef struct M791_CAMERA_s M791_CAMERA;
typedef void (*M791_CAMERA_FUNC)(M791_CAMERA *work);

struct M791_CAMERA_s {
    s16 no; // 0x00
    float fov; // 0x04
    float time; // 0x08
    HuVecF pos; // 0x0C
    HuVecF up; // 0x18
    HuVecF target; // 0x24
    HuVecF posSpeed; // 0x30
    HuVecF targetSpeed; // 0x3C
    M791_CAMERA_FUNC func; // 0x48
}; // size 0x4C

extern OMOBJ *lbl_1_bss_70;
extern OMOBJ *lbl_1_bss_68;
extern OMOBJ *lbl_1_bss_48[8];
extern OMOBJ *lbl_1_bss_28[8];
extern OMOBJ *lbl_1_bss_8[8];
extern OMOBJMAN *lbl_1_bss_0;

void fn_1_2CC(s32 no);
void fn_1_3A9C(s32 no);
void fn_1_6D8C(s32 no);
void fn_1_7310(void);
void fn_1_73BC(void);
void fn_1_7C88(void);
void fn_1_96DC(s32 seNo, HuVecF *pos, s16 arg2);

#endif
