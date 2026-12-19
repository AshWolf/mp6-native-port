/* MP6 native port -- minigame mode, hold-to-fast-forward and the board view after a minigame
 * (local mod, for board demos and board testing).
 *
 * MINIGAMES (Settings > Extras > Minigames, persisted as game.minigames; MP6_MINIGAMES=play|fast|skip
 * overrides it and disables the row):
 *   play  unchanged (default).
 *   fast  while a minigame runs (its instructions screen and the minigame itself) the tick throttle
 *         is lifted: the game runs as fast as the device allows, showing one frame per display
 *         refresh. Normal speed again on the results screen and the board.
 *   skip  v1: the minigame still runs, but every player is a computer for it and it runs at fast
 *         speed, so the game's own logic decides the result and coins, stats, the minigame history
 *         and the bonus stars are all recorded as usual. The players' own settings come back as the
 *         game leaves the minigame. (Not a true skip: the minigame is still shown, sped up.)
 *
 * FAST FORWARD KEY: holding Tab lifts the throttle anywhere (board, dialogue, minigames). A ">>"
 * badge shows while the game runs fast for either reason.
 *
 * BOARD VIEW AFTER A MINIGAME: MP6_MAP_AFTER_MG=1 opens the board's scrollable view (the turn menu's
 * "view board") each time play comes back to the board from a minigame, for player 1's controller
 * (the keyboard), even when every player is a computer. B (or the view's own exit) carries on; it
 * also closes by itself after MP6_MAP_AFTER_MG_SECS seconds (default 20, 0 = wait for B).
 *
 * Host-owned state (carved out of savestates). */
#ifndef MP6_MG_MODE_H
#define MP6_MG_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

#define MP6_MG_MODE_PLAY 0
#define MP6_MG_MODE_FAST 1
#define MP6_MG_MODE_SKIP 2

/* The mode in force: MP6_MINIGAMES when set, else the published setting. */
int mp6_mg_mode(void);
/* The launcher's published setting (game.minigames). */
void mp6_mg_mode_set(int mode);
/* 1 when MP6_MINIGAMES is set (the Settings row is then read-only). */
int mp6_mg_mode_env_override(void);

/* The fast-forward key's state, from the host's event pump. */
void mp6_fast_forward_key_set(int held);

/* Once per tick, from the tick throttle: 1 when this tick runs unthrottled (fast forward held, or a
 * fast/skip minigame running). Also swaps the players to computers for a skipped minigame and back. */
int mp6_speed_override_tick(void);
/* 1 while the game runs fast for either reason (the ">>" badge). */
int mp6_speed_override_active(void);

/* Board view after a minigame (patched board/board.c and board/scroll.c). */
int mp6_map_after_mg_enabled(void);
void mp6_map_after_mg_begin(void);
void mp6_map_after_mg_end(void);
/* Called every tick of the board view: 1 when the timed view should close now. */
int mp6_map_after_mg_expired(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_MG_MODE_H */
