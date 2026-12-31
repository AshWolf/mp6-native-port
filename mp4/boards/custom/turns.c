/* A player taking another turn at once. The core only asks who plays next (include/mp6_board_ext.h);
 * the same player again is this file's answer, once for each time a board asks for it. */
#include "dolphin.h"
#include "game/board/main.h"
#include "game/flag.h"

#include "mp6_board_ext.h"
#include "turns.h"

extern BOOL mbReturnMgCheck(void); /* board/board.c */
#define FLAG_BOARD_ROUND_MG 0x10002 /* back from the round's own minigame, not a duel or the like */

static int againNo = -1; /* who goes again; kept while the board is away for a duel */

static int NextPlayer(int playerNo)
{
    BOOL againF = againNo == playerNo;

    againNo = -1;
    return againF ? playerNo : playerNo + 1;
}

void TurnAgainCreate(void)
{
    /* Nobody's turn was going on: a new party, a loaded one, or back from the round's minigame. */
    if (!mbReturnMgCheck() || _CheckFlag(FLAG_BOARD_ROUND_MG)) {
        againNo = -1;
    }
    mbExtBoard()->nextPlayer = NextPlayer;
}

void TurnAgain(int playerNo)
{
    againNo = playerNo;
}
