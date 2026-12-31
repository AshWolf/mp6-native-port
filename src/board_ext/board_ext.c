/* The table a board fills in, and MP6's own answer where it did not (include/mp6_board_ext.h). */
#include "mp6_board_ext.h"

#include "game/gamework.h"

#include <string.h>

static MBEXTBOARD board;

static const u8 activeTag[MBEXT_WORK_OFS - 1] = { 'M', 'O', 'D' }; /* then the board's number */

int mbExtActiveGet(void)
{
    const u8 *work = (const u8 *)GwSystem.boardWork;

    return memcmp(work, activeTag, sizeof(activeTag)) == 0 ? work[sizeof(activeTag)] : -1;
}

void mbExtActiveSet(int no)
{
    u8 *work = (u8 *)GwSystem.boardWork;

    if (no >= 0) {
        memcpy(work, activeTag, sizeof(activeTag));
        work[sizeof(activeTag)] = (u8)no;
    } else if (mbExtActiveGet() >= 0) {
        memset(work, 0, MBEXT_WORK_OFS);
    }
}

MBEXTBOARD *mbExtBoard(void)
{
    return &board;
}

void mbExtBoardClear(void)
{
    memset(&board, 0, sizeof(board));
}

BOOL mbExtShopVisit(int playerNo, int masuId)
{
    return board.shopVisit != NULL && board.shopVisit(playerNo, masuId);
}

BOOL mbExtTurnStart(int playerNo)
{
    return board.turnStart != NULL && board.turnStart(playerNo);
}

int mbExtNextPlayer(int playerNo)
{
    return board.nextPlayer != NULL ? board.nextPlayer(playerNo) : playerNo + 1;
}

u32 mbExtLine(u32 mess, int *speakerNo)
{
    return board.line != NULL ? board.line(mess, speakerNo) : mess;
}
