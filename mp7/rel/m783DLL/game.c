#include "REL/m783DLL.h"
#include "mp6_ppc_math.h"
void __construct_array(void *block, void (*ctor)(void *), void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
#include "REL/m783DLL_vec.h"

#define M783_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M783_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M783_SETSTATE(obj, lbl)      \
    {                                \
        M783_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* An eased value: num frames from from to to. */
typedef struct M783_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M783_EASE;

/* The camera director (lbl_1_bss_30): moves the centre of the four-way split. */
typedef struct M783_CAMDIR_s {
    M783_LISTENER listener; /* 0x00 */
    M783_EVRECV recv; /* 0x10 */
    M783_EASE ease; /* 0x14 */
    float delay; /* 0x28: part of the ease spent before the split moves */
    float x0; /* 0x2C */
    float x1; /* 0x30 */
    float y0; /* 0x34 */
    float y1; /* 0x38 */
} M783_CAMDIR;

/* A player's camera (one per player, in lbl_1_bss_20). */
typedef struct M783_PCAM_s {
    M783_LISTENER listener; /* 0x00 */
    M783_CAMERA cam; /* 0x10 */
    M783_PTMF state; /* 0x34 */
    s32 index; /* 0x40 */
    u16 mask; /* 0x44 */
    M783_CAMQUAT pose0; /* 0x48 */
    M783_CAMQUAT pose1; /* 0x64 */
    M783_EASE ease; /* 0x80 */
    Mtx mtx; /* 0x94: view matrix */
    M783_DEBUGCAM dbg; /* 0xC4 */
} M783_PCAM; /* 0xEC */

typedef struct M783_RUNNER_s M783_RUNNER;
typedef struct M783_COURSE_s M783_COURSE;

/* A runner's input source (vtbl lbl_1_data_CC: dtor, reset, get). */
typedef struct M783_INPUT_s {
    void **vtbl; /* 0x00 */
    M783_RUNNER *runner; /* 0x04 */
} M783_INPUT;

/* A human runner's stick (two runners share a pad: main stick and C stick). */
typedef struct M783_PADINPUT_s {
    M783_INPUT base; /* 0x00 */
} M783_PADINPUT;

/* A computer runner: walks from course point to course point, stopping now and then. */
typedef struct M783_COMINPUT_s {
    M783_INPUT base; /* 0x00 */
    s32 level; /* 0x08: row of lbl_1_rodata_E8 */
    s32 point; /* 0x0C: course point it heads for */
    float unk10; /* 0x10 */
    s32 waits; /* 0x14 */
    s32 wait; /* 0x18: frames left to stand still */
} M783_COMINPUT;

typedef struct M783_COMLEVEL_s {
    float stopMin; /* 0x00 */
    float stopMax; /* 0x04 */
    float waitSec; /* 0x08 */
    s32 waits; /* 0x0C */
} M783_COMLEVEL;

/* Holds the minigame's sprite animations while it exists (lbl_1_bss_40). */
typedef struct M783_TEXHOLD_s {
    u32 unused; /* 0x00 */
} M783_TEXHOLD;

/* The game's systems: event broadcaster owner, object manager, timer and textures. */
typedef struct M783_GAMESYS_s {
    void *owner; /* 0x00 */
    M783_GOBJMAN objMan; /* 0x04 */
    s32 time; /* 0x34: frames until the timer shows */
    M783_TIMER timer; /* 0x38 */
    M783_TEXHOLD tex; /* 0x3C */
    s32 busy; /* 0x40 */
    u8 finished; /* 0x44 */
} M783_GAMESYS; /* 0x48 */

/* The minigame (vtbl lbl_1_data_F8). */
typedef struct M783_GAME_s {
    M783_MGCORE core; /* 0x000 */
    M783_THREAD thread; /* 0x030 */
    M783_EVRECV recv; /* 0x368 */
    M783_GAMESYS *sys; /* 0x36C */
} M783_GAME;

/* A point body moved by velocity and pushed out of the course collision. */
typedef struct M783_BODY_s {
    HuVecF pos; /* 0x00 */
    u8 active; /* 0x0C */
    u32 flags; /* 0x10: codes of the polygons hit this frame */
    HuVecF prev; /* 0x14 */
    HuVecF vel; /* 0x20 */
} M783_BODY; /* 0x2C */

/* A value wrapped into [min, max): the runners' facing angle. */
typedef struct M783_WRAP_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M783_WRAP;

typedef struct M783_TEAM_s M783_TEAM;

/* The round shadow under a runner's lamp (vtbl lbl_1_data_324). */
typedef struct M783_SHADOWHOOK_s {
    M783_HOOKOBJ hook; /* 0x00 */
    HuVecF *pos; /* 0x08 */
} M783_SHADOWHOOK;

/* A runner: one of a team of two holding a rope with a lamp (vtbl lbl_1_data_334). */
struct M783_RUNNER_s {
    M783_PLAYER player; /* 0x00 */
    M783_LISTENER listener; /* 0x18 */
    void **vtbl; /* 0x28 */
    M783_PTMF state; /* 0x2C */
    M783_RUNNER *partner; /* 0x38 */
    s32 lane; /* 0x3C: 0 left (main stick), 1 right */
    s32 padNo; /* 0x40 */
    u16 camMask; /* 0x44 */
    u8 done : 1; /* 0x46 */
    u32 ground; /* 0x48: codes of the floor polygons touched */
    s32 gate; /* 0x4C: last gate passed */
    M783_BODY body; /* 0x50 */
    HuVecF move; /* 0x7C: this frame's walk */
    HuVecF anchor; /* 0x88: partner's last spot on the ground */
    M783_WRAP angle; /* 0x94 */
    M783_TEAM *team; /* 0xA4 */
    M783_SHADOWHOOK *shadow; /* 0xA8 */
    M783_TAGPT tag; /* 0xAC */
    HuVecF lamp; /* 0xC8 */
    M783_INPUT *input; /* 0xD4 */
}; /* 0xD8 */

/* The race manager: passes the game's events to the runners (vtbl lbl_1_data_354). */
typedef struct M783_RACE_s {
    M783_EVRECV recv; /* 0x00 */
    M783_LISTENER listener; /* 0x04 */
} M783_RACE;

/* A team's rope: a chain of point bodies between the two runners' lamps, drawn as a tube by
   its own hook (vtbl lbl_1_data_3C8). When a runner reaches the goal the rope is cut into
   pieces that fall away. */
struct M783_TEAM_s {
    M783_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
    s32 index; /* 0x08: team number, picks the texture and camera */
    float segLen; /* 0x0C: rope length / 1.2 */
    u8 cut : 1; /* 0x10 */
    M783_VECTOR bodies; /* 0x14: M783_BODY, the inner rope points */
    M783_VECTOR points; /* 0x20: HuVecF *: lamp A, each body, lamp B */
    HuVecF *pinned; /* 0x2C: point that stays put once both lamps are under water */
    HuVecF *posA; /* 0x30: runner A's body position */
    HuVecF *posB; /* 0x34: runner B's body position */
    M783_VECTOR pieces; /* 0x38: M783_ROPEPIECE * after the cut */
}; /* 0x44 */

/* One falling piece of a cut rope: two bodies held len apart. */
typedef struct M783_ROPEPIECE_s {
    float len; /* 0x00 */
    M783_BODY body[2]; /* 0x04, 0x30 */
} M783_ROPEPIECE; /* 0x5C */

/* One of four creatures; only one shows at a time (lbl_1_bss_148), to one camera. */
typedef struct M783_PEEKER_s {
    M783_LISTENER listener; /* 0x00 */
    M783_MODEL model; /* 0x10 */
    M783_PTMF state; /* 0x14 */
    char *objName; /* 0x20: the model object it peeks from */
    s32 wait; /* 0x24: frames until it tries */
} M783_PEEKER; /* 0x28 */

typedef struct M783_PEEKERDEF_s {
    u32 dataNum;
    char *objName;
} M783_PEEKERDEF;

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M783_PIVOT_s {
    u8 op;
    s32 *pivot;
} M783_PIVOT;
#define M783_LESS(x, pred) ((x) < *(pred)->pivot)
#define M783_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* math.h's sqrt, written out (the target inlines it). */
extern int __float_nan[];
extern int __float_huge[];
static inline double M783_Sqrt(double x)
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

/* The lamps along the course walls: the lamp model and one flame model per lamp post. */
typedef struct M783_LIGHTS_s {
    M783_MODEL model; /* 0x00 */
    M783_VECTOR flames; /* 0x04: M783_MODEL * */
} M783_LIGHTS; /* 0x10 */

/* The course (lbl_1_bss_38): the stage model, the lanes, collision, gates and course points. */
struct M783_COURSE_s {
    M783_LISTENER listener; /* 0x00 */
    M783_MODEL model; /* 0x10 */
    M783_LIGHTS lights; /* 0x14 */
    M783_VECTOR lanes; /* 0x24: M783_MODEL * */
    M783_VECTOR cols; /* 0x30: M783_MODEL *, collision only */
    M783_VECTOR passes; /* 0x3C: HuVecF, left and right post of each gate */
    M783_VECTOR points[2]; /* 0x48: HuVecF, course points per lane */
}; /* 0x60 */

typedef struct M783_POINTNAMES_s {
    char *prefix;
    s32 num;
} M783_POINTNAMES;


/* Functions defined further down that earlier code needs. */
float fn_1_19D8(M783_EASE *ease);
void fn_1_1AB8(M783_EASE *ease, float to, s32 num);
void fn_1_1AFC(M783_EASE *ease, float from, float to, s32 num);
float fn_1_1B30(float sec);
s32 fn_1_1B4C(s32 min);
M783_VECTOR *fn_1_1B58(M783_VECTOR *vec, s16 del);
M783_COURSE *fn_1_3084(M783_COURSE *course);
void fn_1_3B6C(M783_COURSE *course, s32 lane, s32 point, HuVecF *out);
void fn_1_DE5C(void);
void fn_1_6088(void);
void fn_1_6DE8(M783_RUNNER *runner, float x, float z);
u8 fn_1_6F1C(M783_RUNNER *runner);
u8 fn_1_6F48(M783_RUNNER *runner);

M783_COURSE *lbl_1_bss_38;
M783_TEXHOLD *lbl_1_bss_40;
M783_LIGHTS *fn_1_D66C(M783_LIGHTS *lights);
M783_LIGHTS *fn_1_D734(M783_LIGHTS *lights, s16 del);
void fn_1_D94C(M783_LIGHTS *lights);
M783_TEAM *fn_1_9D1C(M783_TEAM *team, s32 index, HuVecF *posA, HuVecF *posB, HuVecF *lampA, HuVecF *lampB, float len);
void fn_1_A134(M783_TEAM *team);
void fn_1_A5FC(M783_TEAM *team);
void fn_1_A814(M783_TEAM *team);
void fn_1_E7F4(s32 *order);

/* data */
extern M783_PTMF lbl_1_data_0;
extern M783_PTMF lbl_1_data_C;
extern M783_PTMF lbl_1_data_18;
extern M783_PTMF lbl_1_data_24;
extern M783_PTMF lbl_1_data_30;
extern M783_PTMF lbl_1_data_3C;
extern void *lbl_1_data_48[4];
extern void *lbl_1_data_58[9];
extern const M783_CAMQUAT lbl_1_rodata_10[3];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern float lbl_1_bss_8;
extern float lbl_1_bss_C;
extern float lbl_1_bss_10;
extern M783_DTORLINK lbl_1_bss_14;
extern M783_VECTOR lbl_1_bss_20;
extern M783_CAMDIR *lbl_1_bss_30;
extern void *lbl_1_data_B8[5];
extern void *lbl_1_data_CC[5];
extern void *lbl_1_data_E0[6];
extern const M783_COMLEVEL lbl_1_rodata_E8[4];
extern const s32 lbl_1_rodata_158[2];
extern const u32 lbl_1_rodata_180[4];
extern void *lbl_1_data_F8[16];
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_50;
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58;
extern float lbl_1_bss_5C;
extern float lbl_1_bss_60;
extern s32 lbl_1_bss_68;
extern s32 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;
extern void *lbl_1_data_15C[4];
extern s16 lbl_1_data_138;
extern char lbl_1_data_13A[5];
extern char lbl_1_data_13F[5];
extern char *lbl_1_data_144[2];
extern char lbl_1_data_14C[5];
extern char lbl_1_data_151[5];
extern char lbl_1_data_156[6];
extern const u32 lbl_1_rodata_1C8[2];
extern const u32 lbl_1_rodata_1D0[4];
extern const u32 lbl_1_rodata_1E0[4];
extern const M783_POINTNAMES lbl_1_rodata_1F0[2];
extern char lbl_1_data_16C[];
extern s32 lbl_1_bss_78;
extern s32 lbl_1_bss_7C;
extern float lbl_1_bss_80;
extern float lbl_1_bss_84;
extern M783_PTMF lbl_1_data_1F8;
extern M783_PTMF lbl_1_data_204;
extern s32 lbl_1_bss_90;
extern s32 lbl_1_bss_94;
extern float lbl_1_bss_98;
extern float lbl_1_bss_9C;
extern M783_VECTOR *lbl_1_bss_A0;
extern HuVecF lbl_1_data_248;
extern M783_PTMF lbl_1_data_254;
extern M783_PTMF lbl_1_data_260;
extern M783_PTMF lbl_1_data_26C;
extern M783_PTMF lbl_1_data_278;
extern M783_PTMF lbl_1_data_284;
extern M783_PTMF lbl_1_data_290;
extern M783_PTMF lbl_1_data_29C;
extern M783_PTMF lbl_1_data_2A8;
extern M783_PTMF lbl_1_data_2B4;
extern M783_PTMF lbl_1_data_2C0;
extern M783_PTMF lbl_1_data_2CC;
extern M783_PTMF lbl_1_data_2D8;
extern M783_PTMF lbl_1_data_2E4;
extern M783_PTMF lbl_1_data_2F0;
extern M783_PTMF lbl_1_data_2FC;
extern s32 lbl_1_data_308;
extern M783_PTMF lbl_1_data_30C;
extern M783_PTMF lbl_1_data_318;
extern void *lbl_1_data_324[4];
extern void *lbl_1_data_334[8];
extern void *lbl_1_data_354[9];
extern const u32 lbl_1_rodata_280[7];
extern const HuVecF lbl_1_rodata_2B0;
extern const HuVecF lbl_1_rodata_2CC;
extern const HuVecF lbl_1_rodata_324;
extern const HuVecF lbl_1_rodata_334;
extern const GXColor lbl_1_rodata_344;
extern const GXVtxDescList lbl_1_rodata_348[3];
extern const GXVtxAttrFmtList lbl_1_rodata_360[4];
extern s32 lbl_1_bss_A8;
extern s32 lbl_1_bss_AC;
extern float lbl_1_bss_B0;
extern float lbl_1_bss_B4;
extern s32 lbl_1_bss_B8;
extern s32 lbl_1_bss_BC;
extern s32 lbl_1_bss_C0;
extern float lbl_1_bss_C4;
extern float lbl_1_bss_C8;
extern float lbl_1_bss_CC;
extern float lbl_1_bss_D0;
extern float lbl_1_bss_D4;
extern float lbl_1_bss_D8;
extern float lbl_1_bss_DC;
extern float lbl_1_bss_E0;
extern float lbl_1_bss_E4;
extern M783_DTORLINK lbl_1_bss_E8;
extern M783_VECTOR lbl_1_bss_F4;
extern s32 lbl_1_bss_100;
extern u8 lbl_1_bss_104;
extern HuVecF lbl_1_bss_118;
extern const u32 lbl_1_rodata_4B0[4];
extern const HuVecF lbl_1_rodata_518;
extern const GXVtxDescList lbl_1_rodata_528[3];
extern const GXVtxAttrFmtList lbl_1_rodata_540[3];
extern void *lbl_1_data_3C8[4];
extern s32 lbl_1_bss_108;
extern s32 lbl_1_bss_10C;
extern float lbl_1_bss_110;
extern float lbl_1_bss_114;
extern char *lbl_1_data_498[12];
extern M783_PTMF lbl_1_data_4C8;
extern char *lbl_1_data_500[6];
extern s32 lbl_1_bss_128;
extern s32 lbl_1_bss_12C;
extern float lbl_1_bss_130;
extern float lbl_1_bss_134;
extern const M783_PEEKERDEF lbl_1_rodata_5F8[4];
extern M783_PTMF lbl_1_data_588;
extern M783_PTMF lbl_1_data_594;
extern M783_PTMF lbl_1_data_5A0;
extern void *lbl_1_data_5AC[5];
extern u8 lbl_1_bss_148;
extern s32 lbl_1_bss_138;
extern s32 lbl_1_bss_13C;
extern float lbl_1_bss_140;
extern float lbl_1_bss_144;
extern s32 lbl_1_bss_150;
extern u8 lbl_1_bss_154;
extern const s32 lbl_1_rodata_1B0;

/* prototypes */
M783_CAMDIR *fn_1_0(M783_CAMDIR *dir);
M783_CAMDIR *fn_1_1F0(M783_CAMDIR *dir, s16 del);
u16 fn_1_288(HuVecF *pos, float radius);
M783_VECTOR *fn_1_384(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_418(M783_VECTOR *vec, s16 del);
void fn_1_4A4(M783_CAMDIR *dir);
void fn_1_71C(M783_CAMDIR *dir, M783_EVMSG *msg);
M783_PCAM *fn_1_A14(M783_PCAM *pc, s32 index);
M783_PCAM *fn_1_BB8(M783_PCAM *pc, s16 del);
void fn_1_C1C(M783_PCAM *pc);
u16 fn_1_C8C(M783_PCAM *pc, HuVecF *pos, float radius);
void fn_1_DB8(M783_PCAM *pc);
void fn_1_DBC(M783_PCAM *pc);
void fn_1_E34(M783_PCAM *pc);
void fn_1_EB4(M783_PCAM *pc);
void fn_1_F10(M783_PCAM *pc, M783_CAMQUAT *out);
M783_VECTOR *fn_1_10BC(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_1150(M783_VECTOR *vec, s16 del);
void fn_1_11DC(M783_PCAM *pc);
void fn_1_125C(M783_PCAM *pc);
void fn_1_12D0(M783_PCAM *pc, const M783_CAMQUAT *target, float sec);
BOOL fn_1_1380(M783_PCAM *pc);
void *fn_1_1458(void *obj, s16 del);
M783_VECTOR *fn_1_14B4(M783_VECTOR *vec, s16 del);
void fn_1_18F0(void);
M783_VECTOR *fn_1_1B58(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_1BEC(M783_VECTOR *vec, s16 del);
void fn_1_1C78();
void fn_1_1C80(M783_EVRECV *p, s16 del);
M783_PADINPUT *fn_1_1C88(M783_PADINPUT *in, s16 del);
void fn_1_1CF4(M783_PADINPUT *in);
M783_COMINPUT *fn_1_1E08(M783_COMINPUT *in, M783_RUNNER *runner);
M783_COMINPUT *fn_1_1EB0(M783_COMINPUT *in, s16 del);
void fn_1_1F1C(M783_COMINPUT *in);
void fn_1_1FF8(M783_COMINPUT *in);
float fn_1_23CC(M783_COMINPUT *in);
M783_INPUT *fn_1_25EC(M783_INPUT *in, s16 del);
void fn_1_2644(M783_INPUT *in);
M783_TEXHOLD *fn_1_2648(M783_TEXHOLD *tex);
M783_TEXHOLD *fn_1_2694(M783_TEXHOLD *tex, s16 del);
void fn_1_26FC(M783_TEXHOLD *tex);
void fn_1_2740(M783_TEXHOLD *tex);
void fn_1_2788(M783_TEXHOLD *tex);
void *fn_1_27A8(void *obj, s16 del);
M783_GAME *fn_1_2804(M783_GAME *game);
M783_GAME *fn_1_2934(M783_GAME *game, s16 del);
void fn_1_2A28(M783_GAME *game);
void fn_1_2A88(M783_GAME *game);
void fn_1_2AC0(M783_GAME *game);
void fn_1_2AC4(M783_GAME *game, M783_EVMSG *msg);
void fn_1_2B54(M783_GAME *game);
u8 fn_1_2D04(M783_GAME *game);
void fn_1_2D90(M783_GAME *game);
M783_GAMESYS **fn_1_2E00(M783_GAMESYS **ptr, s16 del);
void fn_1_2E98(void);
void fn_1_2F84();
void fn_1_2F8C(M783_THREAD *p, s16 del);
void fn_1_2F94();
void fn_1_2F9C(M783_EVRECV *p, s16 del);
void ObjectSetup(void);
void fn_1_3004(void);
M783_COURSE *fn_1_3084(M783_COURSE *course);
M783_COURSE *fn_1_31D4(M783_COURSE *course, s16 del);
void fn_1_345C(M783_COURSE *course);
M783_VECTOR *fn_1_37BC(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_3850(M783_VECTOR *vec, s16 del);
void fn_1_38DC(M783_COURSE *course);
void fn_1_39A4(M783_COURSE *course);
u8 fn_1_3A7C(M783_COURSE *course, s32 no, HuVecF *left, HuVecF *right);
void fn_1_3C20(M783_COURSE *course);
M783_VECTOR *fn_1_3C4C(M783_VECTOR *vec);
M783_VECTOR *fn_1_3C7C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_3CDC(M783_VECTOR *vec, s16 del);
M783_MODEL *fn_1_3D34(M783_MODEL *model, s16 del);
M783_VECTOR *fn_1_3D94(M783_VECTOR *vec, s16 del);
HuVecF *fn_1_3E18(M783_VECTOR *vec, u32 i);
void fn_1_4B08(void);
M783_VECTOR *fn_1_4B7C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_4C70(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_4D04(M783_VECTOR *vec, s16 del);
void *fn_1_4D90(void *obj, s16 del);
M783_BODY *fn_1_4DEC(M783_BODY *body);
M783_BODY *fn_1_4E90(M783_BODY *body, M783_BODY *src);
M783_BODY *fn_1_4F28(M783_BODY *body, HuVecF *pos);
M783_BODY *fn_1_4F7C(M783_BODY *body, s16 del);
void fn_1_4FD0(M783_BODY *body);
M783_VECTOR *fn_1_50A4(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_5138(M783_VECTOR *vec, s16 del);
void fn_1_51C4(M783_BODY *body);
M783_BODY *fn_1_5364(M783_BODY *body, HuVecF *pos);
M783_BODY *fn_1_53BC(M783_BODY *body, HuVecF *ofs);
void fn_1_5420(M783_BODY *body);
void fn_1_546C(M783_BODY *body);
float fn_1_5478(M783_BODY *body);
u32 fn_1_5588(M783_BODY *body);
void fn_1_5590(void);
void fn_1_56BC(void);
void fn_1_57E8(M783_BODY *body);
void fn_1_5820(M783_BODY *body);
void fn_1_5908(M783_BODY *body);
M783_BODY **fn_1_5EDC(M783_VECTOR *vec, M783_BODY **first, M783_BODY **last);
void fn_1_5F84(void);
void *fn_1_5FF8(void *obj, s16 del);
M783_BODY **fn_1_6054(M783_BODY **first, M783_BODY **last, M783_BODY **out, M783_BODY **value);
M783_SHADOWHOOK *fn_1_64C8(M783_SHADOWHOOK *shadow, s16 del);
M783_RUNNER *fn_1_652C(M783_RUNNER *runner, s32 playerNo, HuVecF *pos);
M783_RUNNER *fn_1_67C4(M783_RUNNER *runner, s16 del);
void fn_1_6910(M783_RUNNER *runner);
void fn_1_6950(M783_PTMF *ptmf);
void fn_1_6A60(M783_RUNNER *runner);
void fn_1_6A64(M783_RUNNER *runner);
void fn_1_6ADC(M783_RUNNER *runner);
void fn_1_6C84(M783_RUNNER *runner);
void fn_1_6D04(M783_RUNNER *runner);
u8 fn_1_6F30(M783_RUNNER *runner);
void fn_1_6F88(M783_RUNNER *runner);
void fn_1_7014(M783_RUNNER *runner);
void fn_1_707C(M783_RUNNER *runner);
void fn_1_7374(M783_RUNNER *runner);
void fn_1_75B0(void);
void fn_1_75D0(M783_RUNNER *runner);
void fn_1_76D8(M783_RUNNER *runner);
void fn_1_786C(void);
void fn_1_7AD0(M783_RUNNER *runner);
void fn_1_7CE8(M783_RUNNER *runner);
void fn_1_7D44(M783_RUNNER *runner);
void fn_1_7EC8(M783_RUNNER *runner);
void fn_1_7F7C(M783_RUNNER *runner);
void fn_1_8038(M783_RUNNER *runner, HuVecF *pos);
void fn_1_80DC(void);
M783_VECTOR *fn_1_8684(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_8718(M783_VECTOR *vec, s16 del);
void fn_1_87A4(M783_RUNNER *runner);
void fn_1_881C(M783_RUNNER *runner);
void fn_1_8910(M783_SHADOWHOOK *shadow, Mtx *mtx);
M783_RACE *fn_1_8CA0(M783_RACE *race, s16 del);
void fn_1_8D20(M783_RACE *race, M783_EVMSG *msg);
void fn_1_91F8(M783_RACE *race);
M783_INPUT **fn_1_91FC(M783_INPUT **ptr, s16 del);
M783_SHADOWHOOK **fn_1_9278(M783_SHADOWHOOK **ptr, s16 del);
M783_TEAM **fn_1_92F4(M783_TEAM **ptr, s16 del);
void fn_1_9468(M783_WRAP *w, float value);
float fn_1_94A4(M783_WRAP *w, float x);
void fn_1_94E0(M783_WRAP *w, float x, double rate);
float fn_1_9554(M783_WRAP *w, float x);
float fn_1_95F0(M783_WRAP *w);
M783_WRAP *fn_1_95F8(M783_WRAP *w, float lo, float hi, float x);
float fn_1_975C(M783_WRAP *w, float a, float b);
void fn_1_9974(void);
double fn_1_9BA8(double x);
M783_VECTOR *fn_1_9BDC(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_9C70(M783_VECTOR *vec, s16 del);
void fn_1_9CFC();
void fn_1_9D04(M783_LISTENER *p, s16 del);
void fn_1_9D0C();
void fn_1_9D14(M783_LISTENER *p, s16 del);
M783_TEAM *fn_1_9D1C(M783_TEAM *team, s32 index, HuVecF *posA, HuVecF *posB, HuVecF *lampA, HuVecF *lampB, float len);
void fn_1_9FA4(M783_TEAM *team, s16 del);
void fn_1_A9C8(M783_TEAM *team);
void fn_1_B398(M783_TEAM *team, Mtx *mtx);
void fn_1_B6E4(M783_TEAM *team, Mtx *mtx);
void fn_1_BB80(HuVecF *pts, HuVecF *out, HuVecF *cam, float radius, s32 num);
void fn_1_BDC0(M783_TEAM *team, HuVecF *cam, M783_VECTOR *pts);
M783_ROPEPIECE *fn_1_C468(M783_ROPEPIECE *piece, HuVecF *posA, HuVecF *posB, float len);
BOOL fn_1_C584(M783_ROPEPIECE *piece);
M783_VECTOR *fn_1_C924(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CA1C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CAB0(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CB3C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CBD0(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CC5C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_CCBC(M783_VECTOR *vec, s16 del);
void fn_1_CDA4(M783_VECTOR *vec, M783_BODY *pos, u32 num, M783_BODY *value);
void fn_1_D380(M783_VECTOR *vec, u32 num, HuVecF *value);
void *fn_1_D4C0(M783_VECTOR *vec, s16 del);
void fn_1_D54C(M783_VECTOR *vec);
void fn_1_D5B8(void);
float fn_1_D62C(float speed);
M783_LIGHTS *fn_1_D66C(M783_LIGHTS *lights);
M783_LIGHTS *fn_1_D734(M783_LIGHTS *lights, s16 del);
void fn_1_D840(M783_LIGHTS *lights);
M783_MODEL *fn_1_DA54(M783_MODEL *flame, HuVecF *pos);
M783_MODEL *fn_1_DB20(M783_MODEL *flame, s16 del);
void fn_1_DB88(M783_MODEL *flame);
M783_VECTOR *fn_1_DBF0(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_DCC8(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_DD5C(M783_VECTOR *vec, s16 del);
void fn_1_DDE8(void);
M783_PEEKER *fn_1_DEEC(M783_PEEKER *peeker, u32 dataNum, char *objName);
M783_PEEKER *fn_1_DF68(M783_PEEKER *peeker, s16 del);
void fn_1_DFF0(M783_PEEKER *peeker);
void fn_1_E028(M783_PEEKER *peeker);
void fn_1_E0F0(M783_PEEKER *peeker);
void fn_1_E158(M783_PEEKER *peeker);
void fn_1_E1C4(M783_PEEKER *peeker);
void fn_1_E34C(M783_PEEKER *peeker);
void fn_1_E438(void);
void fn_1_E4AC(s32 *order, s32 num);
void fn_1_E560(s32 *out);
void fn_1_E63C(s32 *out);
void fn_1_E718(s32 *out);
void fn_1_E8B0(s32 *first, s32 *last);
void fn_1_EB14(s32 *a, s32 *b, s32 *c);
s32 *fn_1_EC04(s32 *first, s32 *last, M783_PIVOT *pred);
s32 *fn_1_EF30(s32 *first, s32 *last, M783_PIVOT *pred);
void fn_1_F318(s32 *first, s32 *last);

/* ---- File 1 (0x0-0x19D8): the camera director and the four player cameras ---- */

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern float lbl_1_bss_8;
extern float lbl_1_bss_C;
extern float lbl_1_bss_10; /* tan(22.5 degrees): half the vertical field of view */
extern M783_VECTOR lbl_1_bss_20; /* M783_PCAM *: the player cameras */
extern M783_CAMDIR *lbl_1_bss_30;
extern const M783_CAMQUAT lbl_1_rodata_10[3];

M783_PTMF lbl_1_data_0 = { 0, -1, fn_1_DBC };
M783_PTMF lbl_1_data_C = { 0, -1, fn_1_DB8 };
M783_PTMF lbl_1_data_18 = { 0, -1, fn_1_E34 };
M783_PTMF lbl_1_data_24 = { 0, -1, fn_1_EB4 };
M783_PTMF lbl_1_data_30 = { 0, -1, fn_1_125C };
M783_PTMF lbl_1_data_3C = { 0, -1, fn_1_DB8 };
void *lbl_1_data_48[4] = { NULL, NULL, fn_1_BB8, fn_1_C1C };
void *lbl_1_data_58[9] = { NULL, NULL, fn_1_1F0, fn_1_4A4, NULL, NULL, fn_1_1C80, fn_1_1C78, fn_1_71C };

/* Starting poses: the overview each camera starts in, the debug camera's pose and the close-up. */
const M783_CAMQUAT lbl_1_rodata_10[3] = {
    { { 0.0f, 763.130005f, -7290.87012f }, { -0.506324053f, 0.0f, -0.0f, 0.862343311f } },
    { { 0.0f, 791.302917f, -2485.82812f }, { -0.616047978f, 0.0f, -0.0f, 0.78770864f } },
    { { 0.0f, 554.545776f, -7100.64941f }, { -0.182977438f, 0.0f, -0.0f, 0.983117163f } },
};

/* The camera director: one listener that moves the split-screen centre. */
M783_CAMDIR *fn_1_0(M783_CAMDIR *dir)
{
    s32 ofs;
    s32 i;
    M783_PCAM *pc;

    lbl_1_bss_30 = dir;
    fn_1_1E018(&dir->listener, 3);
    fn_1_1975C(&dir->recv);
    dir->listener.vtbl = lbl_1_data_58;
    dir->recv.vtbl = lbl_1_data_58 + 4;
    fn_1_1AB8(&dir->ease, 0.0f, 0);
    dir->delay = 0.0f;
    Hu3DCameraCreate(15);
    Hu3DCameraPerspectiveSet(15, 45.0f, 1.0f, 12000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_12BAC(2);
    ofs = fn_1_12E8C() / 2;
    dir->x0 = dir->x1 = ofs + 640;
    dir->y0 = dir->y1 = ofs + 480;
    fn_1_12F24(dir->x0, dir->y0);
    fn_1_F898(0);
    lbl_1_bss_20.size = 0;
    for (i = 0; i < 4; i++) {
        pc = fn_1_14A8C(sizeof(M783_PCAM));
        if (pc) {
            pc = fn_1_A14(pc, i);
        }
    }
    fn_1_19864(&dir->recv, 0);
    return dir;
}

M783_CAMDIR *fn_1_1F0(M783_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_58;
        dir->recv.vtbl = lbl_1_data_58 + 4;
        fn_1_19778(&dir->recv, 0);
        fn_1_1E0F4(&dir->listener, 0);
        if (dir) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(dir);
        }
    }
    return dir;
}

/* Which player cameras can see a sphere at pos with the given radius (a camera bit mask). */
u16 fn_1_288(HuVecF *pos, float radius)
{
    M783_VECTOR cams = { 0, 0, NULL };
    M783_PCAM **it;
    M783_PCAM **end;
    u16 mask;

    fn_1_1EC64(4, &cams);
    if (cams.size == 0) {
        if (M783_VecData(&cams)) {
            M783_VecFree(&cams);
        }
        return 0;
    }
    it = cams.data;
    end = (M783_PCAM **)cams.data + cams.size;
    mask = 0;
    for (; it != end; it++) {
        mask |= fn_1_C8C(*it, pos, radius);
    }
    if (M783_VecData(&cams)) {
        M783_VecFree(&cams);
    }
    return mask;
}

static inline float M783_Lerp(float t, float a, float b)
{
    return (1.0 - t) * a + t * b;
}

/* Vector destructors (std::vector<M783_PCAM *> and another pointer vector). */
M783_VECTOR *fn_1_384(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_418(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* Moves the split-screen centre while the ease runs. */
void fn_1_4A4(M783_CAMDIR *dir)
{
    float v;
    float t;
    s32 x;
    s32 y;
    s32 pan;

    if (dir->ease.count <= dir->ease.max) {
        v = fn_1_19D8(&dir->ease);
        if (v > dir->delay) {
            t = (v - dir->delay) / (1.0 - dir->delay);
            x = M783_Lerp(t, dir->x0, dir->x1);
            y = M783_Lerp(t, dir->y0, dir->y1);
            fn_1_12F24(x, y);
            pan = 48.0 + 32.0 * (x / 640.0);
            fn_1_F838(5, 48, pan, 1.2f);
            fn_1_F838(10, pan, 80, 1.2f);
        }
        if (dir->ease.count > dir->ease.max) {
            dir->x0 = dir->x1;
            dir->y0 = dir->y1;
            fn_1_19B7C(1, 7, 0.0f);
        }
    }
}

/* Events: 0 splits the screen in four, 3 (p2 = the winner's index) gives one player the screen. */
void fn_1_71C(M783_CAMDIR *dir, M783_EVMSG *msg)
{
    M783_PCAM **it;
    M783_PCAM **end;
    s32 *winner;
    s32 ofs;

    switch (msg->p1) {
        case 0:
            fn_1_1AFC(&dir->ease, 0.0f, 1.0f, fn_1_1B44(3));
            dir->delay = 0.5f;
            dir->x1 = 320.0f;
            dir->y1 = 240.0f;
            end = (M783_PCAM **)lbl_1_bss_20.data + lbl_1_bss_20.size;
            for (it = lbl_1_bss_20.data; it != end; it++) {
                fn_1_DBC(*it);
            }
            fn_1_19B7C(1, 6, 0.0f);
            break;
        case 3:
            winner = (s32 *)msg->p2;
            ofs = fn_1_12E8C() / 2;
            dir->x1 = (*winner & 1) == 0 ? ofs + 640 : -ofs;
            dir->y1 = (*winner & 2) == 0 ? ofs + 480 : -ofs;
            fn_1_1AFC(&dir->ease, 0.0f, 1.0f, fn_1_1B44(3));
            dir->delay = 0.0f;
            fn_1_12CE8(FALSE);
            fn_1_12D24(1 << *winner);
            fn_1_11DC(((M783_PCAM **)lbl_1_bss_20.data)[*winner]);
            fn_1_19B7C(1, 6, 0.0f);
            break;
    }
}

/* A player camera: one quarter of the screen, framing that player's tagged points. */
M783_PCAM *fn_1_A14(M783_PCAM *pc, s32 index)
{
    M783_PCAM **pos;

    fn_1_1E018(&pc->listener, 4);
    pc->listener.vtbl = lbl_1_data_48;
    pc->state = lbl_1_data_C;
    pc->index = index;
    pc->mask = 1 << index;
    pc->pose0 = lbl_1_rodata_10[0];
    pc->pose1 = pc->pose0;
    fn_1_1AB8(&pc->ease, 0.0f, 0);
    fn_1_188DC(&pc->dbg);
    pos = (M783_PCAM **)lbl_1_bss_20.data + lbl_1_bss_20.size;
    M783_VectorInsert(&lbl_1_bss_20, (void **)pos, 1, &pc, sizeof(void *), 0x1FFFFFFF);
    fn_1_16A9C(&pc->cam, &pc->pose0);
    fn_1_16A9C(&pc->dbg.cam, (M783_CAMQUAT *)&lbl_1_rodata_10[1]);
    return pc;
}

M783_PCAM *fn_1_BB8(M783_PCAM *pc, s16 del)
{
    if (pc) {
        pc->listener.vtbl = lbl_1_data_48;
        fn_1_1E0F4(&pc->listener, 0);
        if (del > 0) {
            fn_1_14B8C(pc);
        }
    }
    return pc;
}

void fn_1_C1C(M783_PCAM *pc)
{
    M783_CALLPTMF1(pc->state, pc);
    fn_1_156EC(&pc->cam, pc->mask);
    C_MTXLookAt(pc->mtx, &pc->cam.pos, &pc->cam.up, &pc->cam.target);
    fn_1_18940(&pc->dbg, pc->index, pc->mask);
}

/* The camera's bit if a sphere at pos with the given radius is inside its view, else 0. */
u16 fn_1_C8C(M783_PCAM *pc, HuVecF *pos, float radius)
{
    HuVecF v;
    float h;
    float w;

    PSMTXMultVec(pc->mtx, pos, &v);
    if (v.z >= 0.0f) {
        return 0;
    }
    h = -v.z * lbl_1_bss_10;
    if (v.y + radius < -h) {
        return 0;
    }
    if (v.y - radius > h) {
        return 0;
    }
    w = 1.2f * h;
    if (v.x + radius < -w) {
        return 0;
    }
    if (v.x - radius > w) {
        return 0;
    }
    return pc->mask;
}

void fn_1_DB8(M783_PCAM *pc) { }

/* State: start moving to the follow pose. */
void fn_1_DBC(M783_PCAM *pc)
{
    fn_1_12D0(pc, &pc->pose1, 3.0f);
    pc->state = lbl_1_data_18;
}

/* State: move towards the follow pose, then track it. */
void fn_1_E34(M783_PCAM *pc)
{
    fn_1_F10(pc, &pc->pose1);
    if (fn_1_1380(pc)) {
        pc->state = lbl_1_data_24;
    }
}

/* State: track the follow pose smoothly. */
void fn_1_EB4(M783_PCAM *pc)
{
    M783_CAMQUAT target;
    M783_CAMQUAT cur;

    fn_1_16B3C(&pc->cam, &cur);
    fn_1_F10(pc, &target);
    fn_1_16BA0(&pc->cam, &cur, &target, 0.1f);
}

/* The pose that frames this player's tagged points (the current pose if there are none). */
void fn_1_F10(M783_PCAM *pc, M783_CAMQUAT *out)
{
    M783_VECTOR targets = { 0, 0, NULL };
    M783_FITVIEW view;
    M783_CAMERA cam;
    s32 ofs;

    fn_1_17108(&targets, pc->index);
    if (targets.size == 0) {
        fn_1_16B3C(&pc->cam, out);
        if (M783_VecData(&targets)) {
            M783_VecFree(&targets);
        }
        return;
    }
    fn_1_16714(&view);
    ofs = fn_1_12E8C() / 2;
    view.w = 32.0f + (288.0f - ofs);
    view.h = 80.0f + (240.0f - ofs);
    view.alignY = 0.0f;
    fn_1_16820(&view, pc->mask);
    fn_1_16A9C(&cam, (M783_CAMQUAT *)&lbl_1_rodata_10[1]);
    fn_1_157A4(&cam, &view, &targets);
    fn_1_16B3C(&cam, out);
    if (M783_VecData(&targets)) {
        M783_VecFree(&targets);
    }
}

M783_VECTOR *fn_1_10BC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_1150(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* The winner's close-up. */
void fn_1_11DC(M783_PCAM *pc)
{
    fn_1_12D0(pc, &lbl_1_rodata_10[2], 3.0f);
    pc->state = lbl_1_data_30;
}

void fn_1_125C(M783_PCAM *pc)
{
    if (fn_1_1380(pc)) {
        pc->state = lbl_1_data_3C;
    }
}

/* Starts easing from the current pose to target over sec seconds. */
void fn_1_12D0(M783_PCAM *pc, const M783_CAMQUAT *target, float sec)
{
    fn_1_16B3C(&pc->cam, &pc->pose0);
    pc->pose1 = *target;
    fn_1_1AFC(&pc->ease, 0.0f, 1.0f, fn_1_1B30(sec));
}

static inline double M783_Sq(double x)
{
    return x * x;
}

/* One step of the move from pose0 to pose1; TRUE once it has finished. */
BOOL fn_1_1380(M783_PCAM *pc)
{
    float t = fn_1_19D8(&pc->ease);
    fn_1_16BA0(&pc->cam, &pc->pose0, &pc->pose1, M783_Sq(1.0 - cos(M_PI * t)) * 0.25);
    return pc->ease.count > pc->ease.max;
}

/* Destructor of the camera director's singleton base: clears lbl_1_bss_30. */
void *fn_1_1458(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

M783_VECTOR *fn_1_14B4(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* vector<u32>::insert(pos, num, value) */
void fn_1_1538(M783_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M783_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
float lbl_1_bss_8;
float lbl_1_bss_C;
float lbl_1_bss_10;
M783_DTORLINK lbl_1_bss_14;
M783_VECTOR lbl_1_bss_20;
M783_CAMDIR *lbl_1_bss_30;

/* Static init of file 1. */
void fn_1_18F0(void)
{
    lbl_1_bss_0 = fn_1_1B4C(5);
    lbl_1_bss_4 = 1800;
    lbl_1_bss_8 = 40.0f;
    lbl_1_bss_C = 0.27240694f;
    lbl_1_bss_10 = tan(0.39269908169872414);
    lbl_1_bss_20.cap = 0;
    lbl_1_bss_20.size = 0;
    lbl_1_bss_20.data = NULL;
    fn_1_148BC(&lbl_1_bss_20, (void (*)(void *, s32))fn_1_1B58, &lbl_1_bss_14);
}

/* ---- File 2 (0x19D8-0x2F70): eases, the input sources and the minigame object ---- */

/* Steps the ease and returns its value. */
float fn_1_19D8(M783_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* Eases from the current value to to over num frames. */
void fn_1_1AB8(M783_EASE *ease, float to, s32 num)
{
    fn_1_1AFC(ease, ease->cur, to, num);
}

void fn_1_1AFC(M783_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    }
    else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

/* Seconds to frames. */
float fn_1_1B30(float sec)
{
    return 60.0f * sec;
}

s32 fn_1_1B44(s32 sec)
{
    return sec * 60;
}

/* Minutes to frames. */
s32 fn_1_1B4C(s32 min)
{
    return min * 60 * 60;
}

M783_VECTOR *fn_1_1B58(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_1BEC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* The camera director's receiver thunks (the receiver sits at 0x10). */
#ifdef __MWERKS__
asm void fn_1_1C78(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_71C
}

asm void fn_1_1C80(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_1F0
}
#else
void fn_1_1C78(M783_EVRECV *recv, M783_EVMSG *msg)
{
    fn_1_71C((M783_CAMDIR *)((u8 *)recv - offsetof(M783_CAMDIR, recv)), msg);
}

void fn_1_1C80(M783_EVRECV *recv, s16 del)
{
    fn_1_1F0((M783_CAMDIR *)((u8 *)recv - offsetof(M783_CAMDIR, recv)), del);
}
#endif

void *lbl_1_data_B8[5] = { NULL, NULL, fn_1_1EB0, fn_1_1F1C, fn_1_1FF8 };
void *lbl_1_data_CC[5] = { NULL, NULL, fn_1_25EC, fn_1_2644, NULL };
void *lbl_1_data_E0[6] = { NULL, NULL, fn_1_1C88, fn_1_2644, fn_1_1CF4, NULL };

M783_PADINPUT *fn_1_1C88(M783_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_E0;
        if (in) {
            in->base.vtbl = lbl_1_data_CC;
        }
        if (del > 0) {
            fn_1_14B8C(in);
        }
    }
    return in;
}

/* A human runner: the main stick, or the C stick for the second runner on a shared pad. */
void fn_1_1CF4(M783_PADINPUT *in)
{
    s32 padNo = in->base.runner->padNo;
    u8 mainStick = fn_1_6F1C(in->base.runner);
    float x = mainStick ? HuPadStkXf[padNo] : HuPadSubStkXf[padNo];
    float y = mainStick ? HuPadStkYf[padNo] : HuPadSubStkYf[padNo];
    fn_1_6DE8(in->base.runner, x, -y);
}

/* Computer runner rules per difficulty: the stop distance range (in 100s of units per
   stroke counted), how long it waits at a stop, and the base number of waits. */
const M783_COMLEVEL lbl_1_rodata_E8[4] = {
    { 0.2f, 0.8f, 1.5f, 4 },
    { 0.3f, 0.7f, 1.0f, 3 },
    { 0.1f, 0.6f, 0.5f, 2 },
    { 0.3f, 0.5f, 0.0f, 1 },
};

M783_COMINPUT *fn_1_1E08(M783_COMINPUT *in, M783_RUNNER *runner)
{
    in->base.vtbl = lbl_1_data_CC;
    in->base.runner = runner;
    in->base.vtbl = lbl_1_data_B8;
    in->level = fn_1_24A6C(&runner->player);
    in->point = 0;
    in->unk10 = 0.0f;
    in->waits = lbl_1_rodata_E8[in->level].waits + fn_1_257E4(2);
    in->wait = 0;
    return in;
}

M783_COMINPUT *fn_1_1EB0(M783_COMINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_B8;
        if (in) {
            in->base.vtbl = lbl_1_data_CC;
        }
        if (del > 0) {
            fn_1_14B8C(in);
        }
    }
    return in;
}

/* Reset: aim at the first course point ahead of the runner. */
void fn_1_1F1C(M783_COMINPUT *in)
{
    s32 lane;
    HuVecF pos;
    HuVecF point;

    in->point = 0;
    lane = in->base.runner->lane;
    pos = in->base.runner->body.pos;
    fn_1_3B6C(lbl_1_bss_38, lane, 0, &point);
    while (point.z > pos.z) {
        fn_1_3B6C(lbl_1_bss_38, lane, ++in->point, &point);
    }
    if (--in->waits < 0) {
        in->waits = 0;
    }
}

/* A computer runner's stick: head for the next course point, sometimes stopping there. */
void fn_1_1FF8(M783_COMINPUT *in)
{
    M783_RUNNER *partner = in->base.runner->partner;
    BOOL go;
    float speed;
    s32 lane;
    HuVecF pos;
    HuVecF dir;
    float dist;
    float range;
    s32 div;

    if (fn_1_6F48(partner)) {
        in->wait = 0;
    }
    go = FALSE;
    if (in->wait > 0) {
        if (--in->wait == 0) {
            go = TRUE;
        }
    }
    speed = fn_1_23CC(in) * (in->wait == 0 ? 1 : 0);
    if (speed <= 0.01) {
        return;
    }
    lane = in->base.runner->lane;
    pos = in->base.runner->body.pos;
    fn_1_3B6C(lbl_1_bss_38, lane, in->point, &dir);
    dir.x = dir.x - pos.x;
    dir.y = 0.0f;
    dir.z = dir.z - pos.z;
    dist = PSVECMag(&dir);
    if (dist > 0.0f) {
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, speed);
    }
    fn_1_6DE8(in->base.runner, dir.x, dir.z);
    range = fn_1_258A0(lbl_1_rodata_E8[in->level].stopMin + 0.3 * in->waits, lbl_1_rodata_E8[in->level].stopMax + 0.5 * in->waits);
    if (dist < 100.0f * range) {
        if (fn_1_257E4(in->level + 3) == 0) {
            div = fn_1_24A40(&partner->player) ? 1 : 3;
            in->wait = fn_1_1B30(lbl_1_rodata_E8[in->level].waitSec) / div;
        }
        in->point++;
    }
    (void)go;
}

/* Number of course points per lane. */
const s32 lbl_1_rodata_158[2] = { 10, 10 };

/* How fast a computer runner may go: slower the further it is ahead of its partner, and
   it waits for a computer partner near the end of the lane. */
float fn_1_23CC(M783_COMINPUT *in)
{
    M783_RUNNER *partner = in->base.runner->partner;
    float range = 200.0f;
    float ahead = partner->body.pos.z - in->base.runner->body.pos.z;
    float speed = (range - ahead) / range > 0.0f ? (range - ahead) / range : 0.0f;
    s32 last;
    s32 point;
    s32 partnerLast;
    s32 partnerPoint;
    BOOL wait;

    if (!fn_1_24A40(&partner->player)) {
        return speed;
    }
    last = lbl_1_rodata_158[in->base.runner->lane];
    point = in->point;
    partnerLast = lbl_1_rodata_158[partner->lane];
    partnerPoint = ((M783_COMINPUT *)partner->input)->point;
    if (ahead > 0.0f) {
        wait = FALSE;
        if (partnerPoint == partnerLast && point <= last + 2) {
            wait = TRUE;
        }
        return wait ? 1.0 : speed;
    }
    wait = FALSE;
    if (point == last && partnerPoint <= partnerLast + 2) {
        wait = TRUE;
    }
    return wait ? 0.0 : 1.0;
}

M783_INPUT *fn_1_25EC(M783_INPUT *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_CC;
        if (del > 0) {
            fn_1_14B8C(in);
        }
    }
    return in;
}

void fn_1_2644(M783_INPUT *in) { }

/* The texture holder: loads the minigame's sprite animations while it exists. */
const u32 lbl_1_rodata_180[4] = { MP7_DATANUM(0xA1000D), MP7_DATANUM(0xA1000E), MP7_DATANUM(0xA1000F), MP7_DATANUM(0xA10010) };

M783_TEXHOLD *fn_1_2648(M783_TEXHOLD *tex)
{
    lbl_1_bss_40 = tex;
    fn_1_13418();
    fn_1_13534((u32 *)lbl_1_rodata_180, 4);
    return tex;
}

M783_TEXHOLD *fn_1_2694(M783_TEXHOLD *tex, s16 del)
{
    if (tex) {
        fn_1_13498();
        if (tex) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(tex);
        }
    }
    return tex;
}

/* The factory, run with the texture holder as this: the camera director, ... */
void fn_1_26FC(M783_TEXHOLD *tex)
{
    M783_CAMDIR *dir = fn_1_14A8C(sizeof(M783_CAMDIR));
    if (dir) {
        dir = fn_1_0(dir);
    }
}

/* ... the course and the runners, ... */
void fn_1_2740(M783_TEXHOLD *tex)
{
    M783_COURSE *course = fn_1_14A8C(sizeof(M783_COURSE));
    if (course) {
        course = fn_1_3084(course);
    }
    fn_1_DE5C();
}

/* ... and the scene. */
void fn_1_2788(M783_TEXHOLD *tex)
{
    fn_1_6088();
}

void *fn_1_27A8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

void *lbl_1_data_F8[16] = {
    NULL, NULL, fn_1_2934, fn_1_2A28, fn_1_2A88, fn_1_2AC0,
    NULL, NULL, fn_1_2F8C, fn_1_2F84,
    NULL, NULL, fn_1_2F9C, fn_1_2F94, fn_1_2AC4, fn_1_2B54,
};

M783_GAME *fn_1_2804(M783_GAME *game)
{
    M783_GAMESYS *sys;
    M783_GAMESYS *p;

    fn_1_21094(&game->core);
    fn_1_26954(&game->thread, 0x8000);
    fn_1_1975C(&game->recv);
    game->core.vtbl = lbl_1_data_F8;
    game->thread.vtbl = lbl_1_data_F8 + 6;
    game->recv.vtbl = lbl_1_data_F8 + 10;
    sys = fn_1_14A8C(sizeof(M783_GAMESYS));
    if (sys) {
        p = sys;
        fn_1_19030(p);
        fn_1_1E160(&p->objMan);
        p->time = lbl_1_bss_54 - lbl_1_bss_58;
        fn_1_26FFC(&p->timer, 0);
        fn_1_2648(&p->tex);
        p->busy = 0;
        p->finished = FALSE;
        fn_1_270E8(&p->timer, lbl_1_bss_58, 0, 0);
        sys = p;
    }
    game->sys = sys;
    fn_1_19864(&game->recv, 0);
    fn_1_19864(&game->recv, 1);
    return game;
}

static inline void M783_GameSysDelete(M783_GAMESYS *sys)
{
    fn_1_2694(&sys->tex, -1);
    fn_1_27094(&sys->timer, -1);
    fn_1_1E270(&sys->objMan, -1);
    fn_1_19104(sys, -1);
    fn_1_14B8C(sys);
}

M783_GAME *fn_1_2934(M783_GAME *game, s16 del)
{
    M783_GAMESYS *sys;
    if (game) {
        game->core.vtbl = lbl_1_data_F8;
        game->thread.vtbl = lbl_1_data_F8 + 6;
        game->recv.vtbl = lbl_1_data_F8 + 10;
        if (&game->sys) {
            sys = game->sys;
            if (sys) {
                M783_GameSysDelete(sys);
            }
        }
        fn_1_19778(&game->recv, 0);
        fn_1_269D0(&game->thread, 0);
        fn_1_21118(&game->core, 0);
        if (del > 0) {
            fn_1_14B8C(game);
        }
    }
    return game;
}

/* Creates the camera director, the course, the runners and the scene. */
void fn_1_2A28(M783_GAME *game)
{
    M783_TEXHOLD *tex;

    fn_1_2578C(OSGetTick());
    tex = &game->sys->tex;
    fn_1_26FC(tex);
    fn_1_2740(tex);
    fn_1_2788(tex);
}

void fn_1_2A88(M783_GAME *game)
{
    fn_1_26A7C(&game->thread, 0);
    fn_1_19208();
    fn_1_1E724();
}

void fn_1_2AC0(M783_GAME *game) { }

void fn_1_2AC4(M783_GAME *game, M783_EVMSG *msg)
{
    M783_GAMESYS *sys = game->sys;
    s32 *busy = &sys->busy;
    switch (msg->p1) {
        case 3:
            game->sys->finished = TRUE;
            break;
        case 6:
            (*busy)++;
            break;
        case 7:
            if (--*busy < 0) {
                *busy = 0;
            }
            break;
    }
}

/* The game thread: start sequence, play until time is up or a team finishes, results. */
void fn_1_2B54(M783_GAME *game)
{
    s32 *time = &game->sys->time;
    M783_TIMER *timer = &game->sys->timer;
    s32 bgm;
    BOOL start;

    fn_1_219B0();
    while (WipeStatGet()) {
        fn_1_26B00(&game->thread, 0);
    }
    fn_1_F7B8(0x7A3);
    fn_1_19B7C(0, 0, 0.0f);
    fn_1_2D90(game);
    fn_1_19B7C(0, 1, 0.0f);
    fn_1_2D90(game);
    bgm = HuAudBGMPlay(0x39);
    fn_1_21614();
    fn_1_2D90(game);
    fn_1_19B7C(0, 2, 0.0f);
    while (!fn_1_2D04(game)) {
        start = FALSE;
        if (*time > 0) {
            if (--*time == 0) {
                start = TRUE;
            }
        }
        if (start) {
            fn_1_27290(timer, 1);
        }
        fn_1_26B00(&game->thread, 0);
    }
    if (*time <= 0) {
        fn_1_27344(timer);
    }
    fn_1_21674();
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_2D90(game);
    fn_1_19B7C(0, 5, 0.0f);
    fn_1_21750();
    HuAudJinglePlay(game->sys->finished ? 0x68 : 0x6A);
    fn_1_2D90(game);
    fn_1_21A08();
    while (TRUE) {
        fn_1_26B00(&game->thread, -1);
    }
}

/* TRUE once the timer has run out or a team has finished. */
u8 fn_1_2D04(M783_GAME *game)
{
    u8 timeUp = fn_1_273DC(&game->sys->timer);
    u8 done;
    if (timeUp) {
        fn_1_19B7C(0, 4, 0.0f);
    }
    done = TRUE;
    if (!timeUp && !game->sys->finished) {
        done = FALSE;
    }
    return done;
}

/* Waits for the start or finish sequence, then for everything busy to be done. */
void fn_1_2D90(M783_GAME *game)
{
    while (!fn_1_216D4()) {
        fn_1_26B00(&game->thread, 0);
    }
    while (game->sys->busy > 0) {
        fn_1_26B00(&game->thread, 0);
    }
}

M783_GAMESYS **fn_1_2E00(M783_GAMESYS **ptr, s16 del)
{
    M783_GAMESYS *sys;
    if (ptr) {
        sys = *ptr;
        if (sys) {
            M783_GameSysDelete(sys);
        }
        if (del > 0) {
            fn_1_14B8C(ptr);
        }
    }
    return ptr;
}

s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;
float lbl_1_bss_5C;
float lbl_1_bss_60;

/* Static init of file 2. */
void fn_1_2E98(void)
{
    lbl_1_bss_48 = fn_1_1B44(2);
    lbl_1_bss_4C = fn_1_2F70(3.5);
    lbl_1_bss_50 = fn_1_2F70(3.5);
    lbl_1_bss_54 = fn_1_1B4C(5);
    lbl_1_bss_58 = fn_1_1B44(30);
    lbl_1_bss_5C = 40.0f;
    lbl_1_bss_60 = 0.27240694f;
}

/* Seconds to frames. */
double fn_1_2F70(double sec)
{
    return 60.0 * sec;
}

/* The game's thread and receiver thunks. */
#ifdef __MWERKS__
asm void fn_1_2F84(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2B54
}

asm void fn_1_2F8C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2934
}

asm void fn_1_2F94(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_2AC4
}

asm void fn_1_2F9C(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_2934
}
#else
void fn_1_2F84(M783_THREAD *th)
{
    fn_1_2B54((M783_GAME *)((u8 *)th - offsetof(M783_GAME, thread)));
}

void fn_1_2F8C(M783_THREAD *th, s16 del)
{
    fn_1_2934((M783_GAME *)((u8 *)th - offsetof(M783_GAME, thread)), del);
}

void fn_1_2F94(M783_EVRECV *recv, M783_EVMSG *msg)
{
    fn_1_2AC4((M783_GAME *)((u8 *)recv - offsetof(M783_GAME, recv)), msg);
}

void fn_1_2F9C(M783_EVRECV *recv, s16 del)
{
    fn_1_2934((M783_GAME *)((u8 *)recv - offsetof(M783_GAME, recv)), del);
}
#endif

void ObjectSetup(void)
{
    M783_GAME *game = fn_1_14A8C(sizeof(M783_GAME));
    if (game) {
        game = fn_1_2804(game);
    }
    fn_1_21220(&game->core, 1, 0x2000);
}

s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_70;

/* Static init of file 3. */
void fn_1_3004(void)
{
    lbl_1_bss_68 = fn_1_1B44(2);
    lbl_1_bss_6C = fn_1_2F70(3.5);
    lbl_1_bss_70 = fn_1_2F70(3.5);
}

/* ---- File 3 (0x3084-0x4B7C): the course ---- */

void *lbl_1_data_15C[4] = { NULL, NULL, fn_1_31D4, fn_1_3C20 };
s16 lbl_1_data_138 = 0;
char lbl_1_data_13A[5] = "re_L";
char lbl_1_data_13F[5] = "re_R";
char *lbl_1_data_144[2] = { lbl_1_data_13A, lbl_1_data_13F };
char lbl_1_data_14C[5] = "%s%d";
char lbl_1_data_151[5] = "pass";
char lbl_1_data_156[6] = "passR";

/* The course model's lane models, ... */
const u32 lbl_1_rodata_1C8[2] = { MP7_DATANUM(0xA10003), MP7_DATANUM(0xA10004) };
/* ... its collision models ... */
const u32 lbl_1_rodata_1D0[4] = { MP7_DATANUM(0xA10005), MP7_DATANUM(0xA10006), MP7_DATANUM(0xA10002), MP7_DATANUM(0xA10001) };
/* ... and their collision masks. */
const u32 lbl_1_rodata_1E0[4] = { 1, 2, 4, 8 };
/* The joints that mark each lane's course points. */
const M783_POINTNAMES lbl_1_rodata_1F0[2] = { { lbl_1_data_151, 16 }, { lbl_1_data_156, 16 } };

M783_COURSE *fn_1_3084(M783_COURSE *course)
{
    s32 num;

    lbl_1_bss_38 = course;
    fn_1_1E018(&course->listener, 5);
    course->listener.vtbl = lbl_1_data_15C;
    fn_1_21CE8(&course->model, MP7_DATANUM(0xA10000));
    fn_1_D66C(&course->lights);
    course->lanes.cap = 0;
    course->lanes.size = 0;
    course->lanes.data = NULL;
    course->cols.cap = 0;
    course->cols.size = 0;
    course->cols.data = NULL;
    course->passes.cap = 0;
    course->passes.size = 0;
    course->passes.data = NULL;
    __construct_array(course->points, (void *)fn_1_3C4C, (void *)fn_1_3C7C, sizeof(M783_VECTOR), 2);
    fn_1_22560(&course->model, 15);
    fn_1_22528(&course->model, 0);
    fn_1_22194(&course->model, HU3D_ATTR_NOCULL);
    num = fn_1_2264C(&course->model, 0);
    if (num <= 0) {
        return course;
    }
    fn_1_345C(course);
    fn_1_38DC(course);
    fn_1_39A4(course);
    return course;
}

static inline void M783_ModelVecClear(M783_VECTOR *vec)
{
    M783_MODEL **it = vec->data;
    M783_MODEL *model;
    while (it != (M783_MODEL **)vec->data + vec->size) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_2214C(model, -1);
            }
            fn_1_14B8C(model);
        }
    }
    vec->size = 0;
}

M783_COURSE *fn_1_31D4(M783_COURSE *course, s16 del)
{
    if (course) {
        course->listener.vtbl = lbl_1_data_15C;
        __destroy_arr(course->points, (void *)fn_1_3C7C, sizeof(M783_VECTOR), 2);
        if (&course->passes) {
            if (&course->passes) {
                fn_1_4A20(&course->passes, 0);
            }
        }
        if (&course->cols) {
            M783_ModelVecClear(&course->cols);
            if (&course->cols && &course->cols && &course->cols && M783_VecData(&course->cols)) {
                M783_VecFree(&course->cols);
            }
        }
        if (&course->lanes) {
            M783_ModelVecClear(&course->lanes);
            if (&course->lanes && &course->lanes && &course->lanes && M783_VecData(&course->lanes)) {
                M783_VecFree(&course->lanes);
            }
        }
        fn_1_D734(&course->lights, -1);
        if (&course->model) {
            if (&course->model) {
                fn_1_2214C(&course->model, -1);
            }
        }
        fn_1_1E0F4(&course->listener, 0);
        if (course) {
            lbl_1_bss_38 = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(course);
        }
    }
    return course;
}

/* Loads the lane models and the collision models, and sets up actor collision with them. */
void fn_1_345C(M783_COURSE *course)
{
    s32 i;
    M783_MODEL *model;
    M783_VECTOR ids = { 0, 0, NULL };
    s16 id;

    fn_1_3E90(&course->lanes, 2);
    M783_ModelVecClear(&course->lanes);
    for (i = 0; i < 2; i++) {
        model = fn_1_14A8C(sizeof(M783_MODEL));
        if (model) {
            model = fn_1_21CE8(model, lbl_1_rodata_1C8[i]);
        }
        fn_1_22560(model, 15);
        fn_1_22528(model, 0);
        M783_VectorInsert(&course->lanes, (void **)course->lanes.data + course->lanes.size, 1, &model, sizeof(void *), 0x1FFFFFFF);
    }
    fn_1_3FC4(&ids, 4, (u16 *)&lbl_1_data_138);
    ids.size = 0;
    fn_1_3E90(&course->cols, 4);
    M783_ModelVecClear(&course->cols);
    for (i = 0; i < 4; i++) {
        model = fn_1_14A8C(sizeof(M783_MODEL));
        if (model) {
            model = fn_1_21CE8(model, lbl_1_rodata_1D0[i]);
        }
        fn_1_22194(model, HU3D_ATTR_DISPOFF);
        M783_VectorInsert(&course->cols, (void **)course->cols.data + course->cols.size, 1, &model, sizeof(void *), 0x1FFFFFFF);
        id = model->id;
        fn_1_40C0(&ids, (s16 *)ids.data + ids.size, 1, &id);
    }
    MgActorColMapInit(ids.data, 4, 0);
    for (i = 0; i < 4; i++) {
        MgActorColMapMaskSet(i, lbl_1_rodata_1E0[i]);
    }
    if (M783_VecData(&ids)) {
        M783_VecFree(&ids);
    }
}

M783_VECTOR *fn_1_37BC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_3850(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* Reads the pass gates: joints re_L1/re_R1 to re_L8/re_R8, left and right post of each. */
void fn_1_38DC(M783_COURSE *course)
{
    s32 i;
    s32 side;
    char name[64];
    HuVecF pos;
    HuVecF *p;

    fn_1_2366C(&course->model);
    for (i = 1; i <= 8; i++) {
        for (side = 0; side < 2; side++) {
            sprintf(name, lbl_1_data_14C, lbl_1_data_144[side], i);
            p = fn_1_22FF8(&course->model, name, &pos);
            fn_1_4470(&course->passes, (HuVecF *)course->passes.data + course->passes.size, 1, p);
        }
    }
}

/* Reads each lane's course points (joints pass1.. and passR1..). */
void fn_1_39A4(M783_COURSE *course)
{
    s32 lane;
    s32 i;
    const M783_POINTNAMES *names;
    M783_VECTOR *points;
    char name[64];
    HuVecF pos;
    HuVecF *p;

    fn_1_2366C(&course->model);
    for (lane = 0; lane < 2; lane++) {
        names = &lbl_1_rodata_1F0[lane];
        points = &course->points[lane];
        for (i = 1; i <= names->num; i++) {
            sprintf(name, lbl_1_data_14C, names->prefix, i);
            p = fn_1_22FF8(&course->model, name, &pos);
            fn_1_4470(points, (HuVecF *)points->data + points->size, 1, p);
        }
    }
}

/* The two posts of pass gate no (clamped); TRUE if no was in range. */
u8 fn_1_3A7C(M783_COURSE *course, s32 no, HuVecF *left, HuVecF *right)
{
    s32 num = course->passes.size / 2;
    s32 i;
    BOOL in;

    if (no < 0) {
        i = 0;
    }
    else if (no > num - 1) {
        i = num - 1;
    }
    else {
        i = no;
    }
    *left = ((HuVecF *)course->passes.data)[i * 2];
    *right = ((HuVecF *)course->passes.data)[i * 2 + 1];
    in = FALSE;
    if (no >= 0 && no < num) {
        in = TRUE;
    }
    return in;
}

/* Course point point (clamped) of lane lane. */
void fn_1_3B6C(M783_COURSE *course, s32 lane, s32 point, HuVecF *out)
{
    M783_VECTOR *points = &course->points[lane & 1];
    s32 num = points->size;
    s32 i;

    if (point < 0) {
        i = 0;
    }
    else if (point > num - 1) {
        i = num - 1;
    }
    else {
        i = point;
    }
    *out = *fn_1_3E18(points, i);
}

void fn_1_3C20(M783_COURSE *course)
{
    fn_1_D94C(&course->lights);
}

M783_VECTOR *fn_1_3C4C(M783_VECTOR *vec)
{
    M783_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M783_VECTOR *fn_1_3C7C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_4A20(vec, 0);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_3CDC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_4A20(vec, 0);
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_MODEL *fn_1_3D34(M783_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_2214C(model, -1);
        }
        if (del > 0) {
            fn_1_14B8C(model);
        }
    }
    return model;
}

M783_VECTOR *fn_1_3D94(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* vector<HuVecF>::at(i) */
HuVecF *fn_1_3E18(M783_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M783_STDERR, lbl_1_data_16C);
        fn_800F6464();
    }
    return (HuVecF *)vec->data + i;
}

char lbl_1_data_16C[] = "vector::at index out of range";

/* vector<T *>::reserve(num) */
void fn_1_3E90(M783_VECTOR *vec, u32 num)
{
    M783_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

/* vector<s16>(num, value) */
void fn_1_3FC4(M783_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M783_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14A8C(2 * (num * 2));
        if (data == NULL) {
            fprintf(M783_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        while (num--) {
            *data++ = *value;
        }
    }
}

/* vector<s16>::insert(pos, num, value) */
void fn_1_40C0(M783_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M783_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* vector<HuVecF>::insert(pos, num, value) */
void fn_1_4470(M783_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M783_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void *fn_1_4A20(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_4AAC(vec);
        if (vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

void fn_1_4AAC(M783_VECTOR *vec)
{
    vec->size = 0;
}

s32 lbl_1_bss_78;
s32 lbl_1_bss_7C;
float lbl_1_bss_80;
float lbl_1_bss_84;

/* Static init of file 4. */
void fn_1_4B08(void)
{
    lbl_1_bss_78 = fn_1_1B4C(5);
    lbl_1_bss_7C = fn_1_1B44(30);
    lbl_1_bss_80 = 40.0f;
    lbl_1_bss_84 = 0.27240694f;
}

/* ---- File 4 (0x4B7C-0x5FF8): point bodies (position, previous position, velocity) ---- */

/* vector<M783_MODEL *> destructor that also deletes the models. */
M783_VECTOR *fn_1_4B7C(M783_VECTOR *vec, s16 del)
{
    M783_MODEL **it;
    M783_MODEL *model;

    if (vec) {
        it = vec->data;
        while (it != (M783_MODEL **)vec->data + vec->size) {
            model = *it++;
            if (model) {
                if (model) {
                    fn_1_2214C(model, -1);
                }
                fn_1_14B8C(model);
            }
        }
        vec->size = 0;
        if (vec && vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_4C70(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_4D04(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

void *fn_1_4D90(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

M783_BODY *fn_1_4DEC(M783_BODY *body)
{
    body->active = TRUE;
    body->flags = 0;
    fn_1_4FD0(body);
    body->prev.x = 0.0f;
    body->prev.y = 0.0f;
    body->prev.z = 0.0f;
    body->vel.x = 0.0f;
    body->vel.y = 0.0f;
    body->vel.z = 0.0f;
    return body;
}

M783_BODY *fn_1_4E90(M783_BODY *body, M783_BODY *src)
{
    fn_1_4FD0(body);
    body->pos = src->pos;
    body->active = src->active;
    body->flags = src->flags;
    body->prev = src->prev;
    body->vel = src->vel;
    return body;
}

M783_BODY *fn_1_4F28(M783_BODY *body, HuVecF *pos)
{
    body->active = TRUE;
    body->flags = 0;
    fn_1_4FD0(body);
    fn_1_5364(body, pos);
    return body;
}

M783_BODY *fn_1_4F7C(M783_BODY *body, s16 del)
{
    if (body) {
        fn_1_51C4(body);
        if (del > 0) {
            fn_1_14B8C(body);
        }
    }
    return body;
}

/* Adds the body to the body list (lbl_1_bss_A0), creating the list. */
void fn_1_4FD0(M783_BODY *body)
{
    M783_VECTOR *list;

    if (lbl_1_bss_A0 == NULL) {
        list = fn_1_14A8C(sizeof(M783_VECTOR));
        if (list) {
            lbl_1_bss_A0 = list;
            list->cap = 0;
            list->size = 0;
            list->data = NULL;
            list->size = 0;
        }
    }
    list = lbl_1_bss_A0;
    M783_VectorInsert(list, (void **)list->data + list->size, 1, &body, sizeof(void *), 0x1FFFFFFF);
}

M783_VECTOR *fn_1_50A4(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_5138(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* Removes the body from the list; deletes the list when it is empty. */
void fn_1_51C4(M783_BODY *body)
{
    M783_VECTOR *list = lbl_1_bss_A0;
    M783_BODY **end = (M783_BODY **)list->data + list->size;
    M783_BODY **it;
    M783_BODY **newEnd;

    for (it = list->data; it != end; it++) {
        if (*it == body) {
            break;
        }
    }
    if (it == end) {
        newEnd = it;
    }
    else {
        newEnd = fn_1_6054(it + 1, end, it, &body);
    }
    fn_1_5EDC(list, newEnd, end);
    if (list->size == 0) {
        list = lbl_1_bss_A0;
        if (list) {
            if (list && list && list && M783_VecData(list)) {
                M783_VecFree(list);
            }
            if (list) {
                lbl_1_bss_A0 = NULL;
            }
            fn_1_14B8C(list);
        }
    }
}

M783_BODY *fn_1_5364(M783_BODY *body, HuVecF *pos)
{
    body->pos = *pos;
    fn_1_5420(body);
    return body;
}

M783_BODY *fn_1_53BC(M783_BODY *body, HuVecF *ofs)
{
    HuVecF *pos = &body->pos;
    PSVECAdd(ofs, pos, pos);
    PSVECAdd(ofs, &body->prev, &body->prev);
    return body;
}

/* Stops the body: previous position = position. */
void fn_1_5420(M783_BODY *body)
{
    body->prev.x = body->pos.x;
    body->prev.y = body->pos.y;
    body->prev.z = body->pos.z;
    body->vel.x = 0.0f;
    body->vel.y = 0.0f;
    body->vel.z = 0.0f;
}

void fn_1_546C(M783_BODY *body)
{
    body->active = FALSE;
}


/* Heading of the body's motion in degrees, -1 when it does not move sideways. */
float fn_1_5478(M783_BODY *body)
{
    if (fabs(body->vel.x) <= 0.0 && fabs(body->vel.z) <= 0.0) {
        return -1.0f;
    }
    return 180.0 * (atan2(body->vel.x, body->vel.z) / M_PI);
}

u32 fn_1_5588(M783_BODY *body)
{
    return body->flags;
}

M783_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_57E8 };
M783_PTMF lbl_1_data_204 = { 0, -1, fn_1_5820 };

/* Moves every body by its velocity. */
void fn_1_5590(void)
{
    M783_VECTOR *list;
    M783_BODY **it;
    M783_BODY **end;

    if (lbl_1_bss_A0) {
        list = lbl_1_bss_A0;
        end = (M783_BODY **)list->data + list->size;
        for (it = list->data; it != end; it++) {
            fn_1_57E8(*it);
        }
    }
}

/* Collides every body and takes its velocity from the move. */
void fn_1_56BC(void)
{
    M783_VECTOR *list;
    M783_BODY **it;
    M783_BODY **end;

    if (lbl_1_bss_A0) {
        list = lbl_1_bss_A0;
        end = (M783_BODY **)list->data + list->size;
        for (it = list->data; it != end; it++) {
            fn_1_5820(*it);
        }
    }
}

void fn_1_57E8(M783_BODY *body)
{
    PSVECAdd(&body->vel, &body->pos, &body->pos);
}

/* Velocity from the last move, damped (more on the ground and walls); collides first. */
void fn_1_5820(M783_BODY *body)
{
    HuVecF *pos;
    float damp;

    fn_1_5908(body);
    pos = &body->pos;
    PSVECSubtract(pos, &body->prev, &body->vel);
    damp = (body->flags & 0x407F) ? 0.8 : 0.99;
    body->vel.x *= damp;
    body->vel.y *= 0.99;
    body->vel.z *= damp;
    body->prev.x = pos->x;
    body->prev.y = pos->y;
    body->prev.z = pos->z;
}

/* Pushes the body out of the collision it moved into; flags gets the hit polygons' codes. */
static inline u32 M783_BodyCollide(HuVecF *pos, HuVecF *from, u32 mask)
{
    MGACTOR_COLMAP_POLY poly;
    HuVecF normal;
    M783_PLANE plane;
    HuVecF ofs;
    float dist;
    u32 code = 0;

    if (MgActorColMapPolyGet(from, pos, mask, &poly)) {
        normal = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
        code = poly.code;
        fn_1_2487C(&plane, &normal, &poly.pos);
        dist = plane.d + PSVECDotProduct(&plane.n, pos);
        PSVECScale(&plane.n, &ofs, -dist);
        PSVECAdd(pos, &ofs, pos);
        PSVECScale(&normal, &normal, 0.1f);
        PSVECAdd(&normal, pos, pos);
        PSVECAdd(&poly.pos, &normal, from);
    }
    return code;
}

void fn_1_5908(M783_BODY *body)
{
    HuVecF *pos;
    HuVecF from;
    u32 mask;
    u32 side;
    float max;

    if (!body->active) {
        body->flags = 0;
        return;
    }
    pos = &body->pos;
    PSVECSubtract(&body->prev, pos, &from);
    if (PSVECSquareMag(&from) <= 0.0) {
        from.x = body->prev.x;
        from.y = body->prev.y + lbl_1_bss_98;
        from.z = body->prev.z;
    }
    else {
        PSVECScale(&from, &from, 2.0f);
        PSVECAdd(pos, &from, &from);
    }
    mask = 0;
    if (pos->z < -2600.0f && pos->y < 100.0f && pos->y > -600.0f) {
        mask |= pos->x < 0.0f ? 1 : 2;
    }
    if (pos->z > -3000.0f) {
        mask |= 4;
    }
    if (mask == 0) {
        mask |= 8;
    }
    body->flags = 0;
    side = mask & 3;
    if (side) {
        body->flags |= M783_BodyCollide(pos, &from, side);
    }
    if (mask & 4) {
        body->flags |= M783_BodyCollide(pos, &from, 4);
    }
    if (mask & 8) {
        body->flags |= M783_BodyCollide(pos, &from, 8);
    }
    max = 510.0f;
    if (pos->x <= -max || pos->x >= max) {
        pos->x = pos->x < -max ? -max : (pos->x > max ? max : pos->x);
    }
}

/* vector<M783_BODY *>::erase(first, last) */
M783_BODY **fn_1_5EDC(M783_VECTOR *vec, M783_BODY **first, M783_BODY **last)
{
    M783_BODY **end;
    M783_BODY **dst;
    M783_BODY **src;

    if (first == last) {
        return first;
    }
    end = (M783_BODY **)vec->data + vec->size;
    if (end - last) {
        dst = first;
        src = last;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size -= last - first;
    return first;
}

s32 lbl_1_bss_90;
s32 lbl_1_bss_94;
float lbl_1_bss_98;
float lbl_1_bss_9C;
M783_VECTOR *lbl_1_bss_A0; /* M783_BODY *: every body */

/* Static init of file 4. */
void fn_1_5F84(void)
{
    lbl_1_bss_90 = fn_1_1B4C(5);
    lbl_1_bss_94 = fn_1_1B44(30);
    lbl_1_bss_98 = 40.0f;
    lbl_1_bss_9C = 0.27240694f;
}

void *fn_1_5FF8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_A0 = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

/* remove_copy(first, last, out, value) */
M783_BODY **fn_1_6054(M783_BODY **first, M783_BODY **last, M783_BODY **out, M783_BODY **value)
{
    for (; first != last; first++) {
        if (*first != *value) {
            *out++ = *first;
        }
    }
    return out;
}

/* ---- File 5 (0x5FF8-0x9BA8): the runners (two per team, tied together) ---- */

HuVecF lbl_1_data_248 = { 0.0f, 0.0f, 0.0f };

/* Runner states. */
M783_PTMF lbl_1_data_254 = { 0, -1, fn_1_6A64 };
M783_PTMF lbl_1_data_260 = { 0, -1, fn_1_6C84 };
M783_PTMF lbl_1_data_26C = { 0, -1, fn_1_87A4 };
M783_PTMF lbl_1_data_278 = { 0, -1, fn_1_881C };
M783_PTMF lbl_1_data_284 = { 0, -1, fn_1_6A60 };
M783_PTMF lbl_1_data_290 = { 0, -1, fn_1_6ADC };
M783_PTMF lbl_1_data_29C = { 0, -1, fn_1_6A60 };
M783_PTMF lbl_1_data_2A8 = { 0, -1, fn_1_6D04 };
M783_PTMF lbl_1_data_2B4 = { 0, -1, fn_1_707C };
M783_PTMF lbl_1_data_2C0 = { 0, -1, fn_1_7374 };
M783_PTMF lbl_1_data_2CC = { 0, -1, fn_1_6A60 };
M783_PTMF lbl_1_data_2D8 = { 0, -1, fn_1_7AD0 };
M783_PTMF lbl_1_data_2E4 = { 0, -1, fn_1_6A60 };
M783_PTMF lbl_1_data_2F0 = { 0, -1, fn_1_6A60 };
M783_PTMF lbl_1_data_2FC = { 0, -1, fn_1_7014 };
s32 lbl_1_data_308 = 0;
M783_PTMF lbl_1_data_30C = { 0, -1, fn_1_7374 };
M783_PTMF lbl_1_data_318 = { 0, -1, fn_1_6A60 };
void *lbl_1_data_324[4] = { NULL, NULL, fn_1_64C8, fn_1_8910 };
void *lbl_1_data_334[8] = { NULL, NULL, NULL, NULL, fn_1_9D14, fn_1_9D0C, fn_1_67C4, fn_1_6910 };
void *lbl_1_data_354[9] = { NULL, NULL, fn_1_8CA0, fn_1_8D20, NULL, NULL, fn_1_9D04, fn_1_9CFC, fn_1_91F8 };

/* Creates the eight runners (teams of two from the group order), their shadows, the
   teams, the physics hooks and the race manager. */
void fn_1_6088(void)
{
    s32 order[8];
    s32 i;
    M783_RUNNER *runner;
    M783_RUNNER *a;
    M783_RUNNER *b;
    u16 mask;
    M783_SHADOWHOOK *shadow;
    M783_TEAM *team;
    M783_RACE *race;

    fn_1_E7F4(order);
    lbl_1_bss_F4.size = 0;
    for (i = 0; i < 8; i++) {
        runner = fn_1_14A8C(sizeof(M783_RUNNER));
        if (runner) {
            runner = fn_1_652C(runner, order[i], &lbl_1_data_248);
        }
        M783_VectorInsert(&lbl_1_bss_F4, (void **)lbl_1_bss_F4.data + lbl_1_bss_F4.size, 1, &runner, sizeof(void *), 0x1FFFFFFF);
    }
    for (i = 0; i < 4; i++) {
        a = ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2];
        b = ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2 + 1];
        a->partner = b;
        b->partner = a;
        a->lane = 0;
        b->lane = 1;
        b->padNo = a->padNo;
        mask = 1 << i;
        a->camMask = mask;
        b->camMask = mask;
        a->body.pos.x -= lbl_1_bss_CC;
        b->body.pos.x += lbl_1_bss_CC;
        fn_1_5420(&a->body);
        fn_1_5420(&b->body);
        fn_1_22560(&a->player.chr.model, mask);
        fn_1_22560(&b->player.chr.model, mask);
        shadow = fn_1_14A8C(sizeof(M783_SHADOWHOOK));
        if (shadow) {
            fn_1_205AC(&shadow->hook);
            shadow->hook.vtbl = lbl_1_data_324;
            shadow->pos = &a->lamp;
            fn_1_22560(&shadow->hook.model, mask);
            fn_1_22528(&shadow->hook.model, 2);
        }
        if (a->shadow != shadow) {
            if (a->shadow) {
                ((void (*)(void *, s16))a->shadow->hook.vtbl[2])(a->shadow, 1);
            }
            a->shadow = shadow;
        }
        shadow = fn_1_14A8C(sizeof(M783_SHADOWHOOK));
        if (shadow) {
            fn_1_205AC(&shadow->hook);
            shadow->hook.vtbl = lbl_1_data_324;
            shadow->pos = &b->lamp;
            fn_1_22560(&shadow->hook.model, mask);
            fn_1_22528(&shadow->hook.model, 2);
        }
        if (b->shadow != shadow) {
            if (b->shadow) {
                ((void (*)(void *, s16))b->shadow->hook.vtbl[2])(b->shadow, 1);
            }
            b->shadow = shadow;
        }
        fn_1_172E4(&a->tag, i);
        fn_1_172E4(&b->tag, i);
        team = fn_1_14A8C(sizeof(M783_TEAM));
        if (team) {
            team = fn_1_9D1C(team, i, &a->body.pos, &b->body.pos, &a->lamp, &b->lamp, 692.0f);
        }
        if (a->team != team) {
            if (a->team) {
                ((void (*)(void *, s16))a->team->vtbl[2])(a->team, 1);
            }
            a->team = team;
        }
    }
    CharEffectLayerSet(3);
    fn_1_1E8D4(0, fn_1_75B0);
    fn_1_1E9DC(0, fn_1_786C);
    race = fn_1_14A8C(sizeof(M783_RACE));
    if (race) {
        fn_1_1975C(&race->recv);
        fn_1_1E018(&race->listener, 1);
        race->recv.vtbl = lbl_1_data_354;
        race->listener.vtbl = lbl_1_data_354 + 4;
        fn_1_19864(&race->recv, 0);
    }
    lbl_1_bss_100 = -1;
    lbl_1_bss_104 = FALSE;
}

M783_SHADOWHOOK *fn_1_64C8(M783_SHADOWHOOK *shadow, s16 del)
{
    if (shadow) {
        shadow->hook.vtbl = lbl_1_data_324;
        fn_1_20600(&shadow->hook, 0);
        if (del > 0) {
            fn_1_14B8C(shadow);
        }
    }
    return shadow;
}

/* The runner's motions. */
const u32 lbl_1_rodata_280[7] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00001), MP7_DATANUM(0xB00002), MP7_DATANUM(0xB00003), MP7_DATANUM(0xB0001B), MP7_DATANUM(0xB00006), MP7_DATANUM(0xAA0031) };

M783_RUNNER *fn_1_652C(M783_RUNNER *runner, s32 playerNo, HuVecF *pos)
{
    M783_INPUT *input;
    M783_COMINPUT *com;
    M783_PADINPUT *pad;

    fn_1_248D8(&runner->player, playerNo, 4);
    fn_1_1E018(&runner->listener, 0);
    runner->vtbl = lbl_1_data_334;
    runner->listener.vtbl = lbl_1_data_334 + 2;
    runner->state = lbl_1_data_284;
    runner->partner = NULL;
    runner->lane = -1;
    runner->padNo = GwPlayerConf[playerNo].padNo;
    runner->camMask = 0;
    runner->done = FALSE;
    runner->ground = 1;
    runner->gate = 0;
    fn_1_4F28(&runner->body, pos);
    fn_1_95F8(&runner->angle, 0.0f, 360.0f, 180.0f);
    runner->team = NULL;
    runner->shadow = NULL;
    fn_1_16E20(&runner->tag, 0);
    runner->lamp = *pos;
    if (fn_1_24A40(&runner->player)) {
        com = fn_1_14A8C(sizeof(M783_COMINPUT));
        if (com) {
            com = fn_1_1E08(com, runner);
        }
        input = &com->base;
    }
    else {
        pad = fn_1_14A8C(sizeof(M783_PADINPUT));
        if (pad) {
            pad->base.vtbl = lbl_1_data_CC;
            pad->base.runner = runner;
            pad->base.vtbl = lbl_1_data_E0;
        }
        input = &pad->base;
    }
    runner->input = input;
    fn_1_22528(&runner->player.chr.model, 3);
    fn_1_17AA0(&runner->player.chr, (u32 *)lbl_1_rodata_280, 7);
    fn_1_17B58(&runner->player.chr, MP7_DATANUM(0xB00000), 0x40000001);
    runner->move.x = 0.0f;
    runner->move.y = 0.0f;
    runner->move.z = 0.0f;
    runner->anchor.x = 0.0f;
    runner->anchor.y = 0.0f;
    runner->anchor.z = 0.0f;
    fn_1_17098(&runner->tag, &runner->body.pos);
    runner->tag.v[3] = 60.000004f;
    return runner;
}

M783_RUNNER *fn_1_67C4(M783_RUNNER *runner, s16 del)
{
    M783_INPUT *input;
    M783_SHADOWHOOK *shadow;
    M783_TEAM *team;

    if (runner) {
        runner->vtbl = lbl_1_data_334;
        runner->listener.vtbl = lbl_1_data_334 + 2;
        if (&runner->input) {
            input = runner->input;
            if (input) {
                ((void (*)(void *, s16))input->vtbl[2])(input, 1);
            }
        }
        fn_1_170B4(&runner->tag, -1);
        if (&runner->shadow) {
            shadow = runner->shadow;
            if (shadow) {
                ((void (*)(void *, s16))shadow->hook.vtbl[2])(shadow, 1);
            }
        }
        if (&runner->team) {
            team = runner->team;
            if (team) {
                ((void (*)(void *, s16))team->vtbl[2])(team, 1);
            }
        }
        fn_1_4F7C(&runner->body, -1);
        fn_1_1E0F4(&runner->listener, 0);
        fn_1_24940(&runner->player, 0);
        if (del > 0) {
            fn_1_14B8C(runner);
        }
    }
    return runner;
}

void fn_1_6910(M783_RUNNER *runner)
{
    M783_CALLPTMF1(runner->state, runner);
    fn_1_75D0(runner);
}

/* Runs a state function on every runner. */
void fn_1_6950(M783_PTMF *ptmf)
{
    M783_PTMF func = *ptmf;
    M783_RUNNER **it;
    M783_RUNNER **end = (M783_RUNNER **)lbl_1_bss_F4.data + lbl_1_bss_F4.size;
    for (it = lbl_1_bss_F4.data; it != end; it++) {
        M783_CALLPTMF1(func, *it);
    }
}

void fn_1_6A60(M783_RUNNER *runner) { }

/* Event 1 (start): walk to the start line. */
void fn_1_6A64(M783_RUNNER *runner)
{
    fn_1_19B7C(1, 6, 0.0f);
    runner->state = lbl_1_data_290;
}

static inline void M783_RunnerStick(M783_RUNNER *runner, float x, float z)
{
    HuVecF v;
    float mag;
    float scale;
    HuVecF *p;

    v.x = x;
    v.y = 0.0f;
    v.z = z;
    mag = PSVECMag(&v);
    scale = mag > 1.0f ? 1.0f / mag : 1.0f;
    PSVECScale(&v, &v, scale);
    p = &v;
    PSVECScale(p, p, lbl_1_bss_C4);
    runner->move.x = v.x;
    runner->move.z = v.z;
}

/* State: walk to the start line, then wait. */
void fn_1_6ADC(M783_RUNNER *runner)
{
    float x = fn_1_6F1C(runner) ? -lbl_1_bss_CC : lbl_1_bss_CC;
    float dx = x - runner->body.pos.x;
    float dz = lbl_1_bss_D0 - runner->body.pos.z;
    HuVecF dir = lbl_1_rodata_2B0;
    HuVecF *p;

    dir.x = dx;
    dir.z = dz;
    if (runner->body.pos.z > lbl_1_bss_D0) {
        PSVECNormalize(&dir, &dir);
        p = &dir;
        PSVECScale(p, p, 0.45f);
        fn_1_6DE8(runner, dir.x, dir.z);
    }
    else {
        fn_1_6DE8(runner, 0.0f, -0.45f);
        fn_1_19B7C(1, 7, 0.0f);
        runner->state = lbl_1_data_29C;
    }
}

const HuVecF lbl_1_rodata_2B0 = { 0.0f, 0.0f, 0.0f };

/* Event 2 (go): reset the input and play. */
void fn_1_6C84(M783_RUNNER *runner)
{
    M783_INPUT *input = runner->input;
    ((void (*)(M783_INPUT *))input->vtbl[3])(input);
    runner->state = lbl_1_data_2A8;
}

/* State: play. The input steers while both runners stand on the ground. */
void fn_1_6D04(M783_RUNNER *runner)
{
    M783_INPUT *input;
    float z;

    if (fn_1_6F30(runner) && fn_1_6F30(runner->partner)) {
        input = runner->input;
        ((void (*)(M783_INPUT *))input->vtbl[4])(input);
    }
    z = runner->body.pos.z;
    runner->body.pos.z = z < lbl_1_bss_DC ? lbl_1_bss_DC : (z > lbl_1_bss_D8 ? lbl_1_bss_D8 : z);
}

/* Sets the walk for this frame from a stick (length at most 1). */
void fn_1_6DE8(M783_RUNNER *runner, float x, float z)
{
    M783_RunnerStick(runner, x, z);
}

/* TRUE for the left runner of the pair (main stick). */
u8 fn_1_6F1C(M783_RUNNER *runner)
{
    return runner->lane == 0;
}

/* TRUE when the runner stands on the ground. */
u8 fn_1_6F30(M783_RUNNER *runner)
{
    return (runner->ground & 0x407F) != 0;
}

static inline BOOL M783_RunnerAtGoal(M783_RUNNER *runner)
{
    BOOL at = FALSE;
    if ((runner->ground & 2) && !(runner->ground & 0xBF80)) {
        at = TRUE;
    }
    return at;
}

/* TRUE when the runner stands on the goal floor. */
u8 fn_1_6F48(M783_RUNNER *runner)
{
    return M783_RunnerAtGoal(runner);
}

/* The winners walk to the end. */
void fn_1_6F88(M783_RUNNER *runner)
{
    runner->state = lbl_1_data_2B4;
    fn_1_2152C(runner->player.playerNo);
    fn_1_19B7C(1, 6, 0.0f);
}

void fn_1_7014(M783_RUNNER *runner)
{
    if (runner->team && runner->body.pos.z < -7300.0f) {
        fn_1_A814(runner->team);
    }
}

const HuVecF lbl_1_rodata_2CC = { 0.0f, 0.0f, 0.0f };

/* State: the winners walk to their spot past the goal. */
void fn_1_707C(M783_RUNNER *runner)
{
    float x = runner->body.pos.z < lbl_1_bss_E4 + 300.0f ? lbl_1_bss_E0 : 200.0f;
    HuVecF target = lbl_1_rodata_2CC;
    HuVecF dir;
    HuVecF *p;

    target.x = runner->lane == 0 ? -x : x;
    target.y = runner->body.pos.y;
    target.z = lbl_1_bss_E4;
    PSVECSubtract(&target, &runner->body.pos, &dir);
    if (PSVECMag(&dir) > 10.0) {
        PSVECNormalize(&dir, &dir);
        p = &dir;
        PSVECScale(p, p, 0.45f);
        M783_RunnerStick(runner, dir.x, dir.z);
    }
    else {
        runner->state = lbl_1_data_2C0;
    }
}

/* State: turn to the camera and cheer. */
void fn_1_7374(M783_RUNNER *runner)
{
    M783_RunnerStick(runner, 0.0f, 0.01f);
    if (runner->ground & 0x407F) {
        if (fabs(fn_1_94A4(&runner->angle, 0.0f)) < 1.0) {
            runner->done = TRUE;
            fn_1_19B7C(1, 7, 0.0f);
            fn_1_17C28(&runner->player.chr, MP7_DATANUM(0xB00000), fn_1_2F70(0.1), 0.0f, 0x40000001);
            runner->state = lbl_1_data_2CC;
        }
    }
}

/* Before the objects run: move every body. */
void fn_1_75B0(void)
{
    fn_1_5590();
}

/* After the state: gravity, walking, and being pulled back by a hanging partner. */
void fn_1_75D0(M783_RUNNER *runner)
{
    M783_RUNNER *partner;
    HuVecF pull;
    HuVecF *p;

    runner->body.pos.y -= 4.0f * lbl_1_bss_B4;
    if (!runner->done) {
        fn_1_76D8(runner);
    }
    if (runner->ground & 0x407F) {
        partner = runner->partner;
        if (!(partner->ground & 0x407F)) {
            PSVECSubtract(&runner->anchor, &runner->body.pos, &pull);
            pull.y = 0.0f;
            PSVECNormalize(&pull, &pull);
            p = &pull;
            PSVECScale(p, p, lbl_1_bss_C4);
            fn_1_53BC(&runner->body, &pull);
        }
    }
    if (runner->team) {
        fn_1_A5FC(runner->team);
    }
}

/* Walks by the stick: motion, move and turn. */
void fn_1_76D8(M783_RUNNER *runner)
{
    float mag;
    u32 mot;

    if (runner->ground & 0x407F) {
        mag = PSVECMag(&runner->move);
        if (mag <= 0.0f) {
            fn_1_17C28(&runner->player.chr, MP7_DATANUM(0xB00000), fn_1_2F70(0.1), 0.0f, 0x40000001);
            return;
        }
        mot = mag > lbl_1_bss_C8 ? MP7_DATANUM(0xB00002) : MP7_DATANUM(0xB00001);
        fn_1_17C28(&runner->player.chr, mot, 2.0f, 0.0f, 0x40000001);
        fn_1_53BC(&runner->body, &runner->move);
        fn_1_94E0(&runner->angle, 180.0 * (atan2(runner->move.x, runner->move.z) / M_PI), 0.2);
    }
    runner->move.x = 0.0f;
    runner->move.y = 0.0f;
    runner->move.z = 0.0f;
}

/* After the objects run: keep partners apart, collide, update runners, check for a winner. */
void fn_1_786C(void)
{
    s32 i;
    M783_BODY *a;
    M783_BODY *b;
    M783_SPHERE sa;
    M783_SPHERE sb;
    M783_RUNNER **it;
    M783_RUNNER **end;

    for (i = 0; i < 4; i++) {
        a = &((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2]->body;
        b = &((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2 + 1]->body;
        sa.pos = a->pos;
        sa.radius = lbl_1_bss_B0;
        sb.pos = b->pos;
        sb.radius = lbl_1_bss_B0;
        if (fn_1_26408(&sa, &sb, 0.5f, 1.0f)) {
            a->pos.x = sa.pos.x;
            a->pos.y = sa.pos.y;
            a->pos.z = sa.pos.z;
            b->pos.x = sb.pos.x;
            b->pos.y = sb.pos.y;
            b->pos.z = sb.pos.z;
        }
    }
    fn_1_56BC();
    end = (M783_RUNNER **)lbl_1_bss_F4.data + lbl_1_bss_F4.size;
    for (it = lbl_1_bss_F4.data; it != end; it++) {
        fn_1_7AD0(*it);
    }
    fn_1_80DC();
    lbl_1_bss_104 = !lbl_1_bss_104;
}

const HuVecF lbl_1_rodata_324 = { 0.0f, 0.0f, 0.0f };

/* Runner update after collision: model, shadow, lamp and tag. */
void fn_1_7AD0(M783_RUNNER *runner)
{
    HuVecF pos;
    float t;
    float scale;

    runner->ground = fn_1_5588(&runner->body);
    fn_1_7D44(runner);
    pos = lbl_1_rodata_324;
    pos.x = runner->body.pos.x;
    pos.y = runner->body.pos.y - lbl_1_bss_B0;
    pos.z = runner->body.pos.z;
    fn_1_222B4(&runner->player.chr.model, &pos);
    fn_1_223D4(&runner->player.chr.model, fn_1_95F0(&runner->angle));
    t = (pos.y - lbl_1_bss_D4) / -lbl_1_bss_D4;
    scale = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    fn_1_224A8(&runner->player.chr.model, 0.6f * scale);
    fn_1_1150C(runner->camMask, fn_1_24A08(&runner->player), &runner->body.pos);
    if ((runner->lane == 0 && !lbl_1_bss_104) || (runner->lane != 0 && lbl_1_bss_104)) {
        fn_1_7CE8(runner);
    }
    if (runner->body.pos.y >= lbl_1_bss_B0) {
        runner->tag.v[0] = runner->body.pos.x;
        runner->tag.v[1] = lbl_1_bss_B0;
        runner->tag.v[2] = runner->body.pos.z;
    }
}

/* The lamp follows the character's item joint. */
void fn_1_7CE8(M783_RUNNER *runner)
{
    char *name = CharModelItemHookGet(fn_1_24A08(&runner->player), 16, 4);
    fn_1_22FF8(&runner->player.chr.model, name, &runner->lamp);
}

const HuVecF lbl_1_rodata_334 = { 0.0f, 0.0f, 0.0f };

/* On the ground: gates and the partner's anchor. In the air: face the fall, fall motion. */
void fn_1_7D44(M783_RUNNER *runner)
{
    float dir;
    HuVecF pos;

    if (runner->ground & 0x407F) {
        fn_1_7EC8(runner);
        if (runner->partner->ground & 0x407F) {
            runner->partner->anchor.x = runner->body.pos.x;
            runner->partner->anchor.y = runner->body.pos.y;
            runner->partner->anchor.z = runner->body.pos.z;
        }
        return;
    }
    dir = fn_1_5478(&runner->body);
    if (dir >= 0.0f) {
        fn_1_94E0(&runner->angle, dir, 0.1);
    }
    pos = lbl_1_rodata_334;
    pos.x = runner->body.pos.x;
    pos.y = runner->body.pos.y - lbl_1_bss_B0;
    pos.z = runner->body.pos.z;
    if (pos.y < -200.0f) {
        fn_1_17C28(&runner->player.chr, MP7_DATANUM(0xB0001B), fn_1_2F70(0.1), 0.0f, 0x40000001);
    }
    fn_1_7F7C(runner);
}

/* The left runner passes the next gate once both runners are past its posts. */
void fn_1_7EC8(M783_RUNNER *runner)
{
    s32 next;
    HuVecF left;
    HuVecF right;

    if (runner->lane == 0) {
        next = runner->gate + 1;
        if (fn_1_3A7C(lbl_1_bss_38, next, &left, &right) && runner->body.pos.z < left.z && runner->partner->body.pos.z < right.z) {
            runner->gate = next;
            runner->partner->gate = next;
        }
    }
}

/* Both fell off: put the pair back at their last gate. */
void fn_1_7F7C(M783_RUNNER *runner)
{
    HuVecF left;
    HuVecF right;

    if (runner->body.pos.y > lbl_1_bss_D4 || runner->partner->body.pos.y > lbl_1_bss_D4) {
        return;
    }
    fn_1_3A7C(lbl_1_bss_38, runner->gate, &left, &right);
    fn_1_8038(runner, &left);
    fn_1_8038(runner->partner, &right);
    if (runner->team) {
        fn_1_A134(runner->team);
    }
}

void fn_1_8038(M783_RUNNER *runner, HuVecF *pos)
{
    M783_INPUT *input;

    runner->lamp = fn_1_5364(&runner->body, pos)->pos;
    fn_1_9468(&runner->angle, 180.0f);
    input = runner->input;
    ((void (*)(M783_INPUT *))input->vtbl[3])(input);
    fn_1_17B58(&runner->player.chr, MP7_DATANUM(0xB00003), 0);
}

/* Once teams stand on the goal floor, a random one of them wins. */
void fn_1_80DC(void)
{
    M783_VECTOR teams;
    s32 i;
    M783_RUNNER *a;
    M783_RUNNER *b;
    M783_RUNNER **it;
    M783_RUNNER **end;

    if (lbl_1_bss_100 >= 0) {
        return;
    }
    teams.cap = 0;
    teams.size = 0;
    teams.data = NULL;
    fn_1_9370(&teams, 4, &lbl_1_data_308);
    teams.size = 0;
    for (i = 0; i < 4; i++) {
        a = ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2];
        b = ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2 + 1];
        if (M783_RunnerAtGoal(a) && M783_RunnerAtGoal(b)) {
            fn_1_1538(&teams, (u32 *)teams.data + teams.size, 1, (u32 *)&i);
        }
    }
    if (teams.size == 0) {
        if (teams.data) {
            fn_1_14B8C(teams.data);
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2]->state = lbl_1_data_2E4;
        ((M783_RUNNER **)lbl_1_bss_F4.data)[i * 2 + 1]->state = lbl_1_data_2F0;
    }
    lbl_1_bss_100 = ((s32 *)teams.data)[fn_1_257E4(teams.size)];
    a = ((M783_RUNNER **)lbl_1_bss_F4.data)[lbl_1_bss_100 * 2];
    b = ((M783_RUNNER **)lbl_1_bss_F4.data)[lbl_1_bss_100 * 2 + 1];
    a->state = lbl_1_data_2B4;
    fn_1_2152C(a->player.playerNo);
    fn_1_19B7C(1, 6, 0.0f);
    b->state = lbl_1_data_2B4;
    fn_1_2152C(b->player.playerNo);
    fn_1_19B7C(1, 6, 0.0f);
    end = (M783_RUNNER **)lbl_1_bss_F4.data + lbl_1_bss_F4.size;
    for (it = lbl_1_bss_F4.data; it != end; it++) {
        fn_1_7014(*it);
    }
    fn_1_198B8(0, 3, (s32)&lbl_1_bss_100, 0.0f);
    if (teams.data) {
        fn_1_14B8C(teams.data);
    }
}

M783_VECTOR *fn_1_8684(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_8718(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* Event 4 (time up): everyone stops and turns round. */
void fn_1_87A4(M783_RUNNER *runner)
{
    fn_1_19B7C(1, 6, 0.0f);
    runner->state = lbl_1_data_30C;
}

/* Event 5 (results): losers' or winners' motion. */
void fn_1_881C(M783_RUNNER *runner)
{
    if (lbl_1_bss_100 < 0) {
        fn_1_17C28(&runner->player.chr, MP7_DATANUM(0xAA0031), fn_1_2F70(0.1), 0.0f, 0);
    }
    else if (runner->done) {
        fn_1_17C28(&runner->player.chr, MP7_DATANUM(0xB00006), fn_1_2F70(0.1), 0.0f, 0);
    }
    runner->state = lbl_1_data_318;
}

/* The round shadow under a lamp: a triangle fan, fading with height. */
const GXColor lbl_1_rodata_344 = { 0, 0, 0, 0 };
const GXVtxDescList lbl_1_rodata_348[3] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_360[4] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S8, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
const s8 lbl_1_rodata_3A0[0x40] ATTRIBUTE_ALIGN(32) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x20, 0x00, 0x37, 0x37, 0x00, 0x20, 0x40, 0x00, 0x00, 0x37,
    0x00, 0xE0, 0x20, 0x00, 0xC9, 0x00, 0x00, 0xC0, 0xE0, 0x00, 0xC9, 0xC9, 0x00, 0xE0, 0xC0, 0x00,
    0x00, 0xC9, 0x00, 0x20, 0xE0, 0x00, 0x37,
};
const u8 lbl_1_rodata_3E0[0x20] ATTRIBUTE_ALIGN(32) = { 0x00, 0x08, 0x00, 0x00 };
const u8 lbl_1_rodata_400[0x20] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06,
    0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00,
};

void fn_1_8910(M783_SHADOWHOOK *shadow, Mtx *mtx)
{
    float t;
    float scale;
    Mtx m;
    GXColor color;
    GXColor c;

    if (shadow->pos->y < -10.0) {
        return;
    }
    t = (1000.0 - shadow->pos->y) / 1000.0;
    t = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
    scale = (1.0 - t) * 100.0 + t * 55.00000000000001;
    PSMTXScale(m, scale, 1.0f, scale);
    PSMTXTransApply(m, m, shadow->pos->x, -15.2f, shadow->pos->z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    color = lbl_1_rodata_344;
    color.a = 255.0f * t;
    c = color;
    GXSetTevColor(GX_TEVREG0, c);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_348);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_360);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_3A0, 3);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_3E0, 2);
    GXCallDisplayList((void *)lbl_1_rodata_400, 0x20);
}

/* The race manager: passes the game's events to the runners. */
M783_RACE *fn_1_8CA0(M783_RACE *race, s16 del)
{
    if (race) {
        race->recv.vtbl = lbl_1_data_354;
        race->listener.vtbl = lbl_1_data_354 + 4;
        fn_1_1E0F4(&race->listener, 0);
        fn_1_19778(&race->recv, 0);
        if (del > 0) {
            fn_1_14B8C(race);
        }
    }
    return race;
}

static inline void M783_RunnersDo(M783_PTMF *ptmf)
{
    M783_PTMF func = *ptmf;
    M783_RUNNER **it;
    M783_RUNNER **end = (M783_RUNNER **)lbl_1_bss_F4.data + lbl_1_bss_F4.size;
    for (it = lbl_1_bss_F4.data; it != end; it++) {
        M783_CALLPTMF1(func, *it);
    }
}

void fn_1_8D20(M783_RACE *race, M783_EVMSG *msg)
{
    switch (msg->p1) {
        case 1:
            M783_RunnersDo(&lbl_1_data_254);
            break;
        case 2:
            M783_RunnersDo(&lbl_1_data_260);
            break;
        case 4:
            if (lbl_1_bss_100 < 0) {
                M783_RunnersDo(&lbl_1_data_26C);
            }
            break;
        case 5:
            M783_RunnersDo(&lbl_1_data_278);
            break;
    }
}

void fn_1_91F8(M783_RACE *race) { }

/* auto_ptr destructors: the input, ... */
M783_INPUT **fn_1_91FC(M783_INPUT **ptr, s16 del)
{
    M783_INPUT *in;
    if (ptr) {
        in = *ptr;
        if (in) {
            in = ((M783_INPUT *(*)(M783_INPUT *, s16))in->vtbl[2])(in, 1);
        }
        if (del > 0) {
            fn_1_14B8C(ptr);
        }
    }
    return ptr;
}

/* ... the shadow ... */
M783_SHADOWHOOK **fn_1_9278(M783_SHADOWHOOK **ptr, s16 del)
{
    M783_SHADOWHOOK *shadow;
    if (ptr) {
        shadow = *ptr;
        if (shadow) {
            shadow = ((M783_SHADOWHOOK *(*)(M783_SHADOWHOOK *, s16))shadow->hook.vtbl[2])(shadow, 1);
        }
        if (del > 0) {
            fn_1_14B8C(ptr);
        }
    }
    return ptr;
}

/* ... and the team. */
M783_TEAM **fn_1_92F4(M783_TEAM **ptr, s16 del)
{
    M783_TEAM *team;
    if (ptr) {
        team = *ptr;
        if (team) {
            team = ((M783_TEAM *(*)(M783_TEAM *, s16))team->vtbl[2])(team, 1);
        }
        if (del > 0) {
            fn_1_14B8C(ptr);
        }
    }
    return ptr;
}

/* vector<u32>(num, value) */
void fn_1_9370(M783_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M783_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14A8C(2 * (num * 4));
        if (data == NULL) {
            fprintf(M783_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        for (n = num; n; n--) {
            *data++ = *(u32 *)value;
        }
    }
}

/* An angle wrapped into [min, max). */
void fn_1_9468(M783_WRAP *w, float value)
{
    w->value = fn_1_9554(w, value);
}

/* Shortest signed distance from the angle to x. */
float fn_1_94A4(M783_WRAP *w, float x)
{
    return fn_1_975C(w, w->value, x);
}

/* Turns the angle towards x by rate of the distance. */
void fn_1_94E0(M783_WRAP *w, float x, double rate)
{
    float d = fn_1_975C(w, w->value, x);
    w->value = fn_1_9554(w, w->value + rate * d);
}

float fn_1_9554(M783_WRAP *w, float x)
{
    if (x < w->min) {
        return w->max - (float)fmod(w->min - x, w->range);
    }
    else if (x >= w->max) {
        return w->min + (float)fmod(x - w->max, w->range);
    }
    else {
        return x;
    }
}

float fn_1_95F0(M783_WRAP *w)
{
    return w->value;
}

static inline float M783_AngleWrap(M783_WRAP *w, float x)
{
    if (x < w->min) {
        return w->max - (float)fmod(w->min - x, w->range);
    }
    else if (x >= w->max) {
        return w->min + (float)fmod(x - w->max, w->range);
    }
    return x;
}

M783_WRAP *fn_1_95F8(M783_WRAP *w, float lo, float hi, float x)
{
    w->min = lo < hi ? lo : hi;
    w->max = lo > hi ? lo : hi;
    w->range = w->max - w->min;
    w->value = M783_AngleWrap(w, x);
    return w;
}

/* Shortest signed distance from a to b. */
float fn_1_975C(M783_WRAP *w, float a, float b)
{
    float wb;
    float wa;
    float d;
    float ad;
    float res;
    s32 sign;

    if (b < w->min) {
        wb = w->max - (float)fmod(w->min - b, w->range);
    }
    else if (b >= w->max) {
        wb = w->min + (float)fmod(b - w->max, w->range);
    }
    else {
        wb = b;
    }
    if (a < w->min) {
        wa = w->max - (float)fmod(w->min - a, w->range);
    }
    else if (a >= w->max) {
        wa = w->min + (float)fmod(a - w->max, w->range);
    }
    else {
        wa = a;
    }
    d = wb - wa;
    ad = d < 0.0f ? -d : d;
    if (ad < w->range * 0.5f) {
        res = d;
    }
    else {
        if (d < 0.0f) {
            sign = 1;
        }
        else {
            sign = -1;
        }
        res = (w->range - ad) * sign;
    }
    return res;
}

s32 lbl_1_bss_A8;
s32 lbl_1_bss_AC;
float lbl_1_bss_B0; /* runner radius */
float lbl_1_bss_B4; /* gravity */
s32 lbl_1_bss_B8;
s32 lbl_1_bss_BC;
s32 lbl_1_bss_C0;
float lbl_1_bss_C4; /* walk speed */
float lbl_1_bss_C8; /* run motion above this speed */
float lbl_1_bss_CC; /* half the distance between partners at the start */
float lbl_1_bss_D0; /* start line z */
float lbl_1_bss_D4; /* fall-out height */
float lbl_1_bss_D8; /* max z while playing */
float lbl_1_bss_DC; /* min z while playing */
float lbl_1_bss_E0; /* winners' spot x */
float lbl_1_bss_E4; /* winners' spot z */
M783_DTORLINK lbl_1_bss_E8;
M783_VECTOR lbl_1_bss_F4; /* M783_RUNNER *: the eight runners, in team pairs */
s32 lbl_1_bss_100; /* winning team, -1 until there is one */
u8 lbl_1_bss_104; /* which runner of a pair updates its lamp this frame */

/* Static init of file 5. */
void fn_1_9974(void)
{
    lbl_1_bss_A8 = fn_1_1B4C(5);
    lbl_1_bss_AC = fn_1_1B44(30);
    lbl_1_bss_B0 = 40.0f;
    lbl_1_bss_B4 = 0.27240694f;
    lbl_1_bss_B8 = fn_1_1B44(2);
    lbl_1_bss_BC = 210;
    lbl_1_bss_C0 = 210;
    lbl_1_data_248.y = 40.0f;
    lbl_1_data_248.z = -2500.0f;
    lbl_1_bss_C4 = 0.6000000238418579 * fn_1_9BA8(6.0);
    lbl_1_bss_C8 = 0.5 * lbl_1_bss_C4;
    lbl_1_bss_CC = 213.0f;
    lbl_1_bss_D0 = -2950.0f;
    lbl_1_bss_D4 = -2000.0f;
    lbl_1_bss_D8 = -2900.0f;
    lbl_1_bss_DC = -7400.0f;
    lbl_1_bss_E0 = 120.0f;
    lbl_1_bss_E4 = -7900.0f;
    lbl_1_bss_F4.cap = 0;
    lbl_1_bss_F4.size = 0;
    lbl_1_bss_F4.data = NULL;
    fn_1_148BC(&lbl_1_bss_F4, (void (*)(void *, s32))fn_1_9BDC, &lbl_1_bss_E8);
}

/* Speed in hundredths per second to per frame. */
double fn_1_9BA8(double x)
{
    double v = 100.0 * x;
    return 0.016666666666666666 * v;
}
M783_VECTOR *fn_1_9BDC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}
M783_VECTOR *fn_1_9C70(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* The race manager's and the runners' second-base thunks. */
#ifdef __MWERKS__
asm void fn_1_9CFC(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_91F8
}

asm void fn_1_9D04(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_8CA0
}

asm void fn_1_9D0C(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_6910
}

asm void fn_1_9D14(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_67C4
}
#else
void fn_1_9CFC(M783_LISTENER *l)
{
    fn_1_91F8((M783_RACE *)((u8 *)l - offsetof(M783_RACE, listener)));
}

void fn_1_9D04(M783_LISTENER *l, s16 del)
{
    fn_1_8CA0((M783_RACE *)((u8 *)l - offsetof(M783_RACE, listener)), del);
}

void fn_1_9D0C(M783_LISTENER *l)
{
    fn_1_6910((M783_RUNNER *)((u8 *)l - offsetof(M783_RUNNER, listener)));
}

void fn_1_9D14(M783_LISTENER *l, s16 del)
{
    fn_1_67C4((M783_RUNNER *)((u8 *)l - offsetof(M783_RUNNER, listener)), del);
}
#endif

/* ---- File 6 (0x9D1C-0xD62C): the team ropes ---- */

HuVecF lbl_1_bss_118;

void fn_1_9FA4(M783_TEAM *team, s16 del);
void fn_1_A9C8(M783_TEAM *team);
void fn_1_B398(M783_TEAM *team, Mtx *mtx);
void fn_1_B6E4(M783_TEAM *team, Mtx *mtx);
void fn_1_BB80(HuVecF *pts, HuVecF *out, HuVecF *cam, float radius, s32 num);
void fn_1_BDC0(M783_TEAM *team, HuVecF *cam, M783_VECTOR *pts);
M783_ROPEPIECE *fn_1_C468(M783_ROPEPIECE *piece, HuVecF *posA, HuVecF *posB, float len);
BOOL fn_1_C584(M783_ROPEPIECE *piece);
void fn_1_CDA4(M783_VECTOR *vec, M783_BODY *pos, u32 num, M783_BODY *value);
void fn_1_D380(M783_VECTOR *vec, u32 num, HuVecF *value);
void *fn_1_D4C0(M783_VECTOR *vec, s16 del);
void fn_1_D54C(M783_VECTOR *vec);
float fn_1_D62C(float speed);

const u32 lbl_1_rodata_4B0[4] = { MP7_DATANUM(0xA1000D), MP7_DATANUM(0xA1000E), MP7_DATANUM(0xA1000F), MP7_DATANUM(0xA10010) }; /* rope textures */
const HuVecF lbl_1_rodata_518 = { 0.0f, 0.0f, 0.0f };
const GXVtxDescList lbl_1_rodata_528[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_540[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_U8, 0 },
};

void *lbl_1_data_3C8[4] = { NULL, NULL, fn_1_9FA4, fn_1_B398 };

static inline void M783_PieceDelete(M783_ROPEPIECE *piece)
{
    if (piece) {
        __destroy_arr(piece->body, (void *)fn_1_4F7C, sizeof(M783_BODY), 2);
        fn_1_14B8C(piece);
    }
}

/* Pulls a and b together (half each way) when they are more than len apart. */
static inline void M783_RopeLink(HuVecF *a, HuVecF *b, float len)
{
    HuVecF d;
    float sq;
    float dist;
    PSVECSubtract(b, a, &d);
    sq = PSVECSquareMag(&d);
    if (sq >= len * len) {
        dist = M783_Sqrt(sq);
        PSVECScale(&d, &d, (dist - len) / dist * 0.5f);
        PSVECAdd(a, &d, a);
        PSVECSubtract(b, &d, b);
    }
}

M783_TEAM *fn_1_9D1C(M783_TEAM *team, s32 index, HuVecF *posA, HuVecF *posB, HuVecF *lampA, HuVecF *lampB, float len)
{
    s32 n;
    s32 i;
    M783_BODY body;
    M783_BODY *it;
    M783_BODY *end;
    fn_1_205AC((M783_HOOKOBJ *)team);
    team->vtbl = lbl_1_data_3C8;
    team->index = index;
    team->segLen = len / 1.2f;
    team->cut = 0;
    team->bodies.cap = 0;
    team->bodies.size = 0;
    team->bodies.data = NULL;
    team->points.cap = 0;
    team->points.size = 0;
    team->points.data = NULL;
    team->pinned = NULL;
    team->posA = posA;
    team->posB = posB;
    team->pieces.cap = 0;
    team->pieces.size = 0;
    team->pieces.data = NULL;
    fn_1_22560(&team->model, 1 << team->index);
    fn_1_22528(&team->model, 4);
    n = (s32)(team->segLen / 50.0) | 1;
    for (i = 1; i < n; i++) {
        fn_1_4DEC(&body);
        fn_1_CDA4(&team->bodies, (M783_BODY *)team->bodies.data + team->bodies.size, 1, &body);
        fn_1_4F7C(&body, -1);
    }
    M783_VectorInsert(&team->points, (void **)team->points.data + team->points.size, 1, &lampA, sizeof(void *), 0x1FFFFFFF);
    end = (M783_BODY *)team->bodies.data + team->bodies.size;
    for (it = team->bodies.data; it != end; it++) {
        M783_VectorInsert(&team->points, (void **)team->points.data + team->points.size, 1, &it, sizeof(void *), 0x1FFFFFFF);
    }
    M783_VectorInsert(&team->points, (void **)team->points.data + team->points.size, 1, &lampB, sizeof(void *), 0x1FFFFFFF);
    fn_1_A134(team);
    return team;
}

void fn_1_9FA4(M783_TEAM *team, s16 del)
{
    M783_ROPEPIECE **it;
    if (team) {
        team->vtbl = lbl_1_data_3C8;
        for (it = team->pieces.data; it != (M783_ROPEPIECE **)team->pieces.data + team->pieces.size;) {
            M783_ROPEPIECE *piece = *it++;
            M783_PieceDelete(piece);
        }
        if (team->pieces.data) {
            fn_1_14B8C(team->pieces.data);
        }
        if (team->points.data) {
            fn_1_14B8C(team->points.data);
        }
        fn_1_D4C0(&team->bodies, 0);
        fn_1_20600((M783_HOOKOBJ *)team, 0);
        if (del > 0) {
            fn_1_14B8C(team);
        }
    }
}

/* Lays the rope out straight from lamp A to lamp B, with a random bend in the middle. */
void fn_1_A134(M783_TEAM *team)
{
    HuVecF *first = ((HuVecF **)team->points.data)[0];
    HuVecF *last = ((HuVecF **)team->points.data)[team->points.size - 1];
    s32 n = team->bodies.size;
    s32 i;
    HuVecF pos;
    HuVecF ofs;
    float x, y, z;
    for (i = 0; i < n; i++) {
        pos.x = (1.0 - (double)(i + 1) / (n + 1)) * first->x + (double)(i + 1) / (n + 1) * last->x;
        pos.y = (1.0 - (double)(i + 1) / (n + 1)) * first->y + (double)(i + 1) / (n + 1) * last->y;
        pos.z = (1.0 - (double)(i + 1) / (n + 1)) * first->z + (double)(i + 1) / (n + 1) * last->z;
        fn_1_5364((M783_BODY *)team->bodies.data + i, &pos);
    }
    z = team->segLen * fn_1_258A0(0.1f, 0.5f);
    y = team->segLen * fn_1_258A0(0.1f, 0.2f);
    x = team->segLen * fn_1_258A0(-0.2f, 0.2f);
    ofs.x = x;
    ofs.y = y;
    ofs.z = z;
    PSVECAdd(&ofs, &((M783_BODY *)team->bodies.data)[n / 2].pos, &((M783_BODY *)team->bodies.data)[n / 2].pos);
    team->pinned = NULL;
}

/* Each frame: the pieces fall after the cut; otherwise gravity and the rope constraint. */
void fn_1_A5FC(M783_TEAM *team)
{
    M783_ROPEPIECE **it;
    u32 i;
    if (team->cut) {
        for (it = team->pieces.data; it != (M783_ROPEPIECE **)team->pieces.data + team->pieces.size; it++) {
            if (fn_1_C584(*it)) {
                M783_PieceDelete(*it);
                it = (M783_ROPEPIECE **)fn_1_CD14(&team->pieces, (char **)it) - 1;
            }
        }
        return;
    }
    if (team->pinned == NULL) {
        HuVecF *first = ((HuVecF **)team->points.data)[0];
        HuVecF *last = ((HuVecF **)team->points.data)[team->points.size - 1];
        if (first->y < 0.0f && last->y < 0.0f) {
            team->pinned = ((HuVecF **)team->points.data)[team->points.size / 2 - 1];
        }
    }
    for (i = 0; i < team->bodies.size; i++) {
        ((M783_BODY *)team->bodies.data)[i].pos.y -= 3.0f * lbl_1_bss_114;
    }
    fn_1_A9C8(team);
}

/* Cuts the rope into one falling piece per segment. */
void fn_1_A814(M783_TEAM *team)
{
    HuVecF **it;
    HuVecF **end;
    M783_ROPEPIECE **pit;
    M783_ROPEPIECE *piece;
    float seg;
    if (!team->cut) {
        it = team->points.data;
        end = (HuVecF **)team->points.data + team->points.size - 1;
        seg = team->segLen / (u32)(team->points.size - 1);
        for (pit = team->pieces.data; pit != (M783_ROPEPIECE **)team->pieces.data + team->pieces.size;) {
            piece = *pit++;
            M783_PieceDelete(piece);
        }
        team->pieces.size = 0;
        for (; it != end; it++) {
            piece = fn_1_14A8C(sizeof(M783_ROPEPIECE));
            if (piece) {
                piece = fn_1_C468(piece, it[0], it[1], seg);
            }
            M783_VectorInsert(&team->pieces, (void **)team->pieces.data + team->pieces.size, 1, &piece, sizeof(void *), 0x1FFFFFFF);
        }
        team->cut = 1;
    }
}

/* Keeps the runners within 1.2 rope lengths, then relaxes the rope points (three passes each
   way); the lamps at the ends stay where the runners hold them. */
void fn_1_A9C8(M783_TEAM *team)
{
    HuVecF first;
    HuVecF last;
    HuVecF **it;
    HuVecF **end;
    float seg;
    s32 pass;
    if (team->pinned == NULL) {
        M783_RopeLink(team->posA, team->posB, 1.2f * team->segLen);
    }
    first = *((HuVecF **)team->points.data)[0];
    last = *((HuVecF **)team->points.data)[team->points.size - 1];
    seg = team->segLen / (s32)(team->points.size - 1);
    for (pass = 0; pass < 3; pass++) {
        end = (HuVecF **)team->points.data + team->points.size - 1;
        for (it = team->points.data; it != end; it++) {
            if (team->pinned != it[0]) {
                M783_RopeLink(it[0], it[1], seg);
            }
        }
        *((HuVecF **)team->points.data)[0] = first;
        *((HuVecF **)team->points.data)[team->points.size - 1] = last;
        for (it = (HuVecF **)team->points.data + team->points.size; it != (HuVecF **)team->points.data + 1; it--) {
            if (team->pinned != it[-2]) {
                HuVecF *a = it[-2];
                HuVecF *b = it[-1];
                HuVecF d;
                float sq;
                PSVECSubtract(a, b, &d);
                sq = PSVECSquareMag(&d);
                if (sq >= seg * seg) {
                    /* The target computes the root but then scales by the squared length. */
                    M783_Sqrt(sq);
                    PSVECScale(&d, &d, (sq - seg) / sq * 0.5f);
                    PSVECAdd(b, &d, b);
                    PSVECSubtract(a, &d, a);
                }
            }
        }
        *((HuVecF **)team->points.data)[0] = first;
        *((HuVecF **)team->points.data)[team->points.size - 1] = last;
    }
}

/* Hook draw: the rope as one tube, or one tube per run of points split at the pinned point,
   or one tube per piece after the cut. */
void fn_1_B398(M783_TEAM *team, Mtx *mtx)
{
    M783_VECTOR pts;
    HuVecF zero;
    HuVecF cam;
    Mtx inv;
    u32 i;
    pts.cap = 0;
    pts.size = 0;
    pts.data = NULL;
    zero = lbl_1_bss_118;
    fn_1_D380(&pts, team->points.size, &zero);
    fn_1_B6E4(team, mtx);
    cam = lbl_1_rodata_518;
    PSMTXInverse(*mtx, inv);
    PSMTXMultVec(inv, &cam, &cam);
    if (team->cut) {
        M783_ROPEPIECE **it;
        for (it = team->pieces.data; it != (M783_ROPEPIECE **)team->pieces.data + team->pieces.size; it++) {
            fn_1_4AAC(&pts);
            fn_1_4470(&pts, (HuVecF *)pts.data + pts.size, 1, &(*it)->body[0].pos);
            fn_1_4470(&pts, (HuVecF *)pts.data + pts.size, 1, &(*it)->body[1].pos);
            fn_1_BDC0(team, &cam, &pts);
        }
    }
    else if (team->pinned == NULL) {
        fn_1_4AAC(&pts);
        for (i = 0; i < team->points.size; i++) {
            fn_1_4470(&pts, (HuVecF *)pts.data + pts.size, 1, ((HuVecF **)team->points.data)[i]);
        }
        fn_1_BDC0(team, &cam, &pts);
    }
    else {
        fn_1_4AAC(&pts);
        for (i = 0; i < team->points.size; i++) {
            fn_1_4470(&pts, (HuVecF *)pts.data + pts.size, 1, ((HuVecF **)team->points.data)[i]);
            if (((HuVecF **)team->points.data)[i] == team->pinned) {
                fn_1_BDC0(team, &cam, &pts);
                fn_1_4AAC(&pts);
            }
        }
        fn_1_BDC0(team, &cam, &pts);
    }
    fn_1_4A20(&pts, 0);
}

/* GX setup for the rope: the team's texture, darker the deeper the rope hangs and fading out
   above 400. */
void fn_1_B6E4(M783_TEAM *team, Mtx *mtx)
{
    HuVecF **it;
    HuVecF **end;
    float minY = -2000.0f;
    float maxY = 600.0f;
    float y;
    float t;
    float u;
    s32 c;
    s32 a;
    GXColor color;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(0);
    fn_1_13700(lbl_1_rodata_4B0[team->index], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    end = (HuVecF **)team->points.data + team->points.size;
    y = minY;
    for (it = team->points.data; it != end; it++) {
        y = (y > (*it)->y) ? y : (*it)->y;
    }
    if ((y - minY) / -minY < 0.0f) {
        t = 0.0f;
    }
    else if ((y - minY) / -minY > 1.0f) {
        t = 1.0f;
    }
    else {
        t = (y - minY) / -minY;
    }
    c = 255.0f * t;
    if ((maxY - y + 200.0f) / (maxY - 200.0f) < 0.0f) {
        u = 0.0f;
    }
    else if ((maxY - y + 200.0f) / (maxY - 200.0f) > 1.0f) {
        u = 1.0f;
    }
    else {
        u = (maxY - y + 200.0f) / (maxY - 200.0f);
    }
    a = 255.0f * u;
    color.r = c;
    color.g = c;
    color.b = c;
    color.a = a;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, ((u8)a < 255) ? 0 : 0xC0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_528);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_540);
}

/* A ring of num points of the given radius around pts[1], facing the camera, written to out. */
void fn_1_BB80(HuVecF *pts, HuVecF *out, HuVecF *cam, float radius, s32 num)
{
    HuVecF in;
    HuVecF outDir;
    HuVecF axis;
    HuVecF view;
    HuVecF ofs;
    Mtx rot;
    s32 i;
    PSVECSubtract(&pts[1], &pts[0], &in);
    PSVECSubtract(&pts[2], &pts[1], &outDir);
    if (PSVECSquareMag(&in) <= 0.0f) {
        in = outDir;
    }
    else if (PSVECSquareMag(&outDir) <= 0.0f) {
        outDir = in;
    }
    PSVECNormalize(&outDir, &outDir);
    PSVECNormalize(&in, &in);
    PSVECAdd(&in, &outDir, &axis);
    PSVECNormalize(&axis, &axis);
    PSVECSubtract(&pts[1], cam, &view);
    PSVECNormalize(&view, &view);
    PSVECCrossProduct(&axis, &view, &ofs);
    PSVECNormalize(&ofs, &ofs);
    PSVECScale(&ofs, &ofs, radius);
    PSMTXRotAxisRad(rot, &axis, 0.34906584f);
    PSMTXMultVecSR(rot, &ofs, &ofs);
    PSMTXRotAxisRad(rot, &axis, 2.443460952792061 / (num - 1));
    for (i = 0; i < num; i++) {
        PSVECAdd(&pts[1], &ofs, &out[i]);
        PSMTXMultVecSR(rot, &ofs, &ofs);
    }
}

/* Draws a tube of radius 12 through the points, four vertices around each point. */
void fn_1_BDC0(M783_TEAM *team, HuVecF *cam, M783_VECTOR *pts)
{
    s32 n = pts->size;
    float radius = 12.0f;
    M783_VECTOR line;
    M783_VECTOR ring;
    HuVecF zero;
    HuVecF *src;
    HuVecF *dst;
    s32 i;
    s32 j;
    float v0;
    float v1;
    float u;
    line.cap = 0;
    line.size = 0;
    line.data = NULL;
    zero = lbl_1_bss_118;
    fn_1_D380(&line, n + 2, &zero);
    for (i = 0; i < n; i++) {
        src = (HuVecF *)pts->data + i;
        dst = (HuVecF *)line.data + (i + 1);
        *dst = *src;
    }
    ((HuVecF *)line.data)[0] = ((HuVecF *)line.data)[1];
    ((HuVecF *)line.data)[n + 1] = ((HuVecF *)line.data)[n];
    ring.cap = 0;
    ring.size = 0;
    ring.data = NULL;
    zero = lbl_1_bss_118;
    fn_1_D380(&ring, n * 4, &zero);
    for (i = 0; i < n; i++) {
        fn_1_BB80((HuVecF *)line.data + i, (HuVecF *)ring.data + i * 4, cam, radius, 4);
    }
    for (i = 0; i < n - 1; i++) {
        if (i == 0) {
            v0 = 0.0;
        }
        else if (i == n - 2) {
            v0 = 2.0 / 3.0;
        }
        else {
            v0 = 1.0 / 3.0;
        }
        v1 = 1.0 / 3.0 + v0;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 8);
        for (j = 0; j < 4; j++) {
            HuVecF *a = (HuVecF *)ring.data + (j + i * 4);
            HuVecF *b = (HuVecF *)ring.data + (j + i * 4 + 4);
            u = j / 3.0f;
            GXPosition3f32(a->x, a->y, a->z);
            GXTexCoord2f32(v0, u);
            GXPosition3f32(b->x, b->y, b->z);
            GXTexCoord2f32(v1, u);
        }
    }
    fn_1_4A20(&ring, 0);
    fn_1_4A20(&line, 0);
}

/* A falling piece from posA to posB, thrown with a small random push. */
M783_ROPEPIECE *fn_1_C468(M783_ROPEPIECE *piece, HuVecF *posA, HuVecF *posB, float len)
{
    HuVecF push;
    piece->len = len;
    __construct_array(piece->body, (void *)fn_1_4DEC, (void *)fn_1_4F7C, sizeof(M783_BODY), 2);
    fn_1_5364(&piece->body[0], posA);
    fn_1_5364(&piece->body[1], posB);
    push.x = fn_1_D62C(fn_1_258A0(8.0f, 16.0f) * (piece->body[0].pos.x / 200.0f));
    push.y = fn_1_D62C(fn_1_258A0(20.0f, 28.0f));
    push.z = fn_1_D62C(fn_1_258A0(2.0f, 4.0f));
    PSVECAdd(&push, &piece->body[0].pos, &piece->body[0].pos);
    fn_1_546C(&piece->body[0]);
    fn_1_546C(&piece->body[1]);
    return piece;
}

/* Moves a falling piece; TRUE once it is below the course. */
BOOL fn_1_C584(M783_ROPEPIECE *piece)
{
    HuVecF *front;
    HuVecF d;
    float len;
    float sq;
    float dist;
    float y;
    if (piece->body[0].pos.z > piece->body[1].pos.z) {
        front = &piece->body[0].pos;
    }
    else {
        front = &piece->body[1].pos;
    }
    front->z += fn_1_9BA8(0.1);
    piece->body[0].pos.y -= 2.0f * lbl_1_bss_114;
    piece->body[1].pos.y -= 2.0f * lbl_1_bss_114;
    len = piece->len;
    PSVECSubtract(&piece->body[1].pos, &piece->body[0].pos, &d);
    sq = PSVECSquareMag(&d);
    if (!(sq <= 0.0f) && sq != len * len) {
        dist = M783_Sqrt(sq);
        PSVECScale(&d, &d, (dist - len) / dist * 0.5f);
        PSVECAdd(&piece->body[0].pos, &d, &piece->body[0].pos);
        PSVECSubtract(&piece->body[1].pos, &d, &piece->body[1].pos);
    }
    y = (piece->body[0].pos.y < piece->body[1].pos.y) ? piece->body[0].pos.y : piece->body[1].pos.y;
    return y < -2000.0f;
}

/* vector<M783_ROPEPIECE *> destructor that also deletes the pieces. */
M783_VECTOR *fn_1_C924(M783_VECTOR *vec, s16 del)
{
    M783_ROPEPIECE **it;
    if (vec) {
        for (it = vec->data; it != (M783_ROPEPIECE **)vec->data + vec->size;) {
            M783_ROPEPIECE *piece = *it++;
            M783_PieceDelete(piece);
        }
        vec->size = 0;
        if (vec && vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_3668 */
M783_VECTOR *fn_1_CA1C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_36FC */
M783_VECTOR *fn_1_CAB0(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_3668 */
M783_VECTOR *fn_1_CB3C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_36FC */
M783_VECTOR *fn_1_CBD0(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m702DLL/game:fn_1_8B74 */
M783_VECTOR *fn_1_CC5C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_D4C0(vec, 0);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/lib:fn_1_14A94 */
M783_VECTOR *fn_1_CCBC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_D4C0(vec, 0);
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* vector<M783_ROPEPIECE *>::erase (declared with char ** for the library's use) */
char **fn_1_CD14(M783_VECTOR *vec, char **pos)
{
    char **end = (char **)vec->data + vec->size;
    if (end - pos - 1) {
        char **dst = pos;
        char **src = pos + 1;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size--;
    return pos;
}

/* vector<M783_BODY>::insert(pos, num, value): bodies are copy-constructed and destroyed one
   by one, since each one sits on the body list. */
void fn_1_CDA4(M783_VECTOR *vec, M783_BODY *pos, u32 num, M783_BODY *value)
{
    const u32 maxNum = 0x5D1745D;
    M783_BODY *end;
    M783_BODY *dst;
    M783_BODY *src;
    M783_BODY *v;
    u32 after;
    if (num == 0) {
        return;
    }
    if (num > maxNum || vec->size > maxNum - num) {
        fprintf(M783_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    if (vec->size + num <= vec->cap) {
        end = (M783_BODY *)vec->data + vec->size;
        after = end - pos;
        v = value;
        if (num > after) {
            dst = end;
            for (; num > after; num--) {
                fn_1_4E90(dst, value);
                dst++;
                vec->size++;
            }
            for (src = pos; src < end; src++) {
                fn_1_4E90(dst, src);
                dst++;
                vec->size++;
            }
        }
        else {
            dst = end;
            for (src = end - num; src < end; src++) {
                fn_1_4E90(dst, src);
                dst++;
                vec->size++;
            }
            if (end - (after - num) <= v && v < end) {
                v += num;
            }
            dst = end;
            src = pos + (after - num);
            while (src > pos) {
                *--dst = *--src;
            }
        }
        for (dst = pos; num != 0; num--) {
            *dst++ = *v;
        }
    }
    else {
        M783_VECTOR tmp;
        u32 newCap;
        u32 need = vec->size + num;
        M783_BODY *out;
        newCap = vec->cap ? vec->cap : 1;
        while (need > newCap) {
            if (newCap < maxNum / 2) {
                newCap *= 2;
            }
            else {
                newCap = maxNum;
            }
        }
        tmp.data = fn_1_14A8C(newCap * sizeof(M783_BODY));
        if (tmp.data == NULL) {
            fprintf(M783_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        tmp.cap = newCap;
        tmp.size = 0;
        out = tmp.data;
        end = (M783_BODY *)vec->data + vec->size;
        for (src = vec->data; src < pos; src++) {
            fn_1_4E90(out++, src);
            tmp.size++;
        }
        for (; num != 0; num--) {
            fn_1_4E90(out++, value);
            tmp.size++;
        }
        for (src = pos; src < end; src++) {
            fn_1_4E90(out++, src);
            tmp.size++;
        }
        {
            M783_VECTOR old = *vec;
            *vec = tmp;
            tmp = old;
        }
        fn_1_D54C(&tmp);
        if (tmp.data) {
            fn_1_14B8C(tmp.data);
        }
    }
}

/* vector<HuVecF>(num, value) */
void fn_1_D380(M783_VECTOR *vec, u32 num, HuVecF *value)
{
    HuVecF *it;
    HuVecF *end;
    if (num == 0) {
        return;
    }
    if (num > 0x15555555) {
        fprintf(M783_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_14A8C(num * sizeof(HuVecF));
    if (vec->data == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (HuVecF *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        *it = *value;
        vec->size++;
    }
}

/* from m702DLL/lib:fn_1_13518 */
void *fn_1_D4C0(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_D54C(vec);
        if (vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* vector<M783_BODY>::clear */
void fn_1_D54C(M783_VECTOR *vec)
{
    M783_BODY *begin = vec->data;
    M783_BODY *it = begin + vec->size;
    while (it > begin) {
        it--;
        fn_1_4F7C(it, -1);
    }
    vec->size = 0;
}

s32 lbl_1_bss_108;
s32 lbl_1_bss_10C;
float lbl_1_bss_110;
float lbl_1_bss_114;

/* Static init of file 6. */
void fn_1_D5B8(void)
{
    lbl_1_bss_108 = fn_1_1B4C(5);
    lbl_1_bss_10C = fn_1_1B44(30);
    lbl_1_bss_110 = 40.0f;
    lbl_1_bss_114 = 0.27240694f;
}

/* from m702DLL/game:fn_1_2940 */
float fn_1_D62C(float speed)
{
    float perSec = 100.0f * speed;
    return (1.0 / 60.0) * perSec;
}

/* ---- File 7 (0xD66C-0xDE5C): the lamps along the course ---- */

M783_MODEL *fn_1_DA54(M783_MODEL *flame, HuVecF *pos);
M783_MODEL *fn_1_DB20(M783_MODEL *flame, s16 del);
void fn_1_DB88(M783_MODEL *flame);
void fn_1_D840(M783_LIGHTS *lights);

char *lbl_1_data_498[12] = {
    "akari_L1", "akari_L2", "akari_L3", "akari_L4", "akari_R1", "akari_R2",
    "akari_R3", "akari_R4", "akari_L5", "akari_L7", "akari_L9", "akari_L10",
};
M783_PTMF lbl_1_data_4C8 = { 0, -1, fn_1_DB88 };
char *lbl_1_data_500[6] = { "eyes", "core2", "homura1", "homura3", "homura5", "homura7" };

M783_LIGHTS *fn_1_D66C(M783_LIGHTS *lights)
{
    fn_1_21CE8(&lights->model, MP7_DATANUM(0xA10007));
    lights->flames.cap = 0;
    lights->flames.size = 0;
    lights->flames.data = NULL;
    fn_1_22560(&lights->model, 0xF);
    fn_1_22528(&lights->model, 1);
    fn_1_22194(&lights->model, 0x4000);
    fn_1_22194(&lights->model, 0x400000);
    fn_1_22194(&lights->model, 0x40000001);
    fn_1_2366C(&lights->model);
    fn_1_D840(lights);
    return lights;
}

M783_LIGHTS *fn_1_D734(M783_LIGHTS *lights, s16 del)
{
    M783_MODEL **it;
    if (lights) {
        if (&lights->flames) {
            for (it = lights->flames.data; it != (M783_MODEL **)lights->flames.data + lights->flames.size;) {
                fn_1_DB20(*it++, 1);
            }
            lights->flames.size = 0;
            if (&lights->flames && &lights->flames && &lights->flames && M783_VecData(&lights->flames)) {
                M783_VecFree(&lights->flames);
            }
        }
        if (lights && lights) {
            fn_1_2214C(&lights->model, -1);
        }
        if (del > 0) {
            fn_1_14B8C(lights);
        }
    }
    return lights;
}

/* One flame at each lamp post of the lamp model. */
void fn_1_D840(M783_LIGHTS *lights)
{
    M783_MODEL **it;
    M783_MODEL *flame;
    HuVecF pos;
    s32 i;
    fn_1_3E90(&lights->flames, 12);
    for (it = lights->flames.data; it != (M783_MODEL **)lights->flames.data + lights->flames.size;) {
        fn_1_DB20(*it++, 1);
    }
    lights->flames.size = 0;
    for (i = 0; i < 12; i++) {
        fn_1_22FF8(&lights->model, lbl_1_data_498[i], &pos);
        flame = fn_1_14A8C(sizeof(M783_MODEL));
        if (flame) {
            flame = fn_1_DA54(flame, &pos);
        }
        M783_VectorInsert(&lights->flames, (void **)lights->flames.data + lights->flames.size, 1, &flame, sizeof(void *), 0x1FFFFFFF);
    }
}

void fn_1_D94C(M783_LIGHTS *lights)
{
    M783_PTMF update = lbl_1_data_4C8;
    M783_MODEL **it;
    M783_MODEL **end = (M783_MODEL **)lights->flames.data + lights->flames.size;
    for (it = lights->flames.data; it != end; it++) {
        M783_CALLPTMF1(update, *it);
    }
}

/* A flame at pos, turned at random, with the lamp's own parts hidden. */
M783_MODEL *fn_1_DA54(M783_MODEL *flame, HuVecF *pos)
{
    char **it;
    fn_1_21CE8(flame, MP7_DATANUM(0xA10008));
    fn_1_22560(flame, 0);
    fn_1_22528(flame, 1);
    fn_1_22194(flame, 0x40000001);
    fn_1_222B4(flame, pos);
    fn_1_223D4(flame, fn_1_25868(360.0f));
    for (it = lbl_1_data_500; it != lbl_1_data_500 + 6; it++) {
        fn_1_22E10(flame, *it);
    }
    return flame;
}

M783_MODEL *fn_1_DB20(M783_MODEL *flame, s16 del)
{
    if (flame) {
        if (flame && flame) {
            fn_1_2214C(flame, -1);
        }
        if (del > 0) {
            fn_1_14B8C(flame);
        }
    }
    return flame;
}

/* Shows the flame only to the cameras that can see it. */
void fn_1_DB88(M783_MODEL *flame)
{
    float radius = 50.0f;
    HuVecF pos;
    fn_1_222FC(flame, &pos);
    fn_1_22560(flame, fn_1_288(&pos, radius));
}

/* vector<M783_MODEL *> destructor that also deletes the flames. */
M783_VECTOR *fn_1_DBF0(M783_VECTOR *vec, s16 del)
{
    M783_MODEL **it;
    if (vec) {
        for (it = vec->data; it != (M783_MODEL **)vec->data + vec->size;) {
            fn_1_DB20(*it++, 1);
        }
        vec->size = 0;
        if (vec && vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_3668 */
M783_VECTOR *fn_1_DCC8(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* from m701DLL/game:fn_1_36FC */
M783_VECTOR *fn_1_DD5C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M783_VecData(vec)) {
            M783_VecFree(vec);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

s32 lbl_1_bss_128;
s32 lbl_1_bss_12C;
float lbl_1_bss_130;
float lbl_1_bss_134;

/* Static init of file 7. */
void fn_1_DDE8(void)
{
    lbl_1_bss_128 = fn_1_1B4C(5);
    lbl_1_bss_12C = fn_1_1B44(30);
    lbl_1_bss_130 = 40.0f;
    lbl_1_bss_134 = 0.27240694f;
}

/* ---- File 8 (0xDE5C-0xE4AC): the creatures that peek out of the walls ---- */


M783_PEEKER *fn_1_DEEC(M783_PEEKER *peeker, u32 dataNum, char *objName);
M783_PEEKER *fn_1_DF68(M783_PEEKER *peeker, s16 del);
void fn_1_DFF0(M783_PEEKER *peeker);
void fn_1_E028(M783_PEEKER *peeker);
void fn_1_E0F0(M783_PEEKER *peeker);
void fn_1_E158(M783_PEEKER *peeker);
void fn_1_E1C4(M783_PEEKER *peeker);
void fn_1_E34C(M783_PEEKER *peeker);

const M783_PEEKERDEF lbl_1_rodata_5F8[4] = {
    { MP7_DATANUM(0xA10009), "body" },
    { MP7_DATANUM(0xA1000A), "body1" },
    { MP7_DATANUM(0xA1000B), "body2" },
    { MP7_DATANUM(0xA1000C), "body3" },
};
M783_PTMF lbl_1_data_588 = { 0, -1, fn_1_E0F0 };
M783_PTMF lbl_1_data_594 = { 0, -1, fn_1_E158 };
M783_PTMF lbl_1_data_5A0 = { 0, -1, fn_1_E34C };
void *lbl_1_data_5AC[5] = { NULL, NULL, fn_1_DF68, fn_1_DFF0, NULL };
u8 lbl_1_bss_148; /* a creature is showing */

/* Hides the creature and waits a random time before it tries again. */
static inline void M783_PeekerReset(M783_PEEKER *peeker)
{
    peeker->wait = fn_1_257E4((s32)fn_1_2F70(0.5)) + 1;
    fn_1_23048(&peeker->model, 0.0f);
    fn_1_2366C(&peeker->model);
    fn_1_22194(&peeker->model, 0x40000002);
    fn_1_22194(&peeker->model, 1);
    peeker->state = lbl_1_data_588;
}

void fn_1_DE5C(void)
{
    s32 i;
    M783_PEEKER *peeker;
    for (i = 0; i < 4; i++) {
        const M783_PEEKERDEF *def = &lbl_1_rodata_5F8[i];
        peeker = fn_1_14A8C(sizeof(M783_PEEKER));
        if (peeker) {
            peeker = fn_1_DEEC(peeker, def->dataNum, def->objName);
        }
    }
    lbl_1_bss_148 = FALSE;
}

M783_PEEKER *fn_1_DEEC(M783_PEEKER *peeker, u32 dataNum, char *objName)
{
    fn_1_1E018(&peeker->listener, 6);
    fn_1_21CE8(&peeker->model, dataNum);
    peeker->listener.vtbl = lbl_1_data_5AC;
    peeker->objName = objName;
    peeker->wait = 0;
    fn_1_22528(&peeker->model, 1);
    fn_1_E028(peeker);
    return peeker;
}

M783_PEEKER *fn_1_DF68(M783_PEEKER *peeker, s16 del)
{
    if (peeker) {
        peeker->listener.vtbl = lbl_1_data_5AC;
        if (&peeker->model && &peeker->model) {
            fn_1_2214C(&peeker->model, -1);
        }
        fn_1_1E0F4(&peeker->listener, 0);
        if (del > 0) {
            fn_1_14B8C(peeker);
        }
    }
    return peeker;
}

void fn_1_DFF0(M783_PEEKER *peeker)
{
    M783_CALLPTMF1(peeker->state, peeker);
}

void fn_1_E028(M783_PEEKER *peeker)
{
    M783_PeekerReset(peeker);
}

/* Waits until no other creature shows. */
void fn_1_E0F0(M783_PEEKER *peeker)
{
    if (!lbl_1_bss_148) {
        lbl_1_bss_148 = TRUE;
        peeker->state = lbl_1_data_594;
    }
}

/* Counts down, then tries to show. */
void fn_1_E158(M783_PEEKER *peeker)
{
    BOOL ready = FALSE;
    if (peeker->wait > 0 && --peeker->wait == 0) {
        ready = TRUE;
    }
    if ((u8)ready) {
        fn_1_E1C4(peeker);
    }
}

/* Shows the creature to one random camera that can see it, or gives up. */
void fn_1_E1C4(M783_PEEKER *peeker)
{
    HuVecF pos;
    u16 cams;
    u16 pick;
    u16 camBit;
    fn_1_22FF8(&peeker->model, peeker->objName, &pos);
    cams = fn_1_288(&pos, 150.0f);
    pick = 1 << fn_1_257E4(4);
    camBit = cams & pick;
    if (camBit == 0) {
        lbl_1_bss_148 = FALSE;
        M783_PeekerReset(peeker);
    }
    else {
        fn_1_22560(&peeker->model, camBit);
        fn_1_221CC(&peeker->model, 0x40000002);
        fn_1_221CC(&peeker->model, 1);
        peeker->state = lbl_1_data_5A0;
    }
}

/* Hides again once its motion has played. */
void fn_1_E34C(M783_PEEKER *peeker)
{
    if (fn_1_23498(&peeker->model)) {
        lbl_1_bss_148 = FALSE;
        M783_PeekerReset(peeker);
    }
}

s32 lbl_1_bss_138;
s32 lbl_1_bss_13C;
float lbl_1_bss_140;
float lbl_1_bss_144;

/* Static init of file 8. */
void fn_1_E438(void)
{
    lbl_1_bss_138 = fn_1_1B4C(5);
    lbl_1_bss_13C = fn_1_1B44(30);
    lbl_1_bss_140 = 40.0f;
    lbl_1_bss_144 = 0.27240694f;
}

/* ---- File 9 (0xE4AC-0xF3B8): player order by group ---- */


void fn_1_E8B0(s32 *first, s32 *last);
void fn_1_EB14(s32 *a, s32 *b, s32 *c);
s32 *fn_1_EC04(s32 *first, s32 *last, M783_PIVOT *pred);
s32 *fn_1_EF30(s32 *first, s32 *last, M783_PIVOT *pred);
void fn_1_F318(s32 *first, s32 *last);

s32 lbl_1_bss_150;
u8 lbl_1_bss_154;

static inline void M783_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_E8B0(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* from m777DLL/game:fn_1_9330 */
/* The first num player slots, ordered by their group. */
void fn_1_E4AC(s32 *order, s32 num)
{
    M783_GroupOrder(order, num);
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_E560(s32 *out)
{
    s32 order[4];
    s32 i;

    M783_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_E63C(s32 *out)
{
    s32 order[4];
    s32 i;

    M783_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_E718(s32 *out)
{
    s32 order[4];
    s32 i;

    M783_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_9678 */
/* All eight player slots ordered by their group: which two rowers share each boat. */
void fn_1_E7F4(s32 *order)
{
    M783_GroupOrder(order, 8);
}

/* from m777DLL/game:fn_1_9734 */
/* Quicksort with a jittered median of three; short runs go to a selection sort. */
void fn_1_E8B0(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M783_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_F318(first, last);
            return;
        }
        if (!lbl_1_bss_154) {
            lbl_1_bss_150 = -4;
            lbl_1_bss_154 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_150 % 5);
        if (++lbl_1_bss_150 >= 5) {
            lbl_1_bss_150 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_150 % 5);
        if (++lbl_1_bss_150 >= 5) {
            lbl_1_bss_150 = -4;
        }
        c = last - 1;
        fn_1_EB14(a, b, c);
        pred.pivot = c;
        mid = fn_1_EC04(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_EF30(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_E8B0(first, mid);
            first = mid;
        }
        else {
            fn_1_E8B0(mid, last);
            last = mid;
        }
    }
}

/* from m777DLL/game:fn_1_9998 */
/* Puts the median of *a, *b and *c into *c. */
void fn_1_EB14(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* from m777DLL/game:fn_1_9A88 */
/* partition(first, last, x < pivot) */
s32 *fn_1_EC04(s32 *first, s32 *last, M783_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M783_LESS(*first, pred);
    last--;
    outLast = !M783_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M783_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M783_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M783_LESS(*i, pred)) {
            i++;
        }
        while (!M783_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m777DLL/game:fn_1_9DB4 */
/* partition(first, last, !(pivot < x)) */
s32 *fn_1_EF30(s32 *first, s32 *last, M783_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M783_NOTGREATER(*first, pred);
    last--;
    outLast = !M783_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M783_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M783_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M783_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M783_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m777DLL/game:fn_1_A19C */
/* Selection sort. */
void fn_1_F318(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}

/* Heap size for the game (read by the library's setup). */
const s32 lbl_1_rodata_1B0 = 2 * 0x20000;

