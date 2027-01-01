/* MP4: the second disc's FST and host files, for src/dvd/dvd_files.c.
 *
 * dvd_files.c keeps one game-handle table for both discs; it calls into
 * here for anything keyed by an MP4 path ("mp4:" prefix, already stripped)
 * or an MP4 entry number (>= MP4_DVD_ENTRY_BASE). The bytes returned are
 * raw big-endian disc bytes, exactly like the MP6 side. */
#ifndef MP4_DVD_H
#define MP4_DVD_H

#include <stdint.h>
#include "host.h" /* Mp6HostFile */
#include "mp4_data.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Resolves a disc path (without the "mp4:" prefix) against the MP4 FST.
 * Returns MP4_DVD_ENTRY_BASE + index, or -1 when the MP4 disc is absent or
 * the path is not on it. Directories resolve too (like the SDK call). */
int32_t mp4_dvd_path_to_entrynum(const char *path);

/* Mod folder ("mod:" paths, MOD_DVD_ENTRY_BASE entries; see mp4_data.h). The
 * other mp4_dvd_* calls accept these entry numbers too. */
int32_t mp7_dvd_path_to_entrynum(const char *path);
int32_t mp5_dvd_path_to_entrynum(const char *path);
int32_t mod_dvd_path_to_entrynum(const char *path);

/* Disc-relative path ("data/m412.bin") of an MP4 FILE entry, else NULL. */
const char *mp4_dvd_entry_relpath(int32_t entry);

/* Byte length of an MP4 file entry (from fst.bin); 0 when not a file. */
uint32_t mp4_dvd_entry_length(int32_t entry);

/* Opens (first use) and size-checks the host file behind an MP4 file
 * entry, counting one more user. NULL when missing or the wrong size. */
Mp6HostFile *mp4_dvd_acquire(int32_t entry);

/* The open host file of an acquired entry (NULL when not open). */
Mp6HostFile *mp4_dvd_entry_file(int32_t entry);

/* Drops one user of an acquired entry. */
void mp4_dvd_release(int32_t entry);

/* Reads all of an MP4 file entry into dst (decode-ahead's cooperative
 * path); -1 on failure. */
int64_t mp4_dvd_read_entry_now(int32_t entry, void *dst, uint32_t length);

#ifdef __cplusplus
}
#endif

#endif /* MP4_DVD_H */
