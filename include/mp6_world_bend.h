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
#define MP6_BEND_CREASE_MAX 4

typedef struct {
    float x, z;       /* centre, game coordinates */
    float dx, dz, dy; /* where it drifts */
    float tilt;       /* degrees, about the game z axis */
} MP6_BEND_ISLAND;

/* A line along z the board is folded at, like a crease in a map: the land on both sides stays flat and
 * undistorted, at an angle to each other. The whole board turns so that the ground under the camera's
 * target is level: walking over the crease, one side comes down to be the floor and the other rises. */
typedef struct {
    float x, width;   /* the strip that curves */
    float angle;      /* radians, 0 = open */
    float ground;     /* height of the ground there, which keeps its length */
} MP6_BEND_CREASE;

typedef struct {
    float radius;     /* bowl radius, 0 = level */
    float flat;       /* level zone round the camera's target */
    float maxAngle;   /* radians: the furthest it curls */
    float amount;     /* islands: 0 together .. 1 adrift */
    float gap;
    int islandNum;
    MP6_BEND_CREASE crease[MP6_BEND_CREASE_MAX]; /* west to east */
    int creaseNum;
    /* The page, on top of the rest: the land past a crease (a line along z) swings up and over like the page
     * of a book, undistorted but for the crease. At pi it hangs upside down, 2 * pageRadius above the ground. */
    float pageX;      /* the crease */
    float pageAngle;  /* radians, 0 = open; above 0 the side with the larger x swings, below 0 the other */
    float pageRadius;
    float pageGround; /* ground height it closes over */
    float turn;       /* then everything turns about the z axis (radians) */
    float shift[3];   /* and moves */
    int anchorOn;     /* the point that stays put (bowl middle, home island); 0 = the camera's target */
    float anchor[3];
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
/* How much further apart the islands carry two points. */
void mp6_world_bend_drift(const float *from, const float *to, float *out);
/* Where a world point is drawn; returns 0 (point untouched) when the bend is off. */
int mp6_world_bend_point(float *x, float *y, float *z);
/* The same for a point as the camera sees it, while the bent board is being drawn (else returns 0). */
int mp6_world_bend_view(float *x, float *y, float *z);

#endif
