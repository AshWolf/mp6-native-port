/* MP6 native port -- loose-file mod overlay over the MP6 disc.
 *
 * A mod list names folders laid out like the disc's files/ partition. Any
 * disc file one of them carries is served from that folder instead of the
 * disc; the first folder in the list wins. See dvd_overlay.c. */
#ifndef MP6_DVD_OVERLAY_H
#define MP6_DVD_OVERLAY_H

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

#endif /* MP6_DVD_OVERLAY_H */
