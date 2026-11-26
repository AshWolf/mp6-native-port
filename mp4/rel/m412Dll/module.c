/* Starlit MP4 layer: native module unit for MP4 m412 (Mr. Blizzard's Brigade).
 *
 * The MP4 source (main.c, an unchanged copy) is compiled through this unit so its file-scope
 * state can be reset: a native overlay stays linked between visits, unlike a freshly loaded REL.
 * src/os/dll_bridge.c defines this module's _ctors table ({ mp4_m412_enter, 0 }) and an empty
 * _dtors; executor.c's _prolog runs _ctors before ObjectSetup. Compiled with the module's
 * namespace -D flags (tools/native_mp4.py: fn_1_*, lbl_1_*, _prolog -> mp4m412_prolog, ...). */
#include "main.c"

#include "mp4_runtime.h"
#include "mp6_rel_state.h"

#define MP4_M412_BSS(X) \
    X(lbl_1_bss_7A0) X(lbl_1_bss_79E) X(lbl_1_bss_79C) X(lbl_1_bss_798) X(lbl_1_bss_794) \
    X(lbl_1_bss_790) X(lbl_1_bss_780) X(lbl_1_bss_77C) X(lbl_1_bss_778) X(lbl_1_bss_774) \
    X(lbl_1_bss_4D4) X(lbl_1_bss_33C) X(lbl_1_bss_2F8) X(lbl_1_bss_278) X(lbl_1_bss_274) \
    X(lbl_1_bss_268) X(lbl_1_bss_25C) X(lbl_1_bss_250) X(lbl_1_bss_13C) X(lbl_1_bss_28) \
    X(lbl_1_bss_24) X(lbl_1_bss_18) X(lbl_1_bss_C) X(lbl_1_bss_0)
#define MP4_M412_DATA(X) \
    X(lbl_1_data_0) X(lbl_1_data_20) X(lbl_1_data_40) X(lbl_1_data_60) X(lbl_1_data_78) \
    X(lbl_1_data_298) X(lbl_1_data_310) X(lbl_1_data_340) X(lbl_1_data_348)
MP6_REL_RESET_DEFINE(mp4_m412_reset, MP4_M412_BSS, MP4_M412_DATA)

/* Module entry (run by _prolog before ObjectSetup). */
void mp4_m412_enter(void)
{
    mp4_m412_reset();
    Mp4MinigameBegin(DLL_m412dll);
}
