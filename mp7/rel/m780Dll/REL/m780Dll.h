#ifndef M780DLL_H
#define M780DLL_H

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
#include "game/wipe.h"

typedef struct M780_RAINDROP_s {
    HuVecF pos; // 0x00
    HuVecF vel; // 0x0C
} M780_RAINDROP; // Size 0x18

typedef struct M780_RAIN_s {
    HuVecF min; // 0x00
    HuVecF max; // 0x0C
    float speed; // 0x18
    float windX; // 0x1C
    float unk20; // 0x20
    float windZ; // 0x24
    s16 num; // 0x28
    M780_RAINDROP *drop; // 0x2C
    float unk30; // 0x30
    u8 width; // 0x34
    s32 splash; // 0x38
} M780_RAIN; // Size 0x3C

typedef struct M780_BOX_s {
    HuVecF min; // 0x00
    HuVecF max; // 0x0C
} M780_BOX;

/* sub.c */
void fn_1_60D4(M780_BOX *box);
void fn_1_6328(s16 no, M780_RAINDROP *drop);
s32 fn_1_6674(s16 no, HuVecF *pos);
s16 fn_1_67DC(M780_RAIN *param);
void fn_1_6CF4(s16 no);
void fn_1_7274(HU3D_MODEL *model, Mtx *mtx);
extern HU3D_MODEL_HOOK lbl_1_data_780;
HU3D_PARMANID fn_1_7910(s32 type);
void fn_1_7B18(HU3D_PARMANID parManId, float x, float y, float z);
void fn_1_7B6C(HU3D_PARMANID parManId);

#endif
