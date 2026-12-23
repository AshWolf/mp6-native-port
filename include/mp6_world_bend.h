/* World bend: everything the 3D camera draws can be folded up round the point it looks at, and split
 * into floating islands, in the vertex shader (Aurora GXSetWorldBend). Only the picture changes:
 * spaces, players and the camera keep their ordinary flat coordinates.
 *
 * The bowl is level within `flat` of the camera's target, then curls up with radius `radius` to both
 * sides and away from the camera. Islands move every point with its nearest island and blend between
 * two across `gap`; the island under the target stays where it is and the others move round it. */
#ifndef MP6_WORLD_BEND_H
#define MP6_WORLD_BEND_H

#define MP6_BEND_ISLAND_MAX 32

typedef struct {
    float x, z;       /* centre, game coordinates */
    float dx, dz, dy; /* where it drifts */
    float tilt;       /* degrees, about the game z axis */
} MP6_BEND_ISLAND;

typedef struct {
    float radius;     /* bowl radius, 0 = level */
    float flat;       /* level zone round the camera's target */
    float maxAngle;   /* radians: the furthest it curls */
    float lift;       /* the camera looks this far above the point the bowl is built round */
    float amount;     /* islands: 0 together .. 1 adrift */
    float gap;
    int islandNum;
    MP6_BEND_ISLAND island[MP6_BEND_ISLAND_MAX];
} MP6_WORLD_BEND;

void mp6_world_bend_set(const MP6_WORLD_BEND *bend); /* NULL = off */
/* Hu3DExec: after each Hu3DCameraSet, and at the end of that camera. */
void mp6_world_bend_camera(int camera, float (*view)[4]);
void mp6_world_bend_end(void);
/* A model that stays level (skies, things beyond the board), by HU3D model id; cleared by set(NULL).
 * Hu3DExec calls _model before (1) and after (0) each model it draws. */
void mp6_world_bend_level(int model);
void mp6_world_bend_model(int model, int begin);
/* Where a world point is drawn; returns 0 (point untouched) when the bend is off. */
int mp6_world_bend_point(float *x, float *y, float *z);

#endif
