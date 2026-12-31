/* Stages: what a custom board looks like at each point of a party, from the "stage" lines of its
 * settings file (mod_board.h, MODBOARDSTAGE). Works with or without a board script. The web viewer
 * (porting/board_overview/stages.js in the MP4 project) reads the same lines: keep the two in step. */
#ifndef CUSTOM_BOARD_STAGES_H
#define CUSTOM_BOARD_STAGES_H

#include "dolphin.h"
#include "humath.h"
#include "../../../src/mp4/mod_board.h"
#include "mp6_world_bend.h"

/* A scene that brings in the party's last night, from a board's script; the board stays as it was until it is over. */
typedef struct {
    BOOL (*has)(const MODBOARDINFO *info); /* the board has what it needs */
    BOOL (*test)(void);                    /* test lever: it plays now */
    void (*create)(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum); /* at the end of StagesCreate */
    BOOL (*camera)(void);                  /* it has the camera */
} STAGENIGHT;

void StagesCreate(const MODBOARDINFO *info, const s16 *modelMdl, int modelNum, const STAGENIGHT *night); /* NULL: no scene */
void StagesKill(void);
BOOL StagesCameraUsed(void);                   /* a stage moves the camera */
void StagesCamera(float *pitch, float *zoom);  /* added to the camera's tilt and distance */
float StagesEye(void);                         /* how far the eye at place "eye" is open now, 0..1 */
float StagesBeam(float *knows);                 /* how bright the lamp at place "beam" is, 0..1; how much it dwells on the player */
float StagesArms(float *adrift);                /* how far the board's arms have come, 0..1, below 0 not there; how far the islands are apart */
float StagesWake(void);                        /* how far the board's loose things drift, 0..1 */
/* An event folds half the board over the other half (the page, mp6_world_bend.h); NULL ends it. */
typedef struct {
    float flatten;      /* 0..1: how much of the stage's own bowl is let down */
    float camera;       /* 0..1: how much of the camera below replaces the stage's */
    float pitch, zoom;
    HuVecF anchor;      /* the point of the board that stays put */
    float edge, angle, radius, ground, turn; /* the page */
    HuVecF shift;
} STAGEFOLD;
void StagesFoldSet(const STAGEFOLD *fold);
void StagesLevelSet(float level);              /* 0..1: how much of the bowl is let down, nothing else; 0 when done */
BOOL StagesMapViewIs(void);                    /* the whole-board map (Y) is open */
void StagesChangeTime(void);                   /* "Daytime!" and "Nighttime!": MP6's event, seen from inside the town */
void StagesLookAround(BOOL enterF);            /* mbScrollHookSet: the look-around view (X) opens, closes */
/* What that scene does to the board. */
typedef struct {
    float fold;    /* 0..1 from last turn's look to the last night's: the bowl, the sky */
    float wake;    /* what the altar's loose things do, 0..1, above 1 wilder */
    float lamp;    /* the lighthouse, 0..1 */
    float islands; /* how far the town has come apart on the whole (what its arms do with it) */
    struct {       /* each island on its own */
        float apart; /* 0..1, above 1 further than its place */
        float sag;   /* how far it has fallen */
        float rock;  /* how many degrees it leans */
    } isle[MP6_BEND_ISLAND_MAX];
} STAGESCENE;
int StagesSceneLine(void);                     /* the stage it brings in, -1 none is due */
void StagesSceneSet(const STAGESCENE *scene);  /* every tick; NULL: over, the stage is there */
const char *StageNameGet(void);                /* for scripts: the current point of the party, "" none */

#endif
