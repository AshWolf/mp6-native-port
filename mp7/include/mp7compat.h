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
#include "game/mg/timer.h"
#include "game/mg/actman.h"
#include "game/hsfex.h"

#include "mp7_data.h"

/* Degree helpers the decomp's headers no longer have. */
#ifndef HuSin
#define HuSin(x) sin(M_PI*(x)/180.0)
#endif
#ifndef HuCos
#define HuCos(x) cos(M_PI*(x)/180.0)
#endif
#ifndef HuAtan
#define HuAtan(y, x) (180.0*(atan2((y), (x)) / M_PI))
#endif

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
#define winGrpId boxId /* MgTimer's fields */
#define winDispF boxDispF
#define MgActorColMapAttrParamSet MgActorColAttrParamSet
#define MgActorColMapAttrParamGet MgActorColAttrParamGet
#define MgActorColCodeSet MgActorColCodeGet /* despite the decomp's name, it reads the code */
#define MgActorModeSet MgActorColMeshGet
/* The decomp's names; these two take an actor. */
#define MgPlayerDespawnSet MgPlayerColDisable
#define MgPlayerSpawnSet MgPlayerColEnable
/* MP7's chase takes the player, MP6's its actor. */
#ifndef __cplusplus
#define MgActorVecChase(who, pos, speed, radius) \
    (fn_8007EB24 /* MgActorVecChase */)(_Generic((who), MGPLAYER *: ((MGPLAYER *)(who))->actor, default: (who)), pos, speed, radius)
#endif
/* MP6 has no bloom. */
#define Hu3DBloomSet(on) ((void)0)
#define Hu3DBloomFadeSet(...) ((void)0)
#define Hu3DBloomPowerSet(...) ((void)0)
#define _CharFXPlay(charNo, seId, ...) CharFXPlay(charNo, seId)
#define MgScoreUnitSet MgScoreUnitBankSet
#define MgSeqTimerGMesIDGet MgSeqGameMesIdGet
#define GMesKill GameMesKill
#define GMesClose GameMesClose
#ifdef __cplusplus
#define MgActorPosSetHit MgActorPosSet
#else
#define MgActorPosSetHit(who, pos) \
    MgActorPosSet(_Generic((who), MGPLAYER *: ((MGPLAYER *)(who))->actor, default: (who)), pos)
#endif
/* MP7's chase also jitters an actor already on its target; MP6's plain chase stands in. */
/* MP7's name for the getter; it copies the ground normal out. */
#define MgActorColNormalSet MgActorColNormalGet
#define PSMTXScaleApply C_MTXScaleApply
#define MgActorVecChaseAlways MgActorVecChase
#include <string.h>
/* MP7's records, kept until the game closes (MP6's save has its own numbering). */
void mp7RecordSet(int no, u32 value);
u32 mp7RecordGet(int no);
#define GWMgRecordSet mp7RecordSet
#define GWMgRecordGet mp7RecordGet
double __frsqrte(double);
/* Four-player games: the engine's players as they are, sides included. */
void mp7PlayerConfSetup4(void);
/* Coroutines, for games that used their own OS threads (mp7_runtime.c). */
void *mp7CoCreate(void (*fn)(void *), void *arg);
void mp7CoResume(void *co);
void mp7CoYield(void);
void mp7CoDestroy(void *co);

/* MP7's own sound effects and music: its bank and stream file are loaded beside MP6's
 * (src/audio), at these id offsets. The engine's sounds keep MP6's ids. */
#include "mp7_data.h"
static inline int mp7SeId(int id) { return id < 0 ? id : id + MP7_SE_BASE; }
#define HuAudFXPlay(id) HuAudFXPlay(mp7SeId(id))
#define HuAudFXPlayPan(id, ...) HuAudFXPlayPan(mp7SeId(id), __VA_ARGS__)
#define HuAudFXPlayVolPan(id, ...) HuAudFXPlayVolPan(mp7SeId(id), __VA_ARGS__)
#define HuAudFXPlayDelayPan(id, ...) HuAudFXPlayDelayPan(mp7SeId(id), __VA_ARGS__)
#define HuAudFXPlayDelayVolPan(id, ...) HuAudFXPlayDelayVolPan(mp7SeId(id), __VA_ARGS__)
#define HuAudBGMPlay(id) HuAudBGMPlay((id) + MP7_STREAM_BASE)
#define HuAudJinglePlay(id) HuAudJinglePlay((id) + MP7_STREAM_BASE)
/* The game's sound group, on entry and exit (mp7_runtime.c). */
void mp7SoundBegin(int game);
void mp7SoundEnd(void);

#endif
