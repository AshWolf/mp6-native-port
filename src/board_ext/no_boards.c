/* Only in a build without custom boards (tools/build.py --no-custom-boards): MP6's own answers to what
 * the menus, the results and the ceremony still ask the boards' code by name. Every function here is a
 * connection yet to be moved to include/mp6_board_ext.h; with the last one gone, so is this file. */
#include "dolphin.h"
#include "game/sprite.h"

/* Party Mode's menus and the board's logo (mdparty.c, board/opening.c, costume_voice.c): no board to pick */
int ModBoardFeaturedGet(void) { return -1; }
void ModBoardPendingSet(int n) { (void)n; }
int ModBoardPendingGet(void) { return -1; }
unsigned int ModBoardPickerMes(void) { return 0; }
int ModBoardDataDirGet(void) { return -1; }
int ModBoardBaseGet(int n) { (void)n; return 0; }
ANIMDATA *mp6_menu_board_card(int n, ANIMDATA **cards) { (void)n; return cards[0]; }
void mp6_menu_board_dress(int n, ANIMDATA **pictures) { (void)n; (void)pictures; }
int mp6_board_logo_has(void) { return 0; }
void mp6_board_logo_patch(int dataNum, void *data) { (void)dataNum; (void)data; }

/* The results: MP6's own pictures */
int mp6_result_picture_show(int nightF) { (void)nightF; return 0; }
void mp6_result_picture_kill(void) {}
void mp6_result_board_name(void *bmpData, int width, int height, int dataFmt, int boardNo)
{
    (void)bmpData; (void)width; (void)height; (void)dataFmt; (void)boardNo;
}

/* The ceremony (mdpresult.c): no guest */
void mp6_ceremony_open(void *parent) { (void)parent; }
int mp6_ceremony_hosted(void) { return 0; }
u32 mp6_ceremony_line(u32 mess) { return mess; }
void mp6_ceremony_bonus(int left, int right) { (void)left; (void)right; }
void mp6_ceremony_star(int goneF, int mask, int num) { (void)goneF; (void)mask; (void)num; }
void mp6_ceremony_rest(void) {}
void mp6_ceremony_winner(void) {}
void mp6_ceremony_cheer(void) {}
void mp6_ceremony_hide(void) {}
void mp6_ceremony_close(void) {}
