#ifndef _REL_CAMLIB_H
#define _REL_CAMLIB_H
/* Types of the camera / light / fog / sound helper library that m738, m742, m770, m706,
   m769, m771, m772, m773 and m774 each carry in their own b.c (first written in
   src/REL/m738Dll/b.c, which keeps its own M738_ names). */
#include "game/object.h"

/* Camera view: position, rotation and zoom distance (0x1C) */
typedef struct CamLibCamView_s {
    HuVecF pos;
    HuVecF rot;
    float zoom;
} CAMLIB_CAMVIEW;

/* One camera of the camera object (0xB8) */
typedef struct CamLibCam_s {
    s32 animOn; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 mdlId; /* 0x08 */
    CAMLIB_CAMVIEW view; /* 0x0C */
    CAMLIB_CAMVIEW view2; /* 0x28 */
    HuVecF pos; /* 0x44 */
    HuVecF up; /* 0x50 */
    HuVecF target; /* 0x5C */
    float fov; /* 0x68 */
    float near; /* 0x6C */
    float far; /* 0x70 */
    float aspect; /* 0x74 */
    float vpX; /* 0x78 */
    float vpY; /* 0x7C */
    float vpW; /* 0x80 */
    float vpH; /* 0x84 */
    float scX; /* 0x88 */
    float scY; /* 0x8C */
    float scW; /* 0x90 */
    float scH; /* 0x94 */
    s32 mode; /* 0x98 */
    s32 time; /* 0x9C */
    float speed; /* 0xA0 */
    s32 unkA4; /* 0xA4 */
    float unkA8; /* 0xA8 */
    u8 padAC[0xC];
} CAMLIB_CAM;

typedef struct CamLibCamWork_s {
    u32 camBit; /* 0x00 */
    float shadowDist; /* 0x04 */
    float shadowFov; /* 0x08 */
    HuVecF lightDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    void (*hook)(OMOBJ *obj, s32 bit, s32 camNo); /* 0x1C */
    CAMLIB_CAM cam[16]; /* 0x20 */
    s32 mode; /* 0xBA0 */
    s32 time; /* 0xBA4 */
} CAMLIB_CAMWORK;

typedef void (*CAMLIB_CAMHOOK)(OMOBJ *obj, s32 arg, s32 camNo);

#endif
