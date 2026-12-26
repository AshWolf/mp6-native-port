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
static char *g_overlayRootPath[OVERLAY_ROOT_CAP]; /* kept for mp6_dvd_overlay_root_path */

/* ---- Live skin list ------------------------------------------------------
 * A second, small mod list that is re-read while the game runs: MP6_SKIN_LIST, else
 * <MP4 dir>/mods/characters/active.txt (same format as the mod list). Its folders sit above the
 * normal list, and a change takes effect for every file opened afterwards: the next board start,
 * minigame or MP4 minigame that loads a character picks up the new files. porting/mkchar.py writes
 * it. A file that doesn't exist is an empty list. */
#define DYN_ROOT_CAP 16
#define DYN_POLL_MS 400
#define DYN_SIG_CAP 8192

typedef struct {
    char *hostPath;
    uint32_t length;
    uint32_t gen;
} DynFile;

static char *const *g_entryPaths;     /* the FST's path table (owned by dvd_files.c) */
static uint32_t g_entryCount;
static DynFile *g_dynFile;            /* [g_entryCount], filled lazily per generation */
static char *g_dynRoot[DYN_ROOT_CAP];
static int g_dynRoots;
static uint32_t g_dynGen = 1;
static char g_dynListPath[OVERLAY_PATH_CAP];
static int g_dynListResolved;
static char g_dynSig[DYN_SIG_CAP];
static int g_dynSigLen = -1;
static uint64_t g_dynNextPollMs;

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

static uint64_t overlay_now_ms(void)
{
    return mp6_host_monotonic_ns() / 1000000u;
}

static void dyn_resolve_list_path(void)
{
    const char *env = getenv("MP6_SKIN_LIST");
    char guess[OVERLAY_PATH_CAP];
    g_dynListResolved = 1;
    g_dynListPath[0] = '\0';
    if (env != NULL) {
        if (env[0] != '\0') mp6_path_copy_checked(g_dynListPath, sizeof(g_dynListPath), env);
        return;
    }
    if (mp6_path_copy_checked(guess, sizeof(guess), __FILE__) != 0) return;
    overlay_strip_components(guess, 4);
    if (guess[0] == '\0' ||
        mp6_path_join_checked(g_dynListPath, sizeof(g_dynListPath), guess, "mods/characters/active.txt") != 0) {
        g_dynListPath[0] = '\0';
    }
}

/* Re-reads the skin list when its text changed (checked at most every DYN_POLL_MS). */
static void dyn_poll(void)
{
    char buf[DYN_SIG_CAP];
    int len = 0, i;
    FILE *f;
    uint64_t now;

    if (g_entryPaths == NULL) return;
    now = overlay_now_ms();
    if (now < g_dynNextPollMs) return;
    g_dynNextPollMs = now + DYN_POLL_MS;
    if (!g_dynListResolved) dyn_resolve_list_path();
    if (g_dynListPath[0] == '\0') return;

    f = mp6_fopen_utf8(g_dynListPath, "rb");
    if (f != NULL) {
        len = (int)fread(buf, 1, sizeof(buf) - 1, f);
        if (len < 0) len = 0;
        fclose(f);
    }
    if (len == g_dynSigLen && memcmp(buf, g_dynSig, (size_t)len) == 0) return;
    memcpy(g_dynSig, buf, (size_t)len);
    g_dynSigLen = len;

    for (i = 0; i < g_dynRoots; i++) free(g_dynRoot[i]);
    g_dynRoots = 0;
    if (len > 0) g_dynRoots = overlay_read_roots(g_dynListPath, g_dynRoot, DYN_ROOT_CAP);
    g_dynGen++;
    printf("[SKINS] skin list changed: %d folder(s)\n", g_dynRoots);
    for (i = 0; i < g_dynRoots; i++) printf("[SKINS]   %s\n", g_dynRoot[i]);
    fflush(stdout);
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
    g_entryPaths = entryPaths;
    g_entryCount = entryCount;
    g_dynFile = (DynFile *)calloc(entryCount, sizeof(DynFile));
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
        g_overlayRootPath[r] = roots[r]; /* kept: the MP4 disc overlay reads <root>/mp4/ */
    }
    printf("[MODS] %d disc file(s) replaced\n", total);
    fflush(stdout);
}

/* The guests' folders: fixed buffers, so a read on another thread never sees one freed. */
static char g_guest[MP6_OVERLAY_GUESTS][OVERLAY_PATH_CAP];

void mp6_dvd_overlay_guest_set(int charNo, const char *folder)
{
    if (charNo < 0 || charNo >= MP6_OVERLAY_GUESTS) return;
    if (folder == NULL) folder = "";
    if (strcmp(g_guest[charNo], folder) == 0) return;
    if (mp6_path_copy_checked(g_guest[charNo], OVERLAY_PATH_CAP, folder) != 0) g_guest[charNo][0] = '\0';
    g_dynGen++;
    printf("[SKINS] guest for character %d: %s\n", charNo, folder[0] != '\0' ? folder : "none");
    fflush(stdout);
}

const char *mp6_dvd_overlay_guest_get(int charNo)
{
    if (charNo < 0 || charNo >= MP6_OVERLAY_GUESTS || g_guest[charNo][0] == '\0') return NULL;
    return g_guest[charNo];
}

int mp6_dvd_overlay_standin(int charNo, char *out, size_t cap)
{
    static const char *const name[] = { "teresa", "minikoopa", "kinopiko" }; /* CHARNO_* 8..10 */
    int r;
    if (charNo < 8 || charNo > 10) return 0;
    dyn_poll();
    for (r = 0; r < g_dynRoots; r++) {
        char rel[64];
        char probe[OVERLAY_PATH_CAP];
        snprintf(rel, sizeof(rel), "standin/%s", name[charNo - 8]);
        if (mp6_path_join_checked(out, cap, g_dynRoot[r], rel) == 0 &&
            mp6_path_join_checked(probe, sizeof(probe), out, "mp4/data/mariomdl0.bin") == 0 && overlay_probe(probe) > 0) {
            return 1;
        }
    }
    return 0;
}

/* Reads a small file the disc has none of from the folder of the skin over a character (a guest's
 * first): its size, or -1. */
int mp6_dvd_overlay_skin_read(int charNo, const char *rel, void *dst, int cap)
{
    const char *guest = mp6_dvd_overlay_guest_get(charNo);
    int r;
    dyn_poll();
    for (r = guest != NULL ? -1 : 0; r < (guest != NULL ? 0 : g_dynRoots); r++) {
        char path[OVERLAY_PATH_CAP];
        FILE *f;
        int got;
        if (mp6_path_join_checked(path, sizeof(path), r < 0 ? guest : g_dynRoot[r], rel) != 0) continue;
        f = mp6_fopen_utf8(path, "rb");
        if (f == NULL) continue;
        got = (int)fread(dst, 1, (size_t)cap, f);
        fclose(f);
        return got;
    }
    return -1;
}

/* The folder of the guest whose character a disc file belongs to, or NULL. */
static const char *guest_for_file(const char *path)
{
    static const char *const prefix[MP6_OVERLAY_GUESTS] = { /* by CHARNO_* */
        "mariomdl", "luigimdl", "peachmdl", "yoshimdl", "wariomdl", "daisymdl",
        "waluigimdl", "kinopiomdl", "teresamdl", "minikoopa", "kinopikomdl",
    };
    const char *name = overlay_basename(path);
    int c;
    for (c = 0; c < MP6_OVERLAY_GUESTS; c++) {
        if (g_guest[c][0] != '\0' && strncmp(name, prefix[c], strlen(prefix[c])) == 0) return g_guest[c];
    }
    return NULL;
}

/* The live skin list's file for entry, or NULL. A guest's comes first. */
static const DynFile *dyn_get(uint32_t entry)
{
    DynFile *d;
    int r;
    if (g_dynFile == NULL || entry >= g_entryCount || g_entryPaths[entry] == NULL) return NULL;
    d = &g_dynFile[entry];
    if (d->gen != g_dynGen) {
        free(d->hostPath);
        d->hostPath = NULL;
        d->gen = g_dynGen;
        for (r = -1; r < g_dynRoots; r++) {
            const char *root = r < 0 ? guest_for_file(g_entryPaths[entry]) : g_dynRoot[r];
            char hostPath[OVERLAY_PATH_CAP];
            int64_t size;
            if (root == NULL || mp6_path_join_checked(hostPath, sizeof(hostPath), root, g_entryPaths[entry]) != 0) continue;
            size = overlay_probe(hostPath);
            if (size < 0 || size > 0x7FFFFFFF) continue;
            d->hostPath = (char *)malloc(strlen(hostPath) + 1);
            if (d->hostPath == NULL) break;
            strcpy(d->hostPath, hostPath);
            d->length = (uint32_t)size;
            printf("[SKINS] %s <- \"%s\" (%u bytes)\n", g_entryPaths[entry], hostPath, (unsigned)size);
            fflush(stdout);
            break;
        }
    }
    return d->hostPath != NULL ? d : NULL;
}

uint32_t mp6_dvd_overlay_generation(void)
{
    dyn_poll();
    return g_dynGen;
}

int mp6_dvd_overlay_search_count(void)
{
    return g_dynRoots + g_overlayRoots;
}

const char *mp6_dvd_overlay_search_path(int i)
{
    if (i < 0) return NULL;
    if (i < g_dynRoots) return g_dynRoot[i];
    return mp6_dvd_overlay_root_path(i - g_dynRoots);
}

const char *mp6_dvd_overlay_get(uint32_t entry, uint32_t *length)
{
    const DynFile *dyn;
    dyn_poll();
    dyn = dyn_get(entry);
    if (dyn != NULL) {
        if (length != NULL) *length = dyn->length;
        return dyn->hostPath;
    }
    if (g_overlay == NULL || entry >= g_overlayCount || g_overlay[entry].hostPath == NULL) return NULL;
    if (length != NULL) *length = g_overlay[entry].length;
    return g_overlay[entry].hostPath;
}

int mp6_dvd_overlay_root_count(void)
{
    return g_overlayRoots;
}

const char *mp6_dvd_overlay_root_path(int i)
{
    return (i >= 0 && i < g_overlayRoots) ? g_overlayRootPath[i] : NULL;
}
