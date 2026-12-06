/* mods branch -- MusyX for MP4 music: the thin C API between Starlit and the
 * MusyX runtime (ChanceTimeGame/musyx, MIT, vendored under extern/musyx).
 *
 * MusyX is compiled as its own "musyx" flavor (tools/build.py): no decomp
 * headers, MUSY_TARGET_PC, MusyX version 1.5.4 (what MP4 shipped with), and
 * its seven host hooks (AI* / AR*) renamed to mp4mx_* so they can't collide
 * with Starlit's own AI* functions in msm_bridge.c. This header uses plain
 * stdint types only, so Starlit code can include it next to the decomp
 * headers without pulling in <musyx/musyx.h>.
 *
 * Threading: the render call runs on the audio thread (msm_bridge.c's
 * mp6_msm_render); everything else runs on the game thread. MusyX's PC
 * backend guards both with one recursive lock (hw_pc.c globalMutex).
 *
 * Data handed to mp4mx_push_group must stay allocated until that group is
 * popped: MusyX keeps pointers into it, and converts project and pool data to
 * host byte order in place. Song data must go through mp4mx_swap_song exactly
 * once before its first mp4mx_seq_play.
 */
#ifndef MP4MX_H
#define MP4MX_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MP4MX_RATE 32000          /* MusyX's mix rate on PC (hw_pc.c salInitAi) */
#define MP4MX_BLOCK_FRAMES 160    /* one 5 ms DMA block, stereo S16 */
#define MP4MX_SEQ_ERROR 0xFFFFFFFFu

/* Starts MusyX. aramBytes is the ARAM budget from the .msm info block.
 * Returns 0 on success. Safe to call again (no-op once running). */
int mp4mx_init(int voices, int music, int sfx, uint32_t aramBytes);
int mp4mx_ready(void);

int mp4mx_push_group(void *proj, uint16_t gid, void *samples, void *sdir, void *pool);
int mp4mx_pop_group(void);

/* In-place big-endian -> host conversion of one song arrangement. */
int mp4mx_swap_song(void *arr, uint32_t size);

/* Starts a song. volume 0-127; speed is 0x100 for normal speed (0 = default);
 * paused starts it paused. Returns MP4MX_SEQ_ERROR on failure. */
uint32_t mp4mx_seq_play(uint16_t sgid, uint16_t sid, void *arr, int volume, int speed, int paused);
void mp4mx_seq_stop(uint32_t seq);
void mp4mx_seq_pause(uint32_t seq);
void mp4mx_seq_continue(uint32_t seq);
/* Ramps a song's volume over timeMs; mode says what happens at the end. */
#define MP4MX_VOL_CONTINUE 0
#define MP4MX_VOL_STOP 1
#define MP4MX_VOL_PAUSE 2
void mp4mx_seq_volume(uint32_t seq, int volume, int timeMs, int mode);
void mp4mx_seq_speed(uint32_t seq, int speed);
int mp4mx_seq_valid(uint32_t seq);
void mp4mx_master_volume(int volume);

/* MusyX's own (recursive) lock, shared with the audio thread's render call;
 * src/mp4/mp4_music.c guards its jingle mixer with it too. */
void mp4mx_lock(void);
void mp4mx_unlock(void);

/* Audio thread. Adds (mix=1) or writes (mix=0) `frames` interleaved stereo
 * S16 frames at MP4MX_RATE into out, scaled by gain (0..256 = 0..1.0). */
void mp4mx_render(int16_t *out, uint32_t frames, int mix, int gain);

#ifdef __cplusplus
}
#endif

#endif /* MP4MX_H */
