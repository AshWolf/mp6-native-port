/* Board scripts: board-specific rules that run inside the generic custom board (board.c), switched
 * on by the board's settings file ("script = <name>"). The Blender pipeline stays as it is; a script
 * reads what it needs beyond the space file from a sidecar next to the board (data/w3n.layout.json).
 *
 * board.c calls these at fixed points. Scripts: "space" (space.c, the space board w38, Aurora Lane
 * Galaxy) and "chrismouth" (chrismouth.c, w39). */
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

/* "chrismouth" script (chrismouth.c): the town that folds up. Rules stay the generic board's. */
BOOL ChrismouthCreate(const BOARDSCRIPTCTX *ctx);
void ChrismouthCamera(float *pitch, float *zoom); /* added to the camera's tilt and distance */
void ChrismouthKill(void);

#endif
