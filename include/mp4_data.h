/* MP4: Mario Party 4 (GMPE01) disc access inside Starlit Party.
 *
 * Shared constants for the second disc. Two ID spaces are involved:
 *
 *   - Data numbers. MP6's game/data.c keeps its own directory table at IDs
 *     0..DataDirMax-1; MP4's directory list (include/mp4_datadir_table.h,
 *     MP4 DATADIR order) sits at directory IDs MP4_DIR_BASE + mp4DirIndex.
 *     An MP4 data number is therefore
 *         ((MP4_DIR_BASE + mp4DirIndex) << 16) | file
 *     and every HuData* entry point (sync, numbered, async, multi, direct)
 *     accepts it. MP4's own DATA_MAKE_NUM(DATADIR_X, file) values convert
 *     with MP4_DATANUM_FROM_MP4(num).
 *
 *   - DVD entry numbers. Paths spelled "mp4:/data/m412.bin" (prefix
 *     MP4_DVD_PATH_PREFIX, then an ordinary disc path) resolve against the
 *     MP4 disc's sys/fst.bin through the normal DVDConvertPathToEntrynum/
 *     DVDOpen. The MP4 FST entry i becomes entry number
 *     MP4_DVD_ENTRY_BASE + i, which DVDFastOpen accepts; MP6's FST is
 *     capped far below that (MP6_CONTENT_FST_MAX_ENTRIES), so they never
 *     collide.
 *
 * The MP4 disc root (the directory holding sys/ and files/) comes from the
 * MP4_DISC_ROOT environment variable, else <parent of starlit-src>/
 * mp4-disc/GMPE01 (src/mp4/mp4_dvd.c). It is only looked at when MP4
 * content is first requested; without it, MP4 paths and IDs report "not
 * found" and Starlit runs normally.
 *
 * Plain C, no game headers: the decomp's game/data.c includes this. */
#ifndef MP4_DATA_H
#define MP4_DATA_H

/* First Starlit data directory ID used by MP4 directories. Kept at 0x400:
 * the MP4 compatibility layer depends on this value. */
#define MP4_DIR_BASE 0x400

/* Number of MP4 data directories (entries in mp4_datadir_table.h). */
#define MP4_DIR_COUNT 140

/* Offset added to MP4 FST entry indices to form DVD entry numbers. */
#define MP4_DVD_ENTRY_BASE 0x00100000

/* Path prefix that selects the MP4 disc in the DVD layer. */
#define MP4_DVD_PATH_PREFIX "mp4:"
#define MP4_DVD_PATH_PREFIX_LEN 4

/* Starlit data number of file `file` in MP4 data directory index `dir`
 * (MP4 DATADIR order: 43 is m412). */
#define MP4_DATANUM(dir, file) \
    ((int)((((unsigned int)(MP4_DIR_BASE + (dir))) << 16) | ((unsigned int)(file) & 0xFFFFu)))

/* Converts an MP4-native data number (DATADIR_X + file, dir index in the
 * upper half) to the Starlit data number. */
#define MP4_DATANUM_FROM_MP4(num) \
    MP4_DATANUM(((unsigned int)(num) >> 16) & 0xFFFFu, (unsigned int)(num) & 0xFFFFu)

/* 1 when a Starlit data number / directory ID / DVD entry belongs to MP4. */
#define MP4_DIRID_IS_MP4(dirId) ((dirId) >= MP4_DIR_BASE && (dirId) < MP4_DIR_BASE + MP4_DIR_COUNT)
#define MP4_DATANUM_IS_MP4(num) MP4_DIRID_IS_MP4((int)((unsigned int)(num) >> 16))
#define MP4_DVD_IS_ENTRY(entry) ((entry) >= MP4_DVD_ENTRY_BASE)

/* Mod data: custom boards' archives in a loose mod folder (src/mp4/mp4_dvd.c).
 *
 *   - Directory IDs MOD_DIR_BASE + n are the archives data/w3n.bin (n = 0..9),
 *     the files the Blender board plugin builds (board id w30..w39).
 *   - Paths spelled "mod:/data/w30.bin" resolve under the mod root's files/
 *     directory: MP6_MOD_ROOT, else <parent of starlit-src>/mods/blender/mod_root/mod
 *     (the plugin's layout with its game folder set to mods/blender).
 *   - Their DVD entry numbers start at MOD_DVD_ENTRY_BASE (inside the
 *     MP4_DVD_IS_ENTRY range, so dvd_files.c routes them to mp4_dvd.c). */
#define MOD_DIR_BASE 0x500
#define MOD_DIR_COUNT 10
#define MOD_DVD_ENTRY_BASE 0x00200000
#define MOD_DVD_PATH_PREFIX "mod:"
#define MOD_DVD_PATH_PREFIX_LEN 4
#define MOD_DATANUM(dir, file) \
    ((int)((((unsigned int)(MOD_DIR_BASE + (dir))) << 16) | ((unsigned int)(file) & 0xFFFFu)))
#define MOD_DIRID_IS_MOD(dirId) ((dirId) >= MOD_DIR_BASE && (dirId) < MOD_DIR_BASE + MOD_DIR_COUNT)
#define MOD_DATANUM_IS_MOD(num) MOD_DIRID_IS_MOD((int)((unsigned int)(num) >> 16))
#define MOD_DVD_IS_ENTRY(entry) ((entry) >= MOD_DVD_ENTRY_BASE)

/* Reads up to cap bytes of a mod-folder file ("data/w30.ini", relative to files/) into dst and
 * returns the count, or -1 when it is missing. With dst NULL, returns the file's size instead.
 * mod_file_exists: 1 when the file exists and is not empty.
 * mod_file_path: 1 and its full path on this computer in out. (src/mp4/mp4_dvd.c) */
int mod_file_read(const char *relPath, void *dst, int cap);
int mod_file_exists(const char *relPath);
int mod_file_path(const char *relPath, char *out, int cap);

#ifdef __cplusplus
extern "C" {
#endif

/* 1 when the MP4 disc's FST loads (attempts the lazy load on first call). */
int mp4_dvd_available(void);

/* Whose files MP4 character charNo (0..7) wears, over any skin of its own, because the player in that
 * body is MP6 character mp6CharNo: a guest's (mp6_dvd_overlay_guest_get), else a costume over a
 * character MP4 doesn't have (mp6_dvd_overlay_standin). -1: nobody has the body. */
void mp4_dvd_body_set(int charNo, int mp6CharNo);

/* MP6_TEST_MP4_PROBE="dir:file,dir:file[,@tick]" test hook
 * (src/mp4/mp4_probe.c), called once per tick from mp6_tick_advance(); a
 * no-op unless the variable is set. */
void mp4_probe_tick(void);

#ifdef __cplusplus
}
#endif

#endif /* MP4_DATA_H */
