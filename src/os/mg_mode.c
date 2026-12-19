/* MP6 native port -- minigame mode, hold-to-fast-forward and the board view after a minigame
 * (include/mp6_mg_mode.h has the contract). */

#include "mp6_mg_mode.h"

#include "dolphin.h"
#include "game/object.h"
#include "game/gamework.h"
#include "game/mgdata.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* SAVESTATE CARVE-OUT: the setting, the key state and the swap below describe the running process,
 * not the captured game. Must sit AFTER this TU's own includes and at preprocessor TOP LEVEL. See
 * mp6_host_section.h. */
#include "mp6_host_section.h"

static int g_setting = MP6_MG_MODE_PLAY;
static int g_env = -2; /* -2 not read; -1 unset; else a mode */
static int g_keyHeld;
static int g_active;    /* last tick ran unthrottled */
static int g_loggedFast = -1;
/* Skip: the players' own settings while they are computers for a minigame. */
static int g_swapped;
static s16 g_savedType[GW_PLAYER_MAX];
static s16 g_savedComDif[GW_PLAYER_MAX];
static u8 g_savedComF[GW_PLAYER_MAX];
/* Board view after a minigame: -2 not read; -1 off; else seconds (0 = no timeout). */
static int g_mapSecs = -2;
static int g_mapTicks; /* ticks left; -1 none */

static int mg_mode_env(void)
{
    if (g_env == -2) {
        const char *v = getenv("MP6_MINIGAMES");

        g_env = -1;
        if (v != NULL && v[0] != '\0') {
            if (strcmp(v, "play") == 0 || strcmp(v, "0") == 0) {
                g_env = MP6_MG_MODE_PLAY;
            } else if (strcmp(v, "fast") == 0 || strcmp(v, "1") == 0) {
                g_env = MP6_MG_MODE_FAST;
            } else if (strcmp(v, "skip") == 0 || strcmp(v, "2") == 0) {
                g_env = MP6_MG_MODE_SKIP;
            } else {
                printf("[MG-MODE] MP6_MINIGAMES='%s' is not play, fast or skip -- ignored\n", v);
            }
            if (g_env >= 0) {
                printf("[MG-MODE] MP6_MINIGAMES=%s\n", v);
            }
            fflush(stdout);
        }
    }
    return g_env;
}

int mp6_mg_mode(void)
{
    const int env = mg_mode_env();

    return env >= 0 ? env : g_setting;
}

void mp6_mg_mode_set(int mode)
{
    g_setting = (mode >= MP6_MG_MODE_PLAY && mode <= MP6_MG_MODE_SKIP) ? mode : MP6_MG_MODE_PLAY;
}

int mp6_mg_mode_env_override(void)
{
    return mg_mode_env() >= 0;
}

void mp6_fast_forward_key_set(int held)
{
    g_keyHeld = held != 0;
}

/* A minigame and its instructions screen. */
static int mg_overlay(OMOVL ovl)
{
    return ovl == DLL_instdll || (ovl != DLL_NONE && MgNoGet(ovl) >= 0);
}

static void mg_swap_to_com(void)
{
    int i;

    for (i = 0; i < GW_PLAYER_MAX; i++) {
        g_savedType[i] = GwPlayerConf[i].type;
        g_savedComDif[i] = GwPlayerConf[i].comDif;
        g_savedComF[i] = GwPlayer[i].comF;
        if (GwPlayerConf[i].type != GW_PLAYER_TYPE_COM) {
            GwPlayerConf[i].comDif = 1;
            GwPlayer[i].comDif = 1;
        }
        GwPlayerConf[i].type = GW_PLAYER_TYPE_COM;
        GwPlayer[i].comF = TRUE;
    }
    g_swapped = 1;
    printf("[MG-MODE] skip: every player is a computer for this minigame\n");
    fflush(stdout);
}

static void mg_swap_back(void)
{
    int i;

    for (i = 0; i < GW_PLAYER_MAX; i++) {
        GwPlayerConf[i].type = g_savedType[i];
        GwPlayerConf[i].comDif = g_savedComDif[i];
        GwPlayer[i].comF = g_savedComF[i];
        GwPlayer[i].comDif = g_savedComDif[i];
    }
    g_swapped = 0;
    printf("[MG-MODE] skip: players' own settings back\n");
    fflush(stdout);
}

int mp6_speed_override_tick(void)
{
    const int mode = mp6_mg_mode();
    const int inMg = mg_overlay(omcurovl);
    int mgFast;

    /* Skip: computers from the instructions screen on; back once the game has left the minigame
     * (the results screen or the board). Overlay changes pass through DLL_NONE: not an exit. */
    if (mode == MP6_MG_MODE_SKIP && inMg && !g_swapped && omcurovl == DLL_instdll) {
        mg_swap_to_com();
    } else if (g_swapped && !inMg && omcurovl != DLL_NONE) {
        mg_swap_back();
    }
    mgFast = inMg && mode != MP6_MG_MODE_PLAY;
    if (mgFast != g_loggedFast) {
        g_loggedFast = mgFast;
        if (mgFast || mode != MP6_MG_MODE_PLAY) {
            printf("[MG-MODE] %s (overlay %d)\n", mgFast ? "minigame at full speed" : "normal speed", (int)omcurovl);
            fflush(stdout);
        }
    }
    g_active = g_keyHeld || mgFast;
    return g_active;
}

int mp6_speed_override_active(void)
{
    return g_active;
}

int mp6_map_after_mg_enabled(void)
{
    if (g_mapSecs == -2) {
        const char *v = getenv("MP6_MAP_AFTER_MG");
        const char *s = getenv("MP6_MAP_AFTER_MG_SECS");

        g_mapSecs = -1;
        if (v != NULL && v[0] != '\0' && v[0] != '0') {
            g_mapSecs = (s != NULL && s[0] != '\0') ? atoi(s) : 20;
            if (g_mapSecs < 0) g_mapSecs = 0;
            printf("[MG-MODE] board view after each minigame (%s)\n", g_mapSecs ? "timed" : "until B");
            fflush(stdout);
        }
    }
    return g_mapSecs >= 0;
}

void mp6_map_after_mg_begin(void)
{
    g_mapTicks = (g_mapSecs > 0) ? g_mapSecs * 60 : -1;
}

void mp6_map_after_mg_end(void)
{
    g_mapTicks = 0;
}

int mp6_map_after_mg_expired(void)
{
    if (g_mapTicks < 0) {
        return 0; /* until B */
    }
    if (g_mapTicks > 0) {
        g_mapTicks--;
        return g_mapTicks == 0;
    }
    return 0; /* not a timed view (the turn menu's own) */
}
