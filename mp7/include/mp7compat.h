/* Force-included into every MP7 minigame unit (mp7/rel), after dolphin_compat.h: MP7 game code on
 * MP6's engine. The engine headers come first so the macros below only affect game code. */
#ifndef MP7_COMPAT_H
#define MP7_COMPAT_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/mg/score.h"
#include "game/mg/colman.h"
#include <stdio.h>
#include "game/mg/seqman.h"

#include "mp7_data.h"

/* MP7 data numbers live at MP7_DIR_BASE (mg7port.py wraps the literal ones in MP7_DATANUM). */
#define DATA_MAKE_NUM(dir, file) MP7_DATANUM((((u32)(dir)) << 16) + (file))

/* Eight players, two per pad: player i+4 is player i's partner (mp7/src/mp7_runtime.c). */
extern GW_PLAYER_CONF mp7PlayerConf[8];
void mp7PlayerConfSetup(void);
#define GwPlayerConf mp7PlayerConf

#define MgSeqWinSet MgSeqWinnerSet
u16 MgSeq8PWinSet(s16 c1, s16 c2, s16 c3, s16 c4, s16 c5, s16 c6, s16 c7, s16 c8);

/* MP7 staged character motions in ARAM. Here each read leaves the whole archive in the DVD heap,
 * which eight characters overflow. */
static inline HU3D_MOTIONID mp7CharMotionCreate(s16 charNo, unsigned int dataNum)
{
    HU3D_MOTIONID id = CharMotionCreate(charNo, dataNum);
    HuDataDirClose(dataNum);
    return id;
}
#define CharMotionCreate mp7CharMotionCreate

/* Names MP7 has and MP6 does not. MP6's counter is whole numbers only, where MP7's also shows
 * decimals. */
#define WipeCheckEnd WipeCheck
#define MgScoreDigitNumSet MgScoreMaxDigitSet
#define MgScoreSpeedSet(score, speed) ((void)0)
#define MgScoreValueIntSet(score, value) (MgScoreValueSet)((score), (value))
#define MgScoreValueSet(score, value) MgScoreValueSet((score), (int)(value))
static inline void MgScoreBoxCharColorSet(HUSPR_GROUPID box, int team)
{
    static const u8 rgb[4][3] = { { 224, 64, 64 }, { 64, 112, 224 }, { 56, 160, 72 }, { 216, 176, 32 } };
    MgScoreBoxColorSet(box, rgb[team & 3][0], rgb[team & 3][1], rgb[team & 3][2]);
}

#define ColMapActorGetSafe ColBodyGetSafe
#define ColMapActorGet ColBodyGet
#define ColMapActorPosSet ColBodyPosSet
#define ColMapActorPosGet ColBodyPosGet
#define ColMapActorParamSet ColBodyParamSet
#define ColMapActorExec ColBodyExec
#define ColMapAttrParamSet ColAttrParamSet
#define ColMapAttrParamGet ColAttrParamGet
#define fn_800821B0 ColDirtyClear

#define WipeStatGet WipeCheck
#define GMesCreate GameMesCreate
#define GMesStatGet GameMesStatGet
#define Hu3DModelShadowMapReset(id) ((void)0)
/* Coroutines, for games that used their own OS threads (mp7_runtime.c). */
void *mp7CoCreate(void (*fn)(void *), void *arg);
void mp7CoResume(void *co);
void mp7CoYield(void);
void mp7CoDestroy(void *co);

/* MP7's sound effect and music IDs do not exist in MP6's banks: silent. */
#define HuAudFXPlay(...) (-1)
#define HuAudFXPlayPan(...) (-1)
#define HuAudFXPlayVolPan(...) (-1)
#define HuAudFXPlayDelayPan(...) (-1)
#define HuAudFXPlayDelayVolPan(...) (-1)
#define HuAudBGMPlay(...) (-1)
#define HuAudJinglePlay(...) (-1)
#define HuAudSStreamFadeOut(...) ((void)0)

#endif
