/* Eight-player board play (Starlit): four teams of two on MP6's boards, as MP7 does it. The board
 * keeps its four pieces; each has a partner who joins for the minigames, and a 4-player roll draws
 * a ported MP7 eight-player game or an ordinary 4-player one. The two are equals on the board. Switched on by MP7_8P=1 (needs the MP7 disc's files).
 * src/mp4/mp7_board.c; hooked into board/mgcall.c and instDll/setup.c by their patches. */
#ifndef MP7_BOARD_H
#define MP7_BOARD_H

#include "dolphin/types.h"

/* mbMgCallInit: add the games to MgDataTbl (once). */
void mp7_board_init(void);
/* TRUE when this party is playing eight-player: enabled and not in MP6's own team mode. */
int mp7_board_active(void);
/* TRUE when MgDataTbl row `no` is an MP7 eight-player game. */
int mp7_board_row(int no);
/* TRUE when a roulette of `type` may offer row `no`. */
int mp7_board_offers(int type, int no);
/* The character who plays beside board player `player` (0-3): MP7_PARTNERS=a,b,c,d (0-7), else
 * the first ones nobody has. Fixed for the party. */
int mp7_board_partner(int player);
/* A 4-player roll: TRUE when it draws an eight-player game, FALSE for an ordinary 4-player one
 * (by MP7's rule: 30%, and always the third since the last; MP7_8P_DRAW=4 or 8 forces one).
 * mp7_board_offers follows it. */
int mp7_board_draw(void);
/* TRUE when the last mp7_board_draw picked an eight-player game. */
int mp7_board_drew8(void);
/* MP7's team rules. A team's board holds 5 Orbs; the board engine has 3 slots a player, so
 * the other two live here (slot 0-1). */
s8 *mp7_board_orb(int player, int slot);
void mp7_board_orbs_clear(int player);
/* A team's movement roll: each teammate hits a 1-5 block (dice types 0-3: plain, the two
 * extra-dice Orbs, the slow one). */
int mp7_board_team_dice(int type);
/* MgCallCallMg: row `no` is about to be played. For any game but an eight-player one, each team
 * taking part chooses which of the two plays. */
void mp7_board_played(int no);
/* TRUE when the teams choose who plays row `no`. */
int mp7_board_wants_pick(int no);
/* src/mp4/mp7_pick.c: MP7's pick screen; pick[i] is first[i] or second[i]. */
void mp7_pick_run(const int first[4], const int second[4], const int plays[4], int pick[4]);
int mp7_pick_has_art(int charNo);
/* Board load, before the players' models: the board's own character back in each piece. */
void mp7_board_restore(void);
/* The partner to show beside board player `player`, or -1 (not eight-player, or not picked yet). */
int mp7_board_shown_partner(int player);
/* board/status.c: show `charNo` beside the panel's first face. */
void mbStatusPartnerSet(int statusNo, int charNo);
/* Board process, before the first turn: each person picks a partner (computers get one), once a
 * party. */
void mp7_board_pick(void);
/* Board load, after the players' models: the partners' models, following their leaders. */
void mp7_board_follow_create(void);
/* The minigame call's banner: a window over MP6's "4-Player" art, until mp7_board_banner_kill. */
void mp7_board_banner(void);
void mp7_board_banner_kill(void);

#endif
