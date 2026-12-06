/* mods branch -- MP4 sound in Starlit: the MP6-side glue.
 *
 * MP4's sound bank (mp4:/sound/mpgcsnd.msm: MusyX songs and sound effects)
 * runs on MP4's own sound manager, ported in src/audio/mp4msm.c. This file
 * starts it, paces its periodic work in game time, mixes its output (and
 * MP4's .pdt jingles) into Starlit's audio, and gives MP6 code a way in:
 *
 * Stream ids MP4_MUS_STREAM_BASE + n (n = MP4's music number, 0..77) passed
 * to msmStreamPlay play MP4 song n instead of an MP6_Str.pdt track, so any
 * code that takes an MP6 stream id can use MP4 music: mbMusPlay,
 * mbMusBoardOverrideSet, custom-board settings. MP4 song 0x0D, for example,
 * is Toad's Midway Madness's theme: stream id 0x40D.
 *
 * msm_bridge.c owns the routing: the MP6 stream channel a song starts on
 * belongs to MP4 music until the song ends or an MP6 stream replaces it, and
 * stop / pause / volume / status calls on that channel come here. The
 * "slot" below is that MP6 channel number; slot n uses MP4 music player
 * MP4MSM_MUS_CHAN_HOST + n, so it never meets MP4 code's own players.
 *
 * MP4 code (ported minigames) reaches the same sound manager through its own
 * HuAud* calls (mp4/src/mp4_audio.c), plus the jingle calls below.
 */
#ifndef MP4_MUSIC_H
#define MP4_MUSIC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MP4_MUS_STREAM_BASE 0x400
#define MP4_MUS_STREAM_MAX 0x100 /* ids BASE .. BASE+MAX-1 are reserved */
#define MP4_MUS_SLOTS 8

/* Starts MP4's sound manager (MusyX + base groups) if it isn't yet. Nonzero
 * when MP4 sound is available (the MP4 disc is there and its bank loaded). */
int mp4_sound_init(void);

/* Starts MP4 song musId on slot. vol 0-127 scales the song's own volume;
 * fadeInMs > 0 fades it in; paused starts it paused. 0 on success, else a
 * negative MSM_ERR_* value. */
int mp4_music_play(int slot, int musId, int vol, int fadeInMs, int paused);
void mp4_music_stop(int slot, int fadeMs);
void mp4_music_pause(int slot, int pause, int fadeMs);
void mp4_music_set_volume(int slot, int vol);
/* MSM_STREAM_DONE / PLAY / PAUSEIN, like msmStreamGetStatus. */
int mp4_music_status(int slot);
/* Nonzero while slot holds an MP4 song that hasn't finished. */
int mp4_music_slot_busy(int slot);

/* MP6's pause menu: pauses (or resumes) everything MP4 code is playing --
 * its songs, sound effects and jingles. music / se pick which. */
void mp4_sound_pause_all(int music, int se, int pause, int fadeMs);

/* ---- MP4 jingles: the short streamed tracks in mp4:/sound/mpgcstr.pdt
 * (MP4's msmStreamPlay; HuAudSStreamPlay in MP4 code). ---- */
#define MP4_JINGLE_SLOTS 4
/* Plays stream id. Returns a handle (>= 0) or a negative MSM_ERR_* value. */
int mp4_jingle_play(int streamId, int vol, int pan);
void mp4_jingle_stop(int handle, int fadeMs);
void mp4_jingle_stop_all(int fadeMs);
/* MSM_STREAM_DONE / PLAY / PAUSEIN. */
int mp4_jingle_status(int handle);

/* Game thread, once per tick (msmSysRegularProc): MP4's periodic sound work. */
void mp4_music_frame(void);
/* Audio thread (mp6_msm_render): adds MP4 sound into out (stereo S16 at
 * 32 kHz). masterVol 0-127 is MP6's stream master volume. */
void mp4_music_render_add(int16_t *out, uint32_t frames, int masterVol);

#ifdef __cplusplus
}
#endif

#endif /* MP4_MUSIC_H */
