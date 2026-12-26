/* The present shop (present.c): on boards with a "present" line in their settings file. */
#ifndef CUSTOM_BOARD_PRESENT_H
#define CUSTOM_BOARD_PRESENT_H

#include "../../../src/mp4/mod_board.h"

void PresentCreate(const MODBOARDINFO *info); /* once the spaces are read */
void PresentRun(int playerNo, s16 masuId);
void PresentGift(int playerNo, const HuVecF *from); /* the god's, out of the air there */
BOOL GodAwake(void); /* the party's last night has begun */
s16 PresentSpaceGet(void); /* 0: the board has none */

#endif
