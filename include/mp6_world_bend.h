/* World bend: everything the 3D camera draws can be folded up round the point it looks at, and split
 * into floating islands, in the vertex shader (Aurora GXSetWorldBend). Only the picture changes:
 * spaces, players and the camera keep their ordinary flat coordinates.
 *
 * The bowl is level within `flat` of the camera's target, then curls up with radius `radius` to both
 * sides and away from the camera. Islands move every point with its nearest island and blend between
 * two across `gap`; the island under the target stays where it is and the others move round it.
 *
 * With `fixed`, the bowl stays in one place on the board instead: its shape never changes as the target
 * moves. The whole board turns so that the ground under the target is level, as if the bowl rolled. */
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
    float amount;     /* islands: 0 together .. 1 adrift */
    float gap;
    int islandNum;
    int fixed;        /* the bowl's middle stays at `centre` */
    float centre[3];
    float follow;     /* fixed: how much of the way its middle comes along with the target, 0..1 */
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
    /* A point goes with the island whose centre is nearest, or as a grid over the board says (x and z of its corner, cell
     * size, cells a row, rows): in each cell three island numbers of 5 bits and how much the second and the third have of
     * the ground there, 8 bits each. So what stands on the land can stay whole while the ground between it stretches. */
    const unsigned int *grid;
    float gridX, gridZ, gridCell;
    int gridW, gridH;
} MP6_WORLD_BEND;

void mp6_world_bend_set(const MP6_WORLD_BEND *bend); /* NULL = off */
/* Hu3DExec: after each Hu3DCameraSet, and at the end of that camera. */
void mp6_world_bend_camera(int camera, float (*view)[4]);
void mp6_world_bend_end(void);
/* Called once a picture before the board's camera draws anything, with the bend that picture gets: to place what stands
 * on the bent ground (NULL = nothing). Not a layer hook: each camera's layer 0 already has one of the game's own
 * (board/camera.c: lights, depth), and Hu3DLayerHookSet would replace all of them. */
void mp6_world_bend_place(void (*func)(void));
/* A model that stays level (skies, things beyond the board), by HU3D model id, until it is killed.
 * Hu3DExec and Hu3DDrawPost call _model before (1) and after (0) each model they draw. */
void mp6_world_bend_level(int model);
/* A model the game places by where it should be on the screen (Hu3D2Dto3D, mbPos2Dto3D: result numbers, portraits):
 * not bent either, until it is killed. Points on the screen are looked up where they are drawn, so such a
 * model still stands over whatever it belongs to. _hold does the same for part of a hook's drawing. */
void mp6_world_bend_straight(int model, int on);
void mp6_world_bend_hold(int on);
/* Models with a place of their own (players, orbs, people) move in one piece, the board's own ones vertex by vertex. A hook
 * that draws many things (the spaces): what it draws from here on is one piece that stands at x, z. */
void mp6_world_bend_piece(float x, float z);
/* The draw queue: which piece a queued object belongs to, to be asked again when it is drawn. */
void mp6_world_bend_defer(int slot);
void mp6_world_bend_deferred(int slot, int begin);
void mp6_world_bend_model(int model, int begin);
/* How much further apart the islands carry two points. */
void mp6_world_bend_drift(const float *from, const float *to, float *out);
/* Where a world point is drawn; returns 0 (point untouched) when the bend is off. */
int mp6_world_bend_point(float *x, float *y, float *z);
/* The same for a point as the camera sees it, while the bent board is being drawn (else returns 0). */
int mp6_world_bend_view(float *x, float *y, float *z);
/* 1 while what is drawn next gets bent (mp6_native_draw.c). */
int mp6_world_bend_drawing(void);

#endif
