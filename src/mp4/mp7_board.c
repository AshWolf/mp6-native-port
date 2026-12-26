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

#include "mp7_data.h"
#include "mp7_mglist.h"
#include <math.h>
#include <stdio.h>

#include <stdlib.h>
#include <string.h>

/* module, its row in MP7's minigame table (the name is message 3/row), instruction picture (file of
 * MP7's instpic) and first of its four instruction pages (message directory 0x2c) */
#define MP7_BOARD_GAMES(X) \
    X(m707, 6, 0x06, 0x17c) \
    X(m778, 77, 0x4c, 0x186) \
    X(m780, 79, 0x4e, 0x190) \
    X(m782, 81, 0x50, 0x19a) \
    X(m784, 83, 0x52, 0x1a4) \
    X(m789, 88, 0x55, 0x1a9) \
    X(m790, 89, 0x56, 0x1ae) \
    X(m791, 90, 0x57, 0x1b3) \
    X(m777, 76, 0x4b, 0x181) \
    X(m779, 78, 0x4d, 0x18b) \
    X(m781, 80, 0x4f, 0x195) \
    X(m783, 82, 0x51, 0x19f)

static int g_first = -1, g_num;
static int g_partner[4] = { -1, -1, -1, -1 };
static int g_home[4] = { -1, -1, -1, -1 }; /* the board's character while the partner plays */
static int g_draw8, g_since; /* minigames since the last eight-player one */

int32_t mp7_dvd_path_to_entrynum(const char *path); /* src/mp4/mp4_dvd.c */
int mp6_enh_heap_scale(void);                       /* src/enh/mp6_enhancements.c */
/* board/player.c (patch): a board model of any character, with the board's motion list. */
MBMODELID mbPlayerCharModelCreate(int charNo);

static int g_picked;

/* MP7's English text. Kept in the image: a window takes a message as a 32-bit address. */
static u8 g_mess[0x30000];
void *HuWinMesDataPtrGet(void *data, u32 messNum); /* game/window.c */

static int LoadMess(void)
{
    DVDFileInfo fi;
    int ok = 0;

    if (!DVDOpen("mp7:/mess/messdata_eng.bin", &fi)) return 0;
    if (fi.length <= sizeof(g_mess)) ok = DVDReadPrio(&fi, g_mess, (s32)fi.length, 0, 2) > 0;
    DVDClose(&fi);
    return ok;
}

static u32 Mess(int dir, int no)
{
    return (u32)(uintptr_t)HuWinMesDataPtrGet(g_mess, (u32)((dir << 16) | no));
}

/* MP7's "&" (0x7E) is an apostrophe in MP6's font: spell it out. */
static u32 PartyName(u32 mess)
{
    static char names[64][48];
    static int used;
    const char *in = (const char *)(uintptr_t)mess;
    char *out;
    int n = 0;

    if (strchr(in, 0x7E) == NULL || used >= 64) return mess;
    out = names[used++];
    for (; *in != 0 && n < 44; in++) {
        if (*in == 0x7E) {
            memcpy(out + n, "and", 3);
            n += 3;
        } else {
            out[n++] = *in;
        }
    }
    out[n] = 0;
    return (u32)(uintptr_t)out;
}

/* The four-player MP7 games (and Battle and duel ones): ordinary rows, in every board's draws and in
 * Free Play whether or not the eight-player setting is on. Called at boot, after MP4's rows. */
void Mp7MgTableExtend(void)
{
    static const struct {
        s16 ovl;
        u8 type;
        u32 name;
        s16 pic;
        u32 inst[4];
    } games[] = {
#define MP7_PARTY_ROW(m, type, name, pic, a, b, c, d) { DLL_mp7##m##dll, type, name, pic, { a, b, c, d } },
        MP7_PARTY_GAMES(MP7_PARTY_ROW)
#undef MP7_PARTY_ROW
    };
    static char noMovie[] = "";
    static BOOL done;
    int count, i, j, added = 0;

    if (done || getenv("MP4_NO_MGTABLE") != NULL) return;
    done = TRUE;
    if (mp7_dvd_path_to_entrynum("dll/m780dll.rel") < 0 || !LoadMess()) return;
    for (count = 0; count < MG_TBL_CAPACITY && MgDataTbl[count].ovl != (u16)DLL_NONE; count++) {}
    for (i = 0; i < (int)(sizeof(games) / sizeof(games[0])) && count < MG_TBL_CAPACITY - 1; i++) {
        MGDATA *row = &MgDataTbl[count++];
        memset(row, 0, sizeof(*row));
        row->ovl = (u16)games[i].ovl;
        row->type = games[i].type;
        row->flag = MG_FLAG_PORTED | MG_FLAG_4P | MG_FLAG_PACK_ALL;
        row->recordNo = MG_RECORD_NONE;
        row->nameMes = PartyName(Mess(games[i].name >> 16, games[i].name & 0xFFFF));
        row->dataDir = DATA_inst;
        for (j = 0; j < MG_TIME_MAX * MG_SUBGAME_MAX; j++) row->movie[j / MG_SUBGAME_MAX][j % MG_SUBGAME_MAX] = noMovie;
        for (j = 0; j < MG_TIME_MAX; j++) row->instPic[j][0] = MP7_DATANUM(0x320000 | games[i].pic);
        for (j = 0; j < MG_INST_TYPE_MAX * 4; j++) {
            u32 mess = games[i].inst[j % 4];
            row->instMes[j / 4][j % 4] = mess != 0 ? Mess(mess >> 16, mess & 0xFFFF) : 0;
        }
        added++;
    }
    memset(&MgDataTbl[count], 0, sizeof(MgDataTbl[count]));
    MgDataTbl[count].ovl = (u16)DLL_NONE;
    OSReport("[MP7] %d four-player games added to the minigame table\n", added);
}

void mp7_board_init(void)
{
    static const struct {
        s16 ovl, row, pic, inst;
    } games[] = {
#define MP7_ROW(m, row, pic, inst) { DLL_mp7##m##dll, row, pic, inst },
        MP7_BOARD_GAMES(MP7_ROW)
#undef MP7_ROW
    };
    int count, i, j;

    for (i = 0; i < 4; i++) g_partner[i] = -1; /* a new party */
    g_picked = 0;
    g_since = 0;
    for (i = 0; i < 4; i++) g_home[i] = -1;
    if (g_first >= 0 || !mp6_eight_player_enabled()) return;
    if (mp7_dvd_path_to_entrynum("dll/m780dll.rel") < 0) {
        OSReport("[MP7] eight-player: no Mario Party 7 disc files (mp7-disc), playing as usual\n");
        return;
    }
    if (!LoadMess()) {
        OSReport("[MP7] eight-player: no MP7 text, playing as usual\n");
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
        row->nameMes = Mess(3, games[i].row);
        if (games[i].ovl == DLL_mp7m784dll) { /* MP7's "&" is an apostrophe in MP6's font */
            static char ductName[] = "Duct\020and\020Cover";
            row->nameMes = (u32)(uintptr_t)ductName;
        }
        row->dataDir = DATA_inst; /* the games open their own; this is only closed afterwards */
        {
            static char noMovie[] = ""; /* the screen then shows the still picture */
            for (j = 0; j < MG_TIME_MAX * MG_SUBGAME_MAX; j++) row->movie[j / MG_SUBGAME_MAX][j % MG_SUBGAME_MAX] = noMovie;
        }
        for (j = 0; j < MG_TIME_MAX; j++) row->instPic[j][0] = MP7_DATANUM(0x320000 | games[i].pic);
        for (j = 0; j < MG_INST_TYPE_MAX; j++) {
            int page; /* rules, controls, the partners' controls, advice */
            for (page = 0; page < 4; page++) row->instMes[j][page] = Mess(0x2c, games[i].inst + page);
        }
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

static s8 g_orbs[4][2] = { { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 } };

s8 *mp7_board_orb(int player, int slot)
{
    return &g_orbs[player][slot];
}

void mp7_board_orbs_clear(int player)
{
    g_orbs[player][0] = g_orbs[player][1] = -1;
}

/* The save's side of them (src/os/save_endian.c). */
extern void (*mp6_save_orbs_hook)(const GW_PLAYER *player, u8 *bytes, int saveF);

static void OrbsSave(const GW_PLAYER *player, u8 *bytes, int saveF)
{
    int p = (int)(player - GwPlayer), i;

    if (p < 0 || p >= GW_PLAYER_MAX) return;
    for (i = 0; i < 2; i++) {
        if (saveF) bytes[i] = (u8)(g_orbs[p][i] + 1);
        else g_orbs[p][i] = (s8)(bytes[i] - 1);
    }
}

__attribute__((constructor)) static void OrbsSaveHook(void)
{
    mp6_save_orbs_hook = OrbsSave;
}

int mp7_board_team_dice(int type)
{
    /* Not for the turn-order roll before the game starts. */
    return type >= 0 && type <= 3 && mp7_board_active() && _CheckFlag(FLAG_BOARD_OPENING);
}

int mp7_board_drew8(void)
{
    return g_draw8;
}

int mp7_board_active(void)
{
    /* The heap was sized at boot: turning the setting on takes a restart. */
    return g_num > 0 && mp6_eight_player_enabled() && mp6_enh_heap_scale() >= 4 && GWPartyGet() != FALSE
           && !GWTeamFGet();
}

int mp7_board_offers(int type, int no)
{
    if (type == MG_TYPE_4P && mp7_board_active()) return g_draw8 ? mp7_board_row(no) : !mp7_board_row(no);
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

/* The partners go into the party's save with the board state, in two bytes only Solo Mode's story would use (MP6 never
 * reads or writes them), so that a party that is resumed does not ask again. */
extern BOOL mbSaveNewF; /* board/board.c */

static void PartnersKeep(void)
{
    GwSystem.storyCharBit = (u8)(g_partner[0] | g_partner[1] << 4);
    GwSystem.storyChar = (s8)(g_partner[2] | g_partner[3] << 4);
}

static int PartnersBack(void)
{
    int kept[4] = { GwSystem.storyCharBit & 15, GwSystem.storyCharBit >> 4, GwSystem.storyChar & 15, (GwSystem.storyChar >> 4) & 15 };
    int i, used = 0;

    for (i = 0; i < 4; i++) used |= 1 << GwPlayer[i].charNo;
    for (i = 0; i < 4; i++) {
        if (kept[i] > 7 || (used & (1 << kept[i]))) return 0; /* saved with four players, or by an older version */
        used |= 1 << kept[i];
    }
    for (i = 0; i < 4; i++) g_partner[i] = kept[i];
    return 1;
}

void mp7_board_pick(void)
{
    static char text[256];
    int i, j, len;

    if (!mp7_board_active() || g_picked) return;
    if (!mbSaveNewF && PartnersBack()) {
        OSReport("[MP7] partners from the save: %d %d %d %d\n", g_partner[0], g_partner[1], g_partner[2], g_partner[3]);
        g_picked = 1;
        mp7_board_follow_create();
        for (i = 0; i < 4; i++) mbStatusPartnerSet(i, g_partner[i]);
        return;
    }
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
    PartnersKeep();
    mp7_board_follow_create();
    for (i = 0; i < 4; i++) mbStatusPartnerSet(i, g_partner[i]);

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

/* ---- who plays an ordinary minigame ------------------------------------------------------- */

int mp7_board_draw(void)
{
    const char *force = getenv("MP7_8P_DRAW");
    if (!mp7_board_active()) return g_draw8 = 0;
    if (force != NULL && (*force == '4' || *force == '8')) return g_draw8 = *force == '8';
    /* MP7's rule (MgCallMain): three in ten, and always the third since the last one. */
    g_draw8 = mbRandMod(100) < 30 || g_since >= 2;
    g_since = g_draw8 ? 0 : g_since + 1;
    return g_draw8;
}

/* The one of the pair a custom board's Extra Player stands in for, or -1 (mp4/boards/custom/village.c): nobody to ask, he plays. */
int mp6_extra_player_char(int player);

/* "Mario or Toad: who plays?" for board player `i`; returns the one chosen. */
static int AskWho(int i, int a, int b)
{
    static char text[128];
    int choice, turn = GwSystem.turnPlayerNo;

    snprintf(text, sizeof(text), "%s\020or\020%s\202\020who\020plays\303\n\017%s\020\020\017%s", NameOf(a), NameOf(b),
             NameOf(a), NameOf(b));
    GwSystem.turnPlayerNo = i; /* the window answers to this team's controller */
    do {
        mbWinCreateChoice(MBWIN_TYPE_EVENT, (u32)(uintptr_t)text, -1, 0);
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
    } while (choice < 0 || choice > 1);
    GwSystem.turnPlayerNo = turn;
    return choice ? b : a;
}

/* Only the minigame's configuration changes: the board still has its own character loaded, and
 * takes the pieces down with it. mp7_board_restore puts it back. */
void mp7_board_played(int no)
{
    int i, first[4], second[4], chosen[4], plays[4], set[4], asks[4], art = 1, ask = 0;

    if (!mp7_board_wants_pick(no)) return;
    for (i = 0; i < 4; i++) {
        first[i] = GwPlayer[i].charNo;
        second[i] = mp7_board_partner(i);
        set[i] = mp6_extra_player_char(i);
        if (set[i] != first[i] && set[i] != second[i]) set[i] = -1;
        /* A duel is between two teams; the others sit it out. */
        plays[i] = MgDataTbl[no].type != MG_TYPE_KETTOU || GwPlayerConf[i].grpNo < 2;
        asks[i] = plays[i] && set[i] < 0; /* the Extra Player plays whatever comes: his team is not on the screen */
        ask += asks[i];
        art = art && mp7_pick_has_art(first[i]) && mp7_pick_has_art(second[i]);
    }
    if (art && ask > 0) {
        /* The game's name stays up while they choose. */
        int name = mbWinCreateHelp(MgDataTbl[no].nameMes);
        mbWinPosSet((s16)name, 288 - 100, 40);
        mp7_pick_run(first, second, asks, chosen);
        mbWinKill((s16)name);
    }
    for (i = 0; i < 4; i++) {
        int a = first[i], b = second[i];
        if (!plays[i]) continue;
        /* MP7 has no portrait for Koopa Kid: a text window then. */
        int pick = set[i] >= 0 ? set[i] : art ? chosen[i] : GwPlayer[i].comF ? (mbRandMod(2) ? b : a) : AskWho(i, a, b);
        g_home[i] = a;
        GwPlayerConf[i].charNo = (s16)pick;
        OSReport("[MP7] team %d: character %d plays\n", i, pick);
    }
}

int mp7_board_wants_pick(int no)
{
    return mp7_board_active() && g_picked && !mp7_board_row(no);
}

void mp7_board_restore(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (g_home[i] < 0) continue;
        GwPlayerConf[i].charNo = (s16)g_home[i];
        g_home[i] = -1;
    }
}

int mp7_board_shown_partner(int player)
{
    return g_picked && player >= 0 && player < 4 && mp7_board_active() ? g_partner[player] : -1;
}

/* ---- the partners on the board ------------------------------------------------------------ */

static MBMODELID g_follow[4];
static int g_followMot[4];

void mbObjOffsetGet(MBMODELID modelId, HuVecF *offset);
void mbObjOffsetSet(MBMODELID modelId, float x, float y, float z);

static void FollowExec(OMOBJ *obj)
{
    int i;
    (void)obj;
    for (i = 0; i < 4; i++) {
        MBMODELID lead = mbPlayerObjIDGet(i);
        HuVecF pos, rot, off;
        float a;
        int mot, show;

        if (g_follow[i] == MB_MODEL_NONE || lead == MB_MODEL_NONE) continue;
        show = mbPlayerDispGet(i) && mbObjDispGet(lead);
        mbObjDispSet(g_follow[i], show);
        if (!show) continue;
        mbObjPosGet(lead, &pos);
        mbObjRotGet(lead, &rot);
        a = rot.y * 0.017453292f;
        /* Side by side, the space between them: the leader's model moves one way (drawn only; its
         * position stays on the space) and the partner stands the other. */
        mbObjOffsetGet(lead, &off);
        off.x = -60.0f * cosf(a);
        off.z = 60.0f * sinf(a);
        mbObjOffsetSet(lead, off.x, off.y, off.z);
        mbObjPosSet(g_follow[i], pos.x + 60.0f * cosf(a), pos.y, pos.z - 60.0f * sinf(a));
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
