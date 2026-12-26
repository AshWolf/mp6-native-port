/* The night's ice breaks (ice.c): a part of the awakening scene (awaken.c). */
#ifndef CUSTOM_BOARD_ICE_H
#define CUSTOM_BOARD_ICE_H

#include "../../../src/mp4/mod_board.h"

#define ICE_LOOSE 126.0f /* ticks after the first crack: from here on the sheet is IceDraw's, and falls apart */

/* Once per scene. x, z: where he presses against it, on the flat board; what the ice looks like is taken from the night's models. */
void IceMake(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum, float x, float z);
/* t: ticks since the first crack. dark: 0..1, how dark the scene is. True while there is anything to see. */
BOOL IceDraw(s16 hook, Mtx view, float t, float dark);

#endif
