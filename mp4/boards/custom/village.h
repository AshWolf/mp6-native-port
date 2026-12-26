/* Chrismouth's happenings (village.c), run by happenings.c. */
#ifndef CUSTOM_BOARD_VILLAGE_H
#define CUSTOM_BOARD_VILLAGE_H

#include "dolphin.h"
#include "game/board/object.h"

void VillageCreate(void); /* once the spaces are read */
/* The Extra Player outlasts the board, which goes away for minigames. Setup: before any player is
 * loaded. Kill: as the board goes. */
void ExtraSetup(void);
void ExtraKill(void);
MBMODELID VillagerCreate(void); /* a Shy Guy in a Santa hat, standing about (motions 1 idle, 2 walks, 3 and 4 his others) */
void BlinkRun(int playerNo, s16 masuId);
void PullRun(int playerNo, s16 masuId);
void ExtraRun(int playerNo, s16 masuId);
void GuestRun(int playerNo, s16 masuId);

#endif
