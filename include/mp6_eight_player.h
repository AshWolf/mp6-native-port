/* "8-Player Teams" (Settings > Mods): boards play four teams of two, as MP7 does, using the MP7
 * disc's eight-player minigames (include/mp7_board.h). Default off. The launcher publishes
 * game.eight_player here; MP7_8P=1/0 overrides it (and disables the Settings row). The DVD heap is
 * sized at boot, so a change takes effect after a restart. */
#ifndef MP6_EIGHT_PLAYER_H
#define MP6_EIGHT_PLAYER_H

#ifdef __cplusplus
extern "C" {
#endif

int mp6_eight_player_enabled(void);
void mp6_eight_player_set_enabled(int enabled);
int mp6_eight_player_env_override(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_EIGHT_PLAYER_H */
