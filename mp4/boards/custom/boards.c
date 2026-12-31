/* The boards with rules of their own (board_script.h). This list is the only place that names them. */
#include "dolphin.h"
#include <stdlib.h>
#include <string.h>

#include "board_script.h"

extern const BOARDSCRIPT spaceScript;   /* space.c */
extern const BOARDSCRIPT villageScript; /* village.c */

static const BOARDSCRIPT *const scriptTbl[] = { &spaceScript, &villageScript };
#define SCRIPT_NUM ((int)(sizeof(scriptTbl) / sizeof(scriptTbl[0])))

/* The settings, or the test lever, name one of its happenings. */
static BOOL HappeningAsked(const BOARDSCRIPT *s, const MODBOARDINFO *info)
{
    const char *test = getenv("MP6_MOD_TEST_HAPPENING");
    const HAPPENING *h;
    int i;

    for (h = s->happening; h != NULL && h->name != NULL; h++) {
        if (test != NULL && strcmp(test, h->name) == 0) {
            return TRUE;
        }
        for (i = 0; i < info->happeningNum; i++) {
            if (strcmp(info->happening[i].name, h->name) == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

const BOARDSCRIPT *BoardScriptFind(const MODBOARDINFO *info)
{
    BOOL namedF = info->script[0] != '\0';
    int i;

    for (i = 0; i < SCRIPT_NUM; i++) {
        const BOARDSCRIPT *s = scriptTbl[i];

        if (namedF ? strcmp(info->script, s->name) == 0 : HappeningAsked(s, info) || (s->wanted != NULL && s->wanted(info))) {
            OSReport("[CUSTOM] %s: board script \"%s\"\n", info->id, s->name);
            return s;
        }
    }
    if (namedF) {
        OSReport("[CUSTOM] %s.ini: unknown board script \"%s\"\n", info->id, info->script);
    }
    return NULL;
}
