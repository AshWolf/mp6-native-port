/* Commands for the test control channel (src/gx/test_harness.c). The player
 * build has no developer console, so scripted builds keep this small registry:
 * board code registers its commands here and the channel runs them by name.
 * In both desktop builds; compiled out where MP6_INPUT_SCRIPTS is 0. */
#include "mp6_console.h"

#if MP6_INPUT_SCRIPTS

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* The registry describes this process, not the captured game. */
#include "mp6_host_section.h"

#define CMD_MAX 64
#define CMD_ARGV 8
#define CMD_TOKEN 64

static struct {
    char name[CMD_TOKEN];
    Mp6ConsoleCmdFn fn;
} s_cmds[CMD_MAX];
static int s_cmdCount;

int mp6_console_register(const char *name, const char *help, Mp6ConsoleCmdFn fn)
{
    int i;
    (void)help;
    if (name == NULL || name[0] == '\0' || fn == NULL || strlen(name) >= CMD_TOKEN) return 0;
    for (i = 0; i < s_cmdCount; i++) {
        if (strcmp(s_cmds[i].name, name) == 0) { /* re-registration replaces */
            s_cmds[i].fn = fn;
            return 1;
        }
    }
    if (s_cmdCount >= CMD_MAX) return 0;
    snprintf(s_cmds[s_cmdCount].name, CMD_TOKEN, "%s", name);
    s_cmds[s_cmdCount].fn = fn;
    s_cmdCount++;
    return 1;
}

int mp6_console_exec(const char *line)
{
    char tokens[CMD_ARGV][CMD_TOKEN];
    const char *argv[CMD_ARGV];
    int argc = 0, i;

    if (line == NULL) return 0;
    while (argc < CMD_ARGV) {
        size_t n;
        while (*line == ' ' || *line == '\t') line++;
        if (*line == '\0') break;
        n = strcspn(line, " \t");
        snprintf(tokens[argc], CMD_TOKEN, "%.*s", (int)(n < CMD_TOKEN ? n : CMD_TOKEN - 1), line);
        argv[argc] = tokens[argc];
        argc++;
        line += n;
    }
    if (argc == 0) return 0;
    for (i = 0; i < s_cmdCount; i++) {
        if (strcmp(s_cmds[i].name, tokens[0]) == 0) {
            s_cmds[i].fn(argc, argv);
            return 1;
        }
    }
    return 0;
}

void mp6_console_log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fputs("[CONTROL] ", stdout);
    vprintf(fmt, ap);
    putchar('\n');
    va_end(ap);
    fflush(stdout);
}

#endif /* MP6_INPUT_SCRIPTS */
