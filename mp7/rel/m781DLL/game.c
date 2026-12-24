#include "REL/m781DLL.h"
#include "REL/m781DLL_vec.h"

/* m781: game.c. Eight players stand on a round stage (lbl_1_bss_68, one M781_PLOBJ each);
   teams of two unless flag 0x30005 is set (lbl_1_bss_46: everyone for themselves). */

#define M781_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M781_SETSTATE(obj, lbl)      \
    {                                \
        M781_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* Virtual deleting destructor (vtbl[2] of a listener-based object, vtable at 0x8). */
#define M781_VDEL(obj, del) ((void *(*)(void *, s16))((M781_LISTENER *)(obj))->vtbl[2])((obj), (del))


/* An eased value: num frames from from to to. */
typedef struct M781_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M781_EASE;

typedef struct M781_FIELD_s M781_FIELD;

/* The game's systems (lbl_1_bss_90): object manager, stage models, shadow, cameras. */
typedef struct M781_GAMESYS_s {
    M781_GOBJMAN man; /* 0x00 */
    M781_MODEL *models[6]; /* 0x30 */
    M781_SHADOW *shadow; /* 0x48 */
    M781_CAMERA cam; /* 0x4C: the game camera */
    M781_CAMERA cam2; /* 0x70: framing helper */
    M781_DEBUGCAM dbg; /* 0x94 */
    M781_FIELD *field; /* 0xBC: lbl_1_bss_88 */
    M781_EASE camEase; /* 0xC0 */
} M781_GAMESYS;

/* The minigame (vtbl: lbl_1_data_84). */
typedef struct M781_GAME_s {
    M781_MGCORE core; /* 0x000 */
    M781_THREAD thread; /* 0x030 */
    M781_GAMESYS *sys; /* 0x368 */
    M781_TIMER timer; /* 0x36C */
} M781_GAME;

/* A falling spark model (0x14; at most five at once, lbl_1_bss_A8). */
typedef struct M781_SPARK_s {
    M781_LISTENER listener; /* 0x00 */
    M781_MODEL model; /* 0x10 */
} M781_SPARK;

typedef struct M781_PLOBJ_s M781_PLOBJ;

static inline u8 M781_PlDead(M781_PLOBJ *pl);

extern M781_PTMF lbl_1_data_B0;

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_18;
extern float lbl_1_bss_20;
extern u8 lbl_1_bss_44;
extern u8 lbl_1_bss_45;
extern u8 lbl_1_bss_46;
extern s32 lbl_1_bss_48[8];
extern M781_PLOBJ *lbl_1_bss_68[8];
extern M781_FIELD *lbl_1_bss_88;
extern M781_MODEL *lbl_1_bss_8C;
extern M781_GAMESYS *lbl_1_bss_90;
extern s16 lbl_1_bss_94;
extern M781_CAMQUAT *lbl_1_bss_98;
extern M781_CAMQUAT *lbl_1_bss_9C;
extern s32 lbl_1_bss_A8;

extern M781_CAMQUAT lbl_1_data_0;
extern M781_CAMQUAT lbl_1_data_1C;
extern M781_CAMQUAT lbl_1_data_38;
extern s32 lbl_1_data_54[8];
extern void *lbl_1_data_74[];
extern void *lbl_1_data_84[];

double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
M781_GAMESYS *fn_1_FC(M781_GAMESYS *sys);
void fn_1_19C(M781_GAMESYS *sys);
void fn_1_810(void);
float fn_1_A48(float t);
void fn_1_AA0(M781_GAMESYS *sys);
M781_VECTOR *fn_1_C28(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_CBC(M781_VECTOR *vec, s16 del);
M781_GAMESYS *fn_1_D48(M781_GAMESYS *sys, s16 del);
M781_GAME *fn_1_F48(M781_GAME *game);
M781_GAME *fn_1_10D8(M781_GAME *game, s16 del);
void fn_1_1338(M781_GAME *game);
void fn_1_15BC(M781_GAME *game);
BOOL fn_1_17D4(void);
BOOL fn_1_1864(void);
s32 fn_1_1A3C(void);
void fn_1_1CD0(M781_GAME *game);
void fn_1_244C(M781_GAME *game);
void fn_1_2470(HuVecF *pos);
M781_SPARK *fn_1_25C4(M781_SPARK *spark, s16 del);
void fn_1_2668(M781_SPARK *spark);
void fn_1_2AE0(M781_EASE *ease, float to, s32 num);
void fn_1_2B24(M781_EASE *ease, float from, float to, s32 num);
float fn_1_2B58(M781_EASE *ease);
void fn_1_2C38(void);
float fn_1_2C7C(float frames);

/* A state: its name and update, enter and leave handlers. */
typedef struct M781_STATEDEF_s {
    char *name; /* 0x00 */
    M781_PTMF update; /* 0x04 */
    M781_PTMF enter; /* 0x10 */
    M781_PTMF leave; /* 0x1C */
} M781_STATEDEF;

typedef struct M781_STATEPAIR_s {
    s32 key;
    M781_STATEDEF def;
} M781_STATEPAIR;

/* A state machine: map<s32, M781_STATEDEF>, the current state and the object it drives. */
typedef struct M781_SM_s {
    void *owner; /* 0x00 */
    s32 cur; /* 0x04: -1 before the first change */
    M781_TREE map; /* 0x08 */
} M781_SM;

/* A player on the stage (0x11C, lbl_1_bss_68; event id 1, vtbl lbl_1_data_154). States: 0 idle
   (on the field), 1 walk (unused), 2 die (falling off), 3 demo (the line-up at the end). */
struct M781_PLOBJ_s {
    M781_LISTENER listener; /* 0x000 */
    s32 no; /* 0x010: 0-7, pairs are teams */
    M781_PLAYER *player; /* 0x014 */
    M781_MODEL model; /* 0x018: MP7_DATANUM(0x9F0004) + no */
    M781_MODEL model2; /* 0x01A: MP7_DATANUM(0x9F000D) */
    HuVecF pos; /* 0x01C */
    HuVecF oldPos; /* 0x028 */
    HuVecF normal; /* 0x034: the field's normal under the player */
    M781_TAGPT tag; /* 0x040: for the shadow */
    M781_TAGPT tag2; /* 0x05C */
    Quaternion rot; /* 0x078: tilt to the field */
    Quaternion spin; /* 0x088: tumble per frame while falling */
    u32 unk98; /* 0x098 */
    Mtx ofs; /* 0x09C */
    float targetYaw; /* 0x0CC */
    float yaw; /* 0x0D0 */
    HuVecF vel; /* 0x0D4 */
    HuVecF push; /* 0x0E0: impulse from bumps, added next frame */
    float stickX; /* 0x0EC */
    float stickY; /* 0x0F0 */
    float stickLen; /* 0x0F4 */
    u8 dead; /* 0x0F8 */
    float motTime; /* 0x0FC: next time the demo motion restarts */
    M781_SM sm; /* 0x100 */
    void *ai; /* 0x118 */
};

/* The playing field (lbl_1_bss_88, 0xB8): a disc that tilts under the players. */
struct M781_FIELD_s {
    M781_LISTENER listener; /* 0x00: event id 0, vtbl lbl_1_data_31C */
    HuVecF pos; /* 0x10: rises from -4000 to -200 in the demo */
    HuVecF from; /* 0x1C: tilt eases from this normal... */
    HuVecF to; /* 0x28: ...to this one */
    Quaternion rot; /* 0x34 */
    M781_PLANE plane; /* 0x44: the surface the players stand on */
    M781_MODEL *model; /* 0x54: the disc */
    M781_MODEL *model2; /* 0x58: under it, 100 lower */
    s32 time; /* 0x5C: frames to the next tilt */
    M781_EASE tilt; /* 0x60 */
    M781_EASE rise; /* 0x74 */
    M781_EASE angle; /* 0x88: tilt angle in degrees, 10 to 25 over the game */
    u32 unk9C; /* 0x9C */
    M781_SM sm; /* 0xA0: 0 demo, 1 game, 2 stop */
};

/* A computer player's brain (0x40, M781_PLOBJ.ai). States: 0 initial (wander near the middle),
   1 yabai (danger: back to the middle), 2 kaihi (dodge, unused), 3 totsugeki (charge a target). */
typedef struct M781_AI_s {
    M781_PLOBJ *pl; /* 0x00 */
    HuVecF steer; /* 0x04 */
    s32 level; /* 0x10: 0 easiest */
    float speed; /* 0x14: (level + 1) / 4 */
    float slack; /* 0x18: 1 - speed */
    float chargeEnd; /* 0x1C */
    M781_PLOBJ *target; /* 0x20 */
    u8 side; /* 0x24: which way to circle the edge */
    M781_SM sm; /* 0x28 */
} M781_AI;

/* One character's model offset (lbl_1_rodata_DC). */
typedef struct M781_CHAROFS_s {
    s32 charNo;
    float x, y, z;
} M781_CHAROFS;

void fn_800A7FB0(Quaternion *src, Quaternion *dst); /* PSQUATNormalize */

M781_FIELD *fn_1_A3D8(M781_FIELD *field, M781_MODEL *a, M781_MODEL *b);
void fn_1_AC08(M781_FIELD *field);
void fn_1_ACDC(M781_FIELD *field);
void fn_1_ADB0(M781_FIELD *field);
M781_PLOBJ *fn_1_2C94(M781_PLOBJ *pl, M781_PLAYER *player, s32 no);
void fn_1_4F18(void);
void fn_1_5BEC(void);
void fn_1_55D4(void);
void fn_1_4B0C(s32 draw);
void fn_1_5B34(void);
void fn_1_C50C(s32 *order);

#define M781_TREE_PARENT(node) ((M781_TREENODE *)((node)->parentColor & ~1))
#define M781_TREE_RED(node) ((node)->parentColor & 1)
#define M781_TREE_END(tree) ((M781_TREENODE *)&(tree)->root)
#define M781_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

extern M781_PTMF lbl_1_data_B0, lbl_1_data_BC, lbl_1_data_C8, lbl_1_data_D4, lbl_1_data_E0, lbl_1_data_EC;
extern M781_PTMF lbl_1_data_F8, lbl_1_data_104, lbl_1_data_110, lbl_1_data_11C, lbl_1_data_128, lbl_1_data_134;
extern void *lbl_1_data_154[];
extern float lbl_1_bss_B8;
extern s8 lbl_1_bss_BC;
extern u32 lbl_1_bss_C0;
extern void *lbl_1_bss_C4;
extern s32 lbl_1_bss_C8;
extern M781_VECTOR lbl_1_bss_D8;

float fn_1_360C(float a, float b);
float fn_1_36C4(float a, float b, float max);
void fn_1_3828(M781_PLOBJ *pl);
void fn_1_3C60(M781_PLOBJ *pl);
void fn_1_3EF8(M781_PLOBJ *pl);
void fn_1_3F88(M781_PLOBJ *pl);
void fn_1_4170(M781_PLOBJ *pl);
void fn_1_4244(M781_PLOBJ *pl);
void fn_1_42D0(M781_PLOBJ *pl);
void fn_1_4760(M781_PLOBJ *pl);
void fn_1_4764(M781_PLOBJ *pl);
void fn_1_4768(M781_PLOBJ *pl);
void fn_1_476C(M781_PLOBJ *pl);
void fn_1_4770(M781_PLOBJ *pl);
void fn_1_4838(M781_PLOBJ *pl);
void fn_1_4B08(M781_PLOBJ *pl);
void fn_1_4B48(M781_PLOBJ *pl);
void fn_1_4C40(M781_PLOBJ *pl);
void fn_1_4EB8(M781_PLOBJ *pl);
void fn_1_4EBC(M781_PLOBJ *pl, float t);
void fn_1_4F54(void);
void fn_1_5164(void);
BOOL fn_1_5CA8(M781_PLOBJ *a, M781_PLOBJ *b);
M781_PLOBJ *fn_1_5CE4(M781_PLOBJ *pl, s16 del);
M781_STATEPAIR *fn_1_6024(M781_TREE *tree, s32 *key);
void fn_1_618C(M781_TREENODE **result, M781_TREE *tree, s32 *key);
void fn_1_5F7C(void *alloc, void *p, s32 num);
void fn_1_5FA4(void *alloc, void *p);
void *fn_1_66F8(M781_TREE *tree);
void *fn_1_6700(M781_TREE *tree);
M781_TREENODE *fn_1_6744(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value);
void fn_1_6298(M781_TREE *tree, M781_TREENODE *node);
M781_TREE *fn_1_6704(M781_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_68F4(M781_TREENODE *x, M781_TREENODE *root);
void fn_1_7058(M781_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_94F4(M781_PLOBJ *pl);
BOOL fn_1_B2E8(M781_FIELD *field, HuVecF *pos);

extern M781_PTMF lbl_1_data_1B8, lbl_1_data_1C4, lbl_1_data_1D0, lbl_1_data_1DC, lbl_1_data_1E8, lbl_1_data_1F4;
extern M781_PTMF lbl_1_data_200, lbl_1_data_20C, lbl_1_data_218, lbl_1_data_224, lbl_1_data_230, lbl_1_data_23C;
extern M781_DTORLINK lbl_1_bss_CC;

void fn_1_6EC4(void);
M781_VECTOR *fn_1_6F38(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_6FCC(M781_VECTOR *vec, s16 del);
void fn_1_7410(void *p);
void fn_1_7414(void *p);
M781_AI *fn_1_7418(M781_AI *ai, M781_PLOBJ *pl);
M781_SM *fn_1_7BB4(M781_SM *sm, s16 del);
M781_TREE *fn_1_7C48(M781_TREE *tree, s16 del);
BOOL fn_1_7CCC(M781_AI *ai, M781_PLOBJ *other);
M781_PLOBJ *fn_1_7ED0(M781_AI *ai);
M781_PLOBJ *fn_1_8154(M781_AI *ai);
void fn_1_8260(M781_AI *ai);
BOOL fn_1_82D4(M781_AI *ai);
BOOL fn_1_8430(M781_AI *ai);
BOOL fn_1_8438(M781_AI *ai);
void fn_1_8768(M781_AI *ai);
void fn_1_876C(M781_AI *ai);
void fn_1_8D94(M781_AI *ai);
void fn_1_8D98(M781_AI *ai);
void fn_1_8D9C(M781_AI *ai);
void fn_1_8FD4(M781_AI *ai);
void fn_1_8FD8(M781_AI *ai);
void fn_1_8FDC(M781_AI *ai);
void fn_1_8FE0(M781_AI *ai);
void fn_1_8FE4(M781_AI *ai);
void fn_1_9044(M781_AI *ai);
void fn_1_9498(M781_AI *ai);
void fn_1_949C(M781_AI *ai, HuVecF *v, float s);
BOOL fn_1_9764(float *t, HuVecF *p0, HuVecF *p1, float r0, HuVecF *q0, HuVecF *q1, float r1);
M781_TREE *fn_1_9A58(M781_TREE *tree, s16 del);
M781_STATEPAIR *fn_1_9AD4(M781_TREE *tree, s32 *key);
void fn_1_9C3C(M781_TREENODE **result, M781_TREE *tree, s32 *key);
void fn_1_9D48(M781_TREE *tree, M781_TREENODE *node);
void *fn_1_A1A8(M781_TREE *tree);
void *fn_1_A1B0(M781_TREE *tree);
M781_TREE *fn_1_A1B4(M781_TREE *tree, u8 *comp, u8 *alloc);
M781_TREENODE *fn_1_A1F4(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value);
void fn_1_A3A4(void *alloc, void *p);
void fn_1_A3A8(void *p);
void fn_1_A3AC(void *alloc, void *p, s32 num);
void fn_1_A3D4(void *alloc, void *p);

extern M781_PTMF lbl_1_data_2A0, lbl_1_data_2AC, lbl_1_data_2B8, lbl_1_data_2C4, lbl_1_data_2D0, lbl_1_data_2DC;
extern M781_PTMF lbl_1_data_2E8, lbl_1_data_2F4, lbl_1_data_300;
extern void *lbl_1_data_31C[];

M781_FIELD *fn_1_AB50(M781_FIELD *field, s16 del);
void fn_1_AE84(M781_FIELD *field, float sec, float deg);
void fn_1_B038(M781_FIELD *field);
float fn_1_B360(float t);
void fn_1_B3B8(M781_FIELD *field);
void fn_1_B410(M781_FIELD *field);
void fn_1_B500(M781_FIELD *field);
void fn_1_B504(M781_FIELD *field);
void fn_1_B554(M781_FIELD *field);
void fn_1_B788(M781_FIELD *field);
void fn_1_B78C(M781_FIELD *field);
void fn_1_B828(M781_FIELD *field);
void fn_1_B82C(M781_FIELD *field);
M781_TREE *fn_1_B830(M781_TREE *tree, s16 del);
M781_STATEPAIR *fn_1_B8AC(M781_TREE *tree, s32 *key);
void fn_1_BA14(M781_TREENODE **result, M781_TREE *tree, s32 *key);
void fn_1_BB20(M781_TREE *tree, M781_TREENODE *node);
void *fn_1_BF80(M781_TREE *tree);
void *fn_1_BF88(M781_TREE *tree);
M781_TREE *fn_1_BF8C(M781_TREE *tree, u8 *comp, u8 *alloc);
M781_TREENODE *fn_1_BFCC(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value);
float fn_1_C17C(float sec);
void fn_1_C190(void *alloc, void *p);
void fn_1_C194(void *p);
void fn_1_C198(void *alloc, void *p, s32 num);
void fn_1_C1C0(void *alloc, void *p);
void fn_1_C1C4(s32 *order, s32 num);

/* from m777DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M781_GAME *game = fn_1_10FA4(sizeof(M781_GAME));
    M781_GAME *p;

    if (game) {
        game = fn_1_F48(game);
    }
    p = game;
    fn_1_1DFEC(&p->core, 1, 0x2000);
}

/* from m781DLL/lib:fn_1_1E918 */
void fn_1_60(void)
{
    lbl_1_bss_0 = fn_1_F4(2);
    lbl_1_bss_4 = fn_1_E0(3.5);
    lbl_1_bss_8 = fn_1_E0(3.5);
}

/* from m777DLL/game:fn_1_2CC */
double fn_1_E0(double sec)
{
    return 60.0 * sec;
}

/* from m777DLL/game:fn_1_380 */
s32 fn_1_F4(s32 sec)
{
    return sec * 60;
}

/* The game's systems: object manager, empty model slots, debug camera, camera ease. */
static inline M781_GAMESYS *M781_GameSysCtor(M781_GAMESYS *sys)
{
    fn_1_1B038(&sys->man);
    sys->models[0] = NULL;
    sys->models[1] = NULL;
    sys->models[2] = NULL;
    sys->models[3] = NULL;
    sys->models[4] = NULL;
    sys->models[5] = NULL;
    sys->shadow = NULL;
    fn_1_157CC(&sys->dbg);
    sys->field = NULL;
    fn_1_2AE0(&sys->camEase, 0.0f, 0);
    lbl_1_bss_90 = sys;
    return sys;
}

M781_GAMESYS *fn_1_FC(M781_GAMESYS *sys)
{
    fn_1_1B038(&sys->man);
    sys->models[0] = NULL;
    sys->models[1] = NULL;
    sys->models[2] = NULL;
    sys->models[3] = NULL;
    sys->models[4] = NULL;
    sys->models[5] = NULL;
    sys->shadow = NULL;
    fn_1_157CC(&sys->dbg);
    sys->field = NULL;
    fn_1_2AE0(&sys->camEase, 0.0f, 0);
    lbl_1_bss_90 = sys;
    return sys;
}

/* auto_ptr<M781_MODEL>::reset */
static inline void M781_ModelPtrReset(M781_MODEL **slot, M781_MODEL *model)
{
    M781_MODEL *old;

    if (*slot != model) {
        old = *slot;
        if (old) {
            if (old) {
                fn_1_1F274(old, -1);
            }
            fn_1_110A4(old);
        }
        *slot = model;
    }
}

/* auto_ptr<T>::reset for an object with a virtual destructor */
static inline void M781_ObjPtrReset(void **slot, void *obj)
{
    void *old;

    if (*slot != obj) {
        old = *slot;
        if (old) {
            old = M781_VDEL(old, 1);
        }
        *slot = obj;
    }
}

static inline M781_MODEL *M781_ModelPtrGet(M781_MODEL **slot)
{
    return *slot;
}

static inline M781_MODEL *M781_ModelNew(u32 dataNum)
{
    M781_MODEL *model = fn_1_10FA4(sizeof(M781_MODEL));
    if (model) {
        model = fn_1_1EE10(model, dataNum);
    }
    return model;
}

/* Loads the stage: models, the light, the shadow, the field and fog. */
void fn_1_19C(M781_GAMESYS *sys)
{
    M781_MODEL *model;
    M781_SHADOW *shadow;
    M781_FIELD *field;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF lpos;
    GXColor color;
    HuVecF gpos;
    HuVecF gdir;
    GXColor gcol;
    float dist;
    s16 mdlId;
    s16 light;

    M781_ModelPtrReset(&sys->models[0], M781_ModelNew(MP7_DATANUM(0x9F0000)));
    fn_1_1F774(M781_ModelPtrGet(&sys->models[0]), 0);
    fn_1_1398C(&sys->cam, &lbl_1_data_0);
    fn_1_1398C(&sys->cam2, &lbl_1_data_1C);
    fn_1_11C04(&sys->cam, 1);
    M781_ModelPtrReset(&sys->models[3], M781_ModelNew(MP7_DATANUM(0x9F0002)));
    M781_ModelPtrReset(&sys->models[4], M781_ModelNew(MP7_DATANUM(0x9F0003)));
    mdlId = M781_ModelPtrGet(&sys->models[3])->id;
    Hu3DModelLightBitReset(mdlId, 0);
    Hu3DCameraPosGet(1, &pos, &up, &target);
    PSVECSubtract(&pos, &target, &dir);
    PSVECNormalize(&dir, &dir);
    dist = 1500.0;
    lpos.x = 0.0f;
    lpos.y = dist;
    lpos.z = 0.0f;
    color.r = 0xCC;
    color.g = 0xCC;
    color.b = 0xCC;
    color.a = 0xFF;
    light = Hu3DLLightCreateV(mdlId, &lpos, &dir, &color);
    Hu3DLLightStaticSet(mdlId, light, 1);
    Hu3DLLightPointSet(mdlId, light, 500.0f, 0.99f, 3);
    lbl_1_bss_94 = light;
    M781_ModelPtrReset(&sys->models[1], M781_ModelNew(MP7_DATANUM(0x9F000C)));
    fn_1_1F2BC(M781_ModelPtrGet(&sys->models[1]), 8);
    fn_1_1FD14(M781_ModelPtrGet(&sys->models[1]));
    fn_1_24DCC(NULL);
    M781_ModelPtrReset(&sys->models[2], M781_ModelNew(MP7_DATANUM(0x9F0001)));
    fn_1_1F650(M781_ModelPtrGet(&sys->models[2]), 2);
    fn_1_1F2BC(M781_ModelPtrGet(&sys->models[2]), 0x40000001);
    field = fn_1_10FA4(2 * (0xB8));
    if (field) {
        field = fn_1_A3D8(field, M781_ModelPtrGet(&sys->models[3]), M781_ModelPtrGet(&sys->models[4]));
    }
    lbl_1_bss_88 = field;
    M781_ObjPtrReset((void **)&sys->field, field);
    fn_1_1FE3C(M781_ModelPtrGet(&sys->models[3]));
    Hu3DFogSet(3000.0f, 10000.0f, 0, 0, 0);
    Hu3DGLightParamGet(0, &gpos, &gdir, &gcol);
    shadow = fn_1_10FA4(sizeof(M781_SHADOW));
    if (shadow) {
        shadow = fn_1_23F14(shadow, 1, &gdir, 5.0f);
    }
    M781_ObjPtrReset((void **)&sys->shadow, shadow);
    fn_1_242D4(sys->shadow, 0x20, 0x20, 0x30, 0x64);
    fn_1_241E8(sys->shadow, 1);
    fn_1_241C0(sys->shadow);
    M781_ModelPtrReset(&sys->models[5], M781_ModelNew(MP7_DATANUM(0x9F000E)));
    fn_1_1F2BC(M781_ModelPtrGet(&sys->models[5]), 0x40000002);
    fn_1_1F2BC(M781_ModelPtrGet(&sys->models[5]), 1);
    lbl_1_bss_8C = M781_ModelPtrGet(&sys->models[5]);
}

/* The players' starting angles round the stage: pairs side by side, teams a quarter turn apart. */
static inline void M781_PlayersNew(void)
{
    M781_PLAYER *players[8];
    HuVecF pos;
    float angle;
    float x;
    float z;
    s32 i;
    s32 j;
    s32 n;
    M781_PLAYER *player;
    M781_PLOBJ *pl;

    fn_1_4F18();
    for (i = 0; i < 8; i++) {
        player = fn_1_10FA4(sizeof(M781_PLAYER));
        if (player) {
            player = fn_1_21A90(player, lbl_1_bss_48[i], 4);
        }
        players[i] = player;
    }
    for (j = 0; j < 8; j++) {
        n = lbl_1_data_54[j];
        angle = 2 * M_PI * (n / 2) * 0.25;
        angle -= 3 * M_PI / 4;
        if ((j & 1) == 0) {
            angle -= 0.24434609527920614;
        }
        else {
            angle += 0.24434609527920614;
        }
        x = cos(angle) * 600.0;
        z = sin(angle) * 600.0;
        pos.x = x;
        pos.y = -4000.0f;
        pos.z = z;
        fn_1_1F3DC(&players[j]->chr.model, &pos);
        pl = fn_1_10FA4(2 * (0x11C));
        if (pl) {
            pl = fn_1_2C94(pl, players[j], j);
        }
        lbl_1_bss_68[j] = pl;
    }
}

void fn_1_810(void)
{
    M781_PlayersNew();
}

/* Smoothstep: 3t^2 - 2t^3. */
static inline float M781_Smooth(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

float fn_1_A48(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

/* The camera eases from lbl_1_bss_98 to lbl_1_bss_9C. */
static inline void M781_CameraUpdate(M781_GAMESYS *sys)
{
    M781_VECTOR *tp;
    M781_VECTOR targets;
    M781_FITVIEW view;
    float t;
    void *data;

    tp = &targets;
    tp->cap = 0;
    tp->size = 0;
    tp->data = NULL;
    fn_1_12C2C(&view);
    fn_1_13FF8(&targets, 0);
    fn_1_11CBC(&sys->cam2, &view, &targets);
    fn_1_13A2C(&sys->cam2, &lbl_1_data_0);
    fn_1_13A2C(&sys->cam2, &lbl_1_data_1C);
    t = M781_Smooth(fn_1_2B58(&sys->camEase));
    fn_1_13A90(&sys->cam, lbl_1_bss_98, lbl_1_bss_9C, t);
    fn_1_11C04(&sys->cam, 1);
    fn_1_15830(&sys->dbg, 0, 1);
    if (targets.data) {
        data = targets.data;
        fn_1_110A4(data);
    }
}

void fn_1_AA0(M781_GAMESYS *sys)
{
    M781_CameraUpdate(sys);
}

M781_VECTOR *fn_1_C28(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_CBC(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

static inline void M781_ModelPtrKill(M781_MODEL **slot)
{
    M781_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_1F274(model, -1);
            }
            fn_1_110A4(model);
        }
    }
}

static inline void M781_ObjPtrKill(void **slot)
{
    void *obj;

    if (slot) {
        obj = *slot;
        if (obj) {
            obj = M781_VDEL(obj, 1);
        }
    }
}

static inline void M781_GameSysKill(M781_GAMESYS *sys)
{
    M781_ObjPtrKill((void **)&sys->field);
    M781_ObjPtrKill((void **)&sys->shadow);
    M781_ModelPtrKill(&sys->models[5]);
    M781_ModelPtrKill(&sys->models[4]);
    M781_ModelPtrKill(&sys->models[3]);
    M781_ModelPtrKill(&sys->models[2]);
    M781_ModelPtrKill(&sys->models[1]);
    M781_ModelPtrKill(&sys->models[0]);
    fn_1_1B148(&sys->man, -1);
}

M781_GAMESYS *fn_1_D48(M781_GAMESYS *sys, s16 del)
{
    if (sys) {
        M781_GameSysKill(sys);
        if (del > 0) {
            fn_1_110A4(sys);
        }
    }
    return sys;
}

M781_GAME *fn_1_F48(M781_GAME *game)
{
    M781_GAMESYS *sys;
    M781_GAMESYS *p;
    M781_GAMESYS *q;
    s32 i;

    fn_1_1DE60(&game->core);
    fn_1_25C24(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_84;
    game->thread.vtbl = lbl_1_data_84 + 6;
    sys = fn_1_10FA4(sizeof(M781_GAMESYS));
    if (sys) {
        p = M781_GameSysCtor(sys);
        sys = p;
    }
    q = sys;
    game->sys = q;
    fn_1_262CC(&game->timer, 0);
    fn_1_208F8();
    lbl_1_bss_20 = 0.0f;
    lbl_1_bss_45 = 0;
    lbl_1_bss_44 = 0;
    fn_1_C50C(lbl_1_bss_48);
    for (i = 0; i < 8; i += 2) { }
    lbl_1_bss_46 = _CheckFlag(0x30005) != 0;
    return game;
}

M781_GAME *fn_1_10D8(M781_GAME *game, s16 del)
{
    M781_GAMESYS *sys;

    if (game) {
        game->core.vtbl = lbl_1_data_84;
        game->thread.vtbl = lbl_1_data_84 + 6;
        fn_1_26364(&game->timer, -1);
        if (&game->sys) {
            sys = game->sys;
            if (sys) {
                M781_GameSysKill(sys);
                fn_1_110A4(sys);
            }
        }
        fn_1_25CA0(&game->thread, 0);
        fn_1_1DEE4(&game->core, 0);
        if (del > 0) {
            fn_1_110A4(game);
        }
    }
    return game;
}

/* Init: random seed, the stage, the eight players, the first camera move. */
void fn_1_1338(M781_GAME *game)
{
    fn_1_22F94(OSGetTick());
    fn_1_FF00();
    Hu3DCameraCreate(1);
    fn_1_19C(lbl_1_bss_90);
    M781_PlayersNew();
    lbl_1_bss_98 = &lbl_1_data_0;
    lbl_1_bss_9C = &lbl_1_data_1C;
}

s32 lbl_1_bss_A0;
s8 lbl_1_bss_A4;

/* Per-frame update: wakes the thread, runs the objects, moves the camera, counts the time. */
void fn_1_15BC(M781_GAME *game)
{
    M781_GAMESYS *sys;

    fn_1_25D4C(&game->thread, 0);
    fn_1_1B5FC();
    sys = game->sys;
    M781_CameraUpdate(sys);
    if (!lbl_1_bss_A4) {
        lbl_1_bss_A0 = 0;
        lbl_1_bss_A4 = 1;
    }
    lbl_1_bss_20 = fn_1_2C7C(++lbl_1_bss_A0);
}

/* TRUE when the player has fallen off. */
static inline u8 M781_PlDead(M781_PLOBJ *pl)
{
    return pl->dead & 0xFF;
}

/* TRUE when all eight players are out. */
BOOL fn_1_17D4(void)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_68[i] && M781_PlDead(lbl_1_bss_68[i])) {
            num++;
        }
    }
    return num == 8;
}

/* TRUE when the round is over: one player left, or one team left in team play. */
static inline BOOL M781_RoundOver(void)
{
    s32 num;
    s32 i;
    s32 j;
    u8 out[4];
    s32 k;
    s32 n;

    if (lbl_1_bss_46) {
        num = 0;
        for (i = 0; i < 8; i++) {
            if (lbl_1_bss_68[i] && M781_PlDead(lbl_1_bss_68[i])) {
                num++;
            }
        }
        if (num >= 7) {
            return TRUE;
        }
    }
    else {
        for (j = 0; j < 8; j += 2) {
            s32 j2 = j + 1;
            u8 both = FALSE;
            u8 a = FALSE;
            if (lbl_1_bss_68[j] && M781_PlDead(lbl_1_bss_68[j])) {
                a = TRUE;
            }
            if (a) {
                u8 b = FALSE;
                if (lbl_1_bss_68[j2] && M781_PlDead(lbl_1_bss_68[j2])) {
                    b = TRUE;
                }
                if (b) {
                    both = TRUE;
                }
            }
            out[j / 2] = both;
        }
        n = 0;
        for (k = 0; k < 4; k++) {
            if (out[k]) {
                n++;
            }
        }
        if (n >= 3) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL fn_1_1864(void)
{
    return M781_RoundOver();
}

static inline BOOL M781_PlAlive(M781_PLOBJ *pl)
{
    return !pl || !M781_PlDead(pl);
}

/* Marks the winners (everyone still standing, or each team with someone standing) and
   returns how many there are; 0 when nobody fell (a draw). */
s32 fn_1_1A3C(void)
{
    s32 num = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (lbl_1_bss_46) {
        for (i = 0; i < 8; i++) {
            if (!lbl_1_bss_68[i] || !M781_PlDead(lbl_1_bss_68[i])) {
                num++;
            }
        }
        if (num == 8) {
            return 0;
        }
        for (j = 0; j < 8; j++) {
            if (!lbl_1_bss_68[j] || !M781_PlDead(lbl_1_bss_68[j])) {
                fn_1_1E2F8(lbl_1_bss_48[j]);
            }
        }
    }
    else {
        for (k = 0; k < 8; k += 2) {
            s32 k2 = k + 1;
            if ((lbl_1_bss_68[k] && !M781_PlDead(lbl_1_bss_68[k])) || (lbl_1_bss_68[k2] && !M781_PlDead(lbl_1_bss_68[k2]))) {
                num += 2;
            }
        }
        if (num == 8) {
            return 0;
        }
        for (m = 0; m < 8; m += 2) {
            s32 m2 = m + 1;
            if ((lbl_1_bss_68[m] && !M781_PlDead(lbl_1_bss_68[m])) || (lbl_1_bss_68[m2] && !M781_PlDead(lbl_1_bss_68[m2]))) {
                fn_1_1E2F8(lbl_1_bss_48[m]);
                fn_1_1E2F8(lbl_1_bss_48[m2]);
            }
        }
    }
    return num;
}

static inline M781_GAMESYS *M781_GameSys(M781_GAME *game)
{
    return game->sys;
}

static inline void M781_Wait(M781_GAME *game, float sec)
{
    float end = sec + lbl_1_bss_20;
    while (lbl_1_bss_20 < end) {
        fn_1_25DD0(&game->thread, 0);
    }
}

/* The game's thread: opening camera move, start, play until the round is over, finish. */
void fn_1_1CD0(M781_GAME *game)
{
    M781_TAGPT *tag;
    M781_TAGPT *p;
    M781_MODEL **mslot;
    void **oslot;
    float end;
    float t;
    float y;
    s32 stream;
    s32 winners;
    s32 dead;
    s32 i;
    M781_THREAD *th;

    lbl_1_bss_44 = 0;
    fn_1_25DD0(&game->thread, 0);
    fn_1_1E77C();
    fn_1_AC08(lbl_1_bss_88);
    lbl_1_bss_98 = &lbl_1_data_0;
    lbl_1_bss_9C = &lbl_1_data_1C;
    fn_1_2B24(&M781_GameSys(game)->camEase, 0.0f, 1.0f, fn_1_F4(2));
    p = fn_1_10FA4(sizeof(M781_TAGPT));
    if (p) {
        p = fn_1_13D10(p, 0);
    }
    tag = p;
    fn_1_141E4(tag);
    tag->v[2] = 1800.0f;
    end = 2.0f + lbl_1_bss_20;
    while (lbl_1_bss_20 < end) {
        t = end - lbl_1_bss_20;
        y = t * 1500.0f;
        tag->v[3] = y;
        fn_1_25DD0(&game->thread, 0);
    }
    fn_1_13FA4(tag, 1);
    M781_ModelPtrReset(&M781_GameSys(game)->models[1], NULL);
    M781_ObjPtrReset((void **)&M781_GameSys(game)->shadow, NULL);
    lbl_1_bss_98 = &lbl_1_data_1C;
    lbl_1_bss_9C = &lbl_1_data_38;
    fn_1_2B24(&M781_GameSys(game)->camEase, 0.0f, 1.0f, fn_1_E0(1.5));
    fn_1_1E3E0();
    stream = HuAudSStreamPlay(0x3A);
    fn_1_5BEC();
    while (!fn_1_1E4A0()) {
        fn_1_25DD0(&game->thread, 0);
    }
    fn_1_263B8(&game->timer, fn_1_F4(30), 0, 0);
    fn_1_26470(&game->timer, 1, 1);
    fn_1_26560(&game->timer, 1);
    fn_1_ACDC(lbl_1_bss_88);
    lbl_1_bss_44 = 1;
    for (;;) {
        if (fn_1_266AC(&game->timer)) {
            break;
        }
        if (M781_RoundOver()) {
            break;
        }
        fn_1_25DD0(&game->thread, 0);
    }
    lbl_1_bss_45 = 1;
    lbl_1_bss_44 = 0;
    fn_1_25DD0(&game->thread, 0);
    lbl_1_bss_45 = 0;
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1E440();
    fn_1_26614(&game->timer);
    fn_1_ADB0(lbl_1_bss_88);
    M781_Wait(game, 2.0f);
    dead = 0;
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_68[i] && M781_PlDead(lbl_1_bss_68[i])) {
            dead++;
        }
    }
    if (dead != 8) {
        fn_1_1E7FC(game ? &game->thread : NULL);
        fn_1_55D4();
        fn_1_1E85C(game ? &game->thread : NULL);
    }
    winners = fn_1_1A3C();
    HuAudJinglePlay(winners == 0 ? 0x6A : 0x68);
    fn_1_4B0C(winners == 0 ? 1 : 0);
    fn_1_5B34();
    fn_1_1E51C();
    M781_Wait(game, 3.0f);
    while (!fn_1_1E4A0()) {
        fn_1_25DD0(&game->thread, 0);
    }
    fn_1_1E7D4();
    while (TRUE) {
        fn_1_25DD0(&game->thread, -1);
    }
}

void fn_1_244C(M781_GAME *game)
{
    CharModelKill(-1);
}

/* Drops a spark at pos (at most five at once). */
void fn_1_2470(HuVecF *pos)
{
    M781_SPARK *spark;
    M781_SPARK *p;
    M781_SPARK *q;

    fn_1_E75C(1, 0x796, pos);
    if (lbl_1_bss_A8 <= 4) {
        spark = fn_1_10FA4(sizeof(M781_SPARK));
        if (spark) {
            p = spark;
            fn_1_1AEF0(&p->listener, 3);
            p->listener.vtbl = lbl_1_data_74;
            fn_1_1F110(&p->model, lbl_1_bss_8C);
            fn_1_1F3DC(&p->model, pos);
            fn_1_1F2F4(&p->model, 0x40000002);
            fn_1_1F2F4(&p->model, 1);
            lbl_1_bss_A8++;
            q = p;
            spark = q;
        }
    }
}


/* from m781DLL/lib:fn_1_12D90 */
M781_MODEL *fn_1_2564(M781_MODEL *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1F274(vec, -1);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_SPARK *fn_1_25C4(M781_SPARK *spark, s16 del)
{
    if (spark) {
        spark->listener.vtbl = lbl_1_data_74;
        lbl_1_bss_A8--;
        if (&spark->model) {
            if (&spark->model) {
                fn_1_1F274(&spark->model, -1);
            }
        }
        fn_1_1AFCC(&spark->listener, 0);
        if (del > 0) {
            fn_1_110A4(spark);
        }
    }
    return spark;
}

/* Deletes the spark once its motion has ended. */
void fn_1_2668(M781_SPARK *spark)
{
    M781_SPARK *p;

    if (fn_1_205C0(&spark->model)) {
        p = spark;
        if (p) {
            p = M781_VDEL(p, 1);
        }
    }
}

/* auto_ptr<T> destructor (T has a virtual destructor). */
void **fn_1_26D4(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M781_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_110A4(ptr);
        }
    }
    return ptr;
}

/* auto_ptr<T> destructor (T has a virtual destructor). */
void **fn_1_2750(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M781_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_110A4(ptr);
        }
    }
    return ptr;
}

/* from m702DLL/game:fn_1_3684 */
M781_MODEL **fn_1_27CC(M781_MODEL **slot, s16 del)
{
    M781_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_1F274(model, -1);
            }
            fn_1_110A4(model);
        }
        if (del > 0) {
            fn_1_110A4(slot);
        }
    }
    return slot;
}

/* auto_ptr<M781_GAMESYS> destructor. */
M781_GAMESYS **fn_1_2848(M781_GAMESYS **ptr, s16 del)
{
    M781_GAMESYS *sys;

    if (ptr) {
        sys = *ptr;
        if (sys) {
            M781_GameSysKill(sys);
            fn_1_110A4(sys);
        }
        if (del > 0) {
            fn_1_110A4(ptr);
        }
    }
    return ptr;
}

M781_VECTOR *fn_1_2A5C(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

/* from m777DLL/game:fn_1_10B8 */
void fn_1_2AE0(M781_EASE *ease, float to, s32 num)
{
    fn_1_2B24(ease, ease->cur, to, num);
}

/* from m777DLL/game:fn_1_10FC */
void fn_1_2B24(M781_EASE *ease, float from, float to, s32 num)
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

/* from m777DLL/game:fn_1_FD8 */
float fn_1_2B58(M781_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

void fn_1_2C38(void)
{
    lbl_1_bss_10 = 120;
    lbl_1_bss_14 = 210;
    lbl_1_bss_18 = 210;
}

/* Thunks for the thread at 0x30. */
#ifdef __MWERKS__
asm void fn_1_2C6C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1CD0
}

asm void fn_1_2C74(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_10D8
}
#else
void fn_1_2C6C(M781_THREAD *th)
{
    fn_1_1CD0((M781_GAME *)((u8 *)th - offsetof(M781_GAME, thread)));
}

M781_GAME *fn_1_2C74(M781_THREAD *th, s16 del)
{
    return fn_1_10D8((M781_GAME *)((u8 *)th - offsetof(M781_GAME, thread)), del);
}
#endif

/* from m777DLL/lib:fn_1_172C0 */
float fn_1_2C7C(float frames)
{
    return 0.016666666666666666 * frames;
}

/* ---- the players (2C94-6EC4) ---- */

const HuVecF lbl_1_rodata_C0 = { 0.0f, 1.0f, 0.0f };
const u32 lbl_1_rodata_CC[4] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xAA001F), MP7_DATANUM(0xB00006), MP7_DATANUM(0xB00007) };
const M781_CHAROFS lbl_1_rodata_DC[5] = {
    { 3, 0.0f, 0.0f, -5.0f },
    { 4, 0.0f, -5.0f, -15.0f },
    { 6, 0.0f, -5.0f, -15.0f },
    { 10, 0.0f, 5.0f, -10.0f },
    { 11, 0.0f, 5.0f, 5.0f },
};

#define M781_RAD2ANG 10430.378350470453
#define M781_ANG2RAD 0.00009587379924285257

static inline s32 M781_RadToAng(float rad)
{
    return (s32)(M781_RAD2ANG * rad);
}

static inline s32 M781_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M781_AngToRad(s32 ang)
{
    return M781_ANG2RAD * ang;
}

static inline void M781_SMAdd(M781_SM *sm, s32 id, char *name, M781_PTMF update, M781_PTMF enter, M781_PTMF leave)
{
    M781_STATEDEF def = { NULL };
    def.name = name;
    def.update = update;
    def.enter = enter;
    def.leave = leave;
    fn_1_6024(&sm->map, &id)->def = def;
}

/* Leaves the current state and enters next. */
static inline void M781_SMSet(M781_SM *sm, s32 next)
{
    M781_TREENODE *it;
    M781_TREENODE *res;
    M781_PTMF leave;
    M781_PTMF enter;

    fn_1_618C(&res, &sm->map, &next);
    it = res;
    if (sm->cur >= 0) {
        leave = fn_1_6024(&sm->map, &sm->cur)->def.leave;
        M781_CALLPTMF1(leave, sm->owner);
    }
    enter = ((M781_STATEPAIR *)&it->key)->def.enter;
    M781_CALLPTMF1(enter, sm->owner);
    sm->cur = next;
}

static inline void M781_SMUpdate(M781_SM *sm)
{
    M781_PTMF update;

    if (sm->cur >= 0) {
        update = fn_1_6024(&sm->map, &sm->cur)->def.update;
        M781_CALLPTMF1(update, sm->owner);
    }
}

/* The player: models, shadow tags, the four states, the character's model offset. */
M781_PLOBJ *fn_1_2C94(M781_PLOBJ *pl, M781_PLAYER *player, s32 no)
{
    u8 comp;
    u8 alloc;
    s32 i;

    fn_1_1AEF0(&pl->listener, 1);
    pl->listener.vtbl = lbl_1_data_154;
    pl->no = no;
    pl->player = player;
    fn_1_1EE10(&pl->model, MP7_DATANUM(0x9F0004) + no);
    fn_1_1EE10(&pl->model2, MP7_DATANUM(0x9F000D));
    fn_1_13D10(&pl->tag, 0);
    fn_1_13D10(&pl->tag2, 0);
    pl->sm.owner = pl;
    pl->sm.cur = -1;
    fn_1_6704(&pl->sm.map, &comp, &alloc);
    pl->ai = NULL;
    fn_1_14990(&player->chr, (u32 *)lbl_1_rodata_CC, 4);
    fn_1_1F424(&player->chr.model, &pl->pos);
    fn_1_1FD14(&pl->model);
    fn_1_1F3DC(&pl->model, &pl->pos);
    fn_1_1FD14(&pl->model2);
    fn_1_1F2BC(&pl->model2, 8);
    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->vel.z = 0.0f;
    pl->push.x = 0.0f;
    pl->push.y = 0.0f;
    pl->push.z = 0.0f;
    pl->tag.v[3] = 100.0f;
    pl->tag2.v[3] = 100.0f;
    M781_SMAdd(&pl->sm, 0, "idle", lbl_1_data_B0, lbl_1_data_BC, lbl_1_data_C8);
    M781_SMAdd(&pl->sm, 1, "walk", lbl_1_data_D4, lbl_1_data_E0, lbl_1_data_EC);
    M781_SMAdd(&pl->sm, 2, "die", lbl_1_data_F8, lbl_1_data_104, lbl_1_data_110);
    M781_SMAdd(&pl->sm, 3, "demo", lbl_1_data_11C, lbl_1_data_128, lbl_1_data_134);
    M781_SMSet(&pl->sm, 0);
    pl->dead = FALSE;
    pl->targetYaw = 0.0f;
    pl->yaw = pl->targetYaw;
    PSMTXTrans(pl->ofs, 0.0f, 30.0f, 0.0f);
    for (i = 0; i < 5; i++) {
        if (lbl_1_rodata_DC[i].charNo == fn_1_21BC0(player)) {
            PSMTXTransApply(pl->ofs, pl->ofs, lbl_1_rodata_DC[i].x, lbl_1_rodata_DC[i].y, lbl_1_rodata_DC[i].z);
            break;
        }
    }
    pl->stickX = 0.0f;
    pl->stickY = 0.0f;
    return pl;
}

static inline float M781_AngDiff(float a, float b)
{
    s32 angA = M781_RadToAng(a);
    s32 angB = M781_RadToAng(b);
    s32 diff = M781_AngWrap(angA - angB);
    return M781_AngToRad(diff);
}

static inline float M781_ClampF(float x, float lo, float hi)
{
    float out;
    if (x < lo) {
        out = lo;
    }
    else if (x > hi) {
        out = hi;
    }
    else {
        out = x;
    }
    return out;
}

/* Signed difference a - b of two angles in radians, wrapped to -pi..pi. */
float fn_1_360C(float a, float b)
{
    s32 angA = M781_RadToAng(a);
    s32 angB = M781_RadToAng(b);
    s32 diff = M781_AngWrap(angA - angB);
    return M781_AngToRad(diff);
}

/* The same difference, clamped to -max..max. */
float fn_1_36C4(float a, float b, float max)
{
    s32 angA = M781_RadToAng(a);
    s32 angB = M781_RadToAng(b);
    float diff = M781_AngToRad(M781_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

/* Gravity per frame, in units per frame. */
static inline double M781_Gravity(void)
{
    double dt = (1.0 / 60) * (1.0 / 60);
    double g = 9.8 * dt;
    return 100.0 * g;
}

/* Per-frame update: stick, impulse, velocity, gravity, state, shadow tag, pose. */
void fn_1_3828(M781_PLOBJ *pl)
{
    float x2;
    float y2;
    float len;
    float max;
    float mag;
    float scale;
    double g;

    if (lbl_1_bss_44 && !fn_1_21BF8(pl->player)) {
        if ((pl->no & 1) == 0) {
            pl->stickX = fn_1_221F8(pl->player);
            pl->stickY = -fn_1_222C0(pl->player);
        }
        else {
            pl->stickX = fn_1_22388(pl->player);
            pl->stickY = -fn_1_22450(pl->player);
        }
    }
    x2 = pl->stickX * pl->stickX;
    y2 = pl->stickY * pl->stickY;
    pl->stickLen = sqrtf(x2 + y2);
    pl->oldPos = pl->pos;
    max = 25.0f;
    mag = PSVECMag(&pl->push);
    scale = (mag > max) ? max / mag : 1.0f;
    PSVECScale(&pl->push, &pl->push, scale);
    PSVECAdd(&pl->push, &pl->vel, &pl->vel);
    pl->push.x = 0.0f;
    pl->push.y = 0.0f;
    pl->push.z = 0.0f;
    PSVECAdd(&pl->vel, &pl->pos, &pl->pos);
    g = M781_Gravity();
    pl->vel.y = pl->vel.y - g;
    M781_SMUpdate(&pl->sm);
    pl->tag.v[0] = pl->pos.x;
    pl->tag.v[1] = pl->pos.y + pl->tag.v[3] * 0.5f;
    pl->tag.v[2] = pl->pos.z;
    fn_1_13EFC(&pl->tag2, &pl->tag);
    if (pl->sm.cur == 3) {
        fn_1_3EF8(pl);
    }
    else {
        fn_1_3C60(pl);
    }
    pl->stickX = 0.0f;
    pl->stickY = 0.0f;
}

static inline MtxPtr M781_ModelMtx(M781_MODEL *model)
{
    return fn_1_1F81C(model);
}

/* Places the models and turns the player towards targetYaw, at most 12 degrees a frame. */
void fn_1_3C60(M781_PLOBJ *pl)
{
    Quaternion turn;
    Quaternion q;
    float step;
    MtxPtr m0;
    MtxPtr m1;
    MtxPtr m2;

    fn_1_1F3DC(&pl->player->chr.model, &pl->pos);
    fn_1_1F3DC(&pl->model, &pl->pos);
    fn_1_1F3DC(&pl->model2, &pl->pos);
    step = M781_ClampF(M781_AngDiff(pl->targetYaw, pl->yaw), -0.20943952f, 0.20943952f);
    pl->yaw += step;
    C_QUATRotAxisRad(&turn, (Vec *)&lbl_1_rodata_C0, pl->yaw);
    PSQUATMultiply(&pl->rot, &turn, &q);
    m0 = M781_ModelMtx(pl->player ? &pl->player->chr.model : NULL);
    m1 = M781_ModelMtx(&pl->model);
    m2 = M781_ModelMtx(&pl->model2);
    PSMTXQuat(m0, &q);
    PSMTXQuat(m1, &q);
    PSMTXQuat(m2, &q);
    PSMTXConcat(m0, pl->ofs, m0);
}

/* Demo pose: the shadow tags 220 below the player. */
void fn_1_3EF8(M781_PLOBJ *pl)
{
    HuVecF pos = pl->pos;
    pos.z -= 220.0;
    fn_1_13F88(&pl->tag2, &pos);
    fn_1_1F3DC(&pl->player->chr.model, &pl->pos);
    fn_1_1F3DC(&pl->model, &pos);
    fn_1_1F3DC(&pl->model2, &pos);
}

static inline M781_PLANE *M781_FieldPlane(M781_FIELD *field)
{
    return &field->plane;
}

static inline float M781_PlaneDist(M781_PLANE *plane, HuVecF *pos)
{
    return plane->d + PSVECDotProduct(&plane->n, pos);
}

/* Keeps the player on the field: onto its plane, gravity along it, tilt to its normal. */
static inline void M781_PlFieldUpdate(M781_PLOBJ *pl)
{
    M781_PLANE *plane = M781_FieldPlane(lbl_1_bss_88);
    HuVecF ofs;
    HuVecF vofs;
    float dist;
    float vd;
    double g;

    dist = M781_PlaneDist(plane, &pl->pos);
    PSVECScale(&plane->n, &ofs, -dist);
    PSVECAdd(&pl->pos, &ofs, &pl->pos);
    if (lbl_1_bss_44) {
        g = M781_Gravity();
        pl->vel.y = pl->vel.y - 5.0 * g;
        vd = PSVECDotProduct(&plane->n, &pl->vel);
        PSVECScale(&plane->n, &vofs, -vd);
        PSVECAdd(&vofs, &pl->vel, &pl->vel);
    }
    fn_1_1E99C((M781_QUAT *)&pl->rot, (HuVecF *)&lbl_1_rodata_C0, &plane->n);
    pl->normal.x = plane->n.x;
    pl->normal.y = plane->n.y;
    pl->normal.z = plane->n.z;
}

void fn_1_3F88(M781_PLOBJ *pl)
{
    M781_PlFieldUpdate(pl);
}

/* Starts the demo state. */
void fn_1_4170(M781_PLOBJ *pl)
{
    M781_SMSet(&pl->sm, 3);
}

/* idle: enter. */
void fn_1_4244(M781_PLOBJ *pl)
{
    fn_1_14B18(&pl->player->chr, MP7_DATANUM(0xAA001F), 10.0f, 0.0f, 0x40000001);
    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->vel.z = 0.0f;
}

/* idle: update. Off the field: fall. Else walk with the stick (the push against the last
   frame's movement keeps players from sliding sideways). */
void fn_1_42D0(M781_PLOBJ *pl)
{
    float x;
    float y;
    HuVecF dir;
    HuVecF move;
    HuVecF proj;
    HuVecF side;
    HuVecF d;
    float max;
    float along;

    M781_PlFieldUpdate(pl);
    if (!fn_1_B2E8(lbl_1_bss_88, &pl->pos)) {
        M781_SMSet(&pl->sm, 2);
        return;
    }
    x = pl->stickX;
    y = pl->stickY;
    if (!lbl_1_bss_44) {
        PSVECScale(&pl->vel, &pl->vel, 0.95f);
    }
    else if (pl->stickLen >= 0.1) {
        pl->targetYaw = atan2(x, y);
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        PSVECNormalize(&dir, &dir);
        max = 20.0f;
        PSVECSubtract(&pl->pos, &pl->oldPos, &move);
        along = PSVECDotProduct(&dir, &move);
        if (along < max) {
            PSVECScale(&dir, &proj, along);
            PSVECSubtract(&pl->pos, &pl->oldPos, &d);
            PSVECSubtract(&d, &proj, &side);
            PSVECScale(&side, &side, -0.1f);
            PSVECAdd(&side, &pl->vel, &pl->vel);
            PSVECScale(&dir, &dir, 0.8f);
            PSVECAdd(&dir, &pl->vel, &pl->vel);
        }
    }
}

void fn_1_4760(M781_PLOBJ *pl) { }

void fn_1_4764(M781_PLOBJ *pl) { }

void fn_1_4768(M781_PLOBJ *pl) { }

void fn_1_476C(M781_PLOBJ *pl) { }

/* die: enter. Tumble away from the centre. */
void fn_1_4770(M781_PLOBJ *pl)
{
    HuVecF move;
    HuVecF axis;

    pl->dead = TRUE;
    fn_1_1FE0C(&pl->model);
    fn_1_1420C(&pl->tag);
    PSVECSubtract(&pl->pos, &pl->oldPos, &move);
    pl->vel = move;
    axis.x = pl->pos.z;
    axis.y = 0.0f;
    axis.z = -pl->pos.x;
    C_QUATRotAxisRad(&pl->spin, &axis, 0.05235988f);
}

/* die: update. Tumble, and stop at the edge of the pit. */
void fn_1_4838(M781_PLOBJ *pl)
{
    HuVecF in;
    HuVecF push;
    float x;
    float z;
    float r;

    PSQUATMultiply(&pl->spin, &pl->rot, &pl->rot);
    fn_800A7FB0(&pl->rot, &pl->rot);
    if (!lbl_1_bss_BC) {
        lbl_1_bss_B8 = 1192.365f; /* static float maxR */
        lbl_1_bss_BC = 1;
    }
    x = pl->pos.x;
    z = pl->pos.z;
    r = sqrtf(x * x + z * z);
    r += 180.0;
    if (r > lbl_1_bss_B8) {
        in.x = -pl->pos.x;
        in.y = 0.0f;
        in.z = -pl->pos.z;
        PSVECNormalize(&in, &in);
        r = PSVECDotProduct(&in, &pl->vel);
        if (r <= 0.0f) {
            PSVECScale(&in, &push, -1.0f * r);
            PSVECAdd(&push, &pl->vel, &pl->vel);
        }
    }
    if (pl->vel.y > 0.0f) {
        pl->vel.y = 0.0f;
    }
}

void fn_1_4B08(M781_PLOBJ *pl) { }

/* The demo motion: MP7_DATANUM(0xB00006) for the winners, MP7_DATANUM(0xB00007) for a draw. */
void fn_1_4B0C(s32 draw)
{
    u32 mot;
    if (draw == 0) {
        mot = MP7_DATANUM(0xB00006);
    }
    else {
        mot = MP7_DATANUM(0xB00007);
    }
    lbl_1_bss_C0 = mot;
}

/* demo: enter. */
void fn_1_4B48(M781_PLOBJ *pl)
{
    MtxPtr m0;
    MtxPtr m1;
    MtxPtr m2;

    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->vel.z = 0.0f;
    fn_1_14A48(&pl->player->chr, MP7_DATANUM(0xB00000), 0x40000001);
    if (pl->dead) {
        fn_1_1F2BC(&pl->model, 1);
        fn_1_1F2BC(&pl->model2, 1);
    }
    fn_1_1FD14(&pl->player->chr.model);
    m0 = M781_ModelMtx(pl->player ? &pl->player->chr.model : NULL);
    m1 = M781_ModelMtx(&pl->model);
    m2 = M781_ModelMtx(&pl->model2);
    PSMTXIdentity(m0);
    PSMTXIdentity(m1);
    PSMTXIdentity(m2);
}

/* demo: update. Replays the win motion every 1000 seconds (in effect once). */
void fn_1_4C40(M781_PLOBJ *pl)
{
    M781_PlFieldUpdate(pl);
    if (lbl_1_bss_20 >= pl->motTime) {
        pl->motTime = 1000.0f + lbl_1_bss_20;
        fn_1_14A48(&pl->player->chr, lbl_1_bss_C0, 0);
    }
}

void fn_1_4EB8(M781_PLOBJ *pl) { }

/* Moves the player back towards its last position: pos = old + (pos - old) * t. */
void fn_1_4EBC(M781_PLOBJ *pl, float t)
{
    HuVecF d;
    PSVECSubtract(&pl->pos, &pl->oldPos, &d);
    PSVECScale(&d, &d, t);
    PSVECAdd(&pl->oldPos, &d, &pl->pos);
}

/* Hooks for the players (event id 1): computer input before, bumps after. */
void fn_1_4F18(void)
{
    fn_1_1B7AC(1, fn_1_4F54);
    fn_1_1B8B4(1, fn_1_5164);
}

static inline void M781_VecInit(M781_VECTOR *vec)
{
    M781_VECTOR *p = vec;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
}

/* Before the players: the computer players pick their stick. */
void fn_1_4F54(void)
{
    M781_VECTOR list;
    M781_PLOBJ **it;
    M781_PLOBJ *pl;
    s32 num;
    s32 i;

    M781_VecInit(&list);
    fn_1_1BB3C(1, &list);
    num = list.size;
    lbl_1_bss_C4 = list.data;
    lbl_1_bss_C8 = num;
    for (i = 0; i < num; i++) {
        it = (M781_PLOBJ **)list.data + i;
        pl = *it;
        if (lbl_1_bss_44 && fn_1_21BF8(pl->player)) {
            fn_1_94F4(pl);
        }
    }
    if (list.data) {
        fn_1_110A4(list.data);
    }
}

M781_VECTOR *fn_1_5044(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_50D8(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

/* After the players: bumps. In random order, two standing players closer than 200 are pushed
   apart (a spark between them) and trade the speed they had towards each other. */
void fn_1_5164(void)
{
    M781_VECTOR list;
    M781_PLOBJ **first;
    M781_PLOBJ **last;
    M781_PLOBJ *tmp;
    s32 n;
    s32 num;
    s32 i;
    s32 j;
    M781_PLOBJ *a;
    M781_PLOBJ *b;
    HuVecF d;
    HuVecF mid;
    HuVecF dir;
    HuVecF v;
    HuVecF ma;
    HuVecF mb;
    float dist;
    float over;
    float s;

    M781_VecInit(&list);
    fn_1_1BB3C(1, &list);
    last = (M781_PLOBJ **)list.data + list.size;
    first = list.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            M781_PLOBJ **k = first + fn_1_22FEC(n);
            tmp = *first;
            *first = *k;
            *k = tmp;
        }
    }
    num = list.size;
    for (i = 0; i < num - 1; i++) {
        a = *((M781_PLOBJ **)list.data + i);
        if (a->dead) {
            continue;
        }
        for (j = i + 1; j < num; j++) {
            b = *((M781_PLOBJ **)list.data + j);
            if (b->dead) {
                continue;
            }
            PSVECSubtract(&b->pos, &a->pos, &d);
            dist = PSVECMag(&d);
            over = 200.0f - dist;
            if (over < 0.0f) {
                continue;
            }
            PSVECAdd(&b->pos, &a->pos, &mid);
            PSVECScale(&mid, &mid, 0.5f);
            mid.y += 50.0f;
            fn_1_2470(&mid);
            PSVECNormalize(&d, &dir);
            PSVECScale(&dir, &v, over * 0.5f);
            PSVECAdd(&v, &b->pos, &b->pos);
            PSVECScale(&dir, &v, -over * 0.5f);
            PSVECAdd(&v, &a->pos, &a->pos);
            PSVECSubtract(&a->pos, &a->oldPos, &ma);
            s = PSVECDotProduct(&dir, &ma);
            if (s > 0.0f) {
                PSVECScale(&dir, &v, 3.0f * s);
                PSVECAdd(&v, &b->push, &b->push);
                PSVECScale(&v, &v, -0.5f);
                PSVECAdd(&v, &a->push, &a->push);
            }
            PSVECSubtract(&b->pos, &b->oldPos, &mb);
            s = PSVECDotProduct(&dir, &mb);
            if (s < 0.0f) {
                PSVECScale(&dir, &v, 3.0f * s);
                PSVECAdd(&v, &a->push, &a->push);
                PSVECScale(&v, &v, -0.5f);
                PSVECAdd(&v, &b->push, &b->push);
            }
        }
    }
    if (list.data) {
        fn_1_110A4(list.data);
    }
}

static inline void M781_VecPushPl(M781_VECTOR *vec, M781_PLOBJ **pl)
{
    M781_VectorInsert(vec, (void **)vec->data + vec->size, 1, pl, sizeof(void *), 0x1FFFFFFF);
}

/* The line-up: every winner (or each team with someone standing) enters the demo state and
   stands in a row, 220 apart. */
void fn_1_55D4(void)
{
    M781_VECTOR list;
    s32 num;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    M781_PLOBJ *pl;
    M781_PLOBJ *a;
    M781_PLOBJ *b;
    float w;
    float x0;

    M781_VecInit(&list);
    fn_1_1BB3C(1, &list);
    num = list.size;
    if (lbl_1_bss_46) {
        for (i = 0; i < num; i++) {
            pl = *((M781_PLOBJ **)list.data + i);
            if (!pl->dead) {
                M781_SMSet(&pl->sm, 3);
                M781_VecPushPl(&lbl_1_bss_D8, &pl);
            }
        }
    }
    else {
        for (j = 0; j < num; j += 2) {
            a = *((M781_PLOBJ **)list.data + j);
            b = *((M781_PLOBJ **)list.data + j + 1);
            if (!a->dead || !b->dead) {
                M781_SMSet(&a->sm, 3);
                M781_SMSet(&b->sm, 3);
                M781_VecPushPl(&lbl_1_bss_D8, &a);
                M781_VecPushPl(&lbl_1_bss_D8, &b);
            }
        }
    }
    n = lbl_1_bss_D8.size;
    w = 220.0f;
    x0 = -(w * (n - 1)) * 0.5f;
    for (k = 0; k < n; k++) {
        pl = *((M781_PLOBJ **)lbl_1_bss_D8.data + k);
        pl->pos.x = x0 + w * k;
        pl->pos.y = 0.0f;
        pl->pos.z = 200.0f;
        pl->motTime = 1000.0f + lbl_1_bss_20;
    }
    if (list.data) {
        fn_1_110A4(list.data);
    }
}

/* Staggers the win motions of the line-up by 0.2 seconds. */
void fn_1_5B34(void)
{
    s32 num = lbl_1_bss_D8.size;
    s32 i;
    M781_PLOBJ *pl;

    for (i = 0; i < num; i++) {
        pl = *((M781_PLOBJ **)lbl_1_bss_D8.data + i);
        pl->motTime = lbl_1_bss_20 + 0.2 * i;
    }
}

/* Turns every player to face the centre. */
void fn_1_5BEC(void)
{
    M781_VECTOR list;
    s32 num;
    s32 i;
    M781_PLOBJ *pl;

    M781_VecInit(&list);
    fn_1_1BB3C(1, &list);
    num = list.size;
    for (i = 0; i < num; i++) {
        pl = *((M781_PLOBJ **)list.data + i);
        pl->targetYaw = atan2(-pl->pos.x, -pl->pos.z);
    }
    if (list.data) {
        fn_1_110A4(list.data);
    }
}

/* TRUE for two players of the same team (never in free-for-all). */
BOOL fn_1_5CA8(M781_PLOBJ *a, M781_PLOBJ *b)
{
    if (lbl_1_bss_46) {
        return FALSE;
    }
    return (a->no >> 1) == (b->no >> 1);
}

static inline void M781_TreeKill(M781_TREE *tree)
{
    if (tree) {
        if (tree && tree->root) {
            fn_1_6298(tree, tree->root);
        }
    }
}

M781_PLOBJ *fn_1_5CE4(M781_PLOBJ *pl, s16 del)
{
    if (pl) {
        pl->listener.vtbl = lbl_1_data_154;
        if (&pl->ai) {
            fn_1_110A4(pl->ai);
        }
        if (&pl->sm) {
            M781_TreeKill(&pl->sm.map);
        }
        fn_1_13FA4(&pl->tag2, -1);
        fn_1_13FA4(&pl->tag, -1);
        if (&pl->model2) {
            if (&pl->model2) {
                fn_1_1F274(&pl->model2, -1);
            }
        }
        if (&pl->model) {
            if (&pl->model) {
                fn_1_1F274(&pl->model, -1);
            }
        }
        fn_1_1AFCC(&pl->listener, 0);
        if (del > 0) {
            fn_1_110A4(pl);
        }
    }
    return pl;
}

/* from m781DLL/post:fn_1_26364 */
M781_TIMER *fn_1_5E10(M781_TIMER *timer, s16 del)
{
    if (timer) {
        fn_1_110A4((void *)timer->timer);
        if (del > 0) {
            fn_1_110A4(timer);
        }
    }
    return timer;
}

static inline M781_TREENODE **M781_TreeRootRef(M781_TREENODE **p)
{
    return p;
}
#define M781_TreeRoot(tree) (*M781_TreeRootRef(&(tree)->root))

/* M781_SM destructor. */
M781_SM *fn_1_5E64(M781_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M781_TreeRoot(&sm->map)) {
                fn_1_6298(&sm->map, M781_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_110A4(sm);
        }
    }
    return sm;
}

/* map<s32, M781_STATEDEF> destructor. */
M781_TREE *fn_1_5EF8(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M781_TreeRoot(tree)) {
            fn_1_6298(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

/* allocator::deallocate */
void fn_1_5F7C(void *alloc, void *p, s32 num)
{
    fn_1_110A4(p);
}

/* allocator::destroy (the pair has no destructor) */
void fn_1_5FA4(void *alloc, void *p) { }

/* __tree destructor. */
M781_TREE *fn_1_5FA8(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (M781_TreeRoot(tree)) {
            fn_1_6298(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

static inline u8 M781_StateLess(u8 *comp, s32 *a, s32 *b)
{
    return *a < *b;
}

/* map<s32, M781_STATEDEF>::operator[] */
M781_STATEPAIR *fn_1_6024(M781_TREE *tree, s32 *key)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_TREE_END(tree);
    M781_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M781_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M781_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M781_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M781_STATEPAIR *)&fn_1_6744(tree, parent, left, leftmost, &pair)->key;
    }
    return (M781_STATEPAIR *)&found->key;
}

/* map<s32, M781_STATEDEF>::find */
void fn_1_618C(M781_TREENODE **result, M781_TREE *tree, s32 *key)
{
    M781_TREENODE *node = tree->root;
    M781_TREENODE *lower = M781_TREE_END(tree);

    while (node) {
        if (!M781_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_TREE_END(tree) || M781_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M781_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m781DLL/lib:fn_1_105E0 */
void fn_1_6298(M781_TREE *tree, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_6298(tree, node->left);
    }
    if (node->right) {
        fn_1_6298(tree, node->right);
    }
    fn_1_5FA4(fn_1_6700(tree), &node->key);
    fn_1_5F7C(fn_1_66F8(tree), node, 1);
}

void *fn_1_66F8(M781_TREE *tree)
{
    return &tree->root;
}

void *fn_1_6700(M781_TREE *tree)
{
    return NULL;
}

/* from m781DLL/lib:fn_1_10A4C */
M781_TREE *fn_1_6704(M781_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M781_TREE_END(tree);
    return tree;
}

/* __tree::insert: a new red node under parent, then the rebalance. */
M781_TREENODE *fn_1_6744(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value)
{
    M781_TREENODE *node;
    M781_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(2 * (0x38));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M781_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_68F4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m777DLL/lib:fn_1_DD60 */
void fn_1_68F4(M781_TREENODE *x, M781_TREENODE *root)
{
    M781_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M781_TREE_RED(M781_TREE_PARENT(x))) {
        M781_TREENODE *parent = M781_TREE_PARENT(x);
        M781_TREENODE *grand = M781_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M781_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_6DFC(x, &root);
                }
                M781_TREE_PARENT(x)->parentColor &= ~1;
                M781_TREE_PARENT(M781_TREE_PARENT(x))->parentColor |= 1;
                fn_1_6D34(M781_TREE_PARENT(M781_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M781_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_6D34(x, &root);
                }
                M781_TREE_PARENT(x)->parentColor &= ~1;
                M781_TREE_PARENT(M781_TREE_PARENT(x))->parentColor |= 1;
                fn_1_6DFC(M781_TREE_PARENT(M781_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* from m777DLL/lib:fn_1_E1A0 */
void fn_1_6D34(M781_TREENODE *x, M781_TREENODE **root)
{
    M781_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M781_TREE_PARENT(x)->left) {
        M781_TREE_PARENT(x)->left = y;
    }
    else {
        M781_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m777DLL/lib:fn_1_E1A0 */
void fn_1_6DFC(M781_TREENODE *x, M781_TREENODE **root)
{
    M781_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M781_TREE_PARENT(x)->right) {
        M781_TREE_PARENT(x)->right = y;
    }
    else {
        M781_TREE_PARENT(x)->left = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M781_VECTOR lbl_1_bss_D8;
M781_DTORLINK lbl_1_bss_CC;

/* Static init: the line-up vector and its destructor. */
void fn_1_6EC4(void)
{
    M781_VECTOR *vec = &lbl_1_bss_D8;
    M781_VecInit(vec);
    fn_1_10DD4(vec, (void (*)(void *, s32))fn_1_6F38, &lbl_1_bss_CC);
}

M781_VECTOR *fn_1_6F38(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_6FCC(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M781_VecData(vec)) {
            M781_VecFree(vec);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

/* from m777DLL/game:fn_1_2D58 */
void fn_1_7058(M781_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M781_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void fn_1_7410(void *p) { }

void fn_1_7414(void *p) { }

static inline void M781_AiSMAdd(M781_SM *sm, s32 id, char *name, M781_PTMF update, M781_PTMF enter, M781_PTMF leave)
{
    M781_STATEDEF def = { NULL };
    def.name = name;
    def.update = update;
    def.enter = enter;
    def.leave = leave;
    fn_1_9AD4(&sm->map, &id)->def = def;
}

static inline void M781_AiSMSet(M781_SM *sm, s32 next)
{
    M781_TREENODE *it;
    M781_TREENODE *res;
    M781_PTMF leave;
    M781_PTMF enter;

    fn_1_9C3C(&res, &sm->map, &next);
    it = res;
    if (sm->cur >= 0) {
        leave = fn_1_9AD4(&sm->map, &sm->cur)->def.leave;
        M781_CALLPTMF1(leave, sm->owner);
    }
    enter = ((M781_STATEPAIR *)&it->key)->def.enter;
    M781_CALLPTMF1(enter, sm->owner);
    sm->cur = next;
}

static inline void M781_AiSMUpdate(M781_SM *sm)
{
    M781_PTMF update;

    if (sm->cur >= 0) {
        update = fn_1_9AD4(&sm->map, &sm->cur)->def.update;
        M781_CALLPTMF1(update, sm->owner);
    }
}

/* The brain: four states; level from the player's computer level; random side. */
M781_AI *fn_1_7418(M781_AI *ai, M781_PLOBJ *pl)
{
    u8 comp;
    u8 alloc;

    ai->pl = pl;
    ai->sm.owner = ai;
    ai->sm.cur = -1;
    fn_1_A1B4(&ai->sm.map, &comp, &alloc);
    ai->level = fn_1_21C24(pl->player);
    ai->speed = (ai->level + 1) * 0.25;
    ai->slack = 1.0 - ai->level * 0.25;
    M781_AiSMAdd(&ai->sm, 0, "initial", lbl_1_data_1B8, lbl_1_data_1C4, lbl_1_data_1D0);
    M781_AiSMAdd(&ai->sm, 1, "yabai", lbl_1_data_1DC, lbl_1_data_1E8, lbl_1_data_1F4);
    M781_AiSMAdd(&ai->sm, 2, "kaihi", lbl_1_data_200, lbl_1_data_20C, lbl_1_data_218);
    M781_AiSMAdd(&ai->sm, 3, "totsugeki", lbl_1_data_224, lbl_1_data_230, lbl_1_data_23C);
    M781_AiSMSet(&ai->sm, 0);
    ai->side = fn_1_23048() > 0.5;
    return ai;
}

/* M781_SM destructor (the brain's). */
M781_SM *fn_1_7BB4(M781_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M781_TreeRoot(&sm->map)) {
                fn_1_9D48(&sm->map, M781_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_110A4(sm);
        }
    }
    return sm;
}

M781_TREE *fn_1_7C48(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M781_TreeRoot(tree)) {
            fn_1_9D48(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

/* TRUE when other is a standing opponent further out than this player and less than 100 to
   either side of the line from the centre through it (in reach for a charge). */
static inline BOOL M781_AiInLine(M781_AI *ai, M781_PLOBJ *other)
{
    HuVecF side;
    HuVecF o;
    float r;
    float ro;
    float d;

    if (other->dead) {
        return FALSE;
    }
    if (other == ai->pl) {
        return FALSE;
    }
    if (fn_1_5CA8(other, ai->pl)) {
        return FALSE;
    }
    side.x = -ai->pl->pos.z;
    side.z = ai->pl->pos.x;
    side.y = 0.0f;
    r = PSVECMag(&side);
    if (0.0f == r) {
        return FALSE;
    }
    PSVECScale(&side, &side, 1.0f / r);
    o = other->pos;
    o.y = 0.0f;
    ro = PSVECMag(&o);
    if (ro < r) {
        return FALSE;
    }
    d = PSVECDotProduct(&side, &other->pos);
    return (float)fabs(d) < 100.0f;
}

BOOL fn_1_7CCC(M781_AI *ai, M781_PLOBJ *other)
{
    return M781_AiInLine(ai, other);
}

static inline M781_PLOBJ *M781_AiFindTarget(M781_AI *ai)
{
    s32 i;
    M781_PLOBJ *pl;

    if (ai->level == 0) {
        return NULL;
    }
    for (i = 0; i < lbl_1_bss_C8; i++) {
        pl = ((M781_PLOBJ **)lbl_1_bss_C4)[i];
        if (M781_AiInLine(ai, pl)) {
            return pl;
        }
    }
    return NULL;
}

M781_PLOBJ *fn_1_7ED0(M781_AI *ai)
{
    return M781_AiFindTarget(ai);
}

/* The nearest standing player. */
M781_PLOBJ *fn_1_8154(M781_AI *ai)
{
    M781_PLOBJ *best = NULL;
    float min = 0.0f;
    s32 i;
    M781_PLOBJ *pl;
    float d;

    for (i = 0; i < lbl_1_bss_C8; i++) {
        pl = ((M781_PLOBJ **)lbl_1_bss_C4)[i];
        if (!pl->dead && pl != ai->pl) {
            d = PSVECSquareDistance(&ai->pl->pos, &pl->pos);
            if (!best || min > d) {
                best = pl;
                min = d;
            }
        }
    }
    return best;
}

void fn_1_8260(M781_AI *ai)
{
    M781_AiSMUpdate(&ai->sm);
}

/* Past 600 from the centre: go to yabai. */
static inline BOOL M781_AiDanger(M781_AI *ai)
{
    float r;

    if (ai->level == 0) {
        return FALSE;
    }
    r = PSVECMag(&ai->pl->pos);
    if (r > 600.0f) {
        M781_AiSMSet(&ai->sm, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_82D4(M781_AI *ai)
{
    return M781_AiDanger(ai);
}

BOOL fn_1_8430(M781_AI *ai)
{
    return FALSE;
}

/* A target in line: charge it. */
static inline BOOL M781_AiCharge(M781_AI *ai)
{
    ai->target = M781_AiFindTarget(ai);
    if (ai->target) {
        M781_AiSMSet(&ai->sm, 3);
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_8438(M781_AI *ai)
{
    return M781_AiCharge(ai);
}

void fn_1_8768(M781_AI *ai) { }

/* Circles along the edge: adds the side direction to the stick. */
static inline void M781_AiCircle(M781_AI *ai, HuVecF *in)
{
    if (ai->side) {
        ai->pl->stickX += -in->z;
        ai->pl->stickY += in->x;
    }
    else {
        ai->pl->stickX += in->z;
        ai->pl->stickY += -in->x;
    }
}

/* initial: update. Charge or flee if needed; otherwise head for the middle when near the edge. */
void fn_1_876C(M781_AI *ai)
{
    HuVecF in;
    float r;

    if (M781_AiDanger(ai) || M781_AiCharge(ai)) {
        return;
    }
    PSVECScale(&ai->pl->pos, &in, -1.0f);
    PSVECNormalize(&in, &in);
    if (ai->level >= 2) {
        ai->pl->stickX = in.x;
        ai->pl->stickY = in.z;
        r = PSVECMag(&ai->pl->pos);
        if (r > 610.0f) {
            M781_AiCircle(ai, &in);
        }
    }
    else {
        r = PSVECMag(&ai->pl->pos);
        if (r > 600.0f) {
            ai->pl->stickX = in.x;
            ai->pl->stickY = in.z;
            M781_AiCircle(ai, &in);
        }
    }
}

void fn_1_8D94(M781_AI *ai) { }

void fn_1_8D98(M781_AI *ai) { }

/* yabai: update. Back to the middle; back to initial inside 500. */
void fn_1_8D9C(M781_AI *ai)
{
    HuVecF in;
    float r;

    r = PSVECMag(&ai->pl->pos);
    if (r < 500.0f) {
        M781_AiSMSet(&ai->sm, 0);
    }
    PSVECScale(&ai->pl->pos, &in, -1.0f);
    PSVECNormalize(&in, &in);
    ai->pl->stickX = in.x;
    ai->pl->stickY = in.z;
    r = PSVECMag(&ai->pl->pos);
    if (r > 710.0f) {
        M781_AiCircle(ai, &in);
    }
}

void fn_1_8FD4(M781_AI *ai) { }

void fn_1_8FD8(M781_AI *ai) { }

void fn_1_8FDC(M781_AI *ai) { }

void fn_1_8FE0(M781_AI *ai) { }

/* totsugeki: enter. Charge for 2 to 5 seconds, less on lower levels. */
void fn_1_8FE4(M781_AI *ai)
{
    ai->chargeEnd = lbl_1_bss_20 + ai->speed * fn_1_230A8(2.0f, 5.0f);
}

/* totsugeki: update. Run at the target while it stays in line. */
void fn_1_9044(M781_AI *ai)
{
    HuVecF d;

    if (M781_AiDanger(ai)) {
        return;
    }
    PSVECSubtract(&ai->target->pos, &ai->pl->pos, &d);
    ai->pl->stickX = d.x;
    ai->pl->stickY = d.z;
    if (M781_AiInLine(ai, ai->target)) {
        ai->chargeEnd += 1.0 / 60;
    }
    if (lbl_1_bss_20 > ai->chargeEnd) {
        M781_AiSMSet(&ai->sm, 0);
    }
}

void fn_1_9498(M781_AI *ai) { }

void fn_1_949C(M781_AI *ai, HuVecF *v, float s)
{
    PSVECScale(v, v, s);
    PSVECAdd(v, &ai->steer, &ai->steer);
}

static inline void M781_AiKill(M781_AI *ai)
{
    if (&ai->sm) {
        if (&ai->sm.map) {
            if (&ai->sm.map && M781_TreeRoot(&ai->sm.map)) {
                fn_1_9D48(&ai->sm.map, M781_TreeRoot(&ai->sm.map));
            }
        }
    }
}

/* A computer player's turn: make the brain on the first call, then run it; the stick is
   kept within the unit circle. */
void fn_1_94F4(M781_PLOBJ *pl)
{
    M781_AI *ai;
    M781_AI *old;
    float x;
    float y;
    float len;
    float inv;

    if (pl->ai == NULL) {
        ai = fn_1_10FA4(sizeof(M781_AI));
        if (ai) {
            ai = fn_1_7418(ai, pl);
        }
        if (pl->ai != ai) {
            old = pl->ai;
            if (old) {
                M781_AiKill(old);
                fn_1_110A4(old);
            }
            pl->ai = ai;
        }
    }
    else {
        ai = pl->ai;
        M781_AiSMUpdate(&ai->sm);
    }
    x = pl->stickX;
    y = pl->stickY;
    len = x * x + y * y;
    if (len > 1.0f) {
        inv = 1.0f / sqrtf(len);
        x *= inv;
        y *= inv;
        pl->stickX = x;
        pl->stickY = y;
    }
}

/* When, as t in [0, 1], two moving spheres (p0 to p1 radius r0, q0 to q1 radius r1) touch. */
BOOL fn_1_9764(float *t, HuVecF *p0, HuVecF *p1, float r0, HuVecF *q0, HuVecF *q1, float r1)
{
    HuVecF dp;
    HuVecF dq;
    HuVecF dv;
    HuVecF d0;
    float a;
    float b;
    float c;
    float disc;
    float root;
    u8 still;
    float s;

    PSVECSubtract(p1, p0, &dp);
    PSVECSubtract(q1, q0, &dq);
    PSVECSubtract(&dp, &dq, &dv);
    a = PSVECDotProduct(&dv, &dv);
    still = FALSE;
    if (a < 0.0000001192093f && a > -0.0000001192093f) {
        still = TRUE;
    }
    if (still) {
        return FALSE;
    }
    PSVECSubtract(p0, q0, &d0);
    b = PSVECDotProduct(&d0, &dv);
    c = PSVECDotProduct(&d0, &d0);
    disc = b * b - a * (c - (r0 + r1) * (r0 + r1));
    root = sqrtf(disc);
    *t = (-b - root) / a;
    s = *t;
    return s >= 0.0f && s <= 1.0f;
}

M781_TREE *fn_1_9A58(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (M781_TreeRoot(tree)) {
            fn_1_9D48(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

/* map<s32, M781_STATEDEF>::operator[] (the brain's map). */
M781_STATEPAIR *fn_1_9AD4(M781_TREE *tree, s32 *key)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_TREE_END(tree);
    M781_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M781_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M781_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M781_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M781_STATEPAIR *)&fn_1_A1F4(tree, parent, left, leftmost, &pair)->key;
    }
    return (M781_STATEPAIR *)&found->key;
}

void fn_1_9C3C(M781_TREENODE **result, M781_TREE *tree, s32 *key)
{
    M781_TREENODE *node = tree->root;
    M781_TREENODE *lower = M781_TREE_END(tree);

    while (node) {
        if (!M781_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_TREE_END(tree) || M781_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M781_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_9D48(M781_TREE *tree, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_9D48(tree, node->left);
    }
    if (node->right) {
        fn_1_9D48(tree, node->right);
    }
    fn_1_A3D4(fn_1_A1B0(tree), &node->key);
    fn_1_A3AC(fn_1_A1A8(tree), node, 1);
}

void *fn_1_A1A8(M781_TREE *tree)
{
    return &tree->root;
}

void *fn_1_A1B0(M781_TREE *tree)
{
    return NULL;
}

M781_TREE *fn_1_A1B4(M781_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M781_TREE_END(tree);
    return tree;
}

M781_TREENODE *fn_1_A1F4(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value)
{
    M781_TREENODE *node;
    M781_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(2 * (0x38));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M781_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_68F4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

void fn_1_A3A4(void *alloc, void *p) { }

void fn_1_A3A8(void *p) { }

void fn_1_A3AC(void *alloc, void *p, s32 num)
{
    fn_1_110A4(p);
}

void fn_1_A3D4(void *alloc, void *p) { }

/* ---- the field (A3D8-C1C4) ---- */

const HuVecF lbl_1_rodata_2E0 = { 0.0f, 1.0f, 0.0f };

static inline void M781_FieldSMAdd(M781_SM *sm, s32 id, char *name, M781_PTMF update, M781_PTMF enter, M781_PTMF leave)
{
    M781_STATEDEF def = { NULL };
    def.name = name;
    def.update = update;
    def.enter = enter;
    def.leave = leave;
    fn_1_B8AC(&sm->map, &id)->def = def;
}

static inline void M781_FieldSMSet(M781_SM *sm, s32 next)
{
    M781_TREENODE *it;
    M781_TREENODE *res;
    M781_PTMF leave;
    M781_PTMF enter;

    fn_1_BA14(&res, &sm->map, &next);
    it = res;
    if (sm->cur >= 0) {
        leave = fn_1_B8AC(&sm->map, &sm->cur)->def.leave;
        M781_CALLPTMF1(leave, sm->owner);
    }
    enter = ((M781_STATEPAIR *)&it->key)->def.enter;
    M781_CALLPTMF1(enter, sm->owner);
    sm->cur = next;
}

static inline void M781_FieldSMUpdate(M781_SM *sm)
{
    M781_PTMF update;

    if (sm->cur >= 0) {
        update = fn_1_B8AC(&sm->map, &sm->cur)->def.update;
        M781_CALLPTMF1(update, sm->owner);
    }
}

/* The field: two models, flat, waiting for the demo state. */
M781_FIELD *fn_1_A3D8(M781_FIELD *field, M781_MODEL *model, M781_MODEL *model2)
{
    u8 comp;
    u8 alloc;
    M781_EASE ease;

    fn_1_1AEF0(&field->listener, 0);
    field->listener.vtbl = lbl_1_data_31C;
    field->model = model;
    field->model2 = model2;
    field->time = 0;
    fn_1_2AE0(&field->tilt, 0.0f, 0);
    fn_1_2AE0(&field->rise, 0.0f, 0);
    fn_1_2AE0(&field->angle, 0.0f, 0);
    field->sm.owner = field;
    field->sm.cur = -1;
    fn_1_BF8C(&field->sm.map, &comp, &alloc);
    field->time = fn_1_F4(1);
    field->from.x = 0.0f;
    field->from.y = 1.0f;
    field->from.z = 0.0f;
    field->to.x = 0.0f;
    field->to.y = 1.0f;
    field->to.z = 0.0f;
    field->rot.x = 0.0f;
    field->rot.y = 0.0f;
    field->rot.z = 0.0f;
    field->rot.w = 1.0f;
    fn_1_2AE0(&ease, 0.0f, 0);
    field->tilt = ease;
    M781_FieldSMAdd(&field->sm, 0, "demo", lbl_1_data_2A0, lbl_1_data_2AC, lbl_1_data_2B8);
    M781_FieldSMAdd(&field->sm, 1, "game", lbl_1_data_2C4, lbl_1_data_2D0, lbl_1_data_2DC);
    M781_FieldSMAdd(&field->sm, 2, "stop", lbl_1_data_2E8, lbl_1_data_2F4, lbl_1_data_300);
    field->pos.x = 0.0f;
    field->pos.y = 0.0f;
    field->pos.z = 0.0f;
    return field;
}

M781_SM *fn_1_AA38(M781_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M781_TreeRoot(&sm->map)) {
                fn_1_BB20(&sm->map, M781_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_110A4(sm);
        }
    }
    return sm;
}

M781_TREE *fn_1_AACC(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M781_TreeRoot(tree)) {
            fn_1_BB20(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

M781_FIELD *fn_1_AB50(M781_FIELD *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_31C;
        if (&field->sm) {
            if (&field->sm.map) {
                if (&field->sm.map && M781_TreeRoot(&field->sm.map)) {
                    fn_1_BB20(&field->sm.map, M781_TreeRoot(&field->sm.map));
                }
            }
        }
        fn_1_1AFCC(&field->listener, 0);
        if (del > 0) {
            fn_1_110A4(field);
        }
    }
    return field;
}

/* The demo state. */
void fn_1_AC08(M781_FIELD *field)
{
    M781_FieldSMSet(&field->sm, 0);
}

/* The game state: the field starts to tilt. */
void fn_1_ACDC(M781_FIELD *field)
{
    M781_FieldSMSet(&field->sm, 1);
}

/* The stop state: the field levels out. */
void fn_1_ADB0(M781_FIELD *field)
{
    M781_FieldSMSet(&field->sm, 2);
}

/* A new tilt: from the current normal to a random one deg degrees off vertical, over sec. */
static inline void M781_FieldTilt(M781_FIELD *field, float sec, float deg)
{
    HuVecF *to;
    float rad;
    float s;
    float mag;
    float scale;

    field->from.x = field->plane.n.x;
    field->from.y = field->plane.n.y;
    field->from.z = field->plane.n.z;
    to = &field->to;
    to->y = 0.0f;
    to->x = fn_1_230A8(-1.0f, 1.0f);
    to->z = fn_1_230A8(-1.0f, 1.0f);
    rad = 0.017453292f * deg;
    s = sin(rad);
    mag = PSVECMag(to);
    scale = (mag > s) ? s / mag : 1.0f;
    PSVECScale(to, to, scale);
    to->y = cos(rad);
    PSVECNormalize(to, to);
    fn_1_2B24(&field->tilt, 0.0f, 1.0f, fn_1_C17C(sec));
}

void fn_1_AE84(M781_FIELD *field, float sec, float deg)
{
    M781_FieldTilt(field, sec, deg);
}

/* Per frame: the state, then the tilt eased between from and to, the models and the plane. */
void fn_1_B038(M781_FIELD *field)
{
    float t;
    HuVecF n;
    HuVecF pos;
    MtxPtr mtx;

    M781_FieldSMUpdate(&field->sm);
    t = fn_1_B360(fn_1_2B58(&field->tilt));
    n.x = (1.0 - t) * field->from.x + t * field->to.x;
    n.y = (1.0 - t) * field->from.y + t * field->to.y;
    n.z = (1.0 - t) * field->from.z + t * field->to.z;
    PSVECNormalize(&n, &n);
    fn_1_1E99C((M781_QUAT *)&field->rot, (HuVecF *)&lbl_1_rodata_2E0, &n);
    mtx = fn_1_1F81C(field->model);
    PSMTXQuat(mtx, &field->rot);
    PSMTXTransApply(mtx, mtx, field->pos.x, field->pos.y, field->pos.z);
    pos = field->pos;
    pos.y -= 100.0f;
    fn_1_1F3DC(field->model2, &pos);
    fn_1_21A34(&field->plane, &n, &field->pos);
}

/* TRUE when pos is on the disc (within 925 of its centre). */
BOOL fn_1_B2E8(M781_FIELD *field, HuVecF *pos)
{
    float d = PSVECSquareDistance(pos, &field->pos);
    double r = 925.0;
    return d < r * r;
}

/* Smoothstep. */
float fn_1_B360(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

/* demo: enter. The field rises over two seconds. */
void fn_1_B3B8(M781_FIELD *field)
{
    fn_1_2B24(&field->rise, 0.0f, 1.0f, fn_1_F4(2));
    fn_1_D4D0(0x794);
}

/* demo: update. */
void fn_1_B410(M781_FIELD *field)
{
    float t = fn_1_2B58(&field->rise);
    t = M781_Smooth(t);
    field->pos.y = t * -200.0f + (1.0f - t) * -4000.0f;
}

void fn_1_B500(M781_FIELD *field) { }

/* game: enter. The tilt grows from 10 to 25 degrees over thirty seconds. */
void fn_1_B504(M781_FIELD *field)
{
    fn_1_2B24(&field->angle, 10.0f, 25.0f, fn_1_F4(30));
}

/* game: update. A new tilt every 2.5 seconds. */
void fn_1_B554(M781_FIELD *field)
{
    float deg = fn_1_2B58(&field->angle);
    u8 now = FALSE;

    if (field->time > 0) {
        if (--field->time == 0) {
            now = TRUE;
        }
    }
    if (now) {
        field->time = fn_1_C17C(2.5f);
        M781_FieldTilt(field, 1.4f, deg);
        fn_1_D4D0(0x795);
    }
}

void fn_1_B788(M781_FIELD *field) { }

/* stop: enter. Level out over a second. */
void fn_1_B78C(M781_FIELD *field)
{
    field->from.x = field->plane.n.x;
    field->from.y = field->plane.n.y;
    field->from.z = field->plane.n.z;
    field->to.x = 0.0f;
    field->to.y = 1.0f;
    field->to.z = 0.0f;
    fn_1_2B24(&field->tilt, 0.0f, 1.0f, fn_1_F4(1));
}

void fn_1_B828(M781_FIELD *field) { }

void fn_1_B82C(M781_FIELD *field) { }

M781_TREE *fn_1_B830(M781_TREE *tree, s16 del)
{
    if (tree) {
        if (M781_TreeRoot(tree)) {
            fn_1_BB20(tree, M781_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

/* map<s32, M781_STATEDEF>::operator[] (the field's map). */
M781_STATEPAIR *fn_1_B8AC(M781_TREE *tree, s32 *key)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_TREE_END(tree);
    M781_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M781_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M781_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M781_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M781_STATEPAIR *)&fn_1_BFCC(tree, parent, left, leftmost, &pair)->key;
    }
    return (M781_STATEPAIR *)&found->key;
}

void fn_1_BA14(M781_TREENODE **result, M781_TREE *tree, s32 *key)
{
    M781_TREENODE *node = tree->root;
    M781_TREENODE *lower = M781_TREE_END(tree);

    while (node) {
        if (!M781_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_TREE_END(tree) || M781_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M781_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_BB20(M781_TREE *tree, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_BB20(tree, node->left);
    }
    if (node->right) {
        fn_1_BB20(tree, node->right);
    }
    fn_1_C1C0(fn_1_BF88(tree), &node->key);
    fn_1_C198(fn_1_BF80(tree), node, 1);
}

void *fn_1_BF80(M781_TREE *tree)
{
    return &tree->root;
}

void *fn_1_BF88(M781_TREE *tree)
{
    return NULL;
}

M781_TREE *fn_1_BF8C(M781_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M781_TREE_END(tree);
    return tree;
}

M781_TREENODE *fn_1_BFCC(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_STATEPAIR *value)
{
    M781_TREENODE *node;
    M781_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(2 * (0x38));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M781_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_68F4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m777DLL/game:fn_1_1144 */
float fn_1_C17C(float sec)
{
    return 60.0f * sec;
}

void fn_1_C190(void *alloc, void *p) { }

void fn_1_C194(void *p) { }

void fn_1_C198(void *alloc, void *p, s32 num)
{
    fn_1_110A4(p);
}

void fn_1_C1C0(void *alloc, void *p) { }

/* ---- the player order by group (C1C4-D0D0, as in m777) ---- */

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M781_PIVOT_s {
    u8 op;
    s32 *pivot;
} M781_PIVOT;

void fn_1_C5C8(s32 *first, s32 *last);
void fn_1_C82C(s32 *a, s32 *b, s32 *c);
s32 *fn_1_C91C(s32 *first, s32 *last, M781_PIVOT *pred);
s32 *fn_1_CC48(s32 *first, s32 *last, M781_PIVOT *pred);
void fn_1_D030(s32 *first, s32 *last);

#define M781_LESS(x, pred) ((x) < *(pred)->pivot)
#define M781_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

s32 lbl_1_bss_E8;
s8 lbl_1_bss_EC;

static inline void M781_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_C5C8(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* from m777DLL/game:fn_1_9330 */
void fn_1_C1C4(s32 *order, s32 num)
{
    M781_GroupOrder(order, num);
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_C278(s32 *out)
{
    s32 order[4];
    s32 i;

    M781_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_C354(s32 *out)
{
    s32 order[4];
    s32 i;

    M781_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_93E4 */
void fn_1_C430(s32 *out)
{
    s32 order[4];
    s32 i;

    M781_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m777DLL/game:fn_1_9678 */
void fn_1_C50C(s32 *order)
{
    M781_GroupOrder(order, 8);
}

/* from m777DLL/game:fn_1_9734 */
void fn_1_C5C8(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M781_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_D030(first, last);
            return;
        }
        if (!lbl_1_bss_EC) {
            lbl_1_bss_E8 = -4;
            lbl_1_bss_EC = 1;
        }
        a = first + (num / 4 + lbl_1_bss_E8 % 5);
        if (++lbl_1_bss_E8 >= 5) {
            lbl_1_bss_E8 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_E8 % 5);
        if (++lbl_1_bss_E8 >= 5) {
            lbl_1_bss_E8 = -4;
        }
        c = last - 1;
        fn_1_C82C(a, b, c);
        pred.pivot = c;
        mid = fn_1_C91C(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_CC48(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_C5C8(first, mid);
            first = mid;
        }
        else {
            fn_1_C5C8(mid, last);
            last = mid;
        }
    }
}

/* from m777DLL/game:fn_1_9998 */
void fn_1_C82C(s32 *a, s32 *b, s32 *c)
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
s32 *fn_1_C91C(s32 *first, s32 *last, M781_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M781_LESS(*first, pred);
    last--;
    outLast = !M781_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M781_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M781_LESS(*first, pred)) {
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
        while (M781_LESS(*i, pred)) {
            i++;
        }
        while (!M781_LESS(*--j, pred)) { }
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
s32 *fn_1_CC48(s32 *first, s32 *last, M781_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M781_NOTGREATER(*first, pred);
    last--;
    outLast = !M781_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M781_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M781_NOTGREATER(*first, pred)) {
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
        while (M781_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M781_NOTGREATER(*--j, pred)) { }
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
void fn_1_D030(s32 *first, s32 *last)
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

/* ---- game .data (target order) ---- */

M781_CAMQUAT lbl_1_data_0 = { { 0.0f, -2616.401123046875f, 673.8489990234375f }, { -0.4568180739879608f, 0.0f, -0.0f, 0.8895602226257324f } };
M781_CAMQUAT lbl_1_data_1C = { { 0.0f, 2363.59912109375f, 1033.8489990234375f }, { -0.5660787224769592f, 0.0f, -0.0f, 0.8243513107299805f } };
M781_CAMQUAT lbl_1_data_38 = { { 0.0f, 1664.0543212890625f, 1653.8489990234375f }, { -0.43470022082328796f, 0.0f, -0.0f, 0.9005752801895142f } };
s32 lbl_1_data_54[8] = { 0, 1, 2, 3, 6, 7, 4, 5 };
void *lbl_1_data_74[4] = { NULL, NULL, fn_1_25C4, fn_1_2668 };
void *lbl_1_data_84[11] = { NULL, NULL, fn_1_10D8, fn_1_1338, fn_1_15BC, fn_1_244C, NULL, NULL, fn_1_2C74, fn_1_2C6C, fn_1_1CD0 };

/* ---- game .bss ---- */

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
float lbl_1_bss_20;
u8 lbl_1_bss_44;
u8 lbl_1_bss_45;
u8 lbl_1_bss_46;
s32 lbl_1_bss_48[8];
M781_PLOBJ *lbl_1_bss_68[8];
M781_FIELD *lbl_1_bss_88;
M781_MODEL *lbl_1_bss_8C;
M781_GAMESYS *lbl_1_bss_90;
s16 lbl_1_bss_94;
M781_CAMQUAT *lbl_1_bss_98;
M781_CAMQUAT *lbl_1_bss_9C;
s32 lbl_1_bss_A8;
float lbl_1_bss_B8;
s8 lbl_1_bss_BC;
u32 lbl_1_bss_C0;
void *lbl_1_bss_C4;
s32 lbl_1_bss_C8;

/* state tables and vtables */
M781_PTMF lbl_1_data_B0 = { 0, -1, fn_1_42D0 };
M781_PTMF lbl_1_data_BC = { 0, -1, fn_1_4244 };
M781_PTMF lbl_1_data_C8 = { 0, -1, fn_1_4760 };
M781_PTMF lbl_1_data_D4 = { 0, -1, fn_1_4768 };
M781_PTMF lbl_1_data_E0 = { 0, -1, fn_1_4764 };
M781_PTMF lbl_1_data_EC = { 0, -1, fn_1_476C };
M781_PTMF lbl_1_data_F8 = { 0, -1, fn_1_4838 };
M781_PTMF lbl_1_data_104 = { 0, -1, fn_1_4770 };
M781_PTMF lbl_1_data_110 = { 0, -1, fn_1_4B08 };
M781_PTMF lbl_1_data_11C = { 0, -1, fn_1_4C40 };
M781_PTMF lbl_1_data_128 = { 0, -1, fn_1_4B48 };
M781_PTMF lbl_1_data_134 = { 0, -1, fn_1_4EB8 };
void *lbl_1_data_154[4] = { NULL, NULL, fn_1_5CE4, fn_1_3828 };
M781_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_876C };
M781_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_8768 };
M781_PTMF lbl_1_data_1D0 = { 0, -1, fn_1_8D94 };
M781_PTMF lbl_1_data_1DC = { 0, -1, fn_1_8D9C };
M781_PTMF lbl_1_data_1E8 = { 0, -1, fn_1_8D98 };
M781_PTMF lbl_1_data_1F4 = { 0, -1, fn_1_8FD4 };
M781_PTMF lbl_1_data_200 = { 0, -1, fn_1_8FDC };
M781_PTMF lbl_1_data_20C = { 0, -1, fn_1_8FD8 };
M781_PTMF lbl_1_data_218 = { 0, -1, fn_1_8FE0 };
M781_PTMF lbl_1_data_224 = { 0, -1, fn_1_9044 };
M781_PTMF lbl_1_data_230 = { 0, -1, fn_1_8FE4 };
M781_PTMF lbl_1_data_23C = { 0, -1, fn_1_9498 };
M781_PTMF lbl_1_data_2A0 = { 0, -1, fn_1_B410 };
M781_PTMF lbl_1_data_2AC = { 0, -1, fn_1_B3B8 };
M781_PTMF lbl_1_data_2B8 = { 0, -1, fn_1_B500 };
M781_PTMF lbl_1_data_2C4 = { 0, -1, fn_1_B554 };
M781_PTMF lbl_1_data_2D0 = { 0, -1, fn_1_B504 };
M781_PTMF lbl_1_data_2DC = { 0, -1, fn_1_B788 };
M781_PTMF lbl_1_data_2E8 = { 0, -1, fn_1_B828 };
M781_PTMF lbl_1_data_2F4 = { 0, -1, fn_1_B78C };
M781_PTMF lbl_1_data_300 = { 0, -1, fn_1_B82C };
void *lbl_1_data_31C[4] = { NULL, NULL, fn_1_AB50, fn_1_B038 };

/* The library's heap size (read by lib.c). */
const s32 lbl_1_rodata_10 = 2 * 0x20000;

/* The game's static initialisers, in target order. */
