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

/* The shuttle is one of the board's UFOs (an mbObj the caller holds still). */
void FxShuttleBoard(int playerNo, s16 ufo);
void FxShuttleLand(int playerNo, s16 ufo);

#endif
