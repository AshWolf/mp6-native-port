/* Starlit MP4 layer runtime (see mp4_runtime.h). Compiled as an MP4 translation unit
 * (-include mp4compat.h), so MP4 subsystem names below resolve to their mp4_* definitions. */
#include "game/chrman.h"
#include "game/gamework_data.h"
#include "game/mgdata.h"
#include "mp4_mglist.h"
#include "mp4_ovl.h"
#include "game/minigame_seq.h"
#include "game/objsub.h"
#include "game/process.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#undef omOvlReturnEx
#undef omOvlGotoEx
#undef omOvlCallEx

s32 mp4_omcurovl = DLL_NONE;
PlayerConfig mp4_GWPlayerCfg[MP4_PLAYER_MAX];
s16 mp4_GWPlayerNum = 4;
SystemState mp4_GWSystem;
GameStat mp4_GWGameStat = { 1 /* English */ };
#undef Hu3DLocalLight
HU3D_LIGHT (*mp4_Hu3DLocalLightP)[32] = (HU3D_LIGHT (*)[32])lbl_80261674 /* Hu3DLocalLight */; /* see mp4compat.h */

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

/* STARLIT 8-player: which minigames can run with eight players (two per pad, MP7 style). */
static BOOL Mp4Game8PSupported(s32 mp4Ovl)
{
    return mp4Ovl == MP4_OVL_m412dll;
}

/* src/mp4/mg_faces.c: the players' own faces and names in MP4's pictures. */
void mp6_mg_faces_load(void);
void mp6_mg_body_set(int bodyNo, int charNo);

void Mp4PlayerConfSync(void)
{
    u8 used[CHARNO_MAX];
    s16 i, j, pass;

    /* Opt-in while this is a spike: MP4_8P=1 in the environment. Players 4-7 are the second
     * player on pads 0-3 (they read the C-stick), same CPU/human type as their teammate. */
    mp4_GWPlayerNum = 4;
    if (Mp4Game8PSupported(mp4_omcurovl)) {
        const char *env = getenv("MP4_8P");
        if (env != NULL && env[0] == '1') {
            mp4_GWPlayerNum = 8;
        }
    }

    for (i = 0; i < CHARNO_MAX; i++) {
        used[i] = FALSE;
    }
    for (i = 0; i < 4; i++) {
        mp4_GWPlayerCfg[i].pad_idx = GwPlayerConf[i].padNo;
        mp4_GWPlayerCfg[i].diff = GwPlayerConf[i].comDif;
        mp4_GWPlayerCfg[i].group = GwPlayerConf[i].grpNo;
        mp4_GWPlayerCfg[i].iscom = GwPlayerConf[i].type;
        mp4_GWPlayerCfg[i].character = CHARNO_NONE;
        mp4_GWPlayerCfg[i].pad_half = 0;
    }
    /* pass 0: characters both games have; pass 1: Toad, whose costumes are made for Donkey Kong's
     * body; pass 2: the other MP6-only characters (substitutes) */
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < 4; i++) {
            s16 mp6 = GwPlayerConf[i].charNo;
            s16 want;
            if (pass != (Mp4CharIsNative(mp6) ? 0 : mp6 == 7 ? 1 : 2)) {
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
    /* Teammates: the next free MP4 characters (CHARNO_MAX is 8, so eight players use them all). */
    for (i = 4; i < mp4_GWPlayerNum; i++) {
        s16 want = CHARNO_NONE;
        for (j = 0; want == CHARNO_NONE && j < CHARNO_MAX; j++) {
            if (!used[j]) {
                want = j;
            }
        }
        used[want] = TRUE;
        mp4_GWPlayerCfg[i] = mp4_GWPlayerCfg[i - 4];
        mp4_GWPlayerCfg[i].character = want;
        mp4_GWPlayerCfg[i].pad_half = 1;
    }
    /* A guest (mp6_costume_guest_set) or a costume follows its player into whatever body they got. */
    for (j = 0; j < CHARNO_MAX; j++) {
        s16 mp6 = -1;
        for (i = 0; i < 4; i++) {
            if (mp4_GWPlayerCfg[i].character == j) {
                mp6 = GwPlayerConf[i].charNo;
            }
        }
        mp4_dvd_body_set(j, mp6);
        mp6_mg_body_set(j, mp6);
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
    /* GWSystem.mg_type is not the category: MP4's board (mg_setup.c) and Mini-Game mode set it
     * to -1 before a minigame, and games read it as a variant number where -1 means random (m411,
     * m451 Jigsaw Jitters' puzzle, m433, m450's stage progress). The category is mgTypeCurr. */
    mp4_GWSystem.mg_type = -1;
    mgTypeCurr = (mg < 0) ? -1 : mgInfoTbl[mg].type;
    mp4_GWGameStat.language = 1; /* English */
    mp4_GWGameStat.rumble = GWRumbleGet() ? 1 : 0; /* GWRumbleGet -> MP6 GWVibrateGet */
}

static void Mp4SeqMainProcFunc(void)
{
    while (TRUE) {
        MGSeqMain(); /* MP4's main loop ran this every frame after HuPrcCall */
        HuPrcVSleep();
    }
}

/* src/os/dll_bridge.c (MP6's charman): set MP6's character motion sets aside while an MP4 game runs. */
void mp6_char_motions_release(void);
void mp6_char_motions_restore(void);

void Mp4MinigameBegin(s32 mp4Ovl)
{
    if (mp4MinigameActive) {
        Mp4MinigameEnd();
    }
    mp4_omcurovl = mp4Ovl;
    Mp4PlayerConfSync();
    mp6_mg_faces_load();
    Mp4SystemSync(mp4Ovl);
    Mp4AudMinigameBegin(mp4Ovl);
    mp6_char_motions_release(); /* MP6's sets from the board's mgcall: no room for both */
    CharInit();
    {
        /* MP4 staged each player's motion directory in ARAM before a minigame (CharMotionInit);
         * without it chrman's ARAM reads miss and fall back to disc reads. */
        s32 i;
        for (i = 0; i < mp4_GWPlayerNum; i++) {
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
    Mp4AudMinigameEnd();
    /* What MP4's omOvlKill did for its own subsystems (MP6's omOvlKill kills only MP6's). */
    CharModelKill(CHARNO_NONE);
    CharDataClose(CHARNO_NONE); /* closes the character dirs and frees the ARAM motion sets */
    mp6_char_motions_restore();
    MGSeqKillAll();
    if (mp4SeqMainProc) {
        HuPrcKill(mp4SeqMainProc);
        mp4SeqMainProc = NULL;
    }
    mp4_omcurovl = DLL_NONE;
}

/* Dolphin SDK functions MP4 minigames call (MTXTranspose: m408 m409 m417 ...; QUATInverse: m438 ...)
 * that MP6 never used, so Starlit doesn't provide them. Weak, so a later Starlit implementation wins.
 * Same results as the SDK's C versions. */
__attribute__((weak)) void PSMTXTranspose(const Mtx src, Mtx xPose)
{
    Mtx tmp;
    tmp[0][0] = src[0][0];
    tmp[0][1] = src[1][0];
    tmp[0][2] = src[2][0];
    tmp[0][3] = 0.0f;
    tmp[1][0] = src[0][1];
    tmp[1][1] = src[1][1];
    tmp[1][2] = src[2][1];
    tmp[1][3] = 0.0f;
    tmp[2][0] = src[0][2];
    tmp[2][1] = src[1][2];
    tmp[2][2] = src[2][2];
    tmp[2][3] = 0.0f;
    memcpy(xPose, tmp, sizeof(Mtx));
}

__attribute__((weak)) void PSQUATInverse(const Quaternion *src, Quaternion *inv)
{
    f32 mag = src->x * src->x + src->y * src->y + src->z * src->z + src->w * src->w;
    f32 norminv = (mag != 0.0f) ? 1.0f / mag : 0.0f;
    inv->x = -src->x * norminv;
    inv->y = -src->y * norminv;
    inv->z = -src->z * norminv;
    inv->w = src->w * norminv;
}

/* MP4's HuSprAnimRead leaves useNum at 0: the reader's reference isn't counted. Particles and
 * sprites add theirs and free the graph when the last one goes. Some minigames (m401) still call
 * HuSprAnimKill on graphs their particles use, or after the particles already freed them; on the
 * GameCube that freed memory twice without complaint, while Starlit's ANM ownership table aborts.
 * So for MP4 code a kill is a no-op on a graph that is gone or still in use. */
int mp6_anim_is_registered(const ANIMDATA *anim);
#undef HuSprAnimKill
void Mp4HuSprAnimKill(ANIMDATA *anim)
{
    if (!anim || !mp6_anim_is_registered(anim)) {
        return; /* already freed by its last user */
    }
    if (anim->useNum > 0) {
        return; /* still drawn by a particle or sprite, which frees it */
    }
    HuSprAnimKill(anim);
}

/* ---- MP4 text. MP4 code passes MAKE_MESSID(bank, n) message numbers to the window functions;
 * MP6 would look those up in its own message table (wrong text, or a crash past its end: m435
 * m436 m437 m457). mp4compat.h routes every window entry point through Mp4MessNum, which turns an
 * MP4 number into a pointer to MP4's own English string (mess/board_e.dat, group = bank + 1), the
 * form MP6 windows already accept. Strings are copied once into a pool and never moved, because a
 * window keeps the pointer while it shows the text. */
const u8 *Mp4MessRawGet(int group, int index);

#define MP4_MESS_POOL_SIZE 0x40000
#define MP4_MESS_ENTRY_MAX 4096 /* the instruction pages of every ported game are added at boot */
static char mp4MessPool[MP4_MESS_POOL_SIZE];
static u32 mp4MessPoolUsed;
static struct {
    u32 messId;
    char *text;
} mp4MessEntry[MP4_MESS_ENTRY_MAX];
static s32 mp4MessEntryNum;

u32 Mp4MessNum(u32 mess)
{
    const u8 *src;
    char *dst;
    u32 len;
    s32 i;

    /* Pointers (Starlit keeps them at 0x10000000 and up) and 0 pass through. */
    if (mess == 0 || mess >= 0x01000000) {
        return mess;
    }
    for (i = 0; i < mp4MessEntryNum; i++) {
        if (mp4MessEntry[i].messId == mess) {
            return (u32)(uintptr_t)mp4MessEntry[i].text;
        }
    }
    src = Mp4MessRawGet((s32)(mess >> 16) + 1, (s32)(mess & 0xFFFF));
    if (src == NULL) {
        OSReport("mp4mess: no MP4 message %d/%d\n", (int)(mess >> 16), (int)(mess & 0xFFFF));
        return mess;
    }
    for (len = 0; src[len] != 0; len++) {
    }
    if (mp4MessEntryNum >= MP4_MESS_ENTRY_MAX || mp4MessPoolUsed + len + 1 > MP4_MESS_POOL_SIZE) {
        OSReport("mp4mess: text pool full\n");
        return mess;
    }
    dst = &mp4MessPool[mp4MessPoolUsed];
    i = 0;
    if (*src == 0x0B) { /* MP4's start-of-message marker */
        src++;
    }
    while (*src != 0) {
        if (*src == 0x1C) { /* MP4 speaker code + number: MP6's speaker table has one entry */
            src += (src[1] != 0) ? 2 : 1;
            continue;
        }
        dst[i++] = (char)*src++;
    }
    dst[i] = 0;
    mp4MessPoolUsed += (u32)i + 1;
    mp4MessEntry[mp4MessEntryNum].messId = mess;
    mp4MessEntry[mp4MessEntryNum].text = dst;
    mp4MessEntryNum++;
    return (u32)(uintptr_t)dst;
}


/* ---- Ported minigames in MP6's minigame table.
 * MP6's board rotation, Mini-Game mode and instruction overlay read MgDataTbl. At boot
 * (HuDataInit, via a decomp patch) every minigame listed in mp4_mglist.h (kept current by
 * porting/mgport.py add) is appended as an MG_FLAG_PORTED row, built from MP4's own table
 * (mgInfoTbl) so type and name come from the game. Without the MP4 disc nothing is added.
 * MP4 type -> MP6 type: 4P, 1v3, 2v2 and Battle map across and join the board rotation; Story-mode
 * "...of Doom" games, item, Bowser and Extra Room games have no MP6 slot and get MG_TYPE_NONE
 * (reachable from lists that show every type, not drawn by the board). */
static u8 Mp4MgTypeMap(s32 mp4Type)
{
    switch (mp4Type) {
    case 0: return MG_TYPE_4P;
    case 1: return MG_TYPE_1VS3;
    case 2: return MG_TYPE_2VS2;
    case 4: return MG_TYPE_BATTLE; /* MP4 Battle: four players, coin pot (not a duel) */
    default: return MG_TYPE_NONE;
    }
}

void Mp4MgTableExtend(void)
{
    static BOOL done;
    static const struct {
        s16 mp4Ovl;
        s16 ovl;
    } ported[] = {
#define MP4_MG_ROW(n) { DLL_m##n##dll, DLL_mp4m##n##dll },
        MP4_PORTED_MINIGAMES(MP4_MG_ROW)
#undef MP4_MG_ROW
    };
    static const char *noMovie = "";
    s32 count, base, i, j;

    if (done) {
        return;
    }
    done = TRUE;
    if (getenv("MP4_NO_MGTABLE") != NULL) { /* diagnostic: leave MgDataTbl as MP6 built it */
        return;
    }
    if (Mp4MessRawGet(24, 1) == NULL) { /* MP4 disc not present (group 24 holds the game names) */
        OSReport("[MP4] no MP4 disc: ported minigames are not added to the minigame table\n");
        return;
    }
    for (count = 0; MgDataTbl[count].ovl != (u16)0xFFFF && count < MG_TBL_CAPACITY; count++) {
    }
    base = count;
    for (i = 0; i < (s32)(sizeof(ported) / sizeof(ported[0])); i++) {
        s32 mg = omMgIndexGet(ported[i].mp4Ovl);
        MGDATA *row;
        u8 type;

        if (mg < 0 || count >= MG_TBL_CAPACITY - 1) {
            continue;
        }
        type = Mp4MgTypeMap(mgInfoTbl[mg].type);
        row = &MgDataTbl[count++];
        memset(row, 0, sizeof(*row));
        row->ovl = (u16)ported[i].ovl;
        row->type = type;
        row->flag = MG_FLAG_PORTED | MG_FLAG_4P | MG_FLAG_PACK_ALL;
        row->recordNo = MG_RECORD_NONE;
        row->nameMes = Mp4MessNum(mgInfoTbl[mg].name_mess);
        row->dataDir = mgInfoTbl[mg].data_dir;
        /* Free Play's preview and any MP6 code reading instPic: MP4's own instruction picture (an
         * MP4 data number, loadable through the same data layer); never 0, which would be MP6's
         * directory 0. */
        for (j = 0; j < MG_TIME_MAX; j++) {
            row->instPic[j][0] = mgInfoTbl[mg].inst_pic[0] != 0 ? mgInfoTbl[mg].inst_pic[0]
                                                                  : DATA_MAKE_NUM(DATADIR_INSTPIC, 0);
        }
        for (j = 0; j < MG_TIME_MAX * MG_SUBGAME_MAX; j++) {
            row->movie[j / MG_SUBGAME_MAX][j % MG_SUBGAME_MAX] = (char *)noMovie;
        }
        /* The instruction screen's text pages. MP4's inst_mess is rules, controls, controls 2
         * (0 when there is none) and hints -- MP6's pages 0-3 in the same order; MP6's page 4
         * (hints 2) stays 0. Same text for day, night and Decathlon. */
        for (j = 0; j < MG_INST_TYPE_MAX * MG_INST_PAGE_MAX; j++) {
            s32 page = j % MG_INST_PAGE_MAX;
            u32 mess = page < 4 ? mgInfoTbl[mg].inst_mess[page] : 0;
            row->instMes[j / MG_INST_PAGE_MAX][page] = mess != 0 ? Mp4MessNum(mess) : 0;
        }
    }
    MgDataTbl[count].ovl = (u16)0xFFFF; /* DLL_NONE terminator */
    OSReport("[MP4] %d minigames in the table (%d ported)\n", count, (int)(count - base));
}

#undef HuWinMesMaxSizeGet
void Mp4HuWinMesMaxSizeGet(s16 messCnt, HuVec2f *maxSize, ...)
{
    u32 m[8];
    va_list args;
    s16 i;

    va_start(args, maxSize);
    for (i = 0; i < messCnt && i < 8; i++) {
        m[i] = Mp4MessNum(va_arg(args, u32));
    }
    va_end(args);
    switch (messCnt) {
    case 0: HuWinMesMaxSizeGet(0, maxSize); break;
    case 1: HuWinMesMaxSizeGet(1, maxSize, m[0]); break;
    case 2: HuWinMesMaxSizeGet(2, maxSize, m[0], m[1]); break;
    case 3: HuWinMesMaxSizeGet(3, maxSize, m[0], m[1], m[2]); break;
    case 4: HuWinMesMaxSizeGet(4, maxSize, m[0], m[1], m[2], m[3]); break;
    case 5: HuWinMesMaxSizeGet(5, maxSize, m[0], m[1], m[2], m[3], m[4]); break;
    case 6: HuWinMesMaxSizeGet(6, maxSize, m[0], m[1], m[2], m[3], m[4], m[5]); break;
    case 7: HuWinMesMaxSizeGet(7, maxSize, m[0], m[1], m[2], m[3], m[4], m[5], m[6]); break;
    default: HuWinMesMaxSizeGet(8, maxSize, m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7]); break;
    }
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
    fn_8003A5E4(level, unlinkF); /* MP6's omOvlReturnEx */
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
