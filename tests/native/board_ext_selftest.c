/* include/mp6_board_ext.h against the real src/board_ext/board_ext.c and the patched game/gamework.c:
 *   - with nothing registered, and after the core clears the table, every answer is MP6's own;
 *   - the list of boards: read again when asked, and a party on a board that has gone is missing;
 *   - the ceremony: only a board that has a part in it fills its table, and the end, which comes once, empties it;
 *   - which custom board the party is on is kept in 4 bytes of GwSystem.boardWork and nowhere else;
 *   - a party on a custom board leaves MP6's records alone, one on an MP6 board does not.
 * Built and run by tests/test_board_ext.py. */
#include <stdio.h>
#include <string.h>

#include "game/gamework.h"
#include "game/mgdata.h"
#include "mp6_board_ext.h"

static int fails;
#define CHK(cond) do { if (!(cond)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

/* gamework.c's only links outside this test. */
void _ClearFlag(u32 flag) { (void)flag; }
void _SetFlag(u32 flag) { (void)flag; }
BOOL fn_8006A124(u32 flag) { (void)flag; return FALSE; }
void _InitFlag(void) {}
MGDATA MgDataTbl[MG_TBL_CAPACITY];
s32 omcurovl;
int omPadErrChk(int padNo) { (void)padNo; return 0; }
u32 SIProbe(s32 chan) { (void)chan; return 0; }
int mp6_unlock_all_enabled(void) { return 0; }

void fn_8003CAA4(GW_BOARD_NO boardNo, u8 playCount);
void fn_8003CB00(GW_BOARD_NO boardNo, s32 starCount, u8 charNo);
void fn_8003CB4C(GW_BOARD_NO boardNo, s32 coinCount, u8 charNo);
int fn_8003CB98(GW_CHARA_ID charNo, GW_BOARD_NO boardNo);

static BOOL Yes(int playerNo) { (void)playerNo; return TRUE; }
static BOOL YesAt(int playerNo, int masuId) { (void)playerNo; (void)masuId; return TRUE; }
static int Same(int playerNo) { return playerNo; }
static u32 Other(u32 mess, int *speakerNo) { *speakerNo = 9; return mess + 1; }

static void Defaults(void)
{
    int speakerNo = 3;

    CHK(!mbExtShopVisit(1, 2));
    CHK(!mbExtTurnStart(1));
    CHK(mbExtNextPlayer(1) == 2);
    CHK(mbExtNextPlayer(GW_PLAYER_MAX - 1) == GW_PLAYER_MAX);
    CHK(mbExtLine(0x1234, &speakerNo) == 0x1234 && speakerNo == 3);
}

static const MBEXTINFO plain = { "Plain", 0, 1, 133, 0x5000000, "data/a" }, card = { "Card", 77, 3, 133, 0x5030000, "data/b" };
static int ceremonyNo, moments, ends;
static void Moment(int moment, int players, int num) { moments += moment * 100 + players * 10 + num; }
static void End(void) { ends++; }
static u32 Louder(u32 mess) { return mess + 5; }

static void Ceremony(int no, void *parent)
{
    ceremonyNo = parent == &ceremonyNo ? no : -1;
    mbExtCeremony()->plainWindowF = TRUE;
    mbExtCeremony()->line = Louder;
    mbExtCeremony()->moment = Moment;
    mbExtCeremony()->end = End;
}

static const MBEXTINFO guest = { "Guest", 0, 1, 133, 0x5060000, "data/c", Ceremony };

static void CeremonyEmpty(void)
{
    CHK(!mbExtCeremonyPlainWindow() && mbExtCeremonyLine(7) == 7);
    mbExtCeremonyMoment(MBEXT_CEREMONY_STAR_GIVE, 3, 4);
    mbExtCeremonyEnd();
}

static int listNum;
static BOOL goneF;

static void List(void)
{
    listNum++;
    mbExtBoardAdd(1, &plain);
    mbExtBoardAdd(6, &guest);
    if (!goneF) mbExtBoardAdd(3, &card);
}

static void Boards(void)
{
    CHK(mbExtInfoGet(1) == NULL && mbExtPickerGet() == -1); /* a game without boards */
    mbExtActiveSet(-1);
    CHK(mbExtActiveInfo() == NULL && !mbExtActiveMissing());
    mbExtActiveSet(3);
    CHK(mbExtActiveInfo() == NULL && mbExtActiveMissing()); /* its saved party came from one with them */
    mbExtBoardsSet(List);
    mbExtBoardsRead();
    CHK(mbExtInfoGet(1) == &plain && mbExtInfoGet(3) == &card && mbExtInfoGet(2) == NULL);
    CHK(mbExtInfoGet(-1) == NULL && mbExtInfoGet(MBEXT_BOARD_MAX) == NULL && mbExtInfoGet(255) == NULL);
    CHK(listNum == 1);
    CHK(mbExtPickerGet() == 3);
    CHK(mbExtActiveInfo() == &card && !mbExtActiveMissing());
    goneF = TRUE;
    mbExtBoardsRead();
    CHK(listNum == 2 && mbExtPickerGet() == -1 && mbExtActiveMissing());
    mbExtActiveSet(-1);
    mbExtCeremonyOpen(&ceremonyNo);
    CeremonyEmpty(); /* an MP6 board */
    mbExtActiveSet(1);
    mbExtCeremonyOpen(&ceremonyNo);
    CeremonyEmpty(); /* a custom board with no part in it */
    CHK(ceremonyNo == 0 && moments == 0 && ends == 0);
    mbExtActiveSet(6);
    mbExtCeremonyOpen(&ceremonyNo);
    CHK(ceremonyNo == 6 && mbExtCeremonyPlainWindow() && mbExtCeremonyLine(7) == 12);
    mbExtCeremonyMoment(MBEXT_CEREMONY_STAR_GIVE, 3, 4);
    CHK(moments == MBEXT_CEREMONY_STAR_GIVE * 100 + 34);
    mbExtCeremonyEnd();
    CHK(ends == 1);
    CeremonyEmpty();
    CHK(ends == 1 && moments == MBEXT_CEREMONY_STAR_GIVE * 100 + 34);
    mbExtActiveSet(-1);
}

/* What the end of a party writes. */
static void Records(void)
{
    fn_8003CAA4(2, 1);
    fn_8003CB00(2, 7, 1);
    fn_8003CB4C(2, 90, 1);
    fn_8003CB98(1, 2);
}

int main(void)
{
    static GW_COMMON before;
    int speakerNo = 3, i;
    u8 *work = (u8 *)GwSystem.boardWork;

    Defaults();
    mbExtBoard()->shopVisit = YesAt;
    mbExtBoard()->turnStart = Yes;
    mbExtBoard()->nextPlayer = Same;
    mbExtBoard()->line = Other;
    CHK(mbExtShopVisit(1, 2));
    CHK(mbExtTurnStart(1));
    CHK(mbExtNextPlayer(1) == 1);
    CHK(mbExtLine(0x1234, &speakerNo) == 0x1235 && speakerNo == 9);
    mbExtBoardClear();
    Defaults();

    memset(GwSystem.boardWork, 0, sizeof(GwSystem.boardWork));
    CHK(mbExtActiveGet() == -1);
    memset(GwSystem.boardWork, 0x5A, sizeof(GwSystem.boardWork)); /* an MP6 board's own bytes */
    mbExtActiveSet(-1);
    CHK(work[0] == 0x5A && work[3] == 0x5A);
    CHK(mbExtActiveGet() == -1);
    mbExtActiveSet(9);
    CHK(mbExtActiveGet() == 9);
    CHK(memcmp(work, "MOD\x09", MBEXT_WORK_OFS) == 0); /* saved parties hold it */
    for (i = MBEXT_WORK_OFS; i < (int)sizeof(GwSystem.boardWork); i++) CHK(work[i] == 0x5A);

    Boards();
    mbExtActiveSet(9);
    memset(&GwCommon, 0, sizeof(GwCommon));
    before = GwCommon;
    Records();
    CHK(memcmp(&before, &GwCommon, sizeof(before)) == 0);
    mbExtActiveSet(-1);
    CHK(mbExtActiveGet() == -1);
    Records();
    CHK(GwCommon.boardPlayNum[2] == 1);
    CHK(GwCommon.boardMaxStar[2][1] == 7);
    CHK(GwCommon.boardMaxCoin[2][1] == 90);
    CHK(GwCommon.charPlayNum[2][1] == 1);
    return fails != 0;
}
