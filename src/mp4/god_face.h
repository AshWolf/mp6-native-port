/* The eyes of Chrismouth's god, drawn on a "god" model wherever it stands (god_face.c). They are light, not part of the
 * model: without them his sockets are dark holes. */
#ifndef MP4_GOD_FACE_H
#define MP4_GOD_FACE_H

#include "dolphin.h"

/* The middle of his mask in the model's own coordinates (porting/village/awaken.py, AT): turn and scale him about it.
 * The mask is 3500 wide and 4300 high round it and faces +z. */
#define GOD_FACE_X 100.0f
#define GOD_FACE_Y 350.0f
#define GOD_FACE_Z -5600.0f

typedef struct {
    float glow;         /* 0: dark holes, nothing is drawn .. 1 */
    float lid;          /* 0 shut (a thin line of light) .. 1 open */
    float smile;        /* 0 .. 1: bent up into two bows; the lids then do nothing */
    float warm;         /* 0 a cold light .. 1 a golden one */
    float lookX, lookY; /* -1 .. 1: to the left .. right of the picture, down .. up */
} GODFACE;

/* mtx: the model's view matrix (camera x where the model stands), for its own coordinates. Call it while a 3D camera draws,
 * after the model itself: from a Hu3DHookFuncCreate() function on a later layer. It adds light, tests the depth buffer
 * and does not write to it. It sets every GX state it needs, and keeps no state of its own. */
void GodEyesDraw(Mtx mtx, const GODFACE *f);

#endif
