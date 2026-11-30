/* mods branch -- MP4 music (MusyX sequences from mp4:/sound/mpgcsnd.msm)
 * played through MP6's stream API.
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
 * "slot" below is that MP6 channel number.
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

/* Starts MP4 song musId on slot. vol 0-127 scales the song's own volume;
 * fadeInMs > 0 fades it in; paused starts it paused. 0 on success, else a
 * negative MSM_ERR_* value. */
int mp4_music_play(int slot, int musId, int vol, int fadeInMs, int paused);
void mp4_music_stop(int slot, int fadeMs);
void mp4_music_pause(int slot, int pause, int fadeMs);
void mp4_music_set_volume(int slot, int vol);
/* MSM_STREAM_DONE / PLAY / PAUSEIN / PAUSEOUT, like msmStreamGetStatus. */
int mp4_music_status(int slot);
/* Nonzero while slot holds an MP4 song that hasn't finished. */
int mp4_music_slot_busy(int slot);

/* Game thread, once per tick (msmSysRegularProc): fade bookkeeping. */
void mp4_music_frame(void);
/* Audio thread (mp6_msm_render): adds MP4 music into out. masterVol 0-127. */
void mp4_music_render_add(int16_t *out, uint32_t frames, int masterVol);

#ifdef __cplusplus
}
#endif

#endif /* MP4_MUSIC_H */
