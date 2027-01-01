/* A custom board's own words (lines.c): data/<board>_lines.txt in the mod folder. */
#ifndef CUSTOM_BOARD_LINES_H
#define CUSTOM_BOARD_LINES_H

#include "dolphin.h"

void LinesCreate(void); /* after the board's greeting is set: the file's own takes its place */
BOOL LinesNightKeeper(void); /* the file has the Shy Guy mind the shops by day too */
void LinesCeremony(int n);   /* the closing ceremony of a party on board n: its words, if the file has any */

#endif
