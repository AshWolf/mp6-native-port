/* MP6 native port -- board telemetry for automated tests (mods branch).
 *
 *   MP6_BOARD_LOG=<file.jsonl>   write board state as JSON lines while a board runs.
 *   MP6_BOARD_LOG_EVERY=<ticks>  how often to write a full sample (default 30).
 *
 * Called every board frame from mp6_board_runtime_tick (board/camera.c's camera
 * object runs on every board). Two kinds of line:
 *   {"t":tick,"s":1,...}  a sample: turn, current player, day/night, the camera
 *       (eye, centre, rot, zoom) and per player: character, space, position,
 *       coins, stars, orbs and "v": where the player is on screen, [x, y] in -1..1
 *       (outside that range or null = off screen / behind the camera). Occlusion
 *       is not checked here; the offline driver can ray-test against the board mesh.
 *   {"t":tick,"e":"..."}  a change, written the tick it happens: "masu" (a player's
 *       space changed, with the new space's type), "coin", "star", "turn". masu and
 *       turn are also posted as game events (board.masu, board.turn) so a capture
 *       or a control-channel "until" can wait on them.
 *
 * Console "boardcam <x> <y> <z> [zoom] [pitch]" holds the view on a point of any MP6 board, for a look at how
 * the game's own boards are made; "boardcam off" lets go. (Custom boards have "wrapcam".)
 *
 * Host statics only (the output file and the last values seen, to detect
 * changes); tools/build.py's HOST_STATE_SECTION_SOURCES lists this file. */
#include "dolphin.h"
#include "game/gamework.h"
#include "game/board/camera.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "mp6_console.h"
#include "mp6_events.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "mp6_host_section.h"

extern long mp6_tick_count;

static int s_state = -2; /* -2 unparsed, -1 off, 1 on */
static FILE *s_out;
static int s_every = 30;
static int s_lastMasu[GW_PLAYER_MAX];
static int s_lastCoin[GW_PLAYER_MAX];
static int s_lastStar[GW_PLAYER_MAX];
static int s_lastTurn = -1, s_lastCur = -1;
static int s_primed;

static int s_camHold;
static float s_cam[5]; /* x, y, z, zoom, pitch */
static MBCAMERALOOKATFUNC s_lookAt;

static void bt_look_at(MBCAMERA *cam)
{
    if (s_camHold) {
        cam->center.x = s_cam[0];
        cam->center.y = s_cam[1];
        cam->center.z = s_cam[2];
        cam->zoom = s_cam[3];
        cam->rot.x = s_cam[4];
    }
    if (s_lookAt != NULL) s_lookAt(cam);
}

static void bt_cam_cmd(int argc, const char *const *argv)
{
    int i;

    s_camHold = argc >= 4;
    if (!s_camHold) return;
    s_cam[3] = 1200.0f;
    s_cam[4] = -35.0f;
    for (i = 1; i < argc && i <= 5; i++) s_cam[i - 1] = (float)atof(argv[i]);
    if (mbCameraGet()->lookAtFunc != bt_look_at) {
        s_lookAt = mbCameraGet()->lookAtFunc;
        mbCameraLookAtFuncSet(bt_look_at);
    }
}

static void bt_parse(void)
{
    const char *path = getenv("MP6_BOARD_LOG");
    const char *every = getenv("MP6_BOARD_LOG_EVERY");
    s_state = -1;
    if (path == NULL || path[0] == '\0') return;
    s_out = fopen(path, "w");
    if (s_out == NULL) {
        printf("[BOARDLOG] cannot open '%s'\n", path);
        return;
    }
    if (every != NULL && atoi(every) > 0) s_every = atoi(every);
    s_state = 1;
    mp6_console_register("boardcam", "boardcam <x> <y> <z> [zoom] [pitch] | off -- hold the view on a point of any board", bt_cam_cmd);
    printf("[BOARDLOG] writing board state to '%s' every %d ticks\n", path, s_every);
    fflush(stdout);
}

/* Where a world point lands on screen, from the board camera: x, y in -1..1
 * inside the view. Returns 0 if it is behind the camera. */
static int bt_project(const MBCAMERA *cam, const HuVecF *p, float *sx, float *sy)
{
    HuVecF f, r, u, v;
    float len, depth, t;
    f.x = cam->center.x - cam->eye.x;
    f.y = cam->center.y - cam->eye.y;
    f.z = cam->center.z - cam->eye.z;
    len = sqrtf(f.x * f.x + f.y * f.y + f.z * f.z);
    if (len <= 0.0f) return 0;
    f.x /= len; f.y /= len; f.z /= len;
    /* right = f x up, up' = right x f */
    r.x = f.y * cam->up.z - f.z * cam->up.y;
    r.y = f.z * cam->up.x - f.x * cam->up.z;
    r.z = f.x * cam->up.y - f.y * cam->up.x;
    len = sqrtf(r.x * r.x + r.y * r.y + r.z * r.z);
    if (len <= 0.0f) return 0;
    r.x /= len; r.y /= len; r.z /= len;
    u.x = r.y * f.z - r.z * f.y;
    u.y = r.z * f.x - r.x * f.z;
    u.z = r.x * f.y - r.y * f.x;
    v.x = p->x - cam->eye.x;
    v.y = p->y - cam->eye.y;
    v.z = p->z - cam->eye.z;
    depth = v.x * f.x + v.y * f.y + v.z * f.z;
    if (depth <= 1.0f) return 0;
    t = tanf(cam->fov * 0.5f * 3.14159265f / 180.0f);
    if (t <= 0.0f) return 0;
    *sy = (v.x * u.x + v.y * u.y + v.z * u.z) / (depth * t);
    *sx = (v.x * r.x + v.y * r.y + v.z * r.z) / (depth * t * (cam->aspect > 0.0f ? cam->aspect : 1.2f));
    return 1;
}

static void bt_changes(void)
{
    int i;
    int turn = GwSystem.turnNo;
    int cur = GwSystem.turnPlayerNo;
    char sval[32];

    for (i = 0; i < GW_PLAYER_MAX; i++) {
        int masu = GwPlayer[i].masuId;
        int coin = mbPlayerCoinGet(i);
        int star = mbPlayerStarGet(i);
        if (!s_primed) {
            s_lastMasu[i] = masu;
            s_lastCoin[i] = coin;
            s_lastStar[i] = star;
            continue;
        }
        if (masu != s_lastMasu[i]) {
            int type = masu > 0 ? mbMasuTypeGet((s16)masu) : -1;
            fprintf(s_out, "{\"t\":%ld,\"e\":\"masu\",\"p\":%d,\"from\":%d,\"to\":%d,\"type\":%d}\n",
                    mp6_tick_count, i, s_lastMasu[i], masu, type);
            snprintf(sval, sizeof(sval), "p%d", i);
            mp6_event_post("board.masu", masu, sval);
            s_lastMasu[i] = masu;
        }
        if (coin != s_lastCoin[i]) {
            fprintf(s_out, "{\"t\":%ld,\"e\":\"coin\",\"p\":%d,\"from\":%d,\"to\":%d}\n",
                    mp6_tick_count, i, s_lastCoin[i], coin);
            s_lastCoin[i] = coin;
        }
        if (star != s_lastStar[i]) {
            fprintf(s_out, "{\"t\":%ld,\"e\":\"star\",\"p\":%d,\"from\":%d,\"to\":%d}\n",
                    mp6_tick_count, i, s_lastStar[i], star);
            snprintf(sval, sizeof(sval), "p%d", i);
            mp6_event_post("board.star", star, sval);
            s_lastStar[i] = star;
        }
    }
    if (s_primed && (turn != s_lastTurn || cur != s_lastCur)) {
        fprintf(s_out, "{\"t\":%ld,\"e\":\"turn\",\"turn\":%d,\"max\":%d,\"cur\":%d}\n", mp6_tick_count,
                turn, GwSystem.turnMax, cur);
        snprintf(sval, sizeof(sval), "turn%d_p%d", turn, cur);
        mp6_event_post("board.turn", turn, sval);
    }
    s_lastTurn = turn;
    s_lastCur = cur;
    s_primed = 1;
}

static void bt_sample(void)
{
    const MBCAMERA *cam = mbCameraGet();
    int i;

    fprintf(s_out,
            "{\"t\":%ld,\"s\":1,\"turn\":%d,\"max\":%d,\"cur\":%d,\"night\":%d,"
            "\"cam\":{\"eye\":[%.0f,%.0f,%.0f],\"center\":[%.0f,%.0f,%.0f],\"rot\":[%.1f,%.1f],\"zoom\":%.0f},"
            "\"pl\":[",
            mp6_tick_count, GwSystem.turnNo, GwSystem.turnMax, GwSystem.turnPlayerNo, GwSystem.curTime ? 1 : 0,
            cam->eye.x, cam->eye.y, cam->eye.z, cam->center.x, cam->center.y, cam->center.z, cam->rot.x,
            cam->rot.y, cam->zoom);
    for (i = 0; i < GW_PLAYER_MAX; i++) {
        HuVecF pos = { 0.0f, 0.0f, 0.0f };
        HuVecF head;
        float sx, sy;
        int haveObj = mbPlayerObjIDGet(i) >= 0; /* not yet while the board sets up */
        if (haveObj) mbPlayerPosGet(i, &pos);
        head = pos;
        head.y += 60.0f; /* about a character's middle */
        fprintf(s_out, "%s{\"p\":%d,\"ch\":%d,\"masu\":%d,\"pos\":[%.0f,%.0f,%.0f],\"coin\":%d,\"star\":%d,\"orb\":%d,",
                i ? "," : "", i, (int)GwPlayer[i].charNo, (int)GwPlayer[i].masuId, pos.x, pos.y, pos.z,
                mbPlayerCoinGet(i), mbPlayerStarGet(i), mbPlayerCapsuleNumGet(i));
        if (haveObj && bt_project(cam, &head, &sx, &sy)) {
            fprintf(s_out, "\"v\":[%.2f,%.2f]}", sx, sy);
        } else {
            fprintf(s_out, "\"v\":null}");
        }
    }
    fprintf(s_out, "]}\n");
    fflush(s_out);
}

void mp6_board_telemetry_tick(void)
{
    if (s_state == -2) bt_parse();
    if (s_state != 1) return;
    bt_changes();
    if (mp6_tick_count % s_every == 0) {
        bt_sample();
    }
}
