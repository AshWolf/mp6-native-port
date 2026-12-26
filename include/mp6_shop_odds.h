/* "Fix Shop Odds" (Settings > Mods): an orb shop draws its offers with its own odds.
 * Retail's CapShopNextGet picks by the shop weights (weight[8 + rank]) but rolls against
 * the total of the first-half orb-space weights (weight[rank]), and halves those for held
 * orbs, so the orb a shop should offer most is often cut off (Treetop, 4th place: Flutter
 * in 9% of visits instead of 86%). MP7 uses the shop weights throughout; so does this.
 * The one reader is CapShopNextGet (compat/decomp/src/board/capsule.c.patch). Default on.
 *
 * The launcher publishes game.fix_shop_odds here; MP6_SHOP_ODDS=1/0 overrides it (and
 * disables the Settings row). Host-owned state, carved out of savestates. */
#ifndef MP6_SHOP_ODDS_H
#define MP6_SHOP_ODDS_H

#ifdef __cplusplus
extern "C" {
#endif

int mp6_shop_odds_enabled(void);
void mp6_shop_odds_set_enabled(int enabled);
int mp6_shop_odds_env_override(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_SHOP_ODDS_H */
