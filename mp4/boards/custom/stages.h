/* Stages: what a custom board looks like at each point of a party, from the "stage" lines of its
 * settings file (mod_board.h, MODBOARDSTAGE). Works with or without a board script. The web viewer
 * (porting/board_overview/stages.js in the MP4 project) reads the same lines: keep the two in step. */
#ifndef CUSTOM_BOARD_STAGES_H
#define CUSTOM_BOARD_STAGES_H

#include "dolphin.h"
#include "../../../src/mp4/mod_board.h"

void StagesCreate(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum);
void StagesKill(void);
BOOL StagesCameraUsed(void);                   /* a stage moves the camera */
void StagesCamera(float *pitch, float *zoom);  /* added to the camera's tilt and distance */
/* An event folds the board further, amount 0 (the stage as it is) .. 1: a bowl that may close overhead
 * (radius, level zone), camera pitch and distance, and how far above the ground the camera looks. */
void StagesFoldOver(float amount, float radius, float level, float pitch, float zoom, float lift);
BOOL StagesMapViewIs(void);                    /* the whole-board map (Y) is open */
void StagesLookAround(BOOL enterF);            /* mbScrollHookSet: the look-around view (X) opens, closes */
const char *StageNameGet(void);                /* for scripts: the current point of the party, "" none */

#endif
