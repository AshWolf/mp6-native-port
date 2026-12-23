/* Chrismouth's happenings (village.c), run by happenings.c. */
#ifndef CUSTOM_BOARD_VILLAGE_H
#define CUSTOM_BOARD_VILLAGE_H

#include "dolphin.h"

void VillageCreate(void); /* once the spaces are read: also puts back an Extra Player still to come */
void BlinkRun(int playerNo, s16 masuId);
void PullRun(int playerNo, s16 masuId);
void ExtraRun(int playerNo, s16 masuId);
void GuestRun(int playerNo, s16 masuId);

#endif
