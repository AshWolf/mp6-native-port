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
/* MP7's sound effects and streams, loaded beside MP6's (src/audio/msm_bank.c, msm_bridge.c).
 * MP7 code adds these to its ids; the engine's own sounds stay MP6's. */
#define MP7_SE_BASE 0x4000
#define MP7_STREAM_BASE 0x800
#define MP7_GID_BASE 0x4000

/* MP5: only its music, for custom boards (`night_music = mp5:9`), from the extracted disc (MP5_DISC_ROOT, else
 * <parent of starlit-src>/mp5-disc/GP5E01). Streams 5..11 are its seven boards', Toy Dream first. */
#define MP5_DVD_PATH_PREFIX "mp5:"
#define MP5_DVD_PATH_PREFIX_LEN 4
#define MP5_STREAM_BASE 0x1000
#define MP5_STREAM_MAX 0x200

/* Starlit data number for an MP7-native data number (dir index in the upper half). */
#define MP7_DATANUM(num) ((int)((unsigned int)(num) + ((unsigned int)MP7_DIR_BASE << 16)))

#endif
