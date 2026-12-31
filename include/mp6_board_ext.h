/* What the game's own code asks a board that adds to it. The core calls the mbExt functions below and
 * never names a board; with nothing registered every answer is MP6's own. */
#ifndef MP6_BOARD_EXT_H
#define MP6_BOARD_EXT_H

#include "dolphin.h"
#include "humath.h"

/* Lives as long as the board: mbObjectSetup and mbClose empty it, so a board only ever fills in the
 * entries it needs, each time it is created. NULL: MP6's own way. */
typedef struct MbExtBoard_s {
    BOOL (*shopVisit)(int playerNo, int masuId); /* a shop is reached; TRUE: the visit has been seen to */
    BOOL (*turnStart)(int playerNo);             /* a turn starts; TRUE: it has been announced, no "Go, ...!" */
    int (*nextPlayer)(int playerNo);             /* their turn is over; who plays next, or GW_PLAYER_MAX: the round is over */
    u32 (*line)(u32 mess, int *speakerNo);       /* a text box opens; the message to show, who says it can be changed */
} MBEXTBOARD;

/* For boards. */
MBEXTBOARD *mbExtBoard(void);

/* Which custom board the party is on; -1: one of MP6's. A tag at the start of GwSystem.boardWork, so it is
 * kept through minigames and in saved parties, and mbSaveInit, which empties that, comes before Set. The
 * board's own saved bytes begin at MBEXT_WORK_OFS. */
#define MBEXT_WORK_OFS 4
int mbExtActiveGet(void);
void mbExtActiveSet(int no);

/* For the core. */
void mbExtBoardClear(void);
BOOL mbExtShopVisit(int playerNo, int masuId);
BOOL mbExtTurnStart(int playerNo);
int mbExtNextPlayer(int playerNo);
u32 mbExtLine(u32 mess, int *speakerNo);

/* MP6's own scenes with one thing more to say. */
void mbev_CapCallTeresaAt(int playerNo, int masuId, const HuVecF *pos); /* mbev_CapCallTeresa, Boo floating at pos */
BOOL mbev_CapTeresaPosGet(HuVecF *pos);                                 /* that scene asks; FALSE: its own way */
int mbCapGive(u32 mes, int capsuleNo, BOOL repeatF); /* mbCapDelete asking mes, and the orb is not blown up */

#endif
