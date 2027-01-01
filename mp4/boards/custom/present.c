/* The present shop: a Shy Guy's sleigh, from the settings file's "present = x y | file num" (its shop space,
 * Blender; the .bin's files with its wrapped orbs, the last of them the coal) and "place = present | x y z" (the middle
 * of its counter). It takes the place of MP6's shop on that space.
 *
 * You choose one wrapped orb, two or three, as many as you have room for, on MP6's own shop screen (board/shopevent.c
 * ev_ShopSelect). Then what you give for them: coins (as many as you like up to 60, on the counter of MP6's duels), an
 * orb, one of the traps you have on the board, picked at random, a Star, or once a party your soul (village.c). An
 * orb counts as its price, a trap as 5 coins, and what you gave is shared out over what you take. With full hands it is
 * one of them for one of your orbs. Nobody is told what may be in them, or what becomes of a soul. The odds are in
 * present_odds.h: spoilers.
 *
 * Test levers: MP6_MOD_TEST_HAPPENING=present (happenings.c); MP6_MOD_TEST_PRESENT="coins 30 2" (or orb, trap, star,
 * soul: the number paid is ignored) is what every computer player does, with the coins for it (soul: with no more than those); MP6_MOD_TEST_PRESENT_ODDS=1 rolls many and logs them
 * for porting/village/present_odds.py. */
#include "dolphin.h"
#include "datadir_enum.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/coin.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/board/window.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "messdir_enum.h"
#include "mp4_data.h"
#include "mp6_events.h"
#include "mp7_board.h"
#include "msm_se.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../src/mp4/mp4_board.h"
#include "happenings.h"
#include "present.h"
#include "present_odds.h"
#include "stages.h"
#include "village.h"

#define PRESENT_PI 3.14159265f
#define PAY_MAX 60
#define PAY_TRAP 5
#define NUM 3                  /* wrapped orbs on the counter, and the most one may take */
#define ORB_SIZE 0.5f          /* there, as at MP6's shops; and the space between them */
#define ORB_GAP 50.0f
#define KEEPER_BACK 88.0f      /* he stands this far behind the middle of the counter */
#define COUNTER 74.0f          /* the counter's height over the ice */
#define KEEPER_UP 26.0f        /* on a box, to see over it */
#define STAND_Z 128.0f         /* and the customer in front of it */
#define VIEW_ZOOM 900.0f

extern int mp6_quick_play_scale_ticks(int ticks);
extern void mp6_quick_play_hold(const char *why);
extern int mbBGRead(int dataNum);
extern void mbBGReadWait(int readId);
extern int mbCoinAddExec(int playerNo, int coinNum);
extern int mbCoinAddDispExec(int playerNo, int coinNum, BOOL dispF, BOOL fastF);
extern void mbComChoiceUpSet(void);
extern void mbComChoiceDownSet(void);
extern s8 mbPadStkXGet(s32 padNo);
extern s8 mbPadStkYGet(s32 padNo);
extern int mbCapDelete(int capsuleNo, BOOL repeatF);
extern u32 mp6_cap_give_mes; /* board/capselect.c patch: mbCapDelete asks this instead, and nothing blows up */
extern int mbPlayerRankGet(int playerNo);
extern void mbPlayerStarSet(int playerNo, int starNum);
extern int mbPlayerStarGet(int playerNo);
extern void mbPlayerStarAdd(int playerNo, int starNum);
extern int mbStarObjCreate(void);
extern void mbStarObjPosSetV(int objNo, const HuVecF *pos);
extern void mbStarObjRotSet(int objNo, float x, float y, float z);
extern void mbStarObjScaleSet(int objNo, float x, float y, float z);
extern void mbStarObjKill(int objNo);
extern void mbCapCapsuleGet(int playerNo, int capsuleNo);
extern void mbCapNumInc(int capsuleNo, int mode);
extern int mbCapUseMesGet(int capsuleNo);
extern s16 mbCapMasuPlayerGet(s16 masuId);
extern s16 mbCapMasuTypeGet(s16 masuId);
extern int mbCapObjColorCreate(int capsuleNo, BOOL createF);
extern void mbCapObjColorPosSetV(int id, HuVecF *pos);
extern void mbCapObjColorScaleSet(int id, float x, float y, float z);
extern void mbCapObjColorKill(int id);
extern OMOBJ *mbev_CapEffExplodeCreate(void);
extern void mbev_CapEffDustExplodeAdd(OMOBJ *obj, HuVecF *pos);
extern void mbev_CapVecChase(float weight, HuVecF *src, HuVecF *target, HuVecF *out);
extern float mp6_widescreen_scale_factor(void);
extern int mbev_CapEffExplodeAnimGet(OMOBJ *obj);
extern void mbev_CapEffExplodeKill(OMOBJ *obj);
extern void mbev_Scroll(int playerNo, BOOL mapF);
extern BOOL (*mp6_shop_hook)(int playerNo, int masuId); /* board/shopevent.c patch: TRUE: this shop has been seen to */

enum { GIVE_COINS, GIVE_ORB, GIVE_TRAP, GIVE_STAR, GIVE_SOUL, GIVE_NONE };
#define CAN(give) (1 << (give))
static const char *const giveName[] = { "coins", "orb", "trap", "star", "soul", "nothing" };

static const MODBOARDINFO *info;
static s16 shopSpace;
static HuVecF counter, heart; /* the middle of the counter; where what is given goes */
static MBMODELID keeper = MB_MODEL_NONE;
static float keeperTurn;

static MBMODELID wrapped[NUM]; /* on the counter during a visit */

s16 PresentSpaceGet(void)
{
    return shopSpace;
}

BOOL GodAwake(void)
{
    const char *name = StageNameGet();
    int i;

    for (i = 0; info != NULL && name[0] != '\0' && i < info->stageNum; i++) {
        if (strcmp(info->stage[i].name, name) == 0) {
            return info->stage[i].when == MOD_STAGE_LAST_NIGHT || info->stage[i].when == MOD_STAGE_AFTER;
        }
    }
    return FALSE;
}

static float Facing(const HuVecF *from, const HuVecF *to)
{
    return atan2f(to->x - from->x, to->z - from->z) * 180.0f / PRESENT_PI;
}

/* ---- On the counter ---- */

static MBMODELID FileModel(int k)
{
    return mbObjCreate(MOD_DATANUM(ModBoardActiveGet(), info->presentFile + k), NULL, TRUE);
}

static void WrappedCreate(void)
{
    int k;

    for (k = 0; k < NUM; k++) {
        wrapped[k] = FileModel(k);
        mbObjPosSet(wrapped[k], counter.x + ORB_GAP * (float)(k - 1), counter.y + 100.0f * ORB_SIZE * 0.5f, counter.z);
        mbObjScaleSet(wrapped[k], ORB_SIZE, ORB_SIZE, ORB_SIZE);
    }
}

static void WrappedKill(void)
{
    int k;

    for (k = 0; k < NUM; k++) {
        mbObjKill(wrapped[k]);
    }
}

/* All day and all night he stands behind his counter, with an eye on whoever's turn it is. */
static void KeeperExec(OMOBJ *obj)
{
    float want = 0.0f;

    (void)obj;
    if (GwSystem.turnPlayerNo >= 0 && GwSystem.turnPlayerNo < GW_PLAYER_MAX) {
        HuVecF at, look;

        mbObjPosGet(keeper, &at);
        mbPlayerPosGet(GwSystem.turnPlayerNo, &look);
        want = Facing(&at, &look);
        want = want > 50.0f ? 50.0f : want < -50.0f ? -50.0f : want;
    }
    keeperTurn += (want - keeperTurn) * 0.06f;
    mbObjRotSet(keeper, 0.0f, keeperTurn, 0.0f);
}

/* ---- Giving ---- */

static int Room(int p)
{
    return mbPlayerCapsuleMaxGet() - mbPlayerCapsuleNumGet(p);
}

/* One of the player's own traps, any of them; 0 none. */
static s16 TrapPick(int p)
{
    int num = mbMasuRawNumGet(), count = 0, i;
    s16 pick = 0;

    for (i = 1; i <= num; i++) {
        if (mbMasuCapsuleGet((s16)i) != -1 && mbCapMasuPlayerGet((s16)i) == p && mbRandMod(++count) == 0) {
            pick = (s16)i;
        }
    }
    return pick;
}

/* What they have to give, a bit each. The Shy Guy who stands in for somebody gives neither a Star nor a soul of theirs. */
static int CanGive(int p, s16 trap)
{
    int can = mbPlayerCapsuleNumGet(p) > 0 ? CAN(GIVE_ORB) : 0;

    if (Room(p) > 0) {
        can |= (mbPlayerCoinGet(p) > 0 ? CAN(GIVE_COINS) : 0) | (trap != 0 ? CAN(GIVE_TRAP) : 0);
        if (!ExtraIs(p)) {
            can |= (mbPlayerStarGet(p) > 0 ? CAN(GIVE_STAR) : 0) | (SoulCan(p) ? CAN(GIVE_SOUL) : 0);
        }
    }
    return can;
}

static int OrbPrice(int p, int orb)
{
    int i;

    for (i = 0; i < info->orbNum; i++) {
        if (info->orb[i].id == orb) {
            return info->orb[i].price[0];
        }
    }
    return mbCapBuyCostGet((s16)orb, (s16)p);
}

static BOOL TestDoes(int *give, int *paid, int *num)
{
    const char *test = getenv("MP6_MOD_TEST_PRESENT");
    char word[12];
    int i;

    if (test == NULL || sscanf(test, "%11s %d %d", word, paid, num) != 3) {
        return FALSE;
    }
    for (*give = GIVE_COINS, i = 0; i < GIVE_NONE; i++) {
        *give = strcmp(word, giveName[i]) == 0 ? i : *give;
    }
    return TRUE;
}

/* A computer with a Star within reach keeps the price of it, as at MP6's shops; it does not know the odds any
 * better than you do. */
static int ComSpare(int p)
{
    int coins = mbPlayerCoinGet(p), spare;
    int steps = mbMasuFind_TypeStepGet(shopSpace, 7);

    if (steps >= 0 && steps < 20 && coins >= 20) {
        spare = coins - 20;
    } else {
        spare = coins > 13 ? coins - 8 : coins;
    }
    return spare > PAY_MAX ? PAY_MAX : spare;
}

/* A Star only when the next one is in reach, there is time to use what it brings, and they are not 1st; a soul mostly when
 * there is little else to give. */
static int ComGive(int p, int can)
{
    int give, paid, num;

    if (TestDoes(&give, &paid, &num)) {
        return can & CAN(give) ? give : GIVE_NONE;
    }
    if ((can & CAN(GIVE_STAR)) && mbPlayerCoinGet(p) >= 25 && Room(p) >= NUM && GwSystem.turnMax - GwSystem.turnNo >= 5 &&
        mbPlayerRankGet(p) != 0 && mbRandMod(100) < 15) {
        return GIVE_STAR;
    }
    if ((can & CAN(GIVE_SOUL)) && mbRandMod(100) < (ComSpare(p) < 5 ? 45 : 8)) {
        return GIVE_SOUL;
    }
    if ((can & CAN(GIVE_COINS)) && ComSpare(p) >= 5 && mbRandMod(100) < 80) {
        return GIVE_COINS;
    }
    if ((can & CAN(GIVE_TRAP)) && mbRandMod(100) < 35) {
        return GIVE_TRAP;
    }
    return (can & CAN(GIVE_ORB)) && Room(p) == 0 && mbRandMod(100) < 35 ? GIVE_ORB : GIVE_NONE;
}

static int ComPay(int p)
{
    int give, paid, num, spare = ComSpare(p);

    if (TestDoes(&give, &paid, &num)) {
        return paid > mbPlayerCoinGet(p) ? mbPlayerCoinGet(p) : paid;
    }
    if (spare <= 8) {
        return spare > 0 ? spare : 1;
    }
    return spare / 2 + mbRandMod(spare - spare / 2 + 1);
}

static int ComStack(int paid, int room)
{
    int give, want, num, most = paid / 6;

    if (TestDoes(&give, &want, &num)) {
        return num > room ? room : num < 1 ? 1 : num;
    }
    most = most < 1 ? 1 : most > 3 ? 3 : most;
    most = most > room ? room : most;
    return 1 + mbRandMod(most);
}

/* With only one thing to give there is nothing to ask, unless it is one nobody gives by accident. */
static BOOL GiveOnly(int can)
{
    return can == CAN(GIVE_COINS) || can == CAN(GIVE_ORB) || can == CAN(GIVE_TRAP);
}

/* What for? Asked at the counter. */
static int GiveAsk(int can)
{
    static const char *const word[] = { "Coins", "An orb", "One of your traps", "A Star", "Your soul", "Go back" };
    static char plain[120], mes[160];
    int list[GIVE_NONE + 1], num = 0, pick, i;

    for (i = 0; i < GIVE_NONE; i++) {
        if (can & CAN(i)) {
            list[num++] = i;
        }
    }
    if (GiveOnly(can)) {
        return list[0];
    }
    list[num++] = GIVE_NONE;
    strcpy(plain, "What will you give?");
    for (i = 0; i < num; i++) {
        strcat(plain, i == 0 ? "\n{" : "\n|");
        strcat(plain, word[list[i]]);
    }
    Mp4TextEncode(mes, plain);
    mbWinCreateChoice(2, (u32)(uintptr_t)mes, -1, 0);
    mbWinTopWait();
    pick = mbWinTopChoiceGet();
    return pick < 0 || pick >= num ? GIVE_NONE : list[pick];
}

static BOOL EnterAsk(int p, BOOL comF)
{
    static char mes[80];

    Mp4TextEncode(mes, "Would you like some wrapped orbs?\n{Yes\n|No");
    mbWinCreateChoice(2, (u32)(uintptr_t)mes, -1, 0);
    if (GwPlayer[p].comF) {
        if (comF) {
            mbComChoiceUpSet();
        } else {
            mbComChoiceDownSet();
        }
    }
    mbWinTopWait();
    return mbWinTopChoiceGet() == 0;
}

/* The player's own ring of orbs, as at an orb space with full hands. Returns its place in the hand, -1 none. */
static int OrbAsk(int p)
{
    static char mes[40];
    int orb, i, at = -1;

    Mp4TextEncode(mes, "Give the ~~ Orb?\n{Yes\n|No");
    for (i = 0; mes[i] != 0; i++) { /* ~~ is where the orb's name goes */
        if (mes[i] == '~') {
            mes[i++] = 0x1F;
            mes[i] = 1;
        }
    }
    mbCameraPlayerViewSet(p, MB_CAMERA_VIEW_ZOOMIN);
    mbCameraMoveWait();
    do {
        mp6_cap_give_mes = (u32)(uintptr_t)mes;
        orb = mbCapDelete(-1, TRUE);
        mp6_cap_give_mes = 0;
        if (orb == -3 || orb == -4) {
            mbev_Scroll(p, orb == -4);
        }
    } while (orb == -3 || orb == -4);
    for (i = 0; i < mbPlayerCapsuleMaxGet() && orb >= 0; i++) {
        if (mbPlayerCapsuleGet(p, i) == orb) {
            at = i;
        }
    }
    return at;
}

/* ---- MP6's shop screen (board/shopevent.c ev_ShopSelect), with one, two and three wrapped orbs for sale ---- */

#define SLOT_Y 180.0f          /* a little lower than MP6's orbs: these have no price under them */
#define HAND_Y 170.0f
#define HAND_OFF 32.0f
#define DESC_GAP 576.0f
#define SPR_ATTR (HUSPR_ATTR_NOANIM | HUSPR_ATTR_LINEAR)

static float SlotX(int num, int slot)
{
    static const float x[NUM][NUM] = { { 288.0f }, { 214.0f, 362.0f }, { 192.0f, 288.0f, 384.0f } };

    return x[num - 1][slot];
}

/* ev_ShopDescPosSet: the other texts wait off the screen, however wide it is. */
static void DescPlace(const int *win, const HuVec2f *base, int num, float at)
{
    int i;

    for (i = 0; i < num; i++) {
        float off = DESC_GAP * ((float)i - at);

        mbWinPosSet((s16)win[i], base[i].x + off * mp6_widescreen_scale_factor(), base[i].y);
    }
}

static const char *const wrappedDesc[NUM] = {
    "One wrapped orb\nPay what you like for it!",
    "Two wrapped orbs\nPay what you like for them!",
    "Three wrapped orbs\nPay what you like for them!",
};

/* How the wrapped orbs of one offer lie together: across, up, size. */
static const float wrappedLie[NUM][NUM][3] = {
    { { 0.0f, 3.0f, 0.8f } },
    { { -18.0f, -3.0f, 0.62f }, { 17.0f, 7.0f, 0.62f } },
    { { 0.0f, -14.0f, 0.52f }, { -19.0f, 7.0f, 0.52f }, { 19.0f, 7.0f, 0.52f } },
};

/* Left and right, from the last choice when they come back to it. Returns how many, 0: they would rather not. */
static int ShopAsk(int p, int num, int last)
{
    static char desc[NUM][80];
    int at = last > 0 ? last - 1 : 0, done = -1, pulse = 0, i, k;
    MBMODELID mdl[NUM][NUM];
    int win[NUM];
    HuVec2f base[NUM];
    s16 hand, grp, panel, help;

    grp = HuSprGrpCreate(1);
    HuSprGrpCenterSet(grp, 288.0f, 176.0f);
    HuSprGrpDrawNoSet(grp, 32);
    panel = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_capsuleshop, 12), HU_MEMNUM_OVL, HEAP_MODEL)), 100, 0);
    HuSprGrpMemberSet(grp, 0, panel);
    HuSprDrawNoSet(grp, 0, 32);
    HuSprAttrSet(grp, 0, SPR_ATTR);
    HuSpr3DSet(panel);
    for (i = 0; i <= 10; i++) {
        HuSpr3DRotSet(panel, 90.0f - 9.0f * (float)i, 0.0f, 0.0f);
        HuPrcVSleep();
    }
    hand = espEntry(DATANUM(DATA_capsuleshop, 13), 90, 0);
    espDrawNoSet(hand, 0);
    espAttrSet(hand, SPR_ATTR);
    espPosSet(hand, SlotX(num, at) - HAND_OFF, HAND_Y - HAND_OFF);
    for (i = 0; i < num; i++) {
        for (k = 0; k <= i; k++) {
            HuVecF pos, at3d;

            pos.x = SlotX(num, i) + wrappedLie[i][k][0];
            pos.y = SLOT_Y + wrappedLie[i][k][1];
            pos.z = 1000.0f + (k == 0 && i == 2 ? 40.0f : 0.0f); /* the one on top, behind */
            mdl[i][k] = FileModel(k);
            mbObjLayerSet(mdl[i][k], 6);
            mbObjCameraSet(mdl[i][k], HU3D_CAM2);
            Hu3D2Dto3D(&pos, HU3D_CAM2, &at3d);
            mbObjPosSetV(mdl[i][k], &at3d);
            mbObjRotSet(mdl[i][k], 30.0f, 0.0f, 0.0f);
            mbObjScaleSet(mdl[i][k], wrappedLie[i][k][2], wrappedLie[i][k][2], wrappedLie[i][k][2]);
        }
        Mp4TextEncode(desc[i], wrappedDesc[i]);
        win[i] = mbWinCreate(6, (u32)(uintptr_t)desc[i], -1); /* mbCapDescWinCreate */
        mbWinMesSpeedSet((s16)win[i], 0);
        mbWinPause((s16)win[i]);
        mbWinPosGet((s16)win[i], &base[i]);
        base[i].y -= 8.0f;
    }
    DescPlace(win, base, num, (float)at);
    help = mbWinCreateHelp(MESSNUM(MESS_SHOP_EVENT, 29));
    mbWinAttrSet(help, HUWIN_ATTR_ALIGN_CENTER);
    while (done < 0) {
        int pad = GwPlayer[p].padNo, btn, hold, x, way;
        float s;

        mp6_quick_play_hold("shop");
        btn = HuPadBtnDown[pad];
        hold = HuPadBtn[pad];
        x = hold & PAD_BUTTON_LEFT ? -72 : hold & PAD_BUTTON_RIGHT ? 72 : mbPadStkXGet(pad);
        way = x > 20 && at < num - 1 ? 1 : x < -20 && at > 0 ? -1 : 0;
        if (way != 0) {
            mbAudFXPlay(MSM_SE_CMN_01);
            for (k = 0; k <= at; k++) {
                s = wrappedLie[at][k][2];
                mbObjScaleSet(mdl[at][k], s, s, s);
            }
            for (i = 1; i <= 20; i++) {
                float t = sinf(PRESENT_PI * 0.5f * (float)i / 20.0f), x0 = SlotX(num, at), x1 = SlotX(num, at + way);

                espPosSet(hand, x0 + (x1 - x0) * t - HAND_OFF, HAND_Y - HAND_OFF);
                DescPlace(win, base, num, (float)at + (float)way * t);
                HuPrcVSleep();
            }
            at += way;
            pulse = 0;
            btn = 0;
        }
        DescPlace(win, base, num, (float)at);
        s = 1.0f + 0.2f * fabsf(sinf(PRESENT_PI * 0.5f * (float)pulse++ / 12.0f));
        for (k = 0; k <= at; k++) {
            float size = s * wrappedLie[at][k][2];

            mbObjScaleSet(mdl[at][k], size, size, size);
        }
        if (btn & PAD_BUTTON_A) {
            mbAudFXPlay(MSM_SE_CMN_02);
            done = at + 1;
        } else if (btn & PAD_BUTTON_B) {
            mbAudFXPlay(MSM_SE_CMN_04);
            done = 0;
        }
        HuPrcVSleep();
    }
    espKill(hand);
    mbWinKill(help);
    for (i = 0; i < num; i++) {
        for (k = 0; k <= i; k++) {
            mbObjKill(mdl[i][k]);
        }
        mbWinKill((s16)win[i]);
    }
    for (i = 1; i <= 10; i++) {
        HuSpr3DRotSet(panel, 9.0f * (float)i, 0.0f, 0.0f);
        HuPrcVSleep();
    }
    HuSprGrpMemberKill(grp, 0);
    HuSprGrpKill(grp);
    return done;
}

/* ---- How many coins: the counter of MP6's duels (board/capspecial.c), where it puts it ---- */

#define PANEL 5

static void AmountShow(const s16 *spr, int amount)
{
    espBankSet(spr[3], amount / 10);
    espBankSet(spr[4], amount % 10);
}

static void PanelShow(const s16 *spr, BOOL showF)
{
    int i, k;

    for (i = 0; i <= 12; i++) {
        float t = (float)i / 12.0f, s = showF ? sinf(t * PRESENT_PI * 0.5f) : cosf(t * PRESENT_PI * 0.5f);

        for (k = 0; k < PANEL; k++) {
            espScaleSet(spr[k], 1.0f, s);
            espDispOn(spr[k]);
        }
        HuPrcVSleep();
    }
}

/* Any board's: how many coins, 1 to most? Up and down, faster when held. Returns 0 when they would rather not. */
int BoardCoinAsk(int p, int most)
{
    static const s16 file[PANEL] = { 65, 67, 66, 66, 66 }, x[PANEL] = { 288, 230, 272, 312, 352 }, pri[PANEL] = { 120, 110, 100, 100, 100 };
    s16 spr[PANEL], help;
    int amount = 1, dirWas = 0, held = 0, pad = GwPlayer[p].padNo, k;

    for (k = 0; k < PANEL; k++) {
        spr[k] = espEntry(DATANUM(DATA_capsulechar4, file[k]), pri[k], 0);
        espDrawNoSet(spr[k], 0);
        espAttrSet(spr[k], SPR_ATTR);
        espPosSet(spr[k], (float)x[k], 224.0f);
        espDispOff(spr[k]);
    }
    espTPLvlSet(spr[0], 0.8f);
    espBankSet(spr[2], 10); /* the times sign */
    AmountShow(spr, amount);
    PanelShow(spr, TRUE);
    help = mbWinCreateHelp(MESSNUM(MESS_KETTOU_MASU, 22));
    mbWinPosSet(help, 115, 288);
    for (;;) {
        int btn = HuPadBtnDown[pad], stick = mbPadStkYGet(pad), dir, was = amount;

        mp6_quick_play_hold("coin amount");
        if (HuPadBtn[pad] & PAD_BUTTON_UP) {
            stick = 32;
        } else if (HuPadBtn[pad] & PAD_BUTTON_DOWN) {
            stick = -32;
        }
        if (btn & PAD_BUTTON_A) {
            mbAudFXPlay(MSM_SE_CMN_02);
            break;
        }
        if (btn & PAD_BUTTON_B) {
            mbAudFXPlay(MSM_SE_CMN_04);
            amount = 0;
            break;
        }
        dir = stick >= 8 ? 1 : stick <= -8 ? -1 : 0;
        held = dir == dirWas ? held + 1 : 0;
        if (dir != 0 && (held == 0 || (held > 24 && held % 2 == 0))) {
            amount += dir;
            amount = amount < 1 ? 1 : amount > most ? most : amount;
        }
        dirWas = dir;
        if (amount != was) {
            mbAudFXPlay(MSM_SE_CMN_01);
            AmountShow(spr, amount);
        }
        HuPrcVSleep();
    }
    mbWinKill(help);
    PanelShow(spr, FALSE);
    for (k = 0; k < PANEL; k++) {
        espKill(spr[k]);
    }
    return amount;
}

static int PayAsk(int p)
{
    return BoardCoinAsk(p, mbPlayerCoinGet(p) < PAY_MAX ? mbPlayerCoinGet(p) : PAY_MAX);
}

/* ---- What they give goes to the altar ---- */

static void OrbDrift(int orb, const HuVecF *from, const HuVecF *to, int ticks, BOOL goneF)
{
    int id = mbCapObjColorCreate(orb, FALSE), i;

    ticks = mp6_quick_play_scale_ticks(ticks);
    for (i = 0; i <= ticks; i++) {
        float t = HappeningEase(i, ticks), s = goneF ? 0.5f * (1.0f - t * t * t) + 0.01f : 0.5f;
        HuVecF pos;

        pos.x = from->x + (to->x - from->x) * t + 26.0f * sinf((float)i * 0.08f) * (1.0f - t);
        pos.y = from->y + (to->y - from->y) * t + 70.0f * sinf(t * PRESENT_PI);
        pos.z = from->z + (to->z - from->z) * t;
        mbCapObjColorPosSetV(id, &pos);
        mbCapObjColorScaleSet(id, s, s, s);
        HuPrcVSleep();
    }
    mbCapObjColorKill(id);
}

/* A Star leaves them as it does when Boo takes one, and goes where everything else goes. */
static void StarGive(int p)
{
    int star = mbStarObjCreate(), i, ticks = mp6_quick_play_scale_ticks(50);
    HuVecF from, pos;

    mbPlayerPosGet(p, &from);
    mbPlayerMotionShiftSet(p, 6, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbPlayerStarAdd(p, -1);
    omVibrate(p, 20, 20, 0);
    from.y += 90.0f;
    for (i = 0; i <= ticks; i++) {
        float t = sinf(PRESENT_PI * 0.5f * (float)i / (float)ticks), s = 0.75f * t + 0.01f;

        pos = from;
        pos.y += 150.0f * t;
        mbStarObjPosSetV(star, &pos);
        mbStarObjRotSet(star, 0.0f, 360.0f * t, 0.0f);
        mbStarObjScaleSet(star, s, s, s);
        HuPrcVSleep();
    }
    from = pos;
    ticks = mp6_quick_play_scale_ticks(80);
    for (i = 0; i <= ticks; i++) {
        float t = HappeningEase(i, ticks), s = 0.75f * (1.0f - t * t * t) + 0.01f;

        pos.x = from.x + (heart.x - from.x) * t;
        pos.y = from.y + (heart.y - from.y) * t + 60.0f * sinf(t * PRESENT_PI);
        pos.z = from.z + (heart.z - from.z) * t;
        mbStarObjPosSetV(star, &pos);
        mbStarObjRotSet(star, 0.0f, 720.0f * t, 0.0f);
        mbStarObjScaleSet(star, s, s, s);
        HuPrcVSleep();
    }
    mbStarObjKill(star);
    mbPlayerMotIdleSet(p);
}

static void ViewStall(int ticks)
{
    HuVecF look = counter, rot = { -22.0f, 0.0f, 0.0f };
    float pitch = 0.0f, zoom = 1.0f;

    StagesCamera(&pitch, &zoom); /* the later nights look from further off: not at a counter */
    look.y += 22.0f;
    rot.x -= pitch;
    mbCameraMovePos(&look, &rot, NULL, VIEW_ZOOM / zoom, -1.0f, (s16)mp6_quick_play_scale_ticks(ticks));
}

/* The trap rises out of its space and sets off; the space is what it was before. */
static void TrapGive(s16 id)
{
    int orb = mbCapMasuTypeGet(id);
    HuVecF at, up, rot = { -35.0f, 0.0f, 0.0f };

    mbMasuPosGet(id, &at);
    mbCameraMovePos(&at, &rot, NULL, 1500.0f, -1.0f, (s16)mp6_quick_play_scale_ticks(50));
    mbCameraMoveWait();
    HuPrcSleep(mp6_quick_play_scale_ticks(12));
    mbMasuCapsuleSet(id, -1);
    mbAudFXPlay(MSM_SE_BRD00_36);
    at.y += 20.0f;
    up = at;
    up.x += (heart.x - at.x) * 0.25f;
    up.y += 420.0f;
    up.z += (heart.z - at.z) * 0.25f;
    OrbDrift(orb, &at, &up, 60, FALSE);
    ViewStall(40);
    mbCameraMoveWait();
    at = counter;
    at.x += 420.0f;
    at.y += 260.0f;
    OrbDrift(orb, &at, &heart, 70, TRUE);
}

/* ---- Opening them ---- */

static void Puff(const HuVecF *at)
{
    OMOBJ *obj = mbev_CapEffExplodeCreate();
    HuVecF pos = *at;

    pos.y -= 92.0f; /* it bursts 100 above and 50 before the point it is given */
    pos.z -= 70.0f;
    mbAudFXPlay(MSM_SE_BRD00_17);
    mbev_CapEffDustExplodeAdd(obj, &pos);
    while (mbev_CapEffExplodeAnimGet(obj) > 0) {
        HuPrcVSleep();
    }
    mbev_CapEffExplodeKill(obj);
}

/* It lands on their head, bounces off and lies there. */
static void CoalFall(int p, const HuVecF *from)
{
    MBMODELID coal = FileModel(info->presentFileNum - 1);
    HuVecF pos = *from, player;
    float up = 5.0f, out = 0.0f, turn = 0.0f;
    int i;

    mbPlayerPosGet(p, &player);
    for (i = 0; i < 90; i++) {
        float s = i < 70 ? 0.34f : 0.34f * (float)(90 - i) / 20.0f;

        pos.y += up;
        up -= 0.75f;
        pos.x += out;
        turn += out * 3.0f + 1.0f;
        if (out == 0.0f && pos.y < player.y + 118.0f) {
            mbAudFXPlay(1053);
            mbPlayerMotionShiftSet(p, 13, 0.0f, 4.0f, 0);
            mbPlayerWinLoseVoicePlay(p, 13, CHARVOICEID(12));
            up = 6.0f;
            out = 2.4f;
        } else if (pos.y < player.y + 2.0f) {
            pos.y = player.y + 2.0f;
            up = up < -4.0f ? up * -0.35f : 0.0f;
            out *= 0.6f;
        }
        mbObjPosSetV(coal, &pos);
        mbObjRotSet(coal, turn, 20.0f, turn * 0.7f);
        mbObjScaleSet(coal, s, s, s);
        HuPrcVSleep();
    }
    mbObjKill(coal);
    mbPlayerMotIdleSet(p);
}

/* As at any orb space. */
static void OrbGet(int p, int orb)
{
    mbCapCapsuleGet(p, orb);
    mbPlayerCapsuleAdd(p, orb);
    mbCapNumInc(orb, FALSE);
    mbPlayerWinLoseVoicePlay(p, 12, CHARVOICEID(6));
    mbPlayerMotionShiftSet(p, 12, 0.0f, 8.0f, 0);
    mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 0), -1);
    mbWinTopInsertMesSet(mbCapUseMesGet(orb), 0);
    mbWinTopWait();
    mbPlayerMotIdleSet(p);
}

/* The wrapped orb comes down to them and opens; with full hands it is coins. */
void PresentGift(int p, const HuVecF *from)
{
    int ticks = mp6_quick_play_scale_ticks(60), i;
    MBMODELID gift = FileModel(0);
    HuVecF to, pos;

    mbPlayerPosGet(p, &to);
    to.y += 172.0f;
    to.z += 24.0f;
    for (i = 0; i <= ticks; i++) {
        float t = HappeningEase(i, ticks), s = ORB_SIZE * 1.4f;

        pos.x = from->x + (to.x - from->x) * t;
        pos.y = from->y + (to.y - from->y) * t;
        pos.z = from->z + (to.z - from->z) * t;
        mbObjPosSetV(gift, &pos);
        mbObjRotSet(gift, 0.0f, 360.0f * t, 0.0f);
        mbObjScaleSet(gift, s, s, s);
        HuPrcVSleep();
    }
    mbObjKill(gift);
    Puff(&to);
    if (Room(p) > 0) {
        OrbGet(p, PresentRoll(info, PRESENT_GIFT, 1, mbPlayerRankGet(p), FALSE));
    } else {
        mbPlayerMotionShiftSet(p, 12, 0.0f, 8.0f, 0);
        mbCoinAddDispExec(p, PRESENT_GIFT, TRUE, FALSE);
        mbPlayerMotIdleSet(p);
    }
}

/* k: the wrapped orb on the counter; what: the orb in it or PRESENT_COAL. */
static void Open(int p, int k, int what)
{
    int ticks = mp6_quick_play_scale_ticks(30), i;
    HuVecF from, player, to, pos;

    mbObjPosGet(wrapped[k], &from);
    mbPlayerPosGet(p, &player);
    to = player;
    to.y += 172.0f;
    to.z += 24.0f;
    mbAudFXPlay(MSM_SE_BRD00_40);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks, s = ORB_SIZE * (1.0f + 0.4f * t);

        pos.x = from.x + (to.x - from.x) * t;
        pos.y = from.y + (to.y - from.y) * t + 70.0f * sinf(t * PRESENT_PI);
        pos.z = from.z + (to.z - from.z) * t;
        mbObjPosSetV(wrapped[k], &pos);
        mbObjRotSet(wrapped[k], 0.0f, 360.0f * t, 0.0f);
        mbObjScaleSet(wrapped[k], s, s, s);
        HuPrcVSleep();
    }
    ticks = mp6_quick_play_scale_ticks(44);
    for (i = 1; i <= ticks; i++) { /* the same shake whatever is in it */
        float t = (float)i / (float)ticks, s = ORB_SIZE * 1.4f, q = 1.0f + 0.16f * t * sinf((float)i * 0.9f);

        mbObjRotSet(wrapped[k], 0.0f, 0.0f, 15.0f * t * sinf((float)i * 1.1f));
        mbObjScaleSet(wrapped[k], s / q, s * q, s / q);
        HuPrcVSleep();
    }
    mbObjDispSet(wrapped[k], FALSE);
    Puff(&to);
    if (what == PRESENT_COAL) {
        CoalFall(p, &to);
        return;
    }
    OrbGet(p, what);
}

/* ---- A visit ---- */

static void StatusAlone(int p)
{
    mbStatusDispSetAll(FALSE);
    while (!mbStatusOffCheckAll()) {
        HuPrcVSleep();
    }
    mbStatusDispFocusSet(p, TRUE);
}

/* A person's choices: how many, what for, how much. B goes back one of them. Returns how many, 0: nothing. */
static int PersonAsk(int p, s16 trap, int *give, int *paid, int *orbAt)
{
    int room = Room(p), num = 0;

    for (;;) {
        int can = CanGive(p, trap), most = room < 1 ? 1 : room > NUM ? NUM : room;

        num = ShopAsk(p, most, num);
        while (num > 0) {
            *give = GiveAsk(can);
            if (*give == GIVE_NONE) {
                break;
            }
            if (*give == GIVE_COINS) {
                *paid = PayAsk(p);
            } else if (*give == GIVE_TRAP) {
                *paid = PAY_TRAP;
            } else if (*give == GIVE_STAR) {
                *paid = PRESENT_STAR;
            } else if (*give == GIVE_SOUL) {
                *paid = PRESENT_SOUL;
            } else {
                *orbAt = OrbAsk(p);
                *paid = *orbAt < 0 ? 0 : OrbPrice(p, mbPlayerCapsuleGet(p, *orbAt));
                ViewStall(30);
                mbCameraMoveWait();
                StatusAlone(p);
            }
            if (*paid > 0) {
                return num;
            }
            if (GiveOnly(can)) {
                break;
            }
        }
        if (num == 0) {
            return 0;
        }
    }
}

/* give: what a computer has made up its mind to give. */
static void Visit(int p, int give, s16 trap)
{
    static HuVecF home, stand;
    int paid = PAY_TRAP, num = 0, k, got = 0, coal = 0, orb = -1, orbAt = -1;
    int read;

    mbPlayerPosGet(p, &home);
    stand = counter;
    stand.y = home.y;
    stand.z += STAND_Z;
    mbStatusDispSetAll(FALSE);
    mbPlayerColSnapPlayerSet(p, FALSE);
    WrappedCreate();
    ViewStall(50);
    read = mbBGRead(DATA_capsulechar4);
    mbPlayerMasuMovePos(p, &stand, TRUE);
    mbPlayerMotIdleSet(p);
    mbPlayerRotateStart(p, 180, 15);
    while (!mbPlayerRotateCheck(p)) {
        HuPrcVSleep();
    }
    mbCameraMoveWait();
    if (read != -1) {
        mbBGReadWait(read);
    }
    read = mbBGRead(DATA_capsuleshop);
    if (read != -1) {
        mbBGReadWait(read);
    }
    StatusAlone(p);
    if (GwPlayer[p].comF) { /* as at MP6's shops, they know what they want */
        if (give == GIVE_COINS) {
            paid = ComPay(p);
        } else if (give == GIVE_ORB) {
            orbAt = mbRandMod(mbPlayerCapsuleNumGet(p));
            paid = OrbPrice(p, mbPlayerCapsuleGet(p, orbAt));
        } else if (give == GIVE_STAR) {
            paid = PRESENT_STAR;
        } else if (give == GIVE_SOUL) {
            paid = PRESENT_SOUL;
        }
        num = give == GIVE_STAR && Room(p) >= NUM ? NUM : ComStack(paid, Room(p) + (give == GIVE_ORB));
    } else {
        num = PersonAsk(p, trap, &give, &paid, &orbAt);
    }
    if (num > 0) {
        int what[3], rank = GwPlayer[p].rank, sure = mbRandMod(num); /* a soul: this one is no coal */

        mbObjMotionShiftSet(keeper, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        if (give == GIVE_COINS) {
            mbCoinAddExec(p, -paid);
        } else if (give == GIVE_ORB) {
            HuVecF from;

            orb = mbPlayerCapsuleGet(p, orbAt);
            mbPlayerCapsuleRemove(p, orbAt);
            mbPlayerPosGet(p, &from);
            from.y += 130.0f;
            mbAudFXPlay(MSM_SE_BRD00_36);
            OrbDrift(orb, &from, &heart, 80, TRUE);
        } else if (give == GIVE_STAR) {
            StarGive(p);
            rank = mbPlayerRankGet(p); /* without it */
        } else if (give == GIVE_SOUL) {
            SoulGive(p, &heart);
        } else {
            TrapGive(trap);
        }
        for (k = 0; k < num; k++) {
            what[k] = PresentRoll(info, paid, num, rank, give != GIVE_STAR && (give != GIVE_SOUL || k != sure));
        }
        if (give == GIVE_STAR && rank > 0) {
            what[mbRandMod(num)] = PRESENT_FLUTTER;
        }
        mbObjMotionShiftSet(keeper, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbPlayerRotateStart(p, 0, 15);
        for (k = num - 1; k >= 0; k--) {
            Open(p, k, what[k]);
            got += what[k] != PRESENT_COAL;
            coal += what[k] == PRESENT_COAL;
        }
    }
    OSReport("[PRESENT] player %d gives %s %d: takes %d, %d orbs, %d coal\n", p, giveName[give],
        give == GIVE_STAR || give == GIVE_SOUL ? 0 : paid, num, got, coal);
    mp6_event_post("board.present", num, num > 0 ? "opened" : "left");
    WrappedKill();
    HuDataDirClose(DATA_capsulechar4);
    HuDataDirClose(DATA_capsuleshop);
    mbStatusDispFocusSet(p, FALSE);
    mbCameraPlayerViewSet(p, MB_CAMERA_VIEW_WALK);
    mbPlayerMasuMovePos(p, &home, TRUE);
    mbPlayerMotIdleSet(p);
    mbPlayerRotateStart(p, 0, 15);
    mbPlayerColSnapPlayerSet(p, TRUE);
    while (!mbStatusOffCheckAll() || !mbPlayerRotateCheck(p)) {
        HuPrcVSleep();
    }
    mbStatusDispSetAll(TRUE);
    mbCameraMoveWait();
}

void PresentRun(int p, s16 masuId)
{
    s16 trap;
    int give = GIVE_NONE, testPaid, testNum, can;

    (void)masuId;
    if (keeper == MB_MODEL_NONE || GwSystem.turnNo >= GwSystem.turnMax) {
        return; /* orbs are no use on the last turn: MP6's shops are closed too */
    }
    if (TestDoes(&give, &testPaid, &testNum) && (mbPlayerCoinGet(p) < testPaid || give == GIVE_SOUL)) {
        mbPlayerCoinSet(p, testPaid);
    }
    if (give == GIVE_STAR && getenv("MP6_MOD_TEST_PRESENT") != NULL && mbPlayerStarGet(p) == 0) {
        mbPlayerStarSet(p, 1);
    }
    give = GIVE_NONE;
    trap = Room(p) > 0 ? TrapPick(p) : 0;
    can = CanGive(p, trap);
    if (can == 0) {
        return;
    }
    mp6_event_post("board.present", p, "asked");
    mbPlayerMotionShiftSet(p, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    if (GwPlayer[p].comF) {
        give = ComGive(p, can);
    }
    if (EnterAsk(p, give != GIVE_NONE)) {
        Visit(p, give, trap);
    }
}

/* mp6_shop_hook: every shop space asks; only one of them is this one. */
static BOOL ShopVisit(int playerNo, int masuId)
{
    if (shopSpace == 0 || masuId != shopSpace) {
        return FALSE;
    }
    mbMoveNumDispSet(playerNo, FALSE);
    PresentRun(playerNo, (s16)masuId);
    mbMoveNumDispSet(playerNo, TRUE);
    return TRUE;
}

/* The game's own rolls, for present_odds.py to compare. The numbers stay in the log. */
static void OddsTest(void)
{
    static const s8 paid[] = { 3, 5, 10, 15, 20, 30, 45, 60, PRESENT_STAR, PRESENT_SOUL, PRESENT_GIFT }; /* the last three without coal */
    static int hit[33];
    int i, k, num, rank;

    for (i = 0; i < (int)sizeof(paid); i++) {
        for (num = 1; num <= 3; num++) {
            for (rank = 0; rank < 4; rank++) {
                char line[300];
                int len = 0;

                memset(hit, 0, sizeof(hit));
                for (k = 0; k < 60000; k++) {
                    hit[PresentRoll(info, paid[i], num, rank, i < 8) + 1]++;
                }
                for (k = 0; k < 33; k++) {
                    len += sprintf(line + len, " %d", hit[k]);
                }
                OSReport("[PRESENT-%s] %d %d %d%s\n", i < 8 ? "ODDS" : "GIVEN", paid[i], num, rank, line);
            }
        }
    }
}

void PresentCreate(const MODBOARDINFO *boardInfo)
{
    int num = mbMasuRawNumGet(), i;
    float best = 200.0f;
    HuVecF pos;

    info = boardInfo;
    shopSpace = 0;
    keeper = MB_MODEL_NONE;
    keeperTurn = 0.0f;
    mp6_shop_hook = NULL;
    if (info->presentFileNum < 2 || !HappeningPlace("present", &counter)) {
        return;
    }
    if (!HappeningPlace("heart", &heart)) {
        heart = counter;
        heart.y += 400.0f;
    }
    for (i = 1; i <= num; i++) {
        float d;

        if (mbMasuTypeGet((s16)i) != 9) {
            continue;
        }
        mbMasuPosGet((s16)i, &pos);
        d = hypotf(pos.x - info->present[0], pos.z + info->present[1]);
        if (d < best) {
            best = d;
            shopSpace = (s16)i;
        }
    }
    OSReport("[PRESENT] shop on space %d\n", shopSpace);
    if (shopSpace == 0) {
        return;
    }
    keeper = VillagerCreate();
    mbObjPosSet(keeper, counter.x + 4.0f, counter.y - COUNTER + KEEPER_UP, counter.z - KEEPER_BACK);
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, KeeperExec);
    mp6_shop_hook = ShopVisit;
    if (getenv("MP6_MOD_TEST_PRESENT_ODDS") != NULL) {
        OddsTest();
    }
}
