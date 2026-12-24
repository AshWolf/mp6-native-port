/* Chrismouth's happenings (village.c), run by happenings.c. */
#ifndef CUSTOM_BOARD_VILLAGE_H
#define CUSTOM_BOARD_VILLAGE_H

#include "dolphin.h"

void VillageCreate(void); /* once the spaces are read */
/* The Extra Player outlasts the board, which goes away for minigames. Setup: before any player is
 * loaded. Kill: as the board goes. */
void ExtraSetup(void);
void ExtraKill(void);
void BlinkRun(int playerNo, s16 masuId);
void PullRun(int playerNo, s16 masuId);
void ExtraRun(int playerNo, s16 masuId);
void GuestRun(int playerNo, s16 masuId);

#endif
