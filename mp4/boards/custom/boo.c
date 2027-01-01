/* Boo on a custom board, from the settings file's "boo = x y" (the space, Blender) and "place = boo | x y z"
 * (its doorway, where it floats all night so that everyone sees where it is). As on MP6's own two Boo boards (w01Dll, w05Dll) it is met in passing and only at
 * night: it comes out to the player, then MP6's own scene does the talking and the stealing. By day the
 * place is just what it looks like: no message.
 *
 * Test lever: MP6_MOD_TEST_HAPPENING=boo (happenings.c). */
#include "dolphin.h"
#include "game/board/audio.h"
#include "game/board/main.h"
#include "game/board/masu.h"
#include "game/board/object.h"
#include "game/board/player.h"
#include "game/board/status.h"
#include "game/gamework.h"
#include "game/object.h"
#include "game/process.h"
#include "datadir_enum.h"
#include "msm_se.h"
#include <stdlib.h>
#include <math.h>

#include "boo.h"
#include "happenings.h"
#include "stages.h"

#define BOO_PI 3.14159265f
#define BOO_SCALE 2.0f
#define BOO_LIFT 200.0f  /* above the player's feet, and to the side: the scene is seen from behind the player */
#define BOO_ASIDE 75.0f
#define BOO_NEAR 300.0f  /* from the player, as in MP6's scene, or most of the way if it is closer */
#define BOO_TICKS 80
#define WAIT_SCALE 1.3f  /* in the doorway */
#define WAIT_TURN 55.0f  /* degrees: how far it looks round */
#define BOO_LEVEL 40 /* ticks: the bowl comes back up */

extern int mbBGRead(int dataNum);
extern void mbBGReadWait(int readId);
extern void mbev_CapCallTeresa(int playerNo, int masuId);
extern void mbWipeDissolveFadeIn(void);
extern void mbWipeDissolveFadeOutTime(int ticks);
extern HuVecF *mp6_boo_at; /* board/capspecial.c patch: where the scene puts Boo; NULL: MP6's own way */

static s16 booSpace;
static HuVecF door, at;
static MBMODELID boo = MB_MODEL_NONE;
static BOOL awayF; /* a meeting has it */
static BOOL onceF; /* boo_once */
static u8 *metMask; /* bit per player: met tonight; saved with the party */
static float size, facing, home;
static int tick;

s16 BooSpaceGet(void)
{
    return booSpace;
}

static float Facing(float x, float z)
{
    return atan2f(x, z) * 180.0f / BOO_PI;
}

/* By night it floats in its doorway, with an eye on whoever's turn it is. */
static void WaitExec(OMOBJ *obj)
{
    HuVecF look;
    float want, d;

    (void)obj;
    if (awayF) {
        return;
    }
    if (GwSystem.curTime == 0) {
        *metMask = 0;
        mbObjDispSet(boo, FALSE);
        size = 0.0f;
        return;
    }
    tick++;
    size += (WAIT_SCALE - size) * 0.06f;
    want = home;
    if (GwSystem.turnPlayerNo >= 0 && GwSystem.turnPlayerNo < GW_PLAYER_MAX) {
        mbPlayerPosGet(GwSystem.turnPlayerNo, &look);
        d = Facing(look.x - door.x, look.z - door.z) - home;
        while (d > 180.0f) d -= 360.0f;
        while (d < -180.0f) d += 360.0f;
        want += d > WAIT_TURN ? WAIT_TURN : d < -WAIT_TURN ? -WAIT_TURN : d;
    }
    facing += (want - facing) * 0.05f;
    at = door;
    at.x += 9.0f * sinf(tick * 0.023f);
    at.y += 7.0f * sinf(tick * 0.041f);
    mbObjPosSetV(boo, &at);
    mbObjRotSet(boo, 0.0f, facing, 0.0f);
    mbObjScaleSet(boo, size, size, size);
    mbObjDispSet(boo, TRUE);
}

void BooMeet(int playerNo, s16 masuId)
{
    HuVecF player, to, from;
    float x, z, dist, turn, scale;
    int i;

    if (GwSystem.curTime == 0 || boo == MB_MODEL_NONE) {
        return;
    }
    mbPlayerPosGet(playerNo, &player);
    x = door.x - player.x;
    z = door.z - player.z;
    dist = hypotf(x, z);
    if (dist < 1.0f) {
        dist = 1.0f;
    }
    turn = Facing(x, z);
    to.x = player.x + x / dist * (dist * 0.5f < BOO_NEAR ? dist * 0.5f : BOO_NEAR);
    to.x += z / dist * BOO_ASIDE;
    to.y = player.y + BOO_LIFT;
    to.z = player.z + z / dist * (dist * 0.5f < BOO_NEAR ? dist * 0.5f : BOO_NEAR);
    to.z -= x / dist * BOO_ASIDE;

    mbMoveNumDispSet(playerNo, FALSE);
    awayF = TRUE;
    from = at;
    scale = size;
    mbAudFXPlay(MSM_SE_BRD00_142);
    mbPlayerRotateStart(playerNo, (s16)turn, 15);
    for (i = 0; i <= BOO_TICKS; i++) {
        float t = (float)i / BOO_TICKS, e = HappeningEase(i, BOO_TICKS), s = scale + (BOO_SCALE - scale) * e;
        HuVecF pos;

        pos.x = from.x + (to.x - from.x) * e;
        pos.y = from.y + (to.y - from.y) * e + 12.0f * sinf(t * BOO_PI * 2.0f) * (1.0f - t);
        pos.z = from.z + (to.z - from.z) * e;
        StagesLevelSet(e); /* the later nights' bowl would hold scenery up before the close camera */
        mbObjPosSetV(boo, &pos);
        mbObjRotSet(boo, 0.0f, facing + (turn + 180.0f - facing) * e, 0.0f);
        mbObjScaleSet(boo, s, s, s);
        if (i == 20) {
            mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0); /* startled, as on Castaway Bay */
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOutTime(1);
    mbObjDispSet(boo, FALSE); /* the scene has a Boo of its own */
    mp6_boo_at = &to;
    mbev_CapCallTeresa(playerNo, masuId);
    mp6_boo_at = NULL;
    size = 0.0f; /* back in the doorway it grows out of nothing */
    awayF = FALSE;
    StagesLevelSet(0.0f); /* unseen: the scene ends on a still picture of itself */
    mbMoveNumDispSet(playerNo, TRUE);
    mbWipeDissolveFadeIn(); /* or the still picture stays over the board while the player walks on */
}

void BooStep(int playerNo, s16 masuId)
{
    if (masuId > 0 && masuId == booSpace && GwSystem.curTime != 0) {
        if (onceF && (*metMask >> playerNo) & 1) {
            OSReport("[BOO] player %d passes again tonight: nothing\n", playerNo);
            return;
        }
        *metMask |= 1 << playerNo;
        OSReport("[BOO] player %d on space %d, turn %d\n", playerNo, masuId, GwSystem.turnNo);
        BooMeet(playerNo, masuId);
    }
}

/* mbev_MasuMoveEndSet: after each step, the last one included. */
static int MoveEnd(int playerNo, s16 masuId)
{
    BooStep(playerNo, masuId);
    return 0;
}

void BooCreate(const MODBOARDINFO *info, BOOL hookF, u8 *met)
{
    float best = 200.0f;
    int num = mbMasuRawNumGet(), i;

    booSpace = 0;
    boo = MB_MODEL_NONE;
    awayF = FALSE;
    onceF = info->booOnceF;
    metMask = met;
    size = 0.0f;
    tick = 0;
    mp6_boo_at = NULL;
    if (!info->booF) {
        return;
    }
    if (!HappeningPlace("boo", &door)) {
        OSReport("[BOO] %s.ini: boo needs a \"place = boo\" to come from\n", info->id);
        return;
    }
    for (i = 1; i <= num; i++) {
        HuVecF pos;
        float d;

        mbMasuPosGet((s16)i, &pos);
        d = hypotf(pos.x - info->boo[0], pos.z + info->boo[1]);
        if (d < best) {
            best = d;
            booSpace = (s16)i;
        }
    }
    if (getenv("MP6_MOD_TEST_BOO") != NULL) { /* test lever: met on this space instead, one on the way */
        booSpace = (s16)atoi(getenv("MP6_MOD_TEST_BOO"));
    }
    OSReport("[BOO] met on space %d\n", booSpace);
    if (booSpace != 0) {
        int motion[2] = { DATANUM(DATA_capsuleshop, 9), -1 };
        HuVecF pos;
        int read = mbBGRead(DATA_capsuleshop);

        if (read != -1) {
            mbBGReadWait(read);
        }
        boo = mbObjCreate(DATANUM(DATA_capsuleshop, 8), motion, TRUE);
        HuDataDirClose(DATA_capsuleshop);
        mbObjMotionSet(boo, 1, HU3D_MOTATTR_LOOP);
        mbObjDispSet(boo, FALSE);
        mbMasuPosGet(booSpace, &pos);
        home = facing = Facing(pos.x - door.x, pos.z - door.z);
        at = door;
        omAddObjEx(mbObjMan, 0x100, 0, 0, -1, WaitExec);
        if (hookF) {
            mbev_MasuMoveEndSet(MoveEnd);
        }
    }
}
