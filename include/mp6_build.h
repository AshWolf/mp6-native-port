#pragma once

/* Shared by game, platform, and UI translation units. The build system
 * supplies the player setting. Standalone development tests use tools. */

/* Headless runners use scripted input even without the developer UI. So do
 * this fork's desktop builds (tools/build.py passes MP6_MODS_BUILD): its test
 * tools drive the windowed game with --input-script, MP6_TEST_* and the
 * control channel in src/gx/test_harness.c. */
#if defined(MP6_HEADLESS_BUILD) || defined(MP6_MODS_BUILD)
#define MP6_INPUT_SCRIPTS 1
#else
#define MP6_INPUT_SCRIPTS 0
#endif
