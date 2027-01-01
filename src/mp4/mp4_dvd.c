/* MP4: the Mario Party 4 (GMPE01) disc as a second, lazily loaded disc in
 * the DVD layer. See include/mp4_data.h for the ID scheme and
 * src/mp4/mp4_dvd.h for how src/dvd/dvd_files.c uses this.
 *
 * Same discipline as dvd_files.c's MP6 side: sys/fst.bin is kept raw
 * big-endian and read field-by-field (be32), validated by the shared
 * content_fst_validate.h checks, walked once into a reverse path table, and
 * file bytes come straight from the extracted files/ tree through the host
 * file seam. Nothing here runs until MP4 content is first requested, so a
 * machine without the MP4 disc never touches it. */
#include "mp4_dvd.h"
#include "../dvd/dvd_overlay.h"
#include "be.h"
#include "mp6_path.h"
#include "mp6_utf8_file.h"
#include "../content/content_fst_validate.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Savestate carve-out: every static here is host-owned (heap FST blob, path
 * strings, host handles, this machine's disc root). Must follow this TU's
 * own includes -- see dvd_files.c for why. */
#include "mp6_host_section.h"

#define MP4_PATH_CAP 1200
#define MP4_HANDLE_CAP 16

typedef struct {
    Mp6HostFile *file;
    uint32_t lastUse;
    uint32_t users;
    uint32_t gen; /* mp6_dvd_overlay_generation() when opened */
} Mp4DiscFile;

static char g_mp4FilesRoot[MP4_PATH_CAP];
static int g_mp4LoadAttempted;
static int g_mp4Ok;
static uint8_t *g_mp4Fst;
static uint32_t g_mp4MaxEntry;
static const char *g_mp4Strings;
static char **g_mp4Paths;       /* [g_mp4MaxEntry]: disc-relative path of FILE entries */
static Mp4DiscFile *g_mp4Files; /* [g_mp4MaxEntry] */
static int g_mp4HandleCount;
static uint32_t g_mp4UseClock;

/* Mod replacements for MP4 disc files. A mod folder on the shared mod list (dvd_overlay.c) may hold
 * an "mp4" subfolder laid out like the MP4 disc's files/ partition (mp4/data/mariomdl0.bin, ...);
 * a file it carries is served instead of the disc's, from the first folder on the list that has
 * it. Looked up the first time each file is asked for. A replacement may have any size. */
typedef struct {
    char *hostPath;
    uint32_t length;
    uint32_t gen; /* mp6_dvd_overlay_generation() the lookup was made under; 0 = not yet */
} Mp4Replacement;

static Mp4Replacement *g_mp4Repl; /* [g_mp4MaxEntry] */

static uint32_t mp4_fst_u32(uint32_t entry, uint32_t field)
{
    return be32(g_mp4Fst + entry * 12u + field * 4u);
}

static int mp4_fst_is_dir(uint32_t i) { return (mp4_fst_u32(i, 0) & 0xFF000000u) != 0; }
static uint32_t mp4_fst_name_off(uint32_t i) { return mp4_fst_u32(i, 0) & 0x00FFFFFFu; }
static uint32_t mp4_fst_field1(uint32_t i) { return mp4_fst_u32(i, 1); }
static uint32_t mp4_fst_field2(uint32_t i) { return mp4_fst_u32(i, 2); }

static int mp4_file_exists(const char *path)
{
    FILE *f = mp6_fopen_utf8(path, "rb");
    if (f == NULL) return 0;
    fclose(f);
    return 1;
}

/* Accepts `root` (a directory holding sys/fst.bin and files/) when its
 * fst.bin opens; publishes files root and returns the fst path in fstOut. */
static int mp4_try_root(const char *root, char *fstOut, size_t fstN)
{
    char fst[MP4_PATH_CAP];
    char files[MP4_PATH_CAP];
    if (root == NULL || root[0] == '\0') return 0;
    if (mp6_path_join_checked(fst, sizeof(fst), root, "sys/fst.bin") != 0 ||
        mp6_path_join_checked(files, sizeof(files), root, "files") != 0) {
        return 0;
    }
    if (!mp4_file_exists(fst)) return 0;
    if (mp6_path_copy_checked(fstOut, fstN, fst) != 0) return 0;
    memcpy(g_mp4FilesRoot, files, sizeof(files));
    return 1;
}

/* Removes `count` trailing path components (either separator). Leaves "."
 * when nothing remains. */
static void mp4_strip_components(char *path, int count)
{
    while (count-- > 0) {
        char *slash = strrchr(path, '/');
        char *back = strrchr(path, '\\');
        if (back != NULL && (slash == NULL || back > slash)) slash = back;
        if (slash == NULL) {
            strcpy(path, ".");
            return;
        }
        *slash = '\0';
    }
}

/* MP4_DISC_ROOT, else <parent of starlit-src>/mp4-disc/GMPE01. The source
 * tree is found from this file's own build-time path (tools/build.py
 * compiles by absolute path), with cwd-relative spellings as a fallback for
 * runs from starlit-src/ or starlit-src/build/. */
static int mp4_resolve_root(char *fstOut, size_t fstN)
{
    const char *env = getenv("MP4_DISC_ROOT");
    char guess[MP4_PATH_CAP];
    char root[MP4_PATH_CAP];

    if (env != NULL && env[0] != '\0') {
        if (mp4_try_root(env, fstOut, fstN)) return 1;
        fprintf(stderr, "[MP4] MP4_DISC_ROOT=\"%s\" has no sys/fst.bin -- MP4 disc unavailable\n", env);
        return 0;
    }
    if (mp6_path_copy_checked(guess, sizeof(guess), __FILE__) == 0) {
        mp4_strip_components(guess, 4); /* mp4_dvd.c, mp4/, src/, starlit-src/ */
        if (mp6_path_join_checked(root, sizeof(root), guess, "mp4-disc/GMPE01") == 0 &&
            mp4_try_root(root, fstOut, fstN)) {
            return 1;
        }
    }
    if (mp4_try_root("../mp4-disc/GMPE01", fstOut, fstN)) return 1;
    if (mp4_try_root("../../mp4-disc/GMPE01", fstOut, fstN)) return 1;
    return 0;
}

static int mp4_walk(uint32_t dirIdx, const char *prefix, size_t prefixLen)
{
    uint32_t i = dirIdx + 1;
    uint32_t end = mp4_fst_field2(dirIdx);
    while (i < end) {
        const char *name = g_mp4Strings + mp4_fst_name_off(i);
        size_t nameLen = strlen(name);
        char full[1024];
        size_t fullLen = prefixLen + (prefixLen ? 1 : 0) + nameLen;
        if (fullLen >= sizeof(full)) return 0;
        if (prefixLen) {
            memcpy(full, prefix, prefixLen);
            full[prefixLen] = '/';
            memcpy(full + prefixLen + 1, name, nameLen + 1);
        } else {
            memcpy(full, name, nameLen + 1);
        }
        if (mp4_fst_is_dir(i)) {
            if (!mp4_walk(i, full, fullLen)) return 0;
            i = mp4_fst_field2(i);
        } else {
            g_mp4Paths[i] = (char *)malloc(fullLen + 1);
            if (g_mp4Paths[i] == NULL) return 0;
            memcpy(g_mp4Paths[i], full, fullLen + 1);
            i++;
        }
    }
    return 1;
}

static void mp4_discard(void)
{
    uint32_t i;
    if (g_mp4Paths != NULL) {
        for (i = 0; i < g_mp4MaxEntry; i++) free(g_mp4Paths[i]);
        free(g_mp4Paths);
    }
    if (g_mp4Repl != NULL) {
        for (i = 0; i < g_mp4MaxEntry; i++) free(g_mp4Repl[i].hostPath);
        free(g_mp4Repl);
    }
    free(g_mp4Files);
    free(g_mp4Fst);
    g_mp4Repl = NULL;
    g_mp4Paths = NULL;
    g_mp4Files = NULL;
    g_mp4Fst = NULL;
    g_mp4Strings = NULL;
    g_mp4MaxEntry = 0;
}

static void mp4_load_once(void)
{
    char fstPath[MP4_PATH_CAP];
    char err[256];
    FILE *f;
    long size;

    if (g_mp4LoadAttempted) return;
    g_mp4LoadAttempted = 1;

    if (!mp4_resolve_root(fstPath, sizeof(fstPath))) {
        printf("[MP4] no MP4 disc found (set MP4_DISC_ROOT to the directory holding sys/ and files/) "
               "-- MP4 content unavailable\n");
        fflush(stdout);
        return;
    }
    f = mp6_fopen_utf8(fstPath, "rb");
    if (f == NULL) return;
    if (fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) < 12 ||
        size > (long)MP6_CONTENT_FST_MAX_BYTES || fseek(f, 0, SEEK_SET) != 0) {
        fprintf(stderr, "[MP4] fst.bin at \"%s\" has an invalid size\n", fstPath);
        fclose(f);
        return;
    }
    g_mp4Fst = (uint8_t *)malloc((size_t)size);
    if (g_mp4Fst == NULL || fread(g_mp4Fst, 1, (size_t)size, f) != (size_t)size) {
        fprintf(stderr, "[MP4] failed to read fst.bin at \"%s\"\n", fstPath);
        fclose(f);
        mp4_discard();
        return;
    }
    fclose(f);
    if (!mp6_content_fst_validate(g_mp4Fst, (size_t)size, err, sizeof(err))) {
        fprintf(stderr, "[MP4] refusing malformed fst.bin at \"%s\": %s\n", fstPath, err);
        mp4_discard();
        return;
    }
    g_mp4MaxEntry = mp4_fst_field2(0);
    g_mp4Strings = (const char *)(g_mp4Fst + g_mp4MaxEntry * 12u);
    g_mp4Paths = (char **)calloc(g_mp4MaxEntry, sizeof(char *));
    g_mp4Files = (Mp4DiscFile *)calloc(g_mp4MaxEntry, sizeof(Mp4DiscFile));
    g_mp4Repl = (Mp4Replacement *)calloc(g_mp4MaxEntry, sizeof(Mp4Replacement));
    if (g_mp4Paths == NULL || g_mp4Files == NULL || g_mp4Repl == NULL || !mp4_walk(0, "", 0)) {
        fprintf(stderr, "[MP4] out of memory/path capacity building the MP4 FST table\n");
        mp4_discard();
        return;
    }
    g_mp4Ok = 1;
    printf("[MP4] fst.bin loaded: %u entries from \"%s\" (entry numbers from 0x%X)\n",
           (unsigned)g_mp4MaxEntry, fstPath, (unsigned)MP4_DVD_ENTRY_BASE);
    fflush(stdout);
}

/* ---- Mod folder ("mod:" paths) --------------------------------------------
 * Loose files under <mod root>/files, for custom boards built by the Blender
 * board plugin. Each distinct path that exists gets a slot; its entry number
 * is MOD_DVD_ENTRY_BASE + slot + 1. The file size is taken when the slot is
 * made, so rebuild the board before starting the game. */
#define MOD_SLOT_CAP 96

typedef struct {
    const char *root; /* files/ directory it lives under: the mod folder or the MP7 disc */
    char *relPath;
    uint32_t length;
    Mp4DiscFile disc;
} ModFile;

static char g_modFilesRoot[MP4_PATH_CAP];
static int g_modRootResolved;
static ModFile g_modFiles[MOD_SLOT_CAP];
static int g_modFileCount;

static int mod_resolve_root(void)
{
    const char *env = getenv("MP6_MOD_ROOT");
    char guess[MP4_PATH_CAP];

    if (g_modRootResolved) return g_modFilesRoot[0] != '\0';
    g_modRootResolved = 1;
    if (env != NULL && env[0] != '\0') {
        if (mp6_path_join_checked(g_modFilesRoot, sizeof(g_modFilesRoot), env, "files") != 0) g_modFilesRoot[0] = '\0';
    } else if (mp6_path_copy_checked(guess, sizeof(guess), __FILE__) == 0) {
        mp4_strip_components(guess, 4); /* mp4_dvd.c, mp4/, src/, starlit-src/ */
        if (mp6_path_join_checked(g_modFilesRoot, sizeof(g_modFilesRoot), guess,
                                  "mods/blender/mod_root/mod/files") != 0) {
            g_modFilesRoot[0] = '\0';
        }
    }
    printf("[MOD] mod files root: \"%s\"\n", g_modFilesRoot);
    fflush(stdout);
    return g_modFilesRoot[0] != '\0';
}

static ModFile *mod_file_get(int32_t entry)
{
    uint32_t i;
    if (!MOD_DVD_IS_ENTRY(entry)) return NULL;
    i = (uint32_t)entry - MOD_DVD_ENTRY_BASE;
    if (i == 0 || i > (uint32_t)g_modFileCount) return NULL;
    return &g_modFiles[i - 1];
}

static int32_t mod_slot_for(const char *root, const char *path)
{
    char hostPath[MP4_PATH_CAP];
    Mp6HostFile *file;
    int64_t size;
    int i;
    size_t len;

    while (*path == '/') path++;
    for (i = 0; i < g_modFileCount; i++) {
        if (g_modFiles[i].root == root && strcmp(g_modFiles[i].relPath, path) == 0) return (int32_t)(MOD_DVD_ENTRY_BASE + i + 1);
    }
    if (g_modFileCount >= MOD_SLOT_CAP) return -1;
    if (mp6_path_join_checked(hostPath, sizeof(hostPath), root, path) != 0) return -1;
    file = mp6_host_file_open(hostPath);
    if (file == NULL) {
        printf("[MOD] \"%s\" not found (looked for \"%s\")\n", path, hostPath);
        fflush(stdout);
        return -1;
    }
    size = mp6_host_file_size(file);
    mp6_host_file_close(file);
    if (size <= 0 || size > 0x7FFFFFFF) return -1;
    len = strlen(path);
    g_modFiles[g_modFileCount].relPath = (char *)malloc(len + 1);
    if (g_modFiles[g_modFileCount].relPath == NULL) return -1;
    memcpy(g_modFiles[g_modFileCount].relPath, path, len + 1);
    g_modFiles[g_modFileCount].root = root;
    g_modFiles[g_modFileCount].length = (uint32_t)size;
    memset(&g_modFiles[g_modFileCount].disc, 0, sizeof(Mp4DiscFile));
    g_modFileCount++;
    printf("[MOD] \"%s\": %u bytes (entry 0x%X)\n", path, (unsigned)size,
           (unsigned)(MOD_DVD_ENTRY_BASE + g_modFileCount));
    fflush(stdout);
    return (int32_t)(MOD_DVD_ENTRY_BASE + g_modFileCount);
}

int32_t mod_dvd_path_to_entrynum(const char *path)
{
    if (path == NULL || !mod_resolve_root()) return -1;
    return mod_slot_for(g_modFilesRoot, path);
}

/* A file of another extracted disc: its root is $env, else <parent of starlit-src>/<dir>. */
static int32_t other_disc_entrynum(char *root, const char *env, const char *dir, const char *path)
{
    if (path == NULL) return -1;
    if (root[0] == '\0') {
        const char *set = getenv(env);
        char guess[MP4_PATH_CAP];
        if (set != NULL && set[0] != '\0') {
            if (mp6_path_join_checked(root, MP4_PATH_CAP, set, "files") != 0) root[0] = '\0';
        } else if (mp6_path_copy_checked(guess, sizeof(guess), __FILE__) == 0) {
            mp4_strip_components(guess, 4);
            if (mp6_path_join_checked(root, MP4_PATH_CAP, guess, dir) != 0) root[0] = '\0';
        }
        if (root[0] == '\0') return -1;
    }
    return mod_slot_for(root, path);
}

int32_t mp7_dvd_path_to_entrynum(const char *path)
{
    static char root[MP4_PATH_CAP];
    return other_disc_entrynum(root, "MP7_DISC_ROOT", "mp7-disc/GP7E01/files", path);
}

int32_t mp5_dvd_path_to_entrynum(const char *path)
{
    static char root[MP4_PATH_CAP];
    return other_disc_entrynum(root, "MP5_DISC_ROOT", "mp5-disc/GP5E01/files", path);
}

static Mp6HostFile *mod_acquire(ModFile *m)
{
    char hostPath[MP4_PATH_CAP];
    if (m->disc.file == NULL) {
        if (mp6_path_join_checked(hostPath, sizeof(hostPath), m->root, m->relPath) != 0) return NULL;
        m->disc.file = mp6_host_file_open(hostPath);
        if (m->disc.file == NULL) return NULL;
    }
    m->disc.users++;
    return m->disc.file;
}

static void mod_release(ModFile *m)
{
    if (m->disc.users > 0) m->disc.users--;
}

/* Plain reads of small mod-folder files (custom board settings, src/mp4/mod_board.c). These
 * bypass the DVD slot table so checking for a file never uses up a slot. */
int mod_file_read(const char *relPath, void *dst, int cap)
{
    char hostPath[MP4_PATH_CAP];
    Mp6HostFile *file;
    int64_t size;
    int64_t got;

    if (relPath == NULL || !mod_resolve_root()) return -1;
    while (*relPath == '/') relPath++;
    if (mp6_path_join_checked(hostPath, sizeof(hostPath), g_modFilesRoot, relPath) != 0) return -1;
    file = mp6_host_file_open(hostPath);
    if (file == NULL) return -1;
    size = mp6_host_file_size(file);
    if (size < 0) {
        mp6_host_file_close(file);
        return -1;
    }
    if (dst == NULL || cap <= 0) {
        mp6_host_file_close(file);
        return size > 0x7FFFFFFF ? 0x7FFFFFFF : (int)size;
    }
    if (size > cap) size = cap;
    got = size > 0 ? mp6_host_file_read_at(file, dst, (size_t)size, 0) : 0;
    mp6_host_file_close(file);
    return got < 0 ? -1 : (int)got;
}

int mod_file_path(const char *relPath, char *out, int cap)
{
    if (relPath == NULL || !mod_resolve_root()) return 0;
    return mp6_path_join_checked(out, (size_t)cap, g_modFilesRoot, relPath) == 0;
}

int mod_file_exists(const char *relPath)
{
    return mod_file_read(relPath, NULL, 0) > 0;
}

int mp4_dvd_available(void)
{
    mp4_load_once();
    return g_mp4Ok;
}

static int mp4_name_matches(const char *seg, uint32_t segLen, const char *name)
{
    uint32_t i;
    for (i = 0; i < segLen; i++) {
        if (name[i] == '\0') return 0;
        if (tolower((unsigned char)seg[i]) != tolower((unsigned char)name[i])) return 0;
    }
    return name[segLen] == '\0';
}

/* Same grammar as dvd_files.c's mp6_dvd_path_to_entrynum (root-relative,
 * '/', './', '../', case-insensitive names). */
int32_t mp4_dvd_path_to_entrynum(const char *path)
{
    uint32_t dir = 0;
    const char *p = path;

    if (path == NULL) return -1;
    mp4_load_once();
    if (!g_mp4Ok) return -1;
    for (;;) {
        if (*p == '\0') return (int32_t)(MP4_DVD_ENTRY_BASE + dir);
        if (*p == '/') { dir = 0; p++; continue; }
        if (p[0] == '.' && p[1] == '.' && p[2] == '/') { dir = mp4_fst_field1(dir); p += 3; continue; }
        if (p[0] == '.' && p[1] == '.' && p[2] == '\0') return (int32_t)(MP4_DVD_ENTRY_BASE + mp4_fst_field1(dir));
        if (p[0] == '.' && p[1] == '/') { p += 2; continue; }
        if (p[0] == '.' && p[1] == '\0') return (int32_t)(MP4_DVD_ENTRY_BASE + dir);
        {
            uint32_t segLen = 0, i, end, found = 0xFFFFFFFFu;
            int wantDir;
            while (p[segLen] != '\0' && p[segLen] != '/') segLen++;
            wantDir = p[segLen] == '/';
            end = mp4_fst_field2(dir);
            for (i = dir + 1; i < end;) {
                int isDir = mp4_fst_is_dir(i);
                if (!(!isDir && wantDir) &&
                    mp4_name_matches(p, segLen, g_mp4Strings + mp4_fst_name_off(i))) {
                    found = i;
                    break;
                }
                i = isDir ? mp4_fst_field2(i) : i + 1;
            }
            if (found == 0xFFFFFFFFu) return -1;
            if (!wantDir) return (int32_t)(MP4_DVD_ENTRY_BASE + found);
            dir = found;
            p += segLen + 1;
        }
    }
}

/* Index of an MP4 FILE entry, or -1. */
static int32_t mp4_file_index(int32_t entry)
{
    uint32_t i;
    if (!MP4_DVD_IS_ENTRY(entry)) return -1;
    mp4_load_once();
    if (!g_mp4Ok) return -1;
    i = (uint32_t)entry - MP4_DVD_ENTRY_BASE;
    if (i == 0 || i >= g_mp4MaxEntry || mp4_fst_is_dir(i) || g_mp4Paths[i] == NULL) return -1;
    return (int32_t)i;
}

/* The borrowed folders by MP4 character (see mp4_data.h). */
static char g_mp4Guest[8][MP4_PATH_CAP];
static uint32_t g_mp4GuestGen;

void mp4_dvd_body_set(int charNo, int mp6CharNo)
{
    char standin[MP4_PATH_CAP];
    const char *folder;
    if (charNo < 0 || charNo >= 8) return;
    folder = mp6_dvd_overlay_guest_get(mp6CharNo);
    if (folder == NULL) folder = mp6_dvd_overlay_standin(mp6CharNo, standin, sizeof(standin)) ? standin : "";
    if (strcmp(g_mp4Guest[charNo], folder) == 0) return;
    if (mp6_path_copy_checked(g_mp4Guest[charNo], MP4_PATH_CAP, folder) != 0) g_mp4Guest[charNo][0] = '\0';
    g_mp4GuestGen++;
}

static const char *mp4_guest_for_file(const char *path)
{
    static const char *const prefix[8] = { "mariomdl", "luigimdl", "peachmdl", "yoshimdl",
                                           "wariomdl", "donkeymdl", "daisymdl", "waluigimdl" };
    const char *name = strrchr(path, '/');
    int c;
    name = name != NULL ? name + 1 : path;
    for (c = 0; c < 8; c++) {
        if (g_mp4Guest[c][0] != '\0' && strncmp(name, prefix[c], strlen(prefix[c])) == 0) return g_mp4Guest[c];
    }
    return NULL;
}

/* The mod file replacing MP4 file entry i, or NULL. */
static const Mp4Replacement *mp4_replacement(uint32_t i)
{
    Mp4Replacement *r = &g_mp4Repl[i];
    uint32_t gen = mp6_dvd_overlay_generation() + g_mp4GuestGen; /* both only grow */
    int k;
    if (r->gen == gen) return r->hostPath != NULL ? r : NULL;
    free(r->hostPath);
    r->hostPath = NULL;
    r->gen = gen;
    for (k = -1; k < mp6_dvd_overlay_search_count(); k++) {
        const char *root = k < 0 ? mp4_guest_for_file(g_mp4Paths[i]) : mp6_dvd_overlay_search_path(k);
        char sub[MP4_PATH_CAP];
        char host[MP4_PATH_CAP];
        Mp6HostFile *file;
        int64_t size;
        if (root == NULL || mp6_path_join_checked(sub, sizeof(sub), root, "mp4") != 0 ||
            mp6_path_join_checked(host, sizeof(host), sub, g_mp4Paths[i]) != 0) {
            continue;
        }
        file = mp6_host_file_open(host);
        if (file == NULL) continue;
        size = mp6_host_file_size(file);
        mp6_host_file_close(file);
        if (size <= 0 || size > 0x7FFFFFFF) continue;
        r->hostPath = (char *)malloc(strlen(host) + 1);
        if (r->hostPath == NULL) return NULL;
        strcpy(r->hostPath, host);
        r->length = (uint32_t)size;
        printf("[MODS] MP4 %s <- \"%s\" (%u bytes)\n", g_mp4Paths[i], host, (unsigned)size);
        fflush(stdout);
        return r;
    }
    return NULL;
}

const char *mp4_dvd_entry_relpath(int32_t entry)
{
    if (MOD_DVD_IS_ENTRY(entry)) { ModFile *m = mod_file_get(entry); return m ? m->relPath : NULL; }
    int32_t i = mp4_file_index(entry);
    return i < 0 ? NULL : g_mp4Paths[i];
}

uint32_t mp4_dvd_entry_length(int32_t entry)
{
    if (MOD_DVD_IS_ENTRY(entry)) { ModFile *m = mod_file_get(entry); return m ? m->length : 0; }
    int32_t i = mp4_file_index(entry);
    const Mp4Replacement *r;
    if (i < 0) return 0;
    r = mp4_replacement((uint32_t)i);
    return r != NULL ? r->length : mp4_fst_field2((uint32_t)i);
}

static void mp4_evict_idle(void)
{
    uint32_t i;
    Mp4DiscFile *oldest = NULL;
    for (i = 0; i < g_mp4MaxEntry; i++) {
        Mp4DiscFile *d = &g_mp4Files[i];
        if (d->file != NULL && d->users == 0 && (oldest == NULL || d->lastUse < oldest->lastUse)) oldest = d;
    }
    if (oldest != NULL) {
        mp6_host_file_close(oldest->file);
        oldest->file = NULL;
        g_mp4HandleCount--;
    }
}

Mp6HostFile *mp4_dvd_acquire(int32_t entry)
{
    char hostPath[MP4_PATH_CAP];
    int32_t i = mp4_file_index(entry);
    Mp4DiscFile *d;
    if (MOD_DVD_IS_ENTRY(entry)) { ModFile *m = mod_file_get(entry); return m ? mod_acquire(m) : NULL; }
    if (i < 0) return NULL;
    d = &g_mp4Files[i];
    if (d->file != NULL && d->users == 0 && d->gen != mp6_dvd_overlay_generation()) {
        /* the live skin list changed since this handle was opened: reopen whatever serves it now */
        mp6_host_file_close(d->file);
        d->file = NULL;
        g_mp4HandleCount--;
    }
    if (d->file == NULL) {
        Mp6HostFile *file;
        int64_t size;
        const Mp4Replacement *repl = mp4_replacement((uint32_t)i);
        if (repl != NULL) {
            if (mp6_path_copy_checked(hostPath, sizeof(hostPath), repl->hostPath) != 0) return NULL;
        } else if (mp6_path_join_checked(hostPath, sizeof(hostPath), g_mp4FilesRoot, g_mp4Paths[i]) != 0) {
            return NULL;
        }
        file = mp6_host_file_open(hostPath);
        if (file == NULL) {
            printf("[MP4] \"%s\" is in the MP4 FST but missing on disk (looked for \"%s\")\n",
                   g_mp4Paths[i], hostPath);
            return NULL;
        }
        size = mp6_host_file_size(file);
        if (size < 0 || (repl == NULL && (uint64_t)size != mp4_fst_field2((uint32_t)i))) {
            fprintf(stderr, "[MP4] host file size for \"%s\" is %lld, fst.bin requires %u -- refusing\n",
                    g_mp4Paths[i], (long long)size, (unsigned)mp4_fst_field2((uint32_t)i));
            mp6_host_file_close(file);
            return NULL;
        }
        if (g_mp4HandleCount >= MP4_HANDLE_CAP) mp4_evict_idle();
        d->file = file;
        d->gen = mp6_dvd_overlay_generation();
        g_mp4HandleCount++;
    }
    d->users++;
    d->lastUse = ++g_mp4UseClock;
    return d->file;
}

Mp6HostFile *mp4_dvd_entry_file(int32_t entry)
{
    if (MOD_DVD_IS_ENTRY(entry)) { ModFile *m = mod_file_get(entry); return m ? m->disc.file : NULL; }
    int32_t i = mp4_file_index(entry);
    return i < 0 ? NULL : g_mp4Files[i].file;
}

void mp4_dvd_release(int32_t entry)
{
    if (MOD_DVD_IS_ENTRY(entry)) { ModFile *m = mod_file_get(entry); if (m) mod_release(m); return; }
    int32_t i = mp4_file_index(entry);
    if (i < 0) return;
    if (g_mp4Files[i].users > 0) g_mp4Files[i].users--;
    g_mp4Files[i].lastUse = ++g_mp4UseClock;
}

int64_t mp4_dvd_read_entry_now(int32_t entry, void *dst, uint32_t length)
{
    Mp6HostFile *file = mp4_dvd_acquire(entry);
    int64_t got;
    if (file == NULL) return -1;
    got = mp6_host_file_read_at(file, dst, length, 0);
    mp4_dvd_release(entry);
    return got;
}
