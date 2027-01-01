/* A custom board's own words, from data/<board>_lines.txt in the mod folder, so that they can be changed without
 * building anything. Each line of the file is
 *
 *   moment = words              all party long
 *   moment 4-6 = words          on those days only (1-25; a shorter or longer party is spread over them)
 *
 * \n starts a new line of the box, \p waits for a button and starts a new page; ; starts a comment line. Where several
 * lines fit, the first one is said ("tour": all of them, a box each; "[x y distance]" before the words looks at that place
 * of the board, in Blender's x y, until the next such line). A moment with no line keeps MP6's own words. The
 * moments are lineTbl below. A few more lines say who speaks: "opening_host = shy_guy" (the greeting and the talk about
 * the board) and "shopkeeper = shy_guy" (MP6 has him mind its shops at night only); "ceremony_voice = capitals" is how
 * the closing ceremony's guest says what is left of MP6's words. */
#include "dolphin.h"
#include "game/audio.h"
#include "game/board/camera.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/window.h"
#include "mp6_console.h"
#include "mp6_events.h"
#include "msm_se.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_data.h"

#include "../../../src/mp4/mod_board.h"
#include "../../../src/mp4/mp4_board.h"
#include "host.h"
#include "lines.h"
#include "village.h"

#define DIR_RESULTS 14 /* message directories (messdir_table.h) */
#define DIR_STAR 39
#define DIR_OPENING 44
#define DIR_LAST5 46
#define DIR_SHOP 57
#define MES(dir, no) (((u32)(dir) << 16) | (no))

enum { L_WAIT = 1, L_PLAIN = 2, L_CHOICE = 4, L_REST = 8, L_SHY = 16 };
/* L_WAIT: ends by waiting for a button. L_PLAIN: no portrait, so no room is left for one. L_CHOICE: MP6's answers
 * follow. L_REST: only MP6's first page is replaced. L_SHY: the opening's host says it. */

typedef struct {
    const char *name;
    u32 mess;  /* 0: the greeting */
    int other; /* the same words from MP6's other host or shopkeeper; 0 none */
    int flags;
} LINEDEF;

static const LINEDEF lineTbl[] = { /* a name may come again, for more of MP6's own words */
    { "welcome", 0, 0, L_WAIT },
    { "tour_offer", MES(DIR_OPENING, 9), 0, L_CHOICE | L_SHY },
    { "tour", 0, 0, L_WAIT },
    { "turn_order", MES(DIR_OPENING, 10), 0, L_WAIT | L_SHY },
    { "first_coins", MES(DIR_OPENING, 15), 0, L_WAIT | L_SHY },
    { "party_starts", MES(DIR_OPENING, 16), 0, L_WAIT | L_SHY },
    { "star_sold_brighton", MES(DIR_STAR, 6), 0, L_WAIT },
    { "star_sold_twila", MES(DIR_STAR, 7), 0, L_WAIT },
    { "star_refused_brighton", MES(DIR_STAR, 8), 0, L_WAIT },
    { "star_refused_twila", MES(DIR_STAR, 9), 0, L_WAIT },
    { "last_turns", MES(DIR_LAST5, 0), MES(DIR_LAST5, 1), L_WAIT },
    { "last_turns_end", MES(DIR_LAST5, 47), MES(DIR_LAST5, 48), L_WAIT },
    { "shop_poor", MES(DIR_SHOP, 1), MES(DIR_SHOP, 15), L_WAIT },
    { "shop_hello", MES(DIR_SHOP, 2), MES(DIR_SHOP, 16), L_WAIT },
    { "shop_empty", MES(DIR_SHOP, 3), MES(DIR_SHOP, 17), L_WAIT },
    { "shop_thanks", MES(DIR_SHOP, 8), MES(DIR_SHOP, 22), L_WAIT },
    { "shop_closed", MES(DIR_SHOP, 11), MES(DIR_SHOP, 25), L_WAIT },
    { "shop_sale", MES(DIR_SHOP, 13), MES(DIR_SHOP, 27), L_WAIT },
    { "ceremony_presents", MES(DIR_RESULTS, 5), 0, L_WAIT | L_PLAIN | L_REST },
    { "ceremony_nobody", MES(DIR_RESULTS, 12), MES(DIR_RESULTS, 13), L_PLAIN },
    { "ceremony_nobody", MES(DIR_RESULTS, 14), 0, L_PLAIN },
    { "ceremony_nobody", MES(DIR_RESULTS, 32), MES(DIR_RESULTS, 33), L_PLAIN },
    { "ceremony_no_coins", MES(DIR_RESULTS, 18), MES(DIR_RESULTS, 36), L_PLAIN },
    { "ceremony_no_games", MES(DIR_RESULTS, 34), 0, L_PLAIN },
    { "ceremony_no_spaces", MES(DIR_RESULTS, 22), MES(DIR_RESULTS, 38), L_PLAIN },
    { "ceremony_no_orbs", MES(DIR_RESULTS, 58), MES(DIR_RESULTS, 60), L_PLAIN },
    { "ceremony_winner", MES(DIR_RESULTS, 23), 0, L_WAIT | L_PLAIN },
};
#define DEF_MAX ((int)(sizeof(lineTbl) / sizeof(lineTbl[0])))
#define DEF_WELCOME 0
#define DEF_TOUR 2
#define TOUR_PITCH -50.0f /* how steeply the tour looks down */

#define LINE_MAX 96
#define FILE_MAX 12288
#define SAID_MAX 1024

typedef struct {
    s16 def;
    s16 from, to;
    const char *words;
} LINE;

extern char *HuWinMesPtrGet(u32 messNum);
extern int mod_file_read(const char *path, void *buf, int max);
extern void mbOpeningWelcomeSet(u32 mess);
extern void mbOpeningInstHookSet(void (*hook)(void));
extern void mbOpeningHostSet(MBMODELID (*create)(void), void (*motion)(MBMODELID id, int motion), void (*voice)(int cue));

static LINE line[LINE_MAX];
static int lineNum;
static char text[FILE_MAX + 1];    /* the words stay where they were read */
static char said[4][SAID_MAX];     /* what boxes on the screen show: a box keeps the address of its words */
static int saidNo;
static int boardOvl = -1;          /* the overlay that called LinesCreate */
static BOOL hostF, keeperF, loudF;
static char greeting[SAID_MAX];

static char *Trimmed(char *s)
{
    char *end;

    while (*s == ' ' || *s == '\t') {
        s++;
    }
    for (end = s + strlen(s); end > s && strchr(" \t\r", end[-1]) != NULL;) {
        *--end = '\0';
    }
    return s;
}

/* \n and \p, in place: '\n' and '\f'. */
static void Unescape(char *s)
{
    char *out = s;

    for (; *s != '\0'; s++) {
        if (s[0] == '\\' && (s[1] == 'n' || s[1] == 'p')) {
            *out++ = s[1] == 'n' ? '\n' : '\f';
            s++;
        } else {
            *out++ = *s;
        }
    }
    *out = '\0';
}

static void LinesRead(void)
{
    char path[48];
    char *at, *next;
    int len;

    lineNum = 0;
    hostF = keeperF = loudF = FALSE;
    if (ModBoardActiveGet() < 0) {
        return;
    }
    sprintf(path, "data/%s_lines.txt", ModBoardInfoGet(ModBoardActiveGet())->id);
    len = mod_file_read(path, text, FILE_MAX);
    if (len < 0) {
        return;
    }
    text[len] = '\0';
    for (at = text; at != NULL; at = next) {
        int from = 1, to = 99, i;
        char *key, *eq, *days;

        next = strchr(at, '\n');
        if (next != NULL) {
            *next++ = '\0';
        }
        key = Trimmed(at);
        if (key[0] == '\0' || key[0] == ';' || (eq = strchr(key, '=')) == NULL) {
            continue;
        }
        *eq = '\0';
        eq = Trimmed(eq + 1);
        key = Trimmed(key);
        if (strcmp(key, "opening_host") == 0) {
            hostF = strcmp(eq, "shy_guy") == 0;
            continue;
        }
        if (strcmp(key, "shopkeeper") == 0) {
            keeperF = strcmp(eq, "shy_guy") == 0;
            continue;
        }
        if (strcmp(key, "ceremony_voice") == 0) {
            loudF = strcmp(eq, "capitals") == 0;
            continue;
        }
        days = strchr(key, ' ');
        if (days != NULL) {
            int n;

            *days++ = '\0';
            n = sscanf(days, "%d-%d", &from, &to);
            to = n == 1 ? from : to;
            if (n < 1 || from > to) {
                OSReport("[LINES] %s: \"%s\" is not a day or two\n", path, days);
                continue;
            }
        }
        for (i = 0; i < DEF_MAX && strcmp(key, lineTbl[i].name) != 0; i++) {
        }
        if (i == DEF_MAX || lineNum == LINE_MAX) {
            OSReport("[LINES] %s: %s \"%s\"\n", path, i == DEF_MAX ? "no such moment," : "too many lines at", key);
            continue;
        }
        Unescape(eq);
        line[lineNum].def = (s16)i;
        line[lineNum].from = (s16)from;
        line[lineNum].to = (s16)to;
        line[lineNum++].words = eq;
    }
    OSReport("[LINES] %s: %d lines\n", path, lineNum);
}

/* Which day of December it is: a turn each in a party of 25. */
static int DayGet(void)
{
    int turn = GwSystem.turnNo < 1 ? 1 : GwSystem.turnNo, max = GwSystem.turnMax;

    return turn >= max ? 25 : max == 25 ? turn : 1 + (turn - 1) * 24 / (max - 1);
}

static const char *WordsGet(int def)
{
    int day = DayGet(), i;

    for (i = 0; i < lineNum; i++) {
        if (strcmp(lineTbl[line[i].def].name, lineTbl[def].name) == 0 && day >= line[i].from && day <= line[i].to) {
            return line[i].words;
        }
    }
    return NULL;
}

/* The words as a message of MP6's own: its letters, room for the portrait, its ending. */
static u32 Say(const LINEDEF *def, const char *words, u32 mess)
{
    static char plain[SAID_MAX];
    const char *indent = (def->flags & L_PLAIN) ? "" : "____";
    char *buf = said[saidNo], *out;
    int n;

    saidNo = (saidNo + 1) & 3;
    n = sprintf(plain, "%s", indent);
    for (; *words != '\0' && n < 400; words++) {
        if (*words == '\n') {
            n += sprintf(plain + n, "\n%s", indent);
        } else if (*words == '\f') {
            n += sprintf(plain + n, "#%s", indent);
        } else {
            plain[n++] = *words;
        }
    }
    if (def->flags & L_WAIT) {
        plain[n++] = '#';
    }
    plain[n] = '\0';
    Mp4TextEncode(buf, plain);
    out = buf + strlen(buf);
    if (mess != 0 && (def->flags & (L_CHOICE | L_REST))) {
        const char *own = HuWinMesPtrGet(mess), *from = own;

        if (def->flags & L_REST) {
            from = strchr(own, '\xFF');
            from = from != NULL ? from + 1 : "";
        } else {
            from = own + strcspn(own, "\x0D\x0F");
            while (from > own && *from != '\n') {
                from--;
            }
        }
        strncpy(out, from, SAID_MAX - 1 - (size_t)(out - buf));
        buf[SAID_MAX - 1] = '\0';
        for (; loudF && (mess >> 16) == DIR_RESULTS && *out != '\0'; out++) {
            if (*out >= 'a' && *out <= 'z') {
                *out -= 'a' - 'A';
            }
        }
    }
    return (u32)(uintptr_t)buf;
}

static u32 Replace(u32 mess, int *speaker)
{
    int i;

    for (i = 0; i < DEF_MAX; i++) {
        const LINEDEF *def = &lineTbl[i];
        const char *words;

        if (def->mess == 0 || (mess != def->mess && mess != (u32)def->other)) {
            continue;
        }
        if ((def->flags & L_SHY) && hostF && speaker != NULL) {
            *speaker = HUWIN_SPEAKER_HEIHO;
        }
        words = WordsGet(i);
        if (words == NULL) {
            break;
        }
        OSReport("[LINES] day %d: %s\n", DayGet(), def->name);
        return Say(def, words, mess);
    }
    return mess;
}

static BOOL OnBoard(void)
{
    return lineNum > 0 && boardOvl == omcurovl && ModBoardActiveGet() >= 0;
}

u32 mp6_board_line(u32 mess, int *speaker)
{
    if (!OnBoard()) {
        return mess;
    }
    if (hostF && mess == (u32)(uintptr_t)greeting) {
        *speaker = HUWIN_SPEAKER_HEIHO;
    }
    return Replace(mess, speaker);
}

int mp6_board_shopkeeper(void)
{
    return OnBoard() && keeperF;
}

/* The rest of what the hosts would have said while he gives out the Stars: his voice is all capitals. Not the
 * counting before he comes (messages 0-4) nor the tables afterwards (42-51, 61 on). */
static u32 Aloud(u32 mess)
{
    int no = (int)(mess & 0xFFFF);
    char *buf = said[saidNo], *c;

    if (!loudF || (mess >> 16) != DIR_RESULTS || no < 5 || (no >= 42 && no <= 51) || no >= 61) {
        return mess;
    }
    saidNo = (saidNo + 1) & 3;
    strncpy(buf, HuWinMesPtrGet(mess), SAID_MAX - 1);
    buf[SAID_MAX - 1] = '\0';
    for (c = buf; *c != '\0'; c++) {
        if (*c >= 'a' && *c <= 'z') {
            *c -= 'a' - 'A';
        }
    }
    return (u32)(uintptr_t)buf;
}

u32 mp6_ceremony_line(u32 mess)
{
    static BOOL readF;

    if (!mp6_ceremony_hosted()) {
        readF = FALSE;
        return mess;
    }
    if (!readF) {
        LinesRead();
        readF = TRUE;
    }
    return Aloud(Replace(mess, NULL));
}

/* ---- The opening's host ---- */

static void HostVoice(int cue)
{
    HuAudFXPlay(cue == 950 ? MSM_SE_GUIDE_36 : MSM_SE_GUIDE_37); /* the Shy Guy of MP6's shops: hello, and talking */
}

/* MP6's host stands (1), talks (12) and hands out coins (6). */
static void HostMotion(MBMODELID id, int motion)
{
    if (motion == 1) {
        mbObjMotionShiftSet(id, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mbObjMotionShiftSet(id, motion == 12 ? 4 : 3, 0.0f, 8.0f, motion == 12 ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
}

/* "Wanna hear about this board?": a few boxes, as on MP6's boards; here every "tour" line is one. */
static void TourRun(void)
{
    HuVecF wasPos, wasRot, wasOfs;
    float wasZoom = mbCameraZoomGet();
    BOOL movedF = FALSE;
    int i;

    mbCameraCenterGet(&wasPos);
    mbCameraOffsetGet(&wasOfs);
    mbCameraRotGet(&wasRot);

    for (i = 0; i < lineNum; i++) {
        if (line[i].def == DEF_TOUR) {
            const char *words = line[i].words;
            float x, y, zoom;
            int len = 0;

            if (sscanf(words, "[%f %f %f]%n", &x, &y, &zoom, &len) == 3 && len > 0) {
                HuVecF pos = { x, wasPos.y, -y }, rot = { TOUR_PITCH, 0.0f, 0.0f };

                mbCameraMovePos(&pos, &rot, NULL, zoom, -1.0f, 40);
                mbCameraMoveWait();
                movedF = TRUE;
                for (words += len; *words == ' '; words++) {
                }
            }
            HostVoice(952);
            mp6_event_post("board.tour", i, "box");
            mbWinWait((s16)mbWinCreate(2, Say(&lineTbl[DEF_TOUR], words, 0), hostF ? HUWIN_SPEAKER_HEIHO : HUWIN_SPEAKER_SUN));
        }
    }
    if (movedF) {
        mbCameraMovePos(&wasPos, &wasRot, &wasOfs, wasZoom, -1.0f, 40);
        mbCameraMoveWait();
    }
}

/* Test: "coins <player> <number>" on the console. */
static void CoinsCmd(int argc, const char *const *argv)
{
    int p = argc == 3 ? atoi(argv[1]) : -1;

    if (p < 0 || p >= GW_PLAYER_MAX) {
        OSReport("[LINES] coins <player 0-3> <number>\n");
        return;
    }
    mbPlayerCoinSet(p, atoi(argv[2]));
}

void LinesCreate(void)
{
    const char *words;

    LinesRead();
    boardOvl = omcurovl;
    mp6_console_register("coins", "coins <player 0-3> <number> -- hand out coins", CoinsCmd);
    words = WordsGet(DEF_WELCOME);
    if (words != NULL) {
        strcpy(greeting, (const char *)(uintptr_t)Say(&lineTbl[DEF_WELCOME], words, 0));
        mbOpeningWelcomeSet((u32)(uintptr_t)greeting);
    }
    mbOpeningInstHookSet(TourRun);
    mbOpeningHostSet(hostF ? VillagerCreate : NULL, HostMotion, HostVoice);
}

void LinesKill(void)
{
    boardOvl = -1;
}
