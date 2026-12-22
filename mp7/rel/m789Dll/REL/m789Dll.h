#ifndef M789DLL_H
#define M789DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"

typedef struct M789_CAMERA_s {
    s32 bit;
    float fov;
    float near;
    float far;
    float aspect;
    float vpX;
    float vpY;
    float vpW;
    float vpH;
    float vpNear;
    float vpFar;
    HuVecF center;
    HuVecF rot;
    float zoom;
} M789_CAMERA;

typedef struct M789_CAMERA_WORK_s {
    M789_CAMERA *cam;
    s16 unk4;
    s16 unk6;
} M789_CAMERA_WORK;

typedef struct M789_CAMERA_POS_s {
    HuVecF pos;
    HuVecF up;
    HuVecF target;
} M789_CAMERA_POS;

typedef struct M789_SE_s {
    s32 num;
    float x[3];
    float y[3];
    s32 seNo;
} M789_SE;

#define M789_SE_ADD(no, px, py)                                    \
    if (lbl_1_bss_7C[no].num < 3) {                                 \
        lbl_1_bss_7C[no].x[lbl_1_bss_7C[no].num] = (px);             \
        lbl_1_bss_7C[no].y[lbl_1_bss_7C[no].num] = (py);             \
        lbl_1_bss_7C[no].num++;                                     \
    }


typedef struct M789_STAGE_s {
    s16 mdl[2];
} M789_STAGE;

typedef struct M789_PROP_s {
    s16 mdl[3];
    s16 mot[2];
    s16 curMot;
    HuVecF pos;
    HuVecF rot;
    HuVecF end;
    HuVecF bezier[4];
    s16 bzTime;
    s16 bzMax;
    HuVecF target;
    Quaternion quatStart;
    Quaternion quatEnd;
    s16 rotTime;
    s16 rotMax;
    s32 bzF;
    s32 rotF;
    s16 time;
    s16 maxTime;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s32 mode;
} M789_PROP;

typedef struct M789_PLAYER_s {
    s32 no;
    s32 partnerNo;
    s32 charNo;
    s32 grpNo;
    s32 padNo;
    s32 btnMask;
    s16 mdl;
    s16 mot[15];
    s16 curMot;
    HuVecF pos;
    HuVecF unk48;
    HuVecF rot;
    HuVecF moveTarget;
    HuVecF lookTarget;
    float rotAngle;
    float rotSpeed;
    float rotDir;
    HuVecF vel;
    s32 unk90;
    HuVecF bezier[4];
    s16 rotTime;
    s16 rotMax;
    s16 time;
    s16 maxTime;
    s16 light;
    u8 unkCE[0xDC - 0xCE];
    s32 unkDC;
    s32 comF;
    s32 comDif;
    s16 comTime;
    s16 comMax;
    s32 mode;
    s32 holdF;
    s32 unkF4;
    M789_PROP *prop;
    struct M789_PLAYER_s *partner;
    struct M789_PLAYER_s *other;
    s32 moveF;
    s32 rotF;
} M789_PLAYER;

extern M789_PLAYER *lbl_1_bss_8;
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_50;
extern HuVecF lbl_1_bss_180[2];
extern HuVecF lbl_1_bss_198[5];
extern HuVecF lbl_1_bss_1D4[8];
extern s32 lbl_1_data_2E4[15][15];
extern HuVecF lbl_1_data_7D4;
extern OMOBJMAN *lbl_1_bss_54;
extern M789_SE lbl_1_bss_7C[8];
extern OMOBJ *lbl_1_bss_234[8];
extern s16 lbl_1_bss_260;
extern OMOBJ *lbl_1_bss_264;
extern OMOBJ *lbl_1_bss_268;

void fn_1_A0(HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float t, HuVecF *out);

void fn_1_2AE4(M789_PLAYER *player, s32 mode);
void fn_1_2DB4(OMOBJ *obj);
void fn_1_35A8(void);
void fn_1_3A30(M789_PLAYER *player, HuVecF *target);
s32 fn_1_3A54(M789_PLAYER *player);
void fn_1_3CA4(M789_PLAYER *player);
s32 fn_1_3CDC(M789_PLAYER *player);
void fn_1_3CEC(M789_PLAYER *player, HuVecF *target);
s32 fn_1_3E84(M789_PLAYER *player);
void fn_1_3F14(M789_PLAYER *player);
void fn_1_3F20(M789_PLAYER *player);
void fn_1_40C8(M789_PLAYER *player);
void fn_1_40EC(M789_PLAYER *player);
s32 fn_1_4110(M789_PLAYER *player);
void fn_1_4118(M789_PLAYER *player, M789_PROP *prop);
void fn_1_4220(M789_PLAYER *player);
void fn_1_4370(M789_PLAYER *player, HuVecF *out);
void fn_1_6308(M789_PROP *work);

s16 fn_1_5624(HU3D_MODELID modelId);
void fn_1_5708(HU3D_MODELID modelId, HU3D_LLIGHTID lightId);
extern OMOBJ *lbl_1_bss_258;

extern OM_CAMERA_VIEW lbl_1_data_838[5];
extern M789_CAMERA_POS lbl_1_data_8C4[5];

typedef struct M789_EFFECT_s {
    HU3D_MODELID model0;
    HU3D_MODELID model1;
    float floorHeight;
    s32 count;
} M789_EFFECT;

typedef struct M789_PARTICLE_s {
    s32 active;
    s32 landed;
    HuVecF pos;
    HuVecF vel;
    HuVecF rot;
    HuVecF angVel;
    GXColor color;
    s32 landedFrames;
} M789_PARTICLE;

extern M789_EFFECT lbl_1_bss_270;
extern M789_PARTICLE lbl_1_bss_27C[300];
extern HuVecF lbl_1_data_A50;

void fn_1_446C(s32 no);
void fn_1_46CC(s32 no, s16 moveType, s16 time);
void fn_1_4828(void);
void fn_1_52F4(void);
void fn_1_5738(void);
void fn_1_5CD4(M789_PROP *work, HuVecF *target);
void fn_1_5F0C(M789_PROP *work, s32 mode);
void fn_1_60AC(M789_PROP *work, HuVecF *start, HuVecF *end, s32 time);
void fn_1_64A8(void);
void fn_1_6584(void);
void fn_1_66CC(void);
void fn_1_6708(HuVecF *origin, s32 count);

#endif
