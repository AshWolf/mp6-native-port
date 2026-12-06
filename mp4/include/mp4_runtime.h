/* Starlit MP4 layer runtime: state and entry points the MP6 side uses to run an MP4 minigame.
 *
 * Lifecycle (per MP4 minigame module; MP4_MODULE_LIFECYCLE below wires it into the module's
 * _ctors/_dtors, which the module's _prolog/_epilog run around ObjectSetup):
 *
 *   Mp4MinigameBegin(DLL_m412dll)  before ObjectSetup. Does what MP4's boot + overlay start did:
 *        mp4_omcurovl, MP4 player config (MP4 character numbers), mp4_GWSystem, mg type globals,
 *        CharInit (MP4 chrman), MGSeqInit (MP4 minigame sequence), the per-frame MGSeqMain process.
 *   MP4 code exits with omOvlReturnEx/omOvlGotoEx/omOvlCallEx -> Mp4Ovl*Ex (below), which run
 *        Mp4MinigameEnd() first: MP6's omOvlKill does not know MP4's chrman/MGSeq, and MP4 chrman
 *        processes (HuPrcCreate, top level) would outlive Hu3DAllKill otherwise.
 *   Mp4MinigameEnd()               idempotent; also the module dtor (backstop for exits started
 *                                  from MP6 code, e.g. the pause menu).
 */
#ifndef MP4_RUNTIME_H
#define MP4_RUNTIME_H

#include "dolphin.h"
#include "game/object.h"

/* MP4 overlay number (mp4_ovl.h, DLL_*) of the MP4 minigame that is running, else DLL_NONE. */
extern s32 mp4_omcurovl;

/* MP6 character number (0 Mario .. 10 Toadette) -> preferred MP4 character number (0-7).
 *   MP6-only characters:  7 Toad -> 5 Donkey Kong (the MP4 character MP6 lacks)
 *                         8 Boo -> 7 Waluigi, 9 Koopa Kid -> 3 Yoshi, 10 Toadette -> 2 Peach
 *   Others map by name (5 Daisy -> 6, 6 Waluigi -> 7). Unknown -> 0 Mario. */
s16 Mp4CharFromMp6(s16 mp6CharNo);

/* Fill mp4_GWPlayerCfg from MP6's GwPlayerConf. MP4's chrman keeps one CHARWORK per character
 * number, so the four MP4 characters are made distinct: players whose MP6 character exists in
 * MP4 keep it, substitutes take their preferred MP4 character if free, else Donkey Kong, else
 * the first free one. */
void Mp4PlayerConfSync(void);

void Mp4MinigameBegin(s32 mp4Ovl);
void Mp4MinigameEnd(void);

/* MP4 sound around a minigame (mp4_audio.c): Begin loads the players' voice groups and the
 * minigame's group set, as MP4's omOvlCall did; End fades out what MP4 code left playing. */
void Mp4AudMinigameBegin(s32 mp4Ovl);
void Mp4AudMinigameEnd(void);

/* MP4 GWMGRecordSet/Get: MP4 record slots are not MP6's GW_RECORD_NO, so they are kept in memory
 * by the layer (not saved). */
void Mp4GWMGRecordSet(s32 index, u32 value);
u32 Mp4GWMGRecordGet(s32 index);

u8 Mp4WipeStatGet(void);

/* Overlay exits from MP4 code: MP4 teardown first, then MP6's. */
void Mp4OvlReturnEx(s16 level, s16 unlinkF);
void Mp4OvlGotoEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat);
void Mp4OvlCallEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat);
#define omOvlReturnEx Mp4OvlReturnEx /* mp4_runtime.c #undefs these to reach MP6's */
#define omOvlGotoEx Mp4OvlGotoEx
#define omOvlCallEx Mp4OvlCallEx

/* Module lifecycle for an MP4 minigame (one per module, next to its executor.c; _ctors/_dtors are
 * namespaced per module by Starlit's -D flags like every REL's). */
#define MP4_MODULE_LIFECYCLE(mp4Ovl)                                  \
    static void Mp4ModuleCtor(void) { Mp4MinigameBegin(mp4Ovl); }     \
    static void Mp4ModuleDtor(void) { Mp4MinigameEnd(); }             \
    const VoidFunc _ctors[] = { Mp4ModuleCtor, 0 };                   \
    const VoidFunc _dtors[] = { Mp4ModuleDtor, 0 };

#endif
