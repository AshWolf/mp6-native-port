/* MP4: shared definitions for Mario Party 4 boards rebuilt on MP6's board engine. */
#ifndef MP4_BOARD_H
#define MP4_BOARD_H

/* MP4 space flag: the start space. */
#define MP4_MASU_FLAG_START 0x80000000u

/* Tags the space converter puts in mAttr. These are the only flag bits no MP4 board uses
 * (union over w01-w06 is 0xBE7FFFFF). */
#define MP4_MASU_TAG_STAR 0x40000000u     /* star candidate (stored as a blue space) */
#define MP4_MASU_TAG_MUSHROOM 0x01000000u /* mushroom space (stored blue; board sets custom type) */
#define MP4_MASU_TAG_WARP 0x00800000u     /* warp space (stored as a happening space) */

/* MP4 spaces that normal walking never enters (MP4 board/player.c, com_path.c): standing spots
 * for players and hosts during events (0x02000000, 0x04000000) and Mini Mushroom pipes
 * (0x20000000; MP6 has no Mini Mushroom). Use as the board's mbBranchMAttrSet mask. */
#define MP4_MASU_NOWALK_MASK 0x26000000u

/* MP4 star slot number (0-7) of a star candidate: MP4 flag bits 16-18, kept in mAttr. */
#define MP4_MASU_STAR_SLOT(mAttr) (((mAttr) >> 16) & 7)

/* board/masu.c (MP4 patch): the custom space type and its land hook. */
#define MASU_TYPE_MP4_CUSTOM 11

/* MP4 space file -> MP6 layout; frees mp4Data and returns a new HEAP_MODEL buffer. */
void *Mp4MasuDataConvert(void *mp4Data);

/* ASCII -> MP6 message bytes: ' ' word space, '_' fixed space, '{' default choice, '|' choice,
 * '#' wait for a button, newline for a new line. Pass the buffer's address as a window message
 * number. */
void Mp4TextEncode(char *out, const char *s);

/* Landing hook for MASU_TYPE_MP4_CUSTOM spaces that give an orb (MP4 Mushroom space, custom
 * boards' Orb Gift space). Set with mbev_MasuMp4CustomSet. Returns TRUE. */
int Mp4OrbGiftMasuExec(int playerNo, s16 masuId);

/* Gives playerNo the orb capsuleNo with MP6's "orb received" animation and messages, including
 * the full-hand discard menu. Runs in the board's process (sleeps). */
void Mp4OrbGive(int playerNo, int capsuleNo);

/* MP4's own board text: message index of group in the MP4 disc's mess/board_e.dat, as a window
 * message number (a pointer to a converted copy; MP4_MESSID(dir, n) in MP4 code = group dir+1).
 * Shows "..." when the file or message is missing. */
u32 Mp4MessGet(int group, int index);

/* The raw MP4 string (MP6 character set, MP4 control codes, zero-terminated) of group/index in
 * mess/board_e.dat, or NULL. Used by the MP4 minigame layer (mp4_runtime.c Mp4MessNum). */
const u8 *Mp4MessRawGet(int group, int index);

#endif
