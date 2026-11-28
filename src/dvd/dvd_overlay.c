/* MP6 native port -- loose-file mod overlay over the MP6 disc.
 *
 * Most GameBanana mods for Mario Party 6 are replacement files laid out like
 * the disc (data/w05.bin, mess/..., sound/...). This lets them run without
 * touching the extracted disc: a mod list names folders that each mirror
 * the disc's files/ partition, and a disc file any of them carries is read
 * from that folder instead.
 *
 * The list. MP6_MOD_LIST names it; unset, <MP4 dir>/mods/gamebanana/
 * active-mods.txt is used when it exists; set but empty, no mods load. Same
 * shape as the list CubeShelf hands Party Board (PARTYBOARD_MOD_LIST), so
 * either side's tools can write it:
 *   - UTF-8 text, one folder per line, highest priority first;
 *   - blank lines and lines starting with '#' are ignored, a BOM is
 *     tolerated, CRLF is fine;
 *   - a relative line is resolved against the list's own directory.
 *
 * The rules.
 *   - Load order: the first folder in the list carrying a path wins.
 *   - Matching is as case-insensitive as the host's file system (Windows:
 *     fully), the FST's own lookup already is.
 *   - Only files the disc has are replaced. The game opens files by FST
 *     path, so a file the disc lacks is never asked for; such files are
 *     simply ignored.
 *   - Loose files: a folder may carry a file at its top level that the
 *     disc keeps elsewhere (a pack shipping "w05.bin" with no data/ folder).
 *     When the disc has exactly one file of that name, the loose file
 *     replaces it.
 *   - A replacement may have any size: dvd_files.c reports its size, not
 *     the FST's.
 *
 * Built once, right after the FST loads and before the game reads a file,
 * by probing each folder for each disc file (945 on GP6E01): no directory
 * walk is needed, and only paths the game can actually open are looked at.
 * The table lives for the process; this TU is in HOST_STATE_SECTION_SOURCES
 * because, like dvd_files.c's own tables, it belongs to the running host.
 */
#include "dvd_overlay.h"
#include "mp6_path.h"
#include "mp6_utf8_file.h"
#include "host.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* SAVESTATE CARVE-OUT: see the same line in dvd_files.c. */
#include "mp6_host_section.h"

#define OVERLAY_PATH_CAP 1200
#define OVERLAY_ROOT_CAP 64

typedef struct {
    char *hostPath;
    uint32_t length;
} OverlayFile;

static OverlayFile *g_overlay;   /* [g_overlayCount], NULL until init */
static uint32_t g_overlayCount;
static int g_overlayRoots;

static void overlay_strip_components(char *path, int n)
{
    while (n-- > 0) {
        char *a = strrchr(path, '/');
        char *b = strrchr(path, '\\');
        char *cut = a > b ? a : b;
        if (cut == NULL) {
            path[0] = '\0';
            return;
        }
        *cut = '\0';
    }
}

static int overlay_is_absolute(const char *p)
{
    return p[0] == '/' || p[0] == '\\' || (isalpha((unsigned char)p[0]) && p[1] == ':');
}

/* The list to read: MP6_MOD_LIST, else the default under the MP4 dir.
 * Returns 0 when no list applies. */
static int overlay_list_path(char *out, size_t n)
{
    const char *env = getenv("MP6_MOD_LIST");
    char guess[OVERLAY_PATH_CAP];
    FILE *f;

    if (env != NULL) {
        if (env[0] == '\0') return 0;
        return mp6_path_copy_checked(out, n, env) == 0;
    }
    /* tools/build.py compiles by absolute path: dvd_overlay.c, dvd/, src/,
     * starlit-src/ leaves the MP4 dir. */
    if (mp6_path_copy_checked(guess, sizeof(guess), __FILE__) != 0) return 0;
    overlay_strip_components(guess, 4);
    if (guess[0] == '\0' ||
        mp6_path_join_checked(out, n, guess, "mods/gamebanana/active-mods.txt") != 0) {
        return 0;
    }
    f = mp6_fopen_utf8(out, "r");
    if (f == NULL) return 0;
    fclose(f);
    return 1;
}

/* Reads the list's folders into roots[] (malloc'd strings). */
static int overlay_read_roots(const char *listPath, char **roots, int cap)
{
    char dir[OVERLAY_PATH_CAP];
    char line[OVERLAY_PATH_CAP];
    int count = 0;
    int first = 1;
    FILE *f = mp6_fopen_utf8(listPath, "r");

    if (f == NULL) {
        fprintf(stderr, "[MODS] can't open mod list \"%s\" -- playing the untouched disc\n", listPath);
        return 0;
    }
    if (mp6_path_copy_checked(dir, sizeof(dir), listPath) != 0) dir[0] = '\0';
    overlay_strip_components(dir, 1);

    while (fgets(line, sizeof(line), f) != NULL) {
        char *p = line;
        char *end;
        char full[OVERLAY_PATH_CAP];

        if (first && (unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) p += 3;
        first = 0;
        while (*p == ' ' || *p == '\t') p++;
        end = p + strlen(p);
        while (end > p && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ' || end[-1] == '\t')) *--end = '\0';
        if (*p == '\0' || *p == '#') continue;

        if (overlay_is_absolute(p) || dir[0] == '\0') {
            if (mp6_path_copy_checked(full, sizeof(full), p) != 0) continue;
        } else if (mp6_path_join_checked(full, sizeof(full), dir, p) != 0) {
            continue;
        }
        if (count >= cap) {
            fprintf(stderr, "[MODS] more than %d mod folders listed; the rest are ignored\n", cap);
            break;
        }
        roots[count] = (char *)malloc(strlen(full) + 1);
        if (roots[count] == NULL) break;
        strcpy(roots[count], full);
        count++;
    }
    fclose(f);
    return count;
}

/* Size of the host file at path, or -1 when there is none. */
static int64_t overlay_probe(const char *path)
{
    Mp6HostFile *file = mp6_host_file_open(path);
    int64_t size;
    if (file == NULL) return -1;
    size = mp6_host_file_size(file);
    mp6_host_file_close(file);
    return size;
}

static const char *overlay_basename(const char *path)
{
    const char *slash = strrchr(path, '/');
    return slash != NULL ? slash + 1 : path;
}

static int overlay_name_eq(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/* Whether exactly one disc file is named like entry `i`. */
static int overlay_name_unique(char *const *entryPaths, uint32_t entryCount, uint32_t i)
{
    const char *name = overlay_basename(entryPaths[i]);
    uint32_t j;
    for (j = 0; j < entryCount; j++) {
        if (j != i && entryPaths[j] != NULL && overlay_name_eq(name, overlay_basename(entryPaths[j]))) return 0;
    }
    return 1;
}

/* Claims entry i for the file at hostPath when it exists. */
static int overlay_claim(uint32_t i, const char *hostPath)
{
    int64_t size = overlay_probe(hostPath);
    if (size < 0) return 0;
    if (size > 0x7FFFFFFF) {
        fprintf(stderr, "[MODS] \"%s\" is too large to serve; skipped\n", hostPath);
        return 0;
    }
    g_overlay[i].hostPath = (char *)malloc(strlen(hostPath) + 1);
    if (g_overlay[i].hostPath == NULL) return 0;
    strcpy(g_overlay[i].hostPath, hostPath);
    g_overlay[i].length = (uint32_t)size;
    return 1;
}

void mp6_dvd_overlay_init(char *const *entryPaths, uint32_t entryCount)
{
    char listPath[OVERLAY_PATH_CAP];
    char *roots[OVERLAY_ROOT_CAP];
    int hits[OVERLAY_ROOT_CAP];
    int rootCount, r, total = 0;
    uint32_t i;

    if (g_overlay != NULL || entryPaths == NULL || entryCount == 0) return;
    if (!overlay_list_path(listPath, sizeof(listPath))) return;
    rootCount = overlay_read_roots(listPath, roots, OVERLAY_ROOT_CAP);
    printf("[MODS] mod list \"%s\": %d folder(s)\n", listPath, rootCount);
    if (rootCount == 0) return;

    g_overlay = (OverlayFile *)calloc(entryCount, sizeof(OverlayFile));
    if (g_overlay == NULL) {
        fprintf(stderr, "[MODS] out of memory building the mod overlay -- playing the untouched disc\n");
        for (r = 0; r < rootCount; r++) free(roots[r]);
        return;
    }
    g_overlayCount = entryCount;
    g_overlayRoots = rootCount;
    memset(hits, 0, sizeof(hits));

    for (i = 0; i < entryCount; i++) {
        const char *rel = entryPaths[i];
        int nested, unique = -1;
        if (rel == NULL) continue;
        nested = strchr(rel, '/') != NULL;
        for (r = 0; r < rootCount; r++) {
            char hostPath[OVERLAY_PATH_CAP];
            if (mp6_path_join_checked(hostPath, sizeof(hostPath), roots[r], rel) == 0 &&
                overlay_claim(i, hostPath)) {
                break;
            }
            if (!nested) continue;
            if (unique < 0) unique = overlay_name_unique(entryPaths, entryCount, i);
            if (unique &&
                mp6_path_join_checked(hostPath, sizeof(hostPath), roots[r], overlay_basename(rel)) == 0 &&
                overlay_claim(i, hostPath)) {
                printf("[MODS] loose \"%s\" placed at \"%s\"\n", overlay_basename(rel), rel);
                break;
            }
        }
        if (r < rootCount) {
            hits[r]++;
            total++;
            printf("[MODS] %s <- \"%s\" (%u bytes)\n", rel, g_overlay[i].hostPath, (unsigned)g_overlay[i].length);
        }
    }

    for (r = 0; r < rootCount; r++) {
        if (hits[r] == 0) {
            fprintf(stderr,
                    "[MODS] \"%s\" replaces no disc file. Point the list at the folder holding the "
                    "disc's own folders (data/, mess/, sound/...)\n",
                    roots[r]);
        } else {
            printf("[MODS] \"%s\": %d file(s)\n", roots[r], hits[r]);
        }
        free(roots[r]);
    }
    printf("[MODS] %d disc file(s) replaced\n", total);
    fflush(stdout);
}

const char *mp6_dvd_overlay_get(uint32_t entry, uint32_t *length)
{
    if (g_overlay == NULL || entry >= g_overlayCount || g_overlay[entry].hostPath == NULL) return NULL;
    if (length != NULL) *length = g_overlay[entry].length;
    return g_overlay[entry].hostPath;
}

int mp6_dvd_overlay_root_count(void)
{
    return g_overlayRoots;
}
