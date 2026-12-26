/* Boo, who sells thefts at night to players who pass (boo.c): on boards with a "boo" line. */
#ifndef CUSTOM_BOARD_BOO_H
#define CUSTOM_BOARD_BOO_H

#include "../../../src/mp4/mod_board.h"

void BooCreate(const MODBOARDINFO *info);  /* once the spaces are read, and after a board script */
s16 BooSpaceGet(void);                     /* the space Boo is met on; 0 the board has none */
void BooMeet(int playerNo, s16 masuId);    /* the meeting itself */

#endif
