#include "REL/m777DLL.h"
void __construct_array(void *block, void (*ctor)(void *), void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
#include "REL/m777DLL_vec.h"

#define M777_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M777_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M777_SETSTATE(obj, lbl)      \
    {                                \
        M777_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

static inline void *M777_VecData(M777_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M777_VecFree(M777_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_E7E0(data);
}

typedef struct M777_BOAT_s M777_BOAT;
typedef struct M777_SPLASHES_s M777_SPLASHES;
typedef struct M777_WATER_s M777_WATER;

/* A value that wraps around within [min, max). */
typedef struct M777_WRAP_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M777_WRAP;

/* An eased value: num frames from from to to. */
typedef struct M777_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M777_EASE;

/* The flag model with its motions; maxTime at 0x10. */
typedef struct M777_FLAG_s {
    M777_MOTMODEL mm; /* 0x00 */
    float maxTime; /* 0x10 */
} M777_FLAG;

/* The camera director (lbl_1_bss_20). */
typedef struct M777_CAMDIR_s {
    M777_LISTENER listener; /* 0x00 */
    M777_EVRECV recv; /* 0x10 */
    M777_CAMERA cam; /* 0x14 */
    M777_PTMF state; /* 0x38 */
    M777_CAMQUAT pose0; /* 0x44 */
    M777_CAMQUAT pose1; /* 0x60 */
    M777_EASE ease; /* 0x7C */
    M777_DEBUGCAM dbg; /* 0x90 */
} M777_CAMDIR;

typedef u8 (*M777_LESSFN)(void *a, void *b);

/* A rowing input source (vtbl: dtor, reset, get). */
typedef struct M777_INPUT_s {
    void **vtbl; /* 0x00 */
    void *player; /* 0x04 */
    struct M777_BOAT_s *boat; /* 0x08 */
} M777_INPUT;

/* A human player's stick: two players share one pad, the lower player number on the
   main stick and the other on the C stick. */
typedef struct M777_PADINPUT_s {
    M777_INPUT base; /* 0x00 */
    u8 mainStick; /* 0x0C */
    s32 padNo; /* 0x10 */
} M777_PADINPUT;

/* A computer player's rowing. */
typedef struct M777_COMINPUT_s {
    M777_INPUT base; /* 0x00 */
    s32 level; /* 0x0C: row of lbl_1_rodata_FC */
    float lastTime; /* 0x10 */
    s32 strokes; /* 0x14 */
    s32 wait; /* 0x18 */
    float startPos; /* 0x1C */
    s32 frames; /* 0x20 */
} M777_COMINPUT;

/* Computer rowing per level: rest length range, strokes before a rest, target time. */
typedef struct M777_COMLEVEL_s {
    float restMin; /* 0x00 */
    float restMax; /* 0x04 */
    s32 strokes; /* 0x08 */
    s32 sec; /* 0x0C */
} M777_COMLEVEL;

/* A splash drop: drifts sideways and fades. */
typedef struct M777_DROP_s {
    HuVecF pos; /* 0x00 */
    float vel; /* 0x0C */
    float life; /* 0x10 */
    float decay; /* 0x14 */
} M777_DROP;

/* The splashes (lbl_1_bss_54): a model hook drawing the splash drops. */
struct M777_SPLASHES_s {
    M777_LISTENER listener; /* 0x00 */
    M777_HOOKOBJ hook; /* 0x10 */
    M777_VECTOR drops; /* 0x18: M777_DROP */
};


/* Holds the minigame's textures while it exists (lbl_1_bss_5C). */
typedef struct M777_TEXHOLD_s {
    u32 unused; /* 0x00 */
} M777_TEXHOLD;

/* The game's systems: event broadcaster owner, object manager, timer and textures. */
typedef struct M777_GAMESYS_s {
    void *owner; /* 0x00 */
    M777_GOBJMAN objMan; /* 0x04 */
    s32 time; /* 0x34 */
    M777_TIMER timer; /* 0x38 */
    M777_TEXHOLD tex; /* 0x3C */
    s32 unk40; /* 0x40 */
    u8 unk44; /* 0x44 */
} M777_GAMESYS;

/* The minigame (vtbl: lbl_1_data_128). */
typedef struct M777_GAME_s {
    M777_MGCORE core; /* 0x000 */
    M777_THREAD thread; /* 0x030 */
    M777_EVRECV recv; /* 0x368 */
    M777_GAMESYS *sys; /* 0x36C */
} M777_GAME;

/* The stage (lbl_1_bss_58): eleven models and the scrolling water. */
typedef struct M777_STAGE_s {
    M777_LISTENER listener; /* 0x00 */
    M777_EVRECV recv; /* 0x10 */
    M777_MODEL models[11]; /* 0x14 */
    float scroll; /* 0x2C: rotation of the water models */
} M777_STAGE;

/* A rower: the player's character and the flag model behind them. */
typedef struct M777_ROWER_s {
    M777_PLAYER player; /* 0x00 */
    M777_FLAG flag; /* 0x18 */
    M777_WRAP wave; /* 0x2C: the stroke's phase, wrapping in [0, 1) */
    s32 waveTime; /* 0x3C */
} M777_ROWER;

/* Two object names, copied as one. */
typedef struct M777_NAMES2_s {
    char *n[2];
} M777_NAMES2;

/* A boat: two rowers from one team, their inputs and two tagged points for the camera. */
struct M777_BOAT_s {
    M777_LISTENER listener; /* 0x00 */
    M777_PTMF state; /* 0x10 */
    M777_ROWER *rowers[2]; /* 0x1C */
    M777_MODEL *model; /* 0x24 */
    u8 finished : 1; /* 0x28 */
    HuVecF pos; /* 0x2C: x is the distance along the course */
    float speed; /* 0x38 */
    M777_TAGPT tags[2]; /* 0x3C */
    float unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    M777_INPUT *inputs[2]; /* 0x7C */
};

/* The race manager: receives the game's events (vtbl lbl_1_data_260). */
typedef struct M777_RACE_s {
    M777_EVRECV recv; /* 0x00 */
    M777_LISTENER listener; /* 0x04 */
} M777_RACE;

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M777_PIVOT_s {
    u8 op;
    s32 *pivot;
} M777_PIVOT;


/* The water surface (lbl_1_bss_50): a copy of the screen and a ripple texture. */
struct M777_WATER_s {
    M777_LISTENER listener; /* 0x00 */
    M777_HOOKOBJ hook; /* 0x10 */
    GXTexObj screenTex; /* 0x18 */
    GXTexObj rippleTex; /* 0x38 */
    M777_VECTOR screenBuf; /* 0x58 */
    M777_VECTOR rippleBuf; /* 0x64 */
    Mtx mtx[4]; /* 0x70 */
    float scrollX; /* 0x130 */
    float scrollY; /* 0x134 */
};

/* Prototypes of this file's functions. */
M777_MODEL *fn_1_0(M777_MODEL *model, s32 no);
M777_MODEL *fn_1_64(M777_MODEL *model, s16 del);
M777_MODEL *fn_1_C4(M777_MODEL *model, s16 del);
M777_FLAG *fn_1_12C(M777_FLAG *flag);
M777_FLAG *fn_1_1A8(M777_FLAG *flag, s16 del);
void fn_1_200(M777_FLAG *flag);
void fn_1_270(M777_FLAG *flag, float time);
double fn_1_2CC(double sec);
void fn_1_2E0(void);
s32 fn_1_354(s32 min);
s32 fn_1_380(s32 sec);
M777_CAMDIR *fn_1_388(M777_CAMDIR *dir);
M777_CAMDIR *fn_1_524(M777_CAMDIR *dir, s16 del);
HuVecF *fn_1_5BC(M777_CAMDIR *dir, HuVecF *out);
void fn_1_5DC(M777_CAMDIR *dir);
void fn_1_630(M777_CAMDIR *dir, M777_EVMSG *msg);
void fn_1_6A0(M777_CAMDIR *dir);
void fn_1_6A4(M777_CAMDIR *dir);
void fn_1_734(M777_CAMDIR *dir);
void fn_1_7E4(M777_CAMDIR *dir);
void fn_1_83C(M777_CAMDIR *dir);
void fn_1_8D4(M777_CAMDIR *dir);
void fn_1_984(M777_CAMDIR *dir);
BOOL fn_1_9F8(M777_TAGPT *a, M777_TAGPT *b);
void fn_1_A10(M777_CAMDIR *dir, const M777_CAMQUAT *base, M777_CAMQUAT *out, float alignX);
M777_VECTOR *fn_1_C30(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_CC4(M777_VECTOR *vec, s16 del);
void fn_1_D50(M777_CAMDIR *dir, const M777_CAMQUAT *target, float sec);
u8 fn_1_E00(M777_CAMDIR *dir);
void *fn_1_EF8(void *obj, s16 del);
M777_VECTOR *fn_1_F54(M777_VECTOR *vec, s16 del);
float fn_1_FD8(M777_EASE *ease);
void fn_1_10B8(M777_EASE *ease, float to, s32 num);
void fn_1_10FC(M777_EASE *ease, float from, float to, s32 num);
double fn_1_1130(double x);
float fn_1_1144(float sec);
void fn_1_1168(void **first, void **last, M777_LESSFN comp);
void fn_1_1548(void **a, void **b, void **c, M777_LESSFN comp);
void fn_1_1668(void **first, void **last, M777_LESSFN comp);
void fn_1_1724(void);
M777_PADINPUT *fn_1_1798(M777_PADINPUT *in, s32 *player, s32 *partner, M777_BOAT *boat);
M777_PADINPUT *fn_1_183C(M777_PADINPUT *in, s16 del);
float fn_1_18A8(M777_PADINPUT *in);
M777_COMINPUT *fn_1_1994(M777_COMINPUT *in, M777_PLAYER *player, M777_PLAYER *partner, M777_BOAT *boat);
M777_COMINPUT *fn_1_1A5C(M777_COMINPUT *in, s16 del);
void fn_1_1AC8(M777_COMINPUT *in);
float fn_1_1B00(M777_COMINPUT *in);
M777_INPUT *fn_1_1DCC(M777_INPUT *in, s16 del);
void fn_1_1E24(M777_INPUT *in);
void fn_1_1E28(void);
M777_DROP *fn_1_1E98(M777_DROP *drop, HuVecF *pos, float vel);
BOOL fn_1_1F3C(M777_DROP *drop);
M777_SPLASHES *fn_1_2038(M777_SPLASHES *sp);
M777_SPLASHES *fn_1_20F8(M777_SPLASHES *sp, s16 del);
BOOL fn_1_2254(HuVecF *pos, float vel);
void fn_1_2378(M777_SPLASHES *sp);
void fn_1_24E0(M777_SPLASHES *sp, Mtx *mtx);
void fn_1_28C8(M777_DROP *drop);
M777_VECTOR *fn_1_2AD4(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_2BA8(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_2C3C(M777_VECTOR *vec, s16 del);
char **fn_1_2CC8(M777_VECTOR *vec, char **pos);
void fn_1_2D58(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_3110(void);
M777_SPLASHES *fn_1_3184(M777_SPLASHES *sp, s16 del);
void *fn_1_3204(void *obj, s16 del);
M777_TEXHOLD *fn_1_32AC(M777_TEXHOLD *tex);
M777_TEXHOLD *fn_1_32F8(M777_TEXHOLD *tex, s16 del);
void fn_1_3360(M777_TEXHOLD *tex);
void fn_1_33A4(M777_TEXHOLD *tex);
void fn_1_3410(M777_TEXHOLD *tex);
void fn_1_3454(M777_TEXHOLD *tex);
M777_TEXHOLD *fn_1_3474(M777_TEXHOLD *tex, s16 del);
M777_GAME *fn_1_34D0(M777_GAME *game);
M777_GAME *fn_1_3600(M777_GAME *game, s16 del);
void fn_1_36F4(M777_GAME *game);
void fn_1_3788(M777_GAME *game);
void fn_1_37C0(M777_GAME *game);
void fn_1_37C4(M777_GAME *game, M777_EVMSG *msg);
void fn_1_3854(M777_GAME *game);
u8 fn_1_39E8(M777_GAME *game);
void fn_1_3A74(M777_GAME *game);
M777_GAMESYS **fn_1_3AE4(M777_GAMESYS **ptr, s16 del);
void fn_1_3B7C(void);
void fn_1_3CD4(void);
M777_STAGE *fn_1_3D54(M777_STAGE *stage);
M777_STAGE *fn_1_415C(M777_STAGE *stage, s16 del);
void fn_1_4380(M777_STAGE *stage);
void fn_1_43A8(M777_STAGE *stage, M777_EVMSG *msg);
void fn_1_43F8(M777_STAGE *stage);
void *fn_1_4500(void *obj, s16 del);
double fn_1_455C(double x);
void fn_1_4570(void);
M777_ROWER *fn_1_45F4(M777_ROWER *rower, s32 playerNo);
M777_ROWER *fn_1_46DC(M777_ROWER *rower, s16 del);
void fn_1_4740(M777_ROWER *rower, Mtx mtx);
float fn_1_47E4(M777_ROWER *rower, float in);
void fn_1_4F3C(M777_ROWER *rower);
void fn_1_507C(void);
M777_BOAT *fn_1_5340(M777_BOAT *boat, s32 no, s32 *players, HuVecF *pos);
M777_BOAT *fn_1_575C(M777_BOAT *boat, s16 del);
void fn_1_5820(M777_BOAT *boat);
void fn_1_586C(M777_PTMF *ptmf);
void fn_1_597C(M777_BOAT *boat);
void fn_1_59E4(M777_BOAT *boat);
void fn_1_5A84(M777_BOAT *boat);
void fn_1_5BD8(M777_BOAT *boat);
void fn_1_6194(void);
BOOL fn_1_61B8(M777_BOAT *a, M777_BOAT *b);
void fn_1_61D0(void);
void fn_1_6314(void);
M777_VECTOR *fn_1_6544(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_65D8(M777_VECTOR *vec, s16 del);
void fn_1_6664(M777_BOAT *boat);
void fn_1_6720(M777_BOAT *boat);
void fn_1_6890(M777_BOAT *boat);
void fn_1_696C(M777_BOAT *boat);
M777_RACE *fn_1_6970(M777_RACE *race, s16 del);
void fn_1_69F0(M777_RACE *race, M777_EVMSG *msg);
void fn_1_6EB0(M777_RACE *race);
M777_INPUT **fn_1_6EB4(M777_INPUT **ptr, s16 del);
M777_INPUT **fn_1_6F30(M777_INPUT **ptr);
M777_TAGPT *fn_1_6F5C(M777_TAGPT *pt);
M777_MODEL **fn_1_6F88(M777_MODEL **ptr, s16 del);
M777_ROWER **fn_1_6FE0(M777_ROWER **ptr, s16 del);
M777_ROWER **fn_1_7060(M777_ROWER **ptr);
void fn_1_708C(M777_INPUT **ptr, M777_INPUT *in);
void fn_1_7094(M777_ROWER **ptr, M777_ROWER *rower);
void fn_1_709C(M777_VECTOR *vec, s32 num, void *value);
M777_WRAP *fn_1_7194(M777_WRAP *w, float a, float b, float value);
void fn_1_7284(M777_WRAP *w, float value);
void fn_1_72C0(M777_WRAP *w, float delta);
BOOL fn_1_7304(M777_WRAP *w, float value);
float fn_1_734C(M777_WRAP *w, float value);
float fn_1_7478(M777_WRAP *w, float x);
float fn_1_7514(M777_WRAP *w);
float fn_1_751C(M777_WRAP *w, float a, float b);
float fn_1_7734(float x);
void fn_1_7754(void);
M777_VECTOR *fn_1_778C(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_7820(M777_VECTOR *vec, s16 del);
void fn_1_78BC(void **first, void **last, M777_LESSFN comp);
void fn_1_7C9C(void **a, void **b, void **c, M777_LESSFN comp);
void fn_1_7DBC(void **first, void **last, M777_LESSFN comp);
void fn_1_7E78(void);
M777_WATER *fn_1_80D8(M777_WATER *water);
M777_VECTOR *fn_1_8298(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_832C(M777_VECTOR *vec, s16 del);
M777_WATER *fn_1_83B8(M777_WATER *water, s16 del);
void fn_1_8508(HuVecF *pos, float *far);
void fn_1_8578(M777_WATER *water);
void fn_1_8838(M777_WATER *water);
void fn_1_88B8(M777_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx);
void fn_1_8970(M777_WATER *water, s32 texMap, s32 texMtx);
void fn_1_89BC(M777_WATER *water, s32 texMap, s32 texMtx);
void fn_1_8A14(M777_WATER *water, s32 stage, s32 texMap, s32 texCoord);
void fn_1_8A64(M777_WATER *water, Mtx *view);
void fn_1_9020(M777_WATER *water);
M777_VECTOR *fn_1_90A8(M777_VECTOR *vec, s16 del);
void fn_1_912C(M777_VECTOR *vec, u32 num, void *value);
void fn_1_9224(void);
void *fn_1_92C4(void *obj, s16 del);
void fn_1_9330(s32 *order, s32 num);
void fn_1_93E4(s32 *out);
void fn_1_94C0(s32 *out);
void fn_1_959C(s32 *out);
void fn_1_9678(s32 *order);
void fn_1_9734(s32 *first, s32 *last);
void fn_1_9998(s32 *a, s32 *b, s32 *c);
s32 *fn_1_9A88(s32 *first, s32 *last, M777_PIVOT *pred);
s32 *fn_1_9DB4(s32 *first, s32 *last, M777_PIVOT *pred);
void fn_1_A19C(s32 *first, s32 *last);
/* This file's globals. */
extern const u32 lbl_1_rodata_10[];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern float lbl_1_bss_8;
extern float lbl_1_bss_C;
extern M777_CAMDIR * lbl_1_bss_20;
extern float lbl_1_bss_18;
extern M777_PTMF lbl_1_data_0;
extern M777_PTMF lbl_1_data_C;
extern M777_PTMF lbl_1_data_18;
extern M777_PTMF lbl_1_data_24;
extern M777_PTMF lbl_1_data_30;
extern void * lbl_1_data_3C[];
extern const M777_CAMQUAT lbl_1_rodata_40[];
extern s32 lbl_1_bss_28;
extern s8 lbl_1_bss_2C;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern float lbl_1_bss_1C;
extern void * lbl_1_data_60[];
extern void * lbl_1_data_74[];
extern void * lbl_1_data_88[];
extern const M777_COMLEVEL lbl_1_rodata_FC[];
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern float lbl_1_bss_38;
extern float lbl_1_bss_3C;
extern M777_PTMF lbl_1_data_A0;
extern const float lbl_1_rodata_1B0[][3];
extern const GXVtxDescList lbl_1_rodata_1C8[];
extern const GXVtxAttrFmtList lbl_1_rodata_1E8[];
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_44;
extern float lbl_1_bss_48;
extern float lbl_1_bss_4C;
extern void * lbl_1_data_AC[];
extern void * lbl_1_data_D0[];
extern M777_TEXHOLD * lbl_1_bss_5C;
extern const u32 lbl_1_rodata_258[];
extern void * lbl_1_data_128[];
extern s32 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern s32 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;
extern float lbl_1_bss_74;
extern float lbl_1_bss_78;
extern s32 lbl_1_bss_88;
extern s32 lbl_1_bss_8C;
extern s32 lbl_1_bss_90;
extern M777_STAGE * lbl_1_bss_58;
extern char lbl_1_data_168[];
extern void * lbl_1_data_174[];
extern const HuVecF lbl_1_rodata_2A8;
extern const HuVecF lbl_1_rodata_2B4;
extern s32 lbl_1_bss_98;
extern s32 lbl_1_bss_9C;
extern float lbl_1_bss_A0;
extern float lbl_1_bss_A4;
extern const u32 lbl_1_rodata_300[];
extern const HuVecF lbl_1_rodata_318;
extern char lbl_1_data_1F8[];
extern char lbl_1_data_1FE[];
extern const M777_NAMES2 lbl_1_rodata_390;
extern const HuVecF lbl_1_rodata_398[];
extern HuVecF lbl_1_data_198[];
extern HuVecF lbl_1_data_21C[];
extern u32 lbl_1_data_234;
extern s8 lbl_1_bss_130;
extern M777_PTMF lbl_1_data_1C8;
extern M777_PTMF lbl_1_data_1D4;
extern M777_PTMF lbl_1_data_1E0;
extern M777_PTMF lbl_1_data_1EC;
extern M777_PTMF lbl_1_data_204;
extern M777_PTMF lbl_1_data_210;
extern M777_PTMF lbl_1_data_238;
extern M777_PTMF lbl_1_data_244;
extern void * lbl_1_data_250[];
extern void * lbl_1_data_260[];
extern s32 lbl_1_bss_134;
extern s8 lbl_1_bss_138;
extern s32 lbl_1_bss_A8;
extern s32 lbl_1_bss_AC;
extern float lbl_1_bss_B0;
extern float lbl_1_bss_B4;
extern s32 lbl_1_bss_B8;
extern s32 lbl_1_bss_BC;
extern s32 lbl_1_bss_C0;
extern M777_DTORLINK lbl_1_bss_C4;
extern M777_VECTOR lbl_1_bss_D0;
extern s32 lbl_1_bss_DC;
extern M777_DTORLINK lbl_1_bss_E0;
extern M777_TAGPT lbl_1_bss_EC[];
extern float lbl_1_bss_124;
extern float lbl_1_bss_128;
extern float lbl_1_bss_12C;
extern u32 lbl_1_data_2D0;
extern s32 lbl_1_bss_140;
extern s32 lbl_1_bss_144;
extern float lbl_1_bss_148;
extern float lbl_1_bss_14C;
extern float lbl_1_bss_150;
extern float lbl_1_bss_154;
extern void * lbl_1_data_2D4[];
extern s32 lbl_1_bss_158;
extern s8 lbl_1_bss_15C;
extern const s32 lbl_1_rodata_290;

/* Functions used before their definition. */
#ifdef __MWERKS__
void fn_1_1158(void);
void fn_1_1160(void);
#else
void fn_1_1158(M777_EVRECV *recv, M777_EVMSG *msg);
M777_CAMDIR *fn_1_1160(M777_EVRECV *recv, s16 del);
#endif
double fn_1_3260(double x);
M777_SPLASHES *lbl_1_bss_54;
#ifdef __MWERKS__
void fn_1_3294(void);
void fn_1_329C(void);
void fn_1_32A4(void);
#else
M777_SPLASHES *fn_1_3294(M777_HOOKOBJ *hook, s16 del);
void fn_1_329C(M777_HOOKOBJ *hook, Mtx *mtx);
M777_SPLASHES *fn_1_32A4(M777_HOOKOBJ *hook, s16 del);
#endif
M777_WATER *lbl_1_bss_50;
#ifdef __MWERKS__
void fn_1_3C54(void);
void fn_1_3C5C(void);
void fn_1_3C64(void);
void fn_1_3C6C(void);
void fn_1_45E4(void);
void fn_1_45EC(void);
#else
void fn_1_3C54(M777_THREAD *th);
M777_GAME *fn_1_3C5C(M777_THREAD *th, s16 del);
void fn_1_3C64(M777_EVRECV *recv, M777_EVMSG *msg);
M777_GAME *fn_1_3C6C(M777_EVRECV *recv, s16 del);
void fn_1_45E4(M777_EVRECV *recv, M777_EVMSG *msg);
M777_STAGE *fn_1_45EC(M777_EVRECV *recv, s16 del);
#endif
#ifdef __MWERKS__
void fn_1_78AC(void);
void fn_1_78B4(void);
#else
void fn_1_78AC(M777_LISTENER *listener);
M777_RACE *fn_1_78B4(M777_LISTENER *listener, s16 del);
#endif
#ifdef __MWERKS__
void fn_1_9320(void);
void fn_1_9328(void);
#else
void fn_1_9320(M777_HOOKOBJ *hook, Mtx *view);
M777_WATER *fn_1_9328(M777_HOOKOBJ *hook, s16 del);
#endif

/* ==== the stage models and global timings ==== */

/* Model data numbers of the four stage pieces. */
const u32 lbl_1_rodata_10[4] = { MP7_DATANUM(0x9B000B), MP7_DATANUM(0x9B000C), MP7_DATANUM(0x9B000D), MP7_DATANUM(0x9B000E) };

M777_MODEL *fn_1_0(M777_MODEL *model, s32 no)
{
    fn_1_1CC48(model, lbl_1_rodata_10[no]);
    fn_1_1D488(model, 1);
    fn_1_1DB4C(model);
    return model;
}

M777_MODEL *fn_1_64(M777_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1D0AC(model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(model);
        }
    }
    return model;
}

M777_MODEL *fn_1_C4(M777_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            if (model) {
                fn_1_1D0AC(model, -1);
            }
        }
        if (del > 0) {
            fn_1_E7E0(model);
        }
    }
    return model;
}

/* The flag model: idle motion MP7_DATANUM(0x9B0010) blended in, wave motion MP7_DATANUM(0x9B0011) played on demand. */
M777_FLAG *fn_1_12C(M777_FLAG *flag)
{
    fn_1_1E758(&flag->mm, MP7_DATANUM(0x9B000F));
    flag->maxTime = fn_1_1E1B4(&flag->mm.model);
    fn_1_1E974(&flag->mm, MP7_DATANUM(0x9B0010));
    fn_1_1E974(&flag->mm, MP7_DATANUM(0x9B0011));
    fn_1_1D488(&flag->mm.model, 1);
    fn_1_200(flag);
    return flag;
}

M777_FLAG *fn_1_1A8(M777_FLAG *flag, s16 del)
{
    if (flag) {
        fn_1_1E8E8(&flag->mm, 0);
        if (del > 0) {
            fn_1_E7E0(flag);
        }
    }
    return flag;
}

void fn_1_200(M777_FLAG *flag)
{
    fn_1_1D12C(&flag->mm.model, HU3D_MOTATTR | 2);
    fn_1_1EBC8(&flag->mm, MP7_DATANUM(0x9B0010), fn_1_2CC(0.1), 0.0f, HU3D_MOTATTR | 1);
}

void fn_1_270(M777_FLAG *flag, float time)
{
    fn_1_1D0F4(&flag->mm.model, HU3D_MOTATTR | 2);
    fn_1_1EAD4(&flag->mm, MP7_DATANUM(0x9B0011), 0);
    fn_1_1DFA8(&flag->mm.model, time);
}

/* Seconds to frames. */
double fn_1_2CC(double sec)
{
    return 60.0 * sec;
}

s32 lbl_1_bss_0; /* game length in frames */
s32 lbl_1_bss_4; /* end wait in frames */
float lbl_1_bss_8;
float lbl_1_bss_C;

void fn_1_2E0(void)
{
    lbl_1_bss_0 = fn_1_354(5);
    lbl_1_bss_4 = fn_1_380(30);
    lbl_1_bss_8 = 5700.0f;
    lbl_1_bss_C = 0.27240694f;
}

/* Minutes to frames. */
s32 fn_1_354(s32 min)
{
    return fn_1_380(min * 60);
}

/* Seconds to frames. */
s32 fn_1_380(s32 sec)
{
    return sec * 60;
}

/* ==== the camera director: eases the camera between three poses ==== */

M777_CAMDIR *lbl_1_bss_20;
float lbl_1_bss_18;

M777_PTMF lbl_1_data_0 = { 0, -1, fn_1_6A0 };
M777_PTMF lbl_1_data_C = { 0, -1, fn_1_734 };
M777_PTMF lbl_1_data_18 = { 0, -1, fn_1_7E4 };
M777_PTMF lbl_1_data_24 = { 0, -1, fn_1_8D4 };
M777_PTMF lbl_1_data_30 = { 0, -1, fn_1_984 };
void *lbl_1_data_3C[9] = { NULL, NULL, fn_1_524, fn_1_5DC, NULL, NULL, fn_1_1160, fn_1_1158, fn_1_630 };

/* Camera poses: start, framing the players, the finish. */
const M777_CAMQUAT lbl_1_rodata_40[3] = {
    { { 1448.09423828125f, 243.56007385253906f, 998.2820434570312f }, { -0.029458288103342056f, 0.48662269115448f, 0.016421202570199966f, 0.8729611039161682f } },
    { { 2221.12646484375f, 3708.4140625f, 3668.7216796875f }, { -0.32377004623413086f, -0.10736141353845596f, -0.037006866186857224f, 0.9392960071563721f } },
    { { 4909.900390625f, 575.8321533203125f, -315.2288818359375f }, { -0.07988397777080536f, -0.5551601648330688f, -0.0536804124712944f, 0.8261563181877136f } },
};

M777_CAMDIR *fn_1_388(M777_CAMDIR *dir)
{
    lbl_1_bss_20 = dir;
    fn_1_1854C(&dir->listener, 2);
    fn_1_13C90(&dir->recv);
    dir->listener.vtbl = lbl_1_data_3C;
    dir->recv.vtbl = lbl_1_data_3C + 4;
    dir->state = lbl_1_data_0;
    dir->pose0 = lbl_1_rodata_40[0];
    dir->pose1 = dir->pose0;
    fn_1_10B8(&dir->ease, 0.0f, 0);
    fn_1_12E10(&dir->dbg);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 50000.0f, 1.2f);
    Hu3DBGColorSet(0x31, 0x52, 0x84);
    fn_1_10FD0(&dir->cam, &dir->pose0);
    fn_1_10FD0(&dir->dbg.cam, (M777_CAMQUAT *)&lbl_1_rodata_40[1]);
    fn_1_13D98(&dir->recv, 0);
    return dir;
}

M777_CAMDIR *fn_1_524(M777_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_3C;
        dir->recv.vtbl = lbl_1_data_3C + 4;
        fn_1_13CAC(&dir->recv, 0);
        fn_1_18628(&dir->listener, 0);
        if (dir) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(dir);
        }
    }
    return dir;
}

HuVecF *fn_1_5BC(M777_CAMDIR *dir, HuVecF *out)
{
    out->x = dir->cam.pos.x;
    out->y = dir->cam.pos.y;
    out->z = dir->cam.pos.z;
    return out;
}

void fn_1_5DC(M777_CAMDIR *dir)
{
    M777_CALLPTMF1(dir->state, dir);
    fn_1_F340(&dir->cam, 1);
    fn_1_12E74(&dir->dbg, 0, 1);
}

void fn_1_630(M777_CAMDIR *dir, M777_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            fn_1_6A4(dir);
            break;
        case 2:
            fn_1_83C(dir);
            break;
    }
}

void fn_1_6A0(M777_CAMDIR *dir) { }

/* Start: ease from the opening pose to the player view over three seconds. */
void fn_1_6A4(M777_CAMDIR *dir)
{
    fn_1_D50(dir, &dir->pose1, 3.0f);
    fn_1_140B0(1, 5, 0.0f);
    M777_SETSTATE(dir, lbl_1_data_C);
}

void fn_1_734(M777_CAMDIR *dir)
{
    fn_1_A10(dir, &lbl_1_rodata_40[1], &dir->pose1, -1.0f);
    if (fn_1_E00(dir)) {
        fn_1_140B0(1, 6, 0.0f);
        M777_SETSTATE(dir, lbl_1_data_18);
    }
}

void fn_1_7E4(M777_CAMDIR *dir)
{
    M777_CAMQUAT pose;
    fn_1_A10(dir, &lbl_1_rodata_40[1], &pose, -1.0f);
    fn_1_10FD0(&dir->cam, &pose);
}

/* Finish: ease to the finish pose over four seconds. */
void fn_1_83C(M777_CAMDIR *dir)
{
    fn_1_D50(dir, &lbl_1_rodata_40[2], 4.0f);
    fn_1_140B0(1, 5, 0.0f);
    M777_SETSTATE(dir, lbl_1_data_24);
}

void fn_1_8D4(M777_CAMDIR *dir)
{
    fn_1_A10(dir, &lbl_1_rodata_40[2], &dir->pose1, 0.5f);
    if (fn_1_E00(dir)) {
        fn_1_140B0(1, 6, 0.0f);
        M777_SETSTATE(dir, lbl_1_data_30);
    }
}

void fn_1_984(M777_CAMDIR *dir)
{
    M777_CAMQUAT cur;
    M777_CAMQUAT pose;
    fn_1_11070(&dir->cam, &cur);
    fn_1_A10(dir, &lbl_1_rodata_40[2], &pose, 0.5f);
    fn_1_110D4(&dir->cam, &cur, &pose, 0.1f);
}

/* Sort order: larger x first. */
BOOL fn_1_9F8(M777_TAGPT *a, M777_TAGPT *b)
{
    return a->v[0] > b->v[0];
}

/* Frames the tagged points with id 0 from the pose base; alignX < 0 aligns by the lead point's
   progress along the course (lbl_1_bss_18 is the course length). */
void fn_1_A10(M777_CAMDIR *dir, const M777_CAMQUAT *base, M777_CAMQUAT *out, float alignX)
{
    M777_VECTOR targets;
    M777_CAMERA cam;
    M777_FITVIEW view;

    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1163C(&targets, 0);
    if (targets.size == 0) {
        *out = *base;
        if (targets.data) {
            fn_1_E7E0(targets.data);
        }
        return;
    }
    fn_1_10368(&view);
    fn_1_10474(&view, 1);
    view.alignY = 0.0f;
    if (alignX < 0.0f) {
        M777_TAGPT **first = targets.data;
        M777_TAGPT **last = (M777_TAGPT **)targets.data + targets.size;
        float t;
        fn_1_1168((void **)first, (void **)last, (M777_LESSFN)fn_1_9F8);
        t = ((M777_TAGPT **)targets.data)[0]->v[0] / lbl_1_bss_18;
        view.alignX = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    } else {
        view.alignX = alignX;
    }
    fn_1_10FD0(&cam, (M777_CAMQUAT *)base);
    fn_1_F3F8(&cam, &view, &targets);
    fn_1_11070(&cam, out);
    if (targets.data) {
        fn_1_E7E0(targets.data);
    }
}

M777_VECTOR *fn_1_C30(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_CC4(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* Starts easing from the current camera to target over sec seconds. */
void fn_1_D50(M777_CAMDIR *dir, const M777_CAMQUAT *target, float sec)
{
    fn_1_11070(&dir->cam, &dir->pose0);
    dir->pose1.pos = target->pos;
    dir->pose1.rot = target->rot;
    fn_1_10FC(&dir->ease, 0.0f, 1.0f, fn_1_1144(sec));
}

/* One step of the ease (cosine in and out); TRUE once it has finished. */
u8 fn_1_E00(M777_CAMDIR *dir)
{
    double pi = fn_1_1130(1.0);
    double c = 1.0 - cos(pi * fn_1_FD8(&dir->ease));
    double t = c * c;
    double frac = t * 0.25;
    fn_1_110D4(&dir->cam, &dir->pose0, &dir->pose1, frac);
    fn_1_EF74(&dir->cam);
    return dir->ease.max < dir->ease.count;
}

void *fn_1_EF8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

M777_VECTOR *fn_1_F54(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* Steps the ease and returns its value. */
float fn_1_FD8(M777_EASE *ease)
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
void fn_1_10B8(M777_EASE *ease, float to, s32 num)
{
    fn_1_10FC(ease, ease->cur, to, num);
}

void fn_1_10FC(M777_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    } else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

double fn_1_1130(double x)
{
    return M_PI * x;
}

float fn_1_1144(float sec)
{
    return 60.0f * sec;
}

/* Thunks for the event receiver at 0x10. */
#ifdef __MWERKS__
asm void fn_1_1158(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_630
}

asm void fn_1_1160(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_524
}
#else
void fn_1_1158(M777_EVRECV *recv, M777_EVMSG *msg)
{
    fn_1_630((M777_CAMDIR *)((u8 *)recv - offsetof(M777_CAMDIR, recv)), msg);
}

M777_CAMDIR *fn_1_1160(M777_EVRECV *recv, s16 del)
{
    return fn_1_524((M777_CAMDIR *)((u8 *)recv - offsetof(M777_CAMDIR, recv)), del);
}
#endif

/* std::sort(first, last, comp) on pointers: quicksort with a jittered median of three,
   short runs by selection sort. */
s32 lbl_1_bss_28;
s8 lbl_1_bss_2C;

void fn_1_1168(void **first, void **last, M777_LESSFN comp)
{
    s32 num;
    void **a;
    void **b;
    void **c;
    void **i;
    void **j;
    void *tmp;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_1668(first, last, comp);
            return;
        }
        if (!lbl_1_bss_2C) {
            lbl_1_bss_28 = -4;
            lbl_1_bss_2C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_28 % 5);
        if (++lbl_1_bss_28 >= 5) {
            lbl_1_bss_28 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_28 % 5);
        if (++lbl_1_bss_28 >= 5) {
            lbl_1_bss_28 = -4;
        }
        c = last - 1;
        fn_1_1548(a, b, c, comp);
        i = first;
        j = c;
        while (comp(*i, *c)) {
            i++;
        }
        while (--j != i && !comp(*j, *c)) { }
        if (i < j) {
            tmp = *i;
            *i = *j;
            *j = tmp;
            i++;
            for (;;) {
                while (comp(*i, *c)) {
                    i++;
                }
                while (!comp(*--j, *c)) { }
                if (i >= j) {
                    break;
                }
                tmp = *i;
                *i = *j;
                *j = tmp;
                i++;
            }
        }
        if (i == first) {
            /* Everything was >= the pivot: split off the run equal to it. */
            tmp = *i;
            *i = *c;
            *c = tmp;
            i++;
            j = last;
            if (!comp(*first, *--j)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                }
            }
            if (i < j) {
                for (;;) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) { }
                    if (i >= j) {
                        break;
                    }
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_1168(first, i, comp);
            first = i;
        } else {
            fn_1_1168(i, last, comp);
            last = i;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_1548(void **a, void **b, void **c, M777_LESSFN comp)
{
    u8 aLeC = !comp(*c, *a);
    u8 cLeB = !comp(*b, *c);
    void *tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (comp(*b, *a)) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    } else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* Selection sort. */
void fn_1_1668(void **first, void **last, M777_LESSFN comp)
{
    void **end;
    void **it;
    void **min;
    void *tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (min != last) {
            for (it = min + 1; it != last; it++) {
                if (comp(*it, *min)) {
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

s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
float lbl_1_bss_1C;

void fn_1_1724(void)
{
    lbl_1_bss_10 = fn_1_354(5);
    lbl_1_bss_14 = fn_1_380(30);
    lbl_1_bss_18 = 5700.0f;
    lbl_1_bss_1C = 0.27240694f;
}

/* ==== rowing input: the players' sticks and the computer ==== */

void *lbl_1_data_60[5] = { NULL, NULL, fn_1_1A5C, fn_1_1AC8, fn_1_1B00 };
void *lbl_1_data_74[5] = { NULL, NULL, fn_1_183C, fn_1_1E24, fn_1_18A8 };
void *lbl_1_data_88[6] = { NULL, NULL, fn_1_1DCC, fn_1_1E24, NULL, NULL };

M777_PADINPUT *fn_1_1798(M777_PADINPUT *in, s32 *player, s32 *partner, M777_BOAT *boat)
{
    s32 padPlayer;
    in->base.vtbl = lbl_1_data_88;
    in->base.player = player;
    in->base.boat = boat;
    in->base.vtbl = lbl_1_data_74;
    in->mainStick = *player < *partner;
    if (in->mainStick) {
        padPlayer = *player;
    } else {
        padPlayer = *partner;
    }
    in->padNo = GwPlayerConf[padPlayer].padNo;
    return in;
}

M777_PADINPUT *fn_1_183C(M777_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_74;
        if (in) {
            in->base.vtbl = lbl_1_data_88;
        }
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

/* -1, 0 or 1 from the stick's x. */
float fn_1_18A8(M777_PADINPUT *in)
{
    float x;
    float stk;
    float dir;

    if (in->mainStick) {
        stk = HuPadStkXf[in->padNo];
    } else {
        stk = HuPadSubStkXf[in->padNo];
    }
    x = stk;
    if (0.0f == x) {
        dir = 0.0f;
    } else {
        dir = x < 0.0f ? -1.0f : 1.0f;
    }
    return dir;
}

M777_COMINPUT *fn_1_1994(M777_COMINPUT *in, M777_PLAYER *player, M777_PLAYER *partner, M777_BOAT *boat)
{
    s32 ofs;
    in->base.vtbl = lbl_1_data_88;
    in->base.player = player;
    in->base.boat = boat;
    in->base.vtbl = lbl_1_data_60;
    if (fn_1_208BC(partner)) {
        ofs = 0;
    } else {
        ofs = 2;
    }
    in->level = fn_1_208E8(player) + ofs;
    in->lastTime = 0.0f;
    in->wait = 0;
    in->startPos = boat->pos.x;
    in->frames = 0;
    return in;
}

M777_COMINPUT *fn_1_1A5C(M777_COMINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_60;
        if (in) {
            in->base.vtbl = lbl_1_data_88;
        }
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

void fn_1_1AC8(M777_COMINPUT *in)
{
    in->lastTime = 0.0f;
    in->wait = 0;
    in->strokes = 2;
    in->startPos = in->base.boat->pos.x;
    in->frames = 0;
}

/* Computer rowing per level. */
const M777_COMLEVEL lbl_1_rodata_FC[6] = {
    { 1.1f, 1.2f, 1, 35 },
    { 1.0f, 1.1f, 1, 25 },
    { 0.8f, 1.0f, 1, 20 },
    { 0.5f, 0.8f, 3, 16 },
    { 0.2f, 0.5f, 4, 10 },
    { 0.0f, 0.2f, 8, 10 },
};

/* The computer pulls on its oar on the rowing motion's down stroke, keeps to the level's
   pace for the course and rests between groups of strokes. */
float fn_1_1B00(M777_COMINPUT *in)
{
    const M777_COMLEVEL *lv = &lbl_1_rodata_FC[in->level];
    M777_PLAYER *player;
    u8 restEnd;
    float pace;
    float speed;
    float maxTime;
    float pull;
    float time;
    s32 strokes;

    in->frames++;
    restEnd = FALSE;
    if (in->wait > 0 && --in->wait == 0) {
        restEnd = TRUE;
    }
    if (in->wait > 0) {
        return 0.0f;
    }
    pace = (lbl_1_bss_38 - in->startPos) / fn_1_380(lv->sec);
    speed = (in->base.boat->pos.x - in->startPos) / in->frames;
    if (speed > pace) {
        return 0.0f;
    }
    player = in->base.player;
    if (fn_1_1D164(&player->chr.model) & (HU3D_MOTATTR | 1)) {
        return 1.0f;
    }
    maxTime = fn_1_12330(&player->chr);
    pull = 0.24 * maxTime;
    time = fn_1_122C4(&player->chr);
    if (in->lastTime > pull && time <= pull && --in->strokes <= 0) {
        in->wait = fn_1_1144(fn_1_21D6C(lv->restMin, lv->restMax));
        strokes = fn_1_21CB0(lv->strokes);
        in->strokes = strokes < 1 ? 1 : strokes;
        in->lastTime = pull;
        return 0.0f;
    }
    in->lastTime = time;
    return time <= maxTime * 0.5f ? 1 : -1;
}

M777_INPUT *fn_1_1DCC(M777_INPUT *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_88;
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

void fn_1_1E24(M777_INPUT *in) { }

s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
float lbl_1_bss_38; /* course length */
float lbl_1_bss_3C;

void fn_1_1E28(void)
{
    lbl_1_bss_30 = fn_1_354(5);
    lbl_1_bss_34 = 1800;
    lbl_1_bss_38 = 5700.0f;
    lbl_1_bss_3C = 0.27240694f;
}

/* ==== splash drops ==== */

M777_DROP *fn_1_1E98(M777_DROP *drop, HuVecF *pos, float vel)
{
    drop->pos = *pos;
    drop->vel = vel;
    drop->life = 1.0f;
    drop->decay = 1.0 / fn_1_1144(fn_1_21D6C(2.0f, 3.0f));
    return drop;
}

/* TRUE once the drop has faded. */
BOOL fn_1_1F3C(M777_DROP *drop)
{
    float sign;
    float s;
    if (0.0f == drop->vel) {
        sign = 0.0f;
    } else {
        s = drop->vel < 0.0f ? -1.0f : 1.0f;
        sign = s;
    }
    drop->vel += sign * fn_1_3260(2.5);
    drop->life -= drop->decay;
    return drop->life <= 0.0f;
}

/* ==== the splashes (lbl_1_bss_54) ==== */

M777_SPLASHES *fn_1_2038(M777_SPLASHES *sp)
{
    M777_SPLASHES *base;
    lbl_1_bss_54 = sp;
    base = sp;
    fn_1_1854C(&base->listener, 6);
    fn_1_1AAE0(&base->hook);
    base->listener.vtbl = lbl_1_data_D0;
    base->hook.vtbl = lbl_1_data_D0 + 4;
    sp->listener.vtbl = lbl_1_data_AC;
    sp->hook.vtbl = lbl_1_data_AC + 4;
    sp->drops.cap = 0;
    sp->drops.size = 0;
    sp->drops.data = NULL;
    fn_1_1D488(&sp->hook.model, 6);
    return sp;
}

M777_SPLASHES *fn_1_20F8(M777_SPLASHES *sp, s16 del)
{
    M777_DROP **it;
    if (sp) {
        sp->listener.vtbl = lbl_1_data_AC;
        sp->hook.vtbl = lbl_1_data_AC + 4;
        if (&sp->drops) {
            for (it = sp->drops.data; it != (M777_DROP **)sp->drops.data + sp->drops.size;) {
                fn_1_E7E0(*it++);
            }
            sp->drops.size = 0;
            if (&sp->drops && &sp->drops && &sp->drops && M777_VecData(&sp->drops)) {
                M777_VecFree(&sp->drops);
            }
        }
        if (sp) {
            sp->listener.vtbl = lbl_1_data_D0;
            sp->hook.vtbl = lbl_1_data_D0 + 4;
            fn_1_1AB34(&sp->hook, 0);
            fn_1_18628(&sp->listener, 0);
        }
        if (sp) {
            lbl_1_bss_54 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(sp);
        }
    }
    return sp;
}

/* Adds a splash drop at pos; FALSE when there are already 40. */
BOOL fn_1_2254(HuVecF *pos, float vel)
{
    M777_SPLASHES *sp = lbl_1_bss_54;
    M777_DROP *drop;

    if (sp == NULL) {
        return FALSE;
    }
    if (sp->drops.size >= 40) {
        return FALSE;
    }
    drop = fn_1_E6E0(sizeof(M777_DROP));
    if (drop) {
        drop->pos = *pos;
        drop->vel = vel;
        drop->life = 1.0f;
        drop->decay = 1.0 / fn_1_1144(fn_1_21D6C(2.0f, 3.0f));
    }
    M777_VectorInsert(&sp->drops, (void **)sp->drops.data + sp->drops.size, 1, &drop, sizeof(void *), 0x1FFFFFFF);
    return TRUE;
}

/* Moves the drops and removes the faded ones. */
void fn_1_2378(M777_SPLASHES *sp)
{
    M777_DROP **it;
    M777_DROP *drop;
    float sign;
    float s;

    if (sp->drops.size == 0) {
        return;
    }
    for (it = sp->drops.data; it != (M777_DROP **)sp->drops.data + sp->drops.size; it++) {
        drop = *it;
        if (0.0f == drop->vel) {
            sign = 0.0f;
        } else {
            s = drop->vel < 0.0f ? -1.0f : 1.0f;
            sign = s;
        }
        drop->vel += sign * fn_1_3260(2.5);
        drop->life -= drop->decay;
        if (drop->life <= 0.0f) {
            fn_1_E7E0(*it);
            it = (M777_DROP **)fn_1_2CC8(&sp->drops, (char **)it) - 1;
        }
    }
}

M777_PTMF lbl_1_data_A0 = { 0, -1, fn_1_28C8 };

const float lbl_1_rodata_1B0[2][3] = { { 0.0f, -0.2f, 0.0f }, { 0.2f, 0.0f, 0.0f } };
const GXVtxDescList lbl_1_rodata_1C8[4] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_CLR0, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_1E8[4] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_U8, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

/* Draw hook: every drop as a quad, its splash texture warped by the water ripple. */
void fn_1_24E0(M777_SPLASHES *sp, Mtx *mtx)
{
    M777_WATER *water;
    M777_PTMF draw;
    M777_DROP **it;
    M777_DROP **end;

    if (sp->drops.size == 0) {
        return;
    }
    water = lbl_1_bss_50;
    if (water == NULL) {
        return;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_88B8(water, GX_TEXMAP0, GX_TEXMTX0, mtx);
    fn_1_D354(MP7_DATANUM(0x9B0015), 0, GX_TEXMAP1, GX_REPEAT, GX_CLAMP);
    fn_1_D354(MP7_DATANUM(0x9B0014), 0, GX_TEXMAP2, GX_CLAMP, GX_CLAMP);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_rodata_1B0, 0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetNumTevStages(2);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_RASC, GX_CC_RASA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_1C8);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_1E8);
    GXBegin(GX_QUADS, GX_VTXFMT0, sp->drops.size * 4);
    draw = lbl_1_data_A0;
    end = (M777_DROP **)sp->drops.data + sp->drops.size;
    for (it = sp->drops.data; it != end; it++) {
        M777_CALLPTMF1(draw, *it);
    }
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

/* One drop's quad: 0.2 of its sideways speed to the left, 0.8 to the right, faded by life. */
void fn_1_28C8(M777_DROP *drop)
{
    float x0 = drop->pos.x - 0.2 * drop->vel;
    float x1 = drop->pos.x + 0.8 * drop->vel;
    float z0 = drop->pos.z - 0.2 * drop->vel;
    float z1 = drop->pos.z + 0.2 * drop->vel;
    float y = drop->pos.y;
    s32 alpha = 128.0f * drop->life;
    u32 color = (alpha & 0xFF) | 0xFFFFFF00;

    GXPosition3f32(x0, y, z0);
    GXColor1u32(color);
    GXTexCoord2u8(0, 0);
    GXPosition3f32(x1, y, z0);
    GXColor1u32(0x00FFFF00);
    GXTexCoord2u8(1, 0);
    GXPosition3f32(x1, y, z1);
    GXColor1u32(0x00FFFF00);
    GXTexCoord2u8(1, 1);
    GXPosition3f32(x0, y, z1);
    GXColor1u32(color);
    GXTexCoord2u8(0, 1);
}

/* vector<owned pointer> destructor. */
M777_VECTOR *fn_1_2AD4(M777_VECTOR *vec, s16 del)
{
    void **it;
    if (vec) {
        for (it = vec->data; it != (void **)vec->data + vec->size;) {
            fn_1_E7E0(*it++);
        }
        vec->size = 0;
        if (vec && vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_2BA8(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_2C3C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* vector<u32>::erase(pos) */
char **fn_1_2CC8(M777_VECTOR *vec, char **pos)
{
    size_t *end = (size_t *)vec->data + vec->size;
    size_t *dst;
    size_t *src;
    if (end - (size_t *)pos - 1) {
        dst = (size_t *)pos;
        for (src = (size_t *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

/* vector<u32>::insert(pos, num, value) */
void fn_1_2D58(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
float lbl_1_bss_48;
float lbl_1_bss_4C;

void fn_1_3110(void)
{
    lbl_1_bss_40 = fn_1_354(5);
    lbl_1_bss_44 = fn_1_380(30);
    lbl_1_bss_48 = 5700.0f;
    lbl_1_bss_4C = 0.27240694f;
}

void *lbl_1_data_AC[9] = { NULL, NULL, fn_1_20F8, fn_1_2378, NULL, NULL, fn_1_32A4, fn_1_329C, fn_1_24E0 };
void *lbl_1_data_D0[8] = { NULL, NULL, fn_1_3184, NULL, NULL, NULL, fn_1_3294, NULL };

/* Base destructor of the splashes. */
M777_SPLASHES *fn_1_3184(M777_SPLASHES *sp, s16 del)
{
    if (sp) {
        sp->listener.vtbl = lbl_1_data_D0;
        sp->hook.vtbl = lbl_1_data_D0 + 4;
        fn_1_1AB34(&sp->hook, 0);
        fn_1_18628(&sp->listener, 0);
        if (del > 0) {
            fn_1_E7E0(sp);
        }
    }
    return sp;
}

void *fn_1_3204(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_54 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

/* Per second (in hundredths) to per frame. */
double fn_1_3260(double x)
{
    double v = 100.0 * x;
    return 0.016666666666666666 * v;
}

/* Thunks for the hook at 0x10. */
#ifdef __MWERKS__
asm void fn_1_3294(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_3184
}

asm void fn_1_329C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_24E0
}

asm void fn_1_32A4(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_20F8
}
#else
M777_SPLASHES *fn_1_3294(M777_HOOKOBJ *hook, s16 del)
{
    return fn_1_3184((M777_SPLASHES *)((u8 *)hook - offsetof(M777_SPLASHES, hook)), del);
}

void fn_1_329C(M777_HOOKOBJ *hook, Mtx *mtx)
{
    fn_1_24E0((M777_SPLASHES *)((u8 *)hook - offsetof(M777_SPLASHES, hook)), mtx);
}

M777_SPLASHES *fn_1_32A4(M777_HOOKOBJ *hook, s16 del)
{
    return fn_1_20F8((M777_SPLASHES *)((u8 *)hook - offsetof(M777_SPLASHES, hook)), del);
}
#endif

/* ==== the minigame's textures (lbl_1_bss_5C) ==== */

M777_TEXHOLD *lbl_1_bss_5C;

const u32 lbl_1_rodata_258[4] = { MP7_DATANUM(0x9B0012), MP7_DATANUM(0x9B0013), MP7_DATANUM(0x9B0014), MP7_DATANUM(0x9B0015) };

M777_TEXHOLD *fn_1_32AC(M777_TEXHOLD *tex)
{
    lbl_1_bss_5C = tex;
    fn_1_D06C();
    fn_1_D188((u32 *)lbl_1_rodata_258, 4);
    return tex;
}

M777_TEXHOLD *fn_1_32F8(M777_TEXHOLD *tex, s16 del)
{
    if (tex) {
        fn_1_D0EC();
        if (tex) {
            lbl_1_bss_5C = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(tex);
        }
    }
    return tex;
}

/* ==== object factories ==== */

void fn_1_3360(M777_TEXHOLD *tex)
{
    M777_CAMDIR *dir = fn_1_E6E0(sizeof(M777_CAMDIR));
    if (dir) {
        dir = fn_1_388(dir);
    }
}

void fn_1_33A4(M777_TEXHOLD *tex)
{
    M777_STAGE *stage = fn_1_E6E0(sizeof(M777_STAGE));
    void *boats;
    if (stage) {
        stage = fn_1_3D54(stage);
    }
    boats = fn_1_E6E0(2 * (0x138));
    if (boats) {
        boats = fn_1_80D8(boats);
    }
}

void fn_1_3410(M777_TEXHOLD *tex)
{
    M777_SPLASHES *sp = fn_1_E6E0(sizeof(M777_SPLASHES));
    if (sp) {
        sp = fn_1_2038(sp);
    }
}

void fn_1_3454(M777_TEXHOLD *tex)
{
    fn_1_507C();
}

M777_TEXHOLD *fn_1_3474(M777_TEXHOLD *tex, s16 del)
{
    if (tex) {
        lbl_1_bss_5C = NULL;
        if (del > 0) {
            fn_1_E7E0(tex);
        }
    }
    return tex;
}

/* ==== the minigame ==== */

M777_GAME *fn_1_34D0(M777_GAME *game)
{
    M777_GAMESYS *sys;
    M777_GAMESYS *p;

    fn_1_1B784(&game->core);
    fn_1_247C8(&game->thread, 0x18000);
    fn_1_13C90(&game->recv);
    game->core.vtbl = lbl_1_data_128;
    game->thread.vtbl = lbl_1_data_128 + 6;
    game->recv.vtbl = lbl_1_data_128 + 10;
    sys = fn_1_E6E0(sizeof(M777_GAMESYS));
    if (sys) {
        p = sys;
        fn_1_13564(p);
        fn_1_18694(&p->objMan);
        p->time = lbl_1_bss_6C - lbl_1_bss_70;
        fn_1_24E70(&p->timer, 0);
        fn_1_32AC(&p->tex);
        p->unk40 = 0;
        p->unk44 = 0;
        fn_1_24F5C(&p->timer, lbl_1_bss_70, 0, 0);
        sys = p;
    }
    game->sys = sys;
    fn_1_13D98(&game->recv, 0);
    fn_1_13D98(&game->recv, 1);
    return game;
}

void *lbl_1_data_128[16] = {
    NULL, NULL, fn_1_3600, fn_1_36F4, fn_1_3788, fn_1_37C0,
    NULL, NULL, fn_1_3C5C, fn_1_3C54,
    NULL, NULL, fn_1_3C6C, fn_1_3C64, fn_1_37C4, fn_1_3854,
};

static inline void M777_GameSysDelete(M777_GAMESYS *sys)
{
    fn_1_32F8(&sys->tex, -1);
    fn_1_24F08(&sys->timer, -1);
    fn_1_187A4(&sys->objMan, -1);
    fn_1_13638(sys, -1);
    fn_1_E7E0(sys);
}

M777_GAME *fn_1_3600(M777_GAME *game, s16 del)
{
    M777_GAMESYS *sys;
    if (game) {
        game->core.vtbl = lbl_1_data_128;
        game->thread.vtbl = lbl_1_data_128 + 6;
        game->recv.vtbl = lbl_1_data_128 + 10;
        if (&game->sys) {
            sys = game->sys;
            if (sys) {
                M777_GameSysDelete(sys);
            }
        }
        fn_1_13CAC(&game->recv, 0);
        fn_1_24844(&game->thread, 0);
        fn_1_1B808(&game->core, 0);
        if (del > 0) {
            fn_1_E7E0(game);
        }
    }
    return game;
}

/* Creates the camera, stage, boats, splashes and score display. */
void fn_1_36F4(M777_GAME *game)
{
    M777_GAMESYS *sys;
    M777_TEXHOLD *tex;

    fn_1_21C58(OSGetTick());
    sys = game->sys;
    tex = &sys->tex;
    fn_1_3360(tex);
    fn_1_33A4(tex);
    fn_1_3410(tex);
    fn_1_3454(tex);
    fn_1_A71C(0);
    fn_1_A68C(0x68, 0x7F, 8010.0f, 175.0f);
}

void fn_1_3788(M777_GAME *game)
{
    fn_1_248F0(&game->thread, 0);
    fn_1_1373C();
    fn_1_18C58();
}

void fn_1_37C0(M777_GAME *game) { }

void fn_1_37C4(M777_GAME *game, M777_EVMSG *msg)
{
    M777_GAMESYS *sys = game->sys;
    s32 *busy = &sys->unk40;
    switch (msg->p1) {
        case 2:
            game->sys->unk44 = TRUE;
            break;
        case 5:
            (*busy)++;
            break;
        case 6:
            if (--*busy < 0) {
                *busy = 0;
            }
            break;
    }
}

/* The minigame's thread: wipe in, start, race until someone finishes or time runs out,
   finish, jingle, then wait to be killed. */
void fn_1_3854(M777_GAME *game)
{
    s32 *time = &game->sys->time;
    M777_TIMER *timer = &game->sys->timer;
    s32 se;
    s32 bgm;
    u8 tick;

    se = fn_1_A63C(0x784);
    fn_1_1C0A0();
    while (WipeStatGet()) {
        fn_1_24974(&game->thread, 0);
    }
    fn_1_140B0(0, 0, 0.0f);
    fn_1_3A74(game);
    bgm = HuAudBGMPlay(0x3C);
    fn_1_1BD04();
    fn_1_3A74(game);
    fn_1_140B0(0, 1, 0.0f);
    while (!fn_1_39E8(game)) {
        tick = FALSE;
        if (*time > 0 && --*time == 0) {
            tick = TRUE;
        }
        if (tick) {
            fn_1_25104(timer, 1);
        }
        fn_1_24974(&game->thread, 0);
    }
    if (*time <= 0) {
        fn_1_251B8(timer);
    }
    fn_1_1BD64();
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_3A74(game);
    fn_1_140B0(0, 4, 0.0f);
    fn_1_1BE40();
    HuAudJinglePlay(game->sys->unk44 ? 0x68 : 0x6A);
    fn_1_3A74(game);
    fn_1_1C0F8();
    while (TRUE) {
        fn_1_24974(&game->thread, -1);
    }
}

/* TRUE once the timer has run out or a boat has finished. */
u8 fn_1_39E8(M777_GAME *game)
{
    u8 timeUp = fn_1_25250(&game->sys->timer);
    u8 done;
    if (timeUp) {
        fn_1_140B0(0, 3, 0.0f);
    }
    done = TRUE;
    if (!timeUp && !game->sys->unk44) {
        done = FALSE;
    }
    return done;
}

/* Waits for the start or finish sequence, then for everything busy to be done. */
void fn_1_3A74(M777_GAME *game)
{
    while (!fn_1_1BDC4()) {
        fn_1_24974(&game->thread, 0);
    }
    while (game->sys->unk40 > 0) {
        fn_1_24974(&game->thread, 0);
    }
}

M777_GAMESYS **fn_1_3AE4(M777_GAMESYS **ptr, s16 del)
{
    M777_GAMESYS *sys;
    if (ptr) {
        sys = *ptr;
        if (sys) {
            M777_GameSysDelete(sys);
        }
        if (del > 0) {
            fn_1_E7E0(ptr);
        }
    }
    return ptr;
}

s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_70;
float lbl_1_bss_74;
float lbl_1_bss_78;

void fn_1_3B7C(void)
{
    lbl_1_bss_60 = fn_1_380(2);
    lbl_1_bss_64 = fn_1_2CC(3.5);
    lbl_1_bss_68 = fn_1_2CC(3.5);
    lbl_1_bss_6C = fn_1_354(5);
    lbl_1_bss_70 = fn_1_380(30);
    lbl_1_bss_74 = 5700.0f;
    lbl_1_bss_78 = 0.27240694f;
}

/* Thunks for the thread at 0x30 and the receiver at 0x368. */
#ifdef __MWERKS__
asm void fn_1_3C54(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_3854
}

asm void fn_1_3C5C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_3600
}

asm void fn_1_3C64(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_37C4
}

asm void fn_1_3C6C(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_3600
}
#else
void fn_1_3C54(M777_THREAD *th)
{
    fn_1_3854((M777_GAME *)((u8 *)th - offsetof(M777_GAME, thread)));
}

M777_GAME *fn_1_3C5C(M777_THREAD *th, s16 del)
{
    return fn_1_3600((M777_GAME *)((u8 *)th - offsetof(M777_GAME, thread)), del);
}

void fn_1_3C64(M777_EVRECV *recv, M777_EVMSG *msg)
{
    fn_1_37C4((M777_GAME *)((u8 *)recv - offsetof(M777_GAME, recv)), msg);
}

M777_GAME *fn_1_3C6C(M777_EVRECV *recv, s16 del)
{
    return fn_1_3600((M777_GAME *)((u8 *)recv - offsetof(M777_GAME, recv)), del);
}
#endif

/* The minigame entry: makes the game object and starts its process. */
void ObjectSetup(void)
{
    M777_GAME *game = fn_1_E6E0(sizeof(M777_GAME));
    M777_GAME *p;

    if (game) {
        game = fn_1_34D0(game);
    }
    p = game;
    fn_1_1B910(&p->core, 1, 0x2000);
}

s32 lbl_1_bss_88;
s32 lbl_1_bss_8C;
s32 lbl_1_bss_90;

void fn_1_3CD4(void)
{
    lbl_1_bss_88 = fn_1_380(2);
    lbl_1_bss_8C = fn_1_2CC(3.5);
    lbl_1_bss_90 = fn_1_2CC(3.5);
}

/* ==== the stage (lbl_1_bss_58) ==== */

M777_STAGE *lbl_1_bss_58;

char lbl_1_data_168[12] = "inf_light1";
void *lbl_1_data_174[9] = { NULL, NULL, fn_1_415C, fn_1_4380, NULL, NULL, fn_1_45EC, fn_1_45E4, fn_1_43A8 };

const HuVecF lbl_1_rodata_2A8 = { 3.5f, 2.1f, 3.5f };
const HuVecF lbl_1_rodata_2B4 = { 0.0f, 0.0f, 0.0f };

M777_STAGE *fn_1_3D54(M777_STAGE *stage)
{
    HuVecF scale;
    HuVecF pos;
    HuVecF lightPos;
    HuVecF lightDir;
    GXColor lightColor;
    M777_SHADOW *shadow;

    lbl_1_bss_58 = stage;
    fn_1_1854C(&stage->listener, 3);
    fn_1_13C90(&stage->recv);
    stage->listener.vtbl = lbl_1_data_174;
    stage->recv.vtbl = lbl_1_data_174 + 4;
    fn_1_1CC48(&stage->models[0], MP7_DATANUM(0x9B0000));
    fn_1_1CC48(&stage->models[1], MP7_DATANUM(0x9B0001));
    fn_1_1CC48(&stage->models[2], MP7_DATANUM(0x9B000A));
    fn_1_1CC48(&stage->models[3], MP7_DATANUM(0x9B0002));
    fn_1_1CC48(&stage->models[4], MP7_DATANUM(0x9B0003));
    fn_1_1CC48(&stage->models[5], MP7_DATANUM(0x9B0004));
    fn_1_1CC48(&stage->models[6], MP7_DATANUM(0x9B0005));
    fn_1_1CC48(&stage->models[7], MP7_DATANUM(0x9B0006));
    fn_1_1CC48(&stage->models[8], MP7_DATANUM(0x9B0007));
    fn_1_1CC48(&stage->models[9], MP7_DATANUM(0x9B0008));
    fn_1_1CC48(&stage->models[10], MP7_DATANUM(0x9B0009));
    stage->scroll = 0.0f;
    fn_1_1D488(&stage->models[0], 6);
    fn_1_1D0F4(&stage->models[0], 0x4000);
    fn_1_1D0F4(&stage->models[0], HU3D_MOTATTR | 1);
    fn_1_1D488(&stage->models[1], 0);
    fn_1_1D0F4(&stage->models[1], 0x4000);
    fn_1_1D0F4(&stage->models[1], HU3D_MOTATTR | 1);
    fn_1_1D488(&stage->models[2], 1);
    fn_1_1D0F4(&stage->models[2], 0x4000);
    fn_1_1D0F4(&stage->models[2], HU3D_MOTATTR | 1);
    fn_1_1E250(&stage->models[2], 0.6666667f, 1);
    fn_1_1D488(&stage->models[3], 5);
    fn_1_1D408(&stage->models[3], 3.5f);
    scale = lbl_1_rodata_2A8;
    fn_1_1D488(&stage->models[4], 2);
    fn_1_1D3C0(&stage->models[4], &scale);
    fn_1_1D450(&stage->models[4], 0.2f);
    fn_1_1D0F4(&stage->models[4], 0x400000);
    pos = lbl_1_rodata_2B4;
    pos.y = 100.0f;
    fn_1_1D214(&stage->models[5], &pos);
    fn_1_1D488(&stage->models[5], 3);
    fn_1_1D0F4(&stage->models[5], 0x400000);
    fn_1_1D450(&stage->models[5], 0.4f);
    fn_1_1D488(&stage->models[6], 6);
    fn_1_1D0F4(&stage->models[6], 0x4000);
    fn_1_1D0F4(&stage->models[6], HU3D_MOTATTR | 0x40);
    fn_1_1D488(&stage->models[7], 0);
    fn_1_1D0F4(&stage->models[7], HU3D_MOTATTR | 1);
    fn_1_1D0F4(&stage->models[7], 0x4000);
    fn_1_1D488(&stage->models[8], 0);
    fn_1_1D0F4(&stage->models[8], HU3D_MOTATTR | 1);
    fn_1_1D0F4(&stage->models[8], 0x4000);
    fn_1_1D488(&stage->models[9], 0);
    fn_1_1D0F4(&stage->models[9], HU3D_MOTATTR | 1);
    fn_1_1D0F4(&stage->models[9], 0x4000);
    fn_1_1D488(&stage->models[10], 6);
    fn_1_1D0F4(&stage->models[10], 0x4000);
    fn_1_1D0F4(&stage->models[10], HU3D_MOTATTR | 2);
    if (fn_1_1D5AC(&stage->models[0], 0) <= 0) {
        return stage;
    }
    fn_1_1D544(&stage->models[0], lbl_1_data_168, &lightPos, &lightDir, &lightColor);
    shadow = fn_1_E6E0(2 * (0x1C4));
    if (shadow) {
        shadow = fn_1_22BD8(shadow, 1, &lightDir, 5.0f);
    }
    fn_1_22EAC(shadow, 1);
    fn_1_23A90(0);
    fn_1_13D98(&stage->recv, 0);
    return stage;
}

static inline void M777_ModelKill(M777_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_1D0AC(model, -1);
        }
    }
}

M777_STAGE *fn_1_415C(M777_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_174;
        stage->recv.vtbl = lbl_1_data_174 + 4;
        M777_ModelKill(&stage->models[10]);
        M777_ModelKill(&stage->models[9]);
        M777_ModelKill(&stage->models[8]);
        M777_ModelKill(&stage->models[7]);
        M777_ModelKill(&stage->models[6]);
        M777_ModelKill(&stage->models[5]);
        M777_ModelKill(&stage->models[4]);
        M777_ModelKill(&stage->models[3]);
        M777_ModelKill(&stage->models[2]);
        M777_ModelKill(&stage->models[1]);
        M777_ModelKill(&stage->models[0]);
        fn_1_13CAC(&stage->recv, 0);
        fn_1_18628(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_58 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(stage);
        }
    }
    return stage;
}

void fn_1_4380(M777_STAGE *stage)
{
    fn_1_43F8(stage);
}

void fn_1_43A8(M777_STAGE *stage, M777_EVMSG *msg)
{
    switch (msg->p1) {
        case 2:
            fn_1_1D12C(&stage->models[10], HU3D_MOTATTR | 2);
            break;
    }
}

/* Keeps the water under the camera and turns it slowly. */
void fn_1_43F8(M777_STAGE *stage)
{
    M777_CAMDIR *dir;
    HuVecF pos;

    if (lbl_1_bss_20) {
        dir = lbl_1_bss_20;
        fn_1_5BC(dir, &pos);
        pos.y = 0.0f;
        pos.x *= 0.8;
        pos.z *= 0.8;
        fn_1_1D214(&stage->models[3], &pos);
        fn_1_1D214(&stage->models[4], &pos);
        fn_1_1D334(&stage->models[3], stage->scroll);
        fn_1_1D334(&stage->models[4], stage->scroll);
        stage->scroll += fn_1_455C(0.24);
    }
}

void *fn_1_4500(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_58 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

/* Per second to per frame. */
double fn_1_455C(double x)
{
    return 0.016666666666666666 * x;
}

s32 lbl_1_bss_98;
s32 lbl_1_bss_9C;
float lbl_1_bss_A0;
float lbl_1_bss_A4;

void fn_1_4570(void)
{
    lbl_1_bss_98 = fn_1_354(5);
    lbl_1_bss_9C = fn_1_380(30);
    lbl_1_bss_A0 = 5700.0f;
    lbl_1_bss_A4 = 0.27240694f;
}

#ifdef __MWERKS__
asm void fn_1_45E4(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_43A8
}

asm void fn_1_45EC(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_415C
}
#else
void fn_1_45E4(M777_EVRECV *recv, M777_EVMSG *msg)
{
    fn_1_43A8((M777_STAGE *)((u8 *)recv - offsetof(M777_STAGE, recv)), msg);
}

M777_STAGE *fn_1_45EC(M777_EVRECV *recv, s16 del)
{
    return fn_1_415C((M777_STAGE *)((u8 *)recv - offsetof(M777_STAGE, recv)), del);
}
#endif

/* ==== a rower ==== */

const u32 lbl_1_rodata_300[3] = { MP7_DATANUM(0xAA0096), MP7_DATANUM(0xAA0097), MP7_DATANUM(0xAA0098) };

M777_ROWER *fn_1_45F4(M777_ROWER *rower, s32 playerNo)
{
    s32 frames;
    fn_1_20754(&rower->player, playerNo, 4);
    fn_1_12C(&rower->flag);
    fn_1_7194(&rower->wave, 0.0f, 1.0f, 0.75f);
    frames = fn_1_380(1);
    rower->waveTime = frames;
    fn_1_1D488(&rower->player.chr.model, 6);
    fn_1_11FD4(&rower->player.chr, (u32 *)lbl_1_rodata_300, 3);
    fn_1_1224C(&rower->player.chr, MP7_DATANUM(0xAA0098), 1);
    fn_1_1208C(&rower->player.chr, MP7_DATANUM(0xAA0096), HU3D_MOTATTR | 1);
    fn_1_1D0F4(&rower->flag.mm.model, HU3D_MOTATTR | 2);
    return rower;
}

M777_ROWER *fn_1_46DC(M777_ROWER *rower, s16 del)
{
    if (rower) {
        fn_1_1A8(&rower->flag, -1);
        fn_1_207BC(&rower->player, 0);
        if (del > 0) {
            fn_1_E7E0(rower);
        }
    }
    return rower;
}

const HuVecF lbl_1_rodata_318 = { 0.0f, 0.0f, 0.0f };

/* Places the rower and flag by mtx and plays the rower's voice from there. */
void fn_1_4740(M777_ROWER *rower, Mtx mtx)
{
    HuVecF pos;
    fn_1_1D674(&rower->player.chr.model, mtx);
    fn_1_1D674(&rower->flag.mm.model, mtx);
    pos = lbl_1_rodata_318;
    pos.y = 50.0f;
    PSMTXMultVec(mtx, &pos, &pos);
    fn_1_C988(1, fn_1_20884(&rower->player), &pos);
}

/* One frame of a rower's stroke from the stick value in (-1, 0 or 1). The stroke is a wave
   at 0x2C whose phase drives the rowing motion; returns the pull given to the boat. */
float fn_1_47E4(M777_ROWER *rower, float in)
{
    u8 idle;
    u8 tick;
    float maxTime;
    float step;
    float target;
    float accel;
    float a;
    float phase;
    float d0;
    float d1;
    float s0;
    float s1;
    float v;
    float sign;
    float time;

    idle = fabs(in) <= 0.0;
    if (idle && fn_1_7304(&rower->wave, 0.75f)) {
        return 0.0f;
    }
    maxTime = rower->flag.maxTime;
    step = 1.5 / fn_1_1144(maxTime / 60.0);
    target = 2.0 * fabs(1.0 + -2.0 * fn_1_7514(&rower->wave)) - 1.0;
    accel = 0.0f;
    if (idle) {
        tick = FALSE;
        if (rower->waveTime > 0 && --rower->waveTime == 0) {
            tick = TRUE;
        }
        if (rower->waveTime <= 0) {
            v = fn_1_734C(&rower->wave, 0.75f);
            if (0.0f == v) {
                sign = 0.0f;
            } else {
                sign = v < 0.0f ? -1.0f : 1.0f;
            }
            accel = 0.2 * step * sign;
        } else {
            accel = 0.0f;
        }
    } else {
        if (fn_1_7514(&rower->wave) < 0.5) {
            a = 0.6f * (target - in);
            if (a < 0.1f * step) {
                accel = 0.1f * step;
            } else if (a > step) {
                accel = step;
            } else {
                accel = a;
            }
        } else {
            a = 0.25f * (in - target);
            if (a < -step) {
                accel = -step;
            } else if (a > step) {
                accel = step;
            } else {
                accel = a;
            }
        }
        if (accel > 0.0f) {
            if (fabs(fn_1_734C(&rower->wave, 0.5f)) < 0.1 || fabs(fn_1_734C(&rower->wave, 0.0f)) < 0.1) {
                accel *= 1.2;
            }
        }
        rower->waveTime = fn_1_380(1);
    }
    phase = fn_1_7514(&rower->wave);
    fn_1_72C0(&rower->wave, accel);
    d0 = fn_1_751C(&rower->wave, phase, 0.75f);
    d1 = fn_1_734C(&rower->wave, 0.75f);
    if (0.0f == d0) {
        s0 = 0.0f;
    } else {
        s0 = d0 < 0.0f ? -1.0f : 1.0f;
    }
    if (0.0f == d1) {
        s1 = 0.0f;
    } else {
        s1 = d1 < 0.0f ? -1.0f : 1.0f;
    }
    if (s0 != s1) {
        /* Passed the rest position: stop there when the stick is let go. */
        if (idle) {
            fn_1_7284(&rower->wave, 0.75f);
            fn_1_1D12C(&rower->player.chr.model, HU3D_MOTATTR | 2);
            fn_1_1215C(&rower->player.chr, MP7_DATANUM(0xAA0096), fn_1_2CC(0.2), 0.0f, HU3D_MOTATTR | 1);
            fn_1_200(&rower->flag);
        }
        return 0.0f;
    }
    if (phase < 0.5 && fn_1_7514(&rower->wave) >= 0.5) {
        fn_1_4F3C(rower);
    }
    time = maxTime * (1.0 - fn_1_7514(&rower->wave));
    fn_1_1D0F4(&rower->player.chr.model, HU3D_MOTATTR | 2);
    fn_1_1208C(&rower->player.chr, MP7_DATANUM(0xAA0097), 0);
    fn_1_12288(&rower->player.chr, time);
    fn_1_270(&rower->flag, time);
    return fn_1_7514(&rower->wave) >= 0.5 ? accel / step : 0.0f;
}

char lbl_1_data_1F8[6] = "all_l";
char lbl_1_data_1FE[6] = "all_r";
const M777_NAMES2 lbl_1_rodata_390 = { { lbl_1_data_1F8, lbl_1_data_1FE } };
const HuVecF lbl_1_rodata_398[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

/* Splashes at both oar blades as they dip in. */
void fn_1_4F3C(M777_ROWER *rower)
{
    M777_NAMES2 names;
    HuVecF ofs[2];
    HuVecF pos;
    Mtx mtx;
    s32 i;

    names = lbl_1_rodata_390;
    ofs[0] = lbl_1_rodata_398[0];
    ofs[1] = lbl_1_rodata_398[1];
    ofs[0].y = -175.0f;
    ofs[0].z = -25.0f;
    ofs[1].y = -175.0f;
    ofs[1].z = 25.0f;
    for (i = 0; i < 2; i++) {
        fn_1_1D6DC(&rower->flag.mm.model, names.n[i], mtx);
        PSMTXMultVec(mtx, &ofs[i], &pos);
        pos.y = 10.0f;
        if (fn_1_2254(&pos, 10.0f)) {
            fn_1_B8C8(1, 0x783, &pos);
        }
    }
}

/* Start positions of the four boats. */
HuVecF lbl_1_data_198[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

/* Creates the four boats, the camera's look-at points and the race manager. */
void fn_1_507C(void)
{
    s32 teams[4][2];
    M777_BOAT *boat;
    M777_TAGPT *pt;
    M777_RACE *race;
    M777_RACE *p;
    s32 i;

    fn_1_9678(teams[0]);
    lbl_1_bss_D0.size = 0;
    for (i = 0; i < 4; i++) {
        boat = fn_1_E6E0(sizeof(M777_BOAT));
        if (boat) {
            boat = fn_1_5340(boat, i, teams[i], &lbl_1_data_198[i]);
        }
        M777_VectorInsert(&lbl_1_bss_D0, (void **)lbl_1_bss_D0.data + lbl_1_bss_D0.size, 1, &boat, sizeof(void *), 0x1FFFFFFF);
    }
    CharEffectLayerSet(6);
    for (i = 0; i < 2; i++) {
        pt = &lbl_1_bss_EC[i];
        fn_1_11818(pt, 0);
        fn_1_11850(pt);
    }
    lbl_1_bss_EC[0].v[3] = 200.0f;
    lbl_1_bss_EC[1].v[3] = 60.0f;
    lbl_1_bss_EC[0].v[0] = 0.0f;
    lbl_1_bss_EC[0].v[1] = 200.0;
    lbl_1_bss_EC[0].v[2] = -1500.0;
    lbl_1_bss_EC[1].v[0] = 0.0f;
    lbl_1_bss_EC[1].v[1] = 0.0;
    lbl_1_bss_EC[1].v[2] = 1200.0;
    fn_1_18F10(0, fn_1_6194);
    race = fn_1_E6E0(sizeof(M777_RACE));
    if (race) {
        p = race;
        fn_1_13C90(&p->recv);
        fn_1_1854C(&p->listener, 1);
        p->recv.vtbl = lbl_1_data_260;
        p->listener.vtbl = lbl_1_data_260 + 4;
        fn_1_13D98(&p->recv, 0);
        race = p;
    }
    lbl_1_bss_DC = -1;
}

static inline M777_ROWER *M777_RowerNew(s32 playerNo)
{
    M777_ROWER *rower = fn_1_E6E0(sizeof(M777_ROWER));
    if (rower) {
        M777_ROWER *r = rower;
        s32 frames;
        fn_1_20754(&r->player, playerNo, 4);
        fn_1_12C(&r->flag);
        fn_1_7194(&r->wave, 0.0f, 1.0f, 0.75f);
        frames = fn_1_380(1);
        r->waveTime = frames;
        fn_1_1D488(&r->player.chr.model, 6);
        fn_1_11FD4(&r->player.chr, (u32 *)lbl_1_rodata_300, 3);
        fn_1_1224C(&r->player.chr, MP7_DATANUM(0xAA0098), 1);
        fn_1_1208C(&r->player.chr, MP7_DATANUM(0xAA0096), HU3D_MOTATTR | 1);
        fn_1_1D0F4(&r->flag.mm.model, HU3D_MOTATTR | 2);
        rower = r;
    }
    return rower;
}

M777_BOAT *fn_1_5340(M777_BOAT *boat, s32 no, s32 *players, HuVecF *pos)
{
    M777_MODEL *model;
    M777_ROWER *rower;
    M777_ROWER *old;
    M777_ROWER *self;
    M777_ROWER *partner;
    M777_INPUT *in;
    M777_INPUT *oldIn;
    M777_TAGPT *pt;
    s32 i;

    fn_1_1854C(&boat->listener, 0);
    boat->listener.vtbl = lbl_1_data_250;
    boat->state = lbl_1_data_204;
    __construct_array(boat->rowers, (void *)fn_1_7060, (void *)fn_1_6FE0, sizeof(M777_ROWER *), 2);
    model = fn_1_E6E0(sizeof(M777_MODEL));
    if (model) {
        model = fn_1_0(model, no);
    }
    boat->model = model;
    boat->finished = 0;
    boat->pos = *pos;
    boat->speed = 0.0f;
    __construct_array(boat->tags, (void *)fn_1_6F5C, (void *)fn_1_115E8, sizeof(M777_TAGPT), 2);
    boat->unk74 = 0.0f;
    boat->unk78 = fn_1_380(fn_1_21CB0(12));
    __construct_array(boat->inputs, (void *)fn_1_6F30, (void *)fn_1_6EB4, sizeof(M777_INPUT *), 2);
    for (i = 0; i < 2; i++) {
        rower = M777_RowerNew(players[i]);
        if (boat->rowers[i] != rower) {
            old = boat->rowers[i];
            if (old) {
                fn_1_1A8(&old->flag, -1);
                fn_1_207BC(&old->player, 0);
                fn_1_E7E0(old);
            }
            boat->rowers[i] = rower;
        }
    }
    for (i = 0; i < 2; i++) {
        self = boat->rowers[i];
        partner = boat->rowers[i ^ 1];
        if (fn_1_208BC(&self->player)) {
            in = fn_1_E6E0(sizeof(M777_COMINPUT));
            if (in) {
                in = &fn_1_1994((M777_COMINPUT *)in, &self->player, &partner->player, boat)->base;
            }
        } else {
            in = fn_1_E6E0(sizeof(M777_PADINPUT));
            if (in) {
                in = &fn_1_1798((M777_PADINPUT *)in, &self->player.playerNo, &partner->player.playerNo, boat)->base;
            }
        }
        if (boat->inputs[i] != in) {
            oldIn = boat->inputs[i];
            if (oldIn) {
                ((M777_INPUT *(*)(M777_INPUT *, s16))oldIn->vtbl[2])(oldIn, 1);
            }
            boat->inputs[i] = in;
        }
    }
    for (i = 0; i < 2; i++) {
        pt = &boat->tags[i];
        fn_1_11818(pt, 0);
        pt->v[3] = 100.0f;
        fn_1_11864(pt);
    }
    return boat;
}

M777_BOAT *fn_1_575C(M777_BOAT *boat, s16 del)
{
    if (boat) {
        boat->listener.vtbl = lbl_1_data_250;
        __destroy_arr(boat->inputs, (void *)fn_1_6EB4, sizeof(M777_INPUT *), 2);
        __destroy_arr(boat->tags, (void *)fn_1_115E8, sizeof(M777_TAGPT), 2);
        if (&boat->model) {
            fn_1_C4(boat->model, 1);
        }
        __destroy_arr(boat->rowers, (void *)fn_1_6FE0, sizeof(M777_ROWER *), 2);
        fn_1_18628(&boat->listener, 0);
        if (del > 0) {
            fn_1_E7E0(boat);
        }
    }
    return boat;
}

void fn_1_5820(M777_BOAT *boat)
{
    M777_CALLPTMF1(boat->state, boat);
    fn_1_5BD8(boat);
    boat->unk78++;
}

/* Sends every boat to the state in *ptmf. */
void fn_1_586C(M777_PTMF *ptmf)
{
    M777_PTMF func = *ptmf;
    M777_BOAT **it;
    M777_BOAT **end = (M777_BOAT **)lbl_1_bss_D0.data + lbl_1_bss_D0.size;
    for (it = lbl_1_bss_D0.data; it != end; it++) {
        M777_CALLPTMF1(func, *it);
    }
}

/* Waiting: the rowers settle with no input. */
void fn_1_597C(M777_BOAT *boat)
{
    fn_1_47E4(boat->rowers[0], 0.0f);
    fn_1_47E4(boat->rowers[1], 0.0f);
}

/* Start: reset both inputs and race. */
void fn_1_59E4(M777_BOAT *boat)
{
    ((void (*)(M777_INPUT *))boat->inputs[0]->vtbl[3])(boat->inputs[0]);
    ((void (*)(M777_INPUT *))boat->inputs[1]->vtbl[3])(boat->inputs[1]);
    M777_SETSTATE(boat, lbl_1_data_210);
}

/* Racing: each rower pulls from their input; the boat gains half the sum. */
void fn_1_5A84(M777_BOAT *boat)
{
    M777_INPUT *in;
    M777_ROWER *rower;
    float pull0;
    float pull1;
    float pull;
    float speed;
    float s;

    in = boat->inputs[0];
    rower = boat->rowers[0];
    pull0 = fn_1_47E4(rower, ((float (*)(M777_INPUT *))in->vtbl[4])(in));
    in = boat->inputs[1];
    rower = boat->rowers[1];
    pull1 = fn_1_47E4(rower, ((float (*)(M777_INPUT *))in->vtbl[4])(in));
    pull = (pull0 + pull1) * 0.5;
    speed = boat->speed + pull * lbl_1_bss_124;
    s = speed < lbl_1_bss_128 ? speed : lbl_1_bss_128;
    boat->speed = s;
}

/* Where the two rowers sit in the boat. */
HuVecF lbl_1_data_21C[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
u32 lbl_1_data_234 = 0;
s8 lbl_1_bss_130;

/* Moves the boat, drops splashes behind it, rocks it and places the rowers and the
   camera's look-at points. */
void fn_1_5BD8(M777_BOAT *boat)
{
    float oldX;
    float step;
    float slow;
    float wake;
    float roll;
    float pitch;
    float r0;
    float r1;
    Mtx mtx;
    Mtx tmp;
    HuVecF pos;
    M777_ROWER *rower;
    HuVecF *ofs;
    s32 i;

    oldX = boat->pos.x;
    step = boat->speed < lbl_1_bss_128 ? boat->speed : lbl_1_bss_128;
    boat->pos.x += step;
    slow = boat->speed - lbl_1_bss_12C;
    boat->speed = slow > 0.0f ? slow : 0.0f;
    wake = 180.0f;
    boat->unk74 += (boat->pos.x - oldX) + wake / fn_1_1144(fn_1_21D6C(1.8f, 3.0f));
    if (boat->unk74 > wake) {
        boat->unk74 -= wake;
        fn_1_2254(&boat->pos, 100.0 * (-2.5 - fn_1_21D34(0.5f)));
    }
    roll = 5.0 * cos(boat->unk78 / fn_1_2CC(4.0) * fn_1_1130(1.0));
    pitch = 2.0 * sin(boat->unk78 / fn_1_2CC(6.0) * fn_1_1130(1.0));
    PSMTXRotRad(mtx, 'y', -1.5707964f);
    PSMTXRotRad(tmp, 'x', 0.017453292f * roll);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXRotRad(tmp, 'z', 0.017453292f * pitch);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXTransApply(mtx, mtx, boat->pos.x, boat->pos.y, boat->pos.z);
    fn_1_1D674(boat->model, mtx);
    if (!lbl_1_bss_130) {
        lbl_1_data_21C[0].z = 60.0f;
        lbl_1_data_21C[1].z = -75.0f;
        lbl_1_bss_130 = 1;
    }
    for (i = 0; i < 2; i++) {
        ofs = &lbl_1_data_21C[i];
        PSMTXTrans(tmp, ofs->x, ofs->y, ofs->z);
        PSMTXConcat(mtx, tmp, tmp);
        rower = boat->rowers[i];
        fn_1_1D674(&rower->player.chr.model, tmp);
        fn_1_1D674(&rower->flag.mm.model, tmp);
        pos = lbl_1_rodata_318;
        pos.y = 50.0f;
        PSMTXMultVec(tmp, &pos, &pos);
        fn_1_C988(1, fn_1_20884(&rower->player), &pos);
    }
    r0 = boat->tags[0].v[3];
    r1 = boat->tags[1].v[3];
    boat->tags[0].v[0] = boat->pos.x - (300.0 - r0);
    boat->tags[0].v[1] = boat->pos.y + 0.75 * r0;
    boat->tags[0].v[2] = boat->pos.z;
    boat->tags[1].v[0] = boat->pos.x + (300.0 - r1);
    boat->tags[1].v[1] = boat->pos.y + 0.75 * r1;
    boat->tags[1].v[2] = boat->pos.z;
}

/* Runs before the objects each frame. */
void fn_1_6194(void)
{
    fn_1_61D0();
    fn_1_6314();
}

/* Sort order: the boat further along first. */
BOOL fn_1_61B8(M777_BOAT *a, M777_BOAT *b)
{
    return a->pos.x > b->pos.x;
}

/* Keeps the camera's points at the lead boat and halfway to the last. */
void fn_1_61D0(void)
{
    u32 num;
    float last;
    float first;

    if (lbl_1_bss_DC < 0 && lbl_1_bss_D0.size) {
        num = lbl_1_bss_D0.size;
        fn_1_78BC((void **)lbl_1_bss_D0.data, (void **)lbl_1_bss_D0.data + lbl_1_bss_D0.size, (M777_LESSFN)fn_1_61B8);
        last = ((M777_BOAT **)lbl_1_bss_D0.data)[lbl_1_bss_D0.size - 1]->pos.x;
        first = ((M777_BOAT **)lbl_1_bss_D0.data)[0]->pos.x;
        lbl_1_bss_EC[0].v[0] = first;
        lbl_1_bss_EC[1].v[0] = (last + first) * 0.5;
    }
}

/* Once a boat crosses the line, picks the winner among those over it. */
void fn_1_6314(void)
{
    M777_VECTOR over;
    u32 num;
    s32 i;
    s32 winner;

    if (lbl_1_bss_DC >= 0 || lbl_1_bss_D0.size == 0) {
        return;
    }
    num = lbl_1_bss_D0.size;
    over.cap = 0;
    over.size = 0;
    over.data = NULL;
    fn_1_709C(&over, num, &lbl_1_data_234);
    over.size = 0;
    for (i = 0; i < (s32)num; i++) {
        if (((M777_BOAT **)lbl_1_bss_D0.data)[i]->pos.x >= lbl_1_bss_B0) {
            M777_VectorInsert(&over, (void **)over.data + over.size, 1, &i, sizeof(void *), 0x1FFFFFFF);
        }
    }
    if (over.size == 0) {
        if (over.data) {
            fn_1_E7E0(over.data);
        }
        return;
    }
    winner = ((s32 *)over.data)[fn_1_21CB0(over.size)];
    lbl_1_bss_DC = winner;
    ((M777_BOAT **)lbl_1_bss_D0.data)[lbl_1_bss_DC]->finished = 1;
    for (i = 0; i < 2; i++) {
        fn_1_11828(&lbl_1_bss_EC[i]);
    }
    fn_1_140B0(0, 2, 0.0f);
    if (over.data) {
        fn_1_E7E0(over.data);
    }
}

M777_VECTOR *fn_1_6544(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_65D8(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_PTMF lbl_1_data_1C8 = { 0, -1, fn_1_59E4 };
M777_PTMF lbl_1_data_1D4 = { 0, -1, fn_1_6664 };
M777_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_6720 };
M777_PTMF lbl_1_data_1EC = { 0, -1, fn_1_6890 };
M777_PTMF lbl_1_data_204 = { 0, -1, fn_1_597C };
M777_PTMF lbl_1_data_210 = { 0, -1, fn_1_5A84 };
M777_PTMF lbl_1_data_238 = { 0, -1, fn_1_597C };
M777_PTMF lbl_1_data_244 = { 0, -1, fn_1_696C };
void *lbl_1_data_250[4] = { NULL, NULL, fn_1_575C, fn_1_5820 };

/* Time up: stop rowing. */
void fn_1_6664(M777_BOAT *boat)
{
    float s = boat->speed < lbl_1_bss_128 ? boat->speed : lbl_1_bss_128;
    boat->speed = s;
    M777_SETSTATE(boat, lbl_1_data_238);
}

/* Someone finished: the winners cheer and the camera stops following the others. */
void fn_1_6720(M777_BOAT *boat)
{
    s32 i;
    float s;

    if (boat->finished) {
        boat->tags[1].v[3] = 400.0f;
        for (i = 0; i < 2; i++) {
            fn_1_1BC1C(boat->rowers[i]->player.playerNo);
        }
    } else {
        for (i = 0; i < 2; i++) {
            fn_1_11828(&boat->tags[i]);
        }
    }
    s = boat->speed < lbl_1_bss_128 ? boat->speed : lbl_1_bss_128;
    boat->speed = s;
    M777_SETSTATE(boat, lbl_1_data_238);
}

/* The winners' victory motion. */
void fn_1_6890(M777_BOAT *boat)
{
    s32 i;
    if (boat->finished) {
        for (i = 0; i < 2; i++) {
            fn_1_1215C(&boat->rowers[i]->player.chr, MP7_DATANUM(0xAA0098), fn_1_2CC(0.1), 0.0f, HU3D_MOTATTR | 1);
        }
        M777_SETSTATE(boat, lbl_1_data_244);
    }
}

void fn_1_696C(M777_BOAT *boat) { }

void *lbl_1_data_260[9] = { NULL, NULL, fn_1_6970, fn_1_69F0, NULL, NULL, fn_1_78B4, fn_1_78AC, fn_1_6EB0 };

M777_RACE *fn_1_6970(M777_RACE *race, s16 del)
{
    if (race) {
        race->recv.vtbl = lbl_1_data_260;
        race->listener.vtbl = lbl_1_data_260 + 4;
        fn_1_18628(&race->listener, 0);
        fn_1_13CAC(&race->recv, 0);
        if (del > 0) {
            fn_1_E7E0(race);
        }
    }
    return race;
}

static inline void M777_BoatsState(M777_PTMF *state)
{
    M777_PTMF func = *state;
    M777_BOAT **it;
    M777_BOAT **end = (M777_BOAT **)lbl_1_bss_D0.data + lbl_1_bss_D0.size;
    for (it = lbl_1_bss_D0.data; it != end; it++) {
        M777_CALLPTMF1(func, *it);
    }
}

/* Game events: 1 start, 2 a boat finished, 3 time up, 4 the result. */
void fn_1_69F0(M777_RACE *race, M777_EVMSG *msg)
{
    switch (msg->p1) {
        case 1:
            M777_BoatsState(&lbl_1_data_1C8);
            break;
        case 3:
            M777_BoatsState(&lbl_1_data_1D4);
            break;
        case 2:
            M777_BoatsState(&lbl_1_data_1E0);
            break;
        case 4:
            M777_BoatsState(&lbl_1_data_1EC);
            break;
    }
}

void fn_1_6EB0(M777_RACE *race) { }

/* auto_ptr<M777_INPUT> destructor. */
M777_INPUT **fn_1_6EB4(M777_INPUT **ptr, s16 del)
{
    M777_INPUT *in;
    if (ptr) {
        in = *ptr;
        if (in) {
            in = ((M777_INPUT *(*)(M777_INPUT *, s16))in->vtbl[2])(in, 1);
        }
        if (del > 0) {
            fn_1_E7E0(ptr);
        }
    }
    return ptr;
}

M777_INPUT **fn_1_6F30(M777_INPUT **ptr)
{
    fn_1_708C(ptr, NULL);
    return ptr;
}

M777_TAGPT *fn_1_6F5C(M777_TAGPT *pt)
{
    return fn_1_11354(pt, 0);
}

/* auto_ptr<M777_MODEL> destructor. */
M777_MODEL **fn_1_6F88(M777_MODEL **ptr, s16 del)
{
    if (ptr) {
        fn_1_C4(*ptr, 1);
        if (del > 0) {
            fn_1_E7E0(ptr);
        }
    }
    return ptr;
}

/* auto_ptr<M777_ROWER> destructor. */
M777_ROWER **fn_1_6FE0(M777_ROWER **ptr, s16 del)
{
    M777_ROWER *rower;
    if (ptr) {
        rower = *ptr;
        if (rower) {
            fn_1_1A8(&rower->flag, -1);
            fn_1_207BC(&rower->player, 0);
            fn_1_E7E0(rower);
        }
        if (del > 0) {
            fn_1_E7E0(ptr);
        }
    }
    return ptr;
}

M777_ROWER **fn_1_7060(M777_ROWER **ptr)
{
    fn_1_7094(ptr, NULL);
    return ptr;
}

void fn_1_708C(M777_INPUT **ptr, M777_INPUT *in)
{
    *ptr = in;
}

void fn_1_7094(M777_ROWER **ptr, M777_ROWER *rower)
{
    *ptr = rower;
}

/* vector<u32>(num, *value) into an empty vector. */
void fn_1_709C(M777_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M777_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_E6E0(2 * (num * 4));
    if (data == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

M777_WRAP *fn_1_7194(M777_WRAP *w, float a, float b, float value)
{
    w->min = a < b ? a : b;
    w->max = a > b ? a : b;
    w->range = w->max - w->min;
    w->value = fn_1_7478(w, value);
    return w;
}

void fn_1_7284(M777_WRAP *w, float value)
{
    w->value = fn_1_7478(w, value);
}

void fn_1_72C0(M777_WRAP *w, float delta)
{
    w->value = fn_1_7478(w, w->value + delta);
}

BOOL fn_1_7304(M777_WRAP *w, float value)
{
    return w->value == fn_1_7478(w, value);
}

/* Shortest signed distance from the current value to value. */
float fn_1_734C(M777_WRAP *w, float value)
{
    float cur = fn_1_7478(w, w->value);
    float d = fn_1_7478(w, value) - cur;
    float ad = fn_1_7734(d);
    float res;
    s32 sign;

    if (ad < w->range * 0.5f) {
        res = d;
    } else {
        if (d < 0.0f) {
            sign = 1;
        } else {
            sign = -1;
        }
        res = (w->range - ad) * sign;
    }
    return res;
}

float fn_1_7478(M777_WRAP *w, float x)
{
    if (x < w->min) {
        return w->max - (float)fmod(w->min - x, w->range);
    } else if (x >= w->max) {
        return w->min + (float)fmod(x - w->max, w->range);
    } else {
        return x;
    }
}

float fn_1_7514(M777_WRAP *w)
{
    return w->value;
}

/* Shortest signed distance from a to b. */
float fn_1_751C(M777_WRAP *w, float a, float b)
{
    float wb;
    float wa;
    float d;
    float ad;
    float res;
    s32 sign;

    if (b < w->min) {
        wb = w->max - (float)fmod(w->min - b, w->range);
    } else if (b >= w->max) {
        wb = w->min + (float)fmod(b - w->max, w->range);
    } else {
        wb = b;
    }
    if (a < w->min) {
        wa = w->max - (float)fmod(w->min - a, w->range);
    } else if (a >= w->max) {
        wa = w->min + (float)fmod(a - w->max, w->range);
    } else {
        wa = a;
    }
    d = wb - wa;
    ad = d < 0.0f ? -d : d;
    if (ad < w->range * 0.5f) {
        res = d;
    } else {
        if (d < 0.0f) {
            sign = 1;
        } else {
            sign = -1;
        }
        res = (w->range - ad) * sign;
    }
    return res;
}

float fn_1_7734(float x)
{
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

/* At exit: the camera's two look-at points. */
void fn_1_7754(void)
{
    __destroy_arr(lbl_1_bss_EC, (void *)fn_1_115E8, sizeof(M777_TAGPT), 2);
}

M777_VECTOR *fn_1_778C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_7820(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* Thunks for the listener at 0x4. */
#ifdef __MWERKS__
asm void fn_1_78AC(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_6EB0
}

asm void fn_1_78B4(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_6970
}
#else
void fn_1_78AC(M777_LISTENER *listener)
{
    fn_1_6EB0((M777_RACE *)((u8 *)listener - offsetof(M777_RACE, listener)));
}

M777_RACE *fn_1_78B4(M777_LISTENER *listener, s16 del)
{
    return fn_1_6970((M777_RACE *)((u8 *)listener - offsetof(M777_RACE, listener)), del);
}
#endif

/* A second copy of std::sort for the boats (see fn_1_1168). */
s32 lbl_1_bss_134;
s8 lbl_1_bss_138;

void fn_1_78BC(void **first, void **last, M777_LESSFN comp)
{
    s32 num;
    void **a;
    void **b;
    void **c;
    void **i;
    void **j;
    void *tmp;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_7DBC(first, last, comp);
            return;
        }
        if (!lbl_1_bss_138) {
            lbl_1_bss_134 = -4;
            lbl_1_bss_138 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_134 % 5);
        if (++lbl_1_bss_134 >= 5) {
            lbl_1_bss_134 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_134 % 5);
        if (++lbl_1_bss_134 >= 5) {
            lbl_1_bss_134 = -4;
        }
        c = last - 1;
        fn_1_7C9C(a, b, c, comp);
        i = first;
        j = c;
        while (comp(*i, *c)) {
            i++;
        }
        while (--j != i && !comp(*j, *c)) { }
        if (i < j) {
            tmp = *i;
            *i = *j;
            *j = tmp;
            i++;
            for (;;) {
                while (comp(*i, *c)) {
                    i++;
                }
                while (!comp(*--j, *c)) { }
                if (i >= j) {
                    break;
                }
                tmp = *i;
                *i = *j;
                *j = tmp;
                i++;
            }
        }
        if (i == first) {
            /* Everything was >= the pivot: split off the run equal to it. */
            tmp = *i;
            *i = *c;
            *c = tmp;
            i++;
            j = last;
            if (!comp(*first, *--j)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                }
            }
            if (i < j) {
                for (;;) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) { }
                    if (i >= j) {
                        break;
                    }
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_78BC(first, i, comp);
            first = i;
        } else {
            fn_1_78BC(i, last, comp);
            last = i;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_7C9C(void **a, void **b, void **c, M777_LESSFN comp)
{
    u8 aLeC = !comp(*c, *a);
    u8 cLeB = !comp(*b, *c);
    void *tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (comp(*b, *a)) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    } else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* Selection sort. */
void fn_1_7DBC(void **first, void **last, M777_LESSFN comp)
{
    void **end;
    void **it;
    void **min;
    void *tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (min != last) {
            for (it = min + 1; it != last; it++) {
                if (comp(*it, *min)) {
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

s32 lbl_1_bss_A8;
s32 lbl_1_bss_AC;
float lbl_1_bss_B0; /* the finish line */
float lbl_1_bss_B4;
s32 lbl_1_bss_B8;
s32 lbl_1_bss_BC;
s32 lbl_1_bss_C0;
M777_DTORLINK lbl_1_bss_C4;
M777_VECTOR lbl_1_bss_D0; /* the boats */
s32 lbl_1_bss_DC; /* the winning boat, -1 while racing */
M777_DTORLINK lbl_1_bss_E0;
M777_TAGPT lbl_1_bss_EC[2]; /* the camera's look-at points */
float lbl_1_bss_124; /* rowing acceleration */
float lbl_1_bss_128; /* top speed */
float lbl_1_bss_12C; /* drag */

void fn_1_7E78(void)
{
    M777_VECTOR *vec;

    lbl_1_bss_A8 = fn_1_354(5);
    lbl_1_bss_AC = 1800;
    lbl_1_bss_B0 = 5700.0f;
    lbl_1_bss_B4 = 0.27240694f;
    lbl_1_bss_B8 = 120;
    lbl_1_bss_BC = 210;
    lbl_1_bss_C0 = 210;
    lbl_1_data_198[0].y = 20.0f;
    lbl_1_data_198[0].z = 750.0f;
    lbl_1_data_198[1].y = 20.0f;
    lbl_1_data_198[1].z = 250.0f;
    lbl_1_data_198[2].y = 20.0f;
    lbl_1_data_198[2].z = -250.0f;
    lbl_1_data_198[3].y = 20.0f;
    lbl_1_data_198[3].z = -750.0f;
    vec = &lbl_1_bss_D0;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_E510(&lbl_1_bss_D0, (void (*)(void *, s32))fn_1_778C, &lbl_1_bss_C4);
    __construct_array(lbl_1_bss_EC, (void *)fn_1_6F5C, (void *)fn_1_115E8, sizeof(M777_TAGPT), 2);
    fn_1_E510(NULL, (void (*)(void *, s32))fn_1_7754, &lbl_1_bss_E0);
    lbl_1_bss_124 = fn_1_3260(0.25);
    lbl_1_bss_128 = fn_1_3260(5.0);
    lbl_1_bss_12C = fn_1_3260(0.04);
}

u32 lbl_1_data_2D0 = 0;

/* Water mesh colors (RGBA4) and the ripple tint. */
static const u16 lbl_1_rodata_4A0[2] = { 0x5740, 0x00F4 };
static const GXColor lbl_1_rodata_4A4 = { 0x40, 0x48, 0x24, 0x2C };

M777_WATER *fn_1_80D8(M777_WATER *water)
{
    M777_WATER *base;
    u32 size;
    M777_VECTOR *vec;

    base = water;
    fn_1_1854C(&base->listener, 5);
    fn_1_1AAE0(&base->hook);
    base->listener.vtbl = lbl_1_data_D0;
    base->hook.vtbl = lbl_1_data_D0 + 4;
    lbl_1_bss_50 = water;
    water->listener.vtbl = lbl_1_data_2D4;
    water->hook.vtbl = lbl_1_data_2D4 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    vec = &water->screenBuf;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_912C(vec, size, &lbl_1_data_2D0);
    vec = &water->rippleBuf;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    water->scrollX = 0.0f;
    water->scrollY = 0.0f;
    fn_1_D278(MP7_DATANUM(0x9B0013));
    fn_1_1D488(&water->hook.model, 4);
    PSMTXIdentity(water->mtx[0]);
    PSMTXIdentity(water->mtx[1]);
    PSMTXIdentity(water->mtx[2]);
    PSMTXIdentity(water->mtx[3]);
    fn_1_1ABEC(&water->screenTex, water->screenBuf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 1, 0);
    fn_1_1C330(&water->rippleTex, fn_1_D278(MP7_DATANUM(0x9B0012)), &water->rippleBuf, 0);
    return water;
}

M777_VECTOR *fn_1_8298(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_832C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_WATER *fn_1_83B8(M777_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_2D4;
        water->hook.vtbl = lbl_1_data_2D4 + 4;
        if (&water->rippleBuf && &water->rippleBuf && &water->rippleBuf && M777_VecData(&water->rippleBuf)) {
            M777_VecFree(&water->rippleBuf);
        }
        if (&water->screenBuf && &water->screenBuf && &water->screenBuf && M777_VecData(&water->screenBuf)) {
            M777_VecFree(&water->screenBuf);
        }
        if (&water->screenTex) {
            lbl_1_bss_50 = NULL;
        }
        if (water) {
            water->listener.vtbl = lbl_1_data_D0;
            water->hook.vtbl = lbl_1_data_D0 + 4;
            fn_1_1AB34(&water->hook, 0);
            fn_1_18628(&water->listener, 0);
        }
        if (del > 0) {
            fn_1_E7E0(water);
        }
    }
    return water;
}

/* The camera's position and how far the water reaches (1.6 times the far plane). */
void fn_1_8508(HuVecF *pos, float *far)
{
    HuVecF tmp;
    float near;

    Hu3DCameraPosGet(1, pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &near, &near, far);
    *far *= 1.6;
}

/* Keeps the water plane under the camera and scrolls the ripple layers. */
void fn_1_8578(M777_WATER *water)
{
    HuVecF pos;
    HuVecF tmp;
    float far;
    float near;
    float scale;

    Hu3DCameraPosGet(1, &pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &near, &near, &far);
    far *= 1.6;
    PSMTXScale(water->mtx[0], far, 1.0f, far);
    PSMTXTransApply(water->mtx[0], water->mtx[0], pos.x, lbl_1_bss_154, pos.z);
    water->scrollX -= lbl_1_bss_150 / fn_1_380(7);
    water->scrollY -= lbl_1_bss_150 / fn_1_380(17);
    scale = far / lbl_1_bss_150;
    PSMTXScale(water->mtx[1], -scale, -scale, 1.0f);
    PSMTXTransApply(water->mtx[1], water->mtx[1], -(pos.x + 0.5 * water->scrollX) / lbl_1_bss_150, -(pos.z + 0.8 * water->scrollY) / lbl_1_bss_150, 0.0f);
    PSMTXScale(water->mtx[2], scale, scale, 1.0f);
    PSMTXTransApply(water->mtx[2], water->mtx[2], (pos.x - water->scrollX) / lbl_1_bss_150, (pos.z + water->scrollY) / lbl_1_bss_150, 0.0f);
    PSMTXScale(water->mtx[3], scale, scale, 1.0f);
    PSMTXTransApply(water->mtx[3], water->mtx[3], pos.x / lbl_1_bss_150, pos.z / lbl_1_bss_150, 0.0f);
}

/* Copies the frame drawn so far into the screen texture. */
void fn_1_8838(M777_WATER *water)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(M777_VecData(&water->screenBuf), GX_FALSE);
    GXPixModeSync();
}

/* Screen texture projected from the camera. */
void fn_1_88B8(M777_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx)
{
    float fov;
    float tmp;
    Mtx texM;

    fn_1_1AD4C(&water->screenTex, texMap);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(texM, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *mtx, texM);
    GXLoadTexMtxImm(texM, texMtx, GX_MTX3x4);
}

void fn_1_8970(M777_WATER *water, s32 texMap, s32 texMtx)
{
    fn_1_1AD4C(&water->rippleTex, texMap);
    GXLoadTexMtxImm(water->mtx[2], texMtx, GX_MTX2x4);
}

void fn_1_89BC(M777_WATER *water, s32 texMap, s32 texMtx)
{
    fn_1_D354(MP7_DATANUM(0x9B0013), 0, texMap, 1, 1);
    GXLoadTexMtxImm(water->mtx[3], texMtx, GX_MTX2x4);
}

void fn_1_8A14(M777_WATER *water, s32 stage, s32 texMap, s32 texCoord)
{
    GXSetIndTexOrder(stage, texCoord, texMap);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

/* Inline copies of the four helpers above, as the draw function expands them. */
static inline void M777_WaterCopyScreen(M777_WATER *water)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(M777_VecData(&water->screenBuf), GX_FALSE);
    GXPixModeSync();
}

static inline void M777_WaterScreenTex(M777_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx)
{
    float fov;
    float tmp;
    Mtx texM;

    fn_1_1AD4C(&water->screenTex, texMap);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(texM, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *mtx, texM);
    GXLoadTexMtxImm(texM, texMtx, GX_MTX3x4);
}

static inline void M777_WaterRippleTex(M777_WATER *water, s32 texMap, s32 texMtx)
{
    fn_1_1AD4C(&water->rippleTex, texMap);
    GXLoadTexMtxImm(water->mtx[2], texMtx, GX_MTX2x4);
}

static inline void M777_WaterRipple2Tex(M777_WATER *water, s32 texMap, s32 texMtx)
{
    fn_1_D354(MP7_DATANUM(0x9B0013), 0, texMap, 1, 1);
    GXLoadTexMtxImm(water->mtx[3], texMtx, GX_MTX2x4);
}

static const float lbl_1_rodata_4E4[3][2][3] = {
    { { 0.015f, 0.0f, 0.0f }, { 0.0f, 0.015f, 0.0f } },
    { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
    { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
};

/* Draws the water: the screen copy bent by two scrolling ripple layers. */
void fn_1_8A64(M777_WATER *water, Mtx *view)
{
    Mtx mv;

    PSMTXConcat(*view, water->mtx[0], mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    M777_WaterCopyScreen(water);
    M777_WaterScreenTex(water, GX_TEXMAP0, GX_TEXMTX0, &mv);
    M777_WaterRippleTex(water, GX_TEXMAP1, GX_TEXMTX1);
    M777_WaterRipple2Tex(water, GX_TEXMAP2, GX_TEXMTX2);
    GXLoadTexMtxImm(water->mtx[1], GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])lbl_1_rodata_4E4[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])lbl_1_rodata_4E4[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float (*)[3])lbl_1_rodata_4E4[2], 0);
    GXSetNumIndStages(2);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexOrder(GX_INDTEXSTAGE1, GX_TEXCOORD3, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE1, GX_ITS_1, GX_ITS_1);
    GXSetTevKColor(GX_KCOLOR0, lbl_1_rodata_4A4);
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
    fn_1_9020(water);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

/* The water mesh: a fan of 31 vertices. */
static GXVtxDescList lbl_1_rodata_52C[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};

static GXVtxAttrFmtList lbl_1_rodata_54C[5] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL },
};

static const s16 lbl_1_rodata_5A0[90] ATTRIBUTE_ALIGN(32) = {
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

static const s16 lbl_1_rodata_660[60] ATTRIBUTE_ALIGN(32) = {
    8192, 8192, 8192, 16384, 6430, 16192, 4752, 15626,
    3234, 14713, 1948, 13495, 954, 12029, 298, 10383,
    12, 8635, 107, 6866, 581, 5159, 1411, 3594,
    2558, 2244, 3968, 1172, 5576, 428, 7306, 48,
    9077, 48, 10807, 428, 12415, 1172, 13825, 2244,
    14972, 3594, 15802, 5159, 16276, 6866, 16371, 8635,
    16085, 10383, 15429, 12029, 14435, 13495, 13149, 14713,
    11631, 15626, 9953, 16192,
};

static const u8 lbl_1_rodata_6E0[0x60] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x01, 0x02,
    0x03, 0x01, 0x03, 0x04, 0x01, 0x04, 0x05, 0x01, 0x05, 0x06, 0x01, 0x06,
    0x07, 0x01, 0x07, 0x08, 0x01, 0x08, 0x09, 0x01, 0x09, 0x0A, 0x01, 0x0A,
    0x0B, 0x01, 0x0B, 0x0C, 0x01, 0x0C, 0x0D, 0x01, 0x0D, 0x0E, 0x01, 0x0E,
    0x0F, 0x01, 0x0F, 0x10, 0x01, 0x10, 0x11, 0x01, 0x11, 0x12, 0x01, 0x12,
    0x13, 0x01, 0x13, 0x14, 0x01, 0x14, 0x15, 0x01, 0x15, 0x16, 0x01, 0x16,
    0x17, 0x01, 0x17, 0x18, 0x01, 0x18, 0x19, 0x01, 0x19, 0x1A, 0x01, 0x1A,
    0x1B, 0x01, 0x1B, 0x1C, 0x01, 0x1C, 0x1D, 0x01, 0x1D, 0x01, 0x01, 0x01,
};

void fn_1_9020(M777_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv(lbl_1_rodata_52C);
    GXSetVtxAttrFmtv(GX_VTXFMT0, lbl_1_rodata_54C);
    GXSetArray(GX_VA_POS, lbl_1_rodata_5A0, 6);
    GXSetArray(GX_VA_CLR0, lbl_1_rodata_4A0, 2);
    GXSetArray(GX_VA_TEX0, lbl_1_rodata_660, 4);
    GXCallDisplayList(lbl_1_rodata_6E0, 0x60);
}

M777_VECTOR *fn_1_90A8(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

static inline u32 M777_VecMaxU8(M777_VECTOR *vec)
{
    return (u32)-1;
}

/* vector<u8>(num, *value) into an empty vector. */
void fn_1_912C(M777_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > M777_VecMaxU8(vec)) {
        fprintf(M777_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_E6E0(num);
    if (data == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}

s32 lbl_1_bss_140;
s32 lbl_1_bss_144;
float lbl_1_bss_148;
float lbl_1_bss_14C;
float lbl_1_bss_150;
float lbl_1_bss_154;

void fn_1_9224(void)
{
    static const float lbl_1_rodata_748[3][2] = { { 1200.0f, 0.0f }, { 1.75f, 0.0f }, { 2.125f, 0.0f } };

    lbl_1_bss_140 = fn_1_354(5);
    lbl_1_bss_144 = 1800;
    lbl_1_bss_148 = 5700.0f;
    lbl_1_bss_14C = 0.27240694f;
    lbl_1_bss_150 = lbl_1_rodata_748[0][0];
    lbl_1_bss_154 = 0.0f;
}

void *fn_1_92C4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_50 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

#ifdef __MWERKS__
asm void fn_1_9320(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8A64
}

asm void fn_1_9328(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_83B8
}
#else
void fn_1_9320(M777_HOOKOBJ *hook, Mtx *view)
{
    fn_1_8A64((M777_WATER *)((u8 *)hook - offsetof(M777_WATER, hook)), view);
}

M777_WATER *fn_1_9328(M777_HOOKOBJ *hook, s16 del)
{
    return fn_1_83B8((M777_WATER *)((u8 *)hook - offsetof(M777_WATER, hook)), del);
}
#endif

void *lbl_1_data_2D4[9] = { NULL, NULL, fn_1_83B8, fn_1_8578, NULL, NULL, fn_1_9328, fn_1_9320, fn_1_8A64 };

/* Player order by group (ported from m782, same code): pairs the rowers into boats. */

s32 lbl_1_bss_158;
s8 lbl_1_bss_15C;


static inline void M777_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_9734(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* The first num player slots, ordered by their group. */
void fn_1_9330(s32 *order, s32 num)
{
    M777_GroupOrder(order, num);
}

void fn_1_93E4(s32 *out)
{
    s32 order[4];
    s32 i;

    M777_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_94C0(s32 *out)
{
    s32 order[4];
    s32 i;

    M777_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_959C(s32 *out)
{
    s32 order[4];
    s32 i;

    M777_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* All eight player slots ordered by their group: which two rowers share each boat. */
void fn_1_9678(s32 *order)
{
    M777_GroupOrder(order, 8);
}

/* Quicksort with a jittered median of three; short runs go to a selection sort. */
void fn_1_9734(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M777_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_A19C(first, last);
            return;
        }
        if (!lbl_1_bss_15C) {
            lbl_1_bss_158 = -4;
            lbl_1_bss_15C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_158 % 5);
        if (++lbl_1_bss_158 >= 5) {
            lbl_1_bss_158 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_158 % 5);
        if (++lbl_1_bss_158 >= 5) {
            lbl_1_bss_158 = -4;
        }
        c = last - 1;
        fn_1_9998(a, b, c);
        pred.pivot = c;
        mid = fn_1_9A88(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_9DB4(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_9734(first, mid);
            first = mid;
        }
        else {
            fn_1_9734(mid, last);
            last = mid;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_9998(s32 *a, s32 *b, s32 *c)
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

#define M777_LESS(x, pred) ((x) < *(pred)->pivot)
#define M777_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* partition(first, last, x < pivot) */
s32 *fn_1_9A88(s32 *first, s32 *last, M777_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M777_LESS(*first, pred);
    last--;
    outLast = !M777_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M777_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M777_LESS(*first, pred)) {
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
        while (M777_LESS(*i, pred)) {
            i++;
        }
        while (!M777_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* partition(first, last, !(pivot < x)) */
s32 *fn_1_9DB4(s32 *first, s32 *last, M777_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M777_NOTGREATER(*first, pred);
    last--;
    outLast = !M777_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M777_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M777_NOTGREATER(*first, pred)) {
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
        while (M777_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M777_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* Selection sort. */
void fn_1_A19C(s32 *first, s32 *last)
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

/* The library's heap size (read by lib.c). */
const s32 lbl_1_rodata_290 = 2 * 0x80000;

/* The game's static initialisers, in target order. */

