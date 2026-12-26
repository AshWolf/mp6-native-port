#include "REL/m711DLL.h"
#include "mp6_ppc_math.h"
void __construct_array(void *block, void (*ctor)(void *), void *dtor, u32 size, u32 num);
#include "REL/m711DLL_vec.h"
#include "game/mg/score.h"

/* m711: a goomba minigame (models kuribo1..kuribo19). This is an engine REL (see lib.c); the
 * game code below is the minigame itself, seven files split at the .ctors static inits
 * (55C, 2DFC, 2F14, 44A4, 628C, AD08, E6A0) kept in one C file. Written from the asm (all-C
 * first), with the helpers it shares with m756 ported from there. */

static inline void *M711_VecData(M711_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M711_VecFree(M711_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_12CF4(data);
}

#define M711_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M711_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M711_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M711_SETSTATE(obj, lbl)      \
    {                                \
        M711_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* Angles: degrees to the 16-bit angle unit and back. */
#define M711_DEG2ANG 182.04444444444445
#define M711_ANG2DEG 0.0054931640625





extern M711_LINKNODE lbl_1_bss_3B4; /* the event listeners (lib.c) */

/* ---- types ---- */

/* The minigame object: core, script thread, object manager, the best record and the record
 * display. */
typedef struct M711_GAME_s {
    M711_MGCORE core; /* 0x000 */
    M711_THREAD thread; /* 0x030 */
    M711_GOBJMAN man; /* 0x368 */
} M711_GAME; /* 0x398 */



/* The goomba ring on the stage (0x20, lbl_1_bss_C): a listener with the goombas' motions,
 * the goomba model they copy and the stage model with their spots (kuribo1..kuribo14). */
typedef struct M711_RING_s {
    M711_LISTENER listener; /* 0x00 */
    M711_VECTOR motions; /* 0x10: s16 joint motion ids (0 idle, 1 once, 2 loop) */
    M711_MODEL model; /* 0x1C: the goomba */
    M711_MODEL stage; /* 0x1E */
} M711_RING;

/* A goomba standing on one of the 20 spots of the stage (0x3C, in the list at lbl_1_bss_1D4),
 * facing the far camera, with a shadow drawn by a hook. Hidden until the play starts. */
typedef struct M711_GOOMBA_s {
    M711_LINKNODE node; /* 0x00 */
    M711_PTMF state; /* 0x08 */
    s32 motion; /* 0x14: index of the motion playing, -1 at first */
    M711_MODEL model; /* 0x18 */
    s16 shadow; /* 0x1A: hook model */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    s32 frame; /* 0x34 */
    s32 timer; /* 0x38 */
} M711_GOOMBA; /* 0x3C */


/* The effect sprites (0x18, lbl_1_bss_14): two particle sprites. */
typedef struct M711_SPRITES_s {
    M711_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[2]; /* 0x10 */
} M711_SPRITES;

/* A spray of particles thrown up and falling (0x28, in the list at lbl_1_bss_30C). */
typedef struct M711_SPRAY_s {
    M711_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 unk24; /* 0x24 */
} M711_SPRAY;

/* A white streak flying past the camera (0x28, in the list at lbl_1_bss_290), drawn by its
 * hook as a thin triangle along its velocity; deleted after 64 frames. (Same list code as
 * m756's ripples, hence the type name.) */
typedef struct M711_RIPPLE_s {
    M711_LINKNODE node; /* 0x00 */
    M711_MODEL model; /* 0x08: drawn by its hook */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 frame; /* 0x24 */
} M711_RIPPLE;
typedef M711_RIPPLE M711_STREAK;




/* One player's score box (0x28). */
typedef struct M711_SCOREENT_s {
    HUSPR_GROUPID box; /* 0x00 */
    u8 pad2[2];
    MGSCORE *score; /* 0x04 */
    u8 win; /* 0x08 */
    u8 pad9[3];
    s32 charNo; /* 0x0C */
    s32 value; /* 0x10: coins */
    float boxX; /* 0x14 */
    float boxY; /* 0x18 */
    float numX; /* 0x1C */
    float numY; /* 0x20 */
    float width; /* 0x24 */
} M711_SCOREENT;



/* The water under the course (0x130, lbl_1_bss_14): the frame drawn so far, bent by two
   scrolling ripple layers. */
typedef struct M711_WATER_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL model; /* 0x10: drawn by its hook */
    u8 pad12[2];
    GXTexObj screenTex; /* 0x14 */
    GXTexObj rippleTex; /* 0x34 */
    M711_VECTOR screenBuf; /* 0x54: u8 */
    void *rippleData; /* 0x60 */
    ANIMDATA *rippleAnim; /* 0x64 */
    Mtx mtx[4]; /* 0x68 */
    float scrollX; /* 0x128 */
    float scrollY; /* 0x12C */
} M711_WATER;


/* ---- prototypes ---- */
/* A particle effect (0x10) in one of the effect lists (as in m748 and m779). */
typedef struct M711_EFFECT_s {
    M711_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    s32 unkC; /* 0x0C */
} M711_EFFECT;
typedef M711_EFFECT M711_CATCHFX;


/* The four coin boxes (0xB4, lbl_1_bss_10), shown from the play on. */
typedef struct M711_SCORES_s {
    M711_LISTENER listener; /* 0x00 */
    u8 shown; /* 0x10 */
    u8 pad11[3];
    M711_SCOREENT ent[4]; /* 0x14 */
} M711_SCORES;


/* The camera director (0x540, lbl_1_bss_24): plays the course camera motions; during play it
 * follows motion MP7_DATANUM(0x5A0009) along a path sampled into 101 points and sends goombas flying in
 * front of it. finished is set when the play motion ends. */
typedef struct M711_CAMDIR_s {
    M711_LISTENER listener; /* 0x00 */
    M711_CAMERA cam; /* 0x10 */
    u8 active; /* 0x34: throws goombas */
    u8 finished; /* 0x35 */
    u8 pad36[2];
    s32 frame; /* 0x38 */
    M711_PTMF state; /* 0x3C */
    s32 unk48; /* 0x48 */
    s16 motion; /* 0x4C */
    u8 pad4E[2];
    M711_SHADOW *shadow; /* 0x50 */
    HuVecF path[101]; /* 0x54: camera points along the play motion */
    float maxTime; /* 0x510 */
    float endTime; /* 0x514: motion time where the camera drops to 270 */
    M711_DEBUGCAM debug; /* 0x518 */
} M711_CAMDIR; /* 0x540 */

extern M711_CAMDIR *lbl_1_bss_24;
extern void *lbl_1_data_17C[5]; /* the listener base vtable (file 2) */
int printf(const char *fmt, ...);
extern M711_SPRITES *lbl_1_bss_14;

/* The course (0x28, lbl_1_bss_20): eight models, the distance fog, and the splash the
 * players make when they drop into the water at the end. */
typedef struct M711_COURSE_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL models[8]; /* 0x10: [4] is the splash */
    u8 splashed; /* 0x20 */
    u8 pad21[3];
    s32 frame; /* 0x24 */
} M711_COURSE;

/* A player (0xF4, in the list at lbl_1_bss_2F8). During the play the player moves on a
 * plane (pos.x and pos.y) that the camera carries along the course, and dodges or grabs
 * what comes at them; score is the coins collected. */
typedef struct M711_RIDER_s {
    M711_LINKNODE node; /* 0x00 */
    u8 winner; /* 0x08 */
    u8 pad9[3];
    s32 padNo; /* 0x0C: -1 for a computer player */
    HuVecF startPos; /* 0x10 */
    HuVecF dispPos; /* 0x1C: where the model is drawn */
    HuVecF pos; /* 0x28: on the plane in front of the camera */
    HuVecF prevPos; /* 0x34 */
    HuVecF vel; /* 0x40: pos - prevPos */
    HuVecF move; /* 0x4C */
    HuVecF basePos; /* 0x58: in the world, before and after the play */
    HuVecF rot; /* 0x64 */
    M711_PTMF state; /* 0x70 */
    s32 no; /* 0x7C */
    s32 charNo; /* 0x80 */
    s32 motion; /* 0x84 */
    s32 comDif; /* 0x88 */
    M711_MODEL chr; /* 0x8C */
    u8 pad8E[2];
    s32 phase; /* 0x90: 0 waiting, 1 flying to the plane, 2 playing, 3 leaving it, 4 falling, 5 the jump into the water */
    s32 frame; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 endFrame; /* 0x9C: when the play ends */
    s32 score; /* 0xA0 */
    float yawOfs; /* 0xA4: leaning into a turn */
    s32 vibSmall; /* 0xA8 */
    s32 vibBig; /* 0xAC */
    HuVecF jumpVel; /* 0xB0 */
    float riseVel; /* 0xBC */
    s32 timer; /* 0xC0 */
    s32 timer2; /* 0xC4 */
    s32 comTimer; /* 0xC8: until the computer picks a new plan */
    s32 comMode; /* 0xCC */
    HuVecF comTarget; /* 0xD0 */
    float fallSpeed; /* 0xDC */
    s32 sparkleTimer; /* 0xE0 */
    s32 dustTimer; /* 0xE4 */
    M711_VECTOR motions; /* 0xE8: s16 */
} M711_RIDER; /* 0xF4 */

extern M711_COURSE *lbl_1_bss_20;
extern M711_SCORES *lbl_1_bss_10; /* the score boxes (file 7) */
s32 fn_1_CC44(HuVecF *pos);
s32 fn_1_D7F0(HuVecF *from, HuVecF *pos);
s32 fn_1_D954(HuVecF *from, HuVecF *at, HuVecF *pos);
void fn_1_DBCC(HuVecF *pos, s32 no);

typedef struct M711_XY_s {
    float x;
    float y;
} M711_XY;

/* Something that comes at the players (0x44, in the list at lbl_1_bss_378): a coin, a coin
 * bag or a bomb, placed on the plane where the camera will be at time. */
typedef struct M711_ITEM_s {
    M711_LINKNODE node; /* 0x00 */
    M711_PTMF state; /* 0x08 */
    M711_MODEL model; /* 0x14 */
    u8 pad16[2];
    s32 kind; /* 0x18: 0-2 coins, 3 the bag, 4 the bomb */
    HuVecF pos; /* 0x1C: in the world */
    HuVecF planePos; /* 0x28: on the plane */
    u8 caught; /* 0x34 */
    u8 touched; /* 0x35 */
    u8 pad36[2];
    float bestDist; /* 0x38: of the closest player, on screen */
    s32 catcher; /* 0x3C: that player */
    float time; /* 0x40: when the camera passes it */
} M711_ITEM;

/* The things that come (0x20, lbl_1_bss_18): one model of each kind to copy. */
typedef struct M711_ITEMS_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL models[5]; /* 0x10 */
    u8 pad1A[6];
} M711_ITEMS;

static inline float M711_CamMaxTime(M711_CAMDIR *cam)
{
    return cam->maxTime;
}

extern int __float_nan[];
extern int __float_huge[];

static inline double M711_Sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

/* data */
extern void *lbl_1_data_0[12];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern M711_RING *lbl_1_bss_C;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_38;
extern HuVecF lbl_1_bss_3C[33];
extern M711_DTORLINK lbl_1_bss_1C8;
extern M711_LINKNODE lbl_1_bss_1D4;
extern u8 lbl_1_bss_1DC;
extern char *lbl_1_data_DC[20];
extern M711_PTMF lbl_1_data_12C;
extern M711_PTMF lbl_1_data_138;
extern M711_PTMF lbl_1_data_144;
extern M711_PTMF lbl_1_data_150;
extern M711_PTMF lbl_1_data_15C;
extern void *lbl_1_data_168[5];
extern const s32 lbl_1_rodata_98;
extern s32 lbl_1_bss_1E0;
extern s32 lbl_1_bss_1E4;
extern s32 lbl_1_bss_1E8;
extern M711_FITTARGET lbl_1_bss_1F0[4];
extern s16 lbl_1_bss_232;
extern M711_PTMF lbl_1_data_208;
extern M711_PTMF lbl_1_data_214;
extern M711_PTMF lbl_1_data_220;
extern M711_PTMF lbl_1_data_22C;
extern M711_PTMF lbl_1_data_254;
extern M711_PTMF lbl_1_data_260;
extern M711_PTMF lbl_1_data_26C;
extern M711_PTMF lbl_1_data_278;
extern void *lbl_1_data_284[5];
extern const M711_CAMQUAT lbl_1_rodata_B0;
extern const HuVecF lbl_1_rodata_CC;
extern const HuVecF lbl_1_rodata_10C;
extern M711_DTORLINK lbl_1_bss_238;
extern M711_LINKNODE lbl_1_bss_244;
extern float lbl_1_bss_24C;
extern s8 lbl_1_bss_250;
extern M711_DTORLINK lbl_1_bss_254;
extern M711_LINKNODE lbl_1_bss_260;
extern float lbl_1_bss_268;
extern s8 lbl_1_bss_26C;
extern M711_DTORLINK lbl_1_bss_270;
extern M711_LINKNODE lbl_1_bss_27C;
extern M711_DTORLINK lbl_1_bss_284;
extern M711_LINKNODE lbl_1_bss_290;
extern const u32 lbl_1_rodata_128[2];
extern const HuVecF lbl_1_rodata_148;
extern const HuVecF lbl_1_rodata_178;
extern const u32 lbl_1_rodata_184[9];
extern void *lbl_1_data_2D0[6];
extern void *lbl_1_data_2E8[6];
extern s32 lbl_1_bss_298;
extern s32 lbl_1_bss_29C;
extern s32 lbl_1_bss_2A0;
extern struct M711_RIDER_s *lbl_1_bss_2A4;
extern Mtx lbl_1_bss_2A8;
extern HuVecF lbl_1_bss_2D8;
extern float lbl_1_bss_2E4;
extern u8 lbl_1_bss_2E8;
extern M711_DTORLINK lbl_1_bss_2EC;
extern M711_LINKNODE lbl_1_bss_2F8;
extern M711_PTMF lbl_1_data_300;
extern M711_PTMF lbl_1_data_30C;
extern M711_PTMF lbl_1_data_318;
extern M711_PTMF lbl_1_data_324;
extern M711_PTMF lbl_1_data_330;
extern M711_PTMF lbl_1_data_33C;
extern M711_PTMF lbl_1_data_348;
extern const HuVecF lbl_1_rodata_2C0;
extern double lbl_1_bss_300;
extern s8 lbl_1_bss_308;
extern float lbl_1_bss_30C;
extern s8 lbl_1_bss_310;
extern s32 lbl_1_data_354[4][16];
extern u8 lbl_1_data_454[4][5];
extern void *lbl_1_data_4E0[6];
extern const M711_XY lbl_1_rodata_3C0[4];
extern M711_WATER *lbl_1_bss_1C;
extern u8 lbl_1_data_4F8;
extern void *lbl_1_data_4FC[5];
extern const u16 lbl_1_rodata_400[2];
extern const GXColor lbl_1_rodata_404;
extern const float lbl_1_rodata_44C[3][2][3];
extern const GXVtxDescList lbl_1_rodata_494[];
extern const GXVtxAttrFmtList lbl_1_rodata_4B4[5];
extern M711_ITEMS *lbl_1_bss_18;
extern M711_CAMDIR *lbl_1_bss_318;
extern Mtx lbl_1_bss_31C;
extern HuVecF lbl_1_bss_34C;
extern HuVecF lbl_1_bss_358;
extern s32 lbl_1_bss_364;
extern float lbl_1_bss_368;
extern M711_DTORLINK lbl_1_bss_36C;
extern M711_LINKNODE lbl_1_bss_378;
extern void *lbl_1_data_564[5];
extern const float lbl_1_rodata_6A0[5];
extern const HuVecF lbl_1_rodata_6B4;
extern const s32 lbl_1_rodata_6E0[35];
extern M711_PTMF lbl_1_data_540;
extern M711_PTMF lbl_1_data_54C;
extern M711_PTMF lbl_1_data_558;
extern const s32 lbl_1_rodata_7AC[5];

/* prototypes */
M711_GAME *fn_1_0(M711_GAME *game);
M711_GAME *fn_1_68(M711_GAME *game, s16 del);
void fn_1_F4(M711_GAME *game);
void fn_1_244(M711_GAME *game);
void fn_1_280(M711_GAME *game);
void fn_1_3B8(M711_GAME *game);
u8 fn_1_4E4(M711_GAME *game);
void fn_1_520(M711_GAME *game);
void fn_1_524(M711_GAME *game);
float fn_1_548(float sec);
void fn_1_55C(void);
void fn_1_5F8(void *thread);
void fn_1_600(void *thread, s16 del);
M711_RING *fn_1_608(M711_RING *ring);
M711_MODEL *fn_1_904(M711_MODEL *model, s16 del);
M711_VECTOR *fn_1_964(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_9F8(M711_VECTOR *vec, s16 del);
s16 fn_1_A84(M711_RING *ring, u32 dataNum);
M711_RING *fn_1_B1C(M711_RING *ring, s16 del);
void fn_1_C60(M711_RING *ring);
void fn_1_C80(M711_RING *ring, HuVecF *pos, s32 spot);
void fn_1_CE0(M711_RING *ring, s32 ch);
M711_GOOMBA *fn_1_D08(M711_GOOMBA *goomba, M711_MODEL *src, HuVecF *pos);
M711_LINKNODE *fn_1_F3C(M711_LINKNODE *node, s16 del);
M711_GOOMBA *fn_1_F94(M711_GOOMBA *goomba, s16 del);
void fn_1_1020(void);
void fn_1_1034(void);
void fn_1_1128(void);
void fn_1_1158(M711_GOOMBA *goomba);
void fn_1_11A4(M711_GOOMBA *goomba);
void fn_1_1204(M711_GOOMBA *goomba, s32 motion, u8 once);
void fn_1_12D4(M711_GOOMBA *goomba);
void fn_1_1694(M711_GOOMBA *goomba);
void fn_1_1A68(M711_GOOMBA *goomba);
void fn_1_1E58(M711_GOOMBA *goomba);
void fn_1_222C(M711_GOOMBA *goomba);
void fn_1_22E8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_2330(M711_GOOMBA *goomba, Mtx *mtx);
void fn_1_2360(M711_GOOMBA *goomba, Mtx *mtx);
M711_VECTOR *fn_1_25EC(M711_VECTOR *vec, s16 del);
s16 *fn_1_2670(M711_VECTOR *vec, u32 i);
void fn_1_26E8(M711_VECTOR *vec, s16 *pos, u32 num, s16 *value);
void fn_1_2A98(M711_VECTOR *vec, u32 num);
void *fn_1_2BC0(void *obj, s16 del);
M711_LISTENER *fn_1_2C1C(M711_LISTENER *listener, s16 del);
M711_LINKNODE *fn_1_2C88(M711_LINKNODE *node, s16 del);
void fn_1_2CE0(M711_GAME *game);
M711_LINKNODE *fn_1_2CE4(M711_LINKNODE *node, s16 del);
void fn_1_2D3C(M711_LINKNODE *head, void (*func)(void *));
void fn_1_2D9C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_2DFC(void);
void ObjectSetup(void);
void fn_1_2F14(void);
M711_CAMDIR *fn_1_2F94(M711_CAMDIR *cam);
void fn_1_30F0(M711_CAMDIR *cam, s16 del);
void fn_1_31D8(M711_CAMDIR *cam);
void fn_1_3254(M711_CAMDIR *cam);
void fn_1_32D0(M711_CAMDIR *cam);
void fn_1_34F8(M711_CAMDIR *cam);
void fn_1_34FC(M711_CAMDIR *cam);
M711_VECTOR *fn_1_3634(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_36C8(M711_VECTOR *vec, s16 del);
void fn_1_3754(M711_CAMDIR *cam);
void fn_1_3758(M711_CAMDIR *cam);
void fn_1_392C(M711_CAMDIR *cam, s32 ch);
void fn_1_3AF8(M711_CAMDIR *cam);
void fn_1_3C4C(M711_CAMDIR *cam, HuVecF *out, float t);
void fn_1_3DA0(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos);
void fn_1_3E38(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos);
void fn_1_3EB4(M711_CAMDIR *cam, u32 dataNum);
void fn_1_3FD4(M711_CAMDIR *cam);
void *fn_1_400C(void *obj, s16 del);
M711_VECTOR *fn_1_4068(M711_VECTOR *vec, s16 del);
void fn_1_44A4(void);
M711_FITTARGET *fn_1_44E0(M711_FITTARGET *t);
M711_SPRITES *fn_1_44E4(M711_SPRITES *spr);
M711_SPRITES *fn_1_45C8(M711_SPRITES *spr, s16 del);
ANIMDATA *fn_1_46A0(s32 no);
void fn_1_46D8(M711_SPRITES *spr, s32 ch);
void fn_1_46F0(M711_SPRITES *spr);
M711_EFFECT *fn_1_471C(M711_EFFECT *eff, HuVecF *pos);
M711_LINKNODE *fn_1_47FC(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_4854(M711_SPRAY *spray, s16 del);
void fn_1_48BC(void);
void fn_1_498C(void);
void fn_1_49BC(M711_EFFECT *eff);
void fn_1_4A40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_EFFECT *fn_1_4C48(M711_EFFECT *eff, HuVecF *pos);
M711_LINKNODE *fn_1_4D28(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_4D80(M711_SPRAY *spray, s16 del);
void fn_1_4DE8(void);
void fn_1_4EB8(void);
void fn_1_4EE8(M711_EFFECT *eff);
void fn_1_4F6C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_CATCHFX *fn_1_51D4(M711_CATCHFX *fx, HuVecF *pos);
M711_LINKNODE *fn_1_52CC(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_5324(M711_SPRAY *spray, s16 del);
void fn_1_538C(void);
void fn_1_545C(void);
void fn_1_548C(M711_EFFECT *eff);
void fn_1_5510(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_STREAK *fn_1_57CC(M711_STREAK *streak, HuVecF *pos, HuVecF *vel);
M711_LINKNODE *fn_1_5894(M711_LINKNODE *node, s16 del);
M711_RIPPLE *fn_1_58EC(M711_RIPPLE *ripple, s16 del);
void fn_1_5970(HU3D_MODEL *model, Mtx *mtx);
void fn_1_59B4(void);
void fn_1_5AA0(void);
void fn_1_5AD0(M711_RIPPLE *ripple);
void fn_1_5AF8(M711_STREAK *streak);
void fn_1_5BB0(M711_STREAK *streak, Mtx *mtx);
void *fn_1_5EA8(void *obj, s16 del);
void fn_1_5F04(M711_LINKNODE *head, void (*func)(void *));
void fn_1_5F64(M711_LINKNODE *head, void (*func)(void *));
void fn_1_5FC4(M711_LINKNODE *head, void (*func)(void *));
void fn_1_6024(M711_LINKNODE *list, void (*func)(M711_LINKNODE *));
M711_LINKNODE *fn_1_6114(M711_LINKNODE *node, s16 del);
void fn_1_616C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_61CC(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_622C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_628C(void);
M711_LINKNODE *fn_1_6368(M711_LINKNODE *node, s16 del);
M711_LINKNODE *fn_1_63C0(M711_LINKNODE *node, s16 del);
M711_LINKNODE *fn_1_6418(M711_LINKNODE *node, s16 del);
void fn_1_6470(s16 layer);
void fn_1_6520(s16 layer);
M711_COURSE *fn_1_65CC(M711_COURSE *course);
M711_COURSE *fn_1_68AC(M711_COURSE *course, s16 del);
void fn_1_6A68(M711_COURSE *course);
void fn_1_6B0C(M711_COURSE *course);
void fn_1_6B84(M711_COURSE *course, s32 event);
void *fn_1_6C14(void *obj, s16 del);
u8 fn_1_6C70(void);
void fn_1_6C80(HuVecF *pos, s32 no);
void fn_1_6CF8(void);
M711_RIDER *fn_1_6D9C(M711_RIDER *player, s32 no);
M711_RIDER *fn_1_7260(M711_RIDER *player, s16 del);
s16 fn_1_7340(M711_RIDER *player, u32 dataNum);
void fn_1_73BC(void);
void fn_1_7460(void);
void fn_1_7734(void);
void fn_1_7798(M711_RIDER *player);
void fn_1_78A0(M711_RIDER *player);
void fn_1_78D0(M711_RIDER *player);
u8 fn_1_7AE0(void);
void fn_1_7B88(s32 no, s32 points);
void fn_1_7CF0(M711_RIDER *player);
void fn_1_7D34(M711_RIDER *player);
void fn_1_7D64(M711_RIDER *player);
void fn_1_7DA8(M711_RIDER *player);
void fn_1_7DD8(M711_RIDER *player);
void fn_1_7E68(M711_RIDER *player);
void fn_1_7E90(M711_RIDER *player);
void fn_1_7F3C(M711_RIDER *player);
void fn_1_7FE8(M711_RIDER *player, s32 motion, u8 once);
void fn_1_809C(M711_RIDER *player, s32 motion, u8 once);
void fn_1_8158(M711_RIDER *player);
void fn_1_8354(M711_RIDER *player);
void fn_1_8A7C(M711_RIDER *player);
void fn_1_9018(M711_RIDER *player);
void fn_1_905C(M711_RIDER *player);
BOOL fn_1_9140(M711_RIDER *player, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB);
void fn_1_952C(M711_RIDER *player);
void fn_1_9B38(HuVecF *pos);
u8 fn_1_9BC8(M711_RIDER *player, HuVecF *stick);
void fn_1_9DE0(M711_RIDER *player);
u8 fn_1_9ED0(M711_RIDER *player, HuVecF *dir);
void fn_1_A0D0(M711_RIDER *player, HuVecF *dir);
void fn_1_A7EC(M711_RIDER *player, HuVecF *dir, HuVecF *danger);
void fn_1_AA90(M711_RIDER *player, HuVecF *stick);
float fn_1_ABE8(M711_RIDER *player);
M711_LINKNODE *fn_1_ACB0(M711_LINKNODE *node, s16 del);
void fn_1_AD08(void);
M711_LINKNODE *fn_1_ADAC(M711_LINKNODE *node, s16 del);
void fn_1_AE04(M711_LINKNODE *head, void (*func)(void *));
void fn_1_AE64(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
M711_SCORES *fn_1_AEC4(M711_SCORES *scores);
void fn_1_AF80(M711_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h);
void fn_1_B190(M711_SCORES *scores, s32 no, s32 charNo);
void fn_1_B4CC(M711_SCORES *scores, s32 no, s32 value);
void fn_1_B4DC(M711_SCORES *scores, s32 no);
void fn_1_B4F0(M711_SCORES *scores, M711_SCOREENT *ent);
void fn_1_B5A0(M711_SCORES *scores);
void fn_1_B68C(M711_SCORES *scores, s32 ch);
M711_SCORES *fn_1_B6C8(M711_SCORES *scores, s16 del);
void *fn_1_B764(void *obj, s16 del);
M711_WATER *fn_1_B7C0(M711_WATER *water);
M711_VECTOR *fn_1_B9D0(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_BA64(M711_VECTOR *vec, s16 del);
M711_WATER *fn_1_BAF0(M711_WATER *water, s16 del);
void fn_1_BC0C(M711_WATER *water, s32 ch);
void fn_1_BC24(HuVecF *pos, float *far);
void fn_1_BC94(M711_WATER *water);
void fn_1_BF4C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_BF84(M711_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx);
void fn_1_C09C(M711_WATER *water, s32 texMap, s32 texMtx);
void fn_1_C0E8(M711_WATER *water, s32 texMap, s32 texMtx);
void fn_1_C148(M711_WATER *water, s32 stage, s32 texMap, s32 texCoord);
void fn_1_C198(M711_WATER *water, Mtx *view);
void fn_1_C754(M711_WATER *water);
M711_VECTOR *fn_1_C7DC(M711_VECTOR *vec, s16 del);
void fn_1_C860(M711_VECTOR *vec, u32 num, void *value);
void *fn_1_C958(void *obj, s16 del);
M711_ITEMS *fn_1_C9B4(M711_ITEMS *items);
M711_ITEMS *fn_1_CAF0(M711_ITEMS *items, s16 del);
void fn_1_CC84(M711_ITEMS *items, HuVecF *pos, HuVecF *plane, float t, s32 kind);
void fn_1_CE00(M711_ITEMS *items);
void fn_1_D26C(M711_ITEMS *items);
void fn_1_D2DC(M711_ITEMS *items, s32 ch);
M711_ITEM *fn_1_D328(M711_ITEM *item, M711_MODEL *src, s32 kind, HuVecF *pos, HuVecF *plane, float time);
M711_LINKNODE *fn_1_D4AC(M711_LINKNODE *node, s16 del);
M711_ITEM *fn_1_D504(M711_ITEM *item, s16 del);
void fn_1_D588(void);
void fn_1_D674(void);
void fn_1_D6A4(M711_ITEM *item);
void fn_1_D6E4(void);
void fn_1_DB30(void);
void fn_1_E1F8(M711_ITEM *item);
void fn_1_E2A0(M711_ITEM *item);
void fn_1_E490(M711_ITEM *item);
void fn_1_E510(M711_ITEM *item);
void fn_1_E540(M711_ITEM *item);
void *fn_1_E584(void *obj, s16 del);
void fn_1_E5E0(M711_LINKNODE *head, void (*func)(void *));
void fn_1_E640(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_E6A0(void);
M711_LINKNODE *fn_1_E6F8(M711_LINKNODE *node, s16 del);

/* ---- File 1 (0x0-0x5DC): the minigame object and its script ---- */

void *lbl_1_data_0[12] = { NULL, NULL, fn_1_68, fn_1_F4, fn_1_244, fn_1_524, NULL, NULL, fn_1_600, fn_1_5F8, fn_1_520, fn_1_280 };

M711_GAME *fn_1_0(M711_GAME *game)
{
    fn_1_1EC2C(&game->core);
    fn_1_250B0(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_0;
    game->thread.vtbl = lbl_1_data_0 + 6;
    fn_1_1BAE8(&game->man);
    return game;
}

M711_GAME *fn_1_68(M711_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_0;
        game->thread.vtbl = lbl_1_data_0 + 6;
        fn_1_1BBF8(&game->man, -1);
        fn_1_2512C(&game->thread, 0);
        fn_1_1ECB0(&game->core, 0);
        if (del > 0) {
            fn_1_12CF4(game);
        }
    }
    return game;
}

/* Creates the minigame's objects. */
void fn_1_F4(M711_GAME *game)
{
    void *obj;
    s32 i;

    fn_1_22420(OSGetTick());
    obj = fn_1_12BF4(4 * (0x28));
    if (obj) {
        obj = fn_1_65CC(obj);
    }
    obj = fn_1_12BF4(4 * (0x540));
    if (obj) {
        obj = fn_1_2F94(obj);
    }
    obj = fn_1_12BF4(4 * (0x130));
    if (obj) {
        obj = fn_1_B7C0(obj);
    }
    obj = fn_1_12BF4(4 * (0x18));
    if (obj) {
        obj = fn_1_44E4(obj);
    }
    obj = fn_1_12BF4(4 * (0xB4));
    if (obj) {
        obj = fn_1_AEC4(obj);
    }
    obj = fn_1_12BF4(4 * (0x20));
    if (obj) {
        obj = fn_1_C9B4(obj);
    }
    obj = fn_1_12BF4(4 * (0x20));
    if (obj) {
        obj = fn_1_608(obj);
    }
    for (i = 0; i < 4; i++) {
        obj = fn_1_12BF4(4 * (0xF4));
        if (obj) {
            obj = fn_1_6D9C(obj, i);
        }
    }
}

void fn_1_244(M711_GAME *game)
{
    fn_1_251D8(&game->thread, 0);
    fn_1_1EA34();
    fn_1_73BC();
    fn_1_1C0AC();
}

/* The script: channel 0 is the opening, 1 the start, 2 the game (the music fades once the
 * play ends) until the timer runs out, then the finish (fn_1_3B8). */
void fn_1_280(M711_GAME *game)
{
    s32 stream;
    u8 faded;
    s32 se;

    fn_1_EBD0(1, 0x30, 0x50, 1.2f);
    fn_1_1E910(0);
    fn_1_1F548();
    while (!fn_1_1E9A8()) {
        fn_1_2525C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x36);
    fn_1_1E910(1);
    fn_1_1F1AC();
    while (!fn_1_1F26C()) {
        fn_1_2525C(&game->thread, 0);
    }
    faded = FALSE;
    fn_1_1E910(2);
    fn_1_EB50(0x54A);
    se = fn_1_EB50(0x54E);
    while (!fn_1_4E4(game)) {
        if (!faded && fn_1_6C70()) {
            faded = TRUE;
            HuAudSStreamFadeOut(stream, 1000);
            fn_1_1F20C();
        }
        fn_1_2525C(&game->thread, 0);
    }
    fn_1_EB78(se);
    fn_1_3B8(game);
    fn_1_1F5A0();
    while (TRUE) {
        fn_1_2525C(&game->thread, -1);
    }
}

/* The finish: waits 1.5 seconds, channel 3, then the results on channel 4. */
void fn_1_3B8(M711_GAME *game)
{
    s32 i;
    u8 win;
    s16 jingle;

    for (i = 0; i < fn_1_548(1.5f); i++) {
        fn_1_2525C(&game->thread, 0);
    }
    fn_1_1E910(3);
    fn_1_1F5C8(game ? &game->thread : NULL);
    fn_1_7460();
    if (_CheckFlag(MP7_DATANUM(0x30002))) {
        return;
    }
    fn_1_7734();
    fn_1_1E910(4);
    fn_1_1F628(game ? &game->thread : NULL);
    win = fn_1_7AE0();
    if (win) {
        jingle = 0x6A;
    }
    else {
        jingle = 0x68;
    }
    HuAudJinglePlay(jingle);
    fn_1_1F2E8();
    while (!fn_1_1F26C()) {
        fn_1_2525C(&game->thread, 0);
    }
}

/* TRUE once the camera's play motion has ended. */
u8 fn_1_4E4(M711_GAME *game)
{
    M711_CAMDIR *cam = lbl_1_bss_24;
    return cam->finished;
}

void fn_1_520(M711_GAME *game) { }
void fn_1_524(M711_GAME *game)
{
    fn_1_6CF8();
    fn_1_1EAA4();
}
float fn_1_548(float sec)
{
    return 60.0f * sec;
}

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;

void fn_1_55C(void)
{
    lbl_1_bss_0 = fn_1_5F0(2);
    lbl_1_bss_4 = fn_1_5DC(3.5);
    lbl_1_bss_8 = fn_1_5DC(3.5);
}

/* Inline helpers shared by several functions (ported from m756 where the code is the same). */



static inline void M711_GoombaDelete(M711_GOOMBA *goomba)
{
    Hu3DModelKill(goomba->shadow);
    if (&goomba->model && &goomba->model) {
        fn_1_1FCE4(&goomba->model, -1);
    }
    if (goomba) {
        fn_1_1DF40(&goomba->node, 0);
    }
}

/* Plays motion i of the ring (once, or looped), shifting over 8 frames, unless it plays. */
static inline void M711_GoombaMotion(M711_GOOMBA *goomba, s32 motion, u8 once)
{
    M711_RING *ring = lbl_1_bss_C;
    s16 id = goomba->model.id;
    s16 *mot = fn_1_2670(&ring->motions, motion);
    s16 motId = *mot;
    if (goomba->motion != motion) {
        u32 attr;
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        }
        else {
            attr = HU3D_MOTATTR_NONE;
        }
        Hu3DMotionShiftSet(id, motId, 0.0f, 8.0f, attr);
        goomba->motion = motion;
    }
}

/* What a goomba does next: on channel 3 it cheers; otherwise a random pick of a hop (once),
 * a looped dance for one to two seconds, or standing idle for one to two seconds. */
static inline void M711_GoombaNext(M711_GOOMBA *goomba)
{
    if (fn_1_1EB6C() == 3) {
        M711_SETSTATE(goomba, lbl_1_data_138);
        return;
    }
    switch (fn_1_22450() & 3) {
        case 0:
            goomba->timer = 10;
            M711_GoombaMotion(goomba, 1, 1);
            M711_SETSTATE(goomba, lbl_1_data_144);
            break;
        case 1:
        case 2: {
            float time = fn_1_5F0(1);
            goomba->timer = time + fn_1_548(fn_1_224D4());
            M711_GoombaMotion(goomba, 2, 0);
            M711_SETSTATE(goomba, lbl_1_data_150);
            break;
        }
        default: {
            float time = fn_1_5F0(1);
            goomba->timer = time + fn_1_548(fn_1_224D4());
            M711_GoombaMotion(goomba, 0, 0);
            M711_SETSTATE(goomba, lbl_1_data_15C);
            break;
        }
    }
}


static inline void M711_SprayDelete(M711_SPRAY *spray)
{
    Hu3DModelKill(spray->model);
    if (spray) {
        fn_1_1DF40(&spray->node, 0);
    }
}

static inline void M711_RippleDelete(M711_RIPPLE *ripple)
{
    if (&ripple->model && &ripple->model) {
        fn_1_1FCE4(&ripple->model, -1);
    }
    if (ripple) {
        fn_1_1DF40(&ripple->node, 0);
    }
}












static inline void M711_WaterScreenTex(M711_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx)
{
    float fov;
    float tmp;
    Mtx texM;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->screenBuf.data, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screenTex, texMap);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(texM, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *mtx, texM);
    GXLoadTexMtxImm(texM, texMtx, GX_MTX3x4);
}

static inline u32 M711_VecMaxU8(M711_VECTOR *vec)
{
    return (u32)-1;
}

/* ---- File 2 (0x5DC-0x2EB4): the goombas on the stage spots and their shadows ---- */

M711_RING *lbl_1_bss_C;
s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
HuVecF lbl_1_bss_3C[33];
M711_DTORLINK lbl_1_bss_1C8;
M711_LINKNODE lbl_1_bss_1D4;
u8 lbl_1_bss_1DC; /* the goombas are shown */

char *lbl_1_data_DC[20] = { "kuribo1", "kuribo2", "kuribo3", "kuribo4", "kuribo5", "kuribo6", "kuribo7", "kuribo8", "kuribo9", "kuribo10", "kuribo11", "kuribo12", "kuribo13", "kuribo14", "kuribo15", "kuribo16", "kuribo17", "kuribo18", "kuribo19", "kuribo20" };

M711_PTMF lbl_1_data_12C = { 0, -1, fn_1_1694 };
M711_PTMF lbl_1_data_138 = { 0, -1, fn_1_222C };
M711_PTMF lbl_1_data_144 = { 0, -1, fn_1_1A68 };
M711_PTMF lbl_1_data_150 = { 0, -1, fn_1_1E58 };
M711_PTMF lbl_1_data_15C = { 0, -1, fn_1_1694 };
void *lbl_1_data_168[5] = { NULL, NULL, fn_1_B1C, fn_1_CE0, fn_1_C60 };
void *lbl_1_data_17C[5] = { NULL, NULL, fn_1_2C1C, NULL, fn_1_2CE0 };

double fn_1_5DC(double sec)
{
    return 60.0 * sec;
}
s32 fn_1_5F0(s32 sec)
{
    return sec * 60;
}
void fn_1_5F8(void *thread)
{
    fn_1_280((M711_GAME *)((u8 *)thread - offsetof(M711_GAME, thread)));
}
void fn_1_600(void *thread, s16 del)
{
    fn_1_68((M711_GAME *)((u8 *)thread - offsetof(M711_GAME, thread)), del);
}

M711_RING *fn_1_608(M711_RING *ring)
{
    s32 i;
    float angle;
    float rad;
    s16 id;
    HuVecF pos;

    fn_1_1DF34(&ring->listener.node);
    ring->listener.vtbl = lbl_1_data_17C;
    ring->listener.eventId = 0;
    fn_1_1DFF8(&ring->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_C = (&ring->motions != NULL) ? ring : NULL;
    ring->listener.vtbl = lbl_1_data_168;
    ring->motions.cap = 0;
    ring->motions.size = 0;
    ring->motions.data = NULL;
    fn_1_1F880(&ring->model, MP7_DATANUM(0x5A0011));
    fn_1_1F880(&ring->stage, MP7_DATANUM(0x5A0015));
    fn_1_1FD2C(&ring->model, 1);
    ring->motions.size = 0;
    fn_1_2A98(&ring->motions, 3);
    fn_1_A84(ring, MP7_DATANUM(0x5A0012));
    fn_1_A84(ring, MP7_DATANUM(0x5A0013));
    fn_1_A84(ring, MP7_DATANUM(0x5A0014));
    /* The shadow outline: 33 points on a circle of radius 50, starting at 90 degrees. */
    for (i = 0; i < 33; i++) {
        angle = 360.0f * ((i & 0x1F) * 0.03125f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        rad = (M_PI * angle) / 180.0;
        lbl_1_bss_3C[i].x = 50.0 * cos(rad);
        lbl_1_bss_3C[i].y = 0.0f;
        lbl_1_bss_3C[i].z = 50.0 * sin(rad);
    }
    id = ring->stage.id;
    Hu3DMotionCalc(id);
    for (i = 0; i < 20; i++) {
        void *obj;
        fn_1_C80(ring, &pos, i);
        obj = fn_1_12BF4(4 * (0x3C));
        if (obj) {
            obj = fn_1_D08(obj, &ring->model, &pos);
        }
        fn_1_209A8(&ring->stage, lbl_1_data_DC[i]);
    }
    return ring;
}

M711_MODEL *fn_1_904(M711_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1FCE4(model, -1);
        }
        if (del > 0) {
            fn_1_12CF4(model);
        }
    }
    return model;
}
M711_VECTOR *fn_1_964(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (vec) {
                if (M711_VecData(vec)) {
                    M711_VecFree(vec);
                }
            }
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
M711_VECTOR *fn_1_9F8(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (M711_VecData(vec)) {
                M711_VecFree(vec);
            }
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* Loads a joint motion for the goomba model and keeps its id. */
s16 fn_1_A84(M711_RING *ring, u32 dataNum)
{
    s16 id = ring->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)ring->motions.data + ring->motions.size;
    fn_1_26E8(&ring->motions, end, 1, &mot);
    return mot;
}
M711_RING *fn_1_B1C(M711_RING *ring, s16 del)
{
    if (ring) {
        ring->listener.vtbl = lbl_1_data_168;
        fn_1_1034();
        if (&ring->stage) {
            if (&ring->stage) {
                fn_1_1FCE4(&ring->stage, -1);
            }
        }
        if (&ring->model) {
            if (&ring->model) {
                fn_1_1FCE4(&ring->model, -1);
            }
        }
        if (&ring->motions) {
            if (&ring->motions && &ring->motions && M711_VecData(&ring->motions)) {
                M711_VecFree(&ring->motions);
            }
        }
        if (&ring->motions) {
            lbl_1_bss_C = NULL;
        }
        if (ring) {
            ring->listener.vtbl = lbl_1_data_17C;
            if (ring) {
                fn_1_1DF40(&ring->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(ring);
        }
    }
    return ring;
}
void fn_1_C60(M711_RING *ring)
{
    fn_1_1128();
}
/* The position of spot i on the stage. */
void fn_1_C80(M711_RING *ring, HuVecF *pos, s32 spot)
{
    Hu3DModelObjPosGet(ring->stage.id, lbl_1_data_DC[spot], pos);
}

void fn_1_CE0(M711_RING *ring, s32 ch)
{
    ring->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

/* A goomba at pos, copied from the ring's model, facing a point 30000 away along -z. */
M711_GOOMBA *fn_1_D08(M711_GOOMBA *goomba, M711_MODEL *src, HuVecF *pos)
{
    float angle;
    float time;

    fn_1_1DF34(&goomba->node);
    fn_1_1FB80(&goomba->model, src);
    goomba->pos = *pos;
    goomba->frame = 0;
    fn_1_1DFF8(&goomba->node, &lbl_1_bss_1D4);
    goomba->motion = -1;
    fn_1_200C0(&goomba->model, 5);
    fn_1_200F8(&goomba->model, 1);
    fn_1_1FD2C(&goomba->model, 1);
    fn_1_1FD2C(&goomba->model, 0x4000);
    fn_1_20040(&goomba->model, 1.0f);
    goomba->shadow = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)fn_1_22E8);
    Hu3DModelLayerSet(goomba->shadow, 3);
    Hu3DData[goomba->shadow].hookData = goomba;
    angle = 180.0 * (atan2(goomba->pos.x, 30000.0f - goomba->pos.z) / M_PI);
    goomba->rot.x = 0.0f;
    goomba->rot.y = -angle;
    goomba->rot.z = 0.0f;
    time = fn_1_5F0(1);
    goomba->timer = fn_1_548(fn_1_224D4()) + time;
    fn_1_1204(goomba, 0, 0);
    M711_SETSTATE(goomba, lbl_1_data_12C);
    return goomba;
}

M711_LINKNODE *fn_1_F3C(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
M711_GOOMBA *fn_1_F94(M711_GOOMBA *goomba, s16 del)
{
    if (goomba) {
        M711_GoombaDelete(goomba);
        if (del > 0) {
            fn_1_12CF4(goomba);
        }
    }
    return goomba;
}

/* Shows the goombas (8 seconds into the play). */
void fn_1_1020(void)
{
    lbl_1_bss_1DC = TRUE;
}

/* Deletes every goomba on the stage. */
void fn_1_1034(void)
{
    while (!(lbl_1_bss_1D4.prev == &lbl_1_bss_1D4 && lbl_1_bss_1D4.prev == lbl_1_bss_1D4.next)) {
        M711_LINKNODE *node = lbl_1_bss_1D4.next;
        M711_GOOMBA *goomba = (M711_GOOMBA *)node;
        if (goomba) {
            M711_GoombaDelete(goomba);
            fn_1_12CF4(goomba);
        }
    }
}
void fn_1_1128(void)
{
    fn_1_2D3C(&lbl_1_bss_1D4, (void (*)(void *))fn_1_1158);
}
void fn_1_1158(M711_GOOMBA *goomba)
{
    M711_CALLPTMF1(goomba->state, goomba);
    fn_1_11A4(goomba);
    goomba->frame++;
}

/* Places the goomba's model; shown once the play has started. */
void fn_1_11A4(M711_GOOMBA *goomba)
{
    if (lbl_1_bss_1DC) {
        fn_1_1FD64(&goomba->model, 1);
    }
    fn_1_1FEDC(&goomba->model, &goomba->rot);
    fn_1_1FE4C(&goomba->model, &goomba->pos);
}

void fn_1_1204(M711_GOOMBA *goomba, s32 motion, u8 once)
{
    M711_GoombaMotion(goomba, motion, once);
}
void fn_1_12D4(M711_GOOMBA *goomba)
{
    M711_GoombaNext(goomba);
}
/* Idle: pick the next thing when the timer runs out. */
void fn_1_1694(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M711_GoombaNext(goomba);
    }
}
/* The hop: wait for the timer and the end of the motion. */
void fn_1_1A68(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0 && Hu3DMotionEndCheck(goomba->model.id)) {
        M711_GoombaNext(goomba);
    }
}
/* The dance: as idle. */
void fn_1_1E58(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M711_GoombaNext(goomba);
    }
}
/* Cheering (channel 3): the looped dance. */
void fn_1_222C(M711_GOOMBA *goomba)
{
    M711_GoombaMotion(goomba, 2, 0);
}
void fn_1_22E8(HU3D_MODEL *model, Mtx *mtx)
{
    M711_GOOMBA *goomba;
    Hu3DModelObjDrawInit();
    goomba = model->hookData;
    fn_1_2330(goomba, mtx);
}
void fn_1_2330(M711_GOOMBA *goomba, Mtx *mtx)
{
    fn_1_2360(goomba, mtx);
}
void fn_1_2360(M711_GOOMBA *goomba, Mtx *mtx)
{
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    GXPosition3f32(goomba->pos.x, 1.0f + goomba->pos.y, goomba->pos.z);
    GXColor4u8(0, 0, 0, 0x80);
    for (i = 0; i < 33; i++) {
        GXPosition3f32(goomba->pos.x + lbl_1_bss_3C[i].x, 2.0f + goomba->pos.y, goomba->pos.z + lbl_1_bss_3C[i].z);
        GXColor4u8(0, 0, 0, 0);
    }
}
M711_VECTOR *fn_1_25EC(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* vector<s16>::at */
s16 *fn_1_2670(M711_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M711_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}
/* vector<s16>::insert(pos, num, value) */
void fn_1_26E8(M711_VECTOR *vec, s16 *pos, u32 num, s16 *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}
/* vector<s16>::reserve(num) */
void fn_1_2A98(M711_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        void *old;
        s16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M711_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        old = vec->data;
        data = fn_1_12BF4(num * sizeof(s16));
        if (data == NULL) {
            fprintf(M711_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, ((s16 *)old + vec->size - (s16 *)old) * sizeof(s16));
            fn_1_12CF4(old);
        }
        vec->cap = num;
    }
}
void *fn_1_2BC0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
M711_LISTENER *fn_1_2C1C(M711_LISTENER *listener, s16 del)
{
    if (listener) {
        listener->vtbl = lbl_1_data_17C;
        if (listener) {
            fn_1_1DF40(&listener->node, 0);
        }
        if (del > 0) {
            fn_1_12CF4(listener);
        }
    }
    return listener;
}
M711_LINKNODE *fn_1_2C88(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
void fn_1_2CE0(M711_GAME *game) { }
M711_LINKNODE *fn_1_2CE4(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
void fn_1_2D3C(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_2D9C(f, end, func);
}
void fn_1_2D9C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* Static init of file 2. */
void fn_1_2DFC(void)
{
    M711_LINKNODE *head;
    lbl_1_bss_30 = 120;
    lbl_1_bss_34 = fn_1_5DC(3.5);
    lbl_1_bss_38 = fn_1_5DC(3.5);
    head = &lbl_1_bss_1D4;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_2CE4, &lbl_1_bss_1C8);
}

/* ---- File 3 (0x2EB4-0x2F94): ObjectSetup ---- */

/* The size of the minigame heap (read by lib.c). */
const s32 lbl_1_rodata_98 = 2 * 0x100000;

s32 lbl_1_bss_1E0;
s32 lbl_1_bss_1E4;
s32 lbl_1_bss_1E8;

/* from m756DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M711_GAME *game = fn_1_12BF4(sizeof(M711_GAME));
    M711_GAME *made;
    if (game) {
        game = fn_1_0(game);
    }
    made = game;
    fn_1_1EDB8(&made->core, 1, 0x2000);
}

void fn_1_2F14(void)
{
    lbl_1_bss_1E0 = fn_1_5F0(2);
    lbl_1_bss_1E4 = fn_1_5DC(3.5);
    lbl_1_bss_1E8 = fn_1_5DC(3.5);
}

/* ---- File 4 (0x2F94-0x44E0): the camera director ---- */

M711_CAMDIR *lbl_1_bss_24;
M711_FITTARGET lbl_1_bss_1F0[4];
s16 lbl_1_bss_232;

void fn_1_30F0(M711_CAMDIR *cam, s16 del);
void fn_1_392C(M711_CAMDIR *cam, s32 ch);
void fn_1_3AF8(M711_CAMDIR *cam);
void fn_1_31D8(M711_CAMDIR *cam);
void fn_1_3254(M711_CAMDIR *cam);
void fn_1_32D0(M711_CAMDIR *cam);
void fn_1_34F8(M711_CAMDIR *cam);
void fn_1_3754(M711_CAMDIR *cam);

M711_PTMF lbl_1_data_208 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_214 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_220 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_22C = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_254 = { 0, -1, fn_1_31D8 };
M711_PTMF lbl_1_data_260 = { 0, -1, fn_1_3254 };
M711_PTMF lbl_1_data_26C = { 0, -1, fn_1_32D0 };
M711_PTMF lbl_1_data_278 = { 0, -1, fn_1_34F8 };
void *lbl_1_data_284[5] = { NULL, NULL, fn_1_30F0, fn_1_392C, fn_1_3AF8 };

/* The debug camera's start: position and orientation. */
const M711_CAMQUAT lbl_1_rodata_B0 = { { 0.0f, 2998.0291f, 2868.291f }, { -0.4094f, 0.0f, -0.0f, 0.9124f } };
/* The light direction of the shadow scene. */
const HuVecF lbl_1_rodata_CC = { 0.0f, -1.0f, 0.01f };
/* The point the camera looks at, 1500 in front of it. */
const HuVecF lbl_1_rodata_10C = { 0.0f, 0.0f, -1500.0f };

M711_CAMDIR *fn_1_2F94(M711_CAMDIR *cam)
{
    M711_CAMDIR *self = cam;
    void *obj;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_24 = (&cam->cam != NULL) ? cam : NULL;
    cam->listener.vtbl = lbl_1_data_284;
    cam->active = TRUE;
    cam->finished = FALSE;
    cam->frame = 0;
    cam->state = lbl_1_data_208;
    cam->unk48 = 0;
    cam->motion = -1;
    fn_1_16264(&cam->debug);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_155DC(&cam->debug.cam, (M711_CAMQUAT *)&lbl_1_rodata_B0);
    obj = fn_1_12BF4(4 * (0x1C4));
    if (obj) {
        obj = fn_1_233A0(obj, 1, (HuVecF *)&lbl_1_rodata_CC, 5.0f);
    }
    cam->shadow = obj;
    Hu3DShadowTPLvlSet(0.2f);
    fn_1_3758(cam);
    return cam;
}

void fn_1_30F0(M711_CAMDIR *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_284;
        if (cam->motion >= 0) {
            Hu3DModelKill(cam->motion);
            cam->motion = -1;
        }
        if (cam->shadow) {
            ((M711_SHADOW * (*)(M711_SHADOW *, s16)) cam->shadow->listener.vtbl[2])(cam->shadow, 1);
        }
        if (&cam->cam) {
            lbl_1_bss_24 = NULL;
        }
        if (cam) {
            cam->listener.vtbl = lbl_1_data_17C;
            if (cam) {
                fn_1_1DF40(&cam->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(cam);
        }
    }
}

/* The opening motion (channel 0): waits for it to end. */
void fn_1_31D8(M711_CAMDIR *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_214;
        cam->listener.eventId &= ~1;
    }
}

/* The start motion (channel 1). */
void fn_1_3254(M711_CAMDIR *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_220;
        cam->listener.eventId &= ~2;
    }
}

/* The play motion: after 8 seconds the goombas start; while active, one in four frames
 * throws a goomba from a random point 6000 in front of the camera. Finished when the
 * motion ends. */
void fn_1_32D0(M711_CAMDIR *cam)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF pos;
    HuVecF dir;
    void *obj;

    if (++cam->frame > fn_1_548(8.0f)) {
        fn_1_1020();
    }
    if (cam->active && (fn_1_22450() & 3) == 0) {
        fn_1_3DA0(cam, mtx, &camPos);
        pos.x = 100.0f * (12.0f * fn_1_224D4()) - 600.0;
        pos.y = 100.0f * (12.0f * fn_1_224D4()) - 600.0;
        pos.z = -6000.0f;
        PSMTXMultVec(mtx, &pos, &pos);
        pos.x += camPos.x;
        pos.y += camPos.y;
        pos.z += camPos.z;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 100.0f;
        PSMTXMultVec(mtx, &dir, &dir);
        obj = fn_1_12BF4(4 * (0x28));
        if (obj) {
            obj = fn_1_57CC(obj, &pos, &dir);
        }
    }
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_22C;
        cam->finished = TRUE;
    }
}

void fn_1_34F8(M711_CAMDIR *cam) { }

/* Frames the four players for the shadow scene. */
void fn_1_34FC(M711_CAMDIR *cam)
{
    M711_FITVIEW view;
    M711_VECTOR targets;
    HuVecF pos[4];
    s32 i;

    fn_1_1487C(&view);
    fn_1_14988(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_9B38(pos);
    for (i = 0; i < 4; i++) {
        M711_FITTARGET *t = &lbl_1_bss_1F0[i];
        t->pos.x = pos[i].x;
        t->pos.y = pos[i].y;
        t->pos.z = pos[i].z;
        t->radius = 500.0f;
        M711_VectorInsert(&targets, (void **)targets.data + targets.size, 1, &t, sizeof(void *), 0x1FFFFFFF);
    }
    fn_1_23864(cam->shadow, &targets, 1);
    if (&targets && M711_VecData(&targets)) {
        M711_VecFree(&targets);
    }
}

M711_VECTOR *fn_1_3634(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
M711_VECTOR *fn_1_36C8(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
void fn_1_3754(M711_CAMDIR *cam) { }

/* Samples the play motion: 101 camera points along it, and the time where the camera has
 * come down to 270. */
void fn_1_3758(M711_CAMDIR *cam)
{
    float maxTime;
    float t;
    float step;
    s32 i;
    s32 j;
    Mtx mtx;
    HuVecF pos;

    fn_1_3EB4(cam, MP7_DATANUM(0x5A0009));
    maxTime = Hu3DMotionMaxTimeGet(cam->motion);
    t = 0.0f;
    step = maxTime / 100.0f;
    cam->maxTime = maxTime;
    for (i = 0; i < 101; i++) {
        Hu3DMotionTimeSet(cam->motion, t);
        Hu3DCameraMotionExec(cam->motion);
        fn_1_13894(&cam->cam, 1);
        fn_1_1358C(&cam->cam, mtx);
        PSMTXMultVec(mtx, (Vec *)&lbl_1_rodata_10C, &cam->path[i]);
        t += step;
    }
    t = 0.0f;
    for (j = 0; j < (s32)maxTime; j++) {
        Hu3DMotionTimeSet(cam->motion, t);
        Hu3DCameraMotionExec(cam->motion);
        fn_1_13894(&cam->cam, 1);
        fn_1_1358C(&cam->cam, mtx);
        PSMTXMultVec(mtx, (Vec *)&lbl_1_rodata_10C, &pos);
        if (pos.y <= 270.0f) {
            cam->endTime = t;
            break;
        }
        t += 1.0f;
    }
    printf("MaxTime %f\n", maxTime);
    printf("LastTime %f\n", cam->endTime);
    fn_1_3FD4(cam);
}

/* Events: channel 0 the opening motion, 1 the start, 2 the play, 4 the finish. */
void fn_1_392C(M711_CAMDIR *cam, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_3EB4(cam, MP7_DATANUM(0x5A0007));
            cam->state = lbl_1_data_254;
            break;
        case 1:
            fn_1_3EB4(cam, MP7_DATANUM(0x5A0008));
            cam->state = lbl_1_data_260;
            break;
        case 2:
            fn_1_3EB4(cam, MP7_DATANUM(0x5A0009));
            cam->state = lbl_1_data_26C;
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 4:
            fn_1_3EB4(cam, MP7_DATANUM(0x5A000A));
            cam->state = lbl_1_data_278;
            cam->listener.eventId &= ~(1 << ch);
            break;
    }
}

void fn_1_3AF8(M711_CAMDIR *cam)
{
    M711_FITVIEW view;
    M711_VECTOR targets;
    HuVecF pos[4];
    s32 i;

    fn_1_1487C(&view);
    fn_1_14988(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_9B38(pos);
    for (i = 0; i < 4; i++) {
        M711_FITTARGET *t = &lbl_1_bss_1F0[i];
        HuVecF *p = &pos[i];
        t->pos.x = p->x;
        t->pos.y = p->y;
        t->pos.z = p->z;
        t->radius = 500.0f;
        M711_VectorInsert(&targets, (void **)targets.data + targets.size, 1, &t, sizeof(void *), 0x1FFFFFFF);
    }
    fn_1_23864(cam->shadow, &targets, 1);
    if (&targets && M711_VecData(&targets)) {
        M711_VecFree(&targets);
    }
    if (fn_1_12AAC(&cam->state)) {
        M711_CALLPTMF(cam->state, cam);
    }
    fn_1_162C8(&cam->debug, 0, 1);
}

/* The point on the camera path at motion time t (linear between samples). */
void fn_1_3C4C(M711_CAMDIR *cam, HuVecF *out, float t)
{
    float step = cam->maxTime / 100.0f;
    s32 i = t / step;
    float f;
    if (i < 101) {
        f = (t - step * i) / step;
        out->x = cam->path[i].x + f * (cam->path[i + 1].x - cam->path[i].x);
        out->y = cam->path[i].y + f * (cam->path[i + 1].y - cam->path[i].y);
        out->z = cam->path[i].z + f * (cam->path[i + 1].z - cam->path[i].z);
    }
    else {
        out->x = cam->path[101].x;
        out->y = cam->path[101].y;
        out->z = cam->path[101].z;
    }
}

/* The camera's view matrix (transposed: camera to world) and position. */
void fn_1_3DA0(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos)
{
    if (cam->motion >= 0) {
        Hu3DCameraMotionExec(cam->motion);
    }
    fn_1_13894(&cam->cam, 1);
    C_MTXLookAt(mtx, &cam->cam.pos, &cam->cam.up, &cam->cam.target);
    PSMTXTranspose(mtx, mtx);
    pos->x = cam->cam.pos.x;
    pos->y = cam->cam.pos.y;
    pos->z = cam->cam.pos.z;
}

/* The camera's view matrix and position. */
void fn_1_3E38(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos)
{
    if (cam->motion >= 0) {
        Hu3DCameraMotionExec(cam->motion);
    }
    fn_1_13894(&cam->cam, 1);
    fn_1_1358C(&cam->cam, mtx);
    pos->x = cam->cam.pos.x;
    pos->y = cam->cam.pos.y;
    pos->z = cam->cam.pos.z;
}

/* Starts camera motion dataNum (the play motion runs to just past endTime). */
void fn_1_3EB4(M711_CAMDIR *cam, u32 dataNum)
{
    s32 motion;
    if (cam->motion >= 0) {
        Hu3DModelKill(cam->motion);
        cam->motion = -1;
    }
    if (dataNum - MP7_DATANUM(0x5A0000) == 9) {
        lbl_1_bss_232 = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        cam->motion = Hu3DModelCameraCreate(lbl_1_bss_232, 1);
        Hu3DModelLayerSet(cam->motion, 0);
        Hu3DCameraMotionStart(cam->motion, 1);
        Hu3DMotionStartEndSet(cam->motion, 0.0f, 1.0f + cam->endTime);
    }
    else {
        motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        cam->motion = Hu3DModelCameraCreate(motion, 1);
        Hu3DModelLayerSet(cam->motion, 0);
        Hu3DCameraMotionStart(cam->motion, 1);
    }
}

void fn_1_3FD4(M711_CAMDIR *cam)
{
    Hu3DModelKill(cam->motion);
    cam->motion = -1;
}

void *fn_1_400C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
M711_VECTOR *fn_1_4068(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* vector<u32>::insert(pos, num, value) */
void fn_1_40EC(M711_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* Static init of file 4. */
void fn_1_44A4(void)
{
    __construct_array(lbl_1_bss_1F0, fn_1_44E0, NULL, sizeof(M711_FITTARGET), 4);
}

/* ---- File 5 (0x44E0-0x6368): effect sprites, three particle effects and the streaks ---- */

M711_SPRITES *lbl_1_bss_14;
M711_DTORLINK lbl_1_bss_238;
M711_LINKNODE lbl_1_bss_244; /* sparks */
float lbl_1_bss_24C;
s8 lbl_1_bss_250;
M711_DTORLINK lbl_1_bss_254;
M711_LINKNODE lbl_1_bss_260; /* dark puffs */
float lbl_1_bss_268;
s8 lbl_1_bss_26C;
M711_DTORLINK lbl_1_bss_270;
M711_LINKNODE lbl_1_bss_27C; /* coloured stars */
M711_DTORLINK lbl_1_bss_284;
M711_LINKNODE lbl_1_bss_290; /* streaks */

const u32 lbl_1_rodata_128[2] = { MP7_DATANUM(0x5A0018), MP7_DATANUM(0x5A0019) };
const HuVecF lbl_1_rodata_148 = { 0.0f, 0.0f, 75.0f };
const HuVecF lbl_1_rodata_178 = { 0.0f, 0.0f, 75.0f };
const u32 lbl_1_rodata_184[9] = { 0xFFFFFFFF, 0xFFFFC0FF, 0xFFC0FFFF, 0xFFC0C0FF, 0xC0FFFFFF, 0xC0FFC0FF, 0xC0C0FFFF, 0xFFFFFFFF, 0 };

void *lbl_1_data_2D0[6] = { NULL, NULL, fn_1_45C8, fn_1_46D8, fn_1_46F0, NULL };

static inline M711_SPRITES *M711_GetSprites(void)
{
    M711_SPRITES *spr = lbl_1_bss_14;
    return spr;
}

static inline ANIMDATA *M711_SprAnim(s32 no)
{
    M711_SPRITES *spr = M711_GetSprites();
    return spr->anims[no];
}

static inline void M711_NodeInit(M711_LINKNODE *node)
{
    M711_LINKNODE *n = node;
    fn_1_1DF34(n);
}

static inline void M711_EffectDelete(M711_EFFECT *eff)
{
    Hu3DModelKill(eff->model);
    if (eff) {
        fn_1_1DF40(&eff->node, 0);
    }
}

M711_FITTARGET *fn_1_44E0(M711_FITTARGET *t)
{
    return t;
}
M711_SPRITES *fn_1_44E4(M711_SPRITES *spr)
{
    M711_SPRITES *self = spr;
    s32 i;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_14 = spr;
    spr->listener.vtbl = lbl_1_data_2D0;
    for (i = 0; i < 2; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_128[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

M711_SPRITES *fn_1_45C8(M711_SPRITES *spr, s16 del)
{
    s32 i;
    if (spr) {
        spr->listener.vtbl = lbl_1_data_2D0;
        fn_1_48BC();
        fn_1_4DE8();
        fn_1_538C();
        fn_1_59B4();
        for (i = 0; i < 2; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_14 = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_17C;
            if (spr) {
                fn_1_1DF40(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(spr);
        }
    }
    return spr;
}

ANIMDATA *fn_1_46A0(s32 no)
{
    M711_SPRITES *spr = lbl_1_bss_14;
    return spr->anims[no];
}
void fn_1_46D8(M711_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(1 << ch);
}

void fn_1_46F0(M711_SPRITES *spr)
{
    fn_1_498C();
    fn_1_4EB8();
    fn_1_545C();
    fn_1_5AA0();
}

/* A spark (the first effect list). */
M711_EFFECT *fn_1_471C(M711_EFFECT *eff, HuVecF *pos)
{
    M711_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1DF34(node);
    fn_1_1DFF8(&eff->node, &lbl_1_bss_244);
    anim = M711_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 7);
    Hu3DParticleScaleSet(eff->model, 150.0f);
    Hu3DParticleHookSet(eff->model, fn_1_4A40);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}
M711_LINKNODE *fn_1_47FC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
M711_SPRAY *fn_1_4854(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* Deletes every spray. */
void fn_1_48BC(void)
{
    while (!(lbl_1_bss_244.prev == &lbl_1_bss_244 && lbl_1_bss_244.prev == lbl_1_bss_244.next)) {
        M711_LINKNODE *node = lbl_1_bss_244.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
    }
}
void fn_1_498C(void)
{
    fn_1_5F04(&lbl_1_bss_244, (void (*)(void *))fn_1_49BC);
}
void fn_1_49BC(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}

/* Sparks: thrown out at random, growing and fading (10 alpha a frame). */
void fn_1_4A40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    s32 alive;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            data->vel.x = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->vel.y = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->vel.z = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
        }
    }
    alive = 0;
    for (data = particle->data; data != end; data++) {
        if (!lbl_1_bss_250) {
            lbl_1_bss_24C = 200.0f / fn_1_548(1.0f);
            lbl_1_bss_250 = 1;
        }
        data->scale += lbl_1_bss_24C;
        a = data->color.a - 10;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.r = data->color.g = data->color.b = data->color.a = a;
        alive++;
    }
    particle->emitCnt = alive;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A burst of dark puffs (the second effect list). */
M711_EFFECT *fn_1_4C48(M711_EFFECT *eff, HuVecF *pos)
{
    M711_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1DF34(node);
    fn_1_1DFF8(&eff->node, &lbl_1_bss_260);
    anim = M711_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 7);
    Hu3DParticleScaleSet(eff->model, 150.0f);
    Hu3DParticleHookSet(eff->model, fn_1_4F6C);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}
M711_LINKNODE *fn_1_4D28(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
M711_SPRAY *fn_1_4D80(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* Deletes every spray. */
void fn_1_4DE8(void)
{
    while (!(lbl_1_bss_260.prev == &lbl_1_bss_260 && lbl_1_bss_260.prev == lbl_1_bss_260.next)) {
        M711_LINKNODE *node = lbl_1_bss_260.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
    }
}
void fn_1_4EB8(void)
{
    fn_1_5F64(&lbl_1_bss_260, (void (*)(void *))fn_1_4EE8);
}
void fn_1_4EE8(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}

/* Dark puffs: thrown out in a random direction at 75 a second, growing and fading. */
void fn_1_4F6C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    s32 alive;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_5DC(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_224D4() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_224D4() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, (Vec *)&lbl_1_rodata_148, &dir);
            data->vel.x = dir.x * speed;
            data->vel.y = dir.y * speed;
            data->vel.z = dir.z * speed;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            data->color.r = 0;
            data->color.g = 0;
            data->color.b = 0;
            data->color.a = 0xFF;
        }
    }
    alive = 0;
    for (data = particle->data; data != end; data++) {
        if (!lbl_1_bss_26C) {
            lbl_1_bss_268 = 200.0f / fn_1_548(1.0f);
            lbl_1_bss_26C = 1;
        }
        data->scale += lbl_1_bss_268;
        a = data->color.a - 16;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        alive++;
    }
    particle->emitCnt = alive;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

M711_CATCHFX *fn_1_51D4(M711_CATCHFX *fx, HuVecF *pos)
{
    M711_NodeInit(&fx->node);
    fn_1_1DFF8(&fx->node, &lbl_1_bss_27C);
    fx->model = Hu3DParticleCreate(M711_SprAnim(1), 1);
    Hu3DModelPosSetV(fx->model, pos);
    Hu3DModelLayerSet(fx->model, 7);
    Hu3DParticleScaleSet(fx->model, 30.0f + 50.0f * fn_1_224D4());
    Hu3DParticleHookSet(fx->model, fn_1_5510);
    Hu3DParticleTPLvlSet(fx->model, 0.0f);
    Hu3DParticleBlendModeSet(fx->model, 0);
    fx->unkC = 0;
    return fx;
}
M711_LINKNODE *fn_1_52CC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
M711_SPRAY *fn_1_5324(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* Deletes every spray. */
void fn_1_538C(void)
{
    while (!(lbl_1_bss_27C.prev == &lbl_1_bss_27C && lbl_1_bss_27C.prev == lbl_1_bss_27C.next)) {
        M711_LINKNODE *node = lbl_1_bss_27C.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
    }
}
void fn_1_545C(void)
{
    fn_1_5FC4(&lbl_1_bss_27C, (void (*)(void *))fn_1_548C);
}
void fn_1_548C(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}
void fn_1_5510(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    const u8 *col;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_5DC(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_224D4() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_224D4() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_178, &dir);
            data->vel.x = dir.x * speed;
            data->vel.y = dir.y * speed;
            data->vel.z = dir.z * speed;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            col = (const u8 *)&lbl_1_rodata_184[fn_1_22450() & 7];
            data->color.r = col[0];
            data->color.g = col[1];
            data->color.b = col[2];
            data->color.a = col[3];
            data->zRot = 3.141592653589793 * (360.0f * fn_1_224D4()) / 180.0;
        }
    }
    for (data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a - particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = 3.141592653589793 * (5.0 + 180.0 * (data->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A streak at pos moving by vel each frame. */
M711_STREAK *fn_1_57CC(M711_STREAK *streak, HuVecF *pos, HuVecF *vel)
{
    M711_LINKNODE *node = &streak->node;
    fn_1_1DF34(node);
    fn_1_1F964(&streak->model, (HU3D_MODEL_HOOK)fn_1_5970);
    streak->pos = *pos;
    streak->vel = *vel;
    fn_1_1DFF8(&streak->node, &lbl_1_bss_290);
    fn_1_2026C(&streak->model, streak);
    fn_1_200C0(&streak->model, 7);
    streak->frame = 0;
    return streak;
}

M711_LINKNODE *fn_1_5894(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
M711_RIPPLE *fn_1_58EC(M711_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        M711_RippleDelete(ripple);
        if (del > 0) {
            fn_1_12CF4(ripple);
        }
    }
    return ripple;
}
void fn_1_5970(HU3D_MODEL *model, Mtx *mtx)
{
    M711_RIPPLE *ripple = model->hookData;
    fn_1_5BB0(ripple, mtx);
}
/* Deletes every ripple. */
void fn_1_59B4(void)
{
    while (!(lbl_1_bss_290.prev == &lbl_1_bss_290 && lbl_1_bss_290.prev == lbl_1_bss_290.next)) {
        M711_LINKNODE *node = lbl_1_bss_290.next;
        M711_RIPPLE *ripple = (M711_RIPPLE *)node;
        if (ripple) {
            M711_RippleDelete(ripple);
            fn_1_12CF4(ripple);
        }
    }
}
void fn_1_5AA0(void)
{
    fn_1_6024(&lbl_1_bss_290, (void (*)(M711_LINKNODE *))fn_1_5AD0);
}
void fn_1_5AD0(M711_RIPPLE *ripple)
{
    fn_1_5AF8(ripple);
}

/* Moves the streak; deletes it after 64 frames. */
void fn_1_5AF8(M711_STREAK *streak)
{
    streak->frame++;
    streak->pos.x += streak->vel.x;
    streak->pos.y += streak->vel.y;
    streak->pos.z += streak->vel.z;
    if (streak->frame > 64 && streak) {
        M711_RippleDelete(streak);
        fn_1_12CF4(streak);
    }
}

/* Draws the streak: a thin triangle from its position back along half its travel so far,
 * fading in towards the tail. */
void fn_1_5BB0(M711_STREAK *streak, Mtx *mtx)
{
    Mtx m;
    float t;
    float x;
    float y;
    float z;
    s32 a;

    PSMTXTrans(m, streak->pos.x, streak->pos.y, streak->pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    t = 0.5f * streak->frame;
    x = streak->vel.x * t;
    y = streak->vel.y * t;
    z = streak->vel.z * t;
    a = streak->frame * 3;
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0);
    GXPosition3f32(5.0f + x, y, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    GXPosition3f32(x - 5.0f, y, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
}

void *fn_1_5EA8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
void fn_1_5F04(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_622C(f, end, func);
}
void fn_1_5F64(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_61CC(f, end, func);
}
void fn_1_5FC4(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_616C(f, end, func);
}
/* Calls func on every node of list, moving each to the back first, so that func may delete it. */
void fn_1_6024(M711_LINKNODE *list, void (*func)(M711_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M711_LINKNODE tmp;
        fn_1_1DF34(&tmp);
        fn_1_1E028(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M711_LINKNODE *node = tmp.next;
            fn_1_1DFA4(node);
            fn_1_1DFF8(node, list);
            func(node);
        }
        fn_1_1DF40(&tmp, 0);
    }
}
M711_LINKNODE *fn_1_6114(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
void fn_1_616C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
void fn_1_61CC(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
void fn_1_622C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* Static init of file 5: the four effect lists. */
void fn_1_628C(void)
{
    M711_LINKNODE *head;
    head = &lbl_1_bss_244;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6418, &lbl_1_bss_238);
    head = &lbl_1_bss_260;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_63C0, &lbl_1_bss_254);
    head = &lbl_1_bss_27C;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6368, &lbl_1_bss_270);
    head = &lbl_1_bss_290;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6114, &lbl_1_bss_284);
}

/* ---- File 6: the course and the players ---- */

M711_COURSE *lbl_1_bss_20;

M711_LINKNODE *fn_1_6368(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

M711_LINKNODE *fn_1_63C0(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

M711_LINKNODE *fn_1_6418(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

/* Layer 8 hook: white distance fog from 20000 to 160000. */
void fn_1_6470(s16 layer)
{
    GXColor color = { 255, 255, 255, 0 };
    float near;
    float far;
    float fov;

    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_PERSP_EXP, 20000.0f, 160000.0f, near, far, color);
}

/* Layer 0 hook: no fog. */
void fn_1_6520(s16 layer)
{
    GXColor color = { 0, 0, 0, 0 };

    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, color);
}

void *lbl_1_data_2E8[6] = { NULL, NULL, fn_1_68AC, fn_1_6B84, fn_1_6A68, NULL };

M711_COURSE *fn_1_65CC(M711_COURSE *course)
{
    M711_COURSE *self = course;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    {
        M711_MODEL *base = (M711_MODEL *)course;
        lbl_1_bss_20 = (M711_COURSE *)base;
    }
    course->listener.vtbl = lbl_1_data_2E8;
    fn_1_1F880(&course->models[0], MP7_DATANUM(0x5A0000));
    fn_1_1F880(&course->models[1], MP7_DATANUM(0x5A0003));
    fn_1_1F880(&course->models[2], MP7_DATANUM(0x5A0002));
    fn_1_1F880(&course->models[3], MP7_DATANUM(0x5A0004));
    fn_1_1F880(&course->models[4], MP7_DATANUM(0x5A0005));
    fn_1_1F880(&course->models[5], MP7_DATANUM(0x5A0006));
    fn_1_1F880(&course->models[6], MP7_DATANUM(0x5A0010));
    fn_1_1F880(&course->models[7], MP7_DATANUM(0x5A0001));
    course->splashed = FALSE;
    course->frame = 0;
    Hu3DLayerHookSet(0, fn_1_6520);
    Hu3DLayerHookSet(8, fn_1_6470);
    fn_1_200C0(&course->models[0], 3);
    fn_1_1FD2C(&course->models[0], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[0], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_200C0(&course->models[1], 3);
    fn_1_1FD2C(&course->models[1], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[1], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_200C0(&course->models[2], 1);
    fn_1_1FD2C(&course->models[2], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[2], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_200C0(&course->models[3], 3);
    fn_1_1FD2C(&course->models[3], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[3], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_200C0(&course->models[4], 3);
    fn_1_1FD64(&course->models[4], HU3D_MOTATTR_LOOP);
    fn_1_1FD64(&course->models[4], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1FD2C(&course->models[4], HU3D_MOTATTR_PAUSE);
    fn_1_1FD2C(&course->models[4], HU3D_MOTATTR_SHAPE_PAUSE);
    fn_1_200C0(&course->models[5], 3);
    fn_1_1FD2C(&course->models[5], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[5], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_200C0(&course->models[6], 6);
    fn_1_1FD64(&course->models[6], HU3D_MOTATTR_LOOP);
    fn_1_1FD64(&course->models[6], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_20784(&course->models[6]);
    fn_1_200C0(&course->models[7], 0);
    fn_1_1FD2C(&course->models[7], HU3D_MOTATTR_LOOP);
    fn_1_1FD2C(&course->models[7], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_201E4(&course->models[0], 0);
    return course;
}

M711_COURSE *fn_1_68AC(M711_COURSE *course, s16 del)
{
    if (course) {
        course->listener.vtbl = lbl_1_data_2E8;
        if (&course->models[7] && &course->models[7]) {
            fn_1_1FCE4(&course->models[7], -1);
        }
        if (&course->models[6] && &course->models[6]) {
            fn_1_1FCE4(&course->models[6], -1);
        }
        if (&course->models[5] && &course->models[5]) {
            fn_1_1FCE4(&course->models[5], -1);
        }
        if (&course->models[4] && &course->models[4]) {
            fn_1_1FCE4(&course->models[4], -1);
        }
        if (&course->models[3] && &course->models[3]) {
            fn_1_1FCE4(&course->models[3], -1);
        }
        if (&course->models[2] && &course->models[2]) {
            fn_1_1FCE4(&course->models[2], -1);
        }
        if (&course->models[1] && &course->models[1]) {
            fn_1_1FCE4(&course->models[1], -1);
        }
        if (&course->models[0] && &course->models[0]) {
            fn_1_1FCE4(&course->models[0], -1);
        }
        if (&course->models[0]) {
            lbl_1_bss_20 = NULL;
        }
        if (course) {
            course->listener.vtbl = lbl_1_data_17C;
            if (course) {
                fn_1_1DF40(&course->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(course);
        }
    }
    return course;
}

/* The two sounds of the opening. */
void fn_1_6A68(M711_COURSE *course)
{
    s32 time1 = fn_1_548(3.9166667f);
    s32 time2 = fn_1_548(4.016667f);

    if (course->frame == time1) {
        fn_1_EB50(0x548);
    }
    if (course->frame == time2) {
        fn_1_EB50(0x549);
    }
    course->frame++;
}

/* The splash, once, when the first player drops into the water. */
void fn_1_6B0C(M711_COURSE *course)
{
    if (!course->splashed) {
        course->splashed = TRUE;
        fn_1_EB50(0x54D);
        fn_1_20BE0(&course->models[4], 1.0f);
        fn_1_1FD64(&course->models[4], HU3D_MOTATTR_PAUSE);
        fn_1_1FD64(&course->models[4], HU3D_MOTATTR_SHAPE_PAUSE);
    }
}

void fn_1_6B84(M711_COURSE *course, s32 event)
{
    course->listener.eventId &= ~(1 << event);
    switch (event) {
        case 0:
            break;
        case 4:
            fn_1_20BE0(&course->models[4], 0.0f);
            fn_1_1FD2C(&course->models[4], HU3D_MOTATTR_PAUSE);
            fn_1_1FD2C(&course->models[4], HU3D_MOTATTR_SHAPE_PAUSE);
            break;
    }
}

void *fn_1_6C14(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_298; /* two seconds in frames */
s32 lbl_1_bss_29C;
s32 lbl_1_bss_2A0;
struct M711_RIDER_s *lbl_1_bss_2A4; /* the only winner, if there is one */
Mtx lbl_1_bss_2A8; /* the camera matrix */
HuVecF lbl_1_bss_2D8; /* the camera position */
float lbl_1_bss_2E4; /* frames to fly to and from the plane */
u8 lbl_1_bss_2E8; /* the play has ended */
M711_DTORLINK lbl_1_bss_2EC;
M711_LINKNODE lbl_1_bss_2F8; /* the players */

/* TRUE once the play has ended. */
u8 fn_1_6C70(void)
{
    return lbl_1_bss_2E8;
}

/* Where player no stands before the play. */
void fn_1_6C80(HuVecF *pos, s32 no)
{
    pos->x = -525.0 + 350.0f * no;
    pos->y = 500.0f;
    pos->z = -300.0f;
}

/* Deletes every player. */
void fn_1_6CF8(void)
{
    while (!(lbl_1_bss_2F8.prev == &lbl_1_bss_2F8 && lbl_1_bss_2F8.prev == lbl_1_bss_2F8.next)) {
        M711_LINKNODE *node = lbl_1_bss_2F8.next;
        fn_1_7260((M711_RIDER *)node, 1);
    }
}

static inline void M711_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

M711_PTMF lbl_1_data_300 = { 0, -1, fn_1_78D0 };
M711_PTMF lbl_1_data_30C = { 0, -1, fn_1_78A0 };
M711_PTMF lbl_1_data_318 = { 0, -1, fn_1_8158 };
M711_PTMF lbl_1_data_324 = { 0, -1, fn_1_7D34 };
M711_PTMF lbl_1_data_330 = { 0, -1, fn_1_7DA8 };
M711_PTMF lbl_1_data_33C = { 0, -1, fn_1_8A7C };
M711_PTMF lbl_1_data_348 = { 0, -1, fn_1_8A7C };

M711_RIDER *fn_1_6D9C(M711_RIDER *player, s32 no)
{
    M711_RIDER *self = player;
    M711_VECTOR *vec;
    s32 pad;

    fn_1_1DF34(&self->node);
    player->winner = FALSE;
    fn_1_1FA6C(&player->chr, GwPlayerConf[no].charNo, 1);
    player->phase = 0;
    player->frame = 0;
    player->score = 0;
    player->vibSmall = 0;
    player->vibBig = 0;
    player->comTimer = 0;
    player->comMode = 0;
    player->sparkleTimer = 0;
    player->dustTimer = 0;
    vec = &player->motions;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_1DFF8(&player->node, &lbl_1_bss_2F8);
    player->no = no;
    player->charNo = GwPlayerConf[no].charNo;
    player->comDif = GwPlayerConf[no].comDif;
    if (GwPlayerConf[no].type) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[no].padNo;
    }
    player->padNo = pad;
    player->motion = -1;
    player->motions.size = 0;
    fn_1_2A98(&player->motions, 6);
    fn_1_7340(player, MP7_DATANUM(0xAA0056));
    fn_1_7340(player, MP7_DATANUM(0xB00000));
    fn_1_7340(player, MP7_DATANUM(0xB00003));
    fn_1_7340(player, MP7_DATANUM(0xB00008));
    fn_1_7340(player, MP7_DATANUM(0xB00006));
    fn_1_7340(player, MP7_DATANUM(0xB00007));
    CharMotionDataClose(player->charNo);
    player->basePos.x = -525.0 + 350.0f * no;
    player->basePos.y = 500.0f;
    player->basePos.z = -300.0f;
    player->pos.x = player->basePos.x;
    player->pos.y = player->basePos.y;
    player->pos.z = player->basePos.z;
    M711_VecCopy(&player->dispPos, &player->pos);
    M711_VecCopy(&player->startPos, &player->dispPos);
    player->basePos.x = -player->basePos.x;
    player->pos.y = 0.0f;
    player->pos.z = -1500.0f;
    player->yawOfs = 0.0f;
    player->prevPos.x = player->pos.x;
    player->prevPos.y = player->pos.y;
    player->prevPos.z = player->pos.z;
    M711_VecCopy(&player->comTarget, &player->prevPos);
    player->move.x = 0.0f;
    player->move.y = 0.0f;
    player->move.z = 0.0f;
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->jumpVel.x = 0.0f;
    player->jumpVel.y = 0.0f;
    player->jumpVel.z = 0.0f;
    player->timer = lbl_1_bss_2E4;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    fn_1_200C0(&player->chr, 5);
    fn_1_200F8(&player->chr, 1);
    fn_1_1FE4C(&player->chr, &player->startPos);
    fn_1_20784(&player->chr);
    fn_1_B190(lbl_1_bss_10, player->no, player->charNo);
    fn_1_B4CC(lbl_1_bss_10, player->no, 0);
    fn_1_9DE0(player);
    fn_1_809C(player, 1, 0);
    M711_SETSTATE(player, lbl_1_data_300);
    return player;
}

M711_RIDER *fn_1_7260(M711_RIDER *player, s16 del)
{
    if (player) {
        if (&player->motions) {
            if (&player->motions && &player->motions && M711_VecData(&player->motions)) {
                M711_VecFree(&player->motions);
            }
        }
        if (&player->chr && &player->chr) {
            fn_1_1FCE4(&player->chr, -1);
        }
        if (player) {
            fn_1_1DF40(&player->node, 0);
        }
        if (del > 0) {
            fn_1_12CF4(player);
        }
    }
    return player;
}

/* Loads a character motion and keeps its id. */
s16 fn_1_7340(M711_RIDER *player, u32 dataNum)
{
    s16 mot = CharMotionCreate(player->charNo, dataNum);
    s16 *end = (s16 *)player->motions.data + player->motions.size;
    fn_1_26E8(&player->motions, end, 1, &mot);
    return mot;
}

/* Every frame: the camera matrix, then each player, then the first player goes last so
 * that nobody always moves first. */
void fn_1_73BC(void)
{
    M711_CAMDIR *cam = lbl_1_bss_24;
    M711_LINKNODE *first;

    fn_1_3E38(cam, lbl_1_bss_2A8, &lbl_1_bss_2D8);
    fn_1_AE04(&lbl_1_bss_2F8, (void (*)(void *))fn_1_7DD8);
    first = lbl_1_bss_2F8.prev;
    if (first != &lbl_1_bss_2F8) {
        fn_1_1DFA4(first);
        fn_1_1DFF8(first, &lbl_1_bss_2F8);
    }
}

/* The results: the players with the most coins win. In story play (flag MP7_DATANUM(0x30002)) the
 * coins are kept as the scores instead. */
void fn_1_7460(void)
{
    M711_RIDER *player = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;
    s32 order[4] = { 0, 1, 2, 3 };
    s32 scores[4];
    M711_RIDER *players[4];
    s32 i;
    s32 j;
    s32 num;
    s32 unused;

    lbl_1_bss_2A4 = NULL;
    unused = 0;
    for (i = 0; (M711_LINKNODE *)player != head; i++) {
        players[i] = player;
        scores[i] = player->score;
        player = (M711_RIDER *)player->node.prev;
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            if (scores[i] < scores[i + 1]) {
                s32 tmp = scores[i];
                scores[i] = scores[i + 1];
                scores[i + 1] = tmp;
                tmp = order[i];
                order[i] = order[i + 1];
                order[i + 1] = tmp;
            }
        }
    }
    if (!_CheckFlag(MP7_DATANUM(0x30002))) {
        num = 1;
        for (i = 1; i < 4; i++) {
            if (scores[0] == scores[i]) {
                num++;
            }
        }
        if (num != 4) {
            if (num == 1) {
                lbl_1_bss_2A4 = players[order[0]];
            }
            for (i = 0; i < num; i++) {
                players[order[i]]->winner = TRUE;
                fn_1_1F0C4(players[order[i]]->no);
                fn_1_B4DC(lbl_1_bss_10, players[order[i]]->no);
            }
        }
    }
    else {
        for (i = 0; i < 4; i++) {
            *(s32 *)&GwPlayer[players[order[i]]->no].capsuleUseNum = scores[i];
        }
    }
}

/* Lines the players up for the results. */
void fn_1_7734(void)
{
    M711_RIDER *player = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;

    while ((M711_LINKNODE *)player != head) {
        fn_1_7798(player);
        player = (M711_RIDER *)player->node.prev;
    }
}

void fn_1_7798(M711_RIDER *player)
{
    double x = 375.0 - 250.0f * player->no;
    player->dispPos.x = x;
    player->dispPos.y = 270.0f;
    player->dispPos.z = 30000.0f;
    player->rot.y = 180.0f;
    player->phase = 0;
    fn_1_809C(player, 1, 0);
    M711_SETSTATE(player, lbl_1_data_30C);
}

void fn_1_78A0(M711_RIDER *player)
{
    fn_1_7FE8(player, 1, 0);
}

/* The opening: after 2.2 seconds the player jumps and lands on the stage at 600. */
void fn_1_78D0(M711_RIDER *player)
{
    if (player->frame < fn_1_548(2.2f)) {
        fn_1_7FE8(player, 1, 0);
        player->jumpVel.y = 0.27240694444444447 * fn_1_548(0.9f);
    }
    else {
        player->jumpVel.y -= 0.27240694444444447;
        player->basePos.y += player->jumpVel.y;
        if (player->jumpVel.y < 0.0f && player->basePos.y <= 600.0) {
            player->vibBig = fn_1_5DC(0.2);
            player->jumpVel.x = player->jumpVel.y = player->jumpVel.z = 0.0f;
            player->basePos.y = 600.0f;
            fn_1_809C(player, 0, 0);
            M711_SETSTATE(player, lbl_1_data_318);
        }
        else if (player->jumpVel.y > 0.0f) {
            fn_1_7FE8(player, 2, 1);
        }
        else {
            fn_1_7FE8(player, 3, 1);
        }
        player->basePos.z -= player->basePos.z / fn_1_548(0.4f);
    }
    player->dispPos.x = player->basePos.x;
    player->dispPos.y = player->basePos.y;
    player->dispPos.z = player->basePos.z;
}

/* The end: winners cheer, the others are sad. TRUE when nobody won. */
u8 fn_1_7AE0(void)
{
    M711_RIDER *player = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;
    u8 none = 1;
    s16 chars[4];
    s32 n = 0;

    while ((M711_LINKNODE *)player != head) {
        chars[n++] = player->charNo;
        if (player->winner) {
            fn_1_7CF0(player);
            none = 0;
        }
        else {
            fn_1_7D64(player);
        }
        player = (M711_RIDER *)player->node.prev;
    }
    return none;
}

/* Adds points to player no's coins. Losing points (a hit) loses every coin. */
void fn_1_7B88(s32 no, s32 points)
{
    M711_RIDER *player = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;

    while ((M711_LINKNODE *)player != head) {
        if (player->no == no) {
            M711_SCORES *scores;
            if (points > 0) {
                player->vibSmall = fn_1_5DC(0.1);
            }
            if (points < 0) {
                player->score = 0;
                player->vibBig = fn_1_5DC(0.1);
                player->dustTimer = fn_1_548(0.5f);
                fn_1_F854(1, 0x54C, &player->dispPos);
            }
            player->score += points;
            if (player->score < 0) {
                player->score = 0;
            }
            else {
                player->sparkleTimer = fn_1_548(0.5f);
                fn_1_F854(1, 0x54B, &player->dispPos);
            }
            scores = lbl_1_bss_10;
            fn_1_B4CC(scores, no, player->score);
        }
        player = (M711_RIDER *)player->node.prev;
    }
}

void fn_1_7CF0(M711_RIDER *player)
{
    M711_SETSTATE(player, lbl_1_data_324);
}

void fn_1_7D34(M711_RIDER *player)
{
    fn_1_7FE8(player, 4, 1);
}

void fn_1_7D64(M711_RIDER *player)
{
    M711_SETSTATE(player, lbl_1_data_330);
}

void fn_1_7DA8(M711_RIDER *player)
{
    fn_1_7FE8(player, 5, 1);
}

void fn_1_7DD8(M711_RIDER *player)
{
    PSVECSubtract(&player->pos, &player->prevPos, &player->vel);
    player->prevPos.x = player->pos.x;
    player->prevPos.y = player->pos.y;
    player->prevPos.z = player->pos.z;
    M711_CALLPTMF1(player->state, player);
    if (fn_1_1EB6C() == 2) {
        fn_1_7E68(player);
        fn_1_7F3C(player);
    }
    fn_1_7E90(player);
    player->frame++;
}

void fn_1_7E68(M711_RIDER *player)
{
    fn_1_952C(player);
}

/* Hides the model when it is out of view, and places it. */
void fn_1_7E90(M711_RIDER *player)
{
    HuVecF rot;

    if (player->dispPos.z < -100.0f || player->dispPos.z > 25000.0f) {
        fn_1_20784(&player->chr);
    }
    else {
        fn_1_2087C(&player->chr);
    }
    rot = player->rot;
    rot.y = player->rot.y - player->yawOfs;
    fn_1_1FEDC(&player->chr, &rot);
    fn_1_1FE4C(&player->chr, &player->dispPos);
}

/* Rumble: a short buzz for a coin, a strong one for a hit. */
void fn_1_7F3C(M711_RIDER *player)
{
    s32 vib = 0;

    if (player->vibSmall > 0) {
        player->vibSmall--;
        vib = 1;
    }
    if (player->vibBig > 0) {
        player->vibBig--;
        vib = 2;
    }
    if (vib == 1) {
        omVibrate(player->no, 20, 4, 4);
    }
    if (vib == 2) {
        omVibrate(player->no, 20, 7, 3);
    }
}

/* Plays motion i (once, or looped), shifting over 8 frames, unless it plays. */
static inline void M711_RiderShift(M711_RIDER *player, s32 motion, u8 once)
{
    s16 *mot = fn_1_2670(&player->motions, motion);
    s16 motId = *mot;
    if (player->motion != motion) {
        u32 attr;
        fn_1_1FD64(&player->chr, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        }
        else {
            attr = HU3D_MOTATTR_NONE;
        }
        CharMotionShiftSet(player->charNo, motId, 0.0f, 8.0f, attr);
        player->motion = motion;
    }
}

/* Sets motion i at once (once, or looped), unless it plays. */
static inline void M711_RiderMotion(M711_RIDER *player, s32 motion, u8 once)
{
    s16 *mot = fn_1_2670(&player->motions, motion);
    s16 motId = *mot;
    if (player->motion != motion) {
        fn_1_1FD64(&player->chr, HU3D_MOTATTR_PAUSE);
        if (once) {
            fn_1_1FD64(&player->chr, HU3D_MOTATTR_LOOP);
        }
        else {
            fn_1_1FD2C(&player->chr, HU3D_MOTATTR_LOOP);
        }
        CharMotionSet(player->charNo, motId);
        player->motion = motion;
    }
}

void fn_1_7FE8(M711_RIDER *player, s32 motion, u8 once)
{
    M711_RiderShift(player, motion, once);
}

void fn_1_809C(M711_RIDER *player, s32 motion, u8 once)
{
    M711_RiderMotion(player, motion, once);
}

static inline M711_CAMDIR *M711_CamGet(void)
{
    return lbl_1_bss_24;
}

static inline float M711_CamEndTime(M711_CAMDIR *cam)
{
    return cam->endTime;
}

/* Waiting on the stage: when the play starts, the player jumps towards the camera and
 * stays in the play until two seconds before the camera's end. */
void fn_1_8158(M711_RIDER *player)
{
    if (fn_1_1EB6C() == 2) {
        float endTime;
        float lead;
        player->jumpVel.x = 0.0f;
        player->jumpVel.y = 3920.0000000000005 / fn_1_548(1.0f);
        player->jumpVel.z = 3920.0000000000005 / fn_1_548(1.0f);
        player->phase = 1;
        player->frame = 0;
        endTime = M711_CamEndTime(M711_CamGet());
        lead = fn_1_548(2.0f);
        player->endFrame = endTime * fn_1_548(1.0f) / 60.0f - lead;
        endTime = endTime / 0.016666666666666666;
        M711_SETSTATE(player, lbl_1_data_33C);
    }
    M711_RiderMotion(player, 0, 0);
}

const HuVecF lbl_1_rodata_2C0 = { 0.0f, 0.0f, -1500.0f };

/* Where the player is drawn in each phase. */
void fn_1_8354(M711_RIDER *player)
{
    HuVecF pos;
    HuVecF ofs;
    float t;

    PSMTXMultVec(lbl_1_bss_2A8, &player->pos, &pos);
    switch (player->phase) {
        case 0:
            pos.x = player->basePos.x;
            pos.y = player->basePos.y;
            pos.z = player->basePos.z;
            break;
        case 1:
            if (--player->timer <= 0) {
                player->timer = 0;
                player->phase = 2;
            }
            t = player->timer / lbl_1_bss_2E4;
            pos.x = pos.x + t * (player->basePos.x - pos.x);
            pos.y = pos.y + t * (player->basePos.y - pos.y);
            pos.z = pos.z + t * (player->basePos.z - pos.z);
            break;
        case 2:
            if (player->frame >= player->endFrame) {
                M711_CAMDIR *cam;
                player->phase = 3;
                lbl_1_bss_2E8 = TRUE;
                cam = M711_CamGet();
                cam->active = FALSE;
            }
            player->basePos.x = pos.x;
            player->basePos.y = pos.y;
            player->basePos.z = pos.z;
            break;
        case 3:
            player->pos.x -= player->pos.x / fn_1_548(2.0f);
            player->pos.y -= player->pos.y / fn_1_548(2.0f);
            t = player->timer / lbl_1_bss_2E4;
            PSMTXMultVec(lbl_1_bss_2A8, (HuVecF *)&lbl_1_rodata_2C0, &ofs);
            ofs.x -= player->pos.x;
            ofs.z += player->pos.y;
            pos.x = pos.x + t * (ofs.x - pos.x);
            pos.y = pos.y + t * (ofs.y - pos.y);
            pos.z = pos.z + t * (ofs.z - pos.z);
            player->basePos.x = pos.x;
            player->basePos.y = pos.y;
            player->basePos.z = pos.z;
            if (++player->timer >= lbl_1_bss_2E4) {
                float dx;
                float dz;
                double dist;
                double k;
                player->timer = lbl_1_bss_2E4;
                player->phase = 4;
                dx = player->pos.x;
                dz = player->basePos.z - 30000.0f;
                dist = M711_Sqrt(dx * dx + dz * dz);
                k = 1.0 - dist / 780.9;
                if (k <= 0.0) {
                    k = 0.0;
                }
                k = 158.0 * k * k;
                player->fallSpeed = -(20.0 + k) / 15.0;
                player->timer2 = 15;
                fn_1_6B0C(lbl_1_bss_20);
            }
            break;
        case 4:
            if (--player->timer2 <= 0) {
                player->phase = 5;
                player->jumpVel.x = 0.0f;
                player->jumpVel.y = 0.0f;
                player->jumpVel.z = 0.0f;
                player->timer2 = fn_1_5DC(0.1);
                player->riseVel = 0.27240694444444447 * fn_1_548(1.2f);
            }
            pos.x = player->basePos.x;
            pos.y = player->basePos.y;
            pos.z = player->basePos.z;
            break;
        case 5:
            player->jumpVel.y = player->riseVel;
            player->jumpVel.z = 100.0f / fn_1_548(1.0f);
            player->riseVel -= 0.27240694444444447;
            pos.x = player->basePos.x;
            pos.y = player->basePos.y;
            pos.z = player->basePos.z;
            break;
    }
    player->dispPos.x = pos.x;
    player->dispPos.y = pos.y;
    player->dispPos.z = pos.z;
}

/* The play. */
void fn_1_8A7C(M711_RIDER *player)
{
    switch (player->phase) {
        case 1:
            player->basePos.x += player->jumpVel.x;
            player->basePos.y += player->jumpVel.y;
            player->basePos.z += player->jumpVel.z;
            M711_RiderShift(player, 0, 0);
            if (((player->frame + player->no) & 3) == 0) {
                HuVecF pos = player->dispPos;
                void *obj;
                pos.y += 50.0f;
                obj = fn_1_12BF4(4 * (0x10));
                if (obj) {
                    obj = fn_1_471C(obj, &pos);
                }
            }
            break;
        case 2: {
            HuVecF stick;
            HuVecF pos;
            fn_1_AA90(player, &stick);
            fn_1_9BC8(player, &stick);
            M711_RiderShift(player, 0, 0);
            pos = player->dispPos;
            pos.y += 50.0f;
            if (player->sparkleTimer > 0) {
                if ((player->sparkleTimer & 1) == 0) {
                    void *obj = fn_1_12BF4(4 * (0x10));
                    if (obj) {
                        obj = fn_1_51D4(obj, &pos);
                    }
                }
                player->sparkleTimer--;
            }
            if (player->dustTimer > 0) {
                if ((player->dustTimer & 1) == 0) {
                    void *obj = fn_1_12BF4(4 * (0x10));
                    if (obj) {
                        obj = fn_1_4C48(obj, &pos);
                    }
                }
                player->dustTimer--;
            }
            player->yawOfs = player->yawOfs + 0.1 * player->move.x;
            player->yawOfs -= player->yawOfs / fn_1_548(1.0f);
            break;
        }
        case 3:
            M711_RiderShift(player, 3, 1);
            player->yawOfs -= player->yawOfs / fn_1_548(0.2f);
            break;
        case 4:
            player->basePos.y += player->fallSpeed;
            M711_RiderShift(player, 3, 1);
            player->yawOfs -= player->yawOfs / fn_1_548(0.2f);
            break;
        case 5:
            player->basePos.x += player->jumpVel.x;
            player->basePos.y += player->jumpVel.y;
            player->basePos.z += player->jumpVel.z;
            M711_RiderShift(player, 2, 1);
            player->yawOfs -= player->yawOfs / fn_1_548(0.2f);
            break;
        default:
            M711_RiderShift(player, 0, 0);
            break;
    }
    fn_1_8354(player);
    if (player->phase == 2) {
        HuVecF pos;
        pos.x = player->dispPos.x;
        pos.y = player->dispPos.y;
        pos.z = player->dispPos.z;
        pos.y += 60.0f;
        fn_1_DBCC(&pos, player->no);
    }
}

void fn_1_9018(M711_RIDER *player)
{
    M711_SETSTATE(player, lbl_1_data_348);
}

/* Keeps the player on the plane: -600..600 across, -450..300 up. */
static inline void M711_RiderClamp(M711_RIDER *player)
{
    if (player->pos.x > 600.0f) {
        player->pos.x = 600.0f;
        player->move.x = 0.0f;
    }
    if (player->pos.x < -600.0f) {
        player->pos.x = -600.0f;
        player->move.x = 0.0f;
    }
    if (player->pos.y > 300.0f) {
        player->pos.y = 300.0f;
        player->move.y = 0.0f;
    }
    if (player->pos.y < -450.0f) {
        player->pos.y = -450.0f;
        player->move.y = 0.0f;
    }
}

void fn_1_905C(M711_RIDER *player)
{
    M711_RiderClamp(player);
}

double lbl_1_bss_300;
s8 lbl_1_bss_308;

/* Pushes two points apart when they are closer than 125; TRUE if they were. */
static inline BOOL M711_PushApart(HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB)
{
    double dx;
    double dy;
    double dist;
    double nx;
    double ny;
    double mx;
    double my;

    if (lbl_1_bss_308 == 0) {
        lbl_1_bss_300 = 125.0;
        lbl_1_bss_308 = 1;
    }
    dx = b->x - a->x;
    dy = b->y - a->y;
    dist = M711_Sqrt(dx * dx + dy * dy);
    if (dist > lbl_1_bss_300 || 0.0 == dist) {
        pushA->x = 0.0f;
        pushA->y = 0.0f;
        pushA->z = 0.0f;
        pushB->x = 0.0f;
        pushB->y = 0.0f;
        pushB->z = 0.0f;
        return FALSE;
    }
    nx = dx * lbl_1_bss_300 / dist;
    ny = dy * lbl_1_bss_300 / dist;
    mx = 0.5 * (b->x + a->x);
    my = 0.5 * (b->y + a->y);
    nx *= 0.5;
    ny *= 0.5;
    pushA->x = mx - nx - a->x;
    pushA->y = my - ny - a->y;
    pushB->x = mx + nx - b->x;
    pushB->y = my + ny - b->y;
    return TRUE;
}

BOOL fn_1_9140(M711_RIDER *player, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB)
{
    return M711_PushApart(a, b, pushA, pushB);
}

/* Bumps: keeps the players from overlapping on the plane. */
void fn_1_952C(M711_RIDER *player)
{
    M711_RIDER *other = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;

    while ((M711_LINKNODE *)other != head) {
        if (player != other) {
            HuVecF pushA;
            HuVecF pushB;
            u8 hit = M711_PushApart(&player->pos, &other->pos, &pushA, &pushB);
            player->pos.x += pushA.x;
            player->pos.y += pushA.y;
            other->pos.x += pushB.x;
            other->pos.y += pushB.y;
            if (hit) {
                u8 unused = 0;
                M711_RiderClamp(player);
                M711_RiderClamp(other);
            }
        }
        other = (M711_RIDER *)other->node.prev;
    }
}

/* Where each player is drawn, for the camera. */
void fn_1_9B38(HuVecF *pos)
{
    M711_RIDER *player = (M711_RIDER *)lbl_1_bss_2F8.prev;
    M711_LINKNODE *head = &lbl_1_bss_2F8;
    s32 i;

    for (i = 0; (M711_LINKNODE *)player != head; i++) {
        pos[i].x = player->dispPos.x;
        pos[i].y = player->dispPos.y;
        pos[i].z = player->dispPos.z;
        player = (M711_RIDER *)player->node.prev;
    }
}

float lbl_1_bss_30C;
s8 lbl_1_bss_310;

/* Moves the player with the stick (20 per second at full tilt), with some drag. */
u8 fn_1_9BC8(M711_RIDER *player, HuVecF *stick)
{
    if (lbl_1_bss_310 == 0) {
        lbl_1_bss_30C = 20.0 / fn_1_548(1.0f);
        lbl_1_bss_310 = 1;
    }
    player->move.x = player->vel.x + lbl_1_bss_30C * stick->x;
    player->move.y = player->vel.y + lbl_1_bss_30C * stick->y;
    player->move.x = player->move.x - 0.03 * player->vel.x;
    player->move.y = player->move.y - 0.03 * player->vel.y;
    player->pos.x += player->move.x;
    player->pos.y += player->move.y;
    M711_RiderClamp(player);
    return TRUE;
}

/* How each computer level plays, picked at random: 0 and 1 wander to a random point,
 * 2 goes for the coins, 3 and 4 go for the other things that come. */
s32 lbl_1_data_354[4][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 3 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3 },
    { 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4 },
};

/* Picks a new plan for a computer player, and how long to keep it (two to four seconds). */
static inline void M711_ComPick(M711_RIDER *player)
{
    float time;
    player->comMode = lbl_1_data_354[player->comDif][fn_1_22450() & 15];
    if (player->comMode < 2) {
        player->comTarget.x = fn_1_22534(-600.0f, 600.0f);
        player->comTarget.y = fn_1_22534(-450.0f, 300.0f);
    }
    time = fn_1_548(2.0f);
    time = fn_1_224D4() * time;
    player->comTimer = fn_1_5DC(2.0) + time;
}

void fn_1_9DE0(M711_RIDER *player)
{
    M711_ComPick(player);
}

/* The direction to the computer's target; TRUE (and no direction) when it is there. */
static inline u8 M711_ComSteer(M711_RIDER *player, HuVecF *dir)
{
    if (player->comTarget.x > 600.0f) {
        player->comTarget.x = 600.0f;
    }
    if (player->comTarget.x < -600.0f) {
        player->comTarget.x = -600.0f;
    }
    if (player->comTarget.y > 300.0f) {
        player->comTarget.y = 300.0f;
    }
    if (player->comTarget.y < -450.0f) {
        player->comTarget.y = -450.0f;
    }
    dir->x = player->comTarget.x - player->pos.x;
    dir->y = player->comTarget.y - (50.0 + player->pos.y);
    dir->z = 0.0f;
    if (fabs(dir->x) < 25.0 && fabs(dir->y) < 25.0) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        return TRUE;
    }
    PSVECNormalize(dir, dir);
    return FALSE;
}

u8 fn_1_9ED0(M711_RIDER *player, HuVecF *dir)
{
    return M711_ComSteer(player, dir);
}

/* Which kinds of thing (from fn_1_CC44 and the like) each computer level goes for. */
u8 lbl_1_data_454[4][5] = {
    { 1, 0, 0, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 1, 1, 1, 1, 0 },
    { 0, 0, 1, 1, 1 },
};

/* The computer's stick: follows its plan, and keeps away from what would hit it. */
void fn_1_A0D0(M711_RIDER *player, HuVecF *dir)
{
    HuVecF goal;
    HuVecF goal2;
    HuVecF goal3;
    HuVecF danger;
    s32 kind;
    s32 kind2;
    s32 kind3;
    s32 kind4;

    if (--player->comTimer < 0) {
        M711_ComPick(player);
    }
    kind = fn_1_CC44(&goal);
    switch (player->comMode) {
        case 2:
            if (kind >= 0 && lbl_1_data_454[player->comDif][kind]) {
                player->comTarget.x = goal.x;
                player->comTarget.y = goal.y;
                player->comTarget.z = goal.z;
            }
            break;
        case 3:
            kind2 = fn_1_D7F0(&player->startPos, &goal2);
            if (kind2 >= 0 && lbl_1_data_454[player->comDif][kind2]) {
                player->comTarget.x = goal2.x;
                player->comTarget.y = goal2.y;
                player->comTarget.z = goal2.z;
            }
            break;
        case 4:
            kind3 = fn_1_D954(&player->startPos, &player->pos, &goal3);
            if (kind3 >= 0 && lbl_1_data_454[player->comDif][kind3]) {
                player->comTarget.x = goal3.x;
                player->comTarget.y = goal3.y;
                player->comTarget.z = goal3.z;
            }
            break;
    }
    if (player->comMode == 0) {
        M711_ComSteer(player, dir);
    }
    else if (M711_ComSteer(player, dir)) {
        M711_ComPick(player);
    }
    if ((kind == 4 && player->comDif > 0) || (kind > 1 && kind < 4 && player->comDif == 0)) {
        fn_1_A7EC(player, dir, &goal);
    }
    else if (player->comDif == 3) {
        kind4 = fn_1_D954(&player->startPos, &player->pos, &danger);
        if (kind4 == 4) {
            fn_1_A7EC(player, dir, &danger);
        }
    }
}

/* Turns away from danger when it is closer than 350 (a random way when right on it). */
void fn_1_A7EC(M711_RIDER *player, HuVecF *dir, HuVecF *danger)
{
    float dx = player->pos.x - danger->x;
    float dy = (50.0f + player->pos.y) - danger->y;
    double dist2 = dx * dx + dy * dy;

    if (dist2 < 1.0) {
        float angle = M_PI * (fn_1_224FC(360.0f) - 180.0f) / 180.0;
        dir->x = cos(angle);
        dir->y = sin(angle);
    }
    else if (M711_Sqrt(dist2) < 350.0) {
        dir->x = dx;
        dir->y = dy;
        PSVECNormalize(dir, dir);
    }
}

/* The stick: the pad, or the computer (weaker at the easiest level). */
void fn_1_AA90(M711_RIDER *player, HuVecF *stick)
{
    stick->x = 0.0f;
    stick->y = 0.0f;
    stick->z = 0.0f;
    if (fn_1_1EB6C() == 2) {
        double x = 0.0f;
        double y = 0.0f;
        if (player->padNo < 0) {
            fn_1_A0D0(player, stick);
            if (player->comDif == 0) {
                stick->x *= 0.75;
                stick->y *= 0.75;
            }
        }
        else {
            x = HuPadStkXf[player->padNo];
            y = HuPadStkYf[player->padNo];
            stick->x = x;
            stick->y = y;
            stick->z = 0.0f;
        }
    }
}

/* The direction of the start point seen from the middle, in degrees. */
float fn_1_ABE8(M711_RIDER *player)
{
    float angle = 90.0 + 180.0 * (atan2(player->startPos.x, player->startPos.z) / M_PI);
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

M711_LINKNODE *fn_1_ACB0(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

/* Static init of file 6. */
void fn_1_AD08(void)
{
    M711_LINKNODE *head;

    lbl_1_bss_298 = fn_1_5F0(2);
    lbl_1_bss_29C = 210;
    lbl_1_bss_2A0 = 210;
    lbl_1_bss_2E4 = 120.0f;
    head = &lbl_1_bss_2F8;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_ADAC, &lbl_1_bss_2EC);
}

M711_LINKNODE *fn_1_ADAC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
void fn_1_AE04(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_AE64(f, end, func);
}
void fn_1_AE64(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
/* ---- File 7: the score boxes, the water and the things that come at the players ---- */

M711_SCORES *lbl_1_bss_10;

void *lbl_1_data_4E0[6] = { NULL, NULL, fn_1_B6C8, fn_1_B68C, fn_1_B5A0, NULL };

M711_SCORES *fn_1_AEC4(M711_SCORES *scores)
{
    M711_SCORES *self = scores;
    s32 i;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    {
        u8 *base = (u8 *)scores;
        if (base) {
            ;
        }
        lbl_1_bss_10 = (M711_SCORES *)base;
    }
    scores->listener.vtbl = lbl_1_data_4E0;
    scores->shown = FALSE;
    for (i = 0; i < 4; i++) {
        M711_SCOREENT *ent = &scores->ent[i];
    }
    return scores;
}
/* Lays out a score box of the given size at (x, y), kept on screen. */
static inline void M711_ScoresLayout(M711_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h)
{
    M711_SCOREENT *ent = &scores->ent[no];
    float boxH = h - 6.0f;
    float iconW = 0.0f;
    float width;
    float halfW;
    float halfH;
    float numX;

    if (icon) {
        iconW = 48.0f;
    }
    width = ((s32)(iconW + w) + 15) & 0xFFF0;
    halfW = width * 0.5f;
    halfH = boxH * 0.5f;
    if (x + halfW > 562.0f) {
        x = 562.0f - halfW;
    }
    if (x - halfW < 16.0f) {
        x = 16.0f + halfW;
    }
    if (y + halfH > 442.0f) {
        y = 442.0f - halfH;
    }
    if (y - halfH < 39.0f) {
        y = 39.0f + halfH;
    }
    numX = x - halfW;
    numX += iconW + (width - iconW) * 0.5f - 0.5f * w;
    ent->width = width;
    ent->boxX = x;
    ent->boxY = y;
    ent->numX = numX;
    ent->numY = y;
}

void fn_1_AF80(M711_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h)
{
    M711_ScoresLayout(scores, no, icon, x, y, w, h);
}

/* The corners of the screen; the layout keeps the boxes on it. */
const M711_XY lbl_1_rodata_3C0[4] = { { 0.0f, 0.0f }, { 640.0f, 0.0f }, { 0.0f, 480.0f }, { 640.0f, 480.0f } };

/* Player no's box with the character and a 3-digit coin count, hidden. */
void fn_1_B190(M711_SCORES *scores, s32 no, s32 charNo)
{
    float y = lbl_1_rodata_3C0[no].y;
    float x = lbl_1_rodata_3C0[no].x;
    M711_SCOREENT *ent;
    MGSCORE *score;

    M711_ScoresLayout(scores, no, 1, x, y, 60.0f, 48.0f);
    ent = &scores->ent[no];
    ent->win = 0;
    ent->box = MgScoreBoxCreateChar(ent->width, 48, charNo);
    MgScoreBoxTPLvlSet(ent->box, 0.0f);
    MgScoreBoxDispSet(ent->box, FALSE);
    MgScoreBoxCharColorSet(ent->box, no);
    MgScoreBoxPosSet(ent->box, ent->boxX, ent->boxY);
    ent->score = score = MgScoreCreate(MP7_DATANUM(0xBA001A), -1, TRUE);
    MgScoreDigitNumSet(score, 3);
    MgScoreDispOff(score);
    MgScorePosSet(score, ent->numX, ent->numY);
    MgScoreColorSet(score, 255, 216, 21);
    ent->charNo = charNo;
    ent->value = 0;
}

void fn_1_B4CC(M711_SCORES *scores, s32 no, s32 value)
{
    scores->ent[no].value = value;
}

void fn_1_B4DC(M711_SCORES *scores, s32 no)
{
    scores->ent[no].win = 1;
}

static inline void M711_ScoresShow(M711_SCOREENT *ent)
{
    MgScoreBoxPosSet(ent->box, ent->boxX, ent->boxY);
    MgScoreBoxDispSet(ent->box, TRUE);
    MgScoreBoxTPLvlSet(ent->box, 1.0f);
    MgScorePosSet(ent->score, 7.0f + ent->boxX - 10.0f, ent->boxY);
    MgScoreValueIntSet(ent->score, ent->value);
    MgScoreDispOn(ent->score);
    MgScoreTPLvlSet(ent->score, 1.0f);
}

void fn_1_B4F0(M711_SCORES *scores, M711_SCOREENT *ent)
{
    M711_ScoresShow(ent);
}

/* Once shown, the boxes follow the coin counts. */
void fn_1_B5A0(M711_SCORES *scores)
{
    s32 i;

    if (scores->shown) {
        for (i = 0; i < 4; i++) {
            M711_SCOREENT *ent = &scores->ent[i];
            M711_ScoresShow(ent);
        }
    }
}

/* Channel 2 (the play) shows the boxes. */
void fn_1_B68C(M711_SCORES *scores, s32 ch)
{
    scores->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
            break;
        case 2:
            scores->shown = TRUE;
            break;
        case 3:
        case 4:
            break;
    }
}

M711_SCORES *fn_1_B6C8(M711_SCORES *scores, s16 del)
{
    if (scores) {
        scores->listener.vtbl = lbl_1_data_4E0;
        if (&scores->shown) {
            lbl_1_bss_10 = NULL;
        }
        if (scores) {
            scores->listener.vtbl = lbl_1_data_17C;
            if (scores) {
                fn_1_1DF40(&scores->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(scores);
        }
    }
    return scores;
}
M711_WATER *lbl_1_bss_1C;
u8 lbl_1_data_4F8 = 0; /* fills the screen buffer */
void *lbl_1_data_4FC[5] = { NULL, NULL, fn_1_BAF0, fn_1_BC0C, fn_1_BC94 };

void *fn_1_B764(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
M711_WATER *fn_1_B7C0(M711_WATER *water)
{
    M711_WATER *self = water;
    u8 *base;
    u32 size;
    M711_VECTOR *vec;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    base = (u8 *)water;
    if (base) {
        ;
    }
    lbl_1_bss_1C = (M711_WATER *)base;
    fn_1_1F964(&water->model, (HU3D_MODEL_HOOK)fn_1_BF4C);
    water->listener.vtbl = lbl_1_data_4FC;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    vec = &water->screenBuf;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_C860(vec, size, &lbl_1_data_4F8);
    water->rippleData = HuDataSelHeapReadNum(MP7_DATANUM(0x5A0016), HU_MEMNUM_OVL, HEAP_MODEL);
    water->rippleAnim = HuSprAnimRead(HuDataSelHeapReadNum(MP7_DATANUM(0x5A0017), HU_MEMNUM_OVL, HEAP_MODEL));
    water->scrollX = 0.0f;
    water->scrollY = 0.0f;
    fn_1_2026C(&water->model, water);
    fn_1_200C0(&water->model, 2);
    PSMTXIdentity(water->mtx[0]);
    PSMTXIdentity(water->mtx[1]);
    PSMTXIdentity(water->mtx[2]);
    PSMTXIdentity(water->mtx[3]);
    GXInitTexObj(&water->screenTex, water->screenBuf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObj(&water->rippleTex, water->rippleData, 128, 128, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_TRUE);
    GXInitTexObjLOD(&water->rippleTex, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, 7.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return water;
}
M711_VECTOR *fn_1_B9D0(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
M711_VECTOR *fn_1_BA64(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
M711_WATER *fn_1_BAF0(M711_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_4FC;
        if (&water->screenBuf && &water->screenBuf && &water->screenBuf && water->screenBuf.data) {
            fn_1_12CF4(water->screenBuf.data);
        }
        if (&water->model && &water->model) {
            fn_1_1FCE4(&water->model, -1);
        }
        if (&water->model) {
            lbl_1_bss_1C = NULL;
        }
        if (water) {
            water->listener.vtbl = lbl_1_data_17C;
            if (water) {
                fn_1_1DF40(&water->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(water);
        }
    }
    return water;
}
void fn_1_BC0C(M711_WATER *water, s32 ch)
{
    water->listener.eventId &= ~(1 << ch);
}
/* The camera's position and how far the water reaches (1.6 times the far plane). */
void fn_1_BC24(HuVecF *pos, float *far)
{
    HuVecF tmp;
    float near;

    Hu3DCameraPosGet(1, pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &near, &near, far);
    *far *= 1.6;
}
/* Keeps the water plane under the camera and scrolls the ripple layers. */
void fn_1_BC94(M711_WATER *water)
{
    HuVecF pos;
    HuVecF tmp;
    float far;
    float near;
    float scale;

    Hu3DCameraPosGet(1, &pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &near, &near, &far);
    far *= 1.8;
    PSMTXScale(water->mtx[0], far, 1.0f, far);
    PSMTXTransApply(water->mtx[0], water->mtx[0], pos.x, 0.0f, pos.z);
    water->scrollX -= 1500.0f / fn_1_5F0(7);
    water->scrollY -= 1500.0f / fn_1_5F0(17);
    scale = far / 1500.0f;
    PSMTXScale(water->mtx[1], scale, scale, 1.0f);
    PSMTXTransApply(water->mtx[1], water->mtx[1], (pos.x - 0.5 * water->scrollX) / 1500.0, (pos.z + 0.8 * water->scrollY) / 1500.0, 0.0f);
    PSMTXScale(water->mtx[2], scale, scale, 1.0f);
    PSMTXTransApply(water->mtx[2], water->mtx[2], (pos.x + water->scrollX) / 1500.0f, (pos.z + water->scrollY) / 1500.0f, 0.0f);
    PSMTXScale(water->mtx[3], scale, scale, 1.0f);
    PSMTXTransApply(water->mtx[3], water->mtx[3], pos.x / 1500.0f, pos.z / 1500.0f, 0.0f);
}
void fn_1_BF4C(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_C198(model->hookData, mtx);
}
/* Copies the frame drawn so far into the screen texture and projects it from the camera. */
void fn_1_BF84(M711_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx)
{
    float fov;
    float tmp;
    Mtx texM;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->screenBuf.data, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screenTex, texMap);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(texM, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *mtx, texM);
    GXLoadTexMtxImm(texM, texMtx, GX_MTX3x4);
}
void fn_1_C09C(M711_WATER *water, s32 texMap, s32 texMtx)
{
    GXLoadTexObj(&water->rippleTex, texMap);
    GXLoadTexMtxImm(water->mtx[2], texMtx, GX_MTX2x4);
}
void fn_1_C0E8(M711_WATER *water, s32 texMap, s32 texMtx)
{
    HuSprTexLoad(water->rippleAnim, 0, texMap, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->mtx[3], texMtx, GX_MTX2x4);
}
void fn_1_C148(M711_WATER *water, s32 stage, s32 texMap, s32 texCoord)
{
    GXSetIndTexOrder(stage, texCoord, texMap);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}
/* Water mesh colors (RGBA4). */
const u16 lbl_1_rodata_400[2] = { 0x05E4, 0x03C3 };

/* Water tint (KColor 0). */
const GXColor lbl_1_rodata_404 = { 0x10, 0x10, 0x10, 0x16 };

const float lbl_1_rodata_44C[3][2][3] = {
    { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } },
    { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
    { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
};

/* Draws the water: the screen copy bent by two scrolling ripple layers. */
void fn_1_C198(M711_WATER *water, Mtx *view)
{
    Mtx mv;
    GXColor kcolor;

    PSMTXConcat(*view, water->mtx[0], mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    M711_WaterScreenTex(water, GX_TEXMAP0, GX_TEXMTX0, &mv);
    GXLoadTexObj(&water->rippleTex, GX_TEXMAP1);
    GXLoadTexMtxImm(water->mtx[2], GX_TEXMTX1, GX_MTX2x4);
    HuSprTexLoad(water->rippleAnim, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->mtx[3], GX_TEXMTX2, GX_MTX2x4);
    GXLoadTexMtxImm(water->mtx[1], GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])lbl_1_rodata_44C[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])lbl_1_rodata_44C[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float (*)[3])lbl_1_rodata_44C[2], 0);
    GXSetNumIndStages(2);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexOrder(GX_INDTEXSTAGE1, GX_TEXCOORD3, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE1, GX_ITS_1, GX_ITS_1);
    kcolor = lbl_1_rodata_404;
    GXSetTevKColor(GX_KCOLOR0, kcolor);
    GXSetNumTevStages(4);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K0_A);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    fn_1_C754(water);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

/* The water mesh: a fan of 31 vertices. */
const GXVtxDescList lbl_1_rodata_494[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};

const GXVtxAttrFmtList lbl_1_rodata_4B4[5] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL },
};

const s16 lbl_1_rodata_500[96] ATTRIBUTE_ALIGN(32) = {
    0, 0, 0, 0, 0, 8192,
    -1761, 0, 8000, -3439, 0, 7434,
    -4957, 0, 6521, -6243, 0, 5303,
    -7237, 0, 3837, -7893, 0, 2191,
    -8179, 0, 443, -8084, 0, -1325,
    -7610, 0, -3032, -6780, 0, -4597,
    -5633, 0, -5947, -4223, 0, -7019,
    -2615, 0, -7763, -885, 0, -8143,
    885, 0, -8143, 2615, 0, -7763,
    4223, 0, -7019, 5633, 0, -5947,
    6780, 0, -4597, 7610, 0, -3032,
    8084, 0, -1325, 8179, 0, 443,
    7893, 0, 2191, 7237, 0, 3837,
    6243, 0, 5303, 4957, 0, 6521,
    3439, 0, 7434, 1761, 0, 8000,
};

const s16 lbl_1_rodata_5C0[64] ATTRIBUTE_ALIGN(32) = {
    8192, 8192, 8192, 16384, 6430, 16192, 4752, 15626,
    3234, 14713, 1948, 13495, 954, 12029, 298, 10383,
    12, 8635, 107, 6866, 581, 5159, 1411, 3594,
    2558, 2244, 3968, 1172, 5576, 428, 7306, 48,
    9077, 48, 10807, 428, 12415, 1172, 13825, 2244,
    14972, 3594, 15802, 5159, 16276, 6866, 16371, 8635,
    16085, 10383, 15429, 12029, 14435, 13495, 13149, 14713,
    11631, 15626, 9953, 16192,
};

const u8 lbl_1_rodata_640[0x60] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02,
    0x00, 0x02, 0x03, 0x00, 0x03, 0x04, 0x00, 0x04, 0x05, 0x00, 0x05, 0x06,
    0x00, 0x06, 0x07, 0x00, 0x07, 0x08, 0x00, 0x08, 0x09, 0x00, 0x09, 0x0A,
    0x00, 0x0A, 0x0B, 0x00, 0x0B, 0x0C, 0x00, 0x0C, 0x0D, 0x00, 0x0D, 0x0E,
    0x00, 0x0E, 0x0F, 0x00, 0x0F, 0x10, 0x00, 0x10, 0x11, 0x00, 0x11, 0x12,
    0x00, 0x12, 0x13, 0x00, 0x13, 0x14, 0x00, 0x14, 0x15, 0x00, 0x15, 0x16,
    0x00, 0x16, 0x17, 0x00, 0x17, 0x18, 0x00, 0x18, 0x19, 0x00, 0x19, 0x1A,
    0x00, 0x1A, 0x1B, 0x00, 0x1B, 0x1C, 0x00, 0x1C, 0x1D, 0x00, 0x1D, 0x01,
};

void fn_1_C754(M711_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_494);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_4B4);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_500, 6);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_400, 2);
    GXSetArray(GX_VA_TEX0, (void *)lbl_1_rodata_5C0, 4);
    GXCallDisplayList((void *)lbl_1_rodata_640, 0x60);
}
M711_VECTOR *fn_1_C7DC(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* vector<u8>(num, *value) into an empty vector. */
void fn_1_C860(M711_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > M711_VecMaxU8(vec)) {
        fprintf(M711_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_12BF4(num);
    if (data == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}
void *fn_1_C958(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
M711_ITEMS *lbl_1_bss_18;
M711_CAMDIR *lbl_1_bss_318; /* the camera, for the course path */
Mtx lbl_1_bss_31C; /* the camera matrix */
HuVecF lbl_1_bss_34C; /* the camera position */
HuVecF lbl_1_bss_358; /* where the next thing to come will be on the plane */
s32 lbl_1_bss_364; /* and its kind, or -1 */
float lbl_1_bss_368; /* frames since the play started */
M711_DTORLINK lbl_1_bss_36C;
M711_LINKNODE lbl_1_bss_378; /* the things that come */

void *lbl_1_data_564[5] = { NULL, NULL, fn_1_CAF0, fn_1_D2DC, fn_1_D26C };

M711_ITEMS *fn_1_C9B4(M711_ITEMS *items)
{
    M711_ITEMS *self = items;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    {
        M711_MODEL *base = (M711_MODEL *)items;
        lbl_1_bss_18 = (M711_ITEMS *)base;
    }
    items->listener.vtbl = lbl_1_data_564;
    fn_1_1F880(&items->models[0], MP7_DATANUM(0x5A000B));
    fn_1_1F880(&items->models[1], MP7_DATANUM(0x5A000C));
    fn_1_1F880(&items->models[2], MP7_DATANUM(0x5A000D));
    fn_1_1F880(&items->models[3], MP7_DATANUM(0x5A000E));
    fn_1_1F880(&items->models[4], MP7_DATANUM(0x5A000F));
    lbl_1_bss_318 = lbl_1_bss_24;
    fn_1_1FD2C(&items->models[0], HU3D_ATTR_DISPOFF);
    fn_1_1FD2C(&items->models[1], HU3D_ATTR_DISPOFF);
    fn_1_1FD2C(&items->models[2], HU3D_ATTR_DISPOFF);
    fn_1_1FD2C(&items->models[3], HU3D_ATTR_DISPOFF);
    fn_1_1FD2C(&items->models[4], HU3D_ATTR_DISPOFF);
    fn_1_CE00(items);
    return items;
}

M711_ITEMS *fn_1_CAF0(M711_ITEMS *items, s16 del)
{
    if (items) {
        items->listener.vtbl = lbl_1_data_564;
        fn_1_D588();
        if (&items->models[4] && &items->models[4]) {
            fn_1_1FCE4(&items->models[4], -1);
        }
        if (&items->models[3] && &items->models[3]) {
            fn_1_1FCE4(&items->models[3], -1);
        }
        if (&items->models[2] && &items->models[2]) {
            fn_1_1FCE4(&items->models[2], -1);
        }
        if (&items->models[1] && &items->models[1]) {
            fn_1_1FCE4(&items->models[1], -1);
        }
        if (&items->models[0] && &items->models[0]) {
            fn_1_1FCE4(&items->models[0], -1);
        }
        if (&items->models[0]) {
            lbl_1_bss_18 = NULL;
        }
        if (items) {
            items->listener.vtbl = lbl_1_data_17C;
            if (items) {
                fn_1_1DF40(&items->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(items);
        }
    }
    return items;
}

/* The next thing to come (for the computer players): where it will be, and its kind. */
s32 fn_1_CC44(HuVecF *pos)
{
    pos->x = lbl_1_bss_358.x;
    pos->y = lbl_1_bss_358.y;
    pos->z = lbl_1_bss_358.z;
    return lbl_1_bss_364;
}

/* The size of each kind: three coins of 5, 10 and 30, a coin bag of 50 and a bomb. */
const float lbl_1_rodata_6A0[5] = { 180.0f, 180.0f, 180.0f, 180.0f, 300.0f };
const HuVecF lbl_1_rodata_6B4 = { 0.0f, 1.0f, 0.0f };

/* A random point on the plane in front of the camera at time t, kept in by the size of
 * the kind: pos in the world and plane on the plane. */
static inline void M711_ItemPlace(HuVecF *pos, HuVecF *plane, float t, s32 kind)
{
    HuVecF eye;
    HuVecF at;
    Mtx mtx;
    float margin;

    fn_1_3C4C(lbl_1_bss_318, &eye, t);
    fn_1_3C4C(lbl_1_bss_318, &at, 3.0f + t);
    C_MTXLookAt(mtx, &eye, (HuVecF *)&lbl_1_rodata_6B4, &at);
    PSMTXInverse(mtx, mtx);
    margin = 0.6f * (lbl_1_rodata_6A0[kind] * 0.5f);
    plane->x = fn_1_22534(-600.0f + margin, 600.0f - margin);
    plane->y = fn_1_22534(-350.0f + margin, 350.0f - margin);
    plane->z = 0.0f;
    PSMTXMultVecSR(mtx, plane, pos);
    PSVECAdd(&eye, pos, pos);
    plane->z = pos->z;
}

void fn_1_CC84(M711_ITEMS *items, HuVecF *pos, HuVecF *plane, float t, s32 kind)
{
    M711_ItemPlace(pos, plane, t, kind);
}

/* The 35 things of a play, in this order of kinds. */
const s32 lbl_1_rodata_6E0[35] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3,
    4, 4,
};

/* Spreads the 35 things over 100 shuffled times along the camera's path, from three
 * seconds after its start to three seconds before its end. */
void fn_1_CE00(M711_ITEMS *items)
{
    s32 num = 100;
    float maxTime = M711_CamMaxTime(lbl_1_bss_318);
    float start = 180.0f;
    float step = (maxTime - 360.0) / num;
    float times[100];
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        times[i] = start + step * i;
    }
    for (j = 0; j < num; j++) {
        s32 r = num * (fn_1_22450() & 0xFFFF) / 0x10000;
        float a = times[j];
        float b = times[r];
        times[r] = a;
        times[j] = b;
    }
    for (k = 0; k < 35; k++) {
        float t = times[k];
        s32 kind = lbl_1_rodata_6E0[k];
        HuVecF eye;
        HuVecF at;
        HuVecF plane;
        HuVecF pos;
        Mtx mtx;
        float margin;
        void *obj;

        fn_1_3C4C(lbl_1_bss_318, &eye, t);
        fn_1_3C4C(lbl_1_bss_318, &at, 3.0f + t);
        C_MTXLookAt(mtx, &eye, (HuVecF *)&lbl_1_rodata_6B4, &at);
        PSMTXInverse(mtx, mtx);
        margin = 0.6f * (lbl_1_rodata_6A0[kind] * 0.5f);
        plane.x = fn_1_22534(-600.0f + margin, 600.0f - margin);
        plane.y = fn_1_22534(-350.0f + margin, 350.0f - margin);
        plane.z = 0.0f;
        PSMTXMultVecSR(mtx, &plane, &pos);
        PSVECAdd(&eye, &pos, &pos);
        plane.z = pos.z;
        switch (lbl_1_rodata_6E0[k]) {
            case 0:
                obj = fn_1_12BF4(sizeof(M711_ITEM));
                if (obj) {
                    obj = fn_1_D328(obj, &items->models[0], 0, &pos, &plane, t);
                }
                break;
            case 1:
                obj = fn_1_12BF4(sizeof(M711_ITEM));
                if (obj) {
                    obj = fn_1_D328(obj, &items->models[1], 1, &pos, &plane, t);
                }
                break;
            case 2:
                obj = fn_1_12BF4(sizeof(M711_ITEM));
                if (obj) {
                    obj = fn_1_D328(obj, &items->models[2], 2, &pos, &plane, t);
                }
                break;
            case 3:
                obj = fn_1_12BF4(sizeof(M711_ITEM));
                if (obj) {
                    obj = fn_1_D328(obj, &items->models[3], 3, &pos, &plane, t);
                }
                break;
            case 4:
                obj = fn_1_12BF4(sizeof(M711_ITEM));
                if (obj) {
                    obj = fn_1_D328(obj, &items->models[4], 4, &pos, &plane, t);
                }
                break;
        }
    }
}

void fn_1_D26C(M711_ITEMS *items)
{
    fn_1_D6E4();
    lbl_1_bss_368 += 1.0f;
    fn_1_3DA0(lbl_1_bss_318, lbl_1_bss_31C, &lbl_1_bss_34C);
    fn_1_D674();
    fn_1_DB30();
}

/* Channel 2 (the play) starts the clock. */
void fn_1_D2DC(M711_ITEMS *items, s32 ch)
{
    items->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
            break;
        case 2:
            lbl_1_bss_368 = 0.0f;
            break;
        case 3:
        case 4:
            break;
    }
}

M711_PTMF lbl_1_data_540 = { 0, -1, fn_1_E2A0 };
M711_PTMF lbl_1_data_54C = { 0, -1, fn_1_E490 };
M711_PTMF lbl_1_data_558 = { 0, -1, fn_1_E510 };

M711_ITEM *fn_1_D328(M711_ITEM *item, M711_MODEL *src, s32 kind, HuVecF *pos, HuVecF *plane, float time)
{
    M711_ITEM *self = item;

    fn_1_1DF34(&self->node);
    fn_1_1FB80(&item->model, src);
    item->kind = kind;
    item->pos = *pos;
    item->planePos = *plane;
    item->caught = FALSE;
    item->touched = FALSE;
    item->bestDist = 1000.0f;
    item->time = time;
    fn_1_1DFF8(&item->node, &lbl_1_bss_378);
    fn_1_200C0(&item->model, 4);
    fn_1_200F8(&item->model, 1);
    fn_1_1FD2C(&item->model, HU3D_ATTR_DISPOFF);
    fn_1_1FD2C(&item->model, HU3D_ATTR_NOCULL);
    fn_1_1FD2C(&item->model, HU3D_MOTATTR_PAUSE);
    fn_1_1FD2C(&item->model, HU3D_ATTR_NOCULL);
    fn_1_1FE4C(&item->model, &item->pos);
    fn_1_20040(&item->model, 1.0f);
    M711_SETSTATE(item, lbl_1_data_540);
    return item;
}
M711_LINKNODE *fn_1_D4AC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

M711_ITEM *fn_1_D504(M711_ITEM *item, s16 del)
{
    if (item) {
        if (&item->model && &item->model) {
            fn_1_1FCE4(&item->model, -1);
        }
        if (item) {
            fn_1_1DF40(&item->node, 0);
        }
        if (del > 0) {
            fn_1_12CF4(item);
        }
    }
    return item;
}

static inline u8 M711_ItemsEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_378.prev == &lbl_1_bss_378 && lbl_1_bss_378.prev == lbl_1_bss_378.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every thing. */
void fn_1_D588(void)
{
    while (!M711_ItemsEmpty()) {
        M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.next;
        if (item) {
            if (&item->model && &item->model) {
                fn_1_1FCE4(&item->model, -1);
            }
            if (item) {
                fn_1_1DF40(&item->node, 0);
            }
            fn_1_12CF4(item);
        }
    }
}

void fn_1_D674(void)
{
    fn_1_E5E0(&lbl_1_bss_378, (void (*)(void *))fn_1_D6A4);
}

void fn_1_D6A4(M711_ITEM *item)
{
    M711_CALLPTMF1(item->state, item);
    fn_1_E540(item);
}

/* Finds the next thing to come. */
void fn_1_D6E4(void)
{
    M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.prev;
    M711_LINKNODE *head = &lbl_1_bss_378;
    float best = 100000.0f;

    lbl_1_bss_364 = -1;
    while ((M711_LINKNODE *)item != head) {
        float dt = item->time - lbl_1_bss_368;
        if (dt > 0.0f && best > dt) {
            best = dt;
            lbl_1_bss_358.x = item->planePos.x;
            lbl_1_bss_358.y = item->planePos.y;
            lbl_1_bss_358.z = item->planePos.z;
            lbl_1_bss_364 = item->kind;
        }
        item = (M711_ITEM *)item->node.prev;
    }
}

/* The coin nearest to from that is still to come; returns its kind (or -1). */
s32 fn_1_D7F0(HuVecF *from, HuVecF *pos)
{
    M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.prev;
    M711_LINKNODE *head = &lbl_1_bss_378;
    double best = 300000000.0;
    s32 kind = -1;

    while ((M711_LINKNODE *)item != head) {
        float dt = item->time - lbl_1_bss_368;
        if (dt > 0.0f && item->kind < 4) {
            float dx = item->pos.x - from->x;
            float dy = item->pos.y - from->y;
            float dz = item->pos.z - from->z;
            double dist2 = dz * dz + (dx * dx + dy * dy);
            if (best > dist2) {
                best = dist2;
                kind = item->kind;
                pos->x = item->planePos.x;
                pos->y = item->planePos.y;
                pos->z = item->planePos.z;
            }
        }
        item = (M711_ITEM *)item->node.prev;
    }
    return kind;
}

/* Of the coins coming close (within about 5200), the one nearest to at on the plane. */
s32 fn_1_D954(HuVecF *from, HuVecF *at, HuVecF *pos)
{
    M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.prev;
    M711_LINKNODE *head = &lbl_1_bss_378;
    double best = 2000000.0;
    s32 kind = -1;

    while ((M711_LINKNODE *)item != head) {
        float dt = item->time - lbl_1_bss_368;
        if (dt > 0.0f && item->kind < 4) {
            float dx = item->pos.x - from->x;
            float dy = item->pos.y - from->y;
            float dz = item->pos.z - from->z;
            double dist2 = dz * dz + (dx * dx + dy * dy);
            if (27000000.0 > dist2) {
                float px = item->planePos.x - at->x;
                float py = item->planePos.y - (50.0f + at->y);
                double plane2 = px * px + py * py;
                if (best > plane2) {
                    best = plane2;
                    kind = item->kind;
                    pos->x = item->planePos.x;
                    pos->y = item->planePos.y;
                    pos->z = item->planePos.z;
                }
            }
        }
        item = (M711_ITEM *)item->node.prev;
    }
    return kind;
}

/* The points of each kind: coins of 5, 10 and 30, a bag of 50, and a bomb that loses every coin. */
const s32 lbl_1_rodata_7AC[5] = { 5, 10, 30, 50, -100 };

/* Gives each thing that was touched to the player who came closest. */
void fn_1_DB30(void)
{
    M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.prev;
    M711_LINKNODE *head = &lbl_1_bss_378;

    while ((M711_LINKNODE *)item != head) {
        if (item->touched && !item->caught) {
            fn_1_7B88(item->catcher, lbl_1_rodata_7AC[item->kind]);
            fn_1_E1F8(item);
        }
        item = (M711_ITEM *)item->node.prev;
    }
}

/* Player no at pos touches what passes near the plane within its size on screen. */
void fn_1_DBCC(HuVecF *pos, s32 no)
{
    M711_ITEM *item = (M711_ITEM *)lbl_1_bss_378.prev;
    M711_LINKNODE *head = &lbl_1_bss_378;
    s32 unused = 0;
    HuVecF rel;
    HuVecF view;
    HuVecF scr;

    PSVECSubtract(pos, &lbl_1_bss_34C, &rel);
    PSMTXMultVec(lbl_1_bss_31C, &rel, &view);
    Hu3D3Dto2D(pos, 1, &scr);
    while ((M711_LINKNODE *)item != head) {
        if (fabs(item->pos.z - pos->z) < 1000.0 && !item->caught) {
            HuVecF itemRel;
            HuVecF itemView;
            float depth;
            PSVECSubtract(&item->pos, &lbl_1_bss_34C, &itemRel);
            PSMTXMultVec(lbl_1_bss_31C, &itemRel, &itemView);
            depth = -itemView.z;
            if (fabs(1500.0f - depth) < 300.0) {
                HuVecF itemPos = item->pos;
                HuVecF itemScr;
                HuVecF edge;
                HuVecF edgeScr;
                float dx;
                float dy;
                float radius;
                float dist;
                Hu3D3Dto2D(&itemPos, 1, &itemScr);
                edge = itemPos;
                edge.x += 10.0f + lbl_1_rodata_6A0[item->kind] * 0.5f;
                Hu3D3Dto2D(&edge, 1, &edgeScr);
                dx = itemScr.x - edgeScr.x;
                dy = itemScr.y - edgeScr.y;
                radius = M711_Sqrt(dx * dx + dy * dy);
                dx = scr.x - itemScr.x;
                dy = scr.y - itemScr.y;
                dist = M711_Sqrt(dx * dx + dy * dy);
                if (dist < radius) {
                    item->touched = TRUE;
                    if (item->bestDist > dist) {
                        item->bestDist = dist;
                        item->catcher = no;
                    }
                }
            }
        }
        item = (M711_ITEM *)item->node.prev;
    }
}

/* Caught: plays its motion, then hides. */
void fn_1_E1F8(M711_ITEM *item)
{
    item->caught = TRUE;
    fn_1_20088(&item->model, 1.0f);
    fn_1_1FD64(&item->model, HU3D_ATTR_TPLVL_SET);
    fn_1_1FD64(&item->model, HU3D_MOTATTR_PAUSE);
    fn_1_1FD64(&item->model, HU3D_MOTATTR_SHAPE_PAUSE);
    M711_SETSTATE(item, lbl_1_data_54C);
}

/* Coming: fades in from 5000 to 4500 in front of the camera and out just past the
 * plane at 1500 (from 1300 to 800). */
void fn_1_E2A0(M711_ITEM *item)
{
    HuVecF rel;
    HuVecF view;

    PSVECSubtract(&item->pos, &lbl_1_bss_34C, &rel);
    PSMTXMultVec(lbl_1_bss_31C, &rel, &view);
    if (!item->caught) {
        float alpha = 1.0f;
        float depth = -view.z;
        if (depth > 1500.0f) {
            if (depth < 5000.0f) {
                fn_1_200C0(&item->model, 4);
                fn_1_1FD64(&item->model, HU3D_ATTR_DISPOFF);
                alpha = 1.0 - (depth - 4500.0) / 500.0;
            }
            else {
                alpha = -1.0f;
                fn_1_1FD2C(&item->model, HU3D_ATTR_DISPOFF);
            }
        }
        else if (depth > 1300.0) {
            fn_1_200C0(&item->model, 5);
            fn_1_1FD64(&item->model, HU3D_ATTR_DISPOFF);
        }
        else {
            alpha = (depth - 800.0) / 500.0;
            fn_1_200C0(&item->model, 6);
        }
        if (alpha >= 1.0f) {
            alpha = 1.0f;
            fn_1_200C0(&item->model, 5);
        }
        else if (alpha < 0.0f) {
            fn_1_1FD2C(&item->model, HU3D_ATTR_DISPOFF);
            alpha = 0.0f;
        }
        fn_1_20088(&item->model, alpha);
    }
}

void fn_1_E490(M711_ITEM *item)
{
    if (Hu3DMotionEndCheck(item->model.id)) {
        M711_SETSTATE(item, lbl_1_data_558);
    }
}

void fn_1_E510(M711_ITEM *item)
{
    fn_1_1FD2C(&item->model, HU3D_ATTR_DISPOFF);
}

void fn_1_E540(M711_ITEM *item)
{
    fn_1_202AC(&item->model, lbl_1_bss_31C);
    fn_1_1FE4C(&item->model, &item->pos);
}

void *fn_1_E584(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
void fn_1_E5E0(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_E640(f, end, func);
}
void fn_1_E640(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
void fn_1_E6A0(void)
{
    M711_LINKNODE *head = &lbl_1_bss_378;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_E6F8, &lbl_1_bss_36C);
}
M711_LINKNODE *fn_1_E6F8(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

