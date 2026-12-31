/* What Chrismouth's other files need of its script (village.c). */
#ifndef CUSTOM_BOARD_VILLAGE_H
#define CUSTOM_BOARD_VILLAGE_H

#include "dolphin.h"
#include "humath.h"

/* A soul given at the present shop: once a party, and only while the god sleeps. The Shy Guy has the player's next turn and
 * minigame; the player wears his mask until the god is awake and hands it back. */
BOOL SoulCan(int playerNo);
void SoulGive(int playerNo, const HuVecF *to);
BOOL ExtraIs(int playerNo); /* it is the Shy Guy, not the player */

#endif
