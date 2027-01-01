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

/* What a custom board is, as the menus and the results need to know it. */
typedef struct MbExtInfo_s {
    const char *name;
    u32 picker;        /* its text in Party Mode's board picker, as a window message; 0: no card there */
    int base;          /* the MP6 board whose tables it uses, and whose pictures where it has none */
    int overlay;       /* the overlay it plays on */
    int dataDir;       /* its data directory, read before the board starts */
    const char *files; /* what its picture files' names start with (src/mp4/board_pictures.c), "data/x" */
} MBEXTINFO;

/* At start-up: the function that adds every board there is. It is called again when the menu wants them
 * afresh, and what it adds has to last until then. */
#define MBEXT_BOARD_MAX 16
void mbExtBoardsSet(void (*list)(void));
void mbExtBoardAdd(int no, const MBEXTINFO *info);

void mbExtBoardsRead(void);              /* asks for the boards again */
const MBEXTINFO *mbExtInfoGet(int no);   /* NULL: there is no such board */
const MBEXTINFO *mbExtActiveInfo(void);  /* the party's board; NULL: one of MP6's, or it is missing */
BOOL mbExtActiveMissing(void);           /* the party is on a custom board that is not there */
int mbExtPickerGet(void);                /* the first board with a card in the picker, or -1 */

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
