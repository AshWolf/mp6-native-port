/* Board scripts: one board's own rules on top of the generic custom board. A script is one BOARDSCRIPT in
 * its own file and one line in boards.c; board.c and the other shared files never name a board.
 *
 * It starts on the boards whose settings file asks for it: "script = <name>", or without such a line
 * anything of the script's that the file uses (one of its happenings, or what `wanted` looks for).
 *
 * Scripts: "space" (space.c, Aurora Lane Galaxy, w38), "village" (village.c, Chrismouth, w39). What a board
 * looks like by day, by night and as the turns pass needs no script: stages.h. */
#ifndef CUSTOM_BOARD_SCRIPT_H
#define CUSTOM_BOARD_SCRIPT_H

#include "dolphin.h"
#include "../../../src/mp4/mod_board.h"
#include "happenings.h"
#include "stages.h"

#define BOARD_SCRIPT_SAVE_SIZE 8 /* bytes of GwSystem.boardWork kept for the script */

typedef struct {
    int boardIndex;              /* n of data/w3n.bin */
    const MODBOARDINFO *info;    /* its settings */
    const s16 *modelMdl;         /* board models (mbObj ids), in archive order */
    int modelNum;
    u8 *save;                    /* BOARD_SCRIPT_SAVE_SIZE bytes, saved across minigames */
    BOOL newF;                   /* a new party (mbSaveNewF): save was just cleared */
} BOARDSCRIPTCTX;

/* Any entry but name and create may be NULL. */
typedef struct {
    const char *name;
    const HAPPENING *happening;                 /* its own named happenings, up to one without a name */
    const STAGENIGHT *night;                    /* its scene for the party's last night */
    BOOL (*wanted)(const MODBOARDINFO *info);   /* the settings use something of its besides happenings */
    void (*setup)(void);                        /* before any player is loaded, and when another script follows it */
    BOOL (*create)(const BOARDSCRIPTCTX *ctx);  /* the spaces are read; it may set MP6's hooks. FALSE: it cannot run,
                                                 * and the board plays without it */
    void (*ready)(void);                        /* the shops, the Star and Boo are there too */
    int (*starActivate)(void);                  /* its own Star, with starMove: puts it up, returns its space */
    int (*starMove)(void);                      /* it was bought: returns its new space */
    void (*kill)(void);                         /* the board goes, for a minigame too */
} BOARDSCRIPT;

const BOARDSCRIPT *BoardScriptFind(const MODBOARDINFO *info); /* boards.c; NULL: a plain custom board */

#endif
