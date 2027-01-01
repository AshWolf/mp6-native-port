/* Effect animations for the space board (space.c): weather, the Ztar's curses, Rainbow Road, Lakitu
 * and the shuttle. Pictures only: nothing here changes coins, orbs, spaces or the game's random
 * numbers. Everything is made of MP6's own models and particles. */
#ifndef CUSTOM_SPACE_FX_H
#define CUSTOM_SPACE_FX_H

#include "dolphin.h"

void FxInit(void); /* board start */
void FxKill(void);

/* The weather on the four scenery planets, for as long as the board is up: Station, Rings, Airship, Moons,
 * each its centre x y z and radius. Call it from the board's process; only the first call does anything. */
void FxAmbientStart(s16 (*planet)[4]);

/* The view: pull back to see a whole planet, then return to what it was before. */
void FxViewSave(void);
void FxViewWide(HuVecF *pos, float pitch, float zoom, int time);
void FxViewRestore(int playerNo);

/* Tornado: Start, Pose each frame (k 0..1 is its height), End. */
void FxTornadoStart(const HuVecF *pos, float scale);
void FxTornadoPose(float k);
void FxTornadoEnd(void);
void FxWait(int ticks);
void FxLift(u32 playerMask, int time); /* spin players up and out of sight... */
void FxLiftEnd(u32 playerMask);        /* ...and back to normal, once they're placed */

void FxBolt(int playerNo, BOOL goldF); /* lightning on one player, waits */

void FxSandStart(int playerNo, const HuVecF *pos, const HuVecF *toward, float radius);
void FxHailStart(int playerNo, const HuVecF *pos, float radius, BOOL crystalF);
void FxTrailStart(int playerNo);
void FxStop(void); /* no more new particles; those in the air finish by themselves */

void FxSparkle(int playerNo); /* item box, crystal hail */
void FxItemBox(int playerNo); /* a ? block, then FxSparkle */
void FxMushroom(int playerNo);
void FxHit(int playerNo);     /* knocked: dust and a shake */

/* A road for an effect to run along: the point d units on from where the player stands and the way it
 * faces there (degrees); FALSE where there is no road. */
typedef BOOL (*FXPATH)(int playerNo, float d, HuVecF *out, float *yaw);
void FxChomp(int playerNo, FXPATH road);
void FxLakituDrop(int playerNo); /* lowers the player on to their space, shows them, leaves */

/* The Bob-ombs that run the four ways to travel; index 0-3 = Station, Rings, Airship, Moons. */
void FxHostCreate(int no, const HuVecF *pos, float yaw); /* stands there, idling, for as long as the board is up */
void FxHostPose(int no, const HuVecF *pos, float yaw);   /* moved with the station's turn */
void FxHostAct(int no);                                  /* a happy hop, about 30 ticks, waits */

/* A bright target marker over a space: the first call makes it, later calls hop it on; never waits. ticks: how long
 * it will stay there. */
void FxTargetShow(int file, const HuVecF *pos, float scale); /* file: the model; scale: 1 for a view of one area */
void FxTargetLock(void); /* where it is */
void FxTargetHide(void);

/* Travel. All wait until done. After an Out the player is hidden; after an In they stand on their space. */
void FxTeleportOut(int playerNo, const HuVecF *pad);
void FxCannonOut(int playerNo, const HuVecF *muzzle, float yaw); /* yaw in degrees: 0 = +z, 90 = +x */
void FxMeteorOut(int playerNo, const HuVecF *spot, BOOL iceF);   /* a burning asteroid, or a lump of ice */
void FxTeleportIn(int playerNo);
void FxFallIn(int playerNo);

/* Nightfall and dawn: call at every round's start. When the time of day has changed since the last round (never
 * on a fresh load), shows the whole Rainbow Road and sweeps each lane: stars that build it at night, that
 * dissolve it at dawn. Waits, about 1.5 s. lane: the point u (0 to 1) along lane c. roadMdl: the road's
 * mbObj, shown at night and hidden by day. SPACE_TEST_NIGHTFALL=1 plays it at the first round start. */
typedef void (*FXLANEAT)(int c, float u, HuVecF *out);
void FxRoadTurnStart(BOOL nightF, int laneNum, FXLANEAT lane, s16 roadMdl);

void FxStarIconLight(const HuVecF *pos); /* the Star's next space lights up: a column of gold; doesn't wait */
void FxPerfect(int playerNo);            /* a travel shot that hit the Star's space: a gold burst, waits 20 ticks */

/* The shuttle is one of the board's UFOs (an mbObj the caller holds still). */
void FxShuttleBoard(int playerNo, s16 ufo);
void FxShuttleLand(int playerNo, s16 ufo);

#endif
