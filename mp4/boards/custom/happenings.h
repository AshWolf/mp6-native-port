/* Named happenings: board events that run on chosen Happening spaces, from the "happening" lines of a
 * board's settings file (mod_board.h, MODBOARDHAPPENING). Happening spaces no line names keep the
 * built-in coin event. */
#ifndef CUSTOM_BOARD_HAPPENINGS_H
#define CUSTOM_BOARD_HAPPENINGS_H

#include "dolphin.h"
#include "humath.h"
#include "../../../src/mp4/mod_board.h"

typedef struct {
    const char *name;                       /* as the settings file has it */
    void (*run)(int playerNo, s16 masuId);
    s16 (*space)(void);                     /* for one that is met on a space of its own, not on Happening spaces: that
                                             * space, 0 none. NULL: the settings say where */
} HAPPENING;

/* Once the spaces are read. scriptTbl: the board script's own, up to one without a name; NULL none. */
void HappeningsCreate(const MODBOARDINFO *info, const HAPPENING *scriptTbl);
BOOL HappeningRun(int playerNo, s16 masuId);     /* FALSE: no event of its own here */

/* For the events themselves. */
float HappeningEase(int tick, int ticks);                /* 0..1, slow at both ends */
BOOL HappeningUsed(const char *name);                    /* the board has spaces that run it */
BOOL HappeningPlace(const char *name, HuVecF *pos);      /* a "place" line; FALSE: the board has none */
s16 BoardStarMove(void); /* board.c: the Star goes to another candidate nobody stands on; 0: it cannot */

#endif
