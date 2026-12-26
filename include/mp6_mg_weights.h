/* Weighted minigame draws on the board (Starlit; src/mp4/mg_weights.c, hooked into board/mgcall.c).
 *
 * - Weights: mgweights.txt in the mod folder's files/ ("m618 = 3"; unlisted games weigh 1). The
 *   roulette lands on a game chosen by weight from those not in the board's memory.
 * - Comeback: once the memory lets a game back, its chance climbs over the next few games of its
 *   type instead of returning at once.
 * - Saved history: every game played is logged to mg_history.txt (the folder the game runs in;
 *   MP6_MG_HISTORY=<path>, or "off" for none), and a new party refills the board's memory from
 *   it, so the last party's games don't open the next one. */
#ifndef MP6_MG_WEIGHTS_H
#define MP6_MG_WEIGHTS_H

/* mbMgCallInit: refill the board's per-type memory (ring buffers of row + GW_MGNO_BASE). */
void mp6_mgw_party_start(short **hisPtr, const int *hisSize, short *hisOfs, int typeCount);
/* 0 for a game this build has no code for: it would only show a black screen and score nobody. */
int mp6_mgw_offers(int row);
/* Before the roulette list is shuffled: pick the winner by weight from tbl[0..freshNum). */
void mp6_mgw_select(int type, const short *tbl, int freshNum);
/* After the shuffle: move the winner into a random one of the first min(num, height) slots. */
void mp6_mgw_place(short *tbl, int num, int height);
/* The roulette's landing slot: the winner's slot when one was placed, else fallback. */
int mp6_mgw_focus(int fallback, int listNum);
void mp6_mgw_reset(void);
/* MgCallCallMg: a game of this type (MgDataTbl row) is being played. */
void mp6_mgw_played(int type, int row);

#endif
