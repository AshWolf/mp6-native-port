/* MP6 native port -- REL "loader" bridge for the recovered menu/board DLLs,
 * PLUS the DVD entry points every OTHER path (real game data: fonts,
 * message tables, HSF models, sprites, ...) goes through.
 *
 * On real hardware, game/objdll.c's omDLLLink() reads a .rel FILE from DVD
 * (HuDvdDataReadDirect -> DVDOpen/DVDReadAsyncPrio) into memory, then calls
 * OSLink() to runtime-relocate it against the already-running DOL and
 * patch its OSModuleHeader.prolog/epilog fields from section-relative
 * offsets into absolute addresses, before finally calling
 * ((OMDLLPROLOG)module->prolog)().
 *
 * This port links the decompiled overlays' C sources DIRECTLY into the
 * game image instead of building real .rel binaries -- there is nothing
 * left to relocate, the linker already resolved everything. So this file
 * fakes just enough of that dance for game/objdll.c (unmodified decomp
 * code) to keep working as-is:
 *
 *   - DVDOpen() recognizes the known "dll/xxx.rel" paths (see
 *     include/ovl_table.h) and hands back a tiny synthetic file whose
 *     "length" is sizeof(OSModuleHeader) -- nothing else, since OSLink
 *     will be a no-op relocation (no sections to walk).
 *   - DVDReadAsyncPrio()/DVDReadPrio(), when the target file is one of
 *     those, fabricate a zeroed OSModuleHeader tagged with a sentinel ID
 *     identifying which DLL it is, instead of reading real disc bytes.
 *   - OSLink() recognizes the sentinel ID and writes the REAL, statically-
 *     linked (renamed -- see tools/build.py's per-TU -D_prolog=.../
 *     -D_epilog=... flags, which dodge the multiple-definition clash of
 *     every DLL otherwise defining `_prolog`/`_epilog`) function pointers
 *     into the header's .prolog/.epilog fields, exactly mimicking what a
 *     real relocation would have produced -- then returns TRUE.
 *
 * Every OTHER path resolves for real, over the extracted disc tree
 * (GP6E01/{sys/fst.bin,files/}) -- see src/dvd/dvd_files.c, which
 * owns the actual FST parsing/host-file I/O. This file checks the
 * synthetic paths FIRST, unconditionally, in every DVD entry point below;
 * only once a path/entrynum genuinely isn't one of those does it fall
 * through to mp6_dvd_*(). A path that's neither a synthetic DLL nor a real
 * FST entry still honestly returns "not found" -- game/dvd.c's
 * HuDvdDataReadWait callers hit their own OSPanic("File Open Error") when
 * that happens, which our hand-written OSPanic (src/null/
 * shims_manual.c) prints clearly and exits on, rather than hanging or
 * crashing obscurely.
 */
#include "dolphin.h"
#include "game/object.h"
#include "game/audio.h"
#include "game/process.h"
#include "game/mgdata.h"
#include "game/charman.h"
#include "game/board/main.h" /* forced board loads: party setup */
#include "game/flag.h"
#include "mp6_shim_log.h"
#include "mp6_dvd_files.h"
#include "mp6_boot.h"
#include "mp6_events.h" /* dll.bound game event, see mp6_dll_bridge_report_bound */
#include "mp6_minigame.h"
#include "mp6_gameplay_trace.h" /* MP6_TEST_FRAND_SEED */

/* Aurora's scene pipeline sets (include/aurora/gfx.h; headless: no-op stub
 * in src/null/shims_manual.c). Declared here because that header's C half
 * needs <stdbool.h>, the same seam console_stats.c uses. */
extern void aurora_set_pipeline_scene(uint32_t scene);

#include <string.h>
#include "mp6_save_endian.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef void (*VoidFunc)(void);

/* The decompiled DLLs' renamed prolog/epilog (see tools/build.py) and
 * ctors/dtors arrays. On real hardware these are linker-synthesized
 * static-initializer tables and empty for this plain-C code, but a real REL
 * is also loaded fresh on every visit. A native overlay stays linked, so each
 * module's prolog loop (`for (ctor = _ctors; *ctor != 0; ctor++)`) runs its
 * src/rel_state reset (include/mp6_rel_state.h) to restore that. */
extern int bootDll_prolog(void);
extern void bootDll_epilog(void);
extern void mp6_boot_reset(void);
const VoidFunc bootDll_ctors[] = { mp6_boot_reset, 0 };
const VoidFunc bootDll_dtors[] = { 0 };

extern int selmenuDll_prolog(void);
extern void selmenuDll_epilog(void);
extern void mp6_selmenu_reset(void);
const VoidFunc selmenuDll_ctors[] = { mp6_selmenu_reset, 0 };
const VoidFunc selmenuDll_dtors[] = { 0 };

extern int fileselDll_prolog(void);
extern void fileselDll_epilog(void);
extern void mp6_filesel_reset(void);
const VoidFunc fileselDll_ctors[] = { mp6_filesel_reset, 0 };
const VoidFunc fileselDll_dtors[] = { 0 };

/* mdseldll -- mode select, the overlay file-select unconditionally
 * proceeds to (omOvlCallEx(0x5d, ...) = ovl_table.h index 93). Compiled
 * from the decomp's src/REL/mdseldll/mdsel.c and bound for real, exactly
 * like the other overlays; same -D rename scheme (tools/build.py
 * REL_SOURCES) for the shared _prolog/_epilog/_ctors/_dtors/ObjectSetup
 * names. */
extern int mdselDll_prolog(void);
extern void mdselDll_epilog(void);
extern void mp6_mdsel_reset(void);
const VoidFunc mdselDll_ctors[] = { mp6_mdsel_reset, 0 };
const VoidFunc mdselDll_dtors[] = { 0 };

/* mdpartydll -- party-mode setup, the overlay mode select's own "Party
 * Mode" confirm proceeds to (mdsel.c: omOvlCall(DLL_mdpartydll, 0, 0) =
 * ovl_table.h index 91). Compiled from the decomp's
 * src/REL/mdpartydll/{mdparty.c,stage.c} and bound for real, exactly like
 * the other overlays; same -D rename scheme (tools/build.py REL_SOURCES)
 * for the shared _prolog/_epilog/_ctors/_dtors/ObjectSetup names. See
 * this port's own board_stub.c placeholder. */
extern int mdpartyDll_prolog(void);
extern void mdpartyDll_epilog(void);
extern void mp6_mdparty_reset(void);
const VoidFunc mdpartyDll_ctors[] = { mp6_mdparty_reset, 0 };
const VoidFunc mdpartyDll_dtors[] = { 0 };

/* Recovered party-results lifecycle; no unavailable-overlay return. */
extern int mdpresultDll_prolog(void);
extern void mdpresultDll_epilog(void);
extern void mp6_mdpresult_reset(void);
const VoidFunc mdpresultDll_ctors[] = { mp6_mdpresult_reset, 0 };
const VoidFunc mdpresultDll_dtors[] = { 0 };

/* w01Dll -- Towering Treetop. The recovered world01.c is linked into the
 * native image and retains the real REL lifecycle: its prolog walks this
 * module-local ctor table and calls its renamed ObjectSetup, which registers
 * MB1_Create/MB1_Kill with the shared board runtime. */
extern int w01Dll_prolog(void);
extern void w01Dll_epilog(void);
extern void w01Dll_ObjectSetup(void);
extern void mp6_w01_reset(void);
const VoidFunc w01Dll_ctors[] = { mp6_w01_reset, 0 };
const VoidFunc w01Dll_dtors[] = { 0 };

/* Keep the recovered minigame/menu-mode lifecycle in one inventory. The
 * fields used by the runtime table are {path, prolog, epilog, name, id}; the
 * prefix and ctor initializer are only needed to emit the linker-facing REL
 * symbols. A row therefore cannot acquire a path, binding, or report-name
 * mismatch by being edited in only one of those three places. */
extern void mp6_mdmini_reset_data(void);
extern void mp6_m629_reset(void);
extern void mp6_m627_reset(void);
extern void mp6_m664_reset(void);
extern void mp6_m658_reset(void);
extern void mp6_m636_reset(void);
extern void mp6_m643_reset(void);
extern void mp6_m649_reset(void);
extern void mp6_m667_reset(void);
extern void mp6_m646_reset(void);
extern void mp6_m675_reset(void);
extern void mp6_mgmrensho_reset(void);
extern void mp6_m662_reset(void);
extern void mp6_m631_reset(void);
extern void mp6_m625_reset(void);
extern void mp6_m644_reset(void);
extern void mp6_m680_reset(void);
extern void mp6_m609_reset(void);
extern void mp6_m619_reset(void);
extern void mp6_m647_reset(void);
extern void mp6_m660_reset(void);
extern void mp6_m617_reset(void);
extern void mp6_m620_reset(void);
extern void mp6_m642_reset(void);
extern void mp6_m665_reset(void);
extern void mp6_m666_reset(void);
extern void mp6_m613_reset(void);
extern void mp6_m626_reset(void);
extern void mp6_m674_reset(void);
extern void mp6_m676_reset(void);
extern void mp6_mgmtournament_reset(void);
extern void mp6_ttwars_reset(void);
extern void mp6_w03_reset(void);
extern void mp6_w04_reset(void);
extern void mp6_m616_reset(void);
extern void mp6_m670_reset(void);
extern void mp6_m602_reset(void);
extern void mp6_m608_reset(void);
extern void mp6_m612_reset(void);
extern void mp6_m618_reset(void);
extern void mp6_m621_reset(void);
extern void mp6_m630_reset(void);
extern void mp6_m632_reset(void);
extern void mp6_m635_reset(void);
extern void mp6_m637_reset(void);
extern void mp6_m638_reset(void);
extern void mp6_m640_reset(void);
extern void mp6_m650_reset(void);
extern void mp6_m651_reset(void);
extern void mp6_m656_reset(void);
extern void mp6_m657_reset(void);
extern void mp6_m633_reset(void);
extern void mp6_m659_reset(void);
extern void mp6_m668_reset(void);
#define MP6_M616_CTORS { mp6_m616_reset, 0 }
#define MP6_M670_CTORS { mp6_m670_reset, 0 }
extern void mp6_inst_reset(void);
extern void mp6_mgmfree_reset(void);
#define MP6_INST_CTORS { mp6_inst_reset, 0 }
#define MP6_MGMFREE_CTORS { mp6_mgmfree_reset, 0 }
#define MP6_M602_CTORS { mp6_m602_reset, 0 }
#define MP6_M608_CTORS { mp6_m608_reset, 0 }
#define MP6_M612_CTORS { mp6_m612_reset, 0 }
#define MP6_M618_CTORS { mp6_m618_reset, 0 }
#define MP6_M621_CTORS { mp6_m621_reset, 0 }
#define MP6_M630_CTORS { mp6_m630_reset, 0 }
#define MP6_M632_CTORS { mp6_m632_reset, 0 }
#define MP6_M635_CTORS { mp6_m635_reset, 0 }
#define MP6_M637_CTORS { mp6_m637_reset, 0 }
#define MP6_M638_CTORS { mp6_m638_reset, 0 }
#define MP6_M640_CTORS { mp6_m640_reset, 0 }
#define MP6_M650_CTORS { mp6_m650_reset, 0 }
#define MP6_M651_CTORS { mp6_m651_reset, 0 }
#define MP6_M656_CTORS { mp6_m656_reset, 0 }
#define MP6_M657_CTORS { mp6_m657_reset, 0 }
#define MP6_M633_CTORS { mp6_m633_reset, 0 }
#define MP6_M659_CTORS { mp6_m659_reset, 0 }
#define MP6_M668_CTORS { mp6_m668_reset, 0 }
#define MP6_MD_MINI_CTORS { mp6_mdmini_reset_data, 0 }
#define MP6_M629_CTORS { mp6_m629_reset, 0 }
#define MP6_M627_CTORS { mp6_m627_reset, 0 }
#define MP6_M664_CTORS { mp6_m664_reset, 0 }
#define MP6_M658_CTORS { mp6_m658_reset, 0 }
#define MP6_M636_CTORS { mp6_m636_reset, 0 }
#define MP6_M643_CTORS { mp6_m643_reset, 0 }
#define MP6_M649_CTORS { mp6_m649_reset, 0 }
#define MP6_M667_CTORS { mp6_m667_reset, 0 }
#define MP6_M646_CTORS { mp6_m646_reset, 0 }
#define MP6_M675_CTORS { mp6_m675_reset, 0 }
#define MP6_MGMRENSHO_CTORS { mp6_mgmrensho_reset, 0 }
#define MP6_M662_CTORS { mp6_m662_reset, 0 }
#define MP6_M631_CTORS { mp6_m631_reset, 0 }
#define MP6_M625_CTORS { mp6_m625_reset, 0 }
#define MP6_M644_CTORS { mp6_m644_reset, 0 }
#define MP6_M680_CTORS { mp6_m680_reset, 0 }
#define MP6_M609_CTORS { mp6_m609_reset, 0 }
#define MP6_M619_CTORS { mp6_m619_reset, 0 }
#define MP6_M647_CTORS { mp6_m647_reset, 0 }
#define MP6_M660_CTORS { mp6_m660_reset, 0 }
#define MP6_M617_CTORS { mp6_m617_reset, 0 }
#define MP6_M620_CTORS { mp6_m620_reset, 0 }
#define MP6_M642_CTORS { mp6_m642_reset, 0 }
#define MP6_M665_CTORS { mp6_m665_reset, 0 }
#define MP6_M666_CTORS { mp6_m666_reset, 0 }
#define MP6_M613_CTORS { mp6_m613_reset, 0 }
#define MP6_M626_CTORS { mp6_m626_reset, 0 }
#define MP6_M674_CTORS { mp6_m674_reset, 0 }
#define MP6_M676_CTORS { mp6_m676_reset, 0 }
#define MP6_MGMTOURNAMENT_CTORS { mp6_mgmtournament_reset, 0 }
#define MP6_TTWARS_CTORS { mp6_ttwars_reset, 0 }
#define MP6_W03_CTORS { mp6_w03_reset, 0 }
#define MP6_W04_CTORS { mp6_w04_reset, 0 }
#define MP6_OWNER_CTORS(prefix) { mp6_##prefix##_reset, 0 }

/* MP4: Mario Party 4 minigame modules compiled from MP4 source (starlit-src/mp4, tools/native_mp4.py).
 * Each is appended to ovl_table.h (compat/decomp/include/ovl_table.h.patch) so existing overlay IDs
 * keep their values. The constructor runs right before the module's ObjectSetup: it resets the
 * module's globals and starts the MP4 runtime (mp4/rel/<Module>/module.c, mp4/src/mp4_runtime.c). */
extern void mp4_m412_enter(void);
#define MP4_M412_CTORS { mp4_m412_enter, 0 }
extern void mp4_m428_enter(void);
#define MP4_M428_CTORS { mp4_m428_enter, 0 }
extern void mp4_m427_enter(void);
#define MP4_M427_CTORS { mp4_m427_enter, 0 }
extern void mp4_m425_enter(void);
#define MP4_M425_CTORS { mp4_m425_enter, 0 }
extern void mp4_m463_enter(void);
#define MP4_M463_CTORS { mp4_m463_enter, 0 }
extern void mp4_m462_enter(void);
#define MP4_M462_CTORS { mp4_m462_enter, 0 }
extern void mp4_m461_enter(void);
#define MP4_M461_CTORS { mp4_m461_enter, 0 }
extern void mp4_m460_enter(void);
#define MP4_M460_CTORS { mp4_m460_enter, 0 }
extern void mp4_m459_enter(void);
#define MP4_M459_CTORS { mp4_m459_enter, 0 }
extern void mp4_m458_enter(void);
#define MP4_M458_CTORS { mp4_m458_enter, 0 }
extern void mp4_m457_enter(void);
#define MP4_M457_CTORS { mp4_m457_enter, 0 }
extern void mp4_m453_enter(void);
#define MP4_M453_CTORS { mp4_m453_enter, 0 }
extern void mp4_m451_enter(void);
#define MP4_M451_CTORS { mp4_m451_enter, 0 }
extern void mp4_m450_enter(void);
#define MP4_M450_CTORS { mp4_m450_enter, 0 }
extern void mp4_m449_enter(void);
#define MP4_M449_CTORS { mp4_m449_enter, 0 }
extern void mp4_m448_enter(void);
#define MP4_M448_CTORS { mp4_m448_enter, 0 }
extern void mp4_m447_enter(void);
#define MP4_M447_CTORS { mp4_m447_enter, 0 }
extern void mp4_m446_enter(void);
#define MP4_M446_CTORS { mp4_m446_enter, 0 }
extern void mp4_m445_enter(void);
#define MP4_M445_CTORS { mp4_m445_enter, 0 }
extern void mp4_m442_enter(void);
#define MP4_M442_CTORS { mp4_m442_enter, 0 }
extern void mp4_m433_enter(void);
#define MP4_M433_CTORS { mp4_m433_enter, 0 }
extern void mp4_m406_enter(void);
#define MP4_M406_CTORS { mp4_m406_enter, 0 }
extern void mp4_m435_enter(void);
#define MP4_M435_CTORS { mp4_m435_enter, 0 }
extern void mp4_m415_enter(void);
#define MP4_M415_CTORS { mp4_m415_enter, 0 }
extern void mp4_m456_enter(void);
#define MP4_M456_CTORS { mp4_m456_enter, 0 }
extern void mp4_m455_enter(void);
#define MP4_M455_CTORS { mp4_m455_enter, 0 }
extern void mp4_m443_enter(void);
#define MP4_M443_CTORS { mp4_m443_enter, 0 }
extern void mp4_m440_enter(void);
#define MP4_M440_CTORS { mp4_m440_enter, 0 }
extern void mp4_m438_enter(void);
#define MP4_M438_CTORS { mp4_m438_enter, 0 }
extern void mp4_m437_enter(void);
#define MP4_M437_CTORS { mp4_m437_enter, 0 }
extern void mp4_m436_enter(void);
#define MP4_M436_CTORS { mp4_m436_enter, 0 }
extern void mp4_m432_enter(void);
#define MP4_M432_CTORS { mp4_m432_enter, 0 }
extern void mp4_m431_enter(void);
#define MP4_M431_CTORS { mp4_m431_enter, 0 }
extern void mp4_m409_enter(void);
#define MP4_M409_CTORS { mp4_m409_enter, 0 }
extern void mp4_m408_enter(void);
#define MP4_M408_CTORS { mp4_m408_enter, 0 }
extern void mp4_m441_enter(void);
#define MP4_M441_CTORS { mp4_m441_enter, 0 }
extern void mp4_m439_enter(void);
#define MP4_M439_CTORS { mp4_m439_enter, 0 }
extern void mp4_m434_enter(void);
#define MP4_M434_CTORS { mp4_m434_enter, 0 }
extern void mp4_m430_enter(void);
#define MP4_M430_CTORS { mp4_m430_enter, 0 }
extern void mp4_m429_enter(void);
#define MP4_M429_CTORS { mp4_m429_enter, 0 }
extern void mp4_m426_enter(void);
#define MP4_M426_CTORS { mp4_m426_enter, 0 }
extern void mp4_m424_enter(void);
#define MP4_M424_CTORS { mp4_m424_enter, 0 }
extern void mp4_m423_enter(void);
#define MP4_M423_CTORS { mp4_m423_enter, 0 }
extern void mp4_m422_enter(void);
#define MP4_M422_CTORS { mp4_m422_enter, 0 }
extern void mp4_m421_enter(void);
#define MP4_M421_CTORS { mp4_m421_enter, 0 }
extern void mp4_m420_enter(void);
#define MP4_M420_CTORS { mp4_m420_enter, 0 }
extern void mp4_m419_enter(void);
#define MP4_M419_CTORS { mp4_m419_enter, 0 }
extern void mp4_m417_enter(void);
#define MP4_M417_CTORS { mp4_m417_enter, 0 }
extern void mp4_m416_enter(void);
#define MP4_M416_CTORS { mp4_m416_enter, 0 }
extern void mp4_m414_enter(void);
#define MP4_M414_CTORS { mp4_m414_enter, 0 }
extern void mp4_m411_enter(void);
#define MP4_M411_CTORS { mp4_m411_enter, 0 }
extern void mp4_m410_enter(void);
#define MP4_M410_CTORS { mp4_m410_enter, 0 }
extern void mp4_m407_enter(void);
#define MP4_M407_CTORS { mp4_m407_enter, 0 }
extern void mp4_m405_enter(void);
#define MP4_M405_CTORS { mp4_m405_enter, 0 }
extern void mp4_m403_enter(void);
#define MP4_M403_CTORS { mp4_m403_enter, 0 }
extern void mp4_m402_enter(void);
#define MP4_M402_CTORS { mp4_m402_enter, 0 }
extern void mp4_m401_enter(void);
#define MP4_M401_CTORS { mp4_m401_enter, 0 }
extern void mp4_m418_enter(void);
#define MP4_M418_CTORS { mp4_m418_enter, 0 }
extern void mp4_m413_enter(void);
#define MP4_M413_CTORS { mp4_m413_enter, 0 }
/* MP4 boards rebuilt on MP6's board engine (mp4/boards/<board>/board.c, MP6-side code). */
extern void mp4w01_reset(void);
#define MP4_W01_CTORS { mp4w01_reset, 0 }
/* Custom board w30, built in Blender (mp4/boards/custom/board.c). */
extern void modw30_reset(void);
#include "../mp4/mod_board.h" /* custom boards w30-w39 */
#define MOD_W30_CTORS { modw30_reset, 0 }
/* MP7 8-player minigames (mp7/rel), rows written by porting/mg7port.py. */
/* mg7port begin */
#define MP7_CTORS { 0 }
#define MP7_MODULE_DLLS(X) \
    X(mp7m703, "dll/mp7m703dll.rel", mp7m703_prolog, mp7m703_epilog, "mp7m703dll", MP7M703, MP7_CTORS) \
    X(mp7m704, "dll/mp7m704dll.rel", mp7m704_prolog, mp7m704_epilog, "mp7m704dll", MP7M704, MP7_CTORS) \
    X(mp7m706, "dll/mp7m706dll.rel", mp7m706_prolog, mp7m706_epilog, "mp7m706dll", MP7M706, MP7_CTORS) \
    X(mp7m707, "dll/mp7m707dll.rel", mp7m707_prolog, mp7m707_epilog, "mp7m707dll", MP7M707, MP7_CTORS) \
    X(mp7m708, "dll/mp7m708dll.rel", mp7m708_prolog, mp7m708_epilog, "mp7m708dll", MP7M708, MP7_CTORS) \
    X(mp7m710, "dll/mp7m710dll.rel", mp7m710_prolog, mp7m710_epilog, "mp7m710dll", MP7M710, MP7_CTORS) \
    X(mp7m711, "dll/mp7m711dll.rel", mp7m711_prolog, mp7m711_epilog, "mp7m711dll", MP7M711, MP7_CTORS) \
    X(mp7m712, "dll/mp7m712dll.rel", mp7m712_prolog, mp7m712_epilog, "mp7m712dll", MP7M712, MP7_CTORS) \
    X(mp7m713, "dll/mp7m713dll.rel", mp7m713_prolog, mp7m713_epilog, "mp7m713dll", MP7M713, MP7_CTORS) \
    X(mp7m714, "dll/mp7m714dll.rel", mp7m714_prolog, mp7m714_epilog, "mp7m714dll", MP7M714, MP7_CTORS) \
    X(mp7m728, "dll/mp7m728dll.rel", mp7m728_prolog, mp7m728_epilog, "mp7m728dll", MP7M728, MP7_CTORS) \
    X(mp7m734, "dll/mp7m734dll.rel", mp7m734_prolog, mp7m734_epilog, "mp7m734dll", MP7M734, MP7_CTORS) \
    X(mp7m736, "dll/mp7m736dll.rel", mp7m736_prolog, mp7m736_epilog, "mp7m736dll", MP7M736, MP7_CTORS) \
    X(mp7m743, "dll/mp7m743dll.rel", mp7m743_prolog, mp7m743_epilog, "mp7m743dll", MP7M743, MP7_CTORS) \
    X(mp7m746, "dll/mp7m746dll.rel", mp7m746_prolog, mp7m746_epilog, "mp7m746dll", MP7M746, MP7_CTORS) \
    X(mp7m755, "dll/mp7m755dll.rel", mp7m755_prolog, mp7m755_epilog, "mp7m755dll", MP7M755, MP7_CTORS) \
    X(mp7m757, "dll/mp7m757dll.rel", mp7m757_prolog, mp7m757_epilog, "mp7m757dll", MP7M757, MP7_CTORS) \
    X(mp7m760, "dll/mp7m760dll.rel", mp7m760_prolog, mp7m760_epilog, "mp7m760dll", MP7M760, MP7_CTORS) \
    X(mp7m762, "dll/mp7m762dll.rel", mp7m762_prolog, mp7m762_epilog, "mp7m762dll", MP7M762, MP7_CTORS) \
    X(mp7m763, "dll/mp7m763dll.rel", mp7m763_prolog, mp7m763_epilog, "mp7m763dll", MP7M763, MP7_CTORS) \
    X(mp7m764, "dll/mp7m764dll.rel", mp7m764_prolog, mp7m764_epilog, "mp7m764dll", MP7M764, MP7_CTORS) \
    X(mp7m765, "dll/mp7m765dll.rel", mp7m765_prolog, mp7m765_epilog, "mp7m765dll", MP7M765, MP7_CTORS) \
    X(mp7m777, "dll/mp7m777dll.rel", mp7m777_prolog, mp7m777_epilog, "mp7m777dll", MP7M777, MP7_CTORS) \
    X(mp7m778, "dll/mp7m778dll.rel", mp7m778_prolog, mp7m778_epilog, "mp7m778dll", MP7M778, MP7_CTORS) \
    X(mp7m779, "dll/mp7m779dll.rel", mp7m779_prolog, mp7m779_epilog, "mp7m779dll", MP7M779, MP7_CTORS) \
    X(mp7m780, "dll/mp7m780dll.rel", mp7m780_prolog, mp7m780_epilog, "mp7m780dll", MP7M780, MP7_CTORS) \
    X(mp7m781, "dll/mp7m781dll.rel", mp7m781_prolog, mp7m781_epilog, "mp7m781dll", MP7M781, MP7_CTORS) \
    X(mp7m782, "dll/mp7m782dll.rel", mp7m782_prolog, mp7m782_epilog, "mp7m782dll", MP7M782, MP7_CTORS) \
    X(mp7m783, "dll/mp7m783dll.rel", mp7m783_prolog, mp7m783_epilog, "mp7m783dll", MP7M783, MP7_CTORS) \
    X(mp7m784, "dll/mp7m784dll.rel", mp7m784_prolog, mp7m784_epilog, "mp7m784dll", MP7M784, MP7_CTORS) \
    X(mp7m789, "dll/mp7m789dll.rel", mp7m789_prolog, mp7m789_epilog, "mp7m789dll", MP7M789, MP7_CTORS) \
    X(mp7m790, "dll/mp7m790dll.rel", mp7m790_prolog, mp7m790_epilog, "mp7m790dll", MP7M790, MP7_CTORS) \
    X(mp7m791, "dll/mp7m791dll.rel", mp7m791_prolog, mp7m791_epilog, "mp7m791dll", MP7M791, MP7_CTORS)
/* mg7port end */
#define MP4_MODULE_DLLS(X) \
    X(mp4m412, "dll/mp4m412dll.rel", mp4m412_prolog, mp4m412_epilog, "mp4m412dll", MP4M412, MP4_M412_CTORS) \
    X(mp4m428, "dll/mp4m428dll.rel", mp4m428_prolog, mp4m428_epilog, "mp4m428dll", MP4M428, MP4_M428_CTORS) \
    X(mp4m427, "dll/mp4m427dll.rel", mp4m427_prolog, mp4m427_epilog, "mp4m427dll", MP4M427, MP4_M427_CTORS) \
    X(mp4m425, "dll/mp4m425dll.rel", mp4m425_prolog, mp4m425_epilog, "mp4m425dll", MP4M425, MP4_M425_CTORS) \
    X(mp4m463, "dll/mp4m463dll.rel", mp4m463_prolog, mp4m463_epilog, "mp4m463dll", MP4M463, MP4_M463_CTORS) \
    X(mp4m462, "dll/mp4m462dll.rel", mp4m462_prolog, mp4m462_epilog, "mp4m462dll", MP4M462, MP4_M462_CTORS) \
    X(mp4m461, "dll/mp4m461dll.rel", mp4m461_prolog, mp4m461_epilog, "mp4m461dll", MP4M461, MP4_M461_CTORS) \
    X(mp4m460, "dll/mp4m460dll.rel", mp4m460_prolog, mp4m460_epilog, "mp4m460dll", MP4M460, MP4_M460_CTORS) \
    X(mp4m459, "dll/mp4m459dll.rel", mp4m459_prolog, mp4m459_epilog, "mp4m459dll", MP4M459, MP4_M459_CTORS) \
    X(mp4m458, "dll/mp4m458dll.rel", mp4m458_prolog, mp4m458_epilog, "mp4m458dll", MP4M458, MP4_M458_CTORS) \
    X(mp4m457, "dll/mp4m457dll.rel", mp4m457_prolog, mp4m457_epilog, "mp4m457dll", MP4M457, MP4_M457_CTORS) \
    X(mp4m453, "dll/mp4m453dll.rel", mp4m453_prolog, mp4m453_epilog, "mp4m453dll", MP4M453, MP4_M453_CTORS) \
    X(mp4m451, "dll/mp4m451dll.rel", mp4m451_prolog, mp4m451_epilog, "mp4m451dll", MP4M451, MP4_M451_CTORS) \
    X(mp4m450, "dll/mp4m450dll.rel", mp4m450_prolog, mp4m450_epilog, "mp4m450dll", MP4M450, MP4_M450_CTORS) \
    X(mp4m449, "dll/mp4m449dll.rel", mp4m449_prolog, mp4m449_epilog, "mp4m449dll", MP4M449, MP4_M449_CTORS) \
    X(mp4m448, "dll/mp4m448dll.rel", mp4m448_prolog, mp4m448_epilog, "mp4m448dll", MP4M448, MP4_M448_CTORS) \
    X(mp4m447, "dll/mp4m447dll.rel", mp4m447_prolog, mp4m447_epilog, "mp4m447dll", MP4M447, MP4_M447_CTORS) \
    X(mp4m446, "dll/mp4m446dll.rel", mp4m446_prolog, mp4m446_epilog, "mp4m446dll", MP4M446, MP4_M446_CTORS) \
    X(mp4m445, "dll/mp4m445dll.rel", mp4m445_prolog, mp4m445_epilog, "mp4m445dll", MP4M445, MP4_M445_CTORS) \
    X(mp4m442, "dll/mp4m442dll.rel", mp4m442_prolog, mp4m442_epilog, "mp4m442dll", MP4M442, MP4_M442_CTORS) \
    X(mp4m433, "dll/mp4m433dll.rel", mp4m433_prolog, mp4m433_epilog, "mp4m433dll", MP4M433, MP4_M433_CTORS) \
    X(mp4m406, "dll/mp4m406dll.rel", mp4m406_prolog, mp4m406_epilog, "mp4m406dll", MP4M406, MP4_M406_CTORS) \
    X(mp4m435, "dll/mp4m435dll.rel", mp4m435_prolog, mp4m435_epilog, "mp4m435dll", MP4M435, MP4_M435_CTORS) \
    X(mp4m415, "dll/mp4m415dll.rel", mp4m415_prolog, mp4m415_epilog, "mp4m415dll", MP4M415, MP4_M415_CTORS) \
    X(mp4m456, "dll/mp4m456dll.rel", mp4m456_prolog, mp4m456_epilog, "mp4m456dll", MP4M456, MP4_M456_CTORS) \
    X(mp4m455, "dll/mp4m455dll.rel", mp4m455_prolog, mp4m455_epilog, "mp4m455dll", MP4M455, MP4_M455_CTORS) \
    X(mp4m443, "dll/mp4m443dll.rel", mp4m443_prolog, mp4m443_epilog, "mp4m443dll", MP4M443, MP4_M443_CTORS) \
    X(mp4m440, "dll/mp4m440dll.rel", mp4m440_prolog, mp4m440_epilog, "mp4m440dll", MP4M440, MP4_M440_CTORS) \
    X(mp4m438, "dll/mp4m438dll.rel", mp4m438_prolog, mp4m438_epilog, "mp4m438dll", MP4M438, MP4_M438_CTORS) \
    X(mp4m437, "dll/mp4m437dll.rel", mp4m437_prolog, mp4m437_epilog, "mp4m437dll", MP4M437, MP4_M437_CTORS) \
    X(mp4m436, "dll/mp4m436dll.rel", mp4m436_prolog, mp4m436_epilog, "mp4m436dll", MP4M436, MP4_M436_CTORS) \
    X(mp4m432, "dll/mp4m432dll.rel", mp4m432_prolog, mp4m432_epilog, "mp4m432dll", MP4M432, MP4_M432_CTORS) \
    X(mp4m431, "dll/mp4m431dll.rel", mp4m431_prolog, mp4m431_epilog, "mp4m431dll", MP4M431, MP4_M431_CTORS) \
    X(mp4m409, "dll/mp4m409dll.rel", mp4m409_prolog, mp4m409_epilog, "mp4m409dll", MP4M409, MP4_M409_CTORS) \
    X(mp4m408, "dll/mp4m408dll.rel", mp4m408_prolog, mp4m408_epilog, "mp4m408dll", MP4M408, MP4_M408_CTORS) \
    X(mp4m441, "dll/mp4m441dll.rel", mp4m441_prolog, mp4m441_epilog, "mp4m441dll", MP4M441, MP4_M441_CTORS) \
    X(mp4m439, "dll/mp4m439dll.rel", mp4m439_prolog, mp4m439_epilog, "mp4m439dll", MP4M439, MP4_M439_CTORS) \
    X(mp4m434, "dll/mp4m434dll.rel", mp4m434_prolog, mp4m434_epilog, "mp4m434dll", MP4M434, MP4_M434_CTORS) \
    X(mp4m430, "dll/mp4m430dll.rel", mp4m430_prolog, mp4m430_epilog, "mp4m430dll", MP4M430, MP4_M430_CTORS) \
    X(mp4m429, "dll/mp4m429dll.rel", mp4m429_prolog, mp4m429_epilog, "mp4m429dll", MP4M429, MP4_M429_CTORS) \
    X(mp4m426, "dll/mp4m426dll.rel", mp4m426_prolog, mp4m426_epilog, "mp4m426dll", MP4M426, MP4_M426_CTORS) \
    X(mp4m424, "dll/mp4m424dll.rel", mp4m424_prolog, mp4m424_epilog, "mp4m424dll", MP4M424, MP4_M424_CTORS) \
    X(mp4m423, "dll/mp4m423dll.rel", mp4m423_prolog, mp4m423_epilog, "mp4m423dll", MP4M423, MP4_M423_CTORS) \
    X(mp4m422, "dll/mp4m422dll.rel", mp4m422_prolog, mp4m422_epilog, "mp4m422dll", MP4M422, MP4_M422_CTORS) \
    X(mp4m421, "dll/mp4m421dll.rel", mp4m421_prolog, mp4m421_epilog, "mp4m421dll", MP4M421, MP4_M421_CTORS) \
    X(mp4m420, "dll/mp4m420dll.rel", mp4m420_prolog, mp4m420_epilog, "mp4m420dll", MP4M420, MP4_M420_CTORS) \
    X(mp4m419, "dll/mp4m419dll.rel", mp4m419_prolog, mp4m419_epilog, "mp4m419dll", MP4M419, MP4_M419_CTORS) \
    X(mp4m417, "dll/mp4m417dll.rel", mp4m417_prolog, mp4m417_epilog, "mp4m417dll", MP4M417, MP4_M417_CTORS) \
    X(mp4m416, "dll/mp4m416dll.rel", mp4m416_prolog, mp4m416_epilog, "mp4m416dll", MP4M416, MP4_M416_CTORS) \
    X(mp4m414, "dll/mp4m414dll.rel", mp4m414_prolog, mp4m414_epilog, "mp4m414dll", MP4M414, MP4_M414_CTORS) \
    X(mp4m411, "dll/mp4m411dll.rel", mp4m411_prolog, mp4m411_epilog, "mp4m411dll", MP4M411, MP4_M411_CTORS) \
    X(mp4m410, "dll/mp4m410dll.rel", mp4m410_prolog, mp4m410_epilog, "mp4m410dll", MP4M410, MP4_M410_CTORS) \
    X(mp4m407, "dll/mp4m407dll.rel", mp4m407_prolog, mp4m407_epilog, "mp4m407dll", MP4M407, MP4_M407_CTORS) \
    X(mp4m405, "dll/mp4m405dll.rel", mp4m405_prolog, mp4m405_epilog, "mp4m405dll", MP4M405, MP4_M405_CTORS) \
    X(mp4m403, "dll/mp4m403dll.rel", mp4m403_prolog, mp4m403_epilog, "mp4m403dll", MP4M403, MP4_M403_CTORS) \
    X(mp4m402, "dll/mp4m402dll.rel", mp4m402_prolog, mp4m402_epilog, "mp4m402dll", MP4M402, MP4_M402_CTORS) \
    X(mp4m401, "dll/mp4m401dll.rel", mp4m401_prolog, mp4m401_epilog, "mp4m401dll", MP4M401, MP4_M401_CTORS) \
    X(mp4m418, "dll/mp4m418dll.rel", mp4m418_prolog, mp4m418_epilog, "mp4m418dll", MP4M418, MP4_M418_CTORS) \
    X(mp4m413, "dll/mp4m413dll.rel", mp4m413_prolog, mp4m413_epilog, "mp4m413dll", MP4M413, MP4_M413_CTORS) \
    X(mp4w01, "dll/mp4w01dll.rel", mp4w01_prolog, mp4w01_epilog, "mp4w01dll", MP4W01, MP4_W01_CTORS) \
    X(modw30, "dll/modw30dll.rel", modw30_prolog, modw30_epilog, "modw30dll", MODW30, MOD_W30_CTORS)
#define MP6_COVERAGE_DLLS(X) \
    X(mdmic, "dll/mdmicdll.rel", mdmic_prolog, mdmic_epilog, "mdmicdll", MDMIC, MP6_OWNER_CTORS(mdmic)) \
    X(mdsing, "dll/mdsingdll.rel", mdsing_prolog, mdsing_epilog, "mdsingdll", MDSING, MP6_OWNER_CTORS(mdsing)) \
    X(mgmbattle, "dll/mgmbattledll.rel", mgmbattle_prolog, mgmbattle_epilog, "mgmbattledll", MGMBATTLE, MP6_OWNER_CTORS(mgmbattle)) \
    X(mgmbingo, "dll/mgmbingodll.rel", mgmbingo_prolog, mgmbingo_epilog, "mgmbingodll", MGMBINGO, MP6_OWNER_CTORS(mgmbingo)) \
    X(mgmdecathlon, "dll/mgmdecathlondll.rel", mgmdecathlon_prolog, mgmdecathlon_epilog, "mgmdecathlondll", MGMDECATHLON, MP6_OWNER_CTORS(mgmdecathlon)) \
    X(w02, "dll/w02dll.rel", w02_prolog, w02_epilog, "w02dll", W02, MP6_OWNER_CTORS(w02)) \
    X(w05, "dll/w05dll.rel", w05_prolog, w05_epilog, "w05dll", W05, MP6_OWNER_CTORS(w05)) \
    X(w06, "dll/w06dll.rel", w06_prolog, w06_epilog, "w06dll", W06, MP6_OWNER_CTORS(w06)) \
    X(w10, "dll/w10dll.rel", w10_prolog, w10_epilog, "w10dll", W10, MP6_OWNER_CTORS(w10)) \
    X(w11, "dll/w11dll.rel", w11_prolog, w11_epilog, "w11dll", W11, MP6_OWNER_CTORS(w11)) \
    X(s01, "dll/s01dll.rel", s01_prolog, s01_epilog, "s01dll", S01, MP6_OWNER_CTORS(s01)) \
    X(s02, "dll/s02dll.rel", s02_prolog, s02_epilog, "s02dll", S02, MP6_OWNER_CTORS(s02)) \
    X(s03, "dll/s03dll.rel", s03_prolog, s03_epilog, "s03dll", S03, MP6_OWNER_CTORS(s03)) \
    X(actman, "dll/actmandll.rel", actman_prolog, actman_epilog, "actmandll", ACTMAN, MP6_OWNER_CTORS(actman)) \
    X(ending, "dll/endingdll.rel", ending_prolog, ending_epilog, "endingdll", ENDING, MP6_OWNER_CTORS(ending)) \
    X(meschk, "dll/meschkdll.rel", meschk_prolog, meschk_epilog, "meschkdll", MESCHK, MP6_OWNER_CTORS(meschk)) \
    X(micquiz, "dll/micquizdll.rel", micquiz_prolog, micquiz_epilog, "micquizdll", MICQUIZ, MP6_OWNER_CTORS(micquiz)) \
    X(micquizsel, "dll/micquizseldll.rel", micquizsel_prolog, micquizsel_epilog, "micquizseldll", MICQUIZSEL, MP6_OWNER_CTORS(micquizsel)) \
    X(miraclebook, "dll/miraclebookdll.rel", miraclebook_prolog, miraclebook_epilog, "miraclebookdll", MIRACLEBOOK, MP6_OWNER_CTORS(miraclebook)) \
    X(motchk, "dll/motchkdll.rel", motchk_prolog, motchk_epilog, "motchkdll", MOTCHK, MP6_OWNER_CTORS(motchk)) \
    X(opening, "dll/openingdll.rel", opening_prolog, opening_epilog, "openingdll", OPENING, MP6_OWNER_CTORS(opening)) \
    X(option, "dll/optiondll.rel", option_prolog, option_epilog, "optiondll", OPTION, MP6_OWNER_CTORS(option)) \
    X(result, "dll/resultdll.rel", result_prolog, result_epilog, "resultdll", RESULT, MP6_OWNER_CTORS(result)) \
    X(saf, "dll/safdll.rel", saf_prolog, saf_epilog, "safdll", SAF, MP6_OWNER_CTORS(saf)) \
    X(sequence, "dll/sequencedll.rel", sequence_prolog, sequence_epilog, "sequencedll", SEQUENCE, MP6_OWNER_CTORS(sequence)) \
    X(staff, "dll/staffdll.rel", staff_prolog, staff_epilog, "staffdll", STAFF, MP6_OWNER_CTORS(staff))
#define MP6_DECLARE_COVERAGE_RESET(prefix, path, prolog, epilog, name, id, ctor_init) \
    extern void mp6_##prefix##_reset(void);
MP6_COVERAGE_DLLS(MP6_DECLARE_COVERAGE_RESET)
#undef MP6_DECLARE_COVERAGE_RESET

#define MP6_RECOVERED_DLLS(X) \
    X(w04, "dll/w04dll.rel", w04_prolog, w04_epilog, "w04dll", W04, MP6_W04_CTORS) \
    X(w03, "dll/w03dll.rel", w03_prolog, w03_epilog, "w03dll", W03, MP6_W03_CTORS) \
    X(ttwars, "dll/ttwarsdll.rel", ttwars_prolog, ttwars_epilog, "ttwarsdll", TTWARS, MP6_TTWARS_CTORS) \
    X(m616Dll, "dll/m616dll.rel", m616Dll_prolog, m616Dll_epilog, "m616Dll", M616, MP6_M616_CTORS) \
    X(m670Dll, "dll/m670dll.rel", m670Dll_prolog, m670Dll_epilog, "m670Dll", M670, MP6_M670_CTORS) \
    X(m602, "dll/m602dll.rel", m602_prolog, m602_epilog, "m602dll", M602, MP6_M602_CTORS) \
    X(m608, "dll/m608dll.rel", m608_prolog, m608_epilog, "m608dll", M608, MP6_M608_CTORS) \
    X(m612, "dll/m612dll.rel", m612_prolog, m612_epilog, "m612dll", M612, MP6_M612_CTORS) \
    X(m618, "dll/m618dll.rel", m618_prolog, m618_epilog, "m618dll", M618, MP6_M618_CTORS) \
    X(m621, "dll/m621dll.rel", m621_prolog, m621_epilog, "m621dll", M621, MP6_M621_CTORS) \
    X(m627, "dll/m627dll.rel", m627_prolog, m627_epilog, "m627dll", M627, MP6_M627_CTORS) \
    X(m629, "dll/m629dll.rel", m629_prolog, m629_epilog, "m629dll", M629, MP6_M629_CTORS) \
    X(m630, "dll/m630dll.rel", m630_prolog, m630_epilog, "m630dll", M630, MP6_M630_CTORS) \
    X(m631, "dll/m631dll.rel", m631_prolog, m631_epilog, "m631dll", M631, MP6_M631_CTORS) \
    X(m632, "dll/m632dll.rel", m632_prolog, m632_epilog, "m632dll", M632, MP6_M632_CTORS) \
    X(m635, "dll/m635dll.rel", m635_prolog, m635_epilog, "m635dll", M635, MP6_M635_CTORS) \
    X(m636, "dll/m636dll.rel", m636_prolog, m636_epilog, "m636dll", M636, MP6_M636_CTORS) \
    X(m637, "dll/m637dll.rel", m637_prolog, m637_epilog, "m637dll", M637, MP6_M637_CTORS) \
    X(m638, "dll/m638dll.rel", m638_prolog, m638_epilog, "m638dll", M638, MP6_M638_CTORS) \
    X(m640, "dll/m640dll.rel", m640_prolog, m640_epilog, "m640dll", M640, MP6_M640_CTORS) \
    X(m650, "dll/m650dll.rel", m650_prolog, m650_epilog, "m650dll", M650, MP6_M650_CTORS) \
    X(m651, "dll/m651dll.rel", m651_prolog, m651_epilog, "m651dll", M651, MP6_M651_CTORS) \
    X(m656, "dll/m656dll.rel", m656_prolog, m656_epilog, "m656dll", M656, MP6_M656_CTORS) \
    X(m657, "dll/m657dll.rel", m657_prolog, m657_epilog, "m657dll", M657, MP6_M657_CTORS) \
    X(m633, "dll/m633dll.rel", m633_prolog, m633_epilog, "m633dll", M633, MP6_M633_CTORS) \
    X(m659, "dll/m659dll.rel", m659_prolog, m659_epilog, "m659dll", M659, MP6_M659_CTORS) \
    X(m643, "dll/m643dll.rel", m643_prolog, m643_epilog, "m643dll", M643, MP6_M643_CTORS) \
    X(m646, "dll/m646dll.rel", m646_prolog, m646_epilog, "m646dll", M646, MP6_M646_CTORS) \
    X(m649, "dll/m649dll.rel", m649_prolog, m649_epilog, "m649dll", M649, MP6_M649_CTORS) \
    X(m658, "dll/m658dll.rel", m658_prolog, m658_epilog, "m658dll", M658, MP6_M658_CTORS) \
    X(m664, "dll/m664dll.rel", m664_prolog, m664_epilog, "m664dll", M664, MP6_M664_CTORS) \
    X(m667, "dll/m667dll.rel", m667_prolog, m667_epilog, "m667dll", M667, MP6_M667_CTORS) \
    X(m668, "dll/m668dll.rel", m668_prolog, m668_epilog, "m668dll", M668, MP6_M668_CTORS) \
    X(m675, "dll/m675dll.rel", m675_prolog, m675_epilog, "m675dll", M675, MP6_M675_CTORS) \
    X(m662, "dll/m662dll.rel", m662_prolog, m662_epilog, "m662dll", M662, MP6_M662_CTORS) \
    X(m625, "dll/m625dll.rel", m625_prolog, m625_epilog, "m625dll", M625, MP6_M625_CTORS) \
    X(m644, "dll/m644dll.rel", m644_prolog, m644_epilog, "m644dll", M644, MP6_M644_CTORS) \
    X(m680, "dll/m680dll.rel", m680_prolog, m680_epilog, "m680dll", M680, MP6_M680_CTORS) \
    X(m613, "dll/m613dll.rel", m613_prolog, m613_epilog, "m613dll", M613, MP6_M613_CTORS) \
    X(m626, "dll/m626dll.rel", m626_prolog, m626_epilog, "m626dll", M626, MP6_M626_CTORS) \
    X(m674, "dll/m674dll.rel", m674_prolog, m674_epilog, "m674dll", M674, MP6_M674_CTORS) \
    X(m676, "dll/m676dll.rel", m676_prolog, m676_epilog, "m676dll", M676, MP6_M676_CTORS) \
    X(m609, "dll/m609dll.rel", m609_prolog, m609_epilog, "m609dll", M609, MP6_M609_CTORS) \
    X(m619, "dll/m619dll.rel", m619_prolog, m619_epilog, "m619dll", M619, MP6_M619_CTORS) \
    X(m647, "dll/m647dll.rel", m647_prolog, m647_epilog, "m647dll", M647, MP6_M647_CTORS) \
    X(m660, "dll/m660dll.rel", m660_prolog, m660_epilog, "m660dll", M660, MP6_M660_CTORS) \
    X(m617, "dll/m617dll.rel", m617_prolog, m617_epilog, "m617dll", M617, MP6_M617_CTORS) \
    X(m620, "dll/m620dll.rel", m620_prolog, m620_epilog, "m620dll", M620, MP6_M620_CTORS) \
    X(m642, "dll/m642dll.rel", m642_prolog, m642_epilog, "m642dll", M642, MP6_M642_CTORS) \
    X(m665, "dll/m665dll.rel", m665_prolog, m665_epilog, "m665dll", M665, MP6_M665_CTORS) \
    X(m666, "dll/m666dll.rel", m666_prolog, m666_epilog, "m666dll", M666, MP6_M666_CTORS) \
    X(mdmini, "dll/mdminidll.rel", mdmini_prolog, mdmini_epilog, "mdminidll", MDMINI, MP6_MD_MINI_CTORS) \
    X(mgmfree, "dll/mgmfreedll.rel", mgmfree_prolog, mgmfree_epilog, "mgmfreedll", MGMFREE, MP6_MGMFREE_CTORS) \
    X(mgmrensho, "dll/mgmrenshodll.rel", mgmrensho_prolog, mgmrensho_epilog, "mgmrenshodll", MGMRENSHO, MP6_MGMRENSHO_CTORS) \
    X(mgmtournament, "dll/mgmtournamentdll.rel", mgmtournament_prolog, mgmtournament_epilog, "mgmtournamentdll", MGMTOURNAMENT, MP6_MGMTOURNAMENT_CTORS) \
    X(inst, "dll/instdll.rel", inst_prolog, inst_epilog, "instdll", INST, MP6_INST_CTORS) \
    MP4_MODULE_DLLS(X) \
    MP7_MODULE_DLLS(X) \
    MP6_COVERAGE_DLLS(X)

#define MP6_ENUM_RECOVERED_DLL(prefix, path, prolog, epilog, name, id, ctor_init) MP6_DLL_##id,
enum {
    MP6_DLL_NONE = 0,
    MP6_DLL_BOOT,
    MP6_DLL_SELMENU,
    MP6_DLL_FILESEL,
    MP6_DLL_MDSEL,
    MP6_DLL_MDPARTY,
    MP6_DLL_W01,
    MP6_DLL_MINIGAME_STUB,
    MP6_DLL_MDPRESULT,
    MP6_RECOVERED_DLLS(MP6_ENUM_RECOVERED_DLL)
};
#undef MP6_ENUM_RECOVERED_DLL

#define MP6_DECLARE_RECOVERED_DLL(prefix, path, prolog, epilog, name, id, ctor_init) \
    extern int prolog(void); \
    extern void epilog(void); \
    const VoidFunc prefix##_ctors[] = ctor_init; \
    const VoidFunc prefix##_dtors[] = { 0 };
MP6_RECOVERED_DLLS(MP6_DECLARE_RECOVERED_DLL)
#undef MP6_DECLARE_RECOVERED_DLL

typedef struct {
    const char *path;
    int (*prolog)(void);
    void (*epilog)(void);
    const char *name;
    int id;
} Mp6RecoveredDll;

#define MP6_RECOVERED_DLL_ROW(prefix, path, prolog, epilog, name, id, ctor_init) \
    { path, &prolog, &epilog, name, MP6_DLL_##id },
static const Mp6RecoveredDll g_recoveredDlls[] = {
    MP6_RECOVERED_DLLS(MP6_RECOVERED_DLL_ROW)
};
#undef MP6_RECOVERED_DLL_ROW

static int mp6_dll_name_equal(const char *left, const char *right)
{
    while (*left && *right &&
           tolower((unsigned char)*left) == tolower((unsigned char)*right)) {
        ++left;
        ++right;
    }
    return *left == 0 && *right == 0;
}

static const Mp6RecoveredDll *mp6_recovered_dll_by_path(const char *path)
{
    size_t i;
    for (i = 0; i < sizeof(g_recoveredDlls) / sizeof(g_recoveredDlls[0]); i++) {
        if (mp6_dll_name_equal(path, g_recoveredDlls[i].path)) {
            return &g_recoveredDlls[i];
        }
    }
    return NULL;
}

static const Mp6RecoveredDll *mp6_recovered_dll_by_id(unsigned id)
{
    size_t i;
    for (i = 0; i < sizeof(g_recoveredDlls) / sizeof(g_recoveredDlls[0]); i++) {
        if ((unsigned)g_recoveredDlls[i].id == id) {
            return &g_recoveredDlls[i];
        }
    }
    return NULL;
}

/* Every not-yet-decompiled minigame DLL on the real disc. Matched by
 * FILENAME SHAPE ("m" + digits + "dll.rel", case-insensitive), not a
 * hardcoded list -- the real disc tree contains BOTH the contiguous
 * m601-m681/m699 range include/ovl_table.h's compiled-in table lists AND
 * 7 extra numeric IDs that exist as real disc files but are absent from
 * that table entirely (m433/m535/m541/m559/m562/m571/m580 -- presumably
 * loaded by some board's own direct filename construction rather than an
 * ovl_table.h lookup) -- a shape-based match handles either calling
 * convention identically, with no dependency on which one a given board
 * actually uses. Deliberately does NOT match "md*dll"/"mgm*dll"/"mic*dll"
 * (letters, not digits, right after the leading "m") -- those are
 * menu/quiz-select/etc. DLLs, a different family entirely, out of this
 * stub's scope (OSLink's catch-all below covers them instead). */
static BOOL is_minigame_stub_path(const char *path, char *nameOut, size_t nameOutSize)
{
    const char *slash = strrchr(path, '/');
    const char *base = slash ? slash + 1 : path;
    size_t i;
    size_t digitEnd;
    size_t len = strlen(base);

    if (len < 2 || (base[0] != 'm' && base[0] != 'M')) {
        return FALSE;
    }
    i = 1;
    while (i < len && isdigit((unsigned char)base[i])) {
        i++;
    }
    digitEnd = i;
    if (digitEnd == 1) {
        return FALSE; /* no digits at all right after 'm' -- not this family */
    }
    /* Remainder must be "dll.rel" / "Dll.rel" / "DLL.rel" (case-insensitive). */
    if (len - digitEnd != 7) {
        return FALSE;
    }
    if (tolower((unsigned char)base[digitEnd + 0]) != 'd' || tolower((unsigned char)base[digitEnd + 1]) != 'l' ||
        tolower((unsigned char)base[digitEnd + 2]) != 'l' || base[digitEnd + 3] != '.' ||
        tolower((unsigned char)base[digitEnd + 4]) != 'r' || tolower((unsigned char)base[digitEnd + 5]) != 'e' ||
        tolower((unsigned char)base[digitEnd + 6]) != 'l') {
        return FALSE;
    }
    if (nameOut && nameOutSize > 0) {
        size_t copyLen = len < nameOutSize - 1 ? len : nameOutSize - 1;
        memcpy(nameOut, base, copyLen);
        nameOut[copyLen] = '\0';
    }
    return TRUE;
}

/* 0 when starting this overlay would only bring up the minigame stub below. */
int mp6_ovl_playable(long ovl)
{
    const char *name = mp6_event_ovl_name(ovl);
    char path[64];
    if (name == NULL || snprintf(path, sizeof(path), "dll/%s.rel", name) >= (int)sizeof(path)) return 1;
    return mp6_recovered_dll_by_path(path) != NULL || !is_minigame_stub_path(path, NULL, 0);
}

/* Set by synth_dll_for_path the instant a minigame-stub path is
 * recognized; read by mp6_minigame_stub_prolog (called later, with no
 * arguments of its own -- OMDLLPROLOG is BOOL(*)(void), matching every
 * other DLL's real prolog signature) so its banner can name the actual
 * requested file, not just "a minigame". Single-slot: this port loads at
 * most one DLL at a time in every reachable path so far (matching
 * MP6_DLL_BOOT/SELMENU/FILESEL's own one-at-a-time synthetic scheme). */
static char g_minigameStubName[64] = "(unknown)";

/* Defer the return until the overlay manager has finished starting this DLL.
 * A child must yield once; calling omOvlReturnEx from the prolog would tear
 * down an overlay before omcurdll has been assigned. */
static void mp6_minigame_stub_return_child(void)
{
    HuPrcVSleep();
    /* Tell the player here, on the black screen where the game would have
     * started. The UI takes the notice on its next frame and holds it open;
     * without a launcher UI (automation, straight boots) nothing takes it,
     * so give up after a few frames instead of waiting. */
    mp6_unavailable_overlay_announce();
    for (int frame = 0; frame < 4 && mp6_unavailable_notice_pending(); ++frame) HuPrcVSleep();
    while (mp6_unavailable_notice_open()) HuPrcVSleep();
    mp6_unavailable_overlay_return();
    /* The overlay manager normally deletes this child during the return. */
    for (;;) HuPrcVSleep();
}

static BOOL mp6_minigame_stub_prolog(void)
{
    HUPROCESS *returnProcess;
    printf("[STUB] module '%s' not yet available -- returning to the previous supported screen.\n",
           g_minigameStubName);
    fflush(stdout);
    mp6_dll_stub_black_screen_active = 1;
    returnProcess = HuPrcChildCreate(mp6_minigame_stub_return_child, 0x100, 0x1000, 0,
                            HuPrcCurrentGet());
    if (returnProcess == NULL) {
        /* Without this child omWatchOverlayProc's ChildWatch loop never
         * yields and pins the game thread at 100% CPU.  Report prolog
         * failure instead of claiming a usable placeholder. */
        mp6_dll_stub_black_screen_active = 0;
        fprintf(stderr, "[STUB] could not allocate the minigame placeholder process\n");
        return FALSE;
    }
    return TRUE;
}

static void mp6_minigame_stub_epilog(void)
{
    /* Drop the temporary black frame when the overlay manager returns. */
    printf("[STUB] minigame '%s' epilog -- clearing black-screen placeholder\n", g_minigameStubName);
    fflush(stdout);
    mp6_dll_stub_black_screen_active = 0;
}

/* Side table: DVDOpen tags a DVDFileInfo* with which synthetic DLL it is;
 * DVDReadAsyncPrio/DVDReadPrio/DVDClose consult it by pointer identity.
 * (DVDFileInfo has no spare field we can safely repurpose without risking
 * a real field game/dvd.c also reads, so a small side table is cleaner.) */
#define MP6_MAX_OPEN_SYNTH 8
static struct { DVDFileInfo *key; int dll; } g_openSynth[MP6_MAX_OPEN_SYNTH];

static int synth_dll_for_path(const char *path)
{
    if (strcmp(path, "dll/bootdll.rel") == 0) return MP6_DLL_BOOT;
    if (strcmp(path, "dll/selmenuDLL.rel") == 0) return MP6_DLL_SELMENU;
    if (strcmp(path, "dll/fileseldll.rel") == 0) return MP6_DLL_FILESEL;
    /* Exact path string per game/ovllist.c's own `DLL(name)` macro
     * expansion, `{ "dll/" #name ".rel", 0 }` of ovl_table.h's
     * DLL(mdseldll) entry -- all lowercase, unlike selmenuDLL above. */
    if (strcmp(path, "dll/mdseldll.rel") == 0) return MP6_DLL_MDSEL;
    /* Same DLL(name) macro expansion, ovl_table.h line 92 =
     * DLL(mdpartydll) = index 91 -- all lowercase again. */
    if (strcmp(path, "dll/mdpartydll.rel") == 0) return MP6_DLL_MDPARTY;
    if (strcmp(path, "dll/mdpresultdll.rel") == 0) return MP6_DLL_MDPRESULT;
    /* ovl_table.h's DLL(w01dll) expansion is exactly this lowercase path. */
    if (strcmp(path, "dll/w01dll.rel") == 0) return MP6_DLL_W01;
    /* mdseldll calls Star Bank through this overlay, but the native port has
     * no recovered mdbankdll implementation.  Route the missing module
     * through the existing unavailable-overlay lifecycle instead of letting
     * HuDvdDataReadDirect() panic on a real-FST miss.  Keep the requested path
     * in the shared stub label so the log names the rejected call, and do not
     * synthesize any Star Bank state or menu behavior here. */
    if (strcmp(path, "dll/mdbankdll.rel") == 0) {
        snprintf(g_minigameStubName, sizeof(g_minigameStubName), "%s", path);
        return MP6_DLL_MINIGAME_STUB;
    }
    {
        const Mp6RecoveredDll *recovered = mp6_recovered_dll_by_path(path);
        if (recovered != NULL) {
            return recovered->id;
        }
    }
    if (is_minigame_stub_path(path, g_minigameStubName, sizeof(g_minigameStubName))) {
        return MP6_DLL_MINIGAME_STUB;
    }
    return MP6_DLL_NONE;
}

static void synth_tag(DVDFileInfo *f, int dll)
{
    int i;
    for (i = 0; i < MP6_MAX_OPEN_SYNTH; i++) {
        if (g_openSynth[i].key == NULL || g_openSynth[i].key == f) {
            g_openSynth[i].key = f;
            g_openSynth[i].dll = dll;
            return;
        }
    }
    fprintf(stderr, "[WARN] dll_bridge: synth-file table full, dropping tag for %p\n", (void *)f);
}

static int synth_lookup(DVDFileInfo *f)
{
    int i;
    for (i = 0; i < MP6_MAX_OPEN_SYNTH; i++) {
        if (g_openSynth[i].key == f) return g_openSynth[i].dll;
    }
    return MP6_DLL_NONE;
}

static void synth_untag(DVDFileInfo *f)
{
    int i;
    for (i = 0; i < MP6_MAX_OPEN_SYNTH; i++) {
        if (g_openSynth[i].key == f) {
            g_openSynth[i].key = NULL;
            g_openSynth[i].dll = MP6_DLL_NONE;
            return;
        }
    }
}

BOOL DVDOpen(char *fileName, DVDFileInfo *fileInfo)
{
    MP6_LOG_ONCE("DVD", "DVDOpen");
    memset(fileInfo, 0, sizeof(*fileInfo));
    {
        int dll = synth_dll_for_path(fileName);
        if (dll != MP6_DLL_NONE) {
            fileInfo->length = sizeof(OSModuleHeader);
            synth_tag(fileInfo, dll);
            printf("[BOOT] DVDOpen: synthetic REL bridge for \"%s\"\n", fileName);
            return TRUE;
        }
    }
    /* Real disc file, served over the extracted GP6E01/files/ tree -- see
     * src/dvd/dvd_files.c. Honestly returns FALSE ("not found") if
     * fileName isn't a real FST entry, or is one but the extracted file
     * is missing. */
    if (mp6_dvd_open_by_path(fileName, fileInfo)) {
        return TRUE;
    }
    printf("[BOOT] DVDOpen: \"%s\" not found (not a synthetic REL path, not a real FST entry)\n", fileName);
    return FALSE;
}

static void fill_fake_module_header(void *addr, s32 length, int dll)
{
    OSModuleHeader *hdr = (OSModuleHeader *)addr;
    if ((size_t)length < sizeof(OSModuleHeader)) {
        memset(addr, 0, (size_t)length);
        return;
    }
    memset(hdr, 0, sizeof(*hdr));
    hdr->info.id = (OSModuleID)(0xD11C0000u + (unsigned)dll);
    /* Everything else (numSections, bssSize, prolog/epilog offsets, ...)
     * stays 0 -- OSLink() below never walks sections, it just recognizes
     * info.id and writes the real function pointers directly. */
}

BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio)
{
    MP6_LOG_ONCE("DVD", "DVDReadAsyncPrio");
    (void)prio;
    {
        int dll = synth_lookup(fileInfo);
        if (dll != MP6_DLL_NONE) {
            (void)offset;
            fill_fake_module_header(addr, length, dll);
            if (callback) callback(length, fileInfo);
            return TRUE;
        }
    }
    /* Real file, completes synchronously (see src/dvd/dvd_files.c's
     * header comment for why every reachable caller in this slice
     * tolerates that) -- the callback has already fired and `addr`
     * already holds the bytes by the time this returns. */
    if (mp6_dvd_read(fileInfo, addr, length, offset)) {
        if (callback) callback(length, fileInfo);
        return TRUE;
    }
    if (callback) callback(DVD_RESULT_FATAL_ERROR, fileInfo);
    return FALSE;
}

BOOL DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio)
{
    MP6_LOG_ONCE("DVD", "DVDReadPrio");
    (void)prio;
    {
        int dll = synth_lookup(fileInfo);
        if (dll != MP6_DLL_NONE) {
            (void)offset;
            fill_fake_module_header(addr, length, dll);
            return TRUE;
        }
    }
    return mp6_dvd_read(fileInfo, addr, length, offset);
}

BOOL DVDClose(DVDFileInfo *f)
{
    MP6_LOG_ONCE("DVD", "DVDClose");
    synth_untag(f);
    mp6_dvd_close(f); /* no-op if f isn't one of ITS open handles */
    return TRUE;
}

s32 DVDGetDriveStatus(void)
{
    MP6_LOG_ONCE("DVD", "DVDGetDriveStatus");
    /* A constant, never-changing "fine" status so game/dvd.c's
     * HuDvdErrorWatch() (which only acts on a CHANGE in status) never
     * fires any of its error branches. See this file's header comment. */
    return 0;
}

BOOL DVDFastOpen(s32 entrynum, DVDFileInfo *fileInfo)
{
    MP6_LOG_ONCE("DVD", "DVDFastOpen");
    memset(fileInfo, 0, sizeof(*fileInfo));
    /* Entrynum-only open (no path string) -- there's no synthetic-REL
     * path here at all (the fake DLLs are only ever opened by literal
     * path string, see DVDOpen above), so this is entirely real-FST
     * territory. entrynum comes from a prior real
     * DVDConvertPathToEntrynum() call the caller cached (e.g. game/data.c's
     * HuDataInit() populates DataDirStat[].entryNum this way). */
    return mp6_dvd_open_by_entrynum(entrynum, fileInfo);
}

s32 DVDCancel(volatile DVDCommandBlock *block)
{
    MP6_LOG_ONCE("DVD", "DVDCancel");
    (void)block;
    return 0;
}

BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback)
{
    MP6_LOG_ONCE("DVD", "DVDCancelAsync");
    (void)block;
    (void)callback;
    return TRUE;
}

s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block)
{
    MP6_LOG_ONCE("DVD", "DVDGetCommandBlockStatus");
    (void)block;
    return 0;
}

s32 DVDConvertPathToEntrynum(char *pathPtr)
{
    /* game/data.c's HuDataInit() calls this once per entry in a compiled-in
     * table of every data/*.bin path the game knows about (248 of them),
     * purely to sanity-check "does this path exist on the disc" up front:
     * on any -1 it OSPanics immediately, before main()'s loop ever reaches
     * omMasterInit or the first HuPrcCall tick. Resolution is real, against
     * the disc's own FST (src/dvd/dvd_files.c); every one of those 248
     * DATADIR() paths resolves against this disc's fst.bin, so HuDataInit's
     * panic-on-(-1) never fires on a complete extraction. A path that's
     * genuinely NOT on the disc still honestly returns -1, exactly like
     * real hardware would. */
    MP6_LOG_ONCE("DVD", "DVDConvertPathToEntrynum");
    return mp6_dvd_path_to_entrynum(pathPtr);
}

/* One place that both prints the existing "[BOOT] OSLink: bound X prolog/
 * epilog" line (unchanged wording -- docs/W01_INTEGRATION.md's pass oracle
 * greps for it verbatim) and publishes it as a `dll.bound` game event
 * (include/mp6_events.h). Posting from here rather than relying on
 * shims_manual.c's OSReport tap because these lines are printf, not
 * OSReport -- a direct post at the seam that already knows the fact is
 * both cheaper and impossible to desynchronise from the printed text. */
static void mp6_dll_bridge_report_bound(const char *moduleName)
{
    printf("[BOOT] OSLink: bound %s prolog/epilog\n", moduleName);
    mp6_event_post("dll.bound", 0, moduleName);
}

BOOL OSLink(OSModuleInfo *newModule, void *bss)
{
    MP6_LOG_ONCE("OS", "OSLink");
    (void)bss;
    /* Tell the renderer which scene (overlay) is loading: it builds the
     * shaders recorded for that scene now, on its compile threads, while the
     * scene loads -- before its first frames need them (unified pipeline
     * cache, compat/aurora/base/0088; docs/SHADER_CACHE.md). */
    aurora_set_pipeline_scene((u32)omcurovl);
    {
        OSModuleHeader *hdr = (OSModuleHeader *)newModule; /* info is the 1st member */
        unsigned dll = (unsigned)(hdr->info.id - 0xD11C0000u);
        const Mp6RecoveredDll *recovered = mp6_recovered_dll_by_id(dll);
        if (recovered != NULL) {
            hdr->prolog = (u32)(uintptr_t)recovered->prolog;
            hdr->epilog = (u32)(uintptr_t)recovered->epilog;
            mp6_dll_bridge_report_bound(recovered->name);
            return TRUE;
        }
        switch (dll) {
            case MP6_DLL_BOOT:
                hdr->prolog = (u32)(uintptr_t)&bootDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&bootDll_epilog;
                mp6_dll_bridge_report_bound("bootDll");
                return TRUE;
            case MP6_DLL_SELMENU:
                hdr->prolog = (u32)(uintptr_t)&selmenuDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&selmenuDll_epilog;
                mp6_dll_bridge_report_bound("selmenuDll");
                return TRUE;
            case MP6_DLL_FILESEL:
                hdr->prolog = (u32)(uintptr_t)&fileselDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&fileselDll_epilog;
                mp6_dll_bridge_report_bound("fileselDll");
                return TRUE;
            case MP6_DLL_MDSEL:
                /* Real mode select. The default: catch-all below still
                 * covers everything not decompiled (the mdXXXdll mode
                 * overlays this menu itself calls next, in particular). */
                hdr->prolog = (u32)(uintptr_t)&mdselDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&mdselDll_epilog;
                mp6_dll_bridge_report_bound("mdselDll");
                return TRUE;
            case MP6_DLL_MDPARTY:
                /* Real party-mode setup. The default: catch-all below
                 * still covers everything not decompiled (the board DLLs
                 * this setup flow itself calls next, in particular). */
                hdr->prolog = (u32)(uintptr_t)&mdpartyDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&mdpartyDll_epilog;
                mp6_dll_bridge_report_bound("mdpartyDll");
                return TRUE;
            case MP6_DLL_MDPRESULT:
                hdr->prolog = (u32)(uintptr_t)&mdpresultDll_prolog;
                hdr->epilog = (u32)(uintptr_t)&mdpresultDll_epilog;
                mp6_dll_bridge_report_bound("mdpresultDll");
                return TRUE;
            case MP6_DLL_W01:
                hdr->prolog = (u32)(uintptr_t)&w01Dll_prolog;
                hdr->epilog = (u32)(uintptr_t)&w01Dll_epilog;
                mp6_dll_bridge_report_bound("w01Dll");
                return TRUE;
            case MP6_DLL_MINIGAME_STUB:
                hdr->prolog = (u32)(uintptr_t)&mp6_minigame_stub_prolog;
                hdr->epilog = (u32)(uintptr_t)&mp6_minigame_stub_epilog;
                printf("[BOOT] OSLink: bound minigame-stub prolog/epilog for '%s'\n", g_minigameStubName);
                mp6_event_post("dll.bound", 0, "minigame-stub");
                return TRUE;
            default:
                /* Catch-all for ANY module id this switch doesn't
                 * recognize: bind the same black-screen stub
                 * prolog/epilog as the minigame family. Without this, an
                 * unrecognized overlay's header would carry real,
                 * un-relocated disc bytes straight through as its
                 * prolog/epilog pointers -- a guaranteed wild jump the
                 * instant objdll.c calls
                 * `((OMDLLPROLOG)dll->module->prolog)()` (a raw,
                 * GC-address-shaped value used as an x86_64 function
                 * pointer). A generic catch-all covers every
                 * not-yet-decompiled DLL uniformly regardless of filename
                 * shape, instead of extending is_minigame_stub_path's
                 * name-pattern allowlist one name at a time. The adjacent,
                 * unmodified decomp OSReport (`objdll>Link DLL:%s`)
                 * already names the file in the log immediately before
                 * this line, so nothing is lost by this branch itself only
                 * logging the raw id. */
                fprintf(stderr, "[WARN] OSLink: unrecognized module id 0x%08x -- treating as a "
                        "not-yet-decompiled module, same graceful stub as the minigame family\n",
                        (unsigned)hdr->info.id);
                hdr->prolog = (u32)(uintptr_t)&mp6_minigame_stub_prolog;
                hdr->epilog = (u32)(uintptr_t)&mp6_minigame_stub_epilog;
                snprintf(g_minigameStubName, sizeof(g_minigameStubName), "id 0x%08x", (unsigned)hdr->info.id);
                return TRUE;
        }
    }
}

BOOL OSUnlink(OSModuleInfo *oldModule)
{
    MP6_LOG_ONCE("OS", "OSUnlink");
    (void)oldModule;
    return TRUE;
}

/* The storage behind mp6_boot.h's extern declaration -- read every frame
 * by src/gx/aurora_bridge.c's VIWaitForRetrace (Aurora build) to
 * force a black clear. Starts 0 (no effect) so every normal scenario
 * (opening/title/file-select) is completely unaffected; only a real (or
 * test-forced) minigame-stub prolog ever sets it. */
volatile int mp6_dll_stub_black_screen_active = 0;

/* Test-only forced-load hook -- see mp6_boot.h's own comment for the full
 * rationale. Accepts MP6_TEST_LOAD_DLL as a bare name ("m601Dll"), a name
 * with extension ("m601Dll.rel"), or a full path ("dll/m601Dll.rel") --
 * normalizes to the one shape synth_dll_for_path/DVDOpen actually expect
 * (a "dll/"-prefixed, ".rel"-suffixed path, matching every real caller in
 * this codebase, e.g. "dll/fileseldll.rel" above) so this exercises the
 * EXACT SAME code path a real (future, not-yet-decompiled) board's own
 * omDLLLink call would, not a parallel/simplified test-only shortcut. */
/* Exercise the real overlay manager, not a prolog called out of context. */
static OMOVL g_forcedTestOverlay;
extern s32 rnd_seed; /* game/main.c: rand8 state */
static void mp6_dll_bridge_selftest_teams(OMOVL overlay)
{
    /* Forced-load tests bypass Free Play's player/team picker. Derive valid
     * team slots from the game's metadata, never from a list of module IDs.
     * Normal menu launches do not call this fixture. */
    int game = MgNoGet(overlay);
    if (game < 0) return;
    int type = MgDataTbl[game].type;
    if (type != MG_TYPE_1VS3 && type != MG_TYPE_2VS2 && type != MG_TYPE_KETTOU) return;
    for (int player = 0; player < GW_PLAYER_MAX; ++player) {
        /* A duel has two participants, not three players sharing team 1.
         * Inactive slots must not create duplicate player/controller records. */
        GwPlayerConf[player].grpNo = type == MG_TYPE_KETTOU ? (player < 2 ? player : 2)
                                  : type == MG_TYPE_2VS2 ? player / 2 : player != 0;
    }
}

void mp6_test_party_load(void);

/* A forced board load skips Party Mode's setup, and the board quits straight
 * to the results screen without it. Set up a computer-only party on that board
 * first (the native-coverage probe's recipe), so tools that visit every
 * module -- tools/generate_shader_seed.py -- can play boards too. */
static void mp6_dll_bridge_selftest_board(OMOVL overlay)
{
    int board;
    if (overlay == DLL_mdpartydll && getenv("MP6_TEST_PARTY_LOAD") != NULL) GwCommon.saveEnableF = TRUE;
    switch (overlay) {
    case DLL_w01dll: board = 0; break;
    case DLL_w02dll: board = 1; break;
    case DLL_w03dll: board = 2; break;
    case DLL_w04dll: board = 3; break;
    case DLL_w05dll: board = 4; break;
    case DLL_w06dll: board = 5; break;
    case DLL_s01dll: board = 6; break;
    case DLL_s02dll: board = 7; break;
    case DLL_s03dll: board = 8; break;
    case DLL_w10dll: board = 9; break;
    case DLL_w11dll: board = 10; break;
    case DLL_mp4w01dll: board = 0; break; /* MP4: rebuilt board, uses slot 0's tables for now */
    case DLL_modw30dll: board = -1; break; /* custom board: its settings name the slot */
    default: return;
    }
    mbSavePartyInit(FALSE, TRUE, 0, 20, 0, 0, 0, 0);
    if (board < 0) {
        /* Custom board: MP6_MOD_BOARD=n (or 3n) picks w3n, else the first one found. The
         * board module falls back the same way when n does not exist. */
        const char *env = getenv("MP6_MOD_BOARD");
        int n = env != NULL && env[0] != 0 ? atoi(env) : -1;
        if (n >= 30) n -= 30;
        if (ModBoardInfoGet(n) == NULL) n = ModBoardListBoard(0);
        memset(GwSystem.boardWork, 0, sizeof(GwSystem.boardWork));
        ModBoardActiveSet(n);
        board = ModBoardBaseGet(n);
    }
    GwSystem.boardNo = board;
    _ClearFlag(FLAG_BOARD_SAVEINIT);
    /* MP6_TEST_BOARD_QUICK=1: skip the board's opening (star intro, turn
     * order) the way the game's own board-debug flag does, so a test is
     * at the first turn within seconds. */
    if (getenv("MP6_TEST_BOARD_QUICK") != NULL) {
        _SetFlag(FLAG_BOARD_DEBUG);
    }
    /* MP6_TEST_BOARD_NIGHT=1: start at night, for boards whose events
     * differ by time of day (E. Gadd's Garage's capsule exchange). */
    if (getenv("MP6_TEST_BOARD_NIGHT") != NULL) {
        GwSystem.curTime = 1;
    }
    for (int player = 0; player < GW_PLAYER_MAX; ++player) {
        GwPlayer[player].charNo = GwPlayerConf[player].charNo;
        GwPlayer[player].padNo = GwPlayerConf[player].padNo;
        /* MP6_TEST_BOARD_HUMAN=1: player one is a person (so Start opens the
         * pause menu, which a computer-only party never allows). */
        GwPlayer[player].comF = !(player == 0 && getenv("MP6_TEST_BOARD_HUMAN") != NULL);
        /* Instructions, results and the minigame itself read the player
         * type from GwPlayerConf, as Party Mode's setup leaves it. Keep
         * both in step, or a computer board player is a human in its
         * minigame (and instructions wait for that pad's Start). */
        GwPlayerConf[player].type = GwPlayer[player].comF ? GW_PLAYER_TYPE_COM
                                                          : GW_PLAYER_TYPE_MAN;
        GwPlayer[player].comDif = 1;
        GwPlayer[player].team = 0;
    }
    /* MP6_TEST_BOARD_COINS=a,b,c,d: starting coins per player, so a test
     * can steer coin-ranked computer choices (duel opponents, steals). */
    const char *coins = getenv("MP6_TEST_BOARD_COINS");
    for (int player = 0; coins && *coins && player < GW_PLAYER_MAX; ++player) {
        GwPlayer[player].coin = (s16)atoi(coins);
        coins = strchr(coins, ',');
        if (coins) ++coins;
    }
    mp6_test_party_load();
}

/* MP6_TEST_PARTY_SAVE=file keeps a copy of what the game saves after each turn (game/saveload.c);
 * MP6_TEST_PARTY_LOAD=file starts the board from one, as "Continue" does: what a party looks like
 * after the game was closed. On a board it skips the menus; with Party Mode (mdpartydll) forced
 * instead, the menu offers it as the saved game, and "Continue" is the real one. */
#define PARTY_BYTES (sizeof(GW_SYSTEM) + GW_PLAYER_MAX * sizeof(GW_PLAYER))

void mp6_test_party_save(void)
{
    static unsigned char data[PARTY_BYTES];
    const char *path = getenv("MP6_TEST_PARTY_SAVE");
    FILE *f = path != NULL && *path ? fopen(path, "wb") : NULL;
    if (f == NULL) return;
    mp6_save_system_to_be(data, &GwSystem);
    for (int player = 0; player < GW_PLAYER_MAX; ++player)
        mp6_save_player_to_be(data + sizeof(GW_SYSTEM) + player * sizeof(GW_PLAYER), &GwPlayer[player]);
    fwrite(data, 1, sizeof(data), f);
    fclose(f);
    printf("[TEST] party saved after turn %d\n", GwSystem.turnNo);
}

void mp6_test_party_load(void)
{
    static unsigned char data[PARTY_BYTES];
    const char *path = getenv("MP6_TEST_PARTY_LOAD");
    FILE *f = path != NULL && *path ? fopen(path, "rb") : NULL;
    size_t size = f != NULL ? fread(data, 1, sizeof(data), f) : 0;
    if (f != NULL) fclose(f);
    if (size != sizeof(data)) return;
    mp6_save_system_from_be(&GwSystem, data);
    for (int player = 0; player < GW_PLAYER_MAX; ++player) {
        mp6_save_player_from_be(&GwPlayer[player], data + sizeof(GW_SYSTEM) + player * sizeof(GW_PLAYER));
        GwPlayerConf[player].charNo = GwPlayer[player].charNo;
        GwPlayerConf[player].padNo = GwPlayer[player].padNo;
        GwPlayerConf[player].comDif = GwPlayer[player].comDif;
        GwPlayerConf[player].type = GwPlayer[player].comF ? GW_PLAYER_TYPE_COM : GW_PLAYER_TYPE_MAN;
    }
    _SetFlag(FLAGNUM(FLAG_GROUP_COMMON, 35));
    printf("[TEST] party loaded: turn %d of %d\n", GwSystem.turnNo, GwSystem.turnMax);
}

int mp6_test_masu_type(int type)
{
    static int forced = -2;
    if (forced == -2) {
        const char *env = getenv("MP6_TEST_MASU_TYPE");
        forced = env && *env ? atoi(env) : -1;
    }
    return forced >= 0 ? forced : type;
}

int mp6_test_mg_battle(void)
{
    static int forced = -1;
    if (forced < 0) {
        const char *env = getenv("MP6_TEST_MG_BATTLE");
        forced = env && *env && *env != '0';
    }
    return forced;
}

/* A ported (MP4) minigame stages its own characters' motion sets in ARAM (Mp4MinigameBegin), but
 * a board's mgcall has already put MP6's in (about 1.1 MB per character). Together they overflow
 * ARAM for the bigger MP4 games (GOOOOOOOAL!! after a board Battle: "Can't ARAM Allocated", then
 * a fatal sprite load). The MP4 game never uses MP6's, so they are set aside while it runs and
 * put back as it ends (Mp4MinigameEnd), before the results screen or the board needs them. */
static u32 mp6_char_motions_released;
void mp6_char_motions_release(void)
{
    for (s16 charNo = 0; charNo < CHARNO_MAX; ++charNo) {
        if (CharMotionAMemPGet(charNo)) {
            CharMotionClose(charNo);
            mp6_char_motions_released |= 1u << charNo;
        }
    }
}
void mp6_char_motions_restore(void)
{
    for (s16 charNo = 0; charNo < CHARNO_MAX; ++charNo) {
        if (mp6_char_motions_released & (1u << charNo)) {
            CharMotionInit(charNo);
        }
    }
    mp6_char_motions_released = 0;
}

/* A forced results or instructions load needs the party state a board leaves
 * behind (without it the results screen returns at once). MP6_TEST_MG_NO
 * picks the MgDataTbl entry (default 0, a 4-player game) and
 * MP6_TEST_RESULT_TEAMS=1 the team variant. */
static void mp6_dll_bridge_selftest_minigame_flow(OMOVL overlay)
{
    const char *mg = getenv("MP6_TEST_MG_NO");
    if (overlay == DLL_mdpresultdll) {
        /* The party results ceremony: bonus stars on, four distinct places
         * so every rank's exit (the winner's flight, the others' falls)
         * plays. */
        mbSavePartyInit(getenv("MP6_TEST_RESULT_TEAMS") != NULL, TRUE, 0, 20, 0, 0, 0, 0);
        for (int player = 0; player < GW_PLAYER_MAX; ++player) {
            GwPlayer[player].charNo = GwPlayerConf[player].charNo;
            GwPlayer[player].comF = TRUE;
            GwPlayerConf[player].type = GW_PLAYER_TYPE_COM;
            GwPlayer[player].team = player / 2;
            GwPlayer[player].star = 6 - player * 2;
            GwPlayer[player].coin = 10 + player * 7;
            /* One bonus star each for players 1-3 (minigame coins, orbs
             * used, ? spaces), so every award flies to a single winner. */
            GwPlayer[player].coinTotalMg = player == 0 ? 90 : 10;
            GwPlayer[player].capsuleUseNum = player == 1 ? 9 : 1;
            GwPlayer[player].hatenaMasuNum = player == 2 ? 9 : 1;
        }
        return;
    }
    if (overlay != DLL_resultdll && overlay != DLL_instdll) return;
    mbSavePartyInit(getenv("MP6_TEST_RESULT_TEAMS") != NULL, TRUE, 0, 20, 0, 0, 0, 0);
    GwSystem.mgNo = mg ? atoi(mg) : 0;
    for (int player = 0; player < GW_PLAYER_MAX; ++player) {
        GwPlayer[player].charNo = GwPlayerConf[player].charNo;
        /* Player one is a person, so the screen waits for A. */
        GwPlayer[player].comF = player != 0;
        GwPlayerConf[player].type = player ? GW_PLAYER_TYPE_COM : GW_PLAYER_TYPE_MAN;
        GwPlayer[player].team = player / 2;
        GwPlayer[player].coin = 10 + player * 7;
        GwPlayer[player].mgCoin = player == 1 ? 10 : 0;
    }
}

/* Every real route into a minigame (Mini-Game mode's menu, a board's
 * mgcall) first moves each player's character motion archive into ARAM.
 * Without that, CharMotionCreate reads the whole archive into HEAP_DVD and
 * keeps it there, and modules that create many motions for all four
 * players (Daft Rafts, Insectiride) exhaust the 5 MB heap at Extra Memory
 * x1. Do the same here before a forced minigame load. */
static void mp6_dll_bridge_selftest_char_motions(OMOVL overlay)
{
    int game = MgNoGet(overlay);
    if (game < 0) return;
    /* Ported minigames (MG_FLAG_PORTED) stage their own characters in Mp4MinigameBegin; this
     * asynchronous MP6 transfer would race with their synchronous MP4 data loads. */
    if (MgDataTbl[game].flag & MG_FLAG_PORTED) return;
    for (int player = 0; player < GW_PLAYER_MAX; ++player) {
        /* The menu copies the picks into GwPlayer before this, as here. */
        GwPlayer[player].charNo = GwPlayerConf[player].charNo;
        CharMotionInitAsync((s16)GwPlayer[player].charNo);
    }
}

/* MP6_TEST_CHARS=a,b,c,d: the four players' characters (CHARNO_* numbers),
 * so tools that record what a scene draws can cover every character (the
 * shader seed recorder rotates them across its runs). */
static void mp6_dll_bridge_selftest_chars(void)
{
    const char *chars = getenv("MP6_TEST_CHARS");
    for (int player = 0; chars && *chars && player < GW_PLAYER_MAX; ++player) {
        GwPlayerConf[player].charNo = (s16)atoi(chars);
        chars = strchr(chars, ',');
        if (chars) ++chars;
    }
}

/* MP6_TEST_ALL_COM=<0-3>: every minigame player is a computer at that
 * difficulty, so a forced minigame plays itself the same way each run.
 * MP6_TEST_FRAND_SEED=<n>: pin the shared random stream (otherwise seeded
 * from the clock) and rand8 as the minigame is called. Together they make a
 * forced minigame repeatable for tools/gameplay_view_check.py. */
static void mp6_dll_bridge_selftest_repeatable(OMOVL overlay)
{
    const char *com = getenv("MP6_TEST_ALL_COM");
    const char *seed = getenv("MP6_TEST_FRAND_SEED");
    if (com && *com && MgNoGet(overlay) >= 0) {
        for (int player = 0; player < GW_PLAYER_MAX; ++player) {
            GwPlayerConf[player].type = GW_PLAYER_TYPE_COM;
            GwPlayerConf[player].comDif = (s16)atoi(com);
            GwPlayer[player].comF = TRUE;
            GwPlayer[player].comDif = (s16)atoi(com);
        }
    }
    if (seed && *seed) {
        u32 value = (u32)strtoul(seed, NULL, 0);
        mp6_frand_seed_set(value ? value : 1);
        rnd_seed = (s32)value;
    }
}

static void mp6_dll_bridge_selftest_child(void)
{
    do { HuPrcVSleep(); } while (omcurovl == DLL_NONE || fadeStat);
    printf("[DLLSTUB-TEST] calling overlay %d through omOvlCallEx\n", (int)g_forcedTestOverlay);
    fflush(stdout);
    mp6_dll_bridge_selftest_chars();
    mp6_dll_bridge_selftest_minigame_flow(g_forcedTestOverlay);
    mp6_dll_bridge_selftest_board(g_forcedTestOverlay);
    mp6_dll_bridge_selftest_teams(g_forcedTestOverlay);
    mp6_dll_bridge_selftest_char_motions(g_forcedTestOverlay);
    mp6_dll_bridge_selftest_repeatable(g_forcedTestOverlay);
    if (!getenv("MP6_TEST_LOAD_DLL_HOLD")) {
        mp6_max_ticks = (int)mp6_tick_count + 600;
        mp6_ticks_unlimited = 0;
    }
    omOvlCallEx(g_forcedTestOverlay, TRUE, 0, 0);
    for (;;) HuPrcVSleep();
}

void mp6_dll_bridge_selftest_check_env(void)
{
    static int checked;
    const char *raw;
    char name[64];
    size_t length;
    int overlay;
    if (checked) return;
    raw = getenv("MP6_TEST_LOAD_DLL");
    if (!raw || !raw[0]) { checked = 1; return; }
    /* Do not interrupt the one-shot boot initialization. */
    if (omcurovl == DLL_NONE || omcurovl == DLL_bootdll) return;
    checked = 1;
    if (strncmp(raw, "dll/", 4) == 0) raw += 4;
    length = strlen(raw);
    if (length >= sizeof(name)) return;
    for (size_t i = 0; i <= length; ++i) name[i] = (char)tolower((unsigned char)raw[i]);
    if (length > 4 && strcmp(name + length - 4, ".rel") == 0) name[length - 4] = 0;
    for (overlay = 0; ; ++overlay) {
        const char *candidate = mp6_event_ovl_name(overlay);
        if (!candidate) break;
        if (mp6_dll_name_equal(candidate, name)) {
            g_forcedTestOverlay = (OMOVL)overlay;
            if (!HuPrcChildCreate(mp6_dll_bridge_selftest_child, 0x100, 0x2000, 0,
                                  HuPrcCurrentGet())) {
                fprintf(stderr, "[DLLSTUB-TEST] could not create test process\n");
            }
            return;
        }
    }
    fprintf(stderr, "[DLLSTUB-TEST] unknown overlay: %s\n", name);
}
