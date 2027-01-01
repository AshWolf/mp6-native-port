/* The table a board fills in, and MP6's own answer where it did not (include/mp6_board_ext.h). */
#include "mp6_board_ext.h"

#include "game/gamework.h"

#include <stdlib.h>
#include <string.h>

static MBEXTBOARD board;
static MBEXTCEREMONY ceremony;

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

static void (*boardList)(void);
static const MBEXTINFO *boardInfo[MBEXT_BOARD_MAX];
static BOOL boardReadF;

void mbExtBoardsSet(void (*list)(void))
{
    boardList = list;
}

void mbExtBoardAdd(int no, const MBEXTINFO *info)
{
    boardInfo[no] = info;
}

void mbExtBoardsRead(void)
{
    memset(boardInfo, 0, sizeof(boardInfo));
    boardReadF = TRUE;
    if (boardList != NULL) {
        boardList();
    }
}

const MBEXTINFO *mbExtInfoGet(int no)
{
    if (!boardReadF) {
        mbExtBoardsRead();
    }
    return no >= 0 && no < MBEXT_BOARD_MAX ? boardInfo[no] : NULL;
}

const MBEXTINFO *mbExtActiveInfo(void)
{
    return mbExtInfoGet(mbExtActiveGet());
}

BOOL mbExtActiveMissing(void)
{
    return mbExtActiveGet() >= 0 && mbExtActiveInfo() == NULL;
}

static int ResultNo(void)
{
    const char *test = getenv("MP6_TEST_RESULT_BOARD");

    return test != NULL ? atoi(test) : mbExtActiveGet();
}

const MBEXTINFO *mbExtResultInfo(void)
{
    return mbExtInfoGet(ResultNo());
}

int mbExtPickerGet(void)
{
    int no;

    for (no = 0; no < MBEXT_BOARD_MAX; no++) {
        const MBEXTINFO *info = mbExtInfoGet(no);

        if (info != NULL && info->picker != 0) {
            return no;
        }
    }
    return -1;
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

MBEXTCEREMONY *mbExtCeremony(void)
{
    return &ceremony;
}

void mbExtCeremonyOpen(void *parent)
{
    const MBEXTINFO *info = mbExtResultInfo();

    memset(&ceremony, 0, sizeof(ceremony));
    if (info != NULL && info->ceremony != NULL) {
        info->ceremony(ResultNo(), parent);
    }
}

BOOL mbExtCeremonyPlainWindow(void)
{
    return ceremony.plainWindowF;
}

u32 mbExtCeremonyLine(u32 mess)
{
    return ceremony.line != NULL ? ceremony.line(mess) : mess;
}

void mbExtCeremonyMoment(int moment, int players, int num)
{
    if (ceremony.moment != NULL) {
        ceremony.moment(moment, players, num);
    }
}

void mbExtCeremonyEnd(void)
{
    void (*end)(void) = ceremony.end;

    memset(&ceremony, 0, sizeof(ceremony));
    if (end != NULL) {
        end();
    }
}
