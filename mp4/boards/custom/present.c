/* The present shop: a Shy Guy's sleigh, from the settings file's "present = x y | file num" (its shop space,
 * Blender; the .bin's files with its presents, the last of them the coal) and "place = present | x y z" (the middle
 * of its counter). It takes the place of MP6's shop on that space.
 *
 * You give coins (as many as you like up to 60), an orb, or one of the traps you have on the board, picked at random.
 * An orb counts as its price, a trap as 5 coins. Then you take one present, a pair or a pile of three, as many as you have
 * room for: what you gave is shared out over them, and the presents on the counter show it, growing and shrinking as you
 * change your mind. Nobody is told what may be in them. The odds are in present_odds.h: spoilers.
 *
 * Test levers: MP6_MOD_TEST_HAPPENING=present (happenings.c); MP6_MOD_TEST_PRESENT="coins 30 2" (or orb, trap: the
 * number paid is ignored) is what every computer player does, with the coins for it; MP6_MOD_TEST_PRESENT_ODDS=1 rolls many and logs them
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
#define BEST 20.0f             /* coins a present that still make it grow */
#define SIZE_MIN 19.0f         /* a present's height for next to nothing, and at its best */
#define SIZE_MAX 43.0f
#define NUM 6                  /* one, a pair, a pile of three */
#define KEEPER_BACK 88.0f      /* he stands this far behind the middle of the counter */
#define COUNTER 74.0f          /* the counter's height over the ice */
#define KEEPER_UP 26.0f        /* on a box, to see over it */
#define STAND_X 158.0f         /* and the customer beside it, in front */
#define STAND_Z 92.0f
#define PAIR_X 62.0f           /* eight players: a pair stands about the same point, so further off */
#define VIEW_ZOOM 900.0f

extern int mp6_quick_play_scale_ticks(int ticks);
extern void mp6_quick_play_hold(const char *why);
extern int mbBGRead(int dataNum);
extern void mbBGReadWait(int readId);
extern int mbCoinAddExec(int playerNo, int coinNum);
extern void mbComChoiceListDownSet(s32 num);
extern s8 mbPadStkXGet(s32 padNo);
extern s8 mbPadStkYGet(s32 padNo);
extern int mbCapDelete(int capsuleNo, BOOL repeatF);
extern u32 mp6_cap_give_mes; /* board/capselect.c patch: mbCapDelete asks this instead, and nothing blows up */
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
extern int mbev_CapEffExplodeAnimGet(OMOBJ *obj);
extern void mbev_CapEffExplodeKill(OMOBJ *obj);
extern void mbev_Scroll(int playerNo, BOOL mapF);
extern BOOL (*mp6_shop_hook)(int playerNo, int masuId); /* board/shopevent.c patch: TRUE: this shop has been seen to */

enum { GIVE_COINS, GIVE_ORB, GIVE_TRAP, GIVE_NONE };

static const MODBOARDINFO *info;
static s16 shopSpace;
static HuVecF counter, heart; /* the middle of the counter; where what is given goes */
static MBMODELID keeper = MB_MODEL_NONE;
static float keeperTurn;
static int tick;

/* The presents. By default they stand on the counter; an opening moves one about itself. */
static struct {
    MBMODELID mdl;
    float size, want; /* heights; they follow what is wanted with a little bounce */
    float speed;
    BOOL freeF;       /* not on the counter: the opening places it */
} parcel[NUM];
static const s8 parcelStack[NUM] = { 0, 1, 1, 2, 2, 2 };
static const s8 parcelPaper[NUM] = { 0, 1, 2, 2, 0, 1 };
static BOOL parcelF; /* they are there */
static int chosen;   /* this stack hops, -1 none */

s16 PresentSpaceGet(void)
{
    return shopSpace;
}

static float Facing(const HuVecF *from, const HuVecF *to)
{
    return atan2f(to->x - from->x, to->z - from->z) * 180.0f / PRESENT_PI;
}

static float SizeFor(int paid, int num)
{
    float x = (float)paid / (float)num / BEST;

    return SIZE_MIN + (SIZE_MAX - SIZE_MIN) * sqrtf(x > 1.0f ? 1.0f : x);
}

/* ---- On the counter ---- */

static float StackX(int stack)
{
    static const float at[3] = { -66.0f, -14.0f, 48.0f };

    return at[stack];
}

static void ParcelsPlace(void)
{
    int k;

    for (k = 0; k < NUM; k++) {
        float s = parcel[k].size, turn = 9.0f * sinf(k * 2.3f), hop = 0.0f;
        HuVecF pos = counter;

        parcel[k].speed = parcel[k].speed * 0.72f + (parcel[k].want - s) * 0.16f;
        parcel[k].size = s = s + parcel[k].speed;
        if (parcel[k].freeF) {
            continue;
        }
        if (s < 1.0f) {
            mbObjDispSet(parcel[k].mdl, FALSE);
            continue;
        }
        pos.x += StackX(parcelStack[k]);
        if (k == 2) {
            pos.y += parcel[1].size * 0.92f; /* the pair: one on the other */
            turn += 24.0f;
        } else if (k == 3 || k == 4) {
            pos.x += (k == 3 ? -0.52f : 0.52f) * s;
        } else if (k == 5) {
            pos.y += parcel[3].size * 0.92f;
            turn -= 20.0f;
        }
        if (chosen == parcelStack[k]) {
            hop = fabsf(sinf((float)tick * 0.13f)) * (k == 2 || k == 5 ? 11.0f : 7.0f);
        }
        pos.y += hop;
        mbObjPosSetV(parcel[k].mdl, &pos);
        mbObjRotSet(parcel[k].mdl, 0.0f, turn, 0.0f);
        mbObjScaleSet(parcel[k].mdl, s * 0.01f, s * 0.01f, s * 0.01f);
        mbObjDispSet(parcel[k].mdl, TRUE);
    }
}

/* room: how many may be carried off. paid 0: nothing on the counter. */
static void ParcelsWant(int paid, int room)
{
    int k;

    for (k = 0; k < NUM; k++) {
        parcel[k].want = paid > 0 && parcelStack[k] < room ? SizeFor(paid, parcelStack[k] + 1) : 0.0f;
    }
}

static MBMODELID FileModel(int k)
{
    return mbObjCreate(MOD_DATANUM(ModBoardActiveGet(), info->presentFile + k), NULL, FALSE);
}

static void ParcelsCreate(void)
{
    int k;

    chosen = -1;
    memset(parcel, 0, sizeof(parcel));
    for (k = 0; k < NUM; k++) {
        parcel[k].mdl = mbObjCreate(MOD_DATANUM(ModBoardActiveGet(), info->presentFile + parcelPaper[k]), NULL, TRUE);
        mbObjDispSet(parcel[k].mdl, FALSE);
    }
    parcelF = TRUE;
}

static void ParcelsKill(void)
{
    int k;

    parcelF = FALSE;
    for (k = 0; k < NUM; k++) {
        mbObjKill(parcel[k].mdl);
    }
}

/* All day and all night he stands behind his counter, with an eye on whoever's turn it is. */
static void KeeperExec(OMOBJ *obj)
{
    float want = 0.0f;

    (void)obj;
    tick++;
    if (GwSystem.turnPlayerNo >= 0 && GwSystem.turnPlayerNo < GW_PLAYER_MAX) {
        HuVecF at, look;

        mbObjPosGet(keeper, &at);
        mbPlayerPosGet(GwSystem.turnPlayerNo, &look);
        want = Facing(&at, &look);
        want = want > 50.0f ? 50.0f : want < -50.0f ? -50.0f : want;
    }
    keeperTurn += (want - keeperTurn) * 0.06f;
    mbObjRotSet(keeper, 0.0f, keeperTurn, 0.0f);
    if (parcelF) {
        ParcelsPlace();
    }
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

    if (test == NULL || sscanf(test, "%11s %d %d", word, paid, num) != 3) {
        return FALSE;
    }
    *give = strcmp(word, "orb") == 0 ? GIVE_ORB : strcmp(word, "trap") == 0 ? GIVE_TRAP : GIVE_COINS;
    return TRUE;
}

/* A computer keeps a Star's worth of coins, and does not know the odds any better than you do. */
static int ComSpare(int p)
{
    int coins = mbPlayerCoinGet(p), spare = coins >= 20 ? coins - 20 : coins;

    return spare > PAY_MAX ? PAY_MAX : spare;
}

static int ComGive(int p, BOOL orbF, BOOL trapF)
{
    int give, paid, num;

    if (TestDoes(&give, &paid, &num)) {
        return (give == GIVE_ORB && !orbF) || (give == GIVE_TRAP && !trapF) ? GIVE_NONE : give;
    }
    if (Room(p) > 0 && ComSpare(p) >= 5 && mbMasuFind_TypeStepGet(shopSpace, 7) >= GwPlayer[p].moveNum && mbRandMod(100) < 75) {
        return GIVE_COINS;
    }
    if (trapF && mbRandMod(100) < 35) {
        return GIVE_TRAP;
    }
    return orbF && Room(p) == 0 && mbRandMod(100) < 35 ? GIVE_ORB : GIVE_NONE;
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

static int GiveAsk(int p, BOOL coinsF, BOOL orbF, BOOL trapF)
{
    static char plain[120], mes[160];
    int list[4], num = 0, pick;

    strcpy(plain, "What will you give?");
    if (coinsF) {
        strcat(plain, num == 0 ? "\n{Coins" : "\n|Coins");
        list[num++] = GIVE_COINS;
    }
    if (orbF) {
        strcat(plain, num == 0 ? "\n{An orb" : "\n|An orb");
        list[num++] = GIVE_ORB;
    }
    if (trapF) {
        strcat(plain, num == 0 ? "\n{One of your traps" : "\n|One of your traps");
        list[num++] = GIVE_TRAP;
    }
    strcat(plain, "\n|Nothing");
    list[num++] = GIVE_NONE;
    Mp4TextEncode(mes, plain);
    mbWinCreateChoice(2, (u32)(uintptr_t)mes, -1, 0);
    if (GwPlayer[p].comF) {
        int want = ComGive(p, orbF, trapF);

        for (pick = 0; pick < num - 1 && list[pick] != want; pick++) {
        }
        mbComChoiceListDownSet(pick);
    }
    mbWinTopWait();
    pick = mbWinTopChoiceGet();
    return pick < 0 || pick >= num ? GIVE_NONE : list[pick];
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

/* ---- How many coins: MP6's duel has the same panel ---- */

#define PANEL 5

/* 2, not 02. */
static void AmountShow(const s16 *spr, int amount)
{
    espBankSet(spr[3], amount < 10 ? amount : amount / 10);
    espBankSet(spr[4], amount % 10);
    if (amount < 10) {
        espDispOff(spr[4]);
    } else {
        espDispOn(spr[4]);
    }
}

static void PanelShow(const s16 *spr, BOOL showF, BOOL tens)
{
    int i, k;

    for (i = 0; i <= 12; i++) {
        float t = (float)i / 12.0f, s = showF ? sinf(t * PRESENT_PI * 0.5f) : cosf(t * PRESENT_PI * 0.5f);

        for (k = 0; k < PANEL; k++) {
            espScaleSet(spr[k], 1.0f, s);
            if (k < PANEL - 1 || tens) {
                espDispOn(spr[k]);
            }
        }
        HuPrcVSleep();
    }
}

/* Up and down with the stick, faster when held. Returns 0 when they would rather not. */
static int PayAsk(int p, int amount, int room)
{
    static const s16 file[PANEL] = { 65, 67, 66, 66, 66 }, x[PANEL] = { 330, 272, 314, 354, 394 }, pri[PANEL] = { 120, 110, 100, 100, 100 };
    s16 spr[PANEL], help;
    int most = mbPlayerCoinGet(p) < PAY_MAX ? mbPlayerCoinGet(p) : PAY_MAX, was = 0, dir = 0, dirWas = 0, held = 0;
    int target = GwPlayer[p].comF ? ComPay(p) : 0, k;

    for (k = 0; k < PANEL; k++) {
        spr[k] = espEntry(DATANUM(DATA_capsulechar4, file[k]), pri[k], 0);
        espDrawNoSet(spr[k], 0);
        espAttrSet(spr[k], HUSPR_ATTR_NOANIM | HUSPR_ATTR_LINEAR);
        espPosSet(spr[k], (float)x[k], 74.0f);
        espDispOff(spr[k]);
    }
    espTPLvlSet(spr[0], 0.8f);
    espBankSet(spr[2], 10); /* the times sign */
    amount = amount < 1 ? 1 : amount > most ? most : amount;
    AmountShow(spr, amount);
    ParcelsWant(amount, room);
    mbAudFXPlay(MSM_SE_CMN_01);
    PanelShow(spr, TRUE, amount >= 10);
    help = mbWinCreateHelp(MESSNUM(MESS_KETTOU_MASU, 22));
    mbWinPosSet(help, 115, 340);
    for (;;) {
        int btn = HuPadBtnDown[GwPlayer[p].padNo], stick = mbPadStkYGet(GwPlayer[p].padNo);

        if (GwPlayer[p].comF) {
            btn = 0;
            stick = amount < target ? 32 : 0;
            if (stick == 0) {
                HuPrcSleep(20);
                btn = PAD_BUTTON_A;
            }
        } else {
            mp6_quick_play_hold("coin amount");
            if (HuPadBtn[GwPlayer[p].padNo] & PAD_BUTTON_UP) {
                stick = 32;
            } else if (HuPadBtn[GwPlayer[p].padNo] & PAD_BUTTON_DOWN) {
                stick = -32;
            }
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
        if (dir == 0) {
            held = 0;
        } else if (dir != dirWas) {
            amount += dir;
            held = 0;
        } else if (++held > 24) {
            amount += dir;
            held -= 2;
        }
        dirWas = dir;
        amount = amount < 1 ? 1 : amount > most ? most : amount;
        if (amount != was) {
            if (was != 0) {
                mbAudFXPlay(MSM_SE_CMN_01);
            }
            AmountShow(spr, amount);
            ParcelsWant(amount, room);
            was = amount;
        }
        HuPrcVSleep();
    }
    mbWinKill(help);
    PanelShow(spr, FALSE, amount >= 10);
    for (k = 0; k < PANEL; k++) {
        espKill(spr[k]);
    }
    return amount;
}

/* ---- Which presents ---- */

/* Left and right, with the shop's own hand. Returns how many, 0: they would rather not. */
static int StackAsk(int p, int paid, int room)
{
    int num = room > 3 ? 3 : room, at = 0, done = -1, wait = 0, target = GwPlayer[p].comF ? ComStack(paid, room) - 1 : 0;
    BOOL heldF = TRUE;
    s16 help, hand = espEntry(DATANUM(DATA_capsuleshop, 13), 90, 0);

    ParcelsWant(paid, room);
    espDrawNoSet(hand, 0);
    espAttrSet(hand, HUSPR_ATTR_NOANIM | HUSPR_ATTR_LINEAR);
    help = mbWinCreateHelp(MESSNUM(MESS_SHOP_EVENT, 29));
    mbWinAttrSet(help, HUWIN_ATTR_ALIGN_CENTER);
    while (done < 0) {
        int btn = HuPadBtnDown[GwPlayer[p].padNo], stick = mbPadStkXGet(GwPlayer[p].padNo), way = 0;
        HuVecF pos = counter, screen;

        if (GwPlayer[p].comF) {
            btn = 0;
            stick = 0;
            if (++wait % 25 == 0) {
                if (at == target) {
                    btn = PAD_BUTTON_A;
                } else {
                    way = 1;
                }
            }
        } else {
            mp6_quick_play_hold("shop");
            if (HuPadBtn[GwPlayer[p].padNo] & PAD_BUTTON_LEFT) {
                stick = -32;
            } else if (HuPadBtn[GwPlayer[p].padNo] & PAD_BUTTON_RIGHT) {
                stick = 32;
            }
            if (stick > 20 || stick < -20) {
                way = heldF ? 0 : stick > 0 ? 1 : -1;
                heldF = TRUE;
            } else {
                heldF = FALSE;
            }
        }
        if (at + way >= 0 && at + way < num && way != 0) {
            at += way;
            mbAudFXPlay(MSM_SE_CMN_01);
        }
        chosen = at;
        pos.x += StackX(at);
        pos.y += SizeFor(paid, at + 1) * (at == 0 ? 0.6f : 1.1f);
        Hu3D3Dto2D(&pos, HU3D_CAM0, &screen);
        espPosSet(hand, screen.x - 40.0f, screen.y - 14.0f);
        espDispOn(hand);
        if (btn & PAD_BUTTON_A) {
            mbAudFXPlay(MSM_SE_CMN_02);
            done = at + 1;
        } else if (btn & PAD_BUTTON_B) {
            mbAudFXPlay(MSM_SE_CMN_04);
            done = 0;
        }
        HuPrcVSleep();
    }
    chosen = -1;
    espKill(hand);
    mbWinKill(help);
    return done;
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

static void ViewStall(int ticks)
{
    HuVecF look = counter, rot = { -22.0f, 0.0f, 0.0f };
    float pitch = 0.0f, zoom = 1.0f;

    StagesCamera(&pitch, &zoom); /* the later nights look from further off: not at a counter */
    look.x += 60.0f + (mp7_board_active() ? PAIR_X * 0.5f : 0.0f);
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

/* k: the present on the counter; what: the orb in it or PRESENT_COAL. */
static void Open(int p, int k, int what)
{
    int ticks = mp6_quick_play_scale_ticks(30), i;
    HuVecF from, player, to, pos;
    float size = parcel[k].size;

    mbObjPosGet(parcel[k].mdl, &from);
    mbPlayerPosGet(p, &player);
    to = player;
    to.y += 172.0f;
    to.z += 24.0f;
    parcel[k].freeF = TRUE;
    mbAudFXPlay(MSM_SE_BRD00_40);
    for (i = 1; i <= ticks; i++) {
        float t = (float)i / (float)ticks, s = (size + (size * 1.35f - size) * t) * 0.01f;

        pos.x = from.x + (to.x - from.x) * t;
        pos.y = from.y + (to.y - from.y) * t + 70.0f * sinf(t * PRESENT_PI);
        pos.z = from.z + (to.z - from.z) * t;
        mbObjPosSetV(parcel[k].mdl, &pos);
        mbObjRotSet(parcel[k].mdl, 0.0f, 360.0f * t, 0.0f);
        mbObjScaleSet(parcel[k].mdl, s, s, s);
        HuPrcVSleep();
    }
    ticks = mp6_quick_play_scale_ticks(44);
    for (i = 1; i <= ticks; i++) { /* the same shake whatever is in it */
        float t = (float)i / (float)ticks, s = size * 0.0135f, q = 1.0f + 0.16f * t * sinf((float)i * 0.9f);

        mbObjRotSet(parcel[k].mdl, 0.0f, 0.0f, 15.0f * t * sinf((float)i * 1.1f));
        mbObjScaleSet(parcel[k].mdl, s / q, s * q, s / q);
        HuPrcVSleep();
    }
    mbObjDispSet(parcel[k].mdl, FALSE);
    Puff(&to);
    if (what == PRESENT_COAL) {
        CoalFall(p, &to);
        return;
    }
    mbCapCapsuleGet(p, what);
    mbPlayerCapsuleAdd(p, what);
    mbCapNumInc(what, FALSE);
    mbPlayerWinLoseVoicePlay(p, 12, CHARVOICEID(6));
    mbPlayerMotionShiftSet(p, 12, 0.0f, 8.0f, 0);
    mbWinCreate(2, MESSNUM(MESS_CAPSULE_MASU, 0), -1); /* as at any orb space */
    mbWinTopInsertMesSet(mbCapUseMesGet(what), 0);
    mbWinTopWait();
    mbPlayerMotIdleSet(p);
}

/* ---- A visit ---- */

static void Visit(int p, int give, int orbAt, s16 trap)
{
    static HuVecF home, stand;
    int paid = 0, num = 0, room = Room(p) + (give == GIVE_ORB), first, k, got = 0, coal = 0, orb = -1;
    int read;

    if (give == GIVE_ORB) {
        orb = mbPlayerCapsuleGet(p, orbAt);
        paid = OrbPrice(p, orb);
    } else if (give == GIVE_TRAP) {
        paid = PAY_TRAP;
    }
    mbPlayerPosGet(p, &home);
    stand = counter;
    stand.x += STAND_X + (mp7_board_active() ? PAIR_X : 0.0f);
    stand.y = home.y;
    stand.z += STAND_Z;
    mbStatusDispSetAll(FALSE);
    mbPlayerColSnapPlayerSet(p, FALSE);
    ViewStall(50);
    read = mbBGRead(DATA_capsulechar4);
    mbPlayerMasuMovePos(p, &stand, TRUE);
    mbPlayerMotIdleSet(p);
    mbPlayerRotateStart(p, (s16)-38, 15);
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
    while (!mbStatusOffCheckAll()) {
        HuPrcVSleep();
    }
    mbStatusDispFocusSet(p, TRUE);
    ParcelsCreate();
    for (;;) {
        if (give == GIVE_COINS && (paid = PayAsk(p, paid, room)) == 0) {
            break;
        }
        num = StackAsk(p, paid, room);
        if (num > 0 || give != GIVE_COINS) {
            break;
        }
    }
    if (num > 0) {
        BOOL firstF = GwPlayer[p].rank == 0;
        int what[3];

        for (k = 0; k < num; k++) {
            what[k] = PresentRoll(info, paid, num, firstF);
        }
        for (k = 0; k < NUM; k++) { /* the others go back under the counter */
            if (parcelStack[k] != num - 1) {
                parcel[k].want = 0.0f;
            }
        }
        mbObjMotionShiftSet(keeper, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        if (give == GIVE_COINS) {
            mbCoinAddExec(p, -paid);
        } else if (give == GIVE_ORB) {
            HuVecF from;

            mbPlayerCapsuleRemove(p, orbAt);
            mbPlayerPosGet(p, &from);
            from.y += 130.0f;
            mbAudFXPlay(MSM_SE_BRD00_36);
            OrbDrift(orb, &from, &heart, 80, TRUE);
        } else {
            TrapGive(trap);
        }
        mbObjMotionShiftSet(keeper, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbPlayerRotateStart(p, 0, 15);
        first = num * (num - 1) / 2;
        for (k = num - 1; k >= 0; k--) { /* from the top */
            Open(p, first + k, what[k]);
            got += what[k] != PRESENT_COAL;
            coal += what[k] == PRESENT_COAL;
        }
    } else {
        ParcelsWant(0, 0);
        HuPrcSleep(12);
    }
    OSReport("[PRESENT] player %d gives %s %d: takes %d, %d orbs, %d coal\n", p, give == GIVE_COINS ? "coins" : give == GIVE_ORB ? "orb" : "trap", paid,
        num, got, coal);
    mp6_event_post("board.present", num, num > 0 ? "opened" : "left");
    ParcelsKill();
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
    int give, orbAt = -1, testPaid, testNum;
    BOOL coinsF, orbF;

    (void)masuId;
    if (keeper == MB_MODEL_NONE || GwSystem.turnNo >= GwSystem.turnMax) {
        return; /* orbs are no use on the last turn: MP6's shops are closed too */
    }
    if (TestDoes(&give, &testPaid, &testNum) && mbPlayerCoinGet(p) < testPaid) {
        mbPlayerCoinSet(p, testPaid);
    }
    trap = Room(p) > 0 ? TrapPick(p) : 0;
    coinsF = Room(p) > 0 && mbPlayerCoinGet(p) > 0;
    orbF = mbPlayerCapsuleNumGet(p) > 0;
    if (!coinsF && !orbF && trap == 0) {
        return;
    }
    mp6_event_post("board.present", p, "asked");
    mbPlayerMotionShiftSet(p, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    for (;;) {
        give = GiveAsk(p, coinsF, orbF, trap != 0);
        if (give != GIVE_ORB) {
            break;
        }
        orbAt = OrbAsk(p);
        mbCameraPlayerViewSet(p, MB_CAMERA_VIEW_WALK);
        mbCameraMoveWait();
        if (orbAt >= 0) {
            break;
        }
        if (GwPlayer[p].comF) {
            give = GIVE_NONE;
            break;
        }
    }
    if (give != GIVE_NONE) {
        Visit(p, give, orbAt, trap);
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
    static const s8 paid[] = { 3, 5, 10, 15, 20, 30, 45, 60 };
    static int hit[33];
    int i, k, num, first;

    for (i = 0; i < (int)sizeof(paid); i++) {
        for (num = 1; num <= 3; num++) {
            for (first = 0; first < 2; first++) {
                char line[300];
                int len = 0;

                memset(hit, 0, sizeof(hit));
                for (k = 0; k < 60000; k++) {
                    hit[PresentRoll(info, paid[i], num, first) + 1]++;
                }
                for (k = 0; k < 33; k++) {
                    len += sprintf(line + len, " %d", hit[k]);
                }
                OSReport("[PRESENT-ODDS] %d %d %d%s\n", paid[i], num, first, line);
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
    parcelF = FALSE;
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
