/* mods branch -- MP4 sound effects for MP4 boards rebuilt on MP6's board engine.
 *
 * MP4's board events played their sounds with HuAudFXPlay on the board's own sound group set
 * (MP4 game/audio.c sndGrpTable: w01 -> MSM_GRPSET_BD1 = 9, i.e. group 96 for the board's songs
 * and group 19 for its sound effects; the common ones -- coins, item get -- are in the base groups
 * that are always loaded). This helper plays those effects through MP4's sound manager
 * (src/audio/mp4msm.c, started by src/mp4/mp4_music.c), next to MP6's own sounds.
 *
 * Groups: Mp4BoardSfxBegin loads the board's groups one by one with mp4msm_load_group (song
 * groups first, as MP4's msmSysLoadGroupSet did). Unlike MP4's group-set load it never pops the
 * group stacks wholesale, so a board song that is already playing from one of these groups keeps
 * playing. A ported MP4 minigame swaps everything for its own set (mp4/src/mp4_audio.c
 * Mp4AudMinigameBegin always reloads), and MP6 reloads the board overlay after every minigame,
 * which calls Begin again. Every play also re-checks the groups (cheap when they are loaded), so
 * a savestate load or another group swap can't leave the board silent.
 * Mp4BoardSfxEnd (board teardown) stops the board's MP4 effects; the groups stay loaded, as in
 * MP4, until the next owner swaps them (the stack buffers are allocated once anyway).
 *
 * Volume: the MP4 bank's per-effect volume times MP4_BOARD_SFX_VOL (env, 0-127, default
 * MP4_BOARD_SFX_VOL_DEFAULT); MP6's sound-effect master volume applies on top (mp4_music.c).
 *
 * Every effect played is logged as "[MP4SFX] <board> <tag> se=0x... -> <seNo>".
 */
#ifndef MP4_BOARD_SFX_H
#define MP4_BOARD_SFX_H

#ifdef __cplusplus
extern "C" {
#endif

#define MP4_BOARD_SFX_VOL_DEFAULT 127

/* MP4 group set and its groups, songs first. */
#define MP4_GRPSET_BD1 9
#define MP4_GRP_BD1_MUS 96
#define MP4_GRP_BD1_SE 19

/* Loads grpNum groups (MP4 group numbers, song groups first) for board (a short name for the
 * log). Returns nonzero when MP4 sound is available. */
int Mp4BoardSfxBegin(const char *board, int grpSet, const int *grpTbl, int grpNum);
/* Stops the board's MP4 sound effects (fading over fadeMs). */
void Mp4BoardSfxEnd(int fadeMs);
/* Nonzero when MP4 sound is up and Begin has run. */
int Mp4BoardSfxReady(void);

/* Plays MP4 sound effect seId (non-positional, like MP4's HuAudFXPlay). tag names the event in
 * the log. Returns the playing effect's number (> 0), or <= 0 when it didn't play. */
int Mp4BoardSfxPlay(const char *tag, int seId);
/* Same, at vol 0-127 (scaled by MP4_BOARD_SFX_VOL too). */
int Mp4BoardSfxPlayVol(const char *tag, int seId, int vol);
/* Stops seNo (MP4's HuAudFXStop / HuAudFXFadeOut); 0 or a negative seNo is ignored. */
void Mp4BoardSfxStop(int seNo, int fadeMs);
/* MP4's status codes: 0 done, 1 stopping, 2 playing, 3 paused. */
int Mp4BoardSfxStatus(int seNo);

/* MP4's HuAudSStreamPlay: an MP4 jingle (mp4:/sound/mpgcstr.pdt). Handle >= 0 or negative. */
int Mp4BoardSfxJingle(const char *tag, int streamId);

#ifdef __cplusplus
}
#endif

#endif /* MP4_BOARD_SFX_H */
