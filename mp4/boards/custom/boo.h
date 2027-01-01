/* Boo, who sells thefts at night to players who pass (boo.c): on boards with a "boo" line. */
#ifndef CUSTOM_BOARD_BOO_H
#define CUSTOM_BOARD_BOO_H

#include "../../../src/mp4/mod_board.h"

/* Once the spaces are read, and after a board script. hookF: it may take the board's move-end hook for itself; without,
 * the board script's own hook calls BooStep. met: a saved byte, as the board is set up anew after every minigame. */
void BooCreate(const MODBOARDINFO *info, BOOL hookF, u8 *met);
s16 BooSpaceGet(void);                     /* the space Boo is met on; 0 the board has none */
void BooMeet(int playerNo, s16 masuId);    /* the meeting itself */

/* After each step of a player's. */
void BooStep(int playerNo, s16 masuId);

#endif
