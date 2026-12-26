/* "Quick Matching Dice" (Settings > Mods): the bonus for equal dice takes well under a second. Retail stops the music, plays
 * a jingle, waits for a line of the guide's and only then lets the coins fall. That is fine for a rare Mushroom roll,
 * but in 8-Player Teams every roll is two blocks of 1 to 5, and one in five matches. The numbers now spin once while
 * the coins fall; the coins are the same. The one reader is ev_DiceZorome (compat/decomp/src/board/dice.c.patch).
 * Default on.
 *
 * The launcher publishes game.quick_match here; MP6_QUICK_MATCH=1/0 overrides it (and disables the Settings row).
 * Host-owned state, carved out of savestates. */
#ifndef MP6_QUICK_MATCH_H
#define MP6_QUICK_MATCH_H

#ifdef __cplusplus
extern "C" {
#endif

int mp6_quick_match_enabled(void);
void mp6_quick_match_set_enabled(int enabled);
int mp6_quick_match_env_override(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_QUICK_MATCH_H */
