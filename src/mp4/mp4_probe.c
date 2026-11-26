/* MP4: MP6_TEST_MP4_PROBE -- reads MP4 data files through the normal data
 * API once after boot and reports what came back.
 *
 *   MP6_TEST_MP4_PROBE="43:0,43:1[,@tick]"
 *
 * Each item is mp4DirIndex:file (MP4 DATADIR order; 43 is m412). From tick
 * 300 (or @tick), on the game thread (mp6_tick_advance), each file is read
 * with HuDataSelHeapReadNum(MP4_DATANUM(dir, file), ...) and logged: decoded
 * size, decode type, the archive's file count and the first bytes. A file
 * starting with "HSFV" that carries geometry (objects and vertices, not a
 * motion-only bank, which the model path cannot take) is also built with
 * Hu3DModelCreate, its model id logged, then killed. Everything the probe
 * allocates is freed by its own tag, and a directory the game did not have
 * open is closed again. A complete no-op unless the variable is set. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"

#include "be.h"
#include "mp6_boot.h" /* mp6_tick_count */
#include "mp4_data.h"

#define MP4_PROBE_TAG 0x4D503450 /* 'MP4P' */
#define MP4_PROBE_MAX 32

static int g_probeState = -1; /* -1 unparsed, 0 off, 1 armed, 2 done */
static long g_probeTick = 300;
static int g_probeCount;
static int g_probeDir[MP4_PROBE_MAX];
static int g_probeFile[MP4_PROBE_MAX];

static void mp4_probe_parse(void)
{
    const char *e = getenv("MP6_TEST_MP4_PROBE");
    const char *p = e;
    g_probeState = 0;
    if (e == NULL || e[0] == '\0') return;
    while (*p != '\0') {
        char *end;
        long a, b;
        while (*p == ',' || *p == ' ') p++;
        if (*p == '\0') break;
        if (*p == '@') {
            a = strtol(p + 1, &end, 10);
            if (end != p + 1 && a > 0) g_probeTick = a;
            p = end;
            continue;
        }
        a = strtol(p, &end, 0);
        if (end == p || *end != ':') break;
        p = end + 1;
        b = strtol(p, &end, 0);
        if (end == p) break;
        p = end;
        if (a < 0 || a >= MP4_DIR_COUNT || b < 0 || b > 0xFFFF || g_probeCount >= MP4_PROBE_MAX) {
            fprintf(stderr, "[MP4-PROBE] skipping out-of-range item %ld:%ld\n", a, b);
            continue;
        }
        g_probeDir[g_probeCount] = (int)a;
        g_probeFile[g_probeCount] = (int)b;
        g_probeCount++;
    }
    if (*p != '\0') {
        fprintf(stderr, "[MP4-PROBE] could not parse MP6_TEST_MP4_PROBE=\"%s\" near \"%s\" "
                "(want dir:file[,dir:file...][,@tick])\n", e, p);
    }
    if (g_probeCount == 0) return;
    g_probeState = 1;
    printf("[MP4-PROBE] armed: %d file(s) at tick %ld\n", g_probeCount, g_probeTick);
    fflush(stdout);
}

/* An HSF with geometry (object and vertex sections), not a motion bank.
 * Header: "HSFV037\0", then {offset, count} pairs; vertex is pair 4,
 * object pair 8. */
static int mp4_probe_hsf_is_model(const void *buf, s32 size)
{
    const u8 *b = (const u8 *)buf;
    if (size < 8 + 9 * 8 || memcmp(b, "HSFV", 4) != 0) return 0;
    return be32(b + 8 + 4 * 8 + 4) != 0 && be32(b + 8 + 8 * 8 + 4) != 0;
}

static const char *mp4_probe_same(const void *got, const void *want, u32 len)
{
    if (got == NULL) return "FAILED";
    return memcmp(got, want, len) == 0 ? "ok" : "MISMATCH";
}

/* The other read paths must return the same bytes as the numbered read:
 * direct (HuDataReadNumHeapShortForce), async (HuDataDirReadAsync then
 * HuDataReadNum) and multi (HuDataReadMulti). Only run when the probe owns
 * the directory, since it closes and reloads it. */
static void mp4_probe_paths(int dir, int file, int num, const void *want, u32 len)
{
    const char *direct, *async = "FAILED", *multi;
    void *got;
    void **gotMulti;
    int list[2];
    s32 statId;

    got = HuDataReadNumHeapShortForce((u32)num, MP4_PROBE_TAG, HEAP_MODEL);
    direct = mp4_probe_same(got, want, len);

    HuDataDirClose(num);
    statId = HuDataDirReadAsync(num);
    if (statId >= 0 && statId < 0x10000) {
        while (!HuDataGetAsyncStat(statId)) {
        }
        got = HuDataReadNum(num, MP4_PROBE_TAG);
        async = mp4_probe_same(got, want, len);
    }
    HuDataDirClose(num);

    list[0] = num;
    list[1] = HU_DATANUM_NONE;
    gotMulti = HuDataReadMulti(list);
    multi = mp4_probe_same(gotMulti ? gotMulti[0] : NULL, want, len);
    if (gotMulti != NULL) HuDataCloseMulti(gotMulti);

    HuMemDirectFreeNum(HEAP_HEAP, MP4_PROBE_TAG);
    printf("[MP4-PROBE] %d:%d: other read paths: direct=%s async=%s multi=%s\n", dir, file, direct, async,
           multi);
}

static void mp4_probe_one(int dir, int file)
{
    int num = MP4_DATANUM(dir, file);
    int dirWasOpen = HuDataReadChk(num) >= 0;
    void *buf;
    void *dirP;
    HUDATASTAT *stat;
    s32 size;
    char hex[3 * 16 + 1];
    int i, n;

    buf = HuDataSelHeapReadNum(num, MP4_PROBE_TAG, HEAP_MODEL);
    if (buf == NULL) {
        printf("[MP4-PROBE] %d:%d (0x%08x): read FAILED (MP4 disc %s)\n", dir, file, (unsigned)num,
               mp4_dvd_available() ? "present" : "absent");
        fflush(stdout);
        return;
    }
    size = HuDataGetSize(num); /* also refreshes the slot's rawLen/decodeType for this file */
    dirP = HuDataGetDirPtr(num);
    stat = dirP != NULL ? HuDataGetStatus(dirP) : NULL;
    n = size < 16 ? (int)size : 16;
    for (i = 0; i < n; i++) snprintf(hex + i * 3, 4, "%02x ", ((const u8 *)buf)[i]);
    hex[n * 3] = '\0';
    printf("[MP4-PROBE] %d:%d (0x%08x): size=%d rawLen=%u decodeType=%d archiveFiles=%u first=%s\n",
           dir, file, (unsigned)num, (int)size, stat ? (unsigned)stat->rawLen : 0u,
           stat ? (int)stat->decodeType : -1, dirP ? (unsigned)be32(dirP) : 0u, hex);

    if (memcmp(buf, "HSFV", 4) == 0) {
        if (mp4_probe_hsf_is_model(buf, size)) {
            HU3D_MODELID model = Hu3DModelCreate(buf);
            printf("[MP4-PROBE] %d:%d: Hu3DModelCreate -> model id %d\n", dir, file, (int)model);
            if (model != HU3D_MODELID_NONE) {
                Hu3DModelKill(model);
                printf("[MP4-PROBE] %d:%d: model %d killed\n", dir, file, (int)model);
            }
        } else {
            printf("[MP4-PROBE] %d:%d: HSF without geometry (motion bank) -- no model built\n", dir, file);
        }
    }
    fflush(stdout);
    if (!dirWasOpen) mp4_probe_paths(dir, file, num, buf, stat ? stat->rawLen : 0);
    HuMemDirectFreeNum(HEAP_MODEL, MP4_PROBE_TAG);
    if (!dirWasOpen) HuDataDirClose(num);
}

void mp4_probe_tick(void)
{
    int i;
    if (g_probeState == 0 || g_probeState == 2) return;
    if (g_probeState == -1) {
        mp4_probe_parse();
        if (g_probeState != 1) return;
    }
    if (mp6_tick_count < g_probeTick) return;
    if (HuMemHeapPtrGet(HEAP_MODEL) == NULL) return; /* heaps not up yet */
    g_probeState = 2;
    printf("[MP4-PROBE] running at tick %ld (MP4 disc %s)\n", (long)mp6_tick_count,
           mp4_dvd_available() ? "present" : "absent");
    for (i = 0; i < g_probeCount; i++) mp4_probe_one(g_probeDir[i], g_probeFile[i]);
    printf("[MP4-PROBE] done\n");
    fflush(stdout);
}
