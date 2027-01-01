/* Board scripts: board-specific rules that run inside the generic custom board (board.c), switched
 * on by the board's settings file ("script = <name>"). The Blender pipeline stays as it is; a script
 * reads what it needs beyond the space file from a sidecar next to the board (data/w3n.layout.json).
 *
 * board.c calls these at fixed points. Scripts: "space" (space.c, the space board w38, Aurora Lane
 * Galaxy). What a board looks like by day, by night and as the turns pass needs no script: stages.h. */
#ifndef CUSTOM_BOARD_SCRIPT_H
#define CUSTOM_BOARD_SCRIPT_H

#include "dolphin.h"
#include "../../../src/mp4/mod_board.h"

#define BOARD_SCRIPT_SAVE_SIZE 8 /* bytes of GwSystem.boardWork kept for the script */

typedef struct {
    int boardIndex;              /* n of data/w3n.bin */
    const MODBOARDINFO *info;    /* its settings */
    const s16 *modelMdl;         /* board models (mbObj ids), in archive order */
    int modelNum;
    u8 *save;                    /* BOARD_SCRIPT_SAVE_SIZE bytes, saved across minigames */
    BOOL newF;                   /* a new party (mbSaveNewF): save was just cleared */
} BOARDSCRIPTCTX;

/* "space" script (space.c). Create runs in CustomCreate once the spaces are read and the board's
 * hooks are set; it may replace the Happening and move-end hooks. FALSE: the script could not
 * start (no sidecar), and the board plays as a plain custom board. */
BOOL SpaceScriptCreate(const BOARDSCRIPTCTX *ctx);
/* The Star: creates it (by day the Star, by night the Ztar) and returns its space. */
int SpaceScriptStarActivate(void);
/* mbStarMoveHookSet: after a Star purchase. Returns the Star's new space. */
int SpaceScriptStarMove(void);
void SpaceScriptKill(void);

/* For scripts, from board.c: the shared shuffled list of the board's Star candidates (the plugin's Star spaces). It is
 * ready once the script is created, and is saved with the party. */
typedef int (*BoardStarGroupFunc)(s16 masuId);
void BoardStarGroupSet(BoardStarGroupFunc func); /* in Create: never two candidates of one group in a row */
s16 BoardStarListMasu(void);                     /* the space the list is at */
s16 BoardStarListNext(void);                     /* on to the next, which it returns */

int BoardCoinAsk(int p, int most); /* present.c: pick 1 to most coins; 0: no */

#endif
