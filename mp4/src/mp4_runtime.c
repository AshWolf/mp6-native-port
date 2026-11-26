/* Starlit MP4 layer runtime (see mp4_runtime.h). Compiled as an MP4 translation unit
 * (-include mp4compat.h), so MP4 subsystem names below resolve to their mp4_* definitions. */
#include "game/chrman.h"
#include "game/gamework_data.h"
#include "game/minigame_seq.h"
#include "game/objsub.h"
#include "game/process.h"

#include <string.h>

#undef omOvlReturnEx
#undef omOvlGotoEx
#undef omOvlCallEx

s32 mp4_omcurovl = DLL_NONE;
PlayerConfig mp4_GWPlayerCfg[4];
SystemState mp4_GWSystem;

static HUPROCESS *mp4SeqMainProc;
static BOOL mp4MinigameActive;
static u32 mp4MgRecord[64];

s16 Mp4CharFromMp6(s16 mp6CharNo)
{
    static const s16 table[11] = {
        0, /* 0 Mario    -> Mario */
        1, /* 1 Luigi    -> Luigi */
        2, /* 2 Peach    -> Peach */
        3, /* 3 Yoshi    -> Yoshi */
        4, /* 4 Wario    -> Wario */
        6, /* 5 Daisy    -> Daisy */
        7, /* 6 Waluigi  -> Waluigi */
        5, /* 7 Toad     -> Donkey Kong (the MP4 character MP6 does not have) */
        7, /* 8 Boo      -> Waluigi */
        3, /* 9 KoopaKid -> Yoshi */
        2, /* 10 Toadette -> Peach */
    };
    if (mp6CharNo < 0 || mp6CharNo >= 11) {
        return 0;
    }
    return table[mp6CharNo];
}

static BOOL Mp4CharIsNative(s16 mp6CharNo)
{
    return mp6CharNo >= 0 && mp6CharNo <= 6;
}

void Mp4PlayerConfSync(void)
{
    u8 used[CHARNO_MAX];
    s16 i, j, pass;

    for (i = 0; i < CHARNO_MAX; i++) {
        used[i] = FALSE;
    }
    for (i = 0; i < 4; i++) {
        mp4_GWPlayerCfg[i].pad_idx = GwPlayerConf[i].padNo;
        mp4_GWPlayerCfg[i].diff = GwPlayerConf[i].comDif;
        mp4_GWPlayerCfg[i].group = GwPlayerConf[i].grpNo;
        mp4_GWPlayerCfg[i].iscom = GwPlayerConf[i].type;
        mp4_GWPlayerCfg[i].character = CHARNO_NONE;
    }
    /* pass 0: characters both games have; pass 1: MP6-only characters (substitutes) */
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 4; i++) {
            s16 mp6 = GwPlayerConf[i].charNo;
            s16 want;
            if (Mp4CharIsNative(mp6) != (pass == 0)) {
                continue;
            }
            want = Mp4CharFromMp6(mp6);
            if (used[want]) {
                want = used[5] ? CHARNO_NONE : 5;
                for (j = 0; want == CHARNO_NONE && j < CHARNO_MAX; j++) {
                    if (!used[j]) {
                        want = j;
                    }
                }
            }
            used[want] = TRUE;
            mp4_GWPlayerCfg[i].character = want;
        }
    }
}

static void Mp4SystemSync(s32 mp4Ovl)
{
    s32 mg = omMgIndexGet(mp4Ovl);

    memset(&mp4_GWSystem, 0, sizeof(mp4_GWSystem));
    mp4_GWSystem.party = GwSystem.partyF;
    mp4_GWSystem.team = GwSystem.tagF;
    mp4_GWSystem.diff_story = GwSystem.storyComDif;
    mp4_GWSystem.turn = GwSystem.turnNo;
    mp4_GWSystem.max_turn = GwSystem.turnMax;
    mp4_GWSystem.mess_delay = GwSystem.comKeyDelay;
    mp4_GWSystem.mess_speed = GwSystem.messSpeed;
    mp4_GWSystem.mg_next = (mg < 0) ? 0xFFFF : (u16)mg;
    mp4_GWSystem.mg_type = (mg < 0) ? -1 : mgInfoTbl[mg].type;
    mgTypeCurr = mp4_GWSystem.mg_type;
}

static void Mp4SeqMainProcFunc(void)
{
    while (TRUE) {
        MGSeqMain(); /* MP4's main loop ran this every frame after HuPrcCall */
        HuPrcVSleep();
    }
}

void Mp4MinigameBegin(s32 mp4Ovl)
{
    if (mp4MinigameActive) {
        Mp4MinigameEnd();
    }
    mp4_omcurovl = mp4Ovl;
    Mp4PlayerConfSync();
    Mp4SystemSync(mp4Ovl);
    CharInit();
    {
        /* MP4 staged each player's motion directory in ARAM before a minigame (CharMotionInit);
         * without it chrman's ARAM reads miss and fall back to disc reads. */
        s32 i;
        for (i = 0; i < 4; i++) {
            CharMotionInit(mp4_GWPlayerCfg[i].character);
        }
    }
    MGSeqInit();
    mp4SeqMainProc = HuPrcCreate(Mp4SeqMainProcFunc, 1, 0x2000, 0);
    mp4MinigameActive = TRUE;
}

void Mp4MinigameEnd(void)
{
    if (!mp4MinigameActive) {
        return;
    }
    mp4MinigameActive = FALSE;
    /* What MP4's omOvlKill did for its own subsystems (MP6's omOvlKill kills only MP6's). */
    CharModelKill(CHARNO_NONE);
    CharDataClose(CHARNO_NONE); /* closes the character dirs and frees the ARAM motion sets */
    MGSeqKillAll();
    if (mp4SeqMainProc) {
        HuPrcKill(mp4SeqMainProc);
        mp4SeqMainProc = NULL;
    }
    mp4_omcurovl = DLL_NONE;
}

void Mp4HuSetVecF(Vec *dest, f32 x, f32 y, f32 z)
{
    dest->x = x;
    dest->y = y;
    dest->z = z;
}

void Mp4HuSubVecF(Vec *dest, Vec *a, Vec *b)
{
    VECSubtract(a, b, dest);
}

u8 Mp4WipeStatGet(void)
{
    return wipeData.stat; /* MP4 WipeStatGet; MP6's WIPEWORK has the same stat field */
}

void Mp4GWMGRecordSet(s32 index, u32 value)
{
    if (index >= 0 && index < (s32)(sizeof(mp4MgRecord) / sizeof(mp4MgRecord[0]))) {
        mp4MgRecord[index] = value;
    }
}

u32 Mp4GWMGRecordGet(s32 index)
{
    if (index >= 0 && index < (s32)(sizeof(mp4MgRecord) / sizeof(mp4MgRecord[0]))) {
        return mp4MgRecord[index];
    }
    return 0;
}

void Mp4OvlReturnEx(s16 level, s16 unlinkF)
{
    Mp4MinigameEnd();
    omOvlReturnEx(level, unlinkF);
}

void Mp4OvlGotoEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat)
{
    Mp4MinigameEnd();
    omOvlGotoEx(ovl, unlinkF, evtno, stat);
}

void Mp4OvlCallEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat)
{
    Mp4MinigameEnd();
    omOvlCallEx(ovl, unlinkF, evtno, stat);
}
