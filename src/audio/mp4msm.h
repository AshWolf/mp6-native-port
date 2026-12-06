/* mods branch -- MP4's sound manager ("msm": groups, music, sound effects) on
 * MusyX, for MP4 content running inside Starlit.
 *
 * A port of MP4's own msm library (MP4 decomp src/msm/msmsys.c, msmmus.c,
 * msmse.c) to the MusyX runtime vendored in extern/musyx: the same group
 * stacks, group sets, music players and sound-effect players, so MP4 code's
 * HuAud* calls (mp4/src/mp4_audio.c) behave as they did on the GameCube.
 * Differences from MP4:
 *   - the bank (mp4:/sound/mpgcsnd.msm) is big-endian on disc and parsed into
 *     host structs; group data buffers are malloc'd per stack slot;
 *   - the periodic work MP4 ran from the audio interrupt every 15 ms runs on
 *     the game thread (mp4msm_periodic, paced by the caller in game time);
 *   - the waits MP4 did before swapping groups ("let the voices die") are
 *     replaced by stopping everything outright (mp4msm_silence);
 *   - aux effects run as MP4's did (bank presets: reverb on A, a delay on
 *     B); the PC mixer returns the aux buses as the DSP did (hw_mixer_pc.c);
 *   - extra music players (MP4MSM_MUS_CHAN_HOST.., MP4MSM_MUS_HOST_CHANS of
 *     them) carry MP4 songs that
 *     MP6 code starts through its stream API (src/mp4/mp4_music.c), so they
 *     never collide with MP4 code's own players 0 and 1.
 *
 * Compiled in the "musyx" flavor (MusyX headers, no decomp headers), so this
 * header uses stdint types only. Game thread only; MusyX's own lock covers
 * the audio thread. */
#ifndef MP4MSM_H
#define MP4MSM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Values are MP4's (game/msm.h). */
#define MP4MSM_SEPARAM_VOL (1 << 0)
#define MP4MSM_SEPARAM_PAN (1 << 1)
#define MP4MSM_SEPARAM_PITCH (1 << 2)
#define MP4MSM_SEPARAM_SPAN (1 << 3)
#define MP4MSM_SEPARAM_AUXVOLA (1 << 4)
#define MP4MSM_SEPARAM_AUXVOLB (1 << 5)
#define MP4MSM_SEPARAM_POS (1 << 6)
#define MP4MSM_SEPARAM_PAD (1 << 7)

#define MP4MSM_LISTENER_STARTDIS (1 << 0)
#define MP4MSM_LISTENER_FRONTSURDIS (1 << 1)
#define MP4MSM_LISTENER_BACKSURDIS (1 << 2)

#define MP4MSM_MUSPARAM_CHAN (1 << 0)
#define MP4MSM_MUSPARAM_VOL (1 << 1)
#define MP4MSM_MUSPARAM_PAUSE (1 << 2)
#define MP4MSM_MUSPARAM_FADESPEED (1 << 3)
#define MP4MSM_MUSPARAM_SPEED (1 << 4)

#define MP4MSM_MUS_DONE 0
#define MP4MSM_MUS_STOP 1
#define MP4MSM_MUS_PLAY 2
#define MP4MSM_MUS_PAUSE 3

#define MP4MSM_ERR_OPENFAIL -1
#define MP4MSM_ERR_READFAIL -2
#define MP4MSM_ERR_OUTOFMEM -10
#define MP4MSM_ERR_INITFAIL -30
#define MP4MSM_ERR_GRP_FAILPUSH -32
#define MP4MSM_ERR_PLAYFAIL -33
#define MP4MSM_ERR_STACK_OVERFLOW -101
#define MP4MSM_ERR_GRP_NOTLOADED -103
#define MP4MSM_ERR_CHANLIMIT -110
#define MP4MSM_ERR_INVALIDSE -111
#define MP4MSM_ERR_INVALIDID -120
#define MP4MSM_ERR_INVALIDFILE -121
#define MP4MSM_ERR_REMOVEDID -122
#define MP4MSM_ERR_MUSGRP_NOTLOADED -123
#define MP4MSM_ERR_OUTOFMUS -130
#define MP4MSM_ERR_NOTREADY -200

/* Music players: 0 and 1 are MP4's (its bank says musChanMax = 2); the
 * MP4MSM_MUS_HOST_CHANS after them belong to MP6 code (mp4_music.c). */
#define MP4MSM_MUS_CHAN_HOST 2
#define MP4MSM_MUS_HOST_CHANS 8

typedef struct {
    int32_t flag;
    int32_t vol, pan, pitch, span, auxAVol, auxBVol, pad;
    float pos[3];
} Mp4MsmSeParam;

typedef struct {
    int32_t flag;
    float startDis, frontSurDis, backSurDis;
} Mp4MsmListener;

typedef struct {
    int32_t flag;
    int32_t chan, vol, fadeSpeed, speed;
} Mp4MsmMusParam;

/* Reads len bytes at ofs of the .msm into dst; nonzero on success. */
typedef int (*Mp4MsmReadFn)(uint32_t ofs, uint32_t len, void *dst);

/* Starts MusyX (mp4mx_init) with the bank's voice counts and loads its base
 * groups. 0 on success; safe to call again. */
int mp4msm_init(Mp4MsmReadFn read);
int mp4msm_ready(void);
/* MP4's msmSysServer body: call every 15 ms of game time. */
void mp4msm_periodic(void);

/* ---- groups (msmSys*) ---- */
int mp4msm_load_group(int grpId);      /* msmSysLoadGroup; 0 = base groups */
int mp4msm_load_group_base(int grpId); /* msmSysLoadGroupBase */
int mp4msm_load_group_set(int grpSet); /* msmSysLoadGroupSet */
int mp4msm_del_group_all(void);
int mp4msm_del_group_base(int grpNum);
int mp4msm_set_aux(int auxA, int auxB);
/* Stops every MP4 song and sound effect at once (MusyX sndSilence) and marks
 * the players done. MP4 stopped the non-base ones and waited up to 500 ms for
 * their voices to die before swapping groups, which the game thread can't do
 * here; a voice left running would read a group buffer that is being
 * reloaded. */
void mp4msm_silence(void);
/* Song n's group (index into the group table), or -1. */
int mp4msm_song_group(int musId);
int mp4msm_song_count(void);

/* ---- music (msmMus*) ---- */
int mp4msm_mus_play(int musId, const Mp4MsmMusParam *param); /* channel or MP4MSM_ERR_* */
int mp4msm_mus_stop(int chan, int speedMs);
void mp4msm_mus_stop_all(int checkGrp, int speedMs);
int mp4msm_mus_pause(int chan, int pause, int speedMs);
void mp4msm_mus_pause_all(int pause, int speedMs);
int mp4msm_mus_status(int chan);
int mp4msm_mus_set_vol(int chan, int vol, int fadeMs);
int mp4msm_mus_midi_ctrl(int chan, int channel, int ctrl);
int mp4msm_mus_num_play(int baseGrp);
void mp4msm_mus_master_volume(int vol);

/* ---- sound effects (msmSe*) ---- */
int mp4msm_se_play(int seId, const Mp4MsmSeParam *param); /* seNo or MP4MSM_ERR_* */
int mp4msm_se_stop(int seNo, int speedMs);
void mp4msm_se_stop_all(int checkGrp, int speedMs);
void mp4msm_se_pause_all(int pause, int speedMs);
int mp4msm_se_status(int seNo);
int mp4msm_se_set_param(int seNo, const Mp4MsmSeParam *param);
int mp4msm_se_entry_ids(int seId, int *seNo, int max);
int mp4msm_se_num_play(int baseGrp);
int mp4msm_se_set_listener(const float pos[3], const float heading[3], float sndDist, float sndSpeed,
                           const Mp4MsmListener *listener);
int mp4msm_se_update_listener(const float pos[3], const float heading[3]);
void mp4msm_se_del_listener(void);
void mp4msm_se_master_volume(int vol);

#ifdef __cplusplus
}
#endif

#endif /* MP4MSM_H */
