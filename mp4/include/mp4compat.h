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
 *  - Audio:        MP4 code's HuAud* calls play MP4's own sound bank (mp4_audio.h -> mp4_audio.c).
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

/* ---- Raw data numbers. Most MP4 code builds data numbers with DATA_MAKE_NUM(DATADIR_X, n), which
 *      mp4_datadir.h already puts in the MP4 range (dir >= MP4_DIR_BASE). Some minigames (m409,
 *      m418, m424, m425, m427, m433, m438, m453, m455, ...) write them as literals, e.g.
 *      Hu3DModelCreateFile(0x310011), often through arrays. Every engine entry point that takes a
 *      data number is wrapped here so a number below the MP4 range moves into it: MP4 code never
 *      means an MP6 directory. Idempotent for numbers already in range; -1 (none) passes through. */
static inline s32 Mp4DataNum(s32 dataNum)
{
    /* Directory 0 is left alone: below 0x10000 MP4 means "the character's motion n" (m410), and
     * DATADIR_E3SETUP is 0 in mp4_datadir.h for the same reason. */
    if (dataNum >= 0x10000 && ((u32)dataNum >> 16) < (u32)MP4_DIR_BASE) {
        return (s32)((u32)dataNum + ((u32)MP4_DIR_BASE << 16));
    }
    return dataNum;
}
#define HuDataReadChk(n) fn_80007738(Mp4DataNum(n))
#define HuDataDirRead(n) fn_800078C8(Mp4DataNum(n))
#define HuDataDirReadNum(n, num) HuDataDirReadNum(Mp4DataNum(n), (num))
#define HuDataDirReadAsync(n) fn_80007F20(Mp4DataNum(n))
#define HuDataDirReadNumAsync(n, num) fn_800080C8(Mp4DataNum(n), (num))
#define HuDataRead(n) fn_800082D0(Mp4DataNum(n))
#define HuDataReadNum(n, num) fn_80008634(Mp4DataNum(n), (num))
#define HuDataSelHeapRead(n, heap) fn_800089EC(Mp4DataNum(n), (heap))
#define HuDataSelHeapReadNum(n, num, heap) fn_80008DD0(Mp4DataNum(n), (num), (heap))
#define HuDataGetSize(n) fn_8000963C(Mp4DataNum(n))
#define HuDataDirClose(n) fn_800097F4(Mp4DataNum(n))
#define HuDataReadNumHeapShortForce(n, num, heap) fn_80009B04((u32)Mp4DataNum((s32)(n)), (num), (heap))
#define HuAR_DVDtoARAM(n) HuAR_DVDtoARAM((unsigned int)Mp4DataNum((s32)(n)))
#define HuAR_ARAMtoMRAMFileRead(n, num, heap) fn_8005607C((unsigned int)Mp4DataNum((s32)(n)), (num), (heap))
/* MP6 engine functions that load a file themselves from a data number MP4 code passes
 * (m410, m420, m443: espEntry(6357043, ...) == MGCONST file 0x33). */
#define espEntry(n, prio, bank) espEntry((unsigned int)Mp4DataNum((s32)(n)), (prio), (bank))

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

/* ---- Dolphin SDK: MP4 uses the MTX* names; Starlit implements the PSMTX* ones. Starlit's
 *      GXSetArray is the 3-argument GameCube one (dolphin_compat.h), so Party Board's
 *      5-argument GXSETARRAY drops the size and endianness arguments. */
#ifndef MTXReorder
#define MTXReorder PSMTXReorder
#endif
#ifndef MTXROMultVecArray
#define MTXROMultVecArray PSMTXROMultVecArray
#endif
#ifndef GXSETARRAY
#define GXSETARRAY(attr, data, size, stride, le) GXSetArray((attr), (data), (stride))
#endif

/* The GameCube's uncached view of memory, 0x40000000 higher, is not there on a PC: m415 copies the shadow picture
 * through it, and crashed unless something happened to be mapped at that address. */
#undef OSCachedToUncached
#undef OSUncachedToCached
#define OSCachedToUncached(caddr) ((void *)(caddr))
#define OSUncachedToCached(ucaddr) ((void *)(ucaddr))

/* ---- Globals (MP4 name -> what MP4 code must see) */
#define GWPlayerCfg mp4_GWPlayerCfg /* MP4-layout copy with MP4 character numbers (mp4_runtime.c) */
#define GWSystem mp4_GWSystem       /* MP4-layout SystemState kept by the MP4 layer */
#define GWGameStat mp4_GWGameStat   /* MP4 GameStat subset kept by the MP4 layer */
#define Hu3DShadowData (Hu3DShadowBuf[0]) /* MP4's single shadow = MP6's camera-0 shadow */
/* MP4 has 32 local lights, MP6 48, and m406/m425/m427 declare "extern HU3DLIGHT Hu3DLocalLight[32];"
 * themselves, which conflicts with MP6's declaration. Through this macro that line declares a
 * pointer to MP6's array instead (mp4_runtime.c), and Hu3DLocalLight[i] still indexes it. */
#define Hu3DLocalLight (*mp4_Hu3DLocalLightP)
extern HU3D_LIGHT (*mp4_Hu3DLocalLightP)[32];
/* Party Board's PC branches call DebugBreak() on code paths it hadn't verified (m404); that
 * would trap here, and the GameCube code path that follows is the one Starlit wants. */
#define DebugBreak() ((void)0)
/* MP4 text: every window entry point that takes a message number turns an MP4 MAKE_MESSID into a
 * pointer to MP4's own string (Mp4MessNum, mp4_runtime.c); pointers pass through. */
u32 Mp4MessNum(u32 mess);
void Mp4HuWinMesMaxSizeGet(s16 messCnt, HuVec2f *maxSize, ...);
#define HuWinMesSet(win, mess) HuWinMesSet((win), Mp4MessNum((u32)(mess)))
#define HuWinInsertMesSet(win, mess, index) HuWinInsertMesSet((win), Mp4MessNum((u32)(mess)), (index))
#define HuWinInsertMesSizeGet(mess, index) HuWinInsertMesSizeGet(Mp4MessNum((u32)(mess)), (index))
#define HuWinKeyWaitNumGet(mess) HuWinKeyWaitNumGet(Mp4MessNum((u32)(mess)))
#define HuWinMesPtrGet(mess) HuWinMesPtrGet(Mp4MessNum((u32)(mess)))
#define HuWinMesMaxSizeGet(cnt, size, ...) Mp4HuWinMesMaxSizeGet((cnt), (size), __VA_ARGS__)
/* MP4's reader-owned sprite animations (see Mp4HuSprAnimKill in mp4_runtime.c). */
#define HuSprAnimKill(anim) Mp4HuSprAnimKill(anim)
void Mp4HuSprAnimKill(ANIMDATA *anim);
/* Party Board's pointer-message window calls (m435's score text). Starlit keeps every pointer
 * below 4 GB and MP6 windows take a text pointer as the message number, so MP6's own calls do. */
#define HuWinInsertMesSetPtr(win, mess, index) HuWinInsertMesSet((win), (u32)(uintptr_t)(mess), (index))
#define HuWinInsertMesSizeGetPtr(mess, index) HuWinInsertMesSizeGet((u32)(uintptr_t)(mess), (index))
int sprintf(char *buf, const char *fmt, ...); /* m435 calls it without <stdio.h> */
#define GWPlayer GwPlayer           /* GW_PLAYER + MP4 field aliases (coin_win, coins, stars, ...) */
#define omcurovl mp4_omcurovl       /* MP4 overlay number of the running MP4 minigame */

/* ---- Functions */
#include "mp4compat_map.h"
#include "mp4_namespace.h"
#include "mp4_audio.h"

/* ---- MP4 layer runtime (character mapping, launcher entry points) */
#include "mp4_runtime.h"

#endif
