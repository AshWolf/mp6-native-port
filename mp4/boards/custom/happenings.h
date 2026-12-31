/* Named happenings: board events that run on chosen Happening spaces, from the "happening" lines of a
 * board's settings file (mod_board.h, MODBOARDHAPPENING). Happening spaces no line names keep the
 * built-in coin event. */
#ifndef CUSTOM_BOARD_HAPPENINGS_H
#define CUSTOM_BOARD_HAPPENINGS_H

#include "dolphin.h"
#include "../../../src/mp4/mod_board.h"

void HappeningsCreate(const MODBOARDINFO *info); /* once the spaces are read */
BOOL HappeningRun(int playerNo, s16 masuId);     /* FALSE: no event of its own here */

/* For the events themselves. */
float HappeningEase(int tick, int ticks);                /* 0..1, slow at both ends */
BOOL HappeningUsed(const char *name);                    /* the board has spaces that run it */
BOOL HappeningPlace(const char *name, HuVecF *pos);      /* a "place" line; FALSE: the board has none */
u8 *BoardSaveGet(void); /* board.c: BOARD_SCRIPT_SAVE_SIZE bytes that stay with the party, saved games too; NULL: a board script has them */
s16 BoardStarMove(void); /* board.c: the Star goes to another candidate nobody stands on; 0: it cannot */

#endif
