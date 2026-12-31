/* Which boards run which board script: the real mp4/boards/custom/boards.c with two stand-in scripts.
 * Built and run by tests/test_board_ext.py. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../mp4/boards/custom/board_script.h"

static int fails;
#define CHK(cond) do { if (!(cond)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

static BOOL Wanted(const MODBOARDINFO *info) { return info->presentFileNum > 0; }
static const HAPPENING happeningTbl[] = { { "extra", NULL, NULL }, { "guest", NULL, NULL }, { NULL, NULL, NULL } };
const BOARDSCRIPT spaceScript = { .name = "space" };
const BOARDSCRIPT villageScript = { .name = "village", .happening = happeningTbl, .wanted = Wanted };

static MODBOARDINFO info;

int main(void)
{
    CHK(BoardScriptFind(&info) == NULL); /* a plain custom board */

    info.happeningNum = 1;
    strcpy((char *)info.happening[0].name, "fold"); /* one that any board can use */
    CHK(BoardScriptFind(&info) == NULL);
    strcpy((char *)info.happening[0].name, "guest");
    CHK(BoardScriptFind(&info) == &villageScript);
    info.happeningNum = 0;
    info.presentFileNum = 4;
    CHK(BoardScriptFind(&info) == &villageScript);

    strcpy((char *)info.script, "space"); /* a script by name comes before anything else */
    CHK(BoardScriptFind(&info) == &spaceScript);
    strcpy((char *)info.script, "nobody");
    CHK(BoardScriptFind(&info) == NULL);
    memset(&info, 0, sizeof(info));
    strcpy((char *)info.script, "village");
    CHK(BoardScriptFind(&info) == &villageScript);
    printf("%s\n", fails == 0 ? "OK" : "FAILED");
    return fails != 0;
}
