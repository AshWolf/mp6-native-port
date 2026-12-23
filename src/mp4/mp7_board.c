/* See include/mp7_board.h. */
#include "dolphin.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/data.h"  /* DATA_inst, DATA_instpic */
#include "game/omovl.h" /* DLL_NONE and the module ids */
#include "game/board/audio.h" /* mbWipeFadeIn */
#include "game/board/camera.h"
#include "game/board/main.h" /* mbObjMan */
#include "game/board/model.h"
/* board/object.h clashes with model.h, which lacks this one; an undeclared call passes its floats
 * as doubles. */
void mbObjPosSet(MBMODELID modelId, float x, float y, float z);
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/object.h"
#include "game/process.h"
#include "mp6_eight_player.h"
#include "mp7_board.h"

#include <math.h>
#include <stdio.h>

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

int32_t mp7_dvd_path_to_entrynum(const char *path); /* src/mp4/mp4_dvd.c */
int mp6_enh_heap_scale(void);                       /* src/enh/mp6_enhancements.c */
/* board/player.c (patch): a board model of any character, with the board's motion list. */
MBMODELID mbPlayerCharModelCreate(int charNo);

static int g_picked;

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
    g_picked = 0;
    if (g_first >= 0 || !mp6_eight_player_enabled()) return;
    if (mp7_dvd_path_to_entrynum("dll/m780dll.rel") < 0) {
        OSReport("[MP7] eight-player: no Mario Party 7 disc files (mp7-disc), playing as usual\n");
        return;
    }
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
    /* The heap was sized at boot: turning the setting on takes a restart. */
    return g_num > 0 && mp6_eight_player_enabled() && mp6_enh_heap_scale() >= 4 && GWPartyGet() != FALSE
           && !GWTeamFGet();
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
    for (i = 0; i < 4; i++) {
        used |= 1 << GwPlayerConf[i].charNo;
        if (g_partner[i] >= 0) used |= 1 << g_partner[i]; /* a later team may have chosen already */
    }
    for (i = 0; i <= player; i++) {
        c = -1;
        if (want != NULL && *want) {
            c = atoi(want);
            want = strchr(want, ',');
            if (want != NULL) want++;
        }
        if (g_partner[i] >= 0) continue;
        if (c < 0 || c > 7 || (used & (1 << c))) {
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

/* ---- the partner picker ------------------------------------------------------------------- */

static const char *const kNames[8] = { "Mario", "Luigi", "Peach", "Yoshi", "Wario", "Daisy", "Waluigi", "Toad" };

static const char *NameOf(int charNo)
{
    static const char *const more[3] = { "Boo", "Koopa\020Kid", "Toadette" };
    if (charNo >= 0 && charNo < 8) return kNames[charNo];
    return charNo >= 8 && charNo < 11 ? more[charNo - 8] : "?";
}

/* A choice window for board player `player`; `used` characters are not offered. The message codes:
 * \n new line, \017 a choice, \020 a space, \202 a comma, \302 "!". */
static int Ask(int player, int used)
{
    static char text[256];
    int chars[8], n = 0, len, c, choice;
    int turn = GwSystem.turnPlayerNo;

    /* By name: the turn order has renumbered the players by now. */
    len = snprintf(text, sizeof(text), "%s\202\020pick\020your\020partner\302\n", NameOf(GwPlayer[player].charNo));
    for (c = 0; c < 8; c++) {
        if (used & (1 << c)) continue;
        len += snprintf(text + len, sizeof(text) - (size_t)len, "\017%s%s", kNames[c],
                        (n % 4) == 3 ? "\n" : "\020\020");
        chars[n++] = c;
    }
    GwSystem.turnPlayerNo = player; /* the window answers to this player's controller */
    do {
        mbWinCreateChoice(MBWIN_TYPE_EVENT, (u32)(uintptr_t)text, -1, 0); /* title + 2 rows */
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
    } while (choice < 0 || choice >= n);
    GwSystem.turnPlayerNo = turn;
    return chars[choice];
}

/* The characters already leading or partnered, as bits. */
static int Taken(void)
{
    int i, used = 0;
    for (i = 0; i < 4; i++) {
        used |= 1 << GwPlayer[i].charNo;
        if (g_partner[i] >= 0) used |= 1 << g_partner[i];
    }
    return used;
}

void mp7_board_pick(void)
{
    static char text[256];
    int i, j, len;

    if (!mp7_board_active() || g_picked) return;
    for (i = 0; i < 4; i++) g_partner[i] = -1;
    /* Nothing has faded the board in yet (the turn does that): do it to show the windows, and put
     * it back after. */
    mbCameraFocusPlayerSet(0);
    mbWipeFadeIn();
    mbWipeWait();
    /* People choose first, then the computers take from who is left. */
    for (j = 0; j < 4; j++) {
        i = j;
        if (GwPlayer[i].comF || getenv("MP7_PARTNERS") != NULL) continue;
        mbCameraFocusPlayerSet(i);
        g_partner[i] = Ask(i, Taken());
    }
    for (i = 0; i < 4; i++) {
        if (g_partner[i] < 0) (void)mp7_board_partner(i);
        OSReport("[MP7] team %d: character %d with %d\n", i, GwPlayer[i].charNo, g_partner[i]);
    }
    g_picked = 1;
    mp7_board_follow_create();

    len = 0;
    for (i = 0; i < 4; i++) {
        len += snprintf(text + len, sizeof(text) - (size_t)len, "%s\020and\020%s%s", NameOf(GwPlayer[i].charNo),
                        NameOf(g_partner[i]), i < 3 ? "\n" : "");
    }
    /* Closes itself once A is pressed (a computer's window does that alone). Never mbWinKill a
     * window that may have closed: it drops another window from the board's stack. */
    mbWinCreate(4, (u32)(uintptr_t)text, -1); /* four rows: the teams */
    mbWinTopWait();
    mbWipeFadeOut();
    mbWipeWait();
}

/* ---- the partners on the board ------------------------------------------------------------ */

static MBMODELID g_follow[4];
static int g_followMot[4];

static void FollowExec(OMOBJ *obj)
{
    int i;
    (void)obj;
    for (i = 0; i < 4; i++) {
        MBMODELID lead = mbPlayerObjIDGet(i);
        HuVecF pos, rot;
        float a;
        int mot, show;

        if (g_follow[i] == MB_MODEL_NONE || lead == MB_MODEL_NONE) continue;
        show = mbPlayerDispGet(i) && mbObjDispGet(lead);
        mbObjDispSet(g_follow[i], show);
        if (!show) continue;
        mbObjPosGet(lead, &pos);
        mbObjRotGet(lead, &rot);
        a = rot.y * 0.017453292f;
        /* A step behind and to one side of the leader. */
        mbObjPosSet(g_follow[i], pos.x - 90.0f * sinf(a) + 70.0f * cosf(a), pos.y,
                    pos.z - 90.0f * cosf(a) - 70.0f * sinf(a));
        mbObjRotSet(g_follow[i], rot.x, rot.y, rot.z);
        mot = mbObjMotionGet(lead);
        if (mot < 1 || mot > 15) mot = 1; /* an event's own motion: stand by */
        if (mot != g_followMot[i]) {
            mbObjMotionShiftSet(g_follow[i], mot, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            g_followMot[i] = mot;
        }
    }
}

void mp7_board_follow_create(void)
{
    int i;

    if (!mp7_board_active() || !g_picked) return; /* the picker makes them the first time */
    for (i = 0; i < 4; i++) {
        g_follow[i] = mbPlayerCharModelCreate(g_partner[i]);
        g_followMot[i] = 1;
        if (g_follow[i] != MB_MODEL_NONE) mbObjMotionSet(g_follow[i], 1, HU3D_MOTATTR_LOOP);
    }
    /* Dies with the board's object manager, as the models do. After the players' own updates. */
    omAddObjEx(mbObjMan, 32000, 0, 0, -1, FollowExec);
}

/* ---- the minigame banner ------------------------------------------------------------------ */

static int g_banner = -1;
static const char kBanner[] = "8\075Player\020Mini\075game\302"; /* \075 is the hyphen */

void mp7_board_banner(void)
{
    /* A help window stays up until killed. */
    g_banner = mbWinCreateHelp((u32)(uintptr_t)kBanner);
    if (g_banner > 0) mbWinPosSet((s16)g_banner, 288 - 100, 40);
}

void mp7_board_banner_kill(void)
{
    /* Only if it is still ours and open (see the team list above). */
    MBWIN *window = g_banner > 0 ? mbWinGet(g_banner) : NULL;
    if (window != NULL && window->proc != NULL && window->mess == (u32)(uintptr_t)kBanner) mbWinKill((s16)g_banner);
    g_banner = -1;
}
