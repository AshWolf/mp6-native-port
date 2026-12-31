/* The table a board fills in, and MP6's own answer where it did not (include/mp6_board_ext.h). */
#include "mp6_board_ext.h"

#include <string.h>

static MBEXTBOARD board;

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
