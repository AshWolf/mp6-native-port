/* A player taking another turn at once, for any custom board. */
#ifndef CUSTOM_BOARD_TURNS_H
#define CUSTOM_BOARD_TURNS_H

#include "dolphin.h"

void TurnAgainCreate(void);   /* a board that gives such turns, each time it is created */
void TurnAgain(int playerNo); /* during their turn: they have another one after it */

#endif
