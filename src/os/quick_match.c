/* MP6 native port -- the "Quick Matching Dice" setting store (include/mp6_quick_match.h
 * has the contract). Dependency-free: links into every build mode. */

#include "mp6_quick_match.h"

#include <stdio.h>
#include <stdlib.h>

/* SAVESTATE CARVE-OUT: the published setting and the environment latch
 * describe the running process, not the captured game. Must sit AFTER this
 * TU's own includes and at preprocessor TOP LEVEL. See mp6_host_section.h. */
#include "mp6_host_section.h"

static int g_setting = 1; /* on by default, also in runs that never read the config */
/* -2 = environment not read yet; -1 = MP6_QUICK_MATCH unset; else 0/1. */
static int g_env = -2;

static int quick_match_env(void)
{
    if (g_env == -2) {
        const char *value = getenv("MP6_QUICK_MATCH");
        if (value == NULL || value[0] == '\0') g_env = -1;
        else g_env = (value[0] == '0' && value[1] == '\0') ? 0 : 1;
    }
    return g_env;
}

int mp6_quick_match_enabled(void)
{
    const int env = quick_match_env();
    return env >= 0 ? env : g_setting;
}

void mp6_quick_match_set_enabled(int enabled)
{
    enabled = enabled ? 1 : 0;
    if (enabled != g_setting) {
        printf("[MODS] Quick Matching Dice: %s\n", enabled ? "on" : "off");
        fflush(stdout);
    }
    g_setting = enabled;
}

int mp6_quick_match_env_override(void)
{
    return quick_match_env() >= 0;
}
