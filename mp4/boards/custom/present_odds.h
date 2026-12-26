/* SPOILERS BELOW: the odds of Chrismouth's present shop. Andrew plays this board and asked not to be told them.
 * Do not quote the numbers to him, in chat, commit messages, tables or the web viewer.
 * The same rule as porting/village/present_odds.py, which also checks it: keep the two in step.
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */
#ifndef CUSTOM_BOARD_PRESENT_ODDS_H
#define CUSTOM_BOARD_PRESENT_ODDS_H

#include "game/frand.h"
#include "../../../src/mp4/mod_board.h"
#include <math.h>

#define PRESENT_COAL (-1)
#define PRESENT_FLUTTER 6
#define PRESENT_STAR 40 /* counts as so many coins; one of them is Flutter, unless they are still 1st without it */
#define PRESENT_SOUL 12
#define PRESENT_GIFT 8  /* what the god returns a soul with */

/* What one of num presents bought for paid coins holds: an orb's number or PRESENT_COAL. rank: 0 for 1st place. coalF: FALSE for
 * what is given for a Star, and for one of those given for a soul. */
static int PresentRoll(const MODBOARDINFO *info, int paid, int num, int rank, BOOL coalF)
{
    static const float place[4] = { 0.85f, 0.9f, 0.95f, 1.0f }, flutter[4] = { 0.0f, 0.8f, 0.9f, 1.0f };
    float weight[MOD_BOARD_ORB_MAX], total = 0.0f, x, k = 12.0f * sqrtf((float)num), roll;
    int i, j, same;

    rank = rank < 0 ? 0 : rank > 3 ? 3 : rank;
    x = (float)paid / (float)num * place[rank];
    if (x > 20.0f) {
        x = 20.0f * powf(x / 20.0f, rank == 0 ? 1.1f : 0.5f); /* so that one is never simply worse than three */
    }
    if (info->orbNum == 0 || (coalF && frandf() < k / (k + x * x))) {
        return PRESENT_COAL;
    }
    for (i = 0; i < info->orbNum; i++) {
        float ratio = logf((float)info->orb[i].price[0] / x);

        for (j = same = 0; j < info->orbNum; j++) {
            same += info->orb[j].price[0] == info->orb[i].price[0];
        }
        weight[i] = expf(-2.0f * ratio * ratio) / sqrtf((float)same);
        if (info->orb[i].id == PRESENT_FLUTTER) {
            weight[i] *= flutter[rank];
        }
        total += weight[i];
    }
    roll = frandf() * total;
    for (i = 0; i < info->orbNum - 1; i++) {
        roll -= weight[i];
        if (roll < 0.0f) {
            break;
        }
    }
    return info->orb[i].id;
}

#endif
