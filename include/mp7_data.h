/* MP7: Mario Party 7 (GP7E01) data inside Starlit. Files are read loose from the extracted disc
 * (MP7_DISC_ROOT, else <parent of starlit-src>/mp7-disc/GP7E01) through "mp7:" paths, sharing the
 * mod folder's slot table (src/mp4/mp4_dvd.c). Directory IDs sit at MP7_DIR_BASE + MP7 index. */
#ifndef MP7_DATA_H
#define MP7_DATA_H

#define MP7_DIR_BASE 0x600
#define MP7_DIR_COUNT 270
#define MP7_DVD_PATH_PREFIX "mp7:"
#define MP7_DVD_PATH_PREFIX_LEN 4
#define MP7_DIRID_IS_MP7(dirId) ((dirId) >= MP7_DIR_BASE && (dirId) < MP7_DIR_BASE + MP7_DIR_COUNT)
/* Starlit data number for an MP7-native data number (dir index in the upper half). */
#define MP7_DATANUM(num) ((int)((unsigned int)(num) + ((unsigned int)MP7_DIR_BASE << 16)))

#endif
