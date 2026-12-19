/* Board script "space": Aurora Lane Galaxy (w38), the space and weather board.
 *
 * Design: porting/space_board/DESIGN.md and README.md (engine plan) in the MP4 project. Four areas
 * (station, ring lanes, Bowser's airship, moons) sit round a centre that is a sun by day and a black
 * hole by night. This file adds the board's own rules to the generic custom board:
 *
 *   - Rainbow Road is night only (row 2): by day the exits' links onto it are cut and its spaces
 *     hidden. Anyone still on it at dawn is fished out by Lakitu: 10 coins (or all they have), and
 *     back to the exit they got on at. The day/night models are the generic day_models /
 *     night_models settings (row 1).
 *   - The Star moves to another area when bought; at night the Star spot sells the Ztar instead
 *     (10 coins, then the buyer curses a planet) and the spot stays put (rows 3, 6).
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
 *   SPACE_TEST_COINS=n       every player starts with n coins
 *   SPACE_TEST_CURSE=S|R|A|M CPUs curse that planet
 *   SPACE_TEST_STAR=<n>      the first Star is star spot n (0-7, sidecar order)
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
#include "game/process.h"
#include "mp6_events.h"
#include "string.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "mp4_data.h"
#include "../../../src/mp4/mp4_board.h"
#include "board_script.h"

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

#define AREA_NUM 4
#define AREA_S 0
#define AREA_R 1
#define AREA_A 2
#define AREA_M 3
#define AREA_SPACE_MAX 32
#define ROAD_MAX 32
#define SPOT_MAX 16
#define LINK_MAX 8
#define MASU_MATTR_HIDE 0x40000000      /* same bit board.c uses for dark rooms */
#define MASU_MATTR_PIN_DK 0x08000000    /* masu.c patch: type 6 always DK */
#define MASU_MATTR_PIN_KOOPA 0x10000000 /* masu.c patch: type 6 always Bowser */
#define SIDECAR_MAX 16384
#define LAKITU_FEE 10

static const char areaKey[AREA_NUM] = { 'S', 'R', 'A', 'M' };
static const char *const areaName[AREA_NUM] = { "Station", "Rings", "Airship", "Moons" };

/* What the sidecar says, as MP6 space ids (1-based). */
typedef struct {
    s16 area[AREA_NUM][AREA_SPACE_MAX];
    int areaNum[AREA_NUM];
    s16 nightLink[LINK_MAX][2]; /* exit, first road space */
    int nightLinkNum;
    s16 road[ROAD_MAX];
    int roadNum;
    s8 roadSeg[ROAD_MAX];       /* which crossing (nightLink) each road space is on */
    s16 arrival[LINK_MAX];      /* where each crossing comes off the road */
    s16 spot[SPOT_MAX];
    int spotNum;
    s16 stop[AREA_NUM];
    s16 station[AREA_SPACE_MAX];
    int stationNum;
    int shift;
    s16 tail;
    s16 pinned[4][2];            /* space, 1 DK / 2 Bowser */
    int pinnedNum;
    int priceZtar, priceShuttle;
    char name[MASU_MAX + 1][6];  /* design names, for the log */
} SPACEDATA;

/* Saved bytes (BOARD_SCRIPT_SAVE_SIZE). */
typedef struct {
    u8 spot;    /* the Star's spot (index into spot[]), 0xFF none yet */
    u8 turned;  /* the station has turned an odd number of times */
    u8 pad[6];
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
static char mesBuf[4][256];
static int mesNo;
static BOOL dumpedF;
static BOOL coinsDoneF;
static s8 lakituPending[GW_PLAYER_MAX]; /* dawn: fished off the road, fee still to take */

/* ---- Text ---- */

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

/* The value of "key" between p and end: [*vb, *ve). Objects and arrays span their brackets. */
static BOOL JsonGet(const char *p, const char *end, const char *key, const char **vb, const char **ve)
{
    size_t klen = strlen(key);

    for (; p + klen + 2 <= end; p++) {
        const char *q;
        int depth = 0;

        if (p[0] != '"' || memcmp(p + 1, key, klen) != 0 || p[klen + 1] != '"') {
            continue;
        }
        q = JsonSkipWs(p + klen + 2, end);
        if (q >= end || *q != ':') {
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

static BOOL OnRoad(s16 id);

/* Each crossing's road spaces, and where it comes off the road (from the space file's links). */
static void RoadSegmentsFind(void)
{
    int k, i, guard;

    for (i = 0; i < sd.roadNum; i++) {
        sd.roadSeg[i] = -1;
    }
    for (k = 0; k < sd.nightLinkNum; k++) {
        s16 id = sd.nightLink[k][1];

        for (guard = 0; guard < ROAD_MAX && OnRoad(id); guard++) {
            for (i = 0; i < sd.roadNum; i++) {
                if (sd.road[i] == id) {
                    sd.roadSeg[i] = (s8)k;
                }
            }
            id = mbMasuGet(id)->linkNum > 0 ? (s16)mbMasuGet(id)->linkTbl[0] : 0;
        }
        sd.arrival[k] = id;
    }
}

static BOOL SidecarRead(void)
{
    static char text[SIDECAR_MAX + 1];
    char path[48];
    const char *end, *vb, *ve;
    char key[2] = { 0, 0 };
    s16 tmp[LINK_MAX * 2];
    int len, a, i, n;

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
    n = JsonIdsKey(text, end, "night_links", tmp, LINK_MAX * 2);
    for (i = 0; i + 1 < n; i += 2) {
        sd.nightLink[sd.nightLinkNum][0] = tmp[i];
        sd.nightLink[sd.nightLinkNum][1] = tmp[i + 1];
        sd.nightLinkNum++;
    }
    sd.roadNum = JsonIdsKey(text, end, "road_spaces", sd.road, ROAD_MAX);
    sd.spotNum = JsonIdsKey(text, end, "star_spots", sd.spot, SPOT_MAX);
    sd.stationNum = JsonIdsKey(text, end, "station_loop", sd.station, AREA_SPACE_MAX);
    sd.shift = 6;
    if (JsonGet(text, end, "station_turn_shift", &vb, &ve)) {
        sd.shift = atoi(vb);
    }
    JsonIdsKey(text, end, "airship_tail", &sd.tail, 1);
    if (JsonGet(text, end, "pinned_events", &vb, &ve)) {
        sd.pinnedNum = JsonIndexWords(vb, ve, sd.pinned, 4);
    }
    sd.priceZtar = 5; /* the sidecar's prices.ztar wins */
    sd.priceShuttle = 10;
    if (JsonGet(text, end, "prices", &vb, &ve)) {
        const char *pb, *pe;

        if (JsonGet(vb, ve, "ztar", &pb, &pe)) sd.priceZtar = atoi(pb);
        if (JsonGet(vb, ve, "shuttle", &pb, &pe)) sd.priceShuttle = atoi(pb);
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
    OSReport("[SPACE] sidecar: areas %d/%d/%d/%d, %d night links, %d road spaces, %d star spots, "
             "stops %d %d %d %d, station %d (turn %d), tail %d, %d pinned, Ztar %d, shuttle %d\n",
        sd.areaNum[0], sd.areaNum[1], sd.areaNum[2], sd.areaNum[3], sd.nightLinkNum, sd.roadNum,
        sd.spotNum, sd.stop[0], sd.stop[1], sd.stop[2], sd.stop[3], sd.stationNum, sd.shift, sd.tail,
        sd.pinnedNum, sd.priceZtar, sd.priceShuttle);
    return sd.areaNum[0] > 0 && sd.spotNum > 0;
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
static int RoadSegOf(s16 id)
{
    int i = ListIndex(sd.road, sd.roadNum, id);

    return i < 0 ? -1 : sd.roadSeg[i];
}

/* The station space opposite id (k <-> k + shift), or 0. */
static s16 StationPartner(s16 id)
{
    int k = ListIndex(sd.station, sd.stationNum, id);

    if (k < 0 || sd.stationNum <= 0) {
        return 0;
    }
    return sd.station[(k + sd.shift) % sd.stationNum];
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

/* ---- Rainbow Road (row 2): night only ---- */

static void RoadSpacesShow(BOOL showF)
{
    int i;

    for (i = 0; i < sd.roadNum; i++) {
        u32 attr = mbMasuMAttrGet(sd.road[i]);

        mbMasuMAttrSet(sd.road[i], showF ? (attr & ~MASU_MATTR_HIDE) : (attr | MASU_MATTR_HIDE));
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
    int i, k, p;

    for (i = 0; i < sd.nightLinkNum; i++) {
        MASU *m = mbMasuGet(sd.nightLink[i][0]);
        int n = 0;

        for (k = 0; k < m->linkNum && k < MASU_LINK_MAX; k++) {
            if (m->linkTbl[k] != (u16)sd.nightLink[i][1]) {
                m->linkTbl[n++] = m->linkTbl[k];
            }
        }
        m->linkNum = (u16)n;
    }
    mbMasuDispMAttrSet(MASU_MATTR_HIDE);
    RoadSpacesShow(FALSE);
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int seg = RoadSegOf(GwPlayer[p].masuId);

        lakituPending[p] = 0;
        if (seg >= 0) {
            OSReport("[SPACE] dawn: player %d on %s, Lakitu takes them back to %s\n", p,
                Name(GwPlayer[p].masuId), Name(sd.nightLink[seg][0]));
            GwPlayer[p].masuId = GwPlayer[p].masuIdNext = sd.nightLink[seg][0];
            lakituPending[p] = 1;
        }
    }
    OSReport("[SPACE] day: %d exits closed, Rainbow Road hidden\n", sd.nightLinkNum);
    mp6_event_post("space.road", 0, "day");
}

/* mbev_TurnStartSet: each round's start. After a dawn, Lakitu's fee. */
static void SpaceTurnStart(void)
{
    int p;

    if (!coinsDoneF) { /* test lever: after the opening, which hands out the starting coins */
        const char *v = getenv("SPACE_TEST_COINS");

        coinsDoneF = TRUE;
        if (v != NULL) {
            for (p = 0; p < GW_PLAYER_MAX; p++) {
                mbPlayerCoinSet(p, atoi(v));
            }
            OSReport("[SPACE] test: every player has %d coins\n", atoi(v));
        }
    }

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        int fee;

        if (!lakituPending[p]) {
            continue;
        }
        lakituPending[p] = 0;
        fee = mbPlayerCoinGet(p) < LAKITU_FEE ? mbPlayerCoinGet(p) : LAKITU_FEE;
        mbCameraFocusPlayerSet(p);
        mbCameraMoveWait();
        Say("Dawn came while you were on\nRainbow Road! Lakitu fished\nyou out, for a fee.#");
        if (fee > 0) {
            mbCoinAddExec(p, -fee);
        }
        OSReport("[SPACE] Lakitu: player %d pays %d\n", p, fee);
        mp6_event_post("space.lakitu", p, "fee");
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

static void RoadHappening(int playerNo, s16 masuId)
{
    const char *v = getenv("SPACE_TEST_ROAD");
    int seg = RoadSegOf(masuId);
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
        mbCoinAddExec(playerNo, ROAD_COINS);
        break;
    case ROAD_FX_ORB:
        Say("An item box!\nThere's an orb inside!#");
        OrbGain(playerNo);
        break;
    case ROAD_FX_BOOST: {
        s16 id = masuId;

        sprintf(text, "A Mushroom!\nBoost ahead %d spaces!#", ROAD_BOOST);
        Say(text);
        for (i = 0; i < ROAD_BOOST; i++) {
            MASU *m = mbMasuGet(id);

            if (m->linkNum == 0) {
                break;
            }
            id = (s16)m->linkTbl[0]; /* road spaces and arrival spaces lead straight on */
            mbPlayerMasuMoveSpeed(playerNo, id, 12, TRUE);
        }
        PlayerPlace(playerNo, id);
        mbPlayerMotIdleSet(playerNo);
        StarLandCheck(playerNo, id);
        OSReport("[SPACE] road boost: player %d %s -> %s\n", playerNo, Name(masuId), Name(id));
        break;
    }
    case ROAD_FX_CHOMP: {
        int fee = mbPlayerCoinGet(playerNo) < ROAD_CHOMP ? mbPlayerCoinGet(playerNo) : ROAD_CHOMP;
        s16 exitId = seg >= 0 ? sd.nightLink[seg][0] : masuId;

        sprintf(text, "A Chain Chomp rolls by and\nknocks you off the road!\nLakitu fishes you out: %d coins.#", fee);
        Say(text);
        if (fee > 0) {
            mbCoinAddExec(playerNo, -fee);
        }
        mbWipeFadeOut();
        PlayerPlace(playerNo, exitId);
        mbCameraPlayerViewSetFast(playerNo, MB_CAMERA_VIEW_WALK);
        mbWipeFadeIn();
        OSReport("[SPACE] road chomp: player %d pays %d, back to %s\n", playerNo, fee, Name(exitId));
        break;
    }
    }
    OSReport("[SPACE] road Happening at %s: player %d gets %s\n", Name(masuId), playerNo, roadFxName[fx]);
    mp6_event_post("space.weather", playerNo, roadFxName[fx]);
}

/* ---- Station model pose ---- */

static void StationCentreCalc(void)
{
    int i;

    stationC[0] = stationC[1] = 0.0f;
    for (i = 0; i < sd.stationNum; i++) {
        HuVecF pos;

        mbMasuPosGet(sd.station[i], &pos);
        stationC[0] += pos.x;
        stationC[1] += pos.z;
    }
    if (sd.stationNum > 0) {
        stationC[0] /= sd.stationNum;
        stationC[1] /= sd.stationNum;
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

/* Each turned board load: the station spaces' types as the file has them, swapped k <-> k+shift. */
static void StationTypesSwap(void)
{
    int k;

    for (k = 0; k < sd.shift && k + sd.shift < sd.stationNum; k++) {
        s16 a = sd.station[k], b = sd.station[k + sd.shift];
        int t = mbMasuTypeGet(a);

        mbMasuTypeSet(a, mbMasuTypeGet(b));
        mbMasuTypeSet(b, t);
    }
}

/* ---- Star and Ztar (row 3) ---- */

static void ZtarSale(void);

static int SpotPick(int notArea)
{
    int cand[SPOT_MAX];
    int n = 0, i;

    for (i = 0; i < sd.spotNum; i++) {
        if (notArea < 0 || AreaOf(sd.spot[i]) != notArea) {
            cand[n++] = i;
        }
    }
    if (n == 0) {
        return 0;
    }
    return cand[mbRandMod(n)];
}

int SpaceScriptStarActivate(void)
{
    int area;

    if (!activeF) {
        return 0;
    }
    if (save->spot >= sd.spotNum) {
        const char *t = getenv("SPACE_TEST_STAR");
        int spot = t != NULL ? atoi(t) : SpotPick(-1);

        save->spot = (u8)(spot >= 0 && spot < sd.spotNum ? spot : 0);
    }
    starMasu = sd.spot[save->spot];
    if (!nightF) {
        mbStarMasuNextSet(starMasu); /* the Star, sold by MP6's own Star event */
        mbStarMasuFuncSet(NULL);
    } else {
        /* The Ztar: MP6's Ztar model on the spot, but the space stays a Star space so walkers
         * stop there (mbev_MasuMove) and CPUs head for it; the sale is ZtarSale. */
        mbZtarMasuNextSet(starMasu);
        mbMasuTypeSet(starMasu, 7);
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
    save->spot = (u8)SpotPick(area); /* another area's spot */
    OSReport("[SPACE] Star bought: it leaves the %s\n", area >= 0 ? areaName[area] : "?");
    return SpaceScriptStarActivate();
}

/* ---- Station turn (row 5) ---- */

static void StationTurn(void)
{
    s16 from[GW_PLAYER_MAX];
    float px[GW_PLAYER_MAX], pz[GW_PLAYER_MAX], py[GW_PLAYER_MAX];
    BOOL starOnF = InList(sd.station, sd.stationNum, starMasu);
    float base = save->turned ? 180.0f : 0.0f;
    int p, k, t;

    for (p = 0; p < GW_PLAYER_MAX; p++) {
        HuVecF pos;

        from[p] = InList(sd.station, sd.stationNum, GwPlayer[p].masuId) ? GwPlayer[p].masuId : 0;
        mbPlayerPosGet(p, &pos);
        px[p] = pos.x;
        py[p] = pos.y;
        pz[p] = pos.z;
    }
    if (starOnF) {
        if (nightF) {
            mbZtarObjClose();
        } else {
            mbStarMasuDispSet(starMasu, FALSE);
        }
    }
    for (t = 1; t <= 90; t++) {
        float w = t / 90.0f;
        float deg;

        w = w * w * (3.0f - 2.0f * w);
        deg = 180.0f * w;
        StationPoseSet(base + deg);
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (from[p] > 0) {
                float x, z;

                StationRotate(deg, px[p], pz[p], &x, &z);
                mbPlayerPosSet(p, x, py[p], z);
            }
        }
        HuPrcVSleep();
    }
    /* contents k <-> k+shift: types and orbs; players and the Star go with their spaces */
    for (k = 0; k < sd.shift && k + sd.shift < sd.stationNum; k++) {
        s16 a = sd.station[k], b = sd.station[k + sd.shift];
        int ta = mbMasuTypeGet(a), ca = mbMasuCapsuleGet(a);

        mbMasuTypeSet(a, mbMasuTypeGet(b));
        mbMasuTypeSet(b, ta);
        mbMasuCapsuleSet(a, mbMasuCapsuleGet(b));
        mbMasuCapsuleSet(b, ca);
    }
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (from[p] > 0) {
            PlayerPlace(p, StationPartner(from[p]));
        }
    }
    save->turned ^= 1;
    if (starOnF) {
        s16 to = StationPartner(starMasu);
        int spot = ListIndex(sd.spot, sd.spotNum, to);

        if (spot >= 0) {
            mbMasuTypeSet(to, 1);
            save->spot = (u8)spot;
            SpaceScriptStarActivate();
        }
    }
    OSReport("[SPACE] station turned (now %s)%s\n", save->turned ? "turned" : "back",
        starOnF ? ", the Star went with it" : "");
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

    mbMoveNumDispSet(playerNo, FALSE);
    FaceCamera(playerNo);
    switch (area) {
    case AREA_S: { /* tornado: the whole station turns, everyone on it rides along */
        s16 exitId = sd.stop[AREA_S];
        int before = mbMasuFind_IdStepGet(masuId, exitId);
        int after;

        Say("A tornado!\nThe whole station is\nspinning round!#");
        StationTurn();
        after = mbMasuFind_IdStepGet(GwPlayer[playerNo].masuId, exitId);
        OSReport("[SPACE] weather station: player %d now %d steps from the exit (was %d)\n", playerNo,
            after, before);
        mp6_event_post("space.weather", playerNo, after < before ? "turn-good" : "turn-bad");
        break;
    }
    case AREA_R: { /* lightning */
        BOOL badF = OddsBad();

        Say(badF ? "Lightning strikes you!\nYou lose 5 coins.#" : "Golden lightning!\nYou get 5 coins!#");
        OSReport("[SPACE] lightning: player %d %+d\n", playerNo, badF ? -5 : 5);
        mbCoinAddExec(playerNo, badF ? -5 : 5);
        mp6_event_post("space.weather", playerNo, badF ? "lightning-bad" : "lightning-good");
        break;
    }
    case AREA_A: { /* sandstorm: blown 3 spaces toward the tail */
        int k = ListIndex(sd.area[AREA_A], sd.areaNum[AREA_A], masuId);
        int n = sd.areaNum[AREA_A];
        int half = n / 2 + 1; /* A1..A8: tail to bow; A9..A14: coming back */
        int j;
        s16 dest;

        /* Toward the tail (A1), never past it: outbound A2-A8 go back, inbound A9-A14 go on. */
        if (k < half) {
            j = k - 3 < 0 ? 0 : k - 3;
        } else {
            j = k + 3 >= n ? 0 : k + 3;
        }
        dest = sd.area[AREA_A][j];
        Say("A sandstorm!\nThe wind blows you along\nthe deck!#");
        PlayerSlide(playerNo, dest, 45);
        OSReport("[SPACE] sandstorm: player %d blown %s -> %s\n", playerNo, Name(masuId), Name(dest));
        mp6_event_post("space.weather", playerNo, k < half ? "sand-back" : "sand-ahead");
        break;
    }
    case AREA_M: { /* hail */
        BOOL badF = OddsBad();

        Say(badF ? "Hail pounds you!\nYou lose an orb.#" : "Crystal hail!\nYou get an orb!#");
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

/* ---- Ztar curses (row 6): everyone in the area ---- */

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

static void CurseExec(int buyer, int area)
{
    int p, mid = sd.areaNum[area] / 2;

    mbCameraFocusMasuSet(sd.area[area][mid]);
    mbCameraMoveWait();
    switch (area) {
    case AREA_S:
        Say("The Ztar's curse!\nA tornado flings everyone\noff the station!#");
        mbWipeFadeOut();
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            /* The buyer is mid-walk at the Star spot: only the others are moved. */
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_S) {
                int to = 1 + mbRandMod(AREA_NUM - 1); /* a random other area */

                PlayerPlace(p, sd.stop[to]);
                OSReport("[SPACE] curse station: player %d flung to the %s\n", p, areaName[to]);
            }
        }
        mbWipeFadeIn();
        break;
    case AREA_R:
        Say("The Ztar's curse!\nLightning strikes both lanes!\nEveryone there loses 10 coins.#");
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (AreaOf(GwPlayer[p].masuId) == AREA_R) {
                OSReport("[SPACE] curse rings: player %d -10\n", p);
                mbCoinAddExec(p, -10);
            }
        }
        break;
    case AREA_A:
        Say("The Ztar's curse!\nA sandstorm blows everyone\nback to the tail!#");
        mbWipeFadeOut();
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (p != buyer && AreaOf(GwPlayer[p].masuId) == AREA_A) {
                PlayerPlace(p, sd.tail);
                OSReport("[SPACE] curse airship: player %d to the tail\n", p);
            }
        }
        mbWipeFadeIn();
        break;
    case AREA_M:
        Say("The Ztar's curse!\nHail pounds the moons!\nEveryone there loses an orb.#");
        for (p = 0; p < GW_PLAYER_MAX; p++) {
            if (AreaOf(GwPlayer[p].masuId) == AREA_M) {
                OrbLose(p);
            }
        }
        break;
    }
    mp6_event_post("space.curse", area, areaName[area]);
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

/* mbStarMasuFuncSet at night: runs in place of MP6's Star sale. */
static void ZtarSale(void)
{
    int p = GwSystem.turnPlayerNo;
    int com = GwPlayer[p].comF ? CurseComPick(p) : -1;
    BOOL wantF = com >= 0 || (GwPlayer[p].comF && TestF("SPACE_TEST_EVENTS"));
    char text[200];
    int area;

    FaceCamera(p);
    mbCameraMoveWait();
    mp6_event_post("space.ztar", p, "offer");
    if (mbPlayerCoinGet(p) < sd.priceZtar) {
        sprintf(text, "The Ztar is out tonight.\nCome back with %d coins\nto use its curse!#", sd.priceZtar);
        Say(text);
        return;
    }
    sprintf(text, "The Ztar is out tonight!\nFor %d coins, it curses\na planet of your choice.\n{Buy___|Don't buy",
        sd.priceZtar);
    mbWinCreateChoice(2, Mes(text), -1, 0);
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
    mbCoinAddExec(p, -sd.priceZtar);
    mbWinCreateChoice(2, Mes("Which planet will you curse?\n{Station\n|Rings\n|Airship\n|Moons"), -1, 0);
    if (GwPlayer[p].comF) {
        mbComChoiceListDownSet(com >= 0 ? com : (int)mbRandMod(AREA_NUM));
    }
    mbWinTopWait();
    area = mbWinTopChoiceGet();
    if (area < 0 || area >= AREA_NUM) {
        area = 0;
    }
    OSReport("[SPACE] Ztar: player %d curses the %s\n", p, areaName[area]);
    mp6_event_post("space.ztar", area, "buy");
    CurseExec(p, area);
    mbCameraFocusPlayerSet(p);
    mbCameraMoveWait();
}

/* ---- Shuttle (row 7) ---- */

static void ShuttleOffer(int p, int area)
{
    int starArea = AreaOf(starMasu);
    BOOL comWantsF = starArea >= 0 && starArea != area && mbPlayerCoinGet(p) >= sd.priceShuttle + 20;
    char text[200];
    int dests[AREA_NUM - 1], n = 0, a, choice, dest;
    int len;

    if (TestF("SPACE_TEST_EVENTS")) {
        comWantsF = TRUE;
    }
    mp6_event_post("space.shuttle", p, "offer");
    mbMoveNumDispSet(p, FALSE);
    FaceCamera(p);
    sprintf(text, "The shuttle is boarding!\nRide to another area\nfor %d coins?\n{Ride___|Don't ride",
        sd.priceShuttle);
    mbWinCreateChoice(2, Mes(text), -1, 0);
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
            len += sprintf(text + len, "\n%s%s", n == 0 ? "{" : "|", areaName[a]);
            dests[n++] = a;
        }
    }
    mbWinCreateChoice(2, Mes(text), -1, 0);
    if (GwPlayer[p].comF) {
        int want = (int)mbRandMod(n);

        for (a = 0; a < n; a++) {
            if (dests[a] == starArea) {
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
    mbCoinAddExec(p, -sd.priceShuttle);
    Say("All aboard!#");
    mbWipeFadeOut();
    PlayerPlace(p, sd.stop[dest]);
    mbCameraPlayerViewSetFast(p, MB_CAMERA_VIEW_WALK);
    mbWipeFadeIn();
    StarLandCheck(p, sd.stop[dest]);
    OSReport("[SPACE] shuttle: player %d rides from the %s to the %s\n", p, areaName[area], areaName[dest]);
    mp6_event_post("space.shuttle", dest, "ride");
    mbMoveNumDispSet(p, TRUE);
}

/* mbev_MasuMoveEndSet: as a player sets off from a space (each step, including the first). */
static int SpaceMoveEnd(int playerNo, s16 id)
{
    int a;

    if (nightF) {
        return 0;
    }
    for (a = 0; a < AREA_NUM; a++) {
        if (sd.stop[a] == id) {
            if (mbPlayerCoinGet(playerNo) >= sd.priceShuttle) {
                ShuttleOffer(playerNo, a);
            }
            break;
        }
    }
    return 0;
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
        save->spot = 0xFF;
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
    RoadSegmentsFind();
    StationCentreCalc();
    if (save->turned) {
        StationTypesSwap();
    }
    StationPoseSet(save->turned ? 180.0f : 0.0f);
    PinnedApply();
    if (!nightF) {
        RoadDaySetup();
    } else {
        RoadSpacesShow(TRUE);
        memset(lakituPending, 0, sizeof(lakituPending));
        OSReport("[SPACE] night: Rainbow Road is open\n");
        mp6_event_post("space.road", 1, "night");
    }
    TestWeatherApply();
    mbev_MasuHatenaSet(SpaceHatena);
    mbev_MasuMoveEndSet(SpaceMoveEnd);
    mbev_TurnStartSet(SpaceTurnStart);
    OSReport("[SPACE] script on: %s, station %s, centre (%.0f, %.0f)\n", nightF ? "night" : "day",
        save->turned ? "turned" : "as built", stationC[0], stationC[1]);
    return TRUE;
}

void SpaceScriptKill(void)
{
    if (activeF) {
        mbStarMasuFuncSet(NULL);
    }
    activeF = FALSE;
}
