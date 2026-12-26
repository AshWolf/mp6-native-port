/* A custom board's own words (lines.c): data/<board>_lines.txt in the mod folder. */
#ifndef CUSTOM_BOARD_LINES_H
#define CUSTOM_BOARD_LINES_H

#include "dolphin.h"

void LinesCreate(void); /* after the board's greeting is set: the file's own takes its place */
void LinesKill(void);

/* Called by MP6's own code (compat/decomp patches), which declares them itself. */
u32 mp6_board_line(u32 mess, int *speaker); /* board/window.c: the words for this message, or mess */
int mp6_board_shopkeeper(void);             /* board/shopevent.c: a Shy Guy minds the shops by day too */
u32 mp6_ceremony_line(u32 mess);            /* mdpresult.c: the same while the board's guest hosts */

#endif
