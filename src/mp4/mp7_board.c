/* See include/mp7_board.h. */
#include "dolphin.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/data.h"  /* DATA_inst, DATA_instpic */
#include "game/omovl.h" /* DLL_NONE and the module ids */
#include "mp7_board.h"

#include <stdlib.h>
#include <string.h>

/* module, name on the roulette (\020 is the message encoding's word space) */
#define MP7_BOARD_GAMES(X) \
    X(m707, "Real\020Smoothie") \
    X(m778, "Grin\020and\020Bar\020It") \
    X(m780, "Gimme\020a\020Brake") \
    X(m782, "Spin\020Off") \
    X(m784, "Duct\020&\020Cover") \
    X(m789, "Bob-ombic\020Plague") \
    X(m790, "Unhappy\020Trails") \
    X(m791, "Shock\020Absorbers")

static int g_first = -1, g_num;
static int g_partner[4] = { -1, -1, -1, -1 };
static int g_swapDue;

static int Enabled(void)
{
    const char *env = getenv("MP7_8P");
    return env != NULL && *env != '\0' && *env != '0';
}

void mp7_board_init(void)
{
    static const struct {
        s16 ovl;
        const char *name;
    } games[] = {
#define MP7_ROW(m, name) { DLL_mp7##m##dll, name },
        MP7_BOARD_GAMES(MP7_ROW)
#undef MP7_ROW
    };
    int count, i, j;

    for (i = 0; i < 4; i++) g_partner[i] = -1; /* a new party */
    g_swapDue = 0;
    if (g_first >= 0 || !Enabled()) return;
    for (count = 0; count < MG_TBL_CAPACITY && MgDataTbl[count].ovl != (u16)DLL_NONE; count++) {}
    g_first = count;
    for (i = 0; i < (int)(sizeof(games) / sizeof(games[0])) && count < MG_TBL_CAPACITY - 1; i++) {
        MGDATA *row = &MgDataTbl[count++];
        memset(row, 0, sizeof(*row));
        row->ovl = (u16)games[i].ovl;
        row->type = MG_TYPE_4P; /* four teams: the results screen pays each team's slot */
        row->flag = MG_FLAG_PORTED | MG_FLAG_4P | MG_FLAG_PACK_ALL;
        row->recordNo = MG_RECORD_NONE;
        row->nameMes = (u32)(uintptr_t)games[i].name;
        row->dataDir = DATA_inst; /* the games open their own; this is only closed afterwards */
        for (j = 0; j < MG_TIME_MAX; j++) row->instPic[j][0] = DATANUM(DATA_instpic, 0);
        g_num++;
    }
    memset(&MgDataTbl[count], 0, sizeof(MgDataTbl[count]));
    MgDataTbl[count].ovl = (u16)DLL_NONE;
    OSReport("[MP7] eight-player: %d games from minigame row %d\n", g_num, g_first);
}

int mp7_board_row(int no)
{
    return g_first >= 0 && no >= g_first && no < g_first + g_num;
}

int mp7_board_active(void)
{
    return g_num > 0 && !GWTeamFGet();
}

int mp7_board_offers(int type, int no)
{
    if (type == MG_TYPE_4P && mp7_board_active()) return mp7_board_row(no);
    return !mp7_board_row(no);
}

int mp7_board_partner(int player)
{
    const char *want = getenv("MP7_PARTNERS");
    int used = 0, i, c;

    if (g_partner[player] >= 0) return g_partner[player];
    for (i = 0; i < 4; i++) used |= 1 << GwPlayerConf[i].charNo;
    for (i = 0; i <= player; i++) {
        c = -1;
        if (want != NULL && *want) {
            c = atoi(want);
            want = strchr(want, ',');
            if (want != NULL) want++;
        }
        if (g_partner[i] >= 0) c = g_partner[i];
        else if (c < 0 || c > 7 || (used & (1 << c))) {
            for (c = 0; used & (1 << c); c++) {}
        }
        used |= 1 << c;
        g_partner[i] = c;
    }
    return g_partner[player];
}

void mp7_board_played(int no)
{
    int i;
    if (!mp7_board_row(no)) return;
    for (i = 0; i < 4; i++) (void)mp7_board_partner(i); /* settle them before anyone swaps */
    g_swapDue = 1;
}

void mp7_board_rotate(void)
{
    int i;
    if (!g_swapDue) return;
    g_swapDue = 0;
    for (i = 0; i < 4; i++) {
        s16 leader = GwPlayer[i].charNo;
        s16 next = (s16)g_partner[i];
        /* The board stages the new leader's motions; make room by dropping the old one's. */
        if (CharMotionAMemPGet(leader)) CharMotionClose(leader);
        GwPlayer[i].charNo = next;
        GwPlayerConf[i].charNo = next;
        g_partner[i] = leader;
        OSReport("[MP7] team %d: character %d leads, %d follows\n", i, next, leader);
    }
}
