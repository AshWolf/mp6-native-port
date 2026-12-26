/* Weighted minigame draws on the board, a comeback ramp, and the board's memory kept across
 * parties. See include/mp6_mg_weights.h for the hooks (all in board/mgcall.c via its patch).
 *
 * mgweights.txt (mod folder files/, read once), one "key = value" per line, ';' or '#' comments:
 *   keep_history = 1     ; 0: each party starts with an empty memory, as MP6 does
 *   comeback     = 1     ; 0: a game is back at full weight as soon as the memory lets it go
 *   m618 = 3             ; a game's weight (its id as on the picks page: m6xx MP6, m4xx MP4)
 * Unlisted games weigh 1; a weight of 0 means never drawn while anything else can be.
 *
 * Why the comeback ramp: MP6's memory (mgCallHisSize: the last 16 four-player games, 6 1v3, 6
 * 2v2, 2 Battle, 14 duels) stops a game repeating, but the moment it lets go a heavy game returns
 * at full weight. Over the next max(memory, 2) games of that type its weight climbs from 5% to
 * full, so favourites come up more often without coming straight back. */
#include "dolphin.h"
#include "game/board/main.h" /* mbRandMod */
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/omovl.h"      /* DLL_NONE */
#include "mp4_data.h"        /* mod_file_read */
#include "mp6_events.h"      /* mp6_event_ovl_name */
#include "mp6_mg_weights.h"
#include "mp6_path.h"
#include "mp6_utf8_file.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int mp6_ovl_playable(long ovl); /* src/os/dll_bridge.c */
int mp6_host_pref_dir(char *buf, size_t n); /* src/host/host.h */

#define MGW_TYPES 9
#define MGW_LOG 64        /* games remembered per type in mg_history.txt */
#define MGW_KEY 16        /* "m618", "m423" */
#define MGW_FILE_MAX 16384
#define MGW_PATH 1024

/* MP6's memory sizes per type (mgcall.c mgCallHisSize), for the comeback ramp. */
static const int kMemory[MGW_TYPES] = { 16, 6, 6, 2, 0, 0, 14, 0, 0 };

static int g_loaded;
static float g_weight[MG_TBL_CAPACITY];
static int g_keepHistory = 1;
static int g_comeback = 1;

static int g_logLoaded;
static char g_log[MGW_TYPES][MGW_LOG][MGW_KEY]; /* oldest first */
static int g_logNum[MGW_TYPES];
static int g_partyStart[MGW_TYPES]; /* g_logNum at party start (comeback when keep_history = 0) */

static int g_selRow = -1;
static int g_focus = -1;

/* The picks page's id for a row: "m618dll" -> "m618", "mp4m423dll" -> "m423". */
static int RowKey(int row, char *out)
{
    const char *name = mp6_event_ovl_name((long)MgDataTbl[row].ovl);
    size_t len;
    if (name == NULL) return 0;
    if (strncmp(name, "mp4", 3) == 0) name += 3;
    len = strlen(name);
    if (len > 3 && strcmp(name + len - 3, "dll") == 0) len -= 3;
    if (len == 0 || len >= MGW_KEY) return 0;
    memcpy(out, name, len);
    out[len] = '\0';
    return 1;
}

static int RowCount(void)
{
    int n = 0;
    while (n < MG_TBL_CAPACITY && MgDataTbl[n].ovl != (u16)DLL_NONE) n++;
    return n;
}

static int RowFind(const char *key)
{
    char k[MGW_KEY];
    int row, rows = RowCount();
    for (row = 0; row < rows; row++) {
        if (RowKey(row, k) && strcmp(k, key) == 0) return row;
    }
    return -1;
}

static char *Trim(char *s)
{
    char *end;
    while (isspace((unsigned char)*s)) s++;
    end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) *--end = '\0';
    return s;
}

static void WeightsLoad(void)
{
    static char text[MGW_FILE_MAX + 1];
    char *line, *next;
    int row, len, set = 0;

    if (g_loaded) return;
    g_loaded = 1;
    for (row = 0; row < MG_TBL_CAPACITY; row++) g_weight[row] = 1.0f;
    for (row = 0; row < RowCount(); row++) {
        char k[MGW_KEY];
        if (!mp6_mgw_offers(row)) OSReport("[MGW] never drawn, not in this build: %s (type %d)\n", RowKey(row, k) ? k : "?", MgDataTbl[row].type);
    }
    len = mod_file_read("mgweights.txt", text, MGW_FILE_MAX);
    if (len < 0) {
        OSReport("[MGW] no mgweights.txt in the mod folder: every game weighs 1\n");
        return;
    }
    text[len] = '\0';
    for (line = text; line != NULL; line = next) {
        char *eq, *key, *val, *cut;
        next = strchr(line, '\n');
        if (next) *next++ = '\0';
        if ((cut = strpbrk(line, ";#")) != NULL) *cut = '\0';
        if ((eq = strchr(line, '=')) == NULL) continue;
        *eq = '\0';
        key = Trim(line);
        val = Trim(eq + 1);
        if (strcmp(key, "keep_history") == 0) g_keepHistory = atoi(val) != 0;
        else if (strcmp(key, "comeback") == 0) g_comeback = atoi(val) != 0;
        else if ((row = RowFind(key)) >= 0) {
            float w = (float)atof(val);
            g_weight[row] = w < 0.0f ? 0.0f : w;
            set++;
        } else if (*key) {
            OSReport("[MGW] mgweights.txt: no game \"%s\"\n", key);
        }
    }
    OSReport("[MGW] mgweights.txt: %d weight(s), keep_history %d, comeback %d\n", set, g_keepHistory,
             g_comeback);
}

/* mg_history.txt: one line per type, "<type> key key ...", oldest first. */
static int HistoryPath(char *out, size_t n)
{
    const char *env = getenv("MP6_MG_HISTORY");
    char dir[MGW_PATH];
    if (env != NULL && *env) {
        if (strcmp(env, "off") == 0 || strcmp(env, "0") == 0) return 0;
        return mp6_path_copy_checked(out, n, env) == 0;
    }
    return mp6_host_pref_dir(dir, sizeof(dir)) == 0 &&
           mp6_path_join_checked(out, n, dir, "mg_history.txt") == 0;
}

static void HistoryLoad(void)
{
    char path[MGW_PATH];
    char line[MGW_LOG * MGW_KEY + 16];
    FILE *f;

    if (g_logLoaded) return;
    g_logLoaded = 1;
    if (!HistoryPath(path, sizeof(path)) || (f = mp6_fopen_utf8(path, "r")) == NULL) return;
    while (fgets(line, sizeof(line), f) != NULL) {
        char *tok = strtok(line, " \t\r\n");
        int type = tok ? atoi(tok) : -1;
        if (type < 0 || type >= MGW_TYPES) continue;
        g_logNum[type] = 0;
        while ((tok = strtok(NULL, " \t\r\n")) != NULL) {
            if (strlen(tok) >= MGW_KEY) continue;
            if (g_logNum[type] == MGW_LOG) {
                memmove(g_log[type][0], g_log[type][1], sizeof(g_log[type][0]) * (MGW_LOG - 1));
                g_logNum[type]--;
            }
            strcpy(g_log[type][g_logNum[type]++], tok);
        }
    }
    fclose(f);
}

static void HistorySave(void)
{
    char path[MGW_PATH], tmp[MGW_PATH + 8];
    FILE *f;
    int t, i;

    if (!HistoryPath(path, sizeof(path)) || snprintf(tmp, sizeof(tmp), "%s.tmp", path) >= (int)sizeof(tmp) ||
        (f = mp6_fopen_utf8(tmp, "w")) == NULL) {
        return;
    }
    for (t = 0; t < MGW_TYPES; t++) {
        if (g_logNum[t] == 0) continue;
        fprintf(f, "%d", t);
        for (i = 0; i < g_logNum[t]; i++) fprintf(f, " %s", g_log[t][i]);
        fputc('\n', f);
    }
    if (fclose(f) != 0) return;
    remove(path);
    rename(tmp, path);
}

void mp6_mgw_party_start(short **hisPtr, const int *hisSize, short *hisOfs, int typeCount)
{
    int t, i;

    WeightsLoad();
    HistoryLoad();
    for (t = 0; t < MGW_TYPES; t++) g_partyStart[t] = g_keepHistory ? 0 : g_logNum[t];
    if (!g_keepHistory) return;
    for (t = 0; t < typeCount && t < MGW_TYPES; t++) {
        int size = hisSize[t], n = 0;
        if (hisPtr[t] == NULL || size <= 0) continue;
        /* Oldest first into slots 0..n-1, next write at n: the ring's order. */
        for (i = g_logNum[t] - size; i < g_logNum[t]; i++) {
            int row = i >= 0 ? RowFind(g_log[t][i]) : -1;
            if (row >= 0 && MgDataTbl[row].type == t) hisPtr[t][n++] = (short)(row + GW_MGNO_BASE);
        }
        hisOfs[t] = (short)(n % size);
        OSReport("[MGW] type %d: memory refilled with %d game(s) from mg_history.txt\n", t, n);
    }
}

/* 1 = played longest ago (or never); smaller just after the memory lets it go. */
static float Comeback(int type, int row)
{
    char key[MGW_KEY];
    int i, ramp = kMemory[type] > 2 ? kMemory[type] : 2;
    if (!g_comeback || !RowKey(row, key)) return 1.0f;
    for (i = g_logNum[type] - 1; i >= g_partyStart[type]; i--) {
        if (strcmp(g_log[type][i], key) == 0) {
            float gap = (float)(g_logNum[type] - i); /* 1 = the last game of this type */
            float f = (gap - (float)kMemory[type]) / (float)ramp;
            return f < 0.05f ? 0.05f : f > 1.0f ? 1.0f : f;
        }
    }
    return 1.0f;
}

int mp6_mgw_offers(int row)
{
    static signed char known[MG_TBL_CAPACITY]; /* 0: not looked up yet, 1: here, -1: missing */

    if (row < 0 || row >= MG_TBL_CAPACITY) return 1;
    if (known[row] == 0) known[row] = mp6_ovl_playable((long)MgDataTbl[row].ovl) ? 1 : -1;
    return known[row] > 0;
}

void mp6_mgw_select(int type, const short *tbl, int freshNum)
{
    float w[128], total = 0.0f, r;
    int i;

    g_selRow = -1;
    g_focus = -1;
    if (type < 0 || type >= MGW_TYPES || freshNum <= 0) return;
    WeightsLoad();
    HistoryLoad();
    if (freshNum > 128) freshNum = 128;
    for (i = 0; i < freshNum; i++) {
        w[i] = g_weight[tbl[i]] * Comeback(type, tbl[i]);
        total += w[i];
    }
    if (total <= 0.0f) return; /* every candidate weighs 0: MP6's own pick */
    r = (float)mbRandMod(1u << 24) * (1.0f / (float)(1u << 24)) * total;
    for (i = 0; i < freshNum - 1; i++) {
        if (r < w[i]) break;
        r -= w[i];
    }
    while (i > 0 && w[i] <= 0.0f) i--; /* rounding at the end: never a weight-0 game */
    g_selRow = tbl[i];
    {
        char key[MGW_KEY];
        OSReport("[MGW] type %d pick %s: weight %.2f of %.2f over %d game(s)\n", type,
                 RowKey(g_selRow, key) ? key : "?", w[i], total, freshNum);
    }
}

void mp6_mgw_place(short *tbl, int num, int height)
{
    int i, shown, slot;
    short t;

    if (g_selRow < 0) return;
    for (i = 0; i < num && tbl[i] != g_selRow; i++) {}
    shown = num < height ? num : height;
    if (i >= num || shown <= 0) {
        g_selRow = -1;
        return;
    }
    slot = (int)mbRandMod((u32)shown);
    t = tbl[slot];
    tbl[slot] = tbl[i];
    tbl[i] = t;
    g_focus = slot;
    g_selRow = -1;
}

int mp6_mgw_focus(int fallback, int listNum)
{
    int f = g_focus;
    g_focus = -1;
    return f >= 0 && f < listNum ? f : fallback;
}

void mp6_mgw_reset(void)
{
    g_selRow = -1;
    g_focus = -1;
}

void mp6_mgw_played(int type, int row)
{
    char key[MGW_KEY];

    if (type < 0 || type >= MGW_TYPES || !RowKey(row, key)) return;
    HistoryLoad();
    if (g_logNum[type] == MGW_LOG) {
        memmove(g_log[type][0], g_log[type][1], sizeof(g_log[type][0]) * (MGW_LOG - 1));
        g_logNum[type]--;
        if (g_partyStart[type] > 0) g_partyStart[type]--;
    }
    strcpy(g_log[type][g_logNum[type]++], key);
    WeightsLoad();
    if (g_keepHistory) HistorySave(); /* without it the log only serves this party's comeback */
}
