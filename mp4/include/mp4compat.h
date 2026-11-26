/*
 * Starlit MP4 layer: compatibility header force-included (-include mp4compat.h) into every
 * Mario Party 4 translation unit compiled inside Starlit (MP4 minigames and the MP4 subsystems
 * ported into starlit-src/mp4/src).
 *
 * Include order for MP4 TUs:  -I mp4/include  then Starlit's normal decomp include path.
 * MP4 code therefore sees MP6's engine headers for every header both games share (game/hu3d.h,
 * game/object.h, ...) and the curated MP4-only headers in mp4/include for the rest
 * (game/chrman.h, game/minigame_seq.h, game/objsub.h, game/mapspace.h, ext_math.h, ...).
 *
 *  - MP6 headers:  included first (mp4compat_mp6.h), so MP6's prototypes are declared under their
 *                  own names before any of the renames below exist.
 *  - Types:        MP4 type names -> MP6 types (mp4compat_types.h, generated).
 *  - Structs:      MP4 field names are anonymous-union aliases inside MP6's OMOBJ (game/object.h)
 *                  and GW_PLAYER (game/gamework.h): see mp4/proposed_patches. MP4's PlayerConfig /
 *                  SystemState are MP4-layout copies owned by this layer (game/gamework_data.h).
 *  - Data:         MP4 DATADIR_* values live in the MP4 directory range (mp4_datadir.h):
 *                  DATA_MAKE_NUM(DATADIR_X, n) == ((MP4_DIR_BASE + index) << 16) | n.
 *  - Overlays:     MP4 DLL_* numbers (mp4_ovl.h) compare against mp4_omcurovl, not MP6's omcurovl.
 *  - Functions:    MP4 -> MP6 renames (mp4compat_map.h, generated from the engine match CSV);
 *                  ported MP4 subsystems are namespaced mp4_* (mp4_namespace.h, generated).
 *  - Characters:   MP4 code sees MP4 character numbers (0-7) in GWPlayerCfg[].character;
 *                  Mp4CharFromMp6() substitutes for MP6-only characters (mp4_runtime.h).
 *  - Audio:        MP4 sound IDs do not exist in MP6's banks -> silent stubs (mp4_audio_stub.h).
 *
 * MP4 sources are compiled with Starlit's flags, so TARGET_PC is defined (Starlit's dolphin/GX
 * headers need it); MP4's own TARGET_PC branches were removed when the sources were copied in.
 */
#ifndef MP4COMPAT_H
#define MP4COMPAT_H

#define MP4_STARLIT 1
/* MP4 decomp's non-matching (portable) code paths, as its PC builds use */
#ifndef NON_MATCHING
#define NON_MATCHING 1
#endif

/* ---- MP6 engine headers (before any rename), then MP4's version.h (VERSION, SHARED_SYM) */
#include "mp4compat_mp6.h"
#include "version.h"

/* ---- MP4 types and simple constants */
#include "mp4compat_types.h"

/* ---- MP4 data directories and overlays */
#include "mp4_datadir.h"
#include "mp4_ovl.h"

#ifndef ARRAY_COUNT
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof((arr)[0]))
#endif

/* ---- Heaps: MP4's heap enum has the same order as MP6's, under other names */
#define HEAP_SYSTEM HEAP_HEAP /* 0 */
#define HEAP_MUSIC HEAP_SOUND /* 1 */
#define HEAP_DATA HEAP_MODEL  /* 2: model/data loads in both games */
#define HEAP_MISC HEAP_SPACE  /* 4 */

/* ---- libhu vector helpers: MP4 calls real functions; MP6's humath.h has macros of the same
 *      name that break on arguments like v->x and expand to several statements. */
#undef HuSetVecF
#undef HuSubVecF
#define HuSetVecF Mp4HuSetVecF
#define HuSubVecF Mp4HuSubVecF
void Mp4HuSetVecF(Vec *dest, f32 x, f32 y, f32 z);
void Mp4HuSubVecF(Vec *dest, Vec *a, Vec *b);

/* ---- Globals (MP4 name -> what MP4 code must see) */
#define GWPlayerCfg mp4_GWPlayerCfg /* MP4-layout copy with MP4 character numbers (mp4_runtime.c) */
#define GWSystem mp4_GWSystem       /* MP4-layout SystemState kept by the MP4 layer */
#define GWPlayer GwPlayer           /* GW_PLAYER + MP4 field aliases (coin_win, coins, stars, ...) */
#define omcurovl mp4_omcurovl       /* MP4 overlay number of the running MP4 minigame */

/* ---- Functions */
#include "mp4compat_map.h"
#include "mp4_namespace.h"
#include "mp4_audio_stub.h"

/* ---- MP4 layer runtime (character mapping, launcher entry points) */
#include "mp4_runtime.h"

#endif
