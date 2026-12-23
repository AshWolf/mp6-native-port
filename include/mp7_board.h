/* Eight-player board play (Starlit): four teams of two on MP6's boards, as MP7 does it. The board
 * keeps its four pieces; each has a partner who joins for the minigames, and every round draws one
 * of the ported MP7 eight-player games. Switched on by MP7_8P=1 (needs the MP7 disc's files).
 * src/mp4/mp7_board.c; hooked into board/mgcall.c and instDll/setup.c by their patches. */
#ifndef MP7_BOARD_H
#define MP7_BOARD_H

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
/* MgCallCallMg: row `no` is about to be played. */
void mp7_board_played(int no);
/* Board load, before the players' models: after an eight-player game, partners swap places. */
void mp7_board_rotate(void);
/* Board process, before the first turn: each person picks a partner (computers get one), once a
 * party. */
void mp7_board_pick(void);
/* Board load, after the players' models: the partners' models, following their leaders. */
void mp7_board_follow_create(void);
/* The minigame call's banner: a window over MP6's "4-Player" art, until mp7_board_banner_kill. */
void mp7_board_banner(void);
void mp7_board_banner_kill(void);

#endif
