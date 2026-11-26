/* Starlit MP4 layer: replacement for Mario Party 4's include/version.h.
 *
 * MP4 code is built for the USA Rev 1 disc (GMPE01_01, the MP4 decomp's VERSION index 1).
 * SHARED_SYM is empty: MP4 code is linked straight into the Starlit executable, there is no
 * DOL/REL (or Party Board DLL) split to export across. */
#ifndef _VERSION_H
#define _VERSION_H

#ifndef VERSION
#define VERSION 1 /* GMPE01_01 */
#endif

#define VERSION_NO_ENG0 0
#define VERSION_NO_ENG1 1
#define VERSION_NO_PAL0 2
#define VERSION_NO_PAL1 3
#define VERSION_NO_PAL2 4
#define VERSION_NO_JP 5

#define VERSION_ENG (VERSION == VERSION_NO_ENG0 || VERSION == VERSION_NO_ENG1)
#define VERSION_PAL (VERSION == VERSION_NO_PAL0 || VERSION == VERSION_NO_PAL1 || VERSION == VERSION_NO_PAL2)
#define VERSION_JP (VERSION == VERSION_NO_JP)
#define VERSION_NTSC (!VERSION_PAL)

#define VERSION_REV0 (VERSION == VERSION_NO_ENG0 || VERSION == VERSION_NO_PAL0 || VERSION == VERSION_NO_JP)
#define VERSION_REV1 (VERSION == VERSION_NO_PAL1)
#define VERSION_REV2 (VERSION == VERSION_NO_ENG1 || VERSION == VERSION_NO_PAL2)

#if VERSION_PAL
#define REFRESH_RATE 50
#define REFRESH_RATE_F 50.0f
#else
#define REFRESH_RATE 60
#define REFRESH_RATE_F 60.0f
#endif
#define REFRESH_RATE_OFF_BY_1 (REFRESH_RATE_F - 0.000005f)
#define REFRESH_FREQ (1.0f / REFRESH_RATE_F)

#define SHARED_SYM

#endif
