/* What comes loose by night and drifts off (loose.c): on boards with "loose" lines and stages with wake=. */
#ifndef CUSTOM_BOARD_LOOSE_H
#define CUSTOM_BOARD_LOOSE_H

#include "../../../src/mp4/mod_board.h"

void LooseCreate(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum); /* once the places are read */
void LooseKill(void); /* stages.c, with the board */

#endif
