/* MP7 m778 (Grin and Bar It), an 8-player minigame, on Starlit's MP6 engine.
 *
 * main.c is the decompiled MP7 source (github.com/AshWolf/marioparty7), edited only for MP7 data
 * numbers and the winners' coins. MP7 seats two players on each controller: player i+4 is the
 * partner of player i (same pad, team and CPU setting). The game gives partners different buttons
 * itself (L and R triggers). Its own sound effects and music are silent: MP7's sound IDs do not
 * exist in MP6's banks. */
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"

#include "mp6_rel_state.h"
#include "mp7_data.h"

#include <stdio.h>

static GW_PLAYER_CONF mp7PlayerConf[8];

#define DATA_MAKE_NUM(dir, file) ((((u32)(dir)) << 16) + (file))
#define GwPlayerConf mp7PlayerConf
#define MgSeqWinSet MgSeqWinnerSet
#define HuAudFXPlay(se) (-1)
#define HuAudBGMPlay(music) (-1)
#define HuAudSStreamFadeOut(stream, speed) ((void)0)
#include "main.c"
#undef GwPlayerConf

#define MP7_M778_BSS(X) \
    X(lbl_1_bss_140) X(lbl_1_bss_13C) X(lbl_1_bss_138) X(lbl_1_bss_134) X(lbl_1_bss_130) X(lbl_1_bss_110) X(lbl_1_bss_108) X(lbl_1_bss_104) X(lbl_1_bss_100) X(lbl_1_bss_FC) X(lbl_1_bss_F8) X(lbl_1_bss_14) X(lbl_1_bss_10) X(lbl_1_bss_C) X(lbl_1_bss_8) X(lbl_1_bss_4) X(lbl_1_bss_0)
#define MP7_M778_DATA(X) \
    X(lbl_1_data_0) X(lbl_1_data_60) X(lbl_1_data_C0) X(lbl_1_data_D8) X(lbl_1_data_288) X(lbl_1_data_2F8) X(lbl_1_data_2FC) X(lbl_1_data_308) X(lbl_1_data_314) X(lbl_1_data_31C) X(lbl_1_data_404) X(lbl_1_data_424)
MP6_REL_RESET_DEFINE(mp7_m778_reset, MP7_M778_BSS, MP7_M778_DATA)

static void mp7PlayerConfSetup(void)
{
    int i, c;
    int used = 0;
    for (i = 0; i < 4; i++) {
        mp7PlayerConf[i] = GwPlayerConf[i];
        mp7PlayerConf[i].padNo = i;
        mp7PlayerConf[i].grpNo = i;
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

int mp7m778_prolog(void)
{
    mp7_m778_reset();
    mp7PlayerConfSetup();
    ObjectSetup();
    return 0;
}

void mp7m778_epilog(void)
{
}
