/* Board script "space": Aurora Lane Galaxy (w38), the space and weather board.
 *
 * Design: porting/space_board/DESIGN.md and README.md (engine plan) in the MP4 project. Four areas
 * (station, ring lanes, Bowser's airship, moons) sit round a centre that is a sun by day and a black
 * hole by night. This file adds the board's own rules to the generic custom board:
 *
 *   - Rainbow Road is night only (row 2). Each crossing has two lanes, one for each direction (the
 *     sidecar lists every lane as a road of its own), and nobody who has just stepped off one can
 *     take the other straight back. By day its links are cut and its spaces hidden. Anyone still on it at dawn is fished out by Lakitu: 10 coins (or all they have), and
 *     back to the end they got on at. The day/night models are the generic day_models /
 *     night_models settings (row 1).
 *   - The station (layout v2: an outer ring and a hub ring, joined by ramps) turns as one piece on
 *     its tornado: its spaces, orbs, shop, Star and riders go round with it, and only the roads and
 *     the shuttle meet it at other spaces (half way round the outer ring).
 *   - CPUs at junctions head for the Star, else (by day) the shuttle when the Star is elsewhere,
 *     else a shop.
 *   - The Star moves to another area when bought; at night the Star spot sells the Ztar instead
 *     (any price: the more coins, the stronger the curse on an area) and the spot stays put (rows 3, 6).
 *   - The shuttle: passing an area's stop by day offers a 10-coin ride to another area (row 7).
 *   - Weather on Happening spaces, by area (row 4). A Happening only affects the player who landed
 *     on it: lightning (-5 coins, or golden +5), sandstorm (blown 3 spaces toward the airship's
 *     tail), hail (an orb lost, or crystal hail: one gained). The station's tornado turns the whole
 *     station (row 5), and everyone on it rides along. Only the Ztar's curses hit a whole area.
 *     Rainbow Road Happenings are a random Mario Kart effect (coins, orb, boost, Chain Chomp).
 *   - DK and Bowser spaces are pinned (row 8): the sidecar's pinned_events set masu.c's pin bits,
 *     so A2 is always Bowser and M5 always DK.
 *
 * Space indices come from the sidecar data/w3n.layout.json that porting/space_board/build_board.py
 * writes (layout.py sidecar()). Sidecar indices count from 0; MP6 space ids from 1.
 *
 * Every design question is decided (porting/space_board/ENGINE_NOTES.md lists them); the amounts are
 * constants here, easy to tune.
 *
 * Test levers (environment, CPU decisions and setup only):
 *   SPACE_TEST_EVENTS=1      CPUs always ride the shuttle and buy the Ztar when they can pay
 *   SPACE_TEST_WEATHER=S|R|A|M|RR|all  that area's blue spaces become Happening spaces
 *   SPACE_TEST_ODDS=bad|good rings and moons always roll that result
 *   SPACE_TEST_ROAD=coins|orb|boost|chomp  Rainbow Road Happenings always give that
 *   SPACE_TEST_AS=S|R|M      every Happening off the road plays that area's weather
 *   SPACE_TEST_VIEW=S|R|A|M  the game opens with a look at that planet and its weather
 *   SPACE_TEST_COINS=n       every player starts with n coins
 *   SPACE_TEST_CURSE=S|R|A|M CPUs curse that planet
 *   SPACE_TEST_PAY=N         what CPUs pay the Ztar
 *   SPACE_TEST_PLACE=<n>     every player starts on MP6 space n (1-based)
 *   SPACE_TEST_PLACE_EVERY=1 ...and is put back there each round
 *   SPACE_TEST_STAR=<n>      the first Star is star spot n (0-7, sidecar order)
 *   SPACE_TEST_TURNED=1      the station starts half a turn round
 *   SPACE_TEST_TRAP=boble|bomhei  every road space that takes one starts with that orb on it,
 *                            player 1's (the CPU test of a hit on the road)
 *   SPACE_TEST_LANES=1       CPUs take every Rainbow Road lane they come to
 *   SPACE_TEST_SHUTTLE_SPARE=n  CPUs ride the shuttle with the fare + n coins (default COM_SHUTTLE_SPARE)
 * (MP6_MOD_TEST_NIGHT=1, in board.c, starts a party at night.) */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/comchoice.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "mp6_events.h"
#include "string.h"
#include "msm_se.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"
#include "board_script.h"
#include "space_fx.h"
#include "boo.h"

extern void mbStarMasuNextSet(int masuId);
extern void mbStarMasuFuncSet(void (*func)(void));
extern void mbStarMasuDispSet(int masuId, BOOL dispF);
extern void mbZtarMasuNextSet(int masuId);
extern void mbZtarObjClose(void);
extern int mbCoinAddExec(int playerNo, int coinNum);
extern int mbCapMasuNextGet(int playerNo);
extern void mbWipeFadeOut(void);
extern void mbWipeFadeIn(void);
extern void mbev_TurnStartSet(void (*hook)(void));
extern void mbBranchComStarHookSet(int (*hook)(int playerNo, int linkNum, s16 *linkTbl, BOOL debugF));
extern int mbMasuFind_TypeStepGet2(s16 id, s16 type, BOOL hookF, BOOL dispF);
extern int mbPlayerCapsuleMaxGet(void);
extern void mbStarMasuObjFollow(int masuId); /* star.c patch */
extern void mbPlayerMoveHookSet(int playerNo, void (*hook)(int playerNo));
extern BOOL mbExitCheck(void);
extern void mbPlayerColSnapPlayerSet(int playerNo, BOOL snapF);
extern int mp6_quick_play_scale_ticks(int ticks);
extern void mbev_ShopPosRefresh(void);       /* shopevent.c patch */
extern int (*mp6CapHopPath)(int p, float t, HuVecF *out); /* captrap.c patch */

#define AREA_NUM 4
#define AREA_S 0
#define AREA_R 1
#define AREA_A 2
#define AREA_M 3
#define AREA_SPACE_MAX 32
#define ROAD_MAX 32
#define CROSS_MAX 8      /* Rainbow Road crossings */
#define CROSS_LEN_MAX 8  /* road spaces on one crossing */
#define LANE_PATH_MAX 96 /* points a lane's curve is read from */
#define RING_MAX 16
#define STATION_MAX 40   /* both rings and what hangs off them (shop stands) */
#define SPOT_MAX 16
#define SHOP_MAX 4
#define SPACE_CAP 512    /* spaces whose own links are kept (the road's ends are rebuilt from them) */
#define MASU_MATTR_HIDE 0x40000000      /* same bit board.c uses for dark rooms */
#define MASU_MATTR_ZTAR 0x00800000      /* masu.c patch: drawn as MP6's Ztar space, whatever its type */
#define MASU_MATTR_PIN_DK 0x08000000    /* masu.c patch: type 6 always DK */
#define MASU_MATTR_PIN_KOOPA 0x10000000 /* masu.c patch: type 6 always Bowser */
#define MASU_FLAG_SHOP_STAND 0x0020     /* MP6's shop path link (shopevent.c SHOP_MASU_ATTR_PATH_LINK) */
#define SIDECAR_MAX 32768
#define LAKITU_FEE 10
#define COM_SHUTTLE_SPARE 0 /* CPUs ride when the Star is elsewhere and they have the fare + this */
#define COM_SHOP_COINS 10   /* CPUs head for a shop at a junction with this many coins and room */

static const char areaKey[AREA_NUM] = { 'S', 'R', 'A', 'M' };
static const char *const areaName[AREA_NUM] = { "Station", "Rings", "Airship", "Moons" };

/* One lane of Rainbow Road: its road spaces in order from end[0] to end[1] (area spaces), and the
 * curve it runs along between them. */
typedef struct {
    s16 end[2];
    s16 sp[CROSS_LEN_MAX];
    int num;
    s16 path[LANE_PATH_MAX][3]; /* x y z, evenly spaced from end[0] to end[1] as the board is built */
    int pathNum;
    s16 at[CROSS_LEN_MAX];      /* where each road space is along it, in thousandths */
    s16 tilt[CROSS_LEN_MAX][2]; /* and how it leans: about X and Z, tenths of a degree */
} CROSSING;

/* What the sidecar says, as MP6 space ids (1-based). */
typedef struct {
    s16 area[AREA_NUM][AREA_SPACE_MAX];
    int areaNum[AREA_NUM];
    CROSSING cross[CROSS_MAX];
    int crossNum;
    s16 road[ROAD_MAX];
    int roadNum;
    s8 roadCross[ROAD_MAX];      /* which crossing each road space is on */
    s16 spot[SPOT_MAX];
    int spotNum;
    s16 stop[AREA_NUM];          /* as built; StopGet gives the station's after a turn */
    s16 arrow[AREA_NUM];         /* the shuttle's arrow space after each stop: passing it makes the offer */
    s16 arrowTurned;             /* the station's other one, which lies at the shuttle's place after a turn */
    s16 outer[RING_MAX], inner[RING_MAX];
    int outerNum, innerNum;
    int shiftOuter, shiftInner;  /* a half turn moves each ring this many spaces round */
    s16 shop[SHOP_MAX];
    int shopNum;
    s16 tail;
    s16 pinned[4][2];            /* space, 1 DK / 2 Bowser */
    int pinnedNum;
    s16 terra; /* the terraformer's space, 0 if none */
    s16 gadd[4]; /* who runs it, as built: x y z, yaw */
    int priceShuttle, priceShuttleStar; /* ...Star: the ride to the Star's area */
    s16 planet[AREA_NUM][4];     /* the scenery planets: centre x y z, radius */
    s16 travel[AREA_NUM];        /* the space whose passing offers an area's other way to travel; 0: none */
    s16 host[AREA_NUM][4];       /* its Bob-omb and its machine, as built: x y z, yaw toward the path */
    s16 machine[AREA_NUM][4];
    char name[MASU_MAX + 1][6];  /* design names, for the log */
} SPACEDATA;

/* Saved bytes (BOARD_SCRIPT_SAVE_SIZE). */
typedef struct {
    u8 starMoved; /* the Star has left its first spot (for SPACE_TEST_STAR) */
    u8 turned;  /* the station has turned an odd number of times */
    u8 roadEntry[GW_PLAYER_MAX]; /* on Rainbow Road: 1 + crossing * 2 + the end they got on at; 0 off it */
    u8 rode;    /* bit per player: just off the shuttle, the arrow ahead makes no offer */
    u8 pad;
} SPACESAVE;
typedef char SpaceSaveSizeCheck[sizeof(SPACESAVE) <= BOARD_SCRIPT_SAVE_SIZE ? 1 : -1];

static SPACEDATA sd;
static SPACESAVE *save;
static BOARDSCRIPTCTX ctx;
static BOOL activeF;
static BOOL nightF;
static s16 roadMdl = -1; /* mbObj ids */
static s16 stationMdl = -1;
static float stationC[2]; /* station centre, game x z */
static s16 stationId[STATION_MAX]; /* everything that turns with the station */
static HuVecF stationPos[STATION_MAX]; /* their positions as built */
static int stationIdNum;
static u8 baseLinkNum[SPACE_CAP];   /* area spaces' own links (no road links), as built */
static u16 baseLink[SPACE_CAP][MASU_LINK_MAX];
typedef struct {
    s16 lane;     /* -1: not on the road this step */
    float from, to; /* along it, 0 to 1 */
} ROADWALK;
static ROADWALK roadWalk[GW_PLAYER_MAX]; /* the step each player is walking */
static s16 roadStep[GW_PLAYER_MAX][2];    /* its two spaces */
static BOOL hopSaidF[GW_PLAYER_MAX];       /* its orb hop is in the log */
static char mesBuf[4][256];
static int mesNo;
static BOOL dumpedF;
static BOOL coinsDoneF;
static s8 lakituPending[GW_PLAYER_MAX]; /* dawn: fished off the road, fee still to take */

/* Scenery that moves (the sidecar's "movers"), one model each. Nothing stands on these. */
#define MOVER_MAX 24
#define MOVER_FIELDS 10
typedef struct {
    s16 model;            /* in the archive, from 0 */
    s16 x, y, z, yaw;     /* game coordinates, degrees */
    s16 bob, bobTicks, phase;
    s16 spinAxis, spinTicks; /* 1 the model's own X, 2 up */
} MOVER;
static MOVER mover[MOVER_MAX];
static int moverNum;
static u32 moverTick;
static int moverHeld = -1; /* the shuttle, while an effect flies it */

/* ---- Text ---- */

#define TEXT_YELLOW "\x1E\x07" /* window colours, as 0x1E + number */
#define TEXT_PLAIN "\x1E\x08"
#define TEXT_BUTTON_A "\x0E\x03" /* MP6's picture of the button, which follows the player's controller */

static u32 Mes(const char *ascii)
{
    char *out = mesBuf[mesNo];

    mesNo = (mesNo + 1) % 4;
    Mp4TextEncode(out, ascii);
    return (u32)(uintptr_t)out;
}

static void Say(const char *ascii)
{
    mbWinCreate(2, Mes(ascii), -1);
    mbWinTopWait();
}

static BOOL TestF(const char *name)
{
    const char *v = getenv(name);

    return v != NULL && v[0] != '\0' && v[0] != '0';
}

static int TestArea(const char *name)
{
    const char *v = getenv(name);
    int a;

    if (v == NULL) {
        return -1;
    }
    for (a = 0; a < AREA_NUM; a++) {
        if (v[0] == areaKey[a] || v[0] == areaKey[a] + 32) {
            return a;
        }
    }
    return -1;
}

/* ---- Sidecar (a tiny reader for the flat JSON layout.py writes) ---- */

static const char *JsonSkipWs(const char *p, const char *end)
{
    while (p < end && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) {
        p++;
    }
    return p;
}

/* The value of "key" between p and end: [*vb, *ve). Objects and arrays span their brackets. Only
 * keys of the object p starts at count (p at its '{'), not keys of objects inside it. */
static BOOL JsonGet(const char *p, const char *end, const char *key, const char **vb, const char **ve)
{
    size_t klen = strlen(key);
    int level = 0;

    for (; p < end; p++) {
        const char *q;
        int depth = 0;

        if (*p == '{' || *p == '[') {
            level++;
            continue;
        }
        if (*p == '}' || *p == ']') {
            level--;
            continue;
        }
        if (*p != '"') {
            continue;
        }
        if (level != 1 || p + klen + 2 > end || memcmp(p + 1, key, klen) != 0 || p[klen + 1] != '"') {
            for (p++; p < end && *p != '"'; p++) { /* past the string */
            }
            continue;
        }
        q = JsonSkipWs(p + klen + 2, end);
        if (q >= end || *q != ':') {
            p += klen + 1;
            continue;
        }
        q = JsonSkipWs(q + 1, end);
        *vb = q;
        for (; q < end; q++) {
            if (*q == '[' || *q == '{') {
                depth++;
            } else if (*q == ']' || *q == '}') {
                if (depth == 0) {
                    break;
                }
                if (--depth == 0) {
                    q++;
                    break;
                }
            } else if (*q == ',' && depth == 0) {
                break;
            }
        }
        *ve = q;
        return TRUE;
    }
    return FALSE;
}

/* Every integer in [p, end), +1 (sidecar indices -> space ids). */
static int JsonIds(const char *p, const char *end, s16 *out, int max)
{
    int n = 0;

    while (p < end && n < max) {
        if ((*p >= '0' && *p <= '9') || *p == '-') {
            char *next;
            long v = strtol(p, &next, 10);

            out[n++] = (s16)(v + 1);
            p = next;
        } else {
            p++;
        }
    }
    return n;
}

static int JsonIdsKey(const char *p, const char *end, const char *key, s16 *out, int max)
{
    const char *vb, *ve;

    return JsonGet(p, end, key, &vb, &ve) ? JsonIds(vb, ve, out, max) : 0;
}

/* {"<index>": "<word>", ...}: index -> 1 for words starting with d (DK), else 2 (Bowser). */
static int JsonIndexWords(const char *vb, const char *ve, s16 (*out)[2], int max)
{
    const char *p = vb;
    int n = 0;

    while (p < ve && n < max) {
        const char *kb = strchr(p, '"'), *ke, *vq;
        long idx;

        if (kb == NULL || kb >= ve) {
            break;
        }
        ke = strchr(kb + 1, '"');
        if (ke == NULL) {
            break;
        }
        vq = strchr(ke + 1, '"'); /* the value's opening quote */
        if (vq == NULL || vq >= ve) {
            break;
        }
        idx = strtol(kb + 1, NULL, 10);
        out[n][0] = (s16)(idx + 1);
        out[n][1] = (vq[1] == 'd' || vq[1] == 'D') ? 1 : 2;
        n++;
        p = strchr(vq + 1, '"');
        if (p == NULL) {
            break;
        }
        p++;
    }
    return n;
}

/* Plain whole numbers (JsonIds counts from 1). */
static int JsonNumsKey(const char *p, const char *end, const char *key, s16 *out, int max)
{
    int n = JsonIdsKey(p, end, key, out, max), i;

    for (i = 0; i < n; i++) {
        out[i]--;
    }
    return n;
}

/* "roads": [{"ends": [a, b], "spaces": [...], "path": [x, y, z, ...], "at": [...], "tilt": [...]}, ...] */
static void CrossingsRead(const char *vb, const char *ve)
{
    const char *p = vb + 1;
    int i;

    while (p < ve && sd.crossNum < CROSS_MAX) {
        const char *ob = p, *oe;
        int depth = 0;
        CROSSING *c = &sd.cross[sd.crossNum];

        while (ob < ve && *ob != '{') {
            ob++;
        }
        if (ob >= ve) {
            break;
        }
        for (oe = ob; oe < ve; oe++) {
            if (*oe == '{' || *oe == '[') {
                depth++;
            } else if ((*oe == '}' || *oe == ']') && --depth == 0) {
                oe++;
                break;
            }
        }
        if (JsonIdsKey(ob, oe, "ends", c->end, 2) == 2) {
            c->num = JsonIdsKey(ob, oe, "spaces", c->sp, CROSS_LEN_MAX);
            c->pathNum = JsonNumsKey(ob, oe, "path", &c->path[0][0], LANE_PATH_MAX * 3) / 3;
            if (JsonNumsKey(ob, oe, "at", c->at, CROSS_LEN_MAX) != c->num || c->pathNum < 4) {
                OSReport("[SPACE] lane %d has no curve: it is walked straight\n", sd.crossNum);
                c->pathNum = 0;
            }
            JsonNumsKey(ob, oe, "tilt", &c->tilt[0][0], CROSS_LEN_MAX * 2);
            if (c->num > 0) {
                for (i = 0; i < c->num && sd.roadNum < ROAD_MAX; i++) {
                    sd.road[sd.roadNum] = c->sp[i];
                    sd.roadCross[sd.roadNum] = (s8)sd.crossNum;
                    sd.roadNum++;
                }
                sd.crossNum++;
            }
        }
        p = oe;
    }
}

static void MoversRead(const char *text, const char *end);

static BOOL SidecarRead(void)
{
    static char text[SIDECAR_MAX + 1];
    char path[48];
    const char *end, *vb, *ve;
    char key[2] = { 0, 0 };
    int len, a;

    memset(&sd, 0, sizeof(sd));
    sprintf(path, "data/%s.layout.json", ctx.info->id);
    len = mod_file_read(path, text, SIDECAR_MAX);
    if (len <= 0) {
        OSReport("[SPACE] %s not found: the board script is off\n", path);
        return FALSE;
    }
    text[len] = '\0';
    end = text + len;
    if (JsonGet(text, end, "areas", &vb, &ve)) {
        for (a = 0; a < AREA_NUM; a++) {
            key[0] = areaKey[a];
            sd.areaNum[a] = JsonIdsKey(vb, ve, key, sd.area[a], AREA_SPACE_MAX);
        }
    }
    if (JsonGet(text, end, "shuttle_stops", &vb, &ve)) {
        for (a = 0; a < AREA_NUM; a++) {
            key[0] = areaKey[a];
            JsonIdsKey(vb, ve, key, &sd.stop[a], 1);
        }
    }
    if (JsonGet(text, end, "shuttle_arrows", &vb, &ve)) {
        for (a = 0; a < AREA_NUM; a++) {
            key[0] = areaKey[a];
            JsonIdsKey(vb, ve, key, &sd.arrow[a], 1);
        }
    }
    JsonIdsKey(text, end, "shuttle_arrow_turned", &sd.arrowTurned, 1);
    if (JsonGet(text, end, "roads", &vb, &ve)) {
        CrossingsRead(vb, ve);
    }
    sd.spotNum = JsonIdsKey(text, end, "star_spots", sd.spot, SPOT_MAX);
    sd.shopNum = JsonIdsKey(text, end, "shops", sd.shop, SHOP_MAX);
    sd.outerNum = JsonIdsKey(text, end, "station_outer", sd.outer, RING_MAX);
    sd.innerNum = JsonIdsKey(text, end, "station_inner", sd.inner, RING_MAX);
    sd.shiftOuter = sd.outerNum / 2;
    sd.shiftInner = sd.innerNum / 2;
    if (JsonGet(text, end, "station_turn_shift", &vb, &ve)) {
        const char *pb, *pe;

        if (JsonGet(vb, ve, "outer", &pb, &pe)) sd.shiftOuter = atoi(pb);
        if (JsonGet(vb, ve, "inner", &pb, &pe)) sd.shiftInner = atoi(pb);
    }
    JsonIdsKey(text, end, "airship_tail", &sd.tail, 1);
    if (JsonGet(text, end, "pinned_events", &vb, &ve)) {
        sd.pinnedNum = JsonIndexWords(vb, ve, sd.pinned, 4);
    }
    MoversRead(text, end);
    if (JsonIdsKey(text, end, "planets", &sd.planet[0][0], AREA_NUM * 4) == AREA_NUM * 4) {
        for (a = 0; a < AREA_NUM * 4; a++) {
            (&sd.planet[0][0])[a]--; /* JsonIds counts from 1 */
        }
    } else {
        memset(sd.planet, 0, sizeof(sd.planet));
    }
    memset(sd.travel, 0, sizeof(sd.travel));
    {
        s16 v[5];

        sd.terra = JsonNumsKey(text, end, "terraformer", v, 5) == 5 ? v[0] + 1 : 0;
        memcpy(sd.gadd, &v[1], sizeof(sd.gadd));
    }
    if (JsonGet(text, end, "travel", &vb, &ve)) {
        int a;

        for (a = 0; a < AREA_NUM; a++) {
            char key[2] = { areaKey[a], '\0' };
            s16 v[9];

            if (JsonNumsKey(vb, ve, key, v, 9) == 9) {
                sd.travel[a] = v[0] + 1;
                memcpy(sd.host[a], &v[1], sizeof(sd.host[a]));
                memcpy(sd.machine[a], &v[5], sizeof(sd.machine[a]));
            }
        }
    }
    sd.priceShuttle = 10;
    sd.priceShuttleStar = 15;
    if (JsonGet(text, end, "prices", &vb, &ve)) {
        const char *pb, *pe;

        if (JsonGet(vb, ve, "shuttle", &pb, &pe)) sd.priceShuttle = atoi(pb);
        if (JsonGet(vb, ve, "shuttle_star", &pb, &pe)) sd.priceShuttleStar = atoi(pb);
    }
    if (JsonGet(text, end, "spaces", &vb, &ve)) { /* names, for the log */
        const char *p = vb;

        while (p < ve) {
            const char *nb = strchr(p, '"'), *ne;
            char *after;
            long idx;

            if (nb == NULL || nb >= ve) break;
            ne = strchr(nb + 1, '"');
            if (ne == NULL) break;
            p = ne + 1;
            while (p < ve && (*p == ':' || *p == ' ')) p++;
            idx = strtol(p, &after, 10);
            p = after;
            if (idx >= 0 && idx < MASU_MAX && ne - nb - 1 < 6) {
                memcpy(sd.name[idx + 1], nb + 1, ne - nb - 1);
                sd.name[idx + 1][ne - nb - 1] = '\0';
            }
        }
    }
    OSReport("[SPACE] sidecar: areas %d/%d/%d/%d, %d crossings (%d road spaces), %d star spots, "
             "stops %d %d %d %d, station rings %d+%d (turn %d/%d), %d shops, tail %d, %d pinned, "
             "shuttle %d\n",
        sd.areaNum[0], sd.areaNum[1], sd.areaNum[2], sd.areaNum[3], sd.crossNum, sd.roadNum,
        sd.spotNum, sd.stop[0], sd.stop[1], sd.stop[2], sd.stop[3], sd.outerNum, sd.innerNum,
        sd.shiftOuter, sd.shiftInner, sd.shopNum, sd.tail, sd.pinnedNum, sd.priceShuttle);
    if (sd.outerNum == 0) {
        OSReport("[SPACE] the sidecar has no station_outer (an old layout): the script needs layout v2\n");
    }
    return sd.areaNum[0] > 0 && sd.spotNum > 0 && sd.outerNum > 0;
}

/* ---- Lookups ---- */

static BOOL InList(const s16 *list, int n, s16 id)
{
    int i;

    for (i = 0; i < n; i++) {
        if (list[i] == id) {
            return TRUE;
        }
    }
    return FALSE;
}

static int ListIndex(const s16 *list, int n, s16 id)
{
    int i;

    for (i = 0; i < n; i++) {
        if (list[i] == id) {
            return i;
        }
    }
    return -1;
}

static int AreaOf(s16 id)
{
    int a;

    for (a = 0; a < AREA_NUM; a++) {
        if (InList(sd.area[a], sd.areaNum[a], id)) {
            return a;
        }
    }
    return -1;
}

static const char *Name(s16 id)
{
    return (id > 0 && id <= MASU_MAX && sd.name[id][0]) ? sd.name[id] : "?";
}

static BOOL OnRoad(s16 id)
{
    return InList(sd.road, sd.roadNum, id);
}

/* The crossing a road space is on, or -1. */
static int RoadCrossOf(s16 id)
{
    int i = ListIndex(sd.road, sd.roadNum, id);

    return i < 0 ? -1 : sd.roadCross[i];
}

static BOOL OnStation(s16 id)
{
    return InList(sd.outer, sd.outerNum, id) || InList(sd.inner, sd.innerNum, id);
}

/* The station space that stands where id stood, after a half turn (k -> k + shift on its ring);
 * id itself if it isn't on the station. */
static s16 StationMap(s16 id)
{
    int k;

    if ((k = ListIndex(sd.outer, sd.outerNum, id)) >= 0) {
        return sd.outer[(k + sd.shiftOuter) % sd.outerNum];
    }
    if ((k = ListIndex(sd.inner, sd.innerNum, id)) >= 0) {
        return sd.inner[(k + sd.shiftInner) % sd.innerNum];
    }
    return id;
}

/* Where something fixed to the board (a road's end, the shuttle) meets the station now. */
static s16 StationNow(s16 id)
{
    return save->turned ? StationMap(id) : id;
}

static s16 StopGet(int area)
{
    return StationNow(sd.stop[area]);
}

/* A crossing's end e (0, 1) as it meets the board now. */
/* The arrow space that makes an area's offer now. */
static s16 ArrowAt(int area)
{
    return area == AREA_S && save->turned ? sd.arrowTurned : sd.arrow[area];
}

static BOOL IsArrow(s16 id)
{
    return id > 0 && (InList(sd.arrow, AREA_NUM, id) || id == sd.arrowTurned);
}

static s16 RoadEnd(int c, int e)
{
    return StationNow(sd.cross[c].end[e]);
}

/* ---- Space log (build order step 1: the file's order against layout.py) ---- */

static void SpacesDump(void)
{
    int num = mbMasuRawNumGet();
    int id, k;

    for (id = 1; id <= num; id++) {
        MASU *m = mbMasuGet(id);
        char links[48];
        int n = 0;

        links[0] = '\0';
        for (k = 0; k < m->linkNum && k < MASU_LINK_MAX; k++) {
            n += sprintf(links + n, " %d", m->linkTbl[k]);
        }
        OSReport("[SPACE] space %d %s type %d pos %.0f %.0f %.0f flag %04x links%s\n", id, Name(id),
            m->type, m->pos.x, m->pos.y, m->pos.z, m->flag, links);
    }
}

/* ---- Moving players ---- */

static void PlayerPlace(int p, s16 id)
{
    HuVecF pos;

    GwPlayer[p].masuId = id;
    GwPlayer[p].masuIdNext = id;
    mbMasuPosGet(id, &pos);
    mbPlayerPosSetV(p, &pos);
}

extern void mbev_StarMasu(int playerNo);
static s16 starMasu; /* the Star's (or Ztar's) space */

/* A player an event put on the Star's (or Ztar's) space is offered it, as if they had walked past:
 * otherwise they would walk off it next turn without the offer. */
static void StarLandCheck(int p, s16 id)
{
    if (id == starMasu && mbMasuTypeGet(id) == 7) {
        OSReport("[SPACE] player %d was put on the %s space: offered it\n", p, nightF ? "Ztar" : "Star");
        mbev_StarMasu(p);
    }
}

/* An event moves the player along the board to id (a straight slide), and they stay there. */
static void PlayerSlide(int p, s16 id, int time)
{
    mbPlayerMasuMoveSpeed(p, id, (s16)time, TRUE);
    PlayerPlace(p, id);
    mbPlayerMotIdleSet(p);
    StarLandCheck(p, id);
}

static void FaceCamera(int p)
{
    mbPlayerMotIdleSet(p);
    mbPlayerRotateStart(p, 0, 15);
    while (!mbPlayerRotateCheck(p)) {
        HuPrcVSleep();
    }
}

static void OrbLose(int p)
{
    int n = mbPlayerCapsuleNumGet(p);

    if (n <= 0) {
        /* Decided 2026-12-18: nothing happens (MP5's Bowser Capsule may come later; ENGINE_NOTES.md). */
        OSReport("[SPACE] hail: player %d has no orb to lose: nothing happens\n", p);
        return;
    }
    mbPlayerCapsuleRemove(p, mbRandMod(n));
    OSReport("[SPACE] hail: player %d loses an orb (%d left)\n", p, mbPlayerCapsuleNumGet(p));
}

static void OrbGain(int p)
{
    int capsuleNo = mbCapMasuNextGet(p);

    OSReport("[SPACE] crystal hail: player %d gets orb %d\n", p, capsuleNo);
    Mp4OrbGive(p, capsuleNo);
}

/* ---- Rainbow Road (row 2): night only, a lane each way ----
 * Every lane is a road of its own from end[0] to end[1], so its links only lead on, as MP6's walking
 * and searches want. The lane that would take the player whose turn it is straight back where they
 * came from is shut while they stand where they got off. */

static void BaseLinksSave(void)
{
    int num = mbMasuRawNumGet();
    int id, k;

    for (id = 1; id <= num && id < SPACE_CAP; id++) {
        MASU *m = mbMasuGet(id);
        int n = 0;

        for (k = 0; k < m->linkNum && k < MASU_LINK_MAX; k++) {
            if (!OnRoad((s16)m->linkTbl[k])) {
                baseLink[id][n++] = m->linkTbl[k];
            }
        }
        baseLinkNum[id] = (u8)n;
    }
}

static void LinkAdd(s16 id, s16 to)
{
    MASU *m = mbMasuGet(id);

    if (m->linkNum < MASU_LINK_MAX) {
        m->linkTbl[m->linkNum++] = (u16)to;
    }
}

/* Every link that touches the road, rebuilt: area spaces get their own links back, and at night
 * each lane is joined to the board (ends as they meet it now). */
static void RoadLinksApply(void)
{
    int num = mbMasuRawNumGet();
    int id, c, i;

    for (id = 1; id <= num && id < SPACE_CAP; id++) {
        MASU *m = mbMasuGet(id);

        if (OnRoad((s16)id)) {
            m->linkNum = 0;
            continue;
        }
        m->linkNum = baseLinkNum[id];
        for (i = 0; i < baseLinkNum[id]; i++) {
            m->linkTbl[i] = baseLink[id][i];
        }
    }
    if (!nightF) {
        return;
    }
    for (c = 0; c < sd.crossNum; c++) {
        CROSSING *x = &sd.cross[c];
        s16 e0 = RoadEnd(c, 0), e1 = RoadEnd(c, 1);

        LinkAdd(e0, x->sp[0]);
        for (i = 0; i + 1 < x->num; i++) {
            LinkAdd(x->sp[i], x->sp[i + 1]);
        }
        LinkAdd(x->sp[x->num - 1], e1);
    }
}

/* The crossing and end a player got on at (crossing * 2 + end), or -1 off the road. A player put
 * on the road by something else (an orb's swap) counts as having got on at end 0. */
static int RoadEntryGet(int p)
{
    s16 cur = GwPlayer[p].masuId;
    int c = RoadCrossOf(cur);
    int v = save->roadEntry[p] - 1;

    if (c < 0) {
        save->roadEntry[p] = 0;
        return -1;
    }
    if (v < 0 || v / 2 != c) {
        OSReport("[SPACE] road: player %d is on %s with no way in known: counted from %s\n", p, Name(cur),
            Name(RoadEnd(c, 0)));
        v = c * 2;
        save->roadEntry[p] = (u8)(v + 1);
    }
    return v;
}

/* ---- Along a lane ---- */

/* The point of lane c a share u (0 to 1) of the way along, on a smooth curve through the sidecar's points. */
static void LaneAt(int c, float u, HuVecF *out)
{
    CROSSING *x = &sd.cross[c];
    float f = (u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u) * (x->pathNum - 1);
    int i = (int)f, k;
    float v[3], t;

    if (i > x->pathNum - 2) {
        i = x->pathNum - 2;
    }
    t = f - i;
    for (k = 0; k < 3; k++) {
        float b = x->path[i][k], n = x->path[i + 1][k];
        float a = i > 0 ? x->path[i - 1][k] : 2.0f * b - n;
        float m = i + 2 < x->pathNum ? x->path[i + 2][k] : 2.0f * n - b;

        v[k] = b + 0.5f * t * (n - a + t * (2.0f * a - 5.0f * b + 4.0f * n - m + t * (3.0f * (b - n) + m - a)));
    }
    out->x = v[0];
    out->y = v[1];
    out->z = v[2];
}

static float LaneLength(int c, float from, float to)
{
    HuVecF a, b;
    float len = 0.0f;
    int i;

    LaneAt(c, from, &a);
    for (i = 1; i <= 16; i++) {
        LaneAt(c, from + (to - from) * i / 16.0f, &b);
        len += sqrtf((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y) + (b.z - a.z) * (b.z - a.z));
        a = b;
    }
    return len;
}

/* The step from one space to the next along the road (on to it, along it or off it), in w; FALSE for
 * any other step. */
static BOOL LaneStep(s16 from, s16 to, ROADWALK *w)
{
    int c = RoadCrossOf(OnRoad(from) ? from : to), i;
    CROSSING *x;

    w->lane = -1;
    if (c < 0 || sd.cross[c].pathNum == 0) {
        return FALSE;
    }
    x = &sd.cross[c];
    w->from = w->to = -1.0f;
    for (i = 0; i < x->num; i++) {
        if (x->sp[i] == from) w->from = x->at[i] / 1000.0f;
        if (x->sp[i] == to) w->to = x->at[i] / 1000.0f;
    }
    if (from == RoadEnd(c, 0)) w->from = 0.0f;
    if (to == RoadEnd(c, 1)) w->to = 1.0f;
    if (w->from < 0.0f || w->to <= w->from) {
        return FALSE;
    }
    w->lane = (s16)c;
    return TRUE;
}

#define LANE_WALK 17.0f    /* units a frame; a step between spaces of an area is 240 in 20 */
#define LANE_WALK_MIN 20
#define LANE_WALK_MAX 84   /* the longest stretches, round the loop, are run a little faster */
#define LANE_BOOST 36.0f

/* Runs player p along the lane, on the ribbon all the way, and leaves them on the space `to`. */
static void LaneRun(int p, const ROADWALK *w, s16 to, float speed)
{
    MBPLAYERWORK *work = mbPlayerWorkGet(p);
    float len = LaneLength(w->lane, w->from, w->to);
    int time = (int)(len / speed), full, t;
    HuVecF pos, next, off, end;

    time = time < LANE_WALK_MIN * LANE_WALK / speed ? (int)(LANE_WALK_MIN * LANE_WALK / speed) : time;
    time = time > LANE_WALK_MAX ? LANE_WALK_MAX : time;
    full = time;
    time = mp6_quick_play_scale_ticks(time);
    time = time < 1 ? 1 : time;
    mbPlayerPosGet(p, &off); /* from wherever they stand on the space they leave */
    LaneAt(w->lane, w->from, &pos);
    off.x -= pos.x;
    off.y -= pos.y;
    off.z -= pos.z;
    mbMasuPosGet(to, &end);
    mbPlayerMotionShiftSet(p, 3, 0.0f, 4.0f, (1 << 30) | (1 << 0));
    mbPlayerMotionSpeedSet(p, (speed > LANE_WALK ? 1.7f : 1.15f) * full / time);
    mbPlayerColSnapPlayerSet(p, FALSE); /* or MP6 puts them back on the space they leave, every frame */
    work->masuMoveF = TRUE;
    GwPlayer[p].moveF = TRUE;
    for (t = 1; t <= time && !mbExitCheck(); t++) {
        float u = (float)t / time, k = u < 0.4f ? 1.0f - u / 0.4f : 0.0f;

        LaneAt(w->lane, w->from + (w->to - w->from) * u, &pos);
        LaneAt(w->lane, w->from + (w->to - w->from) * u + 0.004f, &next);
        if (next.x != pos.x || next.z != pos.z) {
            mbPlayerRotYSet(p, 90.0f - atan2f(next.z - pos.z, next.x - pos.x) * (180.0f / 3.14159265f));
        }
        if (t == time) {
            pos = end;
        }
        mbPlayerPosSet(p, pos.x + off.x * k, pos.y + off.y * k, pos.z + off.z * k);
        work->_unk08 = time - t; /* frames left, for the orbs that go off on the way */
        HuPrcVSleep();
    }
    GwPlayer[p].moveF = FALSE;
    work->masuMoveF = FALSE;
    mbPlayerColSnapPlayerSet(p, TRUE); /* the caller makes `to` their space before the next frame */
}

/* mbPlayerMoveHookSet: one step of a turn, in place of MP6's straight walk. */
static void RoadWalk(int p)
{
    LaneRun(p, &roadWalk[p], GwPlayer[p].masuIdNext, LANE_WALK);
}

/* mp6CapHopPath: a Podoboo's or Bob-omb's hop to the next space follows the lane too. */
static int RoadHopPath(int p, float t, HuVecF *out)
{
    const ROADWALK *w = &roadWalk[p];

    if (!nightF || w->lane < 0 || roadStep[p][0] != GwPlayer[p].masuId || roadStep[p][1] != GwPlayer[p].masuIdNext) {
        return 0;
    }
    LaneAt(w->lane, w->from + (w->to - w->from) * t, out);
    if (!hopSaidF[p]) {
        hopSaidF[p] = TRUE;
        OSReport("[SPACE] road hop: player %d %s -> %s follows the lane\n", p, Name(roadStep[p][0]), Name(roadStep[p][1]));
        mp6_event_post("space.road", p, "hop");
    }
    return 1;
}

/* FXPATH for the Chain Chomp: the road d units on from the space player p stands on. FALSE past
 * the ends of the ribbon. */
static BOOL RoadAhead(int p, float d, HuVecF *out, float *yaw)
{
    s16 id = GwPlayer[p].masuId;
    int c = RoadCrossOf(id), i;
    HuVecF next;
    float u, len, edge;

    if (c < 0 || sd.cross[c].pathNum == 0) {
        mbMasuPosGet(id, out);
        out->x += d;
        *yaw = 90.0f;
        return TRUE;
    }
    for (i = 0; i < sd.cross[c].num - 1 && sd.cross[c].sp[i] != id; i++) {
    }
    len = LaneLength(c, 0.0f, 1.0f);
    edge = 190.0f / len;
    u = sd.cross[c].at[i] / 1000.0f + d / len;
    LaneAt(c, u, out);
    LaneAt(c, u + 0.004f, &next);
    *yaw = 90.0f - atan2f(next.z - out->z, next.x - out->x) * (180.0f / 3.14159265f);
    return u > edge && u < 1.0f - edge;
}

/* mbev_MasuMoveStartSet: before each step, with the space being walked to. */
static int SpaceMoveStart(int p, s16 id)
{
    s16 from;

    FxAmbientStart(sd.planet); /* back from a minigame in the middle of a round */
    if (!nightF || p < 0 || p >= GW_PLAYER_MAX) {
        return 0;
    }
    from = GwPlayer[p].masuId;
    if (OnRoad(id) && !OnRoad(from)) {
        int c = RoadCrossOf(id);

        save->roadEntry[p] = (u8)(1 + c * 2);
        OSReport("[SPACE] road: player %d gets on at %s, toward %s (station %s)\n", p, Name(from), Name(RoadEnd(c, 1)),
            save->turned ? "turned" : "as built");
        mp6_event_post("space.road", p, c < sd.crossNum / 2 ? "on-forward" : "on-reverse");
    } else if (!OnRoad(id) && OnRoad(from)) {
        save->roadEntry[p] = 0;
        OSReport("[SPACE] road: player %d gets off at %s (station %s)\n", p, Name(id), save->turned ? "turned" : "as built");
        mp6_event_post("space.road", p, "off");
    }
    /* An orb that goes off on the way (Podoboo, Bob-omb) has its own hop over to the next space. */
    hopSaidF[p] = FALSE;
    roadStep[p][0] = from;
    roadStep[p][1] = id;
    if (LaneStep(from, id, &roadWalk[p]) && mbPlayerWorkGet(p)->moveHook == NULL) {
        mbPlayerMoveHookSet(p, RoadWalk);
    }
    return 0;
}

static void RoadSpacesShow(BOOL showF)
{
    int i, k;

    for (i = 0; i < sd.roadNum; i++) {
        u32 attr = mbMasuMAttrGet(sd.road[i]);

        mbMasuMAttrSet(sd.road[i], showF ? (attr & ~MASU_MATTR_HIDE) : (attr | MASU_MATTR_HIDE));
    }
    for (i = 0; i < sd.crossNum; i++) { /* the discs lie on the banked road */
        CROSSING *x = &sd.cross[i];

        for (k = 0; k < x->num; k++) {
            mbMasuRotSet(x->sp[k], x->tilt[k][0] / 10.0f, 0.0f, x->tilt[k][1] / 10.0f);
        }
    }
    if (roadMdl >= 0) {
        mbObjDispSet(roadMdl, showF);
    }
}

/* By day the exits lose their links onto the road, and the road goes. Anyone still on it at dawn
 * is put back at the exit they got on at (players are placed from masuId after this hook); Lakitu's
 * fee and message come at the round's start (SpaceTurnStart). */
static void RoadDaySetup(void)
{
    int p;

    RoadLinksApply(); /* by day: no road links */
    mbMasuDispMAttrSet(MASU_MATTR_HIDE);
    RoadSpacesShow(FALSE);
    /* No type by day (the file's types come back with the next load): MP6 puts a floating orb over every
     * orb space, and its Tweester drops players on any blue or red space, hidden or not. */
    for (p = 0; p < sd.roadNum; p++) {
        mbMasuTypeSet(sd.road[p], 0);
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int ent = RoadEntryGet(p);

        lakituPending[p] = 0;
        if (ent >= 0) {
            s16 to = RoadEnd(ent / 2, ent % 2);

            OSReport("[SPACE] dawn: player %d on %s, Lakitu takes them back to %s (where they got on)\n", p,
                Name(GwPlayer[p].masuId), Name(to));
            GwPlayer[p].masuId = GwPlayer[p].masuIdNext = to;
            save->roadEntry[p] = 0;
            lakituPending[p] = 1;
        }
    }
    OSReport("[SPACE] day: %d crossings closed, Rainbow Road hidden\n", sd.crossNum);
    mp6_event_post("space.road", 0, "day");
}

/* mbev_TurnStartSet: each round's start. After a dawn, Lakitu's fee. */
static void SpaceTurnStart(void)
{
    static BOOL placeF;
    int p;

    FxAmbientStart(sd.planet);
    FxRoadTurnStart(nightF, sd.crossNum, LaneAt, roadMdl); /* nightfall and dawn */
    if (!coinsDoneF) { /* test lever: after the opening, which hands out the starting coins */
        const char *v = getenv("SPACE_TEST_COINS");

        coinsDoneF = TRUE;
        if (v != NULL) {
            for (p = 0; p < GW_PLAYER_MAX; p++) {
                mbPlayerCoinSet(p, atoi(v));
            }
            OSReport("[SPACE] test: every player has %d coins\n", atoi(v));
        }
        placeF = TRUE;
    }
    if (placeF && getenv("SPACE_TEST_PLACE") != NULL) {
        int id = atoi(getenv("SPACE_TEST_PLACE"));

        placeF = TestF("SPACE_TEST_PLACE_EVERY");
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            PlayerPlace(p, (s16)id);
        }
        OSReport("[SPACE] test: every player starts on space %d\n", id);
    }

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int fee;

        if (!lakituPending[p]) {
            continue;
        }
        lakituPending[p] = 0;
        fee = mbPlayerCoinGet(p) < LAKITU_FEE ? mbPlayerCoinGet(p) : LAKITU_FEE;
        /* The "Daytime!" picture is still frozen on the screen here; the round's first turn clears it.
         * So show the board for this, and freeze it again after. */
        mbPlayerDispSet(p, FALSE);
        mbCameraPlayerViewSetFast(p, MB_CAMERA_VIEW_WALK);
        mbCameraMoveWait();
        mbStatusDispForceSetAll(TRUE);
        mbWipeDissolveFadeIn();
        FxLakituDrop(p);
        Say("Dawn came while you were on\nRainbow Road! Lakitu fished\nyou out, for a fee.#");
        if (fee > 0) {
            mbCoinAddExec(p, -fee);
        }
        OSReport("[SPACE] Lakitu: player %d pays %d\n", p, fee);
        mp6_event_post("space.lakitu", p, "fee");
        mbWipeDissolveFadeOut();
    }
}

/* Rainbow Road Happening (DESIGN.md section 3, 2026-12-18): a random Mario Kart effect for the
 * player who landed. The amounts are proposals, tuned here. SPACE_TEST_ROAD=coins|orb|boost|chomp
 * forces one. */
#define ROAD_COINS 10 /* item box: coins */
#define ROAD_BOOST 3  /* mushroom: spaces forward along the road, on into the next area */
#define ROAD_CHOMP 5  /* Chain Chomp knock-off: Lakitu's fee, back to the exit they got on at */
enum { ROAD_FX_COINS, ROAD_FX_ORB, ROAD_FX_BOOST, ROAD_FX_CHOMP, ROAD_FX_NUM };
static const char *const roadFxName[ROAD_FX_NUM] = { "coins", "orb", "boost", "chomp" };

/* One step on in the direction a player is walking crossing c, got on at end e. */
static s16 RoadStepOn(int c, int e, s16 id)
{
    if (OnRoad(id)) {
        CROSSING *x = &sd.cross[c];
        int k;

        for (k = 0; k < x->num && x->sp[k] != id; k++) {
        }
        k += e == 0 ? 1 : -1;
        return (k >= 0 && k < x->num) ? x->sp[k] : RoadEnd(c, 1 - e);
    }
    if (id >= SPACE_CAP || baseLinkNum[id] == 0) {
        return 0;
    }
    id = (s16)baseLink[id][0]; /* off it: the area's way on */
    return IsArrow(id) ? (s16)baseLink[id][0] : id; /* an arrow space is no step */
}

static void RoadHappening(int playerNo, s16 masuId)
{
    const char *v = getenv("SPACE_TEST_ROAD");
    int ent = RoadEntryGet(playerNo);
    int fx = (int)mbRandMod(ROAD_FX_NUM); /* equal odds */
    int i;
    char text[160];

    if (v != NULL) {
        for (i = 0; i < ROAD_FX_NUM; i++) {
            if (strcmp(v, roadFxName[i]) == 0) {
                fx = i;
            }
        }
    }
    switch (fx) {
    case ROAD_FX_COINS:
        sprintf(text, "An item box!\nYou get %d coins!#", ROAD_COINS);
        Say(text);
        FxItemBox(playerNo);
        mbCoinAddExec(playerNo, ROAD_COINS);
        break;
    case ROAD_FX_ORB:
        Say("An item box!\nThere's an orb inside!#");
        FxItemBox(playerNo);
        OrbGain(playerNo);
        break;
    case ROAD_FX_BOOST: {
        s16 id = masuId;

        sprintf(text, "A Mushroom!\nBoost ahead %d spaces!#", ROAD_BOOST);
        Say(text);
        FxMushroom(playerNo);
        FxTrailStart(playerNo);
        for (i = 0; i < ROAD_BOOST && ent >= 0; i++) {
            s16 next = RoadStepOn(ent / 2, ent % 2, id);

            if (next <= 0) {
                break;
            }
            if (LaneStep(id, next, &roadWalk[playerNo])) { /* the way they're walking, on into the next area */
                LaneRun(playerNo, &roadWalk[playerNo], next, LANE_BOOST);
                mbPlayerColSnapPlayerSet(playerNo, FALSE); /* their space changes only at the end, in PlayerPlace */
            } else {
                mbPlayerMasuMoveSpeed(playerNo, next, 12, TRUE);
            }
            id = next;
        }
        FxStop();
        PlayerPlace(playerNo, id);
        mbPlayerColSnapPlayerSet(playerNo, TRUE);
        mbPlayerMotIdleSet(playerNo);
        if (!OnRoad(id) && ent >= 0) {
            save->roadEntry[playerNo] = 0;
        }
        StarLandCheck(playerNo, id);
        OSReport("[SPACE] road boost: player %d %s -> %s\n", playerNo, Name(masuId), Name(id));
        break;
    }
    case ROAD_FX_CHOMP: {
        int fee = mbPlayerCoinGet(playerNo) < ROAD_CHOMP ? mbPlayerCoinGet(playerNo) : ROAD_CHOMP;
        s16 exitId = ent >= 0 ? RoadEnd(ent / 2, ent % 2) : masuId; /* where they got on */

        sprintf(text, "A Chain Chomp rolls by and\nknocks you off the road!\nLakitu fishes you out: %d coins.#", fee);
        Say(text);
        FxChomp(playerNo, RoadAhead);
        mbWipeFadeOut();
        PlayerPlace(playerNo, exitId);
        save->roadEntry[playerNo] = 0;
        mbCameraPlayerViewSetFast(playerNo, MB_CAMERA_VIEW_WALK);
        mbCameraMoveWait();
        mbWipeFadeIn();
        FxLakituDrop(playerNo);
        if (fee > 0) {
            mbCoinAddExec(playerNo, -fee);
        }
        OSReport("[SPACE] road chomp: player %d pays %d, back to %s\n", playerNo, fee, Name(exitId));
        break;
    }
    }
    OSReport("[SPACE] road Happening at %s: player %d gets %s\n", Name(masuId), playerNo, roadFxName[fx]);
    mp6_event_post("space.weather", playerNo, roadFxName[fx]);
}

/* ---- Station model pose ---- */

static void StationIdAdd(s16 id)
{
    if (id > 0 && stationIdNum < STATION_MAX && !InList(stationId, stationIdNum, id)) {
        mbMasuPosGet(id, &stationPos[stationIdNum]);
        stationId[stationIdNum++] = id;
    }
}

/* Everything that turns with the station, as built: both rings, and the shop stands (Shop Path
 * Link spaces) hanging off them. The centre is the outer ring's. */
static void StationCollect(void)
{
    int i, k;

    stationIdNum = 0;
    for (i = 0; i < sd.outerNum; i++) {
        StationIdAdd(sd.outer[i]);
    }
    for (i = 0; i < sd.innerNum; i++) {
        StationIdAdd(sd.inner[i]);
    }
    StationIdAdd(sd.arrow[AREA_S]); /* they swap places with the turn */
    StationIdAdd(sd.arrowTurned);
    StationIdAdd(sd.travel[AREA_S]);
    for (i = 0; i < stationIdNum; i++) { /* grows as stands chain on */
        MASU *m = mbMasuGet(stationId[i]);

        for (k = 0; k < m->linkNum && k < MASU_LINK_MAX; k++) {
            if (mbMasuGet((s16)m->linkTbl[k])->flag & MASU_FLAG_SHOP_STAND) {
                StationIdAdd((s16)m->linkTbl[k]);
            }
        }
    }
    stationC[0] = stationC[1] = 0.0f;
    for (i = 0; i < sd.outerNum; i++) {
        stationC[0] += stationPos[i].x;
        stationC[1] += stationPos[i].z;
    }
    if (sd.outerNum > 0) {
        stationC[0] /= sd.outerNum;
        stationC[1] /= sd.outerNum;
    }
}

/* A point turned by deg about the station centre (rotation about Y as GX builds it). */
static void StationRotate(float deg, float x, float z, float *ox, float *oz)
{
    float r = deg * (3.14159265f / 180.0f);
    float c = cosf(r), s = sinf(r);
    float dx = x - stationC[0], dz = z - stationC[1];

    *ox = stationC[0] + dx * c + dz * s;
    *oz = stationC[1] - dx * s + dz * c;
}

/* The model's vertices are in board coordinates: a turn about the centre is the model's own
 * rotation plus a move that takes the turned origin back round the centre. */
static void StationPoseSet(float deg)
{
    float ox, oz;

    if (stationMdl < 0) {
        return;
    }
    StationRotate(deg, 0.0f, 0.0f, &ox, &oz);
    mbObjRotSet(stationMdl, 0.0f, deg, 0.0f);
    mbObjPosSet(stationMdl, ox, 0.0f, oz);
}

static BOOL hostsF; /* the Bob-ombs are out */

/* Where a Bob-omb or machine (x y z yaw) stands, turned deg with the station. */
static void TravelPlace(const s16 *at, float deg, HuVecF *pos, float *yaw)
{
    pos->x = at[0];
    pos->y = at[1];
    pos->z = at[2];
    if (deg != 0.0f) {
        StationRotate(deg, at[0], at[2], &pos->x, &pos->z);
    }
    *yaw = at[3] + deg;
}

/* The station's spaces turned deg from where they were built: the station turns as one piece, so
 * its spaces (and their orbs, types, ramps and links) go round with it. */
static void StationSpacesPose(float deg)
{
    int i;

    for (i = 0; i < stationIdNum; i++) {
        float x, z;

        StationRotate(deg, stationPos[i].x, stationPos[i].z, &x, &z);
        mbMasuPosSet(stationId[i], x, stationPos[i].y, z);
    }
    if (hostsF && sd.travel[AREA_S] > 0) {
        HuVecF pos;
        float yaw;

        TravelPlace(sd.host[AREA_S], deg, &pos, &yaw);
        FxHostPose(AREA_S, &pos, yaw);
    }
}

/* ---- Moving scenery ---- */

static void MoversRead(const char *text, const char *end)
{
    static s16 v[MOVER_MAX * MOVER_FIELDS];
    int n = JsonIdsKey(text, end, "movers", v, MOVER_MAX * MOVER_FIELDS) / MOVER_FIELDS;
    int i, k;

    moverNum = 0;
    for (i = 0; i < n; i++) {
        s16 *f = &v[i * MOVER_FIELDS];
        MOVER *m = &mover[moverNum];

        for (k = 0; k < MOVER_FIELDS; k++) {
            f[k]--; /* JsonIds counts from 1 */
        }
        if (f[0] < 0 || f[0] >= ctx.modelNum) {
            OSReport("[SPACE] mover %d: no model %d\n", i, f[0]);
            continue;
        }
        m->model = f[0];
        m->x = f[1];
        m->y = f[2];
        m->z = f[3];
        m->yaw = f[4];
        m->bob = f[5];
        m->bobTicks = f[6];
        m->phase = f[7];
        m->spinAxis = f[8];
        m->spinTicks = f[9];
        moverNum++;
    }
}

static void MoversPose(void)
{
    int i;

    for (i = 0; i < moverNum; i++) {
        const MOVER *m = &mover[i];
        s16 mdl = ctx.modelMdl[m->model];
        float lift = 0.0f, spin = 0.0f;

        if (i == moverHeld) {
            continue;
        }
        if (m->bobTicks > 0) {
            float turn = (float)(moverTick % (u32)m->bobTicks) / m->bobTicks + m->phase / 360.0f;

            lift = m->bob * sinf(turn * 2.0f * 3.14159265f);
        }
        if (m->spinTicks > 0) {
            spin = 360.0f * (float)(moverTick % (u32)m->spinTicks) / m->spinTicks;
        }
        mbObjPosSet(mdl, m->x, m->y + lift, m->z);
        mbObjRotSet(mdl, m->spinAxis == 1 ? spin : 0.0f, m->yaw + (m->spinAxis == 2 ? spin : 0.0f), 0.0f);
    }
}

static void MoversExec(OMOBJ *obj)
{
    (void)obj;
    if (activeF) {
        moverTick++;
        MoversPose();
    }
}

/* The UFO waiting at an area's shuttle stop: the bobbing mover nearest to it, as built. */
static int UfoAt(int area)
{
    HuVecF pos;
    float bestD = 1.0e12f;
    int i, best = -1;

    mbMasuPosGet(sd.stop[area], &pos);
    for (i = 0; i < stationIdNum; i++) {
        if (stationId[i] == sd.stop[area]) {
            pos = stationPos[i];
        }
    }
    for (i = 0; i < moverNum; i++) {
        float dx = mover[i].x - pos.x, dz = mover[i].z - pos.z;

        if (mover[i].bob > 0 && mover[i].spinTicks == 0 && dx * dx + dz * dz < bestD) {
            bestD = dx * dx + dz * dz;
            best = i;
        }
    }
    return best;
}

static void MoversCreate(void)
{
    moverHeld = -1;
    if (moverNum == 0) {
        return;
    }
    MoversPose(); /* in place from the first frame */
    omAddObjEx(mbObjMan, 0x100, 0, 0, -1, MoversExec);
    OSReport("[SPACE] %d pieces of moving scenery\n", moverNum);
}

/* ---- Star and Ztar (row 3) ---- */

static void ZtarSale(void);

int SpaceScriptStarActivate(void)
{
    int area;

    if (!activeF) {
        return 0;
    }
    starMasu = BoardStarListMasu(); /* the shared list (board.c); AreaOf keeps it from staying in an area */
    if (!save->starMoved && getenv("SPACE_TEST_STAR") != NULL) {
        starMasu = sd.spot[atoi(getenv("SPACE_TEST_STAR")) % sd.spotNum];
    }
    if (!nightF) {
        mbStarMasuNextSet(starMasu); /* the Star, sold by MP6's own Star event */
        mbStarMasuFuncSet(NULL);
    } else {
        /* The Ztar: MP6's Ztar model on the spot, but the space stays a Star space so walkers
         * stop there (mbev_MasuMove) and CPUs head for it; the sale is ZtarSale. It wears the
         * picture of MP6's own Ztar space (type 10). */
        mbZtarMasuNextSet(starMasu);
        mbMasuTypeSet(starMasu, 7);
        mbMasuMAttrSet(starMasu, mbMasuMAttrGet(starMasu) | MASU_MATTR_ZTAR);
        mbStarMasuFuncSet(ZtarSale);
    }
    area = AreaOf(starMasu);
    OSReport("[SPACE] %s at %s (space %d, %s)\n", nightF ? "Ztar" : "Star", Name(starMasu), starMasu,
        area >= 0 ? areaName[area] : "?");
    mp6_event_post("space.star", starMasu, nightF ? "ztar" : "star");
    return starMasu;
}

int SpaceScriptStarMove(void)
{
    int area = AreaOf(starMasu);

    if (starMasu > 0) {
        mbMasuTypeSet(starMasu, 1);
    }
    save->starMoved = TRUE;
    BoardStarListNext(); /* another area's spot */
    OSReport("[SPACE] Star bought: it leaves the %s\n", area >= 0 ? areaName[area] : "?");
    return SpaceScriptStarActivate();
}

/* ---- Station turn (row 5) ---- */

#define STATION_VIEW 4700.0f   /* camera distance that shows the whole station */
#define STATION_TORNADO 7.0f   /* 700 across the rim: the deck and its arms sit inside */
#define STATION_PITCH -16.0f   /* low, so the funnel shows under the deck */
#define STATION_LOOK 400.0f    /* look this far under the deck: the tornado comes up from below */

static void StationTurn(int viewer)
{
    s16 from[GW_PLAYER_MAX];
    float px[GW_PLAYER_MAX], pz[GW_PLAYER_MAX], py[GW_PLAYER_MAX];
    BOOL starOnF = OnStation(starMasu);
    float base = save->turned ? 180.0f : 0.0f;
    int p, t, n, ridersOuter = 0, ridersInner = 0;
    char ends[CROSS_MAX * 2 * 10 + 1];
    HuVecF centre, look;

    ends[0] = '\0';

    centre.x = stationC[0];
    centre.y = stationIdNum > 0 ? stationPos[0].y : 0.0f;
    centre.z = stationC[1];
    look = centre;
    look.y -= STATION_LOOK;
    FxViewSave();
    FxViewWide(&look, STATION_PITCH, STATION_VIEW, 24);
    FxTornadoStart(&centre, STATION_TORNADO);
    for (t = 1; t <= 16; t++) {
        FxTornadoPose(t / 16.0f);
        HuPrcVSleep();
    }

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        HuVecF pos;

        from[p] = OnStation(GwPlayer[p].masuId) ? GwPlayer[p].masuId : 0;
        ridersOuter += InList(sd.outer, sd.outerNum, from[p]);
        ridersInner += InList(sd.inner, sd.innerNum, from[p]);
        mbPlayerPosGet(p, &pos);
        px[p] = pos.x;
        py[p] = pos.y;
        pz[p] = pos.z;
    }
    for (t = 1; t <= 90; t++) {
        float w = t / 90.0f;
        float deg;

        w = w * w * (3.0f - 2.0f * w);
        deg = 180.0f * w;
        StationPoseSet(base + deg);
        StationSpacesPose(base + deg);
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (from[p] > 0) {
                float x, z;

                StationRotate(deg, px[p], pz[p], &x, &z);
                mbPlayerPosSet(p, x, py[p], z);
            }
        }
        if (starOnF) {
            mbStarMasuObjFollow(starMasu); /* the Star (or Ztar) rides along over its space */
        }
        HuPrcVSleep();
    }
    for (t = 16; t >= 0; t--) {
        FxTornadoPose(t / 16.0f);
        HuPrcVSleep();
    }
    FxTornadoEnd();
    save->turned ^= 1;
    StationSpacesPose(save->turned ? 180.0f : 0.0f);
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (from[p] > 0) {
            PlayerPlace(p, from[p]); /* same space, now somewhere else */
        }
    }
    if (starOnF) {
        mbStarMasuObjFollow(starMasu);
    }
    if (sd.shopNum > 0) {
        mbev_ShopPosRefresh();
    }
    RoadLinksApply(); /* the roads (at night) meet the station at new spaces */
    FxViewRestore(viewer);
    for (t = 0, n = 0; t < sd.crossNum; t++) {
        for (p = 0; p < 2; p++) {
            if (OnStation(sd.cross[t].end[p])) {
                n += sprintf(ends + n, " %s %s", p == 0 ? "out" : "in", Name(RoadEnd(t, p)));
            }
        }
    }
    OSReport("[SPACE] station turned (now %s): %d riders on the outer ring, %d on the hub; the road's lanes now "
             "meet it at%s%s\n",
        save->turned ? "turned" : "back", ridersOuter, ridersInner, ends, starOnF ? "; the Star rode along" : "");
    mp6_event_post("space.turn", save->turned, starOnF ? "star" : "-");
}
/* ---- Weather on Happening spaces (row 4): the player who landed only ---- */

static BOOL OddsBad(void)
{
    const char *v = getenv("SPACE_TEST_ODDS");

    if (v != NULL && v[0] == 'b') return TRUE;
    if (v != NULL && v[0] == 'g') return FALSE;
    return mbRandMod(3) != 0; /* 2 bad : 1 good */
}

static int SpaceHatena(int playerNo, s16 masuId)
{
    int area = AreaOf(masuId);
    int as = TestArea("SPACE_TEST_AS");

    if (area >= 0 && as >= 0 && as != AREA_A) { /* the sandstorm needs the airship's own spaces */
        area = as;
    }
    mbMoveNumDispSet(playerNo, FALSE);
    FaceCamera(playerNo);
    switch (area) {
    case AREA_S: { /* tornado: the whole station turns, everyone on it rides along */
        s16 exitId = StopGet(AREA_S);
        int before = mbMasuFind_IdStepGet(masuId, exitId);
        int after;

        Say("A tornado!\nThe whole station is\nspinning round!#");
        StationTurn(playerNo);
        after = mbMasuFind_IdStepGet(GwPlayer[playerNo].masuId, StopGet(AREA_S)); /* the stop moved */
        OSReport("[SPACE] weather station: player %d now %d steps from the exit (was %d)\n", playerNo,
            after, before);
        mp6_event_post("space.weather", playerNo, after < before ? "turn-good" : "turn-bad");
        break;
    }
    case AREA_R: { /* lightning */
        BOOL badF = OddsBad();

        Say(badF ? "Lightning strikes you!\nYou lose 5 coins.#" : "Golden lightning!\nYou get 5 coins!#");
        OSReport("[SPACE] lightning: player %d %+d\n", playerNo, badF ? -5 : 5);
        FxBolt(playerNo, !badF);
        mbCoinAddExec(playerNo, badF ? -5 : 5);
        mp6_event_post("space.weather", playerNo, badF ? "lightning-bad" : "lightning-good");
        break;
    }
    case AREA_A: { /* sandstorm: blown 3 spaces toward the tail */
        int k = ListIndex(sd.area[AREA_A], sd.areaNum[AREA_A], masuId);
        int n = sd.areaNum[AREA_A];
        int half = n / 2 + 1; /* layout v2: A1..A9 tail to bow; A10..A16 coming back */
        int j;
        s16 dest;

        /* Toward the tail (A1), never past it: outbound A2-A9 go back, inbound A10-A16 go on. */
        if (k < half) {
            j = k - 3 < 0 ? 0 : k - 3;
        } else {
            j = k + 3 >= n ? 0 : k + 3;
        }
        dest = sd.area[AREA_A][j];
        Say("A sandstorm!\nThe wind blows you along\nthe deck!#");
        {
            HuVecF to;

            mbMasuPosGet(dest, &to);
            FxSandStart(playerNo, NULL, &to, 420.0f);
        }
        FxWait(24);
        PlayerSlide(playerNo, dest, 45);
        FxStop();
        OSReport("[SPACE] sandstorm: player %d blown %s -> %s\n", playerNo, Name(masuId), Name(dest));
        mp6_event_post("space.weather", playerNo, k < half ? "sand-back" : "sand-ahead");
        break;
    }
    case AREA_M: { /* hail */
        BOOL badF = OddsBad();

        Say(badF ? "Hail pounds you!\nYou lose an orb.#" : "Crystal hail!\nYou get an orb!#");
        FxHailStart(playerNo, NULL, 260.0f, !badF);
        FxWait(55);
        if (badF) {
            FxHit(playerNo);
        } else {
            FxSparkle(playerNo);
        }
        FxStop();
        if (badF) {
            OrbLose(playerNo);
        } else {
            OrbGain(playerNo);
        }
        mp6_event_post("space.weather", playerNo, badF ? "hail-bad" : "hail-good");
        break;
    }
    default:
        if (OnRoad(masuId)) {
            RoadHappening(playerNo, masuId);
        }
        break;
    }
    mbCameraFocusPlayerSet(playerNo);
    mbCameraMoveWait();
    mbMoveNumDispSet(playerNo, TRUE);
    return TRUE;
}

/* ---- Ztar curses (row 6): everyone in the area but the buyer (user, 2027-01-01) ---- */

static int PlayersIn(int area, int except)
{
    int p, n = 0;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (p != except && AreaOf(GwPlayer[p].masuId) == area) {
            n++;
        }
    }
    return n;
}

#define CURSE_VIEW 4600.0f /* camera distance for a whole planet */
#define CANNON_MUZZLE 170.0f /* above the deck */

static void AreaCentre(int area, HuVecF *out)
{
    HuVecF pos;
    int i, n = sd.areaNum[area];

    out->x = out->y = out->z = 0.0f;
    for (i = 0; i < n; i++) {
        mbMasuPosGet(sd.area[area][i], &pos);
        out->x += pos.x / n;
        out->y += pos.y / n;
        out->z += pos.z / n;
    }
    if (area == AREA_S) {
        out->x = stationC[0];
        out->z = stationC[1];
    }
}

/* What the coins paid to the Ztar are worth, one by one (user, 2027-01-01). 5, its old price, still takes about 10 coins
 * or an orb. `power` is the coins paid after CursePower's roll. */
#define CURSE_COINS_MAX 20
#define ZTAR_COM_SPARE 20
#define CURSE_COINS(power) ((power) * 2)
#define CURSE_SPACES(power) (((power) + 1) / 2)
#define CURSE_ORBS(power) (((power) + 4) / 5)

/* The space before `at` on the path that a player can stand on, in the same area and ring if there is one; 0: none. Spaces
 * that are only passed (orb, shop, helper spaces) don't count, and some of those lead nowhere. */
static s16 SpaceBefore(s16 at, int area, BOOL innerF, int depth, int *like)
{
    s16 parents[10], to = 0;
    int i, n = mbMasuLinkParentGet(at, parents);

    *like = 0;
    for (i = 0; i < n; i++) {
        s16 id = parents[i];
        int k = 0;

        if (OnRoad(id)) {
            continue;
        }
        if (mbMasuDispCheck(id) || id == starMasu) {
            k = AreaOf(id) != area ? 0 : InList(sd.inner, sd.innerNum, id) == innerF ? 2 : 1;
        } else if (depth > 0) {
            id = SpaceBefore(id, area, innerF, depth - 1, &k);
        }
        if (k > *like) {
            *like = k;
            to = id;
        }
    }
    return to;
}

/* The space up to num spaces back on the path, in the same area; *moved: how many it is. On a loop, no farther than its far
 * side: beyond that every space back is one less to go. */
static s16 SpaceBack(s16 from, int num, int *moved)
{
    s16 path[64], at = from;
    int area = AreaOf(from), n = 0, like;

    while (n < 64) {
        s16 next = SpaceBefore(at, area, InList(sd.inner, sd.innerNum, at), 6, &like);

        if (next == 0) { /* the path starts here */
            break;
        }
        if (next == from) { /* once round: n + 1 spaces in all */
            n = (n + 1) / 2;
            break;
        }
        path[n++] = at = next;
    }
    *moved = num < n ? num : n;
    return *moved > 0 ? path[*moved - 1] : from;
}

static void CurseBack(int p, int area, int power)
{
    int moved;
    s16 from = GwPlayer[p].masuId, to = SpaceBack(from, CURSE_SPACES(power), &moved);

    PlayerPlace(p, to);
    OSReport("[SPACE] curse %s: player %d back %d of %d, %s -> %s\n", areaName[area], p, moved, CURSE_SPACES(power), Name(from),
        Name(to));
}

/* An area's bad weather, on everyone there but `buyer`; the camera ends up on `viewer`. power: the
 * Ztar's strength; 0 is a weather orb, which always does the same. */
static void WeatherExec(int buyer, int area, int viewer, const char *title, int power)
{
    int p;
    char text[160];
    u32 hitMask = 0; /* who the curse carries off */
    HuVecF centre, look;

    AreaCentre(area, &centre);
    look = centre;
    if (area == AREA_S) {
        look.y -= STATION_LOOK;
    }
    FxViewSave();
    FxViewWide(&look, area == AREA_S ? STATION_PITCH : -38.0f, area == AREA_S ? STATION_VIEW : CURSE_VIEW, 30);
    switch (area) {
    case AREA_S:
        if (power > 0) {
            sprintf(text, "%s\nA tornado blows rivals\nback up to %d space%s!#", title, CURSE_SPACES(power), CURSE_SPACES(power) == 1 ? "" : "s");
        } else {
            sprintf(text, "%s\nA tornado flings rivals\nonto the inner ring!#", title);
        }
        Say(text);
        FxTornadoStart(&centre, STATION_TORNADO);
        for (p = 1; p <= 20; p++) {
            FxTornadoPose(p / 20.0f);
            HuPrcVSleep();
        }
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_S) {
                hitMask |= 1 << p;
            }
        }
        FxLift(hitMask, 50);
        mbWipeFadeOut();
        FxTornadoEnd();
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (hitMask & (1 << p)) {
                /* The inner ring's last space (S16): 6 steps from the night road, either way round, where most
                 * of the station is nearer. S15 is one farther, but a Star spot (user, 2027-01-01). */
                s16 to = sd.inner[sd.innerNum - 1];

                if (power > 0) {
                    CurseBack(p, area, power);
                    continue;
                }
                PlayerPlace(p, to);
                OSReport("[SPACE] curse station: player %d flung to %s\n", p, Name(to));
            }
        }
        FxLiftEnd(hitMask);
        mbWipeFadeIn();
        break;
    case AREA_R:
        sprintf(text, "%s\nLightning strikes both lanes!\nRivals there lose %d coins.#", title, power > 0 ? CURSE_COINS(power) : 10);
        Say(text);
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_R) {
                int lose = power > 0 ? CURSE_COINS(power) : 10;

                OSReport("[SPACE] curse rings: player %d -%d\n", p, lose);
                mbCameraPlayerViewSet(p, MB_CAMERA_VIEW_WALK);
                mbCameraMoveWait();
                FxBolt(p, FALSE);
                mbCoinAddExec(p, -lose);
            }
        }
        break;
    case AREA_A:
        if (power > 0) {
            sprintf(text, "%s\nA sandstorm blows rivals\nback up to %d space%s!#", title, CURSE_SPACES(power), CURSE_SPACES(power) == 1 ? "" : "s");
        } else {
            sprintf(text, "%s\nA sandstorm blows rivals\nback to the tail!#", title);
        }
        Say(text);
        {
            HuVecF tail;

            mbMasuPosGet(sd.tail, &tail);
            FxSandStart(-1, &centre, &tail, 1000.0f);
        }
        FxWait(70);
        mbWipeFadeOut();
        FxStop();
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_A) {
                if (power > 0) {
                    CurseBack(p, area, power);
                    continue;
                }
                PlayerPlace(p, sd.tail);
                OSReport("[SPACE] curse airship: player %d to the tail\n", p);
            }
        }
        mbWipeFadeIn();
        break;
    case AREA_M:
        if (CURSE_ORBS(power) > 1) {
            sprintf(text, "%s\nHail pounds the moons!\nRivals there lose %d orbs.#", title, CURSE_ORBS(power));
        } else {
            sprintf(text, "%s\nHail pounds the moons!\nRivals there lose an orb.#", title);
        }
        Say(text);
        FxHailStart(-1, &centre, 1100.0f, FALSE);
        FxWait(70);
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_M) {
                int orbs = power > 0 ? CURSE_ORBS(power) : 1;

                FxHit(p);
                do {
                    OrbLose(p);
                } while (--orbs > 0 && mbPlayerCapsuleNumGet(p) > 0);
            }
        }
        FxStop();
        break;
    }
    FxViewRestore(viewer);
    mp6_event_post("space.curse", area, areaName[area]);
}

/* A little luck (user, 2027-01-01): up to a fifth more or less than was paid for, at least a coin's worth; never nothing. */
static int CursePower(int paid)
{
    int swing = (paid + 4) / 5, power = paid - swing + (int)mbRandMod(2 * swing + 1);

    return power < 1 ? 1 : power;
}

static void CurseExec(int buyer, int area, int paid)
{
    int power = CursePower(paid);

    OSReport("[SPACE] curse strength: %d for %d coins\n", power, paid);
    WeatherExec(buyer, area, buyer, "The Ztar's curse!", power);
}

/* CPU: the planet with the most rivals, never its own; -1 when no planet has a rival. */
static int CurseComPick(int buyer)
{
    int forced = TestArea("SPACE_TEST_CURSE");
    int own = AreaOf(GwPlayer[buyer].masuId);
    int best = -1, bestNum = 0, a;

    if (forced >= 0) {
        return forced;
    }
    for (a = 0; a < AREA_NUM; a++) {
        int n = PlayersIn(a, buyer);

        if (a != own && n > bestNum) {
            best = a;
            bestNum = n;
        }
    }
    return best;
}

/* A used Ztar leaves for another area's spot, as the Star does when bought. The spot is shared, so the
 * Star comes up there too at dawn. */
static void ZtarMove(void)
{
    int area = AreaOf(starMasu);

    mbZtarObjClose();
    mbMasuTypeSet(starMasu, 1);
    mbMasuMAttrSet(starMasu, mbMasuMAttrGet(starMasu) & ~MASU_MATTR_ZTAR);
    save->starMoved = TRUE;
    BoardStarListNext();
    OSReport("[SPACE] Ztar used: it leaves the %s\n", area >= 0 ? areaName[area] : "?");
    SpaceScriptStarActivate();
    mbCameraFocusMasuSet(starMasu);
    mbCameraMoveWait();
    Say("The Ztar has moved to\nanother planet!#");
}

/* mbStarMasuFuncSet at night: runs in place of MP6's Star sale. */
/* A CPU pays the old price or more, and keeps a Star's price when it has it. */
static int CurseComPay(int p)
{
    const char *v = getenv("SPACE_TEST_PAY");
    int coins = mbPlayerCoinGet(p), pay = 5 + (int)mbRandMod(11), spare = coins - ZTAR_COM_SPARE;

    if (v != NULL) {
        pay = atoi(v);
    } else if (pay > spare) {
        pay = spare > 5 ? spare : 5;
    }
    pay = pay > CURSE_COINS_MAX ? CURSE_COINS_MAX : pay;
    return pay > coins ? coins : pay;
}

static void ZtarSale(void)
{
    static const char *const rate[AREA_NUM] = {
        "A tornado! It blows rivals back\nabout 1 space for every 2 coins.#",
        "Lightning! It costs rivals\nabout 2 coins for each coin.#",
        "A sandstorm! It blows rivals back\nabout 1 space for every 2 coins.#",
        "Hail! It costs rivals about\nan orb for every 5 coins.#",
    };
    int p = GwSystem.turnPlayerNo, coins = mbPlayerCoinGet(p);
    int com = GwPlayer[p].comF ? CurseComPick(p) : -1;
    BOOL wantF = com >= 0 || (GwPlayer[p].comF && TestF("SPACE_TEST_EVENTS"));
    int area, paid;

    FaceCamera(p);
    mbCameraMoveWait();
    mp6_event_post("space.ztar", p, "offer");
    if (coins < (GwPlayer[p].comF ? 5 : 1)) {
        Say("The Ztar is out tonight.\nCome back with some coins\nto use its curse!#");
        return;
    }
    mbWinCreateChoice(2, Mes("The Ztar is out tonight!\nCurse an area? The more you\npay, the stronger the curse.\n{Yes___|No"), -1, 0);
    if (GwPlayer[p].comF) {
        if (wantF) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        Say("Maybe another night.#");
        return;
    }
    mbWinCreateChoice(2, Mes("Which area will you curse?\n{Station\n|Rings\n|Airship\n|Moons"), -1, 0);
    if (GwPlayer[p].comF) {
        mbComChoiceListDownSet(com >= 0 ? com : (int)mbRandMod(AREA_NUM));
    }
    mbWinTopWait();
    area = mbWinTopChoiceGet();
    if (area < 0 || area >= AREA_NUM) {
        area = 0;
    }
    if (GwPlayer[p].comF) {
        paid = CurseComPay(p);
    } else {
        Say(rate[area]);
        mp6_event_post("space.ztar", area, "coins");
        paid = BoardCoinAsk(p, coins < CURSE_COINS_MAX ? coins : CURSE_COINS_MAX);
        if (paid <= 0) {
            Say("Maybe another night.#");
            return;
        }
    }
    mbCoinAddExec(p, -paid);
    OSReport("[SPACE] Ztar: player %d curses the %s for %d coins\n", p, areaName[area], paid);
    mp6_event_post("space.ztar", area, "buy");
    CurseExec(p, area, paid);
    ZtarMove();
    mbCameraFocusPlayerSet(p);
    mbCameraMoveWait();
}

/* ---- Shuttle (row 7) ---- */

/* Coins a CPU keeps over the fare before it rides (SPACE_TEST_SHUTTLE_SPARE=n tries other values). */
static int ComShuttleSpare(void)
{
    const char *v = getenv("SPACE_TEST_SHUTTLE_SPARE");

    return v != NULL ? atoi(v) : COM_SHUTTLE_SPARE;
}

/* The ride to an area: more to where the Star is (user, 2027-01-01). */
static int ShuttleFare(int dest)
{
    return dest == AreaOf(starMasu) ? sd.priceShuttleStar : sd.priceShuttle;
}

/* As at a shop (user, 2027-01-01): a free yes or no, then the areas with their fares, the Star's in yellow.
 * What the player can't pay for is greyed out, and they can still back out. */
static void ShuttleOffer(int p, int area)
{
    int starArea = AreaOf(starMasu);
    /* pacing (user, 2026-12-19): ride whenever the Star is in another area and the fare is there */
    BOOL comWantsF = starArea >= 0 && starArea != area && mbPlayerCoinGet(p) >= ShuttleFare(starArea) + ComShuttleSpare();
    char text[240];
    int dests[AREA_NUM - 1], n = 0, a, choice, dest;
    int len;

    if (TestF("SPACE_TEST_EVENTS")) {
        comWantsF = TRUE;
    }
    mp6_event_post("space.shuttle", p, "offer");
    mbMoveNumDispSet(p, FALSE);
    FaceCamera(p);
    mbWinCreateChoice(2, Mes("The shuttle is boarding!\nRide to another area?\n{Yes___|No"), -1, 0);
    if (GwPlayer[p].comF) {
        if (comWantsF) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        mbMoveNumDispSet(p, TRUE);
        return;
    }
    len = sprintf(text, "Where to?");
    for (a = 0; a < AREA_NUM; a++) {
        if (a != area) {
            len += sprintf(text + len, a == starArea ? "\n%s" TEXT_YELLOW "%s - %d coins" TEXT_PLAIN : "\n%s%s - %d coins",
                n == 0 ? "{" : "|", areaName[a], ShuttleFare(a));
            dests[n++] = a;
        }
    }
    sprintf(text + len, "\n|Never mind");
    mbWinCreateChoice(2, Mes(text), -1, 0);
    for (a = 0; a < n; a++) {
        if (mbPlayerCoinGet(p) < ShuttleFare(dests[a])) {
            mbWinTopChoiceDisable(a);
        }
    }
    mp6_event_post("space.shuttle", starArea, "fares");
    if (GwPlayer[p].comF) {
        int want = (int)mbRandMod(n);

        while (mbPlayerCoinGet(p) < ShuttleFare(dests[want])) { /* the dearer one; another is in reach */
            want = (want + 1) % n;
        }
        for (a = 0; a < n; a++) {
            if (dests[a] == starArea && mbPlayerCoinGet(p) >= ShuttleFare(starArea)) {
                want = a;
            }
        }
        mbComChoiceListDownSet(want);
    }
    mbWinTopWait();
    choice = mbWinTopChoiceGet();
    if (choice < 0 || choice >= n) {
        mbMoveNumDispSet(p, TRUE);
        return;
    }
    dest = dests[choice];
    OSReport("[SPACE] shuttle: player %d pays %d of %d coins\n", p, ShuttleFare(dest), mbPlayerCoinGet(p));
    mbCoinAddExec(p, -ShuttleFare(dest));
    Say("All aboard!#");
    moverHeld = UfoAt(area);
    if (moverHeld >= 0) {
        FxShuttleBoard(p, ctx.modelMdl[mover[moverHeld].model]);
    }
    mbWipeFadeOut();
    PlayerPlace(p, StopGet(dest));
    save->rode |= 1 << p; /* the way on from here is the other area's arrow */
    mbCameraPlayerViewSetFast(p, MB_CAMERA_VIEW_WALK);
    mbWipeFadeIn();
    if (moverHeld >= 0) {
        FxShuttleLand(p, ctx.modelMdl[mover[moverHeld].model]);
        moverHeld = -1; /* back to its own stop */
    }
    StarLandCheck(p, StopGet(dest));
    OSReport("[SPACE] shuttle: player %d rides from the %s to the %s\n", p, areaName[area], areaName[dest]);
    mp6_event_post("space.shuttle", dest, "ride");
    mbMoveNumDispSet(p, TRUE);
}

static void HostsCreate(void)
{
    int a;

    for (a = 0; a < AREA_NUM; a++) {
        HuVecF pos;
        float yaw;

        if (sd.travel[a] > 0) {
            TravelPlace(sd.host[a], a == AREA_S && save->turned ? 180.0f : 0.0f, &pos, &yaw);
            FxHostCreate(a, &pos, yaw);
        }
    }
    hostsF = TRUE;
}

/* ---- Other ways to travel (user, 2027-01-01), each run by a Bob-omb and offered in passing, day and night ----
 * The station's teleporter and the airship's cannon, after Wario's Battle Canyon: a target runs through the
 * spaces of all the other areas until the player stops it. The more they pay, the slower it runs. The rings' asteroid and the
 * moons' ice meteor are free, and land the player on any space of any other area. The walk then goes on. */

#define AIM_TIME 900 /* then it goes off by itself, or after a round and a half if that is longer */
#define AIM_VIEW 9500.0f /* the whole board, and how far its middle is moved up on the screen */
#define AIM_DOWN 420.0f
#define AIM_PITCH -50.0f
#define AIM_CLOSE 2600.0f /* the space it stopped on */
#define AIM_SIZE 1.7f
#define AIM_HELP_X 236 /* between the station and the rings */
#define AIM_HELP_Y 10
#define AIM_COINS_MAX 50
#define COM_STAR_COINS 20 /* what a CPU keeps for the Star it aims at */
#define COM_AIM_COINS 5   /* the least a CPU pays for a shot, and the most */
#define COM_AIM_COINS_MAX 20

/* Ticks the target stays on a space, for what was paid: aim_ticks in the board's settings file gives them for 1, 20 and
 * 50 coins, with a straight line between. At 5 it only just grows to its full size (space_fx.c). */
static int AimTicks(int coins)
{
    static const int own[3] = { 5, 24, 38 };
    const int *t = ctx.info->aimTicks[0] > 0 ? ctx.info->aimTicks : own;

    return coins <= 20 ? t[0] + (coins - 1) * (t[1] - t[0]) / 19 : t[1] + (coins - 20) * (t[2] - t[1]) / 30;
}

static const char *const travelName[AREA_NUM] = { "teleporter", "asteroid", "cannon", "ice meteor" };

/* How many spaces a CPU's shot is off: a better player and a slower target miss less. */
static int ComAimMiss(int p, int coins)
{
    if ((int)mbRandMod(100) < 3 * AimTicks(coins) / 2 + 10 * GwPlayer[p].comDif) {
        return 0;
    }
    return (1 + (int)mbRandMod(3)) * (mbRandMod(2) ? 1 : -1);
}

#define AIM_CLUMP_MIN 3 /* spaces in a row in one area */
#define AIM_CLUMP_MAX 6
#define AIM_ROUTE_MAX ((AREA_NUM - 1) * AREA_SPACE_MAX)

/* Where a flight can end: not on an orb or shop space, which a player only ever passes (user, 2027-01-01). The Star's space
 * is one of those too, but whoever comes down there is offered the Star. Returns how many of the area's spaces it is. */
static int LandList(int area, s16 *out)
{
    int i, n = 0;

    for (i = 0; i < sd.areaNum[area]; i++) {
        s16 id = sd.area[area][i];

        if (mbMasuDispCheck(id) || id == starMasu) {
            out[n++] = id;
        }
    }
    return n;
}

/* A round of the target: every space of every other area once, in clumps (user, 2027-01-01). A clump is a few neighbours
 * in walking order, so the player can see the next one coming; the clumps are cut and shuffled anew each round, and two in
 * a row are never in the same area. from: the area the last round ended in, or -1. Returns how many spaces. */
static int AimRoute(s16 *route, int area, int from)
{
    struct { u8 area, first, num; } clump[AIM_ROUTE_MAX], c;
    s16 land[AREA_NUM][AREA_SPACE_MAX];
    int landNum[AREA_NUM], start[AREA_NUM], num = 0, n = 0, a, i, k, tries;

    for (a = 0; a < AREA_NUM; a++) {
        int left = landNum[a] = a == area ? 0 : LandList(a, land[a]);

        start[a] = left > 0 ? (int)mbRandMod(left) : 0;
        for (i = 0; left > 0; i += k, left -= k) {
            k = AIM_CLUMP_MIN + (int)mbRandMod(AIM_CLUMP_MAX - AIM_CLUMP_MIN + 1);
            if (left - k < AIM_CLUMP_MIN) { /* no scrap at the end */
                k = left <= AIM_CLUMP_MAX ? left : left - AIM_CLUMP_MIN;
            }
            clump[num].area = (u8)a;
            clump[num].first = (u8)i;
            clump[num++].num = (u8)k;
        }
    }
    for (tries = 0; tries < 200; tries++) {
        BOOL sameF = FALSE;

        for (i = num - 1; i > 0; i--) {
            k = (int)mbRandMod(i + 1);
            c = clump[i];
            clump[i] = clump[k];
            clump[k] = c;
        }
        for (i = 0; i < num; i++) {
            sameF |= clump[i].area == (i > 0 ? clump[i - 1].area : from);
        }
        if (!sameF) {
            break;
        }
    }
    for (i = 0; i < num; i++) {
        a = clump[i].area;
        for (k = 0; k < clump[i].num; k++) {
            route[n++] = land[a][(start[a] + clump[i].first + k) % landNum[a]];
        }
    }
    return n;
}

/* The target runs through every other area until the player presses A: where it stops is where they go, so the area is a
 * matter of timing too (user, 2027-01-01). The whole board is in view, then the camera closes in on the space. */
static s16 AimRun(int p, int area, int coins)
{
    s16 route[AIM_ROUTE_MAX];
    int n = AimRoute(route, area, -1), ticks = AimTicks(coins), at = -1, t, want = -1, last, help = -1;
    HuVecF pos = { 0.0f, 0.0f, AIM_DOWN };

    if (GwPlayer[p].comF) { /* lets it run a little, so nobody waits for a whole round */
        want = ListIndex(route, n, starMasu);
        want = want < 0 ? (int)mbRandMod(n) : (want + ComAimMiss(p, coins) + n) % n;
        at = (want + n - 5 - (int)mbRandMod(5)) % n;
    }
    last = n * ticks * 3 / 2; /* every space has had its turn */
    last = last < AIM_TIME ? AIM_TIME : last;
    mbStatusDispSetAll(FALSE); /* the areas are in the corners */
    FxViewSave();
    FxViewWide(&pos, AIM_PITCH, AIM_VIEW, 30);
    FxWait(20);
    if (!GwPlayer[p].comF) {
        help = mbWinCreateHelp(Mes(area == AREA_S ? TEXT_BUTTON_A " Beam!" : TEXT_BUTTON_A " Fire!"));
        mbWinPosSet(help, AIM_HELP_X, AIM_HELP_Y);
    }
    for (t = 0; t < last; t++) {
        if (t % ticks == 0) {
            if (++at >= n) {
                if (!GwPlayer[p].comF) {
                    n = AimRoute(route, area, AreaOf(route[n - 1]));
                }
                at = 0;
            }
            mbMasuPosGet(route[at], &pos);
            FxTargetShow(route[at], AIM_SIZE);
        }
        HuPrcVSleep();
        if (GwPlayer[p].comF ? at == want : t >= 10 && (HuPadBtnDown[GwPlayer[p].padNo] & PAD_BUTTON_A) != 0) {
            break;
        }
    }
    FxTargetLock();
    if (help >= 0) {
        mbWinKill(help);
    }
    FxWait(24);
    FxViewWide(&pos, AIM_PITCH, AIM_CLOSE, 30);
    FxWait(30);
    FxTargetHide();
    FxViewRestore(p);
    mbStatusDispSetAll(TRUE);
    return route[at];
}

/* How many coins, any number. 0: the player backed out. */
static int AimAsk(int p, int area, int comCoins)
{
    int most = mbPlayerCoinGet(p);

    mp6_event_post("space.travel", p, "coins");
    if (GwPlayer[p].comF) {
        return comCoins;
    }
    Say(area == AREA_S ? "Ooh, lovely! How about a tip?\nThe beam gets awfully jumpy\non an empty meter.#"
                       : "Aye aye! How about a tip?\nMe aim's a lot steadier\nwhen me pockets are full.#");
    return BoardCoinAsk(p, most < AIM_COINS_MAX ? most : AIM_COINS_MAX);
}

static void TravelOffer(int p, int area)
{
    static const char *const offer[AREA_NUM] = {
        "Bzzt! She's all warmed up!\nCare to be beamed off\nsomewhere far, far away?\n{Yes___|No",
        "Psst! See that big rock up there?\nOne whistle and down it comes.\nFancy a free trip?\n{Yes___|No",
        "Ahoy! The cannon's loaded,\nand my fuse is getting itchy!\nNeed a lift?\n{Yes___|No",
        "Brrr! There's a chunk of ice\nup there with your name on it.\nFancy a free trip?\n{Yes___|No",
    };
    BOOL aimF = area == AREA_S || area == AREA_A;
    int starArea = AreaOf(starMasu), coins = mbPlayerCoinGet(p), paid = 0, dest = area, com;
    float deg = area == AREA_S && save->turned ? 180.0f : 0.0f, yaw;
    HuVecF spot;
    s16 to;

    if (aimF && coins < 1) {
        return;
    }
    /* A CPU goes, by day or night, to the area the Star (or Ztar: the Star is there at dawn) is in, with the Star's price
     * left over after the shot. */
    com = coins - COM_STAR_COINS;
    com = com > COM_AIM_COINS_MAX ? COM_AIM_COINS_MAX : com;
    if (starArea < 0 || starArea == area || com < (aimF ? COM_AIM_COINS : 0)) {
        com = -1;
    }
    if (TestF("SPACE_TEST_EVENTS") && com < 0) {
        com = aimF ? 1 : 0;
    }
    mp6_event_post("space.travel", p, "offer");
    mbMoveNumDispSet(p, FALSE);
    FaceCamera(p);
    FxHostAct(area);
    mbWinCreateChoice(2, Mes(offer[area]), -1, 0);
    if (GwPlayer[p].comF) {
        if (com >= 0) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0 || (aimF && (paid = AimAsk(p, area, com)) <= 0)) {
        mbMoveNumDispSet(p, TRUE);
        return;
    }
    if (aimF) {
        mbCoinAddExec(p, -paid);
        to = AimRun(p, area, paid);
        dest = AreaOf(to);
    } else {
        do {
            dest = (int)mbRandMod(AREA_NUM);
        } while (dest == area);
        {
            s16 land[AREA_SPACE_MAX];
            int n = LandList(dest, land);

            to = land[mbRandMod(n)];
        }
    }
    OSReport("[SPACE] %s: player %d, %d coins, lands on %s (Star at %s)\n", travelName[area], p,
        paid, Name(to), Name(starMasu));
    FxHostAct(area);
    TravelPlace(sd.machine[area], deg, &spot, &yaw);
    if (area == AREA_S) {
        FxTeleportOut(p, &spot);
    } else if (area == AREA_A) {
        spot.y += CANNON_MUZZLE;
        FxCannonOut(p, &spot, yaw + 180.0f);
    } else {
        FxMeteorOut(p, &spot, area == AREA_M);
    }
    mbWipeFadeOut();
    PlayerPlace(p, to);
    mbCameraPlayerViewSetFast(p, MB_CAMERA_VIEW_WALK);
    mbWipeFadeIn();
    if (area == AREA_S) {
        FxTeleportIn(p);
    } else {
        FxFallIn(p);
    }
    if (aimF && to == starMasu) {FxPerfect(p);}
    mp6_event_post("space.travel", dest, "land");
    StarLandCheck(p, to);
    mbMoveNumDispSet(p, TRUE);
}

/* ---- The terraformer and the weather orbs (user, 2027-01-01) ----
 * Three orbs that set off an area's bad weather (the Ztar's curses, day or night): one used from the hand on an area of
 * your choice, one laid on a space for whoever lands there, one for whoever passes. The owner is never hit. They live in
 * empty slots of MP6's orb table, so the orb menu, throwing, the spaces and the save treat them like any other. */
extern void mbCapCustomSet(int capsuleNo, int likeNo, int file, u32 nameMes, u32 descMes, int cost); /* board/capsule.c */
extern void mbCapCustomChanceSet(int (*hook)(int capsuleNo, int playerNo));
extern void mbev_CapCustomSet(int capsuleNo, void (*exec)(void), BOOL selfF); /* board/capevent.c */
extern void mbev_CapCustomGet(int *playerNo, int *ownerNo);
extern int mbev_ShopSell(int playerNo, const int *capsuleNo, const int *cost, int num, int comPick); /* board/shopevent.c */

#define WORB_NUM 3
#define WORB_FILE DATANUM(0xc0000, 22)
#define COM_TERRA_SPARE 5 /* what a CPU keeps when it buys an orb: at 20 none ever bought, in two 20-round games */

static const struct {
    s16 no, like; /* its slot; the orb it behaves like: Mushroom, Goomba, Podoboo */
    int cost;
    const char *name, *desc; /* MP6 puts "Orb" after the name itself */
} worb[WORB_NUM] = {
    { 9, 0, 15, "Weather", "Sends a storm to any area.\nIt hits everyone there but you." },
    { 18, 11, 5, "Storm Trap", "Whoever lands on it brings\na storm to that area." },
    { 26, 20, 10, "Storm Gate", "Whoever passes it brings\na storm to that area." },
};
static char worbText[WORB_NUM][2][160]; /* the game keeps pointers to these */

/* The area with the most rivals of p, its own included; -1 when there is none. */
static int WeatherComPick(int p)
{
    int best = -1, bestNum = 0, a;

    for (a = 0; a < AREA_NUM; a++) {
        int n = PlayersIn(a, p);

        if (n > bestNum) {
            best = a;
            bestNum = n;
        }
    }
    return best;
}

static int WeatherComChance(int no, int p)
{
    int a = WeatherComPick(p);

    if (no != worb[0].no) {
        return 50;
    }
    return a < 0 ? 0 : PlayersIn(a, p) >= 2 ? 80 : 30;
}

/* The Weather Orb, from the hand. */
static void WeatherOrbUse(void)
{
    int p, owner, area, com;

    mbev_CapCustomGet(&p, &owner);
    com = WeatherComPick(p);
    mbWinCreateChoice(2, Mes("Where should the storm hit?\n{Station\n|Rings\n|Airship\n|Moons"), -1, 0);
    if (GwPlayer[p].comF) {
        mbComChoiceListDownSet(com >= 0 ? com : (int)mbRandMod(AREA_NUM));
    }
    mbWinTopWait();
    area = mbWinTopChoiceGet();
    if (area < 0 || area >= AREA_NUM) {
        area = com >= 0 ? com : 0;
    }
    OSReport("[SPACE] weather orb: player %d picks the %s\n", p, areaName[area]);
    mbAudFXPlay(MSM_SE_BRD00_TUMUJI_POWER_UP);
    WeatherExec(p, area, p, "A storm is brewing!", 0);
}

/* Somebody lands on a Storm Trap or passes a Storm Gate: that area's weather, for all there but the orb's owner. */
static void WeatherOrbSprung(void)
{
    int p, owner, area, cross;
    s16 id;

    mbev_CapCustomGet(&p, &owner);
    id = GwPlayer[p].masuId;
    area = AreaOf(id);
    if (area < 0 && (cross = RoadCrossOf(id)) >= 0) { /* on Rainbow Road: where that lane leads */
        area = AreaOf(RoadEnd(cross, 1));
    }
    if (area < 0) {
        area = (int)mbRandMod(AREA_NUM);
    }
    OSReport("[SPACE] storm orb of player %d: player %d sets it off at %s (%s)\n", owner, p, Name(id), areaName[area]);
    FaceCamera(p);
    mbAudFXPlay(MSM_SE_BRD00_TUMUJI_POWER_UP);
    WeatherExec(owner, area, p, "A storm trap springs!", 0);
}

/* Professor E. Gadd, who runs the shop (user, 2027-01-01): the game's own, as he comes to work in his Garage. */
#define DATA_GADD 0x100000
#define GADD_SCALE 1.0f
#define GADD_FACE 14 /* his picture in the message window; words beside one start with four fixed spaces */
#define GADD_IDLE 1
#define GADD_BUSY 5 /* shows off the machine beside him */
#define GADD_HAPPY 2 /* hops about, bent double */
extern int mbBGRead(int dataNum);
extern void mbBGReadWait(int readId);
static s16 gaddMdl = -1;

static void GaddMotion(int no)
{
    if (gaddMdl >= 0) {
        mbObjMotionShiftSet(gaddMdl, no, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

static void GaddCreate(void)
{
    int mot[6] = { DATA_GADD | 1, DATA_GADD | 2, DATA_GADD | 3, DATA_GADD | 4, DATA_GADD | 5, -1 };
    int read;

    gaddMdl = -1;
    if (sd.terra <= 0) {
        return;
    }
    read = mbBGRead(DATA_GADD);
    if (read != -1) {
        mbBGReadWait(read);
    }
    gaddMdl = mbObjCreate(DATA_GADD, mot, FALSE);
    HuDataDirClose(DATA_GADD);
    if (gaddMdl < 0) {
        return;
    }
    mbObjLayerSet(gaddMdl, 3);
    mbObjPosSet(gaddMdl, sd.gadd[0], sd.gadd[1], sd.gadd[2]);
    mbObjRotSet(gaddMdl, 0.0f, sd.gadd[3], 0.0f);
    mbObjScaleSet(gaddMdl, GADD_SCALE, GADD_SCALE, GADD_SCALE);
    mbObjMotionSet(gaddMdl, getenv("SPACE_TEST_GADD") != NULL ? atoi(getenv("SPACE_TEST_GADD")) : GADD_IDLE, HU3D_MOTATTR_LOOP);
}

static void WeatherOrbsSet(BOOL onF)
{
    char text[160];
    int i;

    for (i = 0; i < WORB_NUM; i++) {
        if (onF) {
            Mp4TextEncode(worbText[i][0], worb[i].name);
            sprintf(text, TEXT_YELLOW "%s Orb" TEXT_PLAIN "\n%s", worb[i].name, worb[i].desc);
            Mp4TextEncode(worbText[i][1], text);
            mbCapCustomSet(worb[i].no, worb[i].like, i < ctx.info->itemFileNum ? MOD_DATANUM(ctx.boardIndex, ctx.info->itemFile + i) : WORB_FILE, (u32)(uintptr_t)worbText[i][0],
                (u32)(uintptr_t)worbText[i][1], worb[i].cost);
            mbev_CapCustomSet(worb[i].no, i == 0 ? WeatherOrbUse : WeatherOrbSprung, i == 0);
        } else {
            mbCapCustomSet(worb[i].no, -1, 0, 0, 0, 0);
        }
    }
    mbCapCustomChanceSet(onF ? WeatherComChance : NULL);
}

/* The shop, in passing, day or night: a free yes or no, then MP6's own shop screen. Shut on the last turn, like MP6's. */
static void TerraOffer(int p)
{
    static const u8 shelf[WORB_NUM] = { 1, 2, 0 }; /* cheapest first */
    int no[WORB_NUM], cost[WORB_NUM], coins = mbPlayerCoinGet(p), i, want = -1;

    for (i = 0; i < WORB_NUM; i++) {
        no[i] = worb[shelf[i]].no;
        cost[i] = worb[shelf[i]].cost;
    }
    if (coins < cost[0] || GwSystem.turnNo >= GwSystem.turnMax) {
        return;
    }
    if (GwPlayer[p].comF && mbPlayerCapsuleNumGet(p) < mbPlayerCapsuleMaxGet()) {
        int first = (int)mbRandMod(WORB_NUM);

        for (i = 0; i < WORB_NUM && want < 0; i++) {
            int k = (first + i) % WORB_NUM;

            if (coins >= cost[k] + (TestF("SPACE_TEST_EVENTS") ? 0 : COM_TERRA_SPARE)) {
                want = k;
            }
        }
    }
    mp6_event_post("space.terra", p, "offer");
    mbMoveNumDispSet(p, FALSE);
    FaceCamera(p);
    mbAudFXPlay(MSM_SE_BRD00_SHOP_OPEN);
    GaddMotion(GADD_BUSY);
    mbWinCreateChoice(2, Mes("____Heh heh! My machines can\n____make any weather you like.\n____Want to see my storm orbs?\n____{Yes___|No"), GADD_FACE, 0);
    if (GwPlayer[p].comF) {
        if (want >= 0) {
            mbComChoiceLeftSet();
        } else {
            mbComChoiceRightSet();
        }
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 0) {
        mp6_event_post("space.terra", p, "orbs");
        i = mbev_ShopSell(p, no, cost, WORB_NUM, want);
        if (i >= 0) {
            OSReport("[SPACE] terraformer: player %d buys the %s for %d of %d coins\n", p,
                i < WORB_NUM ? worb[shelf[i]].name : "Mushroom", coins - mbPlayerCoinGet(p), coins);
            mp6_event_post("space.terra", p, "buy");
            GaddMotion(GADD_HAPPY);
            mbWinCreate(2, Mes("____Splendid! Do tell me\n____how it works out!#"), GADD_FACE);
            mbWinTopWait();
        }
    }
    GaddMotion(GADD_IDLE);
    mbMoveNumDispSet(p, TRUE);
}

/* mbev_MasuMoveEndSet: as a player arrives on a space (before its passing event and the next
 * junction). */
static int SpaceMoveEnd(int playerNo, s16 id)
{
    int a;
    BOOL rodeF = (save->rode >> playerNo) & 1;

    save->rode &= ~(1 << playerNo);
    if (InList(sd.shop, sd.shopNum, id) && mbMasuTypeGet(id) == 9) { /* test log: MP6's shop runs next */
        OSReport("[SPACE] shop: player %d at %s with %d coins, %d orbs\n", playerNo, Name(id),
            mbPlayerCoinGet(playerNo), mbPlayerCapsuleNumGet(playerNo));
        mp6_event_post("space.shop", playerNo, Name(id));
    }
    for (a = 0; a < AREA_NUM; a++) {
        if (id > 0 && sd.travel[a] == id) {
            TravelOffer(playerNo, a);
            return 0;
        }
    }
    BooStep(playerNo, id);
    if (id > 0 && sd.terra == id) {
        TerraOffer(playerNo);
        return 0;
    }
    if (nightF) {
        return 0;
    }
    for (a = 0; a < AREA_NUM; a++) {
        if (ArrowAt(a) == id) {
            OSReport("[SPACE] shuttle arrow: player %d passes %s with %d steps to go%s\n", playerNo, Name(id),
                GwPlayer[playerNo].moveNum, rodeF ? " (just rode here: no offer)" : "");
            if (!rodeF && mbPlayerCoinGet(playerNo) >= sd.priceShuttle) {
                ShuttleOffer(playerNo, a);
            }
            break;
        }
    }
    return 0;
}

/* ---- CPU at junctions (the station's ramps, the road's ends) ---- */

static int StepsMin(s16 from, const s16 *ids, int n)
{
    int best = 9999, i;

    for (i = 0; i < n; i++) {
        int len = mbMasuFind_IdStepGet(from, ids[i]);

        if (len < best) {
            best = len;
        }
    }
    return best;
}

/* mbBranchComStarHookSet: the Star (or Ztar) when it can be reached from here; else, by day, the
 * shuttle stop when the Star is in another area and they have the fare; else a shop when they
 * have coins and room for an orb; else either way at random. */
static int SpaceComBranch(int p, int linkNum, s16 *linkTbl, BOOL debugF)
{
    int len[MASU_LINK_MAX];
    int i, best = -1, bestLen = 9999;
    const char *why = "the Star";
    s16 goal[SHOP_MAX];
    int goalNum = 0;
    int area = AreaOf(GwPlayer[p].masuId);
    int starArea = AreaOf(starMasu);

    if (linkNum <= 0) {
        return 0;
    }
    for (i = 0; i < linkNum && i < MASU_LINK_MAX; i++) {
        len[i] = mbMasuFind_TypeStepGet2(linkTbl[i], 7, TRUE, TRUE);
        if (OnRoad(linkTbl[i]) && !OnRoad(GwPlayer[p].masuId) && TestF("SPACE_TEST_LANES")) {
            OSReport("[SPACE] CPU %d at %s takes %s (test: every lane)\n", p, Name(GwPlayer[p].masuId), Name(linkTbl[i]));
            return i;
        }
    }
    for (i = 0; i < linkNum && i < MASU_LINK_MAX; i++) {
        if (len[i] < bestLen) {
            best = i;
            bestLen = len[i];
        }
    }
    if (bestLen >= 9999) {
        best = -1;
        if (!nightF && area >= 0 && starArea >= 0 && starArea != area &&
            mbPlayerCoinGet(p) >= ShuttleFare(starArea) + ComShuttleSpare()) {
            goal[goalNum++] = ArrowAt(area);
            why = "the shuttle";
        } else if (sd.shopNum > 0 && mbPlayerCoinGet(p) >= COM_SHOP_COINS &&
                   mbPlayerCapsuleNumGet(p) < mbPlayerCapsuleMaxGet()) {
            for (i = 0; i < sd.shopNum && goalNum < SHOP_MAX; i++) {
                goal[goalNum++] = sd.shop[i];
            }
            why = "a shop";
        }
        for (i = 0; i < linkNum && i < MASU_LINK_MAX && goalNum > 0; i++) {
            int l = StepsMin(linkTbl[i], goal, goalNum);

            if (l < bestLen) {
                best = i;
                bestLen = l;
            }
        }
        if (best < 0) {
            best = (int)mbRandMod(linkNum);
            why = "nothing in reach: either way";
        }
    }
    OSReport("[SPACE] CPU %d at %s takes %s (toward %s, %d steps)\n", p, Name(GwPlayer[p].masuId),
        Name(linkTbl[best]), why, bestLen);
    return best;
}

/* ---- Setup ---- */
static void TestWeatherApply(void)
{
    const char *v = getenv("SPACE_TEST_WEATHER");
    BOOL roadF, allF;
    int a, i;

    if (v == NULL || v[0] == '\0') {
        return;
    }
    roadF = (v[0] == 'R' || v[0] == 'r') && (v[1] == 'R' || v[1] == 'r');
    allF = v[0] == 'a';
    for (a = 0; a < AREA_NUM; a++) {
        if (!allF && (roadF || TestArea("SPACE_TEST_WEATHER") != a)) {
            continue;
        }
        for (i = 0; i < sd.areaNum[a]; i++) {
            s16 id = sd.area[a][i];

            if (mbMasuTypeGet(id) == 1 && id != sd.stop[a] && !InList(sd.spot, sd.spotNum, id)) {
                mbMasuTypeSet(id, 3);
            }
        }
        OSReport("[SPACE] test: blue spaces in the %s are Happening spaces\n", areaName[a]);
    }
    if (roadF || allF) {
        for (i = 0; i < sd.roadNum; i++) {
            if (mbMasuTypeGet(sd.road[i]) == 1) {
                mbMasuTypeSet(sd.road[i], 3);
            }
        }
        OSReport("[SPACE] test: blue spaces on Rainbow Road are Happening spaces\n");
    }
}

/* MP6's shop needs the shop space to link to a Shop Path Link space (where the shop stands); a
 * shop without one would crash on a visit, so it plays as a blue space. */
static void ShopsCheck(void)
{
    int i;

    for (i = 0; i < sd.shopNum; i++) {
        s16 id = sd.shop[i];
        s16 stand = mbMasuAttrFindLink(id, MASU_FLAG_SHOP_STAND);

        if (mbMasuTypeGet(id) != 9) {
            continue;
        }
        if (stand <= 0) {
            mbMasuTypeSet(id, 1);
            OSReport("[SPACE] shop %s has no Shop Path Link space: it is a blue space\n", Name(id));
        } else {
            OSReport("[SPACE] shop %s: path %d%s\n", Name(id), stand,
                OnStation(id) ? " (turns with the station)" : "");
        }
    }
}

static void PinnedApply(void)
{
    int i;

    for (i = 0; i < sd.pinnedNum; i++) {
        s16 id = sd.pinned[i][0];
        u32 attr = mbMasuMAttrGet(id) & ~(MASU_MATTR_PIN_DK | MASU_MATTR_PIN_KOOPA);

        mbMasuMAttrSet(id, attr | (sd.pinned[i][1] == 1 ? MASU_MATTR_PIN_DK : MASU_MATTR_PIN_KOOPA));
        OSReport("[SPACE] %s (space %d, type %d) is always %s\n", Name(id), id, mbMasuTypeGet(id),
            sd.pinned[i][1] == 1 ? "DK" : "Bowser");
    }
}

BOOL SpaceScriptCreate(const BOARDSCRIPTCTX *c)
{
    const MODBOARDINFO *info = c->info;

    ctx = *c;
    activeF = FALSE;
    roadMdl = stationMdl = -1;
    save = (SPACESAVE *)c->save;
    if (c->newF) {
        memset(save, 0, sizeof(*save));
        coinsDoneF = FALSE;
    }
    if (!SidecarRead()) {
        return FALSE;
    }
    activeF = TRUE;
    nightF = GwSystem.curTime != 0;
    if (info->roadModel >= 0 && info->roadModel < c->modelNum) {
        roadMdl = c->modelMdl[info->roadModel];
    }
    if (info->stationModel >= 0 && info->stationModel < c->modelNum) {
        stationMdl = c->modelMdl[info->stationModel];
    }
    if (!dumpedF) {
        SpacesDump(); /* as the file has them, before any change */
        dumpedF = TRUE;
    }
    BaseLinksSave();
    if (c->newF && TestF("SPACE_TEST_TURNED")) {
        save->turned = 1;
    }
    StationCollect();
    hostsF = FALSE;
    StationSpacesPose(save->turned ? 180.0f : 0.0f); /* before the shops are set up on them */
    StationPoseSet(save->turned ? 180.0f : 0.0f);
    MoversCreate();
    FxInit();
    HostsCreate();
    GaddCreate();
    PinnedApply();
    ShopsCheck();
    if (!nightF) {
        RoadDaySetup();
    } else {
        RoadSpacesShow(TRUE);
        memset(lakituPending, 0, sizeof(lakituPending));
        RoadLinksApply();
        if (getenv("SPACE_TEST_TRAP") != NULL) {
            int i, orb = strcmp(getenv("SPACE_TEST_TRAP"), "bomhei") == 0 ? 24 : 20;

            for (i = 0; i < sd.roadNum; i++) {
                if (mbMasuTypeGet(sd.road[i]) == 1 || mbMasuTypeGet(sd.road[i]) == 2) {
                    mbMasuCapsuleSet(sd.road[i], orb);
                }
            }
        }
        OSReport("[SPACE] night: Rainbow Road is open, a lane each way\n");
        mp6_event_post("space.road", 1, "night");
    }
    TestWeatherApply();
    mbev_MasuHatenaSet(SpaceHatena);
    mbev_MasuMoveEndSet(SpaceMoveEnd);
    mbev_MasuMoveStartSet(SpaceMoveStart);
    mp6CapHopPath = RoadHopPath;
    mbev_TurnStartSet(SpaceTurnStart);
    mbBranchComStarHookSet(SpaceComBranch);
    WeatherOrbsSet(TRUE);
    BoardStarGroupSet(AreaOf); /* the Star never stays in an area */
    OSReport("[SPACE] script on: %s, station %s, centre (%.0f, %.0f)\n", nightF ? "night" : "day",
        save->turned ? "turned" : "as built", stationC[0], stationC[1]);
    return TRUE;
}

void SpaceScriptKill(void)
{
    mp6CapHopPath = NULL;
    if (activeF) {
        mbStarMasuFuncSet(NULL);
        mbBranchComStarHookSet(NULL);
        WeatherOrbsSet(FALSE);
        FxKill();
    }
    activeF = FALSE;
}
