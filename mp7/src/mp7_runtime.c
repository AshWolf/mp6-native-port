/* Shared by the MP7 minigame modules: the eight-player configuration. */
#include "mp7compat.h"

#include <stdio.h>
#include <stdlib.h>

GW_PLAYER_CONF mp7PlayerConf[8];

/* mp7compat.h renames GwPlayerConf for game code; this is the engine's four-slot one. */
#undef GwPlayerConf

void mp7PlayerConfSetup(void)
{
    int i, c;
    int used = 0;
    for (i = 0; i < 4; i++) {
        mp7PlayerConf[i] = GwPlayerConf[i];
        mp7PlayerConf[i].padNo = i;
        mp7PlayerConf[i].grpNo = i;
        /* The test tool's all-computer runs: this path does not apply the lever to slot 0. */
        if (getenv("MP6_TEST_ALL_COM") != NULL) mp7PlayerConf[i].type = 1;
        used |= 1 << mp7PlayerConf[i].charNo;
    }
    for (i = 4, c = 0; i < 8; i++, c++) {
        while (used & (1 << c)) c++;
        mp7PlayerConf[i] = mp7PlayerConf[i - 4];
        mp7PlayerConf[i].charNo = c;
    }
    for (i = 0; i < 8; i++) {
        printf("[MP7] player %d: char %d pad %d team %d type %d\n", i, mp7PlayerConf[i].charNo,
               mp7PlayerConf[i].padNo, mp7PlayerConf[i].grpNo, mp7PlayerConf[i].type);
    }
    fflush(stdout);
}

/* MP6's winner banner takes four characters; with two-player teams only two ever win. */
u16 MgSeq8PWinSet(s16 c1, s16 c2, s16 c3, s16 c4, s16 c5, s16 c6, s16 c7, s16 c8)
{
    s16 in[8] = { c1, c2, c3, c4, c5, c6, c7, c8 };
    s16 out[4] = { -1, -1, -1, -1 };
    int i, n = 0;
    for (i = 0; i < 8 && n < 4; i++) {
        if (in[i] >= 0) out[n++] = in[i];
    }
    return MgSeqWinnerSet(out[0], out[1], out[2], out[3]);
}
