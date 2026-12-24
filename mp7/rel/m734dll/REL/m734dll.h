#ifndef M734DLL_H
#define M734DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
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

extern s32 lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;
extern const s32 lbl_1_rodata_5C[15];
extern const s32 lbl_1_rodata_98[2];
extern const s32 lbl_1_rodata_A0[2];

void fn_1_4A4(OMOBJ *obj);

#endif
