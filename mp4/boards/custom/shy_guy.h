/* MP4's Shy Guy, for any custom board (shy_guy.c). */
#ifndef CUSTOM_BOARD_SHY_GUY_H
#define CUSTOM_BOARD_SHY_GUY_H

#include "dolphin.h"
#include "game/board/object.h"

enum { SHY_IDLE = 1, SHY_WALK, SHY_MOT3, SHY_MOT4 }; /* his motions */

MBMODELID ShyGuyCreate(BOOL linkF); /* standing about; the board's own if its settings have a "shy_guy" line */

#endif
