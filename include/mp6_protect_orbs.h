/* "Protect Orbs" (Settings > Mods): an orb cannot be thrown onto a space that
 * already holds one. Retail lets a thrown orb replace another thrown orb.
 * The one reader is CapSelectMasuCheck (compat/decomp/src/board/capsule.c.patch),
 * which both the human cursor and the CPU target choice go through. Default off.
 *
 * The launcher publishes game.protect_orbs here; MP6_PROTECT_ORBS=1/0 overrides
 * it (and disables the Settings row). Host-owned state, carved out of savestates. */
#ifndef MP6_PROTECT_ORBS_H
#define MP6_PROTECT_ORBS_H

#ifdef __cplusplus
extern "C" {
#endif

int mp6_protect_orbs_enabled(void);
void mp6_protect_orbs_set_enabled(int enabled);
int mp6_protect_orbs_env_override(void);

#ifdef __cplusplus
}
#endif

#endif /* MP6_PROTECT_ORBS_H */
