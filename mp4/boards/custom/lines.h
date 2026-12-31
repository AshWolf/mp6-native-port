/* A custom board's own words (lines.c): data/<board>_lines.txt in the mod folder. */
#ifndef CUSTOM_BOARD_LINES_H
#define CUSTOM_BOARD_LINES_H

#include "dolphin.h"

void LinesCreate(void); /* after the board's greeting is set: the file's own takes its place */
BOOL LinesNightKeeper(void); /* the file has the Shy Guy mind the shops by day too */

/* Called by MP6's own code (compat/decomp patches), which declares it itself. */
u32 mp6_ceremony_line(u32 mess); /* mdpresult.c: the words for this message while the board's guest hosts, or mess */

#endif
