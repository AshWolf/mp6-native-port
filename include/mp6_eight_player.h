/* Eight-player parties: four pairs, each sharing a controller, as MP7 plays them on its boards and
 * in its eight-player minigames (include/mp7_board.h). Chosen in Party Mode's rules like MP6's own
 * Battle Royale and Team Match (mdparty.c), with all eight characters picked on the character screen.
 *
 * Offered only where it can work: the Mario Party 7 disc files are there, and the DVD heap was
 * sized x4 at boot -- which it is whenever those files are, so choosing it never takes a restart.
 * MP7_8P=1 makes starts that skip the menus eight-player and preselects it in them; MP7_8P=0 turns
 * it off altogether. */
#ifndef MP6_EIGHT_PLAYER_H
#define MP6_EIGHT_PLAYER_H

#ifdef __cplusplus
extern "C" {
#endif

/* This party is eight-player. Until a menu says (mp6_eight_player_party_set), the remembered choice. */
int mp6_eight_player_enabled(void);
void mp6_eight_player_party_set(int on);
/* The menus may offer it (src/mp4/mp7_board.c). */
int mp6_eight_player_available(void);
/* MP7_8P=0. */
int mp6_eight_player_off(void);

/* The choice made last time, which the menu starts on: game.eight_player. The launcher publishes it;
 * a new choice goes back to its config through the save hook. */
int mp6_eight_player_remembered(void);
void mp6_eight_player_set_enabled(int enabled);
void mp6_eight_player_remember(int on);
extern void (*mp6_eight_player_save_hook)(int on);

/* 1 when the Mario Party 7 files are there; set by mp7_board.c, NULL in builds without it. */
extern int (*mp6_eight_player_files_hook)(void);
int mp6_eight_player_files(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_EIGHT_PLAYER_H */
