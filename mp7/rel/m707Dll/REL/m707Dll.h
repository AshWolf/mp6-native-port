#ifndef M707DLL_H
#define M707DLL_H

/* Only main.c's object has math.h's sqrtf constants (0.5, 3.0) in .rodata, so the other
   files were built without math.h: they skip it and declare the little they use. */
#ifndef M707DLL_MAIN
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#endif

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"

typedef struct M707_SE_s {
    s32 num;
    float x[3];
    float y[3];
    s32 seNo;
} M707_SE;

typedef struct M707_MOT_s {
    union {
        s16 motTbl[8];
        struct {
            s16 motTblHead[6];
            s16 winMot;
            s16 loseMot;
        };
    };
} M707_MOT;

typedef struct M707_PLAYER_s {
    s32 playerNo;
    s32 partnerNo;
    s32 charNo;
    s32 grpNo;
    s32 padNo;
    s32 unk14;
    s16 mdl;
    M707_MOT *mot;
    s16 motNo;
    s16 posIdx;
    HuVecF pos;
    HuVecF rot;
    s16 timer;
    s16 maxTimer;
    s32 score;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    struct M707_BALL_s *ball;
    s32 type;
    s32 comDif;
    s16 unk5C;
    s16 unk5E;
    float unk60;
    s32 unk64;
    s32 unk68;
    s32 mode;
    s16 light;
    GXColor color;
    s32 unk78;
    s16 unk7C;
    s16 unk7E;
} M707_PLAYER;

#define M707_MOTSET(p, idx)                                        \
    if ((p)->motNo != (p)->mot->motTbl[idx]) {                     \
        CharMotionSet((p)->charNo, (p)->mot->motTbl[idx]);         \
        (p)->motNo = (p)->mot->motTbl[idx];                        \
    }

#define M707_MOTSHIFT(p, idx)                                                                      \
    if ((p)->motNo != (p)->mot->motTbl[idx]) {                                                     \
        CharMotionShiftSet((p)->charNo, (p)->mot->motTbl[idx], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);    \
        (p)->motNo = (p)->mot->motTbl[idx];                                                        \
    }

#define M707_SIDE_MOT(p) (((p)->playerNo < (p)->partnerNo) ? 3 : 2)

typedef struct M707_CAMERA_s {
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
} M707_CAMERA;

typedef struct M707_CAMERA_WORK_s {
    M707_CAMERA *cam;
    s16 unk4;
    s16 unk6;
} M707_CAMERA_WORK;

typedef struct M707_CAMERA_TBL_s {
    HuVecF center;
    HuVecF rot;
    float zoom;
} M707_CAMERA_TBL;

typedef struct M707_STAGE_s {
    s16 mdl0;
    s16 camMdl[4];
    s16 mdlA;
    s16 mdlC;
    s16 mdlE;
    s16 mdl10;
    s16 mdl12;
    s16 mdl14;
    s16 mdl16;
    s16 mdl18;
    s16 mdl1A;
    s32 mode;
    s32 camState[4];
} M707_STAGE;

#define M707_SE_ADD(no, px, py)                                    \
    if (lbl_1_bss_C[no].num < 3) {                                 \
        lbl_1_bss_C[no].x[lbl_1_bss_C[no].num] = (px);             \
        lbl_1_bss_C[no].y[lbl_1_bss_C[no].num] = (py);             \
        lbl_1_bss_C[no].num++;                                     \
    }

typedef struct M707_BALL_s {
    s16 mdl;
    s16 time;
    s16 maxTime;
    HuVecF pos;
    Mtx mtx;
    s32 side;
    s32 mode;
    HuVecF rot;
    s16 unk58;
    s16 unk5A;
    s32 motFlag;
} M707_BALL;

void fn_1_A0(OMOBJ *obj);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_5F0(s16 mode, s16 frameNo);
void fn_1_660(s16 mode, s16 frameNo);
void fn_1_6A0(s16 mode, s16 frameNo);
void fn_1_74C(s16 mode, s16 frameNo);
void fn_1_750(s16 mode, s16 frameNo);
void fn_1_79C(s16 mode, s16 frameNo);
void fn_1_C10(s16 mode, s16 frameNo);
void fn_1_FAC(s16 mode, s16 frameNo);
void fn_1_FDC(s16 mode, s16 frameNo);
void fn_1_1014(s32 no);
void fn_1_114C(void);
void fn_1_186C(void);
s32 fn_1_18AC(void);
void fn_1_21A8(OMOBJ *obj);
void fn_1_2344(void);
void fn_1_25B8(void);
void fn_1_2974(s32 arg0, s32 arg1, s32 arg2);
void fn_1_29AC(void);
void fn_1_2E98(HuVecF *pos);
void fn_1_2588(s32 no, s32 mode);
void fn_1_2BB4(u32 *flags);
void fn_1_39A0(M707_BALL *ball, s32 mode);
void fn_1_3ACC(void);
void fn_1_3C88(M707_BALL *ball, s32 flag);
void fn_1_45D8(OMOBJ *obj);
void fn_1_4A1C(OMOBJ *obj);
void fn_1_4EB4(void);
void fn_1_45AC(M707_PLAYER *player, s32 mode);
void fn_1_5094(M707_PLAYER *player);
void fn_1_535C(M707_PLAYER *player);
void fn_1_5368(M707_PLAYER *player, s32 arg1);
void fn_1_5E70(void);

typedef struct M707_GRP_WORK_s {
    s32 grpNo;
    s32 unk4;
    M707_PLAYER *player[2];
    M707_BALL *unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} M707_GRP_WORK;

void fn_1_380(void **out);
void fn_1_1448(void);
void fn_1_18BC(OMOBJ *obj);
s32 fn_1_2F10(void);
s16 fn_1_2F38(HU3D_MODELID mdl);
void fn_1_301C(OMOBJ *obj);
void fn_1_3028(M707_BALL *ball);
void fn_1_3A14(M707_BALL *ball, Mtx mtx);
void fn_1_3D08(M707_PLAYER *player);
void fn_1_4AD8(OMOBJ *obj);
void fn_1_4CA0(OMOBJ *obj);
void fn_1_5018(M707_PLAYER *player, M707_BALL *ball);
void fn_1_52B4(M707_PLAYER *player, s32 arg1);
void fn_1_5540(OMOBJ *obj);
void fn_1_56C8(OMOBJ *obj);
void fn_1_5A7C(OMOBJ *obj);

extern float lbl_1_data_0[4][2];
extern s32 lbl_1_data_20;
extern MGSEQ_PARAM lbl_1_data_24;
extern M707_CAMERA_TBL lbl_1_data_50[1];
extern HuVecF lbl_1_data_80;
extern HuVecF lbl_1_data_8C[2];
extern HuVecF lbl_1_data_A4[2];
extern float lbl_1_data_BC;
extern s32 lbl_1_data_118[12][8];
extern HuVecF lbl_1_data_298[2];
extern s32 lbl_1_data_2DC[4];
extern float lbl_1_data_2EC[4];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern M707_SE lbl_1_bss_C[11];
extern s32 lbl_1_bss_174;
extern s32 lbl_1_bss_178[8];
extern HUSPR_GROUPID lbl_1_bss_1A8[4];
extern s32 lbl_1_bss_1B0;
extern s32 lbl_1_bss_1B4;
extern HuVecF lbl_1_bss_1C0;
extern s16 lbl_1_bss_1CC;
extern OMOBJ *lbl_1_bss_200[4];
extern OMOBJ *lbl_1_bss_1E0[8];
extern OMOBJ *lbl_1_bss_1D8[2];
extern OMOBJ *lbl_1_bss_1D0[2];
extern OMOBJ *lbl_1_bss_1B8;
extern MGSCORE *lbl_1_bss_198[4];
extern OMOBJMAN *lbl_1_bss_170;
extern OMOBJ *lbl_1_bss_16C;

#endif
