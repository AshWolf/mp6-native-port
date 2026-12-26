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
/* A soul given at the present shop: once a party, and only while the god sleeps. The Shy Guy has the player's next turn and
 * minigame; the player wears his mask until the god is awake and hands it back. */
BOOL SoulCan(int playerNo);
void SoulGive(int playerNo, const HuVecF *to);
BOOL ExtraIs(int playerNo); /* it is the Shy Guy, not the player */
void BlinkRun(int playerNo, s16 masuId);
void PullRun(int playerNo, s16 masuId);
void ExtraRun(int playerNo, s16 masuId);
void GuestRun(int playerNo, s16 masuId);

#endif
