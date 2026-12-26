/* Boo on a custom board, from the settings file's "boo = x y" (the space, Blender) and "place = boo | x y z"
 * (where it comes out). As on MP6's own two Boo boards (w01Dll, w05Dll) it is met in passing and only at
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
#include "game/process.h"
#include "datadir_enum.h"
#include "msm_se.h"
#include <math.h>

#include "boo.h"
#include "happenings.h"
#include "stages.h"

#define BOO_PI 3.14159265f
#define BOO_SCALE 2.0f
#define BOO_LIFT 125.0f  /* above the player's feet, as in MP6's scene */
#define BOO_NEAR 300.0f  /* from the player, as in MP6's scene, or most of the way if it is closer */
#define BOO_TICKS 80
#define BOO_FADE_LAYER 3
#define BOO_LEVEL 40 /* ticks: the bowl comes back up */

extern int mbBGRead(int dataNum);
extern void mbBGReadWait(int readId);
extern void mbev_CapCallTeresa(int playerNo, int masuId);
extern void mbev_CapTeresaFadeCreate(int objectId);
extern void mbev_CapTeresaFadeSet(float alpha);
extern void mbev_CapTeresaFadeKill(int objectId);
extern void mbWipeDissolveFadeOutTime(int ticks);
extern HuVecF *mp6_boo_at; /* board/capspecial.c patch: where the scene puts Boo; NULL: MP6's own way */

static s16 booSpace;
static HuVecF door;

s16 BooSpaceGet(void)
{
    return booSpace;
}

void BooMeet(int playerNo, s16 masuId)
{
    int motion[4] = { DATANUM(DATA_capsuleshop, 9), DATANUM(DATA_capsuleshop, 11), DATANUM(DATA_capsuleshop, 10), -1 };
    HuVecF player, to;
    MBMODELID boo;
    float x, z, dist, turn;
    int read, i;

    if (GwSystem.curTime == 0) {
        return;
    }
    mbPlayerPosGet(playerNo, &player);
    x = door.x - player.x;
    z = door.z - player.z;
    dist = hypotf(x, z);
    if (dist < 1.0f) {
        dist = 1.0f;
    }
    turn = atan2f(x, z) * 180.0f / BOO_PI;
    to.x = player.x + x / dist * (dist * 0.7f < BOO_NEAR ? dist * 0.7f : BOO_NEAR);
    to.y = player.y + BOO_LIFT;
    to.z = player.z + z / dist * (dist * 0.7f < BOO_NEAR ? dist * 0.7f : BOO_NEAR);

    mbMoveNumDispSet(playerNo, FALSE);
    read = mbBGRead(DATA_capsuleshop);
    if (read != -1) {
        mbBGReadWait(read);
    }
    boo = mbObjCreate(DATANUM(DATA_capsuleshop, 8), motion, TRUE);
    mbObjMotionSet(boo, 1, HU3D_MOTATTR_LOOP);
    mbObjPosSetV(boo, &door);
    mbObjRotSet(boo, 0.0f, turn + 180.0f, 0.0f);
    mbObjLayerSet(boo, BOO_FADE_LAYER);
    mbev_CapTeresaFadeCreate(boo);
    mbev_CapTeresaFadeSet(0.0f);
    mbAudFXPlay(MSM_SE_BRD00_142);
    mbPlayerRotateStart(playerNo, (s16)turn, 15);
    for (i = 0; i <= BOO_TICKS; i++) {
        float t = (float)i / BOO_TICKS, e = HappeningEase(i, BOO_TICKS), size = BOO_SCALE * (0.35f + 0.65f * e);
        HuVecF pos;

        pos.x = door.x + (to.x - door.x) * e;
        pos.y = door.y + (to.y - door.y) * e + 14.0f * sinf(t * BOO_PI * 3.0f) * (1.0f - t);
        pos.z = door.z + (to.z - door.z) * e;
        StagesLevelSet(e); /* the later nights' bowl would hold scenery up before the close camera */
        mbObjPosSetV(boo, &pos);
        mbObjScaleSet(boo, size, size, size);
        mbev_CapTeresaFadeSet(255.0f * (t * 2.0f < 1.0f ? t * 2.0f : 1.0f));
        if (i == 20) {
            mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0); /* startled, as on Castaway Bay */
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOutTime(1);
    mbev_CapTeresaFadeKill(boo);
    mbObjKill(boo);
    mp6_boo_at = &to;
    mbev_CapCallTeresa(playerNo, masuId);
    mp6_boo_at = NULL;
    for (i = 1; i <= BOO_LEVEL; i++) {
        StagesLevelSet(1.0f - HappeningEase(i, BOO_LEVEL));
        HuPrcVSleep();
    }
    mbMoveNumDispSet(playerNo, TRUE);
}

/* mbev_MasuMoveEndSet: after each step, the last one included. */
static int MoveEnd(int playerNo, s16 masuId)
{
    if (masuId == booSpace && GwSystem.curTime != 0) {
        OSReport("[BOO] player %d on space %d, turn %d\n", playerNo, masuId, GwSystem.turnNo);
        BooMeet(playerNo, masuId);
    }
    return 0;
}

void BooCreate(const MODBOARDINFO *info)
{
    float best = 200.0f;
    int num = mbMasuRawNumGet(), i;

    booSpace = 0;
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
    OSReport("[BOO] met on space %d\n", booSpace);
    if (booSpace != 0) {
        mbev_MasuMoveEndSet(MoveEnd);
    }
}
