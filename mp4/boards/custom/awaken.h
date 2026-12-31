/* The awakening (awaken.c): the scene that brings in the party's last night. */
#ifndef CUSTOM_BOARD_AWAKEN_H
#define CUSTOM_BOARD_AWAKEN_H

#include "../../../src/mp4/mod_board.h"
#include "stages.h"

BOOL AwakenHas(const MODBOARDINFO *info); /* the board has somebody to wake */
extern const STAGENIGHT awakenNight;

#endif
