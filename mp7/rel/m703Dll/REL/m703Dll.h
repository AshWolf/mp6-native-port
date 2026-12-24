#ifndef M703DLL_H
#define M703DLL_H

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
#include "game/gamemes.h"
#include "game/mg/seqman.h"
#include "game/mg/score.h"
#include "game/mg/timer.h"

typedef struct M703_FRAME_s {
    s32 scoreBox[4];
    MGTIMER *timer[4];
    MGTIMER *totalTimer;
} M703_FRAME;

void fn_1_7F44(OMOBJMAN *objman);
void fn_1_7FB0(void);
s32 fn_1_8054(void);
void fn_1_8090(void);
BOOL fn_1_80CC(void);
s32 fn_1_8108(s32 playerNo);
void fn_1_8154(s32 playerNo);
BOOL fn_1_81B8(s32 playerNo);

#endif
