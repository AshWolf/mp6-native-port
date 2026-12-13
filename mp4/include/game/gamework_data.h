/* Starlit MP4 layer: replacement for Mario Party 4's include/game/gamework_data.h.
 *
 * MP4 code reads two MP4-layout structures that the layer owns and fills from MP6's game work
 * when an MP4 minigame starts (Mp4MinigameBegin, mp4_runtime.c):
 *   GWPlayerCfg -> mp4_GWPlayerCfg  (PlayerConfig[8], 4 in use unless 8-player; character is an MP4 character number)
 *   GWSystem    -> mp4_GWSystem     (SystemState; mg_next is the MP4 minigame index)
 * GWPlayer maps straight onto MP6's GwPlayer (GW_PLAYER, MP4 field aliases in game/gamework.h).
 * Only the fields MP4 minigame code uses are meaningful in mp4_GWSystem. */
#ifndef _GAMEWORK_DATA_H
#define _GAMEWORK_DATA_H

#include "dolphin.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "version.h"

typedef struct player_config {
    /* second names are MP6's (GW_PLAYER_CONF); same layout */
    union { s16 character; s16 charNo; };
    union { s16 pad_idx; s16 padNo; };
    union { s16 diff; s16 comDif; };
    union { s16 group; s16 grpNo; };
    union { s16 iscom; s16 type; };
    /* STARLIT 8-player: 1 = the second player on a shared pad (MP7 style: C-stick instead of the
     * control stick). Always 0 in normal 4-player play. */
    s16 pad_half;
} PlayerConfig;

typedef struct system_state {
    /* 0x00 */ struct {
        u8 party : 1;
        u8 team : 1;
    };
    /* 0x01 */ u8 diff_story;
    /* 0x02 */ union {
        struct {
            u16 bonus_star : 1;
            u16 explain_mg : 1;
            u16 show_com_mg : 1;
            u16 mg_list : 2;
            u16 mess_speed : 2;
            u16 save_mode : 2;
        };
        u16 bitfield2;
    };
    /* 0x04 */ u8 turn;
    /* 0x05 */ u8 max_turn;
    /* 0x06 */ u8 star_flag;
    /* 0x07 */ u8 star_total;
    /* 0x08 */ struct {
        u8 star_pos : 3;
        u8 board : 5;
    };
    /* 0x09 */ s8 last5_effect;
    /* 0x0A */ s8 player_curr;
    /* 0x0B */ u8 storyCharBit;
    /* 0x0C */ s8 storyChar;
    /* 0x0E */ s16 block_pos;
    /* 0x10 */ u8 board_data[32];
    /* 0x30 */ u8 mess_delay;
    /* 0x31 */ struct {
        u8 bowser_loss : 4;
        u8 bowser_event : 4;
    };
    /* 0x32 */ s8 lucky_value;
    /* 0x34 */ u16 mg_next;
    /* 0x36 */ s16 mg_type;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 flag[3][16];
    /* 0x6A */ u8 unk_6A[0x72];
} SystemState;

/* MP4's GameStat (save-file settings and unlocks), reduced to the fields minigames touch. The
 * layer owns it: language is English, rumble follows MP6's vibration setting at each minigame
 * start, present[] (gallery unlocks) is written but not saved. */
typedef struct game_stat {
    u8 language;     /* MP4: 0 Japanese, 1 English */
    s8 rumble;
    u8 present[60];
} GameStat;

#define MP4_PLAYER_MAX 8
extern PlayerConfig mp4_GWPlayerCfg[MP4_PLAYER_MAX];
/* STARLIT 8-player: players in the running minigame (4, or 8 for games that support it when
 * MP4_8P=1; see Mp4PlayerConfSync). Players 4-7 are the teammates of players 0-3 on the same pads. */
extern s16 mp4_GWPlayerNum;
extern SystemState mp4_GWSystem;
extern GameStat mp4_GWGameStat;

/* MP4 gamework_data.h helpers minigames call (GWPlayerCfg/GWSystem/GWPlayer are the
 * mp4compat.h names; GWPlayerCoinWinSet/GWPlayerCoinCollectSet map to MP6 in mp4compat_map.h). */
static inline s32 GWPlayerCfgGroupGet(s32 player)
{
    return GWPlayerCfg[player].group;
}

static inline s32 GWMGTypeGet(void)
{
    return GWSystem.mg_type;
}

static inline void GWMGTypeSet(s32 type)
{
    GWSystem.mg_type = type;
}

static inline s32 GWPlayerCurrGet(void)
{
    return GWSystem.player_curr;
}

static inline s16 GWPlayerCoinWinGet(s32 player)
{
    return GWPlayer[player].coin_win;
}

static inline s16 GWPlayerCoinCollectGet(s32 player)
{
    return GWPlayer[player].coin_collect;
}

#define GWPlayerCoinWinAdd(player, value) GWPlayerCoinWinSet((player), GWPlayerCoinWinGet((player)) + (value))
#define GWPlayerCoinCollectAdd(player, value) \
    GWPlayerCoinCollectSet((player), (s32)GWPlayerCoinCollectGet((player)) + (value))

#endif
