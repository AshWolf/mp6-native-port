/* The awakening (awaken.c): the scene that brings in the party's last night. */
#ifndef CUSTOM_BOARD_AWAKEN_H
#define CUSTOM_BOARD_AWAKEN_H

#include "../../../src/mp4/mod_board.h"

BOOL AwakenHas(const MODBOARDINFO *info); /* the board has somebody to wake */
BOOL AwakenTest(void);                    /* MP6_MOD_TEST_AWAKEN=1: it plays at the start of any turn 22 */
void AwakenCreate(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum); /* stages.c, at its end */
BOOL AwakenCamera(void);                  /* the scene has the camera */

#endif
