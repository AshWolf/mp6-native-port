/* MP6 native port -- loose-file mod overlay over the MP6 disc.
 *
 * A mod list names folders laid out like the disc's files/ partition. Any
 * disc file one of them carries is served from that folder instead of the
 * disc; the first folder in the list wins. See dvd_overlay.c. */
#ifndef MP6_DVD_OVERLAY_H
#define MP6_DVD_OVERLAY_H

#include <stddef.h>
#include <stdint.h>

/* Builds the overlay for a freshly loaded FST. entryPaths[i] is the
 * disc-relative path of file entry i (NULL for directories). Called once by
 * dvd_files.c's fst_load_once. */
void mp6_dvd_overlay_init(char *const *entryPaths, uint32_t entryCount);

/* The host path serving file entry `entry` when a mod replaces it, with its
 * size in *length; NULL when the disc's own file serves it. */
const char *mp6_dvd_overlay_get(uint32_t entry, uint32_t *length);

/* How many mod folders the active list named (0 = untouched disc). */
int mp6_dvd_overlay_root_count(void);

/* The i-th mod folder (0 = highest priority), or NULL. Valid for the process. */
const char *mp6_dvd_overlay_root_path(int i);

/* The live skin list (see dvd_overlay.c): folders re-read while the game runs, above the mod list.
 * generation() changes whenever the list does; handles opened under an older one are stale. */
uint32_t mp6_dvd_overlay_generation(void);

/* Every folder to search for replacement files, highest priority first: the live skin folders,
 * then the mod list's. Used by the MP4 disc overlay (its files live under <folder>/mp4/). */
int mp6_dvd_overlay_search_count(void);
const char *mp6_dvd_overlay_search_path(int i);

/* Guests: someone else plays as a character for a while (a custom board's event, costume_voice.c's
 * mp6_costume_guest_set). `folder` is laid out like a skin folder but may hold every character's files;
 * only charNo's are taken from it, over everything else. NULL: gone again.
 * guest_get: the folder set for charNo, or NULL. */
#define MP6_OVERLAY_GUESTS 11
void mp6_dvd_overlay_guest_set(int charNo, const char *folder);
const char *mp6_dvd_overlay_guest_get(int charNo);

/* Boo, Koopa Kid and Toadette have no body in MP4 and borrow a free one, so a skin folder over one of
 * them carries every MP4 body in standin/<character>/mp4/. Puts that standin folder of the first live
 * skin that has one for charNo in out; 0 when there is none. */
int mp6_dvd_overlay_standin(int charNo, char *out, size_t cap);

#endif /* MP6_DVD_OVERLAY_H */
