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

/* Lives as long as a party's closing ceremony (mdpresult.c), when no board is loaded: the board's description names
 * the function that fills it in as the ceremony opens, and it is empty again once the results tables take over. */
typedef struct MbExtCeremony_s {
    BOOL plainWindowF;     /* the bonus Stars are told in the plain text window, not in a host's */
    u32 (*line)(u32 mess); /* a text box opens; the message to show */
    void (*moment)(int moment, int players, int num); /* it has got to MBEXT_CEREMONY_..., and waits for this to return */
    void (*end)(void);     /* it is over */
} MBEXTCEREMONY;

enum {
    MBEXT_CEREMONY_BONUS,     /* coins and Stars are counted; the bonus Stars come next */
    MBEXT_CEREMONY_STAR_ASK,  /* who gets this one? */
    MBEXT_CEREMONY_STAR_GIVE, /* players do, as bits out of num: the four, or the two teams */
    MBEXT_CEREMONY_STAR_DONE,
    MBEXT_CEREMONY_SPIN,      /* the stage sinks away, and they fly round */
    MBEXT_CEREMONY_WINNER     /* one is left */
};

/* For boards. */
MBEXTCEREMONY *mbExtCeremony(void);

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
    void (*ceremony)(int no, void *parent); /* fills in mbExtCeremony() for board no; parent: the process to live
                                               under. NULL: the ceremony is MP6's own */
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
const MBEXTINFO *mbExtResultInfo(void);  /* as mbExtActiveInfo, for the results: MP6_TEST_RESULT_BOARD=n stands in */
int mbExtPickerGet(void);                /* the first board with a card in the picker, or -1 */

/* For the core. */
void mbExtBoardClear(void);
BOOL mbExtShopVisit(int playerNo, int masuId);
BOOL mbExtTurnStart(int playerNo);
int mbExtNextPlayer(int playerNo);
u32 mbExtLine(u32 mess, int *speakerNo);
void mbExtCeremonyOpen(void *parent);
BOOL mbExtCeremonyPlainWindow(void);
u32 mbExtCeremonyLine(u32 mess);
void mbExtCeremonyMoment(int moment, int players, int num);
void mbExtCeremonyEnd(void); /* may come more than once */

/* MP6's own scenes with one thing more to say. */
void mbev_CapCallTeresaAt(int playerNo, int masuId, const HuVecF *pos); /* mbev_CapCallTeresa, Boo floating at pos */
BOOL mbev_CapTeresaPosGet(HuVecF *pos);                                 /* that scene asks; FALSE: its own way */
int mdresultHostModelGet(int no);                                       /* the ceremony's two hosts, 0 left, 1 right; not before MBEXT_CEREMONY_BONUS */
int mbCapGive(u32 mes, int capsuleNo, BOOL repeatF); /* mbCapDelete asking mes, and the orb is not blown up */

#endif
