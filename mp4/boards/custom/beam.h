/* The lighthouse's beam (beam.c): on boards with a "place = beam" and stages with beam=. */
#ifndef CUSTOM_BOARD_BEAM_H
#define CUSTOM_BOARD_BEAM_H

#include "dolphin.h"

void BeamCreate(void); /* once the spaces and the places are read */
/* How the beam lights a point of the flat board: its colour there (0..1 each) and the way to its lamp. */
void BeamOn(const HuVecF *at, float *rgb, HuVecF *toLamp);

/* A scene (awaken.c) turns the shaft to a point of the picture, 0..1; 0 lets it go. */
void BeamPoint(const HuVecF *at, float k);

#endif
