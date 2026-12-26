#include "REL/m708DLL.h"
#include "REL/m708DLL_vec.h"

/* The clock minigame: four players turn a dial to the hour that a shuffled picture shows,
   against a real-time clock on the wall. */

#define M708_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M708_SETSTATE(obj, lbl)      \
    {                                \
        M708_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
#define M708_SWAP(a, b)   \
    do {                  \
        void *t_ = *(a);  \
        *(a) = *(b);      \
        *(b) = t_;        \
    } while (0)

static inline void *M708_VecData(M708_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M708_VecFree(M708_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_C444(data);
}

typedef struct M708_INPUT_s M708_INPUT;
typedef struct M708_DIAL_s M708_DIAL;
typedef struct M708_MARK_s M708_MARK;

/* A player's mark over their head: a circle for a right answer, a cross for a wrong one (0x1C). */
struct M708_MARK_s {
    M708_MOTMODEL mm; /* 0x00 */
    s32 no; /* 0x10 */
    u8 busy : 1; /* 0x14: the mark is showing */
    u8 closing : 1; /* the closing motion is playing */
    s32 seTimer; /* 0x18: frames to the repeat sound */
};

/* The camera director (lbl_1_bss_C, 0xD0): the opening camera motion, then a fixed view. */
typedef struct M708_CAMDIR_s {
    M708_CAMERA cam; /* 0x00 */
    M708_LISTENER listener; /* 0x24 */
    M708_EVRECV recv; /* 0x34 */
    void **vtbl; /* 0x38 */
    M708_CAMMOTION motion; /* 0x3C */
    M708_CAMQUAT pose0; /* 0x58 */
    M708_CAMQUAT pose1; /* 0x74 */
    M708_EASE ease; /* 0x90 */
    u8 zoomed; /* 0xA4 */
    M708_DEBUGCAM dbg; /* 0xA8 */
} M708_CAMDIR;

typedef struct M708_RUNNER_s M708_RUNNER;

/* An input source for a player's dial (vtbl: dtor, reset, update). */
struct M708_INPUT_s {
    void **vtbl; /* 0x00 */
    M708_RUNNER *player; /* 0x04 */
};

/* A human player: up and down on the pad turn the dial, A decides. */
typedef struct M708_PADINPUT_s {
    M708_INPUT base; /* 0x00 */
    s32 last; /* 0x08: the direction held last frame */
    s32 repeat; /* 0x0C: frames to the next repeat */
} M708_PADINPUT;

/* A computer player: turns towards the answer, off by a few steps on the lower levels. */
typedef struct M708_COMINPUT_s {
    M708_INPUT base; /* 0x00 */
    s32 level; /* 0x08 */
    s32 wait; /* 0x0C */
    s32 miss; /* 0x10 */
} M708_COMINPUT;

/* Computer timing per level: the wait range in seconds and how far off it may be. */
typedef struct M708_COMLEVEL_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    s32 miss; /* 0x08 */
} M708_COMLEVEL;

/* Makes the camera, the clock and the players (lbl_1_bss_28). */
typedef struct M708_FACTORY_s {
    u8 unused;
} M708_FACTORY;

/* The game's systems (0x3C). */
typedef struct M708_GAMESYS_s {
    void *owner; /* 0x00 */
    M708_GOBJMAN objMan; /* 0x04 */
    M708_TIMER timer; /* 0x34 */
    M708_FACTORY factory; /* 0x38 */
    u8 busy; /* 0x39: a round is running */
    u8 done; /* 0x3A: someone has won */
} M708_GAMESYS;

/* The minigame (vtbl lbl_1_data_90). */
typedef struct M708_GAME_s {
    M708_MGCORE core; /* 0x000 */
    M708_THREAD thread; /* 0x030 */
    M708_EVRECV recv; /* 0x368 */
    M708_GAMESYS *sys; /* 0x36C */
} M708_GAME;

/* The clock on the wall (lbl_1_bss_24, 0x30): its hands follow a running calendar time. */
typedef struct M708_CLOCK_s {
    M708_LISTENER listener; /* 0x00 */
    M708_EVRECV recv; /* 0x10 */
    M708_MODEL model; /* 0x14 */
    M708_MODEL face; /* 0x16 */
    OSTime time; /* 0x18 */
    float *sec; /* 0x20: the second hand's rotation */
    float *min; /* 0x24 */
    float *hour; /* 0x28 */
} M708_CLOCK;

/* A player (0x54). */
struct M708_RUNNER_s {
    M708_PLAYER player; /* 0x00 */
    M708_LISTENER listener; /* 0x18 */
    void **vtbl; /* 0x28 */
    M708_PTMF state; /* 0x2C */
    u8 correct : 1; /* 0x38 */
    s32 timer; /* 0x3C */
    M708_DIAL *dial; /* 0x40 */
    M708_MARK *mark; /* 0x44 */
    M708_ICONROW *icons; /* 0x48 */
    M708_INPUT *input; /* 0x4C */
    u8 active : 1; /* 0x50: the round is open for this player */
};

/* The race manager: receives the game's events (vtbl lbl_1_data_250, 0x14). */
typedef struct M708_RACE_s {
    M708_EVRECV recv; /* 0x00 */
    M708_LISTENER listener; /* 0x04 */
} M708_RACE;

/* A player's dial (0x38): a number board turned one step at a time. */
struct M708_DIAL_s {
    M708_LISTENER listener; /* 0x00 */
    M708_MOTMODEL mm; /* 0x10 */
    s32 no; /* 0x20 */
    s16 anim0; /* 0x24 */
    s16 anim1; /* 0x26 */
    s32 cur; /* 0x28 */
    s32 target; /* 0x2C */
    s32 speed; /* 0x30 */
    s32 seTimer; /* 0x34 */
};

/* The picture to match (lbl_1_bss_18, 0x34): a shuffled order of its frames. */
typedef struct M708_TARGET_s {
    M708_LISTENER listener; /* 0x00 */
    M708_EVRECV recv; /* 0x10 */
    M708_SPR2D *spr; /* 0x14 */
    M708_SPR2D *frame; /* 0x18 */
    M708_VECTOR order; /* 0x1C: s32 frame numbers */
    s32 index; /* 0x28: the round's frame, -1 before the first */
    s32 spin; /* 0x2C: frames of the shuffle display, 0 when stopped */
    s32 se; /* 0x30 */
} M708_TARGET;

extern struct M708_TARGET_s *lbl_1_bss_18;
extern s32 lbl_1_bss_9C;
typedef BOOL (*M708_RUNLESS)(M708_RUNNER *a, M708_RUNNER *b);

M708_MARK *fn_1_0(M708_MARK *mark, s32 no);
M708_MARK *fn_1_D0(M708_MARK *mark, s16 del);
void fn_1_128(M708_MARK *mark, u8 right);
void fn_1_200(M708_MARK *mark, u8 right);
u8 fn_1_28C(M708_MARK *mark);
void fn_1_37C(void);
M708_CAMDIR *fn_1_444(M708_CAMDIR *dir);
M708_CAMDIR *fn_1_61C(M708_CAMDIR *dir, s16 del);
void fn_1_6D0(M708_CAMDIR *dir);
void fn_1_730(M708_CAMDIR *dir, M708_EVMSG *msg);
void fn_1_7B0(M708_CAMDIR *dir, M708_CAMQUAT *pose, float sec);
void fn_1_91C(M708_CAMDIR *dir);
void fn_1_B0C(M708_CAMDIR *dir);
void fn_1_BD4(M708_CAMDIR *dir);
void *fn_1_CE8(void *obj, s16 del);
void fn_1_D88(M708_EASE *ease, float from, float to, s32 num);
void fn_1_E9C(void);
M708_PADINPUT *fn_1_F00(M708_PADINPUT *in, M708_RUNNER *player);
M708_PADINPUT *fn_1_F30(M708_PADINPUT *in, s16 del);
void fn_1_F9C(M708_PADINPUT *in);
M708_COMINPUT *fn_1_1114(M708_COMINPUT *in, M708_RUNNER *player);
M708_COMINPUT *fn_1_117C(M708_COMINPUT *in, s16 del);
void fn_1_11E8(M708_COMINPUT *in);
void fn_1_12AC(M708_COMINPUT *in);
M708_INPUT *fn_1_1398(M708_INPUT *in, s16 del);
void fn_1_13F0(M708_INPUT *in);
M708_FACTORY *fn_1_13F4(M708_FACTORY *f);
M708_FACTORY *fn_1_1404(M708_FACTORY *f, s16 del);
void fn_1_1468(M708_FACTORY *f);
void fn_1_14AC(M708_FACTORY *f);
void fn_1_14F0(M708_FACTORY *f);
void *fn_1_1514(void *obj, s16 del);
void fn_1_1570(void);
M708_GAME *fn_1_15A0(M708_GAME *game);
M708_GAME *fn_1_1688(M708_GAME *game, s16 del);
void fn_1_177C(M708_GAME *game);
void fn_1_17E4(M708_GAME *game);
void fn_1_181C(M708_GAME *game);
void fn_1_1820(M708_GAME *game, M708_EVMSG *msg);
void fn_1_1874(M708_GAME *game);
void fn_1_19F8(M708_GAME *game);
void fn_1_1B6C(M708_GAME *game);
void fn_1_1C08(M708_GAME *game, float sec);
M708_GAMESYS **fn_1_1CC8(M708_GAMESYS **ptr, s16 del);
void fn_1_1D60(void);
void fn_1_1E74(void);
M708_CLOCK *fn_1_1EF4(M708_CLOCK *clock);
M708_MODEL *fn_1_2048(M708_MODEL *model, s16 del);
M708_CLOCK *fn_1_20A8(M708_CLOCK *clock, s16 del);
void fn_1_2188(M708_CLOCK *clock);
void fn_1_21B0(M708_CLOCK *clock, M708_EVMSG *msg);
void fn_1_2208(M708_CLOCK *clock);
void fn_1_2448(M708_CLOCK *clock);
void *fn_1_2564(void *obj, s16 del);
void fn_1_25C0(void);
void fn_1_2600(void);
void fn_1_2724(M708_PTMF *func);
BOOL fn_1_2834(M708_RUNNER *a, M708_RUNNER *b);
M708_RUNNER *fn_1_28CC(M708_RUNNER *r, s32 no);
M708_RUNNER *fn_1_2BF8(M708_RUNNER *r, s16 del);
void fn_1_2D44(M708_RUNNER *r);
void fn_1_2D7C(void);
M708_VECTOR *fn_1_3100(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_3194(M708_VECTOR *vec, s16 del);
void fn_1_3220(void);
void fn_1_3270(void);
u8 fn_1_33A8(void);
void fn_1_3454(M708_RUNNER *r);
void fn_1_3458(M708_RUNNER *r);
void fn_1_3494(M708_RUNNER *r);
void fn_1_34D8(M708_RUNNER *r);
void fn_1_3558(M708_RUNNER *r);
void fn_1_3600(M708_RUNNER *r);
void fn_1_3698(M708_RUNNER *r, s32 dir);
void fn_1_36DC(M708_RUNNER *r);
void fn_1_37A4(M708_RUNNER *r);
void fn_1_3830(M708_RUNNER *r);
void fn_1_396C(M708_RUNNER *r);
void fn_1_3A34(M708_RUNNER *r);
void fn_1_3AB4(M708_RUNNER *r);
void fn_1_3AC8(M708_RUNNER *r);
void fn_1_3B98(M708_RUNNER *r);
M708_RACE *fn_1_3C98(M708_RACE *race, s16 del);
void fn_1_3D18(M708_RACE *race, M708_EVMSG *msg);
void fn_1_4880(M708_RACE *race);
void **fn_1_4884(void **ptr, s16 del);
void **fn_1_4900(void **ptr, s16 del);
M708_MARK **fn_1_497C(M708_MARK **ptr, s16 del);
void **fn_1_49D4(void **ptr, s16 del);
M708_VECTOR *fn_1_4A50(M708_VECTOR *vec, s16 del);
void fn_1_5014(M708_RUNNER **first, M708_RUNNER **last, M708_RUNLESS less);
void fn_1_53F4(M708_RUNNER **a, M708_RUNNER **b, M708_RUNNER **c, M708_RUNLESS less);
void fn_1_5514(M708_RUNNER **first, M708_RUNNER **last, M708_RUNLESS less);
void fn_1_55D0(void);
M708_DIAL *fn_1_56A4(M708_DIAL *dial, s32 no);
M708_DIAL *fn_1_576C(M708_DIAL *dial, s16 del);
s32 fn_1_57DC(void);
void fn_1_5800(void);
M708_VECTOR *fn_1_59DC(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_5A70(M708_VECTOR *vec, s16 del);
void fn_1_5AFC(M708_DIAL *dial);
void fn_1_5B60(M708_DIAL *dial, s32 step);
void fn_1_5C54(M708_DIAL *dial);
void fn_1_5C60(M708_DIAL *dial);
s32 fn_1_5C90(M708_DIAL *dial);
void fn_1_5C98(M708_DIAL *dial);
M708_TARGET *fn_1_5E38(M708_TARGET *t, s32 pick);
M708_VECTOR *fn_1_6414(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_64A8(M708_VECTOR *vec, s16 del);
M708_TARGET *fn_1_6534(M708_TARGET *t, s16 del);
s32 fn_1_6658(M708_TARGET *t);
void fn_1_66DC(M708_TARGET *t);
void fn_1_675C(M708_TARGET *t);
void fn_1_67DC(M708_TARGET *t);
void fn_1_689C(M708_TARGET *t, M708_EVMSG *msg);
void fn_1_69A8(M708_TARGET *t);
void fn_1_6A08(M708_TARGET *t);
void fn_1_6B7C(void);
M708_SPR2D **fn_1_6BAC(M708_SPR2D **ptr, s16 del);
void *fn_1_6C04(void *obj, s16 del);

void fn_1_100D0(M708_CHARMODEL *chr);

/* ==== the players' marks ==== */

const u32 lbl_1_rodata_10[4] = { MP7_DATANUM(0x570006), MP7_DATANUM(0x570007), MP7_DATANUM(0x570008), MP7_DATANUM(0x570009) };
const u32 lbl_1_rodata_20[4] = { MP7_DATANUM(0x57000A), MP7_DATANUM(0x57000B), MP7_DATANUM(0x57000C), MP7_DATANUM(0x57000D) };

M708_MARK *fn_1_0(M708_MARK *mark, s32 no)
{
    fn_1_1B870(&mark->mm, lbl_1_rodata_10[no]);
    mark->no = no;
    mark->busy = TRUE;
    mark->closing = FALSE;
    mark->seTimer = 0;
    fn_1_1A5D8(&mark->mm.model, 1 << no);
    fn_1_1A5A0(&mark->mm.model, 3);
    fn_1_1BB28(&mark->mm, (u32 *)lbl_1_rodata_20, 4);
    fn_1_1A20C(&mark->mm.model, 0x40000080);
    fn_1_1A20C(&mark->mm.model, 1);
    return mark;
}

M708_MARK *fn_1_D0(M708_MARK *mark, s16 del)
{
    if (mark) {
        fn_1_1BA00(&mark->mm, 0);
        if (del > 0) {
            fn_1_C444(mark);
        }
    }
    return mark;
}

/* Shows the circle or the cross. */
void fn_1_128(M708_MARK *mark, u8 right)
{
    u32 motion;
    if (right) {
        motion = MP7_DATANUM(0x57000A);
    }
    else {
        motion = MP7_DATANUM(0x57000C);
    }
    fn_1_1BE6C(&mark->mm, motion, 0);
    fn_1_1A244(&mark->mm.model, 0x40000080);
    fn_1_1A244(&mark->mm.model, 1);
    mark->busy = FALSE;
    fn_1_7070(mark->no + 0x52A);
    if (!right) {
        s32 time = fn_1_368(0.5);
        mark->seTimer = time;
    }
}

/* Plays the closing motion of the circle or the cross. */
void fn_1_200(M708_MARK *mark, u8 right)
{
    if (right) {
        fn_1_1BE6C(&mark->mm, MP7_DATANUM(0x57000B), 0);
        fn_1_7070(mark->no + 0x52E);
    }
    else {
        fn_1_1BE6C(&mark->mm, MP7_DATANUM(0x57000D), 0);
        fn_1_7070(mark->no + 0x532);
    }
    mark->closing = TRUE;
}

/* TRUE once the mark's motion has ended. */
u8 fn_1_28C(M708_MARK *mark)
{
    u8 fire;
    if (mark->busy) {
        return TRUE;
    }
    fire = FALSE;
    if (mark->seTimer > 0 && --mark->seTimer == 0) {
        fire = TRUE;
    }
    if (fire) {
        fn_1_7070(mark->no + 0x52A);
    }
    if (!fn_1_1B578(&mark->mm.model)) {
        return FALSE;
    }
    if (mark->closing) {
        mark->closing = FALSE;
        fn_1_1A20C(&mark->mm.model, 1);
    }
    return TRUE;
}

double fn_1_368(double sec)
{
    return sec * 60.0;
}

s32 lbl_1_bss_0;
HuVecF lbl_1_data_0 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_C = { 0.0f, 0.0f, 0.0f };

void fn_1_37C(void)
{
    lbl_1_bss_0 = fn_1_43C(20);
    lbl_1_data_0.x = 0.0f;
    lbl_1_data_0.y = 100.0f;
    lbl_1_data_0.z = 186.0f;
    lbl_1_data_C.x = -30.0f;
    lbl_1_data_C.y = 100.0f;
    lbl_1_data_C.z = 186.0f;
}

s32 fn_1_43C(s32 sec)
{
    return sec * 60;
}

/* ==== the camera director (lbl_1_bss_C) ==== */

M708_CAMDIR *lbl_1_bss_C;

/* The view while the hand motion plays, the view to settle on and the view for the result. */
const M708_CAMQUAT lbl_1_rodata_50[3] = {
    { { -1.0f, 162.373f, 304.238f }, { -0.0746940747f, 0.0f, -0.0f, 0.997206569f } },
    { { -1.15456247f, 240.854889f, 109.024147f }, { 0.000742526201f, 0.844892144f, 0.534934938f, -0.00117276818f } },
    { { 0.0f, 186.263779f, 443.0f }, { -0.0758035108f, 0.0f, -0.0f, 0.997122824f } },
};

void fn_1_6D0(M708_CAMDIR *dir);
void fn_1_EE0(void *sub);
M708_CAMDIR * fn_1_61C(M708_CAMDIR *dir, s16 del);
M708_CAMDIR * fn_1_EE8(void *sub, s16 del);
void fn_1_730(M708_CAMDIR *dir, M708_EVMSG *msg);
void fn_1_EF0(void *sub, M708_EVMSG *msg);
M708_CAMDIR * fn_1_61C(M708_CAMDIR *dir, s16 del);
M708_CAMDIR * fn_1_EF8(void *sub, s16 del);
void fn_1_1874(M708_GAME *game);
void fn_1_1DF4(void *sub);
M708_GAME * fn_1_1688(M708_GAME *game, s16 del);
M708_GAME * fn_1_1DFC(void *sub, s16 del);
void fn_1_1820(M708_GAME *game, M708_EVMSG *msg);
void fn_1_1E04(void *sub, M708_EVMSG *msg);
M708_GAME * fn_1_1688(M708_GAME *game, s16 del);
M708_GAME * fn_1_1E0C(void *sub, s16 del);
void fn_1_21B0(M708_CLOCK *clock, M708_EVMSG *msg);
void fn_1_25F0(void *sub, M708_EVMSG *msg);
M708_CLOCK * fn_1_20A8(M708_CLOCK *clock, s16 del);
M708_CLOCK * fn_1_25F8(void *sub, s16 del);
void fn_1_4880(M708_RACE *race);
void fn_1_5684(void *sub);
M708_RACE * fn_1_3C98(M708_RACE *race, s16 del);
M708_RACE * fn_1_568C(void *sub, s16 del);
void fn_1_2D44(M708_RUNNER *r);
void fn_1_5694(void *sub);
M708_RUNNER * fn_1_2BF8(M708_RUNNER *r, s16 del);
M708_RUNNER * fn_1_569C(void *sub, s16 del);
void fn_1_689C(M708_TARGET *t, M708_EVMSG *msg);
void fn_1_6C60(void *sub, M708_EVMSG *msg);
M708_TARGET * fn_1_6534(M708_TARGET *t, s16 del);
M708_TARGET * fn_1_6C68(void *sub, s16 del);
void *lbl_1_data_18[14] = { NULL, NULL, NULL, NULL, fn_1_EE8, fn_1_EE0, NULL, NULL, fn_1_EF8, fn_1_EF0, fn_1_61C, fn_1_6D0, fn_1_730, NULL };

static inline s32 M708_ScreenHalf(void)
{
    return fn_1_A744() / 2;
}

M708_CAMDIR *fn_1_444(M708_CAMDIR *dir)
{
    s32 half;

    lbl_1_bss_C = dir;
    fn_1_1619C(&dir->listener, 2);
    fn_1_118E0(&dir->recv);
    dir->vtbl = lbl_1_data_18;
    dir->listener.vtbl = lbl_1_data_18 + 2;
    dir->recv.vtbl = lbl_1_data_18 + 6;
    fn_1_F4C8(&dir->motion, MP7_DATANUM(0x570000), 15);
    dir->pose0 = lbl_1_rodata_50[0];
    dir->pose1 = lbl_1_rodata_50[0];
    fn_1_D44(&dir->ease, 1.0f, 0);
    dir->zoomed = FALSE;
    fn_1_10A60(&dir->dbg);
    Hu3DCameraCreate(15);
    Hu3DCameraPerspectiveSet(15, 45.0f, 10.0f, 32768.0f, 1.2f);
    Hu3DBGColorSet(0xFF, 0x6A, 0x6A);
    fn_1_EC20(&dir->cam, &dir->pose0);
    fn_1_A464(2);
    half = M708_ScreenHalf();
    fn_1_A7DC(half + 640, half + 480);
    fn_1_119E8(&dir->recv, 0);
    fn_1_EC20(&dir->dbg.cam, (M708_CAMQUAT *)&lbl_1_rodata_50[1]);
    return dir;
}

M708_CAMDIR *fn_1_61C(M708_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->vtbl = lbl_1_data_18;
        dir->listener.vtbl = lbl_1_data_18 + 2;
        dir->recv.vtbl = lbl_1_data_18 + 6;
        fn_1_F560(&dir->motion, -1);
        fn_1_118FC(&dir->recv, 0);
        fn_1_16278(&dir->listener, 0);
        if (dir) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_C444(dir);
        }
    }
    return dir;
}

void fn_1_6D0(M708_CAMDIR *dir)
{
    if (fn_1_F72C(&dir->motion)) {
        fn_1_91C(dir);
    }
    else {
        fn_1_B0C(dir);
    }
    fn_1_10AC4(&dir->dbg, 0, 15);
}

/* Events: 0 start the opening motion, 5 the screen may zoom out, 7 the result view. */
void fn_1_730(M708_CAMDIR *dir, M708_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            fn_1_F5F0(&dir->motion, 15);
            break;
        case 5:
            dir->zoomed = TRUE;
            break;
        case 7:
            fn_1_BD4(dir);
            break;
    }
}

/* Moves the camera to pose over sec seconds, or at once. */
void fn_1_7B0(M708_CAMDIR *dir, M708_CAMQUAT *pose, float sec)
{
    if (sec > 0.0f) {
        fn_1_ECC0(&dir->cam, &dir->pose0);
        dir->pose1 = *pose;
        fn_1_D88(&dir->ease, 0.0f, 1.0f, fn_1_ECC(sec));
    }
    else {
        dir->pose0 = *pose;
        dir->pose1 = *pose;
        fn_1_D44(&dir->ease, 1.0f, 0);
        fn_1_EC20(&dir->cam, pose);
    }
}

/* While the opening motion plays: at its end hold the view and start the game, and from
   half way shrink the screen from the zoomed size to the normal one. */
void fn_1_91C(M708_CAMDIR *dir)
{
    float t = fn_1_F760(&dir->motion);
    s32 half;
    float k;
    s32 x;
    s32 y;

    if (t >= 1.0) {
        fn_1_CFE4(&dir->cam, 15);
        fn_1_ECC0(&dir->cam, &dir->pose0);
        dir->pose1 = dir->pose0;
        fn_1_11D00(0, 9, 0.0f);
    }
    if (t >= 0.5) {
        half = M708_ScreenHalf();
        k = (t - 0.5) / 0.5;
        x = (1.0 - k) * (half + 640) + k * 320.0;
        y = (1.0 - k) * (half + 480) + k * 240.0;
        fn_1_A7DC(x, y);
    }
}

static inline double M708_Square(double x)
{
    return x * x;
}

void fn_1_B0C(M708_CAMDIR *dir)
{
    double c = M708_Square(1.0 - cos(M_PI * fn_1_DBC(&dir->ease)));
    float t = c * 0.25;
    fn_1_ED24(&dir->cam, &dir->pose0, &dir->pose1, t);
    fn_1_CFA4(&dir->cam, 15);
}

void fn_1_BD4(M708_CAMDIR *dir)
{
    s32 half;
    dir->pose0.pos = lbl_1_rodata_50[2].pos;
    dir->pose0.rot = lbl_1_rodata_50[2].rot;
    dir->pose1.pos = lbl_1_rodata_50[2].pos;
    dir->pose1.rot = lbl_1_rodata_50[2].rot;
    fn_1_D44(&dir->ease, 1.0f, 0);
    fn_1_EC20(&dir->cam, (M708_CAMQUAT *)&lbl_1_rodata_50[2]);
    if (dir->zoomed) {
        half = M708_ScreenHalf();
        fn_1_A7DC(half + 640, half + 480);
    }
}

void *fn_1_CE8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

void fn_1_D44(M708_EASE *ease, float to, s32 num)
{
    fn_1_D88(ease, ease->cur, to, num);
}

void fn_1_D88(M708_EASE *ease, float from, float to, s32 num)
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

float fn_1_DBC(M708_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

s32 lbl_1_bss_8;

void fn_1_E9C(void)
{
    lbl_1_bss_8 = fn_1_43C(20);
}

float fn_1_ECC(float sec)
{
    return 60.0f * sec;
}

/* Thunks for the camera director's listener at 0x24 and receiver at 0x34. */




/* ==== the players' inputs ==== */

void *lbl_1_data_50[5] = { NULL, NULL, fn_1_117C, fn_1_11E8, fn_1_12AC };
void *lbl_1_data_64[5] = { NULL, NULL, fn_1_F30, fn_1_13F0, fn_1_F9C };
void *lbl_1_data_78[6] = { NULL, NULL, fn_1_1398, fn_1_13F0, NULL, NULL };

M708_PADINPUT *fn_1_F00(M708_PADINPUT *in, M708_RUNNER *player)
{
    in->base.vtbl = lbl_1_data_78;
    in->base.player = player;
    in->base.vtbl = lbl_1_data_64;
    in->last = 0;
    in->repeat = 0;
    return in;
}

M708_PADINPUT *fn_1_F30(M708_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_64;
        if (in) {
            in->base.vtbl = lbl_1_data_78;
        }
        if (del > 0) {
            fn_1_C444(in);
        }
    }
    return in;
}

static inline s32 M708_Held(M708_RUNNER *player, u16 mask)
{
    return (fn_1_1DDC4(&player->player) & mask) ? 1 : 0;
}

static inline s32 M708_Sign(s32 x)
{
    return x == 0 ? 0 : (x < 0 ? -1 : 1);
}

/* Up and down turn the dial, repeating while held; A decides. */
void fn_1_F9C(M708_PADINPUT *in)
{
    s32 down = M708_Held(in->base.player, 0x4000);
    s32 up = M708_Held(in->base.player, 0x2000);
    s32 dir = up - down;
    s32 repeat;
    u8 fire;

    if (dir == 0) {
        in->repeat = 0;
    }
    else {
        if (M708_Sign(dir) != M708_Sign(in->last)) {
            in->repeat = 1;
        }
        repeat = fn_1_368(0.6);
        fire = FALSE;
        if (in->repeat > 0 && --in->repeat == 0) {
            fire = TRUE;
        }
        if (fire) {
            in->repeat = repeat;
            fn_1_3698(in->base.player, dir);
        }
    }
    if (fn_1_1DE74(&in->base.player->player) & PAD_BUTTON_A) {
        fn_1_36DC(in->base.player);
    }
    in->last = dir;
}

M708_COMINPUT *fn_1_1114(M708_COMINPUT *in, M708_RUNNER *player)
{
    in->base.vtbl = lbl_1_data_78;
    in->base.player = player;
    in->base.vtbl = lbl_1_data_50;
    in->level = fn_1_1DA00(&player->player);
    in->wait = 0;
    return in;
}

M708_COMINPUT *fn_1_117C(M708_COMINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_50;
        if (in) {
            in->base.vtbl = lbl_1_data_78;
        }
        if (del > 0) {
            fn_1_C444(in);
        }
    }
    return in;
}

const M708_COMLEVEL lbl_1_rodata_108[4] = {
    { 0.8f, 1.2f, 2 },
    { 0.5f, 0.8f, 1 },
    { 0.4f, 0.6f, 0 },
    { 0.2f, 0.5f, 0 },
};

/* Picks the wait before the next move and how far off it aims. */
void fn_1_11E8(M708_COMINPUT *in)
{
    const M708_COMLEVEL *lv = &lbl_1_rodata_108[in->level];
    s32 wait = fn_1_ECC(fn_1_1EE84(lv->min, lv->max));
    in->wait = wait;
    in->miss = lv->miss * fn_1_1EE84(-1.0f, 1.0f);
}

static inline M708_DIAL *M708_RunnerDial(M708_RUNNER *r)
{
    M708_DIAL **p = &r->dial;
    M708_DIAL *a = *p;
    M708_DIAL *b = a;
    return b;
}

static inline M708_TARGET *M708_Target(void)
{
    M708_TARGET *a = lbl_1_bss_18;
    M708_TARGET *b = a;
    return b;
}

/* Turns one step towards the answer, or decides when there. */
void fn_1_12AC(M708_COMINPUT *in)
{
    u8 fire = FALSE;
    s32 cur;
    s32 diff;

    if (in->wait > 0 && --in->wait == 0) {
        fire = TRUE;
    }
    if (fire) {
        cur = fn_1_5C90(M708_RunnerDial(in->base.player));
        diff = (fn_1_6658(M708_Target()) + in->miss) - cur;
        if (diff == 0) {
            fn_1_36DC(in->base.player);
        }
        else {
            fn_1_3698(in->base.player, diff < 0 ? -1 : 1);
        }
        ((void (*)(M708_INPUT *))in->base.vtbl[3])(&in->base);
    }
}

M708_INPUT *fn_1_1398(M708_INPUT *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_78;
        if (del > 0) {
            fn_1_C444(in);
        }
    }
    return in;
}

void fn_1_13F0(M708_INPUT *in) { }

/* ==== the factory (lbl_1_bss_28) ==== */

M708_FACTORY *lbl_1_bss_28;

M708_FACTORY *fn_1_13F4(M708_FACTORY *f)
{
    lbl_1_bss_28 = f;
    return f;
}

M708_FACTORY *fn_1_1404(M708_FACTORY *f, s16 del)
{
    if (f) {
        if (f) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_C444(f);
        }
    }
    return f;
}

void fn_1_1468(M708_FACTORY *f)
{
    M708_CAMDIR *dir = fn_1_C344(sizeof(M708_CAMDIR));
    if (dir) {
        dir = fn_1_444(dir);
    }
}

void fn_1_14AC(M708_FACTORY *f)
{
    M708_CLOCK *clock = fn_1_C344(sizeof(M708_CLOCK));
    if (clock) {
        clock = fn_1_1EF4(clock);
    }
}

void fn_1_14F0(M708_FACTORY *f)
{
    fn_1_2600();
    fn_1_5800();
}

void *fn_1_1514(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

/* ==== the minigame ==== */

s32 lbl_1_bss_20;

void fn_1_1570(void)
{
    lbl_1_bss_20 = fn_1_43C(20);
}

void *lbl_1_data_90[16] = {
    NULL, NULL, fn_1_1688, fn_1_177C, fn_1_17E4, fn_1_181C,
    NULL, NULL, fn_1_1DFC, fn_1_1DF4,
    NULL, NULL, fn_1_1E0C, fn_1_1E04, fn_1_1820, fn_1_1874,
};

M708_GAME *fn_1_15A0(M708_GAME *game)
{
    M708_GAMESYS *sys;
    M708_GAMESYS *p;
    M708_GAMESYS *q;
    M708_GAMESYS *made;

    fn_1_1910C(&game->core);
    fn_1_23AF0(&game->thread, 0x8000);
    fn_1_118E0(&game->recv);
    game->core.vtbl = lbl_1_data_90;
    game->thread.vtbl = lbl_1_data_90 + 6;
    game->recv.vtbl = lbl_1_data_90 + 10;
    sys = fn_1_C344(sizeof(M708_GAMESYS));
    if (sys) {
        p = sys;
        fn_1_111B4(p);
        fn_1_162E4(&p->objMan);
        fn_1_25EAC(&p->timer, 0);
        fn_1_13F4(&p->factory);
        p->busy = FALSE;
        p->done = FALSE;
        q = p;
        sys = q;
    }
    made = sys;
    game->sys = made;
    fn_1_119E8(&game->recv, 0);
    return game;
}

static inline void M708_GameSysDelete(M708_GAMESYS *sys)
{
    fn_1_1404(&sys->factory, -1);
    fn_1_25F44(&sys->timer, -1);
    fn_1_163F4(&sys->objMan, -1);
    fn_1_11288(sys, -1);
    fn_1_C444(sys);
}

M708_GAME *fn_1_1688(M708_GAME *game, s16 del)
{
    M708_GAMESYS *sys;
    if (game) {
        game->core.vtbl = lbl_1_data_90;
        game->thread.vtbl = lbl_1_data_90 + 6;
        game->recv.vtbl = lbl_1_data_90 + 10;
        if (&game->sys) {
            sys = game->sys;
            if (sys) {
                M708_GameSysDelete(sys);
            }
        }
        fn_1_118FC(&game->recv, 0);
        fn_1_23B6C(&game->thread, 0);
        fn_1_19190(&game->core, 0);
        if (del > 0) {
            fn_1_C444(game);
        }
    }
    return game;
}

/* Creates the camera, the clock and the players. */
void fn_1_177C(M708_GAME *game)
{
    M708_GAMESYS *sys;
    M708_FACTORY *f;

    fn_1_1ED70(OSGetTick());
    sys = game->sys;
    f = &sys->factory;
    fn_1_1468(f);
    fn_1_14AC(f);
    fn_1_14F0(f);
    fn_1_7150(3);
}

void fn_1_17E4(M708_GAME *game)
{
    fn_1_23C18(&game->thread, 0);
    fn_1_1138C();
    fn_1_168A8();
}

void fn_1_181C(M708_GAME *game) { }

/* Events: 9 the waiting is over, 5 someone has won. */
void fn_1_1820(M708_GAME *game, M708_EVMSG *msg)
{
    switch (msg->p1) {
        case 9: {
            M708_GAMESYS *sys = game->sys;
            sys->busy = FALSE;
            break;
        }
        case 5: {
            M708_GAMESYS *sys2 = game->sys;
            sys2->done = TRUE;
            break;
        }
    }
}

/* The minigame's thread: wipe in, the opening, up to nine rounds, the result, then wait to
   be killed. */
void fn_1_1874(M708_GAME *game)
{
    M708_GAMESYS *sys1 = game->sys;
    u8 *busy = &sys1->busy;
    M708_GAMESYS *sys2 = game->sys;
    u8 *done = &sys2->done;
    s32 bgm;
    s16 jingle;

    fn_1_19A28();
    while (WipeStatGet()) {
        fn_1_23C9C(&game->thread, 0);
    }
    fn_1_7070(0x536);
    fn_1_11D00(0, 0, 0.0f);
    *busy = TRUE;
    fn_1_1C08(game, 0.0f);
    bgm = HuAudBGMPlay(0x33);
    fn_1_1968C();
    while (!fn_1_1974C()) {
        fn_1_23C9C(&game->thread, 0);
    }
    fn_1_248F4(1.0f, 0.2f);
    fn_1_19F8(game);
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_196EC();
    while (!fn_1_1974C()) {
        fn_1_23C9C(&game->thread, 0);
    }
    fn_1_1B6C(game);
    fn_1_197C8();
    fn_1_11D00(0, 8, 0.0f);
    if (*done) {
        jingle = 0x68;
    }
    else {
        jingle = 0x6A;
    }
    HuAudJinglePlay(jingle);
    while (!fn_1_1974C()) {
        fn_1_23C9C(&game->thread, 0);
    }
    fn_1_19A80();
    while (TRUE) {
        fn_1_23C9C(&game->thread, -1);
    }
}

extern s32 lbl_1_bss_3C;

/* The rounds: show the picture, let everyone turn their dials against the timer, then show
   who was right. */
void fn_1_19F8(M708_GAME *game)
{
    M708_GAMESYS *sys1 = game->sys;
    u8 *busy = &sys1->busy;
    M708_GAMESYS *sys2 = game->sys;
    M708_TIMER *timer = &sys2->timer;
    s32 i;

    fn_1_11D00(0, 1, 0.0f);
    for (i = 0; i < 9 && !game->sys->done; i++) {
        fn_1_11D00(0, 2, 0.0f);
        *busy = TRUE;
        fn_1_1C08(game, 0.5f);
        fn_1_25F98(timer, lbl_1_bss_3C, 0, 0);
        fn_1_26140(timer, 1);
        fn_1_11D00(0, 3, 0.0f);
        *busy = TRUE;
        while (*busy && !fn_1_2628C(timer)) {
            fn_1_23C9C(&game->thread, 0);
        }
        fn_1_261F4(timer);
        fn_1_11D00(0, 4, 0.0f);
        fn_1_1C08(game, 2.0f);
    }
    fn_1_11D00(0, 6, 0.0f);
}

static inline M708_THREAD *M708_GameThread(M708_GAME *game)
{
    M708_THREAD *th = (M708_THREAD *)game;
    if (th) {
        th = (M708_THREAD *)((u8 *)game + 0x30);
    }
    return th;
}

/* The result: the winners' poses with the screen faded. */
void fn_1_1B6C(M708_GAME *game)
{
    M708_THREAD *a;
    M708_THREAD *b;

    a = (M708_THREAD *)game;
    if (a) {
        a = &game->thread;
    }
    fn_1_19AA8(a);
    fn_1_248F4(0.0f, 0.0f);
    fn_1_11D00(0, 7, 0.0f);
    b = (M708_THREAD *)game;
    if (b) {
        b = &game->thread;
    }
    fn_1_19B08(b);
}

/* Waits sec seconds, then until the round is no longer busy; stops early once someone has won. */
void fn_1_1C08(M708_GAME *game, float sec)
{
    s32 i;
    for (i = 0; i < fn_1_ECC(sec); i++) {
        M708_GAMESYS *s1 = game->sys;
        if (s1->done) {
            return;
        }
        fn_1_23C9C(&game->thread, 0);
    }
    while (TRUE) {
        M708_GAMESYS *s3 = game->sys;
        M708_GAMESYS *s2;
        if (!s3->busy) {
            break;
        }
        s2 = game->sys;
        if (s2->done) {
            return;
        }
        fn_1_23C9C(&game->thread, 0);
    }
}

M708_GAMESYS **fn_1_1CC8(M708_GAMESYS **ptr, s16 del)
{
    M708_GAMESYS *sys;
    if (ptr) {
        sys = *ptr;
        if (sys) {
            M708_GameSysDelete(sys);
        }
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;

void fn_1_1D60(void)
{
    lbl_1_bss_30 = fn_1_43C(2);
    lbl_1_bss_34 = fn_1_368(3.5);
    lbl_1_bss_38 = fn_1_368(3.5);
    lbl_1_bss_3C = fn_1_43C(20);
}

/* Thunks for the thread at 0x30 and the receiver at 0x368. */




/* The minigame entry: makes the game object and starts its process. */
void ObjectSetup(void)
{
    M708_GAME *game = fn_1_C344(sizeof(M708_GAME));
    M708_GAME *p;

    if (game) {
        game = fn_1_15A0(game);
    }
    p = game;
    fn_1_19298(&p->core, 1, 0x2000);
}

s32 lbl_1_bss_40;
M708_MGCORE *lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;

void fn_1_1E74(void)
{
    lbl_1_bss_48 = fn_1_43C(2);
    lbl_1_bss_4C = fn_1_368(3.5);
    lbl_1_bss_50 = fn_1_368(3.5);
}

/* ==== the clock (lbl_1_bss_24) ==== */

M708_CLOCK *lbl_1_bss_24;

char lbl_1_data_D0[8] = "byousin";
char lbl_1_data_D8[8] = "tyousin";
char lbl_1_data_E0[7] = "tansin";
char lbl_1_data_E7[13] = "inf_light1";
void *lbl_1_data_F4[9] = { NULL, NULL, fn_1_20A8, fn_1_2188, NULL, NULL, fn_1_25F8, fn_1_25F0, fn_1_21B0 };

static inline float *M708_HandRot(M708_MODEL *model, char *name)
{
    return &fn_1_1A838(model, name)->mesh.base.rot.z;
}

static inline M708_MODEL *M708_ClockModel(M708_CLOCK *clock)
{
    M708_MODEL *model = (M708_MODEL *)clock;
    if (model) {
        model = &clock->model;
    }
    return model;
}

M708_CLOCK *fn_1_1EF4(M708_CLOCK *clock)
{
    M708_MODEL *model;
    s16 id;
    s32 num;

    lbl_1_bss_24 = clock;
    fn_1_1619C(&clock->listener, 3);
    fn_1_118E0(&clock->recv);
    fn_1_19D60(&clock->model, MP7_DATANUM(0x570001));
    clock->listener.vtbl = lbl_1_data_F4;
    clock->recv.vtbl = lbl_1_data_F4 + 4;
    fn_1_19D60(&clock->face, MP7_DATANUM(0x570002));
    clock->time = OSGetTime();
    clock->sec = M708_HandRot(&clock->model, lbl_1_data_D0);
    clock->min = M708_HandRot(&clock->model, lbl_1_data_D8);
    clock->hour = M708_HandRot(&clock->model, lbl_1_data_E0);
    fn_1_1A5D8(&clock->model, 15);
    fn_1_1A5A0(&clock->model, 1);
    fn_1_1A5D8(&clock->face, 15);
    fn_1_1A5A0(&clock->face, 1);
    model = M708_ClockModel(clock);
    id = model->id;
    num = fn_1_1A6C4(&clock->model, 0);
    fn_1_119E8(&clock->recv, 0);
    return clock;
}

M708_MODEL *fn_1_2048(M708_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1A1C4(model, -1);
        }
        if (del > 0) {
            fn_1_C444(model);
        }
    }
    return model;
}

static inline void M708_ModelKill(M708_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_1A1C4(model, -1);
        }
    }
}

M708_CLOCK *fn_1_20A8(M708_CLOCK *clock, s16 del)
{
    if (clock) {
        clock->listener.vtbl = lbl_1_data_F4;
        clock->recv.vtbl = lbl_1_data_F4 + 4;
        M708_ModelKill(&clock->face);
        M708_ModelKill(&clock->model);
        fn_1_118FC(&clock->recv, 0);
        fn_1_16278(&clock->listener, 0);
        if (clock) {
            lbl_1_bss_24 = NULL;
        }
        if (del > 0) {
            fn_1_C444(clock);
        }
    }
    return clock;
}

void fn_1_2188(M708_CLOCK *clock)
{
    fn_1_2208(clock);
}

/* Event 7: shows the face and casts the result's shadow. */
void fn_1_21B0(M708_CLOCK *clock, M708_EVMSG *msg)
{
    switch (msg->p1) {
        case 7:
            fn_1_1A20C(&clock->face, 1);
            fn_1_2448(clock);
            break;
    }
}

/* Advances the clock by a frame and sets its hands. */
void fn_1_2208(M708_CLOCK *clock)
{
    OSCalendarTime ct;

    clock->time = clock->time + (1.0 / 60.0) * OS_TIMER_CLOCK;
    OSTicksToCalendarTime(clock->time, &ct);
    *clock->sec = -360.0 * (ct.sec / 60.0);
    *clock->min = -360.0 * (ct.min / 60.0 + ct.sec / 3600.0);
    *clock->hour = -720.0 * (ct.sec / 86400.0 + (ct.hour / 24.0 + ct.min / 1440.0));
}



/* Bakes the clock's shadow once, from its light. */
void fn_1_2448(M708_CLOCK *clock)
{
    GXColor color;
    float pt[4];
    HuVecF lightPos;
    HuVecF lightDir;
    M708_SHADOW shadow;

    fn_1_1A65C(&clock->model, lbl_1_data_E7, &lightPos, &lightDir, &color);
    lightDir.y -= 1.0;
    pt[0] = 0.0f;
    pt[1] = 140.0;
    pt[2] = 0.0f;
    pt[3] = 160.0f;
    fn_1_1FCF0(&shadow, 15, &lightDir, 5.0f);
    fn_1_20354(&shadow, (u32)pt, 0xFFFF);
    ((void (*)(M708_SHADOW *))shadow.listener.vtbl[3])(&shadow);
    fn_1_1AD8C(&clock->model);
    fn_1_1FF08(&shadow, -1);
}

void *fn_1_2564(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_58;

void fn_1_25C0(void)
{
    lbl_1_bss_58 = fn_1_43C(20);
}

/* Thunks for the clock's receiver at 0x10. */


/* ==== the players (lbl_1_bss_7C) ==== */

s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
M708_DTORLINK lbl_1_bss_70;
M708_VECTOR lbl_1_bss_7C; /* M708_RUNNER * */
s32 lbl_1_bss_88; /* the players who have won */
s32 lbl_1_bss_8C;
s32 lbl_1_bss_90;

M708_PTMF lbl_1_data_118 = { 0, -1, fn_1_3458 };
M708_PTMF lbl_1_data_124 = { 0, -1, fn_1_100D0 };
M708_PTMF lbl_1_data_130 = { 0, -1, fn_1_3494 };
M708_PTMF lbl_1_data_13C = { 0, -1, fn_1_3558 };
M708_PTMF lbl_1_data_148 = { 0, -1, fn_1_3AB4 };
M708_PTMF lbl_1_data_154 = { 0, -1, fn_1_3AB4 };
M708_PTMF lbl_1_data_160 = { 0, -1, fn_1_3AC8 };
M708_PTMF lbl_1_data_16C = { 0, -1, fn_1_3B98 };
M708_PTMF lbl_1_data_178 = { 0, -1, fn_1_3454 };
M708_PTMF lbl_1_data_184 = { 0, -1, fn_1_3830 };
M708_PTMF lbl_1_data_190 = { 0, -1, fn_1_3AB4 };
M708_RUNNER *lbl_1_data_19C = NULL;
M708_PTMF lbl_1_data_1A0 = { 0, -1, fn_1_3454 };
M708_PTMF lbl_1_data_1AC = { 0, -1, fn_1_34D8 };
M708_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_3454 };
M708_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_3600 };
M708_PTMF lbl_1_data_1D0 = { 0, -1, fn_1_3454 };
M708_PTMF lbl_1_data_1DC = { 0, -1, fn_1_3830 };
M708_PTMF lbl_1_data_1E8 = { 0, -1, fn_1_3830 };
M708_PTMF lbl_1_data_1F4 = { 0, -1, fn_1_3454 };
M708_PTMF lbl_1_data_200 = { 0, -1, fn_1_396C };
M708_PTMF lbl_1_data_20C = { 0, -1, fn_1_3A34 };
M708_PTMF lbl_1_data_218 = { 0, -1, fn_1_3600 };
M708_PTMF lbl_1_data_224 = { 0, -1, fn_1_3454 };
void *lbl_1_data_230[8] = { NULL, NULL, NULL, NULL, fn_1_569C, fn_1_5694, fn_1_2BF8, fn_1_2D44 };
void *lbl_1_data_250[9] = { NULL, NULL, fn_1_3C98, fn_1_3D18, NULL, NULL, fn_1_568C, fn_1_5684, fn_1_4880 };

static inline M708_RUNNER **M708_RunnersBegin(void)
{
    M708_RUNNER **a = lbl_1_bss_7C.data;
    M708_RUNNER **b = a;
    return b;
}

static inline M708_RUNNER **M708_RunnersEnd(void)
{
    M708_RUNNER **a = (M708_RUNNER **)lbl_1_bss_7C.data + lbl_1_bss_7C.size;
    M708_RUNNER **b = a;
    return b;
}

static inline void M708_RunnersDo(const M708_PTMF *state)
{
    M708_PTMF func = *state;
    M708_RUNNER **it;
    M708_RUNNER **end = M708_RunnersEnd();
    for (it = M708_RunnersBegin(); it != end; it++) {
        M708_CALLPTMF1(func, *it);
    }
}

/* Makes the four players and the race manager. */
void fn_1_2600(void)
{
    s32 i;
    M708_RUNNER *r;
    M708_RACE *race;
    M708_RACE *p;

    lbl_1_bss_7C.size = 0;
    for (i = 0; i < 4; i++) {
        r = fn_1_C344(sizeof(M708_RUNNER));
        if (r) {
            r = fn_1_28CC(r, i);
        }
        M708_VectorInsert(&lbl_1_bss_7C, (void **)lbl_1_bss_7C.data + lbl_1_bss_7C.size, 1, &r, sizeof(void *), 0x1FFFFFFF);
    }
    CharEffectLayerSet(2);
    race = fn_1_C344(sizeof(M708_RACE));
    if (race) {
        p = race;
        fn_1_118E0(&p->recv);
        fn_1_1619C(&p->listener, 1);
        p->recv.vtbl = lbl_1_data_250;
        p->listener.vtbl = lbl_1_data_250 + 4;
        fn_1_119E8(&p->recv, 0);
        race = p;
    }
    lbl_1_bss_88 = 0;
}

void fn_1_2724(M708_PTMF *func)
{
    M708_RunnersDo(func);
}

static inline s32 M708_Score(M708_RUNNER *r)
{
    return r->icons == NULL ? 0 : fn_1_2269C(r->icons);
}

/* Sorts the players by score. */
BOOL fn_1_2834(M708_RUNNER *a, M708_RUNNER *b)
{
    s32 sa = M708_Score(a);
    s32 sb = M708_Score(b);
    return sa < sb;
}

const u32 lbl_1_rodata_218[3] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xB00006), MP7_DATANUM(0xAA0031) };
const HuVecF lbl_1_rodata_224 = { 0.0f, 0.0f, 0.0f };

M708_RUNNER *fn_1_28CC(M708_RUNNER *r, s32 no)
{
    M708_DIAL *dial;
    M708_MARK *mark;
    M708_ICONROW *row;
    M708_INPUT *input;
    HuVecF pos;
    float x;
    float y;

    fn_1_1D86C(&r->player, no, 1);
    fn_1_1619C(&r->listener, 0);
    r->vtbl = lbl_1_data_230;
    r->listener.vtbl = lbl_1_data_230 + 2;
    r->state = lbl_1_data_178;
    r->timer = 0;
    dial = fn_1_C344(sizeof(M708_DIAL));
    if (dial) {
        dial = fn_1_56A4(dial, no);
    }
    r->dial = dial;
    mark = fn_1_C344(sizeof(M708_MARK));
    if (mark) {
        mark = fn_1_0(mark, no);
    }
    r->mark = mark;
    row = fn_1_C344(sizeof(M708_ICONROW));
    if (row) {
        row = fn_1_222DC(row, 3, fn_1_1D99C(&r->player), NULL);
    }
    r->icons = row;
    if (fn_1_1D9D4(&r->player)) {
        M708_COMINPUT *com = fn_1_C344(sizeof(M708_COMINPUT));
        if (com) {
            com = fn_1_1114(com, r);
        }
        input = &com->base;
    }
    else {
        M708_PADINPUT *pad = fn_1_C344(sizeof(M708_PADINPUT));
        if (pad) {
            pad = fn_1_F00(pad, r);
        }
        input = &pad->base;
    }
    r->input = input;
    r->active = FALSE;
    fn_1_1A5D8(&r->player.chr.model, 1 << no);
    fn_1_1A5A0(&r->player.chr.model, 2);
    fn_1_FC24(&r->player.chr, (u32 *)lbl_1_rodata_218, 3);
    pos = lbl_1_rodata_224;
    pos.y = (210.0 - fn_1_1E7E0(&r->player)) * 0.5;
    fn_1_1A32C(&r->player.chr.model, &pos);
    fn_1_FCDC(&r->player.chr, MP7_DATANUM(0xB00000), 0x40000001);
    if (no >= 2) {
        fn_1_22038(&r->icons->box, 0xF2);
    }
    x = (no & 1) ? 576.0f : 0.0f;
    y = (no / 2) ? 242.0f : 0.0f;
    fn_1_22A30(r->icons, x, y);
    fn_1_220B8(&r->icons->box, no);
    return r;
}

M708_RUNNER *fn_1_2BF8(M708_RUNNER *r, s16 del)
{
    if (r) {
        r->vtbl = lbl_1_data_230;
        r->listener.vtbl = lbl_1_data_230 + 2;
        if (&r->input) {
            M708_INPUT *in = r->input;
            if (in) {
                in = ((M708_INPUT * (*)(M708_INPUT *, s16)) in->vtbl[2])(in, 1);
            }
        }
        if (&r->icons) {
            M708_ICONROW *row = r->icons;
            if (row) {
                row = ((M708_ICONROW * (*)(M708_ICONROW *, s16)) row->listener.vtbl[2])(row, 1);
            }
        }
        if (&r->mark) {
            fn_1_D0(r->mark, 1);
        }
        if (&r->dial) {
            M708_DIAL *dial = r->dial;
            if (dial) {
                dial = ((M708_DIAL * (*)(M708_DIAL *, s16)) dial->listener.vtbl[2])(dial, 1);
            }
        }
        fn_1_16278(&r->listener, 0);
        fn_1_1D8D4(&r->player, 0);
        if (del > 0) {
            fn_1_C444(r);
        }
    }
    return r;
}

void fn_1_2D44(M708_RUNNER *r)
{
    M708_CALLPTMF1(r->state, r);
}

/* With the round's answer found by more than one player, one of them, picked at random,
   gets the point and the others are turned back. */
void fn_1_2D7C(void)
{
    u32 n = lbl_1_bss_7C.size;
    M708_VECTOR right;
    M708_RUNNER **pick;
    M708_RUNNER **it;
    u32 i;

    right.cap = 0;
    right.size = 0;
    right.data = NULL;
    fn_1_4AD4(&right, n, &lbl_1_data_19C);
    right.size = 0;
    for (i = 0; i < n; i++) {
        M708_RUNNER *r = ((M708_RUNNER **)lbl_1_bss_7C.data)[i];
        if (r->correct) {
            M708_VectorInsert(&right, (void **)right.data + right.size, 1, &r, sizeof(void *), 0x1FFFFFFF);
        }
    }
    if (right.size == 0) {
        if (right.data) {
            fn_1_C444(right.data);
        }
        return;
    }
    pick = (M708_RUNNER **)right.data + fn_1_1EDC8(right.size);
    fn_1_37A4(*pick);
    fn_1_4BCC(&right, (char **)pick);
    for (it = right.data; it != (M708_RUNNER **)right.data + right.size; it++) {
        (*it)->correct = FALSE;
        fn_1_5C54((*it)->dial);
        fn_1_128((*it)->mark, FALSE);
        M708_SETSTATE(*it, lbl_1_data_184);
    }
    M708_RunnersDo(&lbl_1_data_190);
    fn_1_11D00(0, 9, 0.0f);
    fn_1_16B60(0, NULL);
    if (right.data) {
        fn_1_C444(right.data);
    }
}

M708_VECTOR *fn_1_3100(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_3194(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* Ends the waiting once every player has finished their round. */
void fn_1_3220(void)
{
    if (fn_1_33A8()) {
        fn_1_11D00(0, 9, 0.0f);
        fn_1_16B60(0, NULL);
    }
}

static inline void M708_Tally(void)
{
    u32 n;
    u32 size;
    s32 best;
    s32 who;
    s32 i;
    M708_RUNNER **e = (M708_RUNNER **)lbl_1_bss_7C.data + lbl_1_bss_7C.size;
    M708_RUNNER **end = e;
    M708_RUNNER **b = lbl_1_bss_7C.data;
    M708_RUNNER **begin = b;

    fn_1_5014(begin, end, fn_1_2834);
    size = lbl_1_bss_7C.size;
    n = size;
    best = 4;
    who = 3;
    for (i = 0; i < n; i++) {
        M708_RUNNER *r = ((M708_RUNNER **)lbl_1_bss_7C.data)[i];
        s32 score = fn_1_2269C(r->icons);
        if (best > score) {
            best = score;
            who = score > 0 ? i : 3;
        }
        if (fn_1_22BC0(r->icons)) {
            lbl_1_bss_88++;
            fn_1_195A4(r->player.playerNo);
        }
    }
}

/* Counts the winners. */
void fn_1_3270(void)
{
    M708_Tally();
}

/* TRUE when every player is idle. */
u8 fn_1_33A8(void)
{
    u32 size = lbl_1_bss_7C.size;
    u32 n = size;
    s32 i;
    for (i = 0; i < n; i++) {
        M708_RUNNER **p = (M708_RUNNER **)lbl_1_bss_7C.data + i;
        M708_RUNNER **q = p;
        M708_RUNNER *r = *q;
        M708_PTMF idle = lbl_1_data_1A0;
        if (fn_1_C22C(&r->state, &idle)) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_3454(M708_RUNNER *r) { }

/* The round starts: the dial shows its first frame. */
void fn_1_3458(M708_RUNNER *r)
{
    M708_DIAL *dial = r->dial;
    fn_1_5AFC(dial);
}

void fn_1_3494(M708_RUNNER *r)
{
    M708_SETSTATE(r, lbl_1_data_1AC);
}

/* Waits for the mark to close. */
void fn_1_34D8(M708_RUNNER *r)
{
    M708_MARK *mark = r->mark;
    if (fn_1_28C(mark)) {
        M708_SETSTATE(r, lbl_1_data_1B8);
    }
}

/* The round opens for input. */
void fn_1_3558(M708_RUNNER *r)
{
    M708_INPUT *in;
    r->active = TRUE;
    in = r->input;
    ((void (*)(M708_INPUT *))in->vtbl[3])(in);
    r->timer = 0;
    r->correct = FALSE;
    M708_SETSTATE(r, lbl_1_data_1C4);
}

/* Takes input while the round is open. */
void fn_1_3600(M708_RUNNER *r)
{
    if (r->active) {
        M708_INPUT *in = r->input;
        ((void (*)(M708_INPUT *))in->vtbl[4])(in);
    }
    else {
        M708_SETSTATE(r, lbl_1_data_1D0);
    }
}

void fn_1_3698(M708_RUNNER *r, s32 dir)
{
    M708_DIAL *dial = r->dial;
    fn_1_5B60(dial, dir);
}

/* Decides: right answers wait for the round's end, wrong ones show a cross. */
void fn_1_36DC(M708_RUNNER *r)
{
    M708_TARGET *a = lbl_1_bss_18;
    M708_TARGET *t = a;
    M708_DIAL *dial = r->dial;
    s32 ans = fn_1_6658(t);
    if (fn_1_5C90(dial) == ans) {
        r->correct = TRUE;
    }
    else {
        M708_DIAL *dial2 = r->dial;
        M708_MARK *mark;
        fn_1_5C54(dial2);
        mark = r->mark;
        fn_1_128(mark, FALSE);
        M708_SETSTATE(r, lbl_1_data_1DC);
    }
}

/* Gets the round's point. */
void fn_1_37A4(M708_RUNNER *r)
{
    M708_DIAL *dial = r->dial;
    M708_MARK *mark;
    fn_1_5C54(dial);
    mark = r->mark;
    fn_1_128(mark, TRUE);
    M708_SETSTATE(r, lbl_1_data_1E8);
}

/* After the mark: a right answer lights an icon, a wrong one waits two seconds. */
void fn_1_3830(M708_RUNNER *r)
{
    M708_MARK *mark = r->mark;
    if (fn_1_28C(mark)) {
        if (r->correct) {
            M708_ICONROW *icons;
            M708_ICONROW *icons2;
            M708_MARK *mark2;
            fn_1_1DA1C(&r->player, 0, 24);
            icons = r->icons;
            fn_1_227D0(icons);
            icons2 = r->icons;
            if ((u8)fn_1_22BC0(icons2)) {
                fn_1_11D00(0, 5, 0.0f);
            }
            mark2 = r->mark;
            fn_1_200(mark2, TRUE);
            M708_SETSTATE(r, lbl_1_data_1F4);
        }
        else {
            r->timer = fn_1_43C(2);
            M708_SETSTATE(r, lbl_1_data_200);
        }
    }
}

void fn_1_396C(M708_RUNNER *r)
{
    u8 fire = FALSE;
    if (r->timer > 0 && --r->timer == 0) {
        fire = TRUE;
    }
    if (fire || !r->active) {
        M708_MARK *mark = r->mark;
        fn_1_200(mark, FALSE);
        M708_SETSTATE(r, lbl_1_data_20C);
    }
}

void fn_1_3A34(M708_RUNNER *r)
{
    M708_MARK *mark = r->mark;
    if (fn_1_28C(mark)) {
        M708_SETSTATE(r, lbl_1_data_218);
    }
}

void fn_1_3AB4(M708_RUNNER *r)
{
    r->active = FALSE;
}

const HuVecF lbl_1_rodata_24C = { 0.0f, 0.0f, 0.0f };

/* The result: the winners, or everyone when nobody won, come forward. */
void fn_1_3AC8(M708_RUNNER *r)
{
    HuVecF pos;

    M708_DIAL *dial = r->dial;
    M708_ICONROW *icons;

    fn_1_5C60(dial);
    icons = r->icons;
    if ((u8)fn_1_22BC0(icons)) {
        fn_1_1A5D8(&r->player.chr.model, 1);
    }
    else if (lbl_1_bss_88 > 0) {
        return;
    }
    fn_1_FCDC(&r->player.chr, MP7_DATANUM(0xB00000), 0x40000001);
    pos = lbl_1_rodata_24C;
    fn_1_1A32C(&r->player.chr.model, &pos);
    fn_1_10088(&r->player.chr);
    fn_1_1AC64(&r->player.chr.model);
}

/* The result's pose: a winner's joy, or everyone's loss when nobody won. */
void fn_1_3B98(M708_RUNNER *r)
{
    M708_ICONROW *icons = r->icons;
    if ((u8)fn_1_22BC0(icons)) {
        fn_1_FDAC(&r->player.chr, MP7_DATANUM(0xB00006), fn_1_368(0.2), 0.0f, 0);
    }
    else if (lbl_1_bss_88 <= 0) {
        fn_1_FDAC(&r->player.chr, MP7_DATANUM(0xAA0031), fn_1_368(0.2), 0.0f, 0);
    }
    M708_SETSTATE(r, lbl_1_data_224);
}

M708_RACE *fn_1_3C98(M708_RACE *race, s16 del)
{
    if (race) {
        race->recv.vtbl = lbl_1_data_250;
        race->listener.vtbl = lbl_1_data_250 + 4;
        fn_1_16278(&race->listener, 0);
        fn_1_118FC(&race->recv, 0);
        if (del > 0) {
            fn_1_C444(race);
        }
    }
    return race;
}

/* The game's events, passed on to every player. */
void fn_1_3D18(M708_RACE *race, M708_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            M708_RunnersDo(&lbl_1_data_118);
            break;
        case 1: {
            M708_RUNNER **it;
            M708_RUNNER **end = M708_RunnersEnd();
            for (it = M708_RunnersBegin(); it != end; it++) {
                fn_1_100D0(&(*it)->player.chr);
            }
            break;
        }
        case 2:
            M708_RunnersDo(&lbl_1_data_130);
            fn_1_16B60(0, fn_1_3220);
            break;
        case 3:
            M708_RunnersDo(&lbl_1_data_13C);
            fn_1_16B60(0, fn_1_2D7C);
            break;
        case 4:
            M708_RunnersDo(&lbl_1_data_148);
            fn_1_16B60(0, fn_1_3220);
            break;
        case 6:
            M708_Tally();
            M708_RunnersDo(&lbl_1_data_154);
            break;
        case 7:
            M708_RunnersDo(&lbl_1_data_160);
            break;
        case 8:
            M708_RunnersDo(&lbl_1_data_16C);
            break;
    }
}

void fn_1_4880(M708_RACE *race) { }

static inline void M708_ObjDelete(void *obj)
{
    M708_LISTENER *l = obj;
    if (l) {
        l = ((M708_LISTENER * (*)(M708_LISTENER *, s16)) l->vtbl[2])(l, 1);
    }
}

void **fn_1_4884(void **ptr, s16 del)
{
    if (ptr) {
        M708_INPUT *obj = *ptr;
        if (obj) {
            obj = ((M708_INPUT * (*)(M708_INPUT *, s16)) obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

void **fn_1_4900(void **ptr, s16 del)
{
    if (ptr) {
        M708_LISTENER *obj = *ptr;
        if (obj) {
            obj = ((M708_LISTENER * (*)(M708_LISTENER *, s16)) obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

M708_MARK **fn_1_497C(M708_MARK **ptr, s16 del)
{
    if (ptr) {
        fn_1_D0(*ptr, 1);
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

void **fn_1_49D4(void **ptr, s16 del)
{
    if (ptr) {
        M708_LISTENER *obj = *ptr;
        if (obj) {
            obj = ((M708_LISTENER * (*)(M708_LISTENER *, s16)) obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

M708_VECTOR *fn_1_4A50(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* vector<M708_RUNNER *>(num, *value) */
void fn_1_4AD4(M708_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M708_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_C344(2 * (num * 4));
        if (data == NULL) {
            fprintf(M708_STDERR, "Memory allocation failure");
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

char **fn_1_4BCC(M708_VECTOR *vec, char **pos)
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

void fn_1_4C5C(M708_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}
/* fn_1_5014 <- m779DLL:sub2:fn_1_2999C */
void fn_1_5014(M708_RUNNER **first, M708_RUNNER **last, M708_RUNLESS less)
{
    M708_RUNNER **a;
    M708_RUNNER **b;
    M708_RUNNER **pivot;
    M708_RUNNER **i;
    M708_RUNNER **j;
    s32 n;

    while (TRUE) {
        n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_5514(first, last, less);
            return;
        }
        if (!lbl_1_bss_90) {
            lbl_1_bss_8C = -4;
            lbl_1_bss_90 = 1;
        }
        a = first + (n / 4 + lbl_1_bss_8C % 5);
        if (++lbl_1_bss_8C >= 5) {
            lbl_1_bss_8C = -4;
        }
        b = first + ((n * 3) / 4 + lbl_1_bss_8C % 5);
        if (++lbl_1_bss_8C >= 5) {
            lbl_1_bss_8C = -4;
        }
        pivot = last - 1;
        fn_1_53F4(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(*i, *pivot)) {
            i++;
        }
        while (--j != i && !less(*j, *pivot)) { }
        if (i < j) {
            M708_SWAP(i, j);
            i++;
            while (TRUE) {
                while (less(*i, *pivot)) {
                    i++;
                }
                do {
                    j--;
                } while (!less(*j, *pivot));
                if (i >= j) {
                    break;
                }
                M708_SWAP(i, j);
                i++;
            }
        }
        if (i == first) {
            M708_SWAP(i, pivot);
            i++;
            j = last;
            if (!less(*first, *--j)) {
                while (i != last && !less(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    M708_SWAP(i, j);
                }
            }
            if (i < j) {
                while (TRUE) {
                    while (!less(*first, *i)) {
                        i++;
                    }
                    do {
                        j--;
                    } while (less(*first, *j));
                    if (i >= j) {
                        break;
                    }
                    M708_SWAP(i, j);
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_5014(first, i, less);
            first = i;
        }
        else {
            fn_1_5014(i, last, less);
            last = i;
        }
    }
}

/* fn_1_53F4 <- m779DLL:sub2:fn_1_29D7C */
void fn_1_53F4(M708_RUNNER **a, M708_RUNNER **b, M708_RUNNER **c, M708_RUNLESS less)
{
    BOOL ca = !less(*c, *a);
    BOOL bc = !less(*b, *c);

    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        M708_SWAP(a, b);
        return;
    }
    if (less(*b, *a)) {
        M708_SWAP(a, b);
    }
    if (ca) {
        M708_SWAP(b, c);
    }
    else {
        M708_SWAP(a, c);
    }
}

/* fn_1_5514 <- m779DLL:sub2:fn_1_29E9C */
void fn_1_5514(M708_RUNNER **first, M708_RUNNER **last, M708_RUNLESS less)
{
    M708_RUNNER **it;
    M708_RUNNER **min;

    if (first == last) {
        return;
    }
    for (; first < last - 1; first++) {
        it = first;
        min = it;
        if (it != last) {
            for (it++; it != last; it++) {
                if (less(*it, *min)) {
                    min = it;
                }
            }
        }
        if (min != first) {
            M708_SWAP(min, first);
        }
    }
}


void fn_1_55D0(void)
{
    M708_VECTOR *vec;
    M708_VECTOR *p;
    M708_VECTOR *q;

    lbl_1_bss_60 = 1200;
    lbl_1_bss_64 = 120;
    lbl_1_bss_68 = 210;
    lbl_1_bss_6C = 210;
    vec = &lbl_1_bss_7C;
    p = vec;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    q = vec;
    fn_1_C174(q, (void (*)(void *, s32))fn_1_3100, &lbl_1_bss_70);
}

/* Thunks for the race manager's listener at 4 and the player's listener at 0x18. */




/* ==== the dials ==== */

const u32 lbl_1_rodata_268[2] = { MP7_DATANUM(0x570004), MP7_DATANUM(0x570005) };
const u32 lbl_1_rodata_270[4] = { MP7_DATANUM(0x57000E), MP7_DATANUM(0x57000F), MP7_DATANUM(0x570010), 0 };

char lbl_1_data_2E8[13] = "sukebuomote1";
char lbl_1_data_2F5[15] = "sukebuomote2";
void *lbl_1_data_304[9] = { NULL, NULL, fn_1_6534, fn_1_67DC, NULL, NULL, fn_1_6C68, fn_1_6C60, fn_1_689C };
void *lbl_1_data_328[4] = { NULL, NULL, fn_1_576C, fn_1_5C98 };

M708_DIAL *fn_1_56A4(M708_DIAL *dial, s32 no)
{
    fn_1_1619C(&dial->listener, 4);
    fn_1_1B870(&dial->mm, MP7_DATANUM(0x570003));
    dial->listener.vtbl = lbl_1_data_328;
    dial->no = no;
    dial->anim0 = -1;
    dial->anim1 = -1;
    dial->cur = 0;
    dial->target = 0;
    dial->speed = 1;
    dial->seTimer = 0;
    fn_1_1A5D8(&dial->mm.model, 1 << no);
    fn_1_1A5A0(&dial->mm.model, 2);
    fn_1_1BB28(&dial->mm, (u32 *)lbl_1_rodata_268, 2);
    return dial;
}

M708_DIAL *fn_1_576C(M708_DIAL *dial, s16 del)
{
    if (dial) {
        dial->listener.vtbl = lbl_1_data_328;
        fn_1_1BA00(&dial->mm, 0);
        fn_1_16278(&dial->listener, 0);
        if (del > 0) {
            fn_1_C444(dial);
        }
    }
    return dial;
}

s32 fn_1_57DC(void)
{
    return fn_1_1EDC8(3);
}

static inline M708_MODEL *M708_DialModel(M708_DIAL *dial)
{
    M708_MODEL *model = (M708_MODEL *)dial;
    if (model) {
        model = &dial->mm.model;
    }
    return model;
}

/* Gives every dial the number textures of one of three sets, and makes the picture. */
void fn_1_5800(void)
{
    M708_VECTOR dials;
    M708_TARGET *t;
    void *data;
    s32 pick;
    u32 n;
    s32 i;

    dials.cap = 0;
    dials.size = 0;
    dials.data = NULL;
    fn_1_16DE8(4, &dials);
    pick = fn_1_57DC();
    data = HuDataSelHeapReadNum(lbl_1_rodata_270[pick], 0x10000000, 2);
    n = dials.size;
    for (i = 0; i < n; i++) {
        M708_DIAL *dial = ((M708_DIAL **)dials.data)[i];
        dial->anim0 = Hu3DAnimCreate(data, M708_DialModel(dial)->id, lbl_1_data_2E8);
        dial->anim1 = Hu3DAnimCreate(data, M708_DialModel(dial)->id, lbl_1_data_2F5);
        Hu3DAnimAttrSet(dial->anim0, 1);
        Hu3DAnimAttrSet(dial->anim1, 1);
        dial->cur = 0;
        Hu3DAnmNoSet(dial->anim0, 0);
        Hu3DAnmNoSet(dial->anim1, 1);
    }
    t = fn_1_C344(sizeof(M708_TARGET));
    if (t) {
        t = fn_1_5E38(t, pick);
    }
    lbl_1_bss_9C = t->order.size;
    if (dials.data) {
        fn_1_C444(dials.data);
    }
}

M708_VECTOR *fn_1_59DC(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_5A70(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* The round starts: the dial spins up. */
void fn_1_5AFC(M708_DIAL *dial)
{
    s32 time;
    fn_1_1BE6C(&dial->mm, MP7_DATANUM(0x570004), 0);
    time = fn_1_368(1.7);
    dial->seTimer = time;
}

/* Turns the dial's target by step, within the picture's frames. */
void fn_1_5B60(M708_DIAL *dial, s32 step)
{
    s32 max = lbl_1_bss_9C - 1;
    s32 to = dial->target + step;
    s32 dist;
    s32 abs;

    dial->target = to < 0 ? 0 : (to > max ? max : to);
    dist = dial->target - dial->cur;
    abs = dist < 0 ? -dist : dist;
    dial->speed = dial->speed > abs ? dial->speed : abs;
    fn_1_1B470(&dial->mm.model, dial->speed, TRUE);
}

void fn_1_5C54(M708_DIAL *dial)
{
    dial->target = dial->cur;
}

void fn_1_5C60(M708_DIAL *dial)
{
    fn_1_1A20C(&dial->mm.model, 1);
}

s32 fn_1_5C90(M708_DIAL *dial)
{
    return dial->cur;
}

/* Turns one step towards the target each time the turning motion ends. */
void fn_1_5C98(M708_DIAL *dial)
{
    u8 fire = FALSE;
    s32 dist;
    s32 abs;

    if (dial->seTimer > 0 && --dial->seTimer == 0) {
        fire = TRUE;
    }
    if (fire) {
        fn_1_7070(0x51F);
    }
    if (!fn_1_1B578(&dial->mm.model)) {
        return;
    }
    dist = dial->target - dial->cur;
    if (dist == 0) {
        dial->speed = 1;
        return;
    }
    if (dist > 0) {
        dial->cur++;
        Hu3DAnmNoSet(dial->anim0, dial->cur - 1);
        Hu3DAnmNoSet(dial->anim1, dial->cur);
        fn_1_1BE6C(&dial->mm, MP7_DATANUM(0x570005), 0);
    }
    else {
        dial->cur--;
        Hu3DAnmNoSet(dial->anim0, dial->cur);
        Hu3DAnmNoSet(dial->anim1, dial->cur + 1);
        fn_1_1BE6C(&dial->mm, MP7_DATANUM(0x570005), 0x40000100);
    }
    fn_1_1B470(&dial->mm.model, dial->speed, TRUE);
    abs = dist < 0 ? -dist : dist;
    fn_1_7070(dial->no + (abs > 1 ? 0x524 : 0x520));
}

/* ==== the picture (lbl_1_bss_18) ==== */

M708_TARGET *lbl_1_bss_18;
s32 lbl_1_bss_98;
s32 lbl_1_bss_9C; /* the number of frames */

const GXColor lbl_1_rodata_290 = { 0xFF, 0x6A, 0x6A, 0xFF };

static inline void M708_SprSet(M708_SPR2D **slot, M708_SPR2D *spr)
{
    if (*slot != spr) {
        fn_1_24544(*slot, 1);
        *slot = spr;
    }
}

M708_TARGET *fn_1_5E38(M708_TARGET *t, s32 pick)
{
    M708_SPR2D *spr;
    GXColor color;
    s32 prio;
    s32 num;
    s32 i;
    s32 *first;
    s32 *last;
    s32 left;

    lbl_1_bss_18 = t;
    fn_1_1619C(&t->listener, 5);
    fn_1_118E0(&t->recv);
    t->listener.vtbl = lbl_1_data_304;
    t->recv.vtbl = lbl_1_data_304 + 4;
    t->spr = NULL;
    t->frame = NULL;
    t->order.cap = 0;
    t->order.size = 0;
    t->order.data = NULL;
    t->index = -1;
    t->spin = 0;
    t->se = -1;
    prio = 0;
    spr = fn_1_C344(2 * (0x50));
    if (spr) {
        spr = fn_1_24168(spr, lbl_1_rodata_270[pick], prio++);
    }
    M708_SprSet(&t->spr, spr);
    fn_1_247C0(t->spr, 0.125f, 0.875f, 0.0f, 1.0f);
    fn_1_2480C(t->spr, 288.0f, 240.0f);
    fn_1_24818(t->spr, 120.0f, 120.0f);
    fn_1_2483C(t->spr, 0.0f, 0.0f);
    color = lbl_1_rodata_290;
    spr = fn_1_C344(2 * (0x50));
    if (spr) {
        GXColor c = color;
        float h = 4.0f + fn_1_24688(t->spr);
        spr = fn_1_2421C(spr, &c, 4.0f + fn_1_24678(t->spr), h, prio++);
    }
    M708_SprSet(&t->frame, spr);
    fn_1_2480C(t->frame, 288.0f, 240.0f);
    fn_1_2483C(t->frame, 0.0f, 0.0f);
    num = fn_1_246A0(t->spr);
    fn_1_6A48(&t->order, num);
    t->order.size = 0;
    for (i = 0; i < num; i++) {
        M708_VectorInsert(&t->order, (void **)t->order.data + t->order.size, 1, &i, sizeof(void *), 0x1FFFFFFF);
    }
    first = t->order.data;
    last = (s32 *)t->order.data + t->order.size;
    left = last - first;
    if (left > 1) {
        for (last--; first < last; first++, left--) {
            s32 *other = first + fn_1_1EDC8(left);
            s32 tmp = *first;
            *first = *other;
            *other = tmp;
        }
    }
    while (*(u32 *)t->order.data < (t->order.size > 5 ? 5 : t->order.size)) {
        fn_1_4C5C(&t->order, (u32 *)t->order.data + t->order.size, 1, t->order.data);
        fn_1_4BCC(&t->order, t->order.data);
    }
    fn_1_247B8(t->spr, *(s32 *)t->order.data);
    fn_1_119E8(&t->recv, 0);
    return t;
}

M708_VECTOR *fn_1_6414(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_64A8(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M708_VecData(vec)) {
            M708_VecFree(vec);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_TARGET *fn_1_6534(M708_TARGET *t, s16 del)
{
    if (t) {
        t->listener.vtbl = lbl_1_data_304;
        t->recv.vtbl = lbl_1_data_304 + 4;
        if (&t->order && &t->order && &t->order && M708_VecData(&t->order)) {
            M708_VecFree(&t->order);
        }
        if (&t->frame) {
            fn_1_24544(t->frame, 1);
        }
        if (&t->spr) {
            fn_1_24544(t->spr, 1);
        }
        fn_1_118FC(&t->recv, 0);
        fn_1_16278(&t->listener, 0);
        if (t) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_C444(t);
        }
    }
    return t;
}

static inline u8 M708_TargetShown(M708_TARGET *t)
{
    u8 shown = FALSE;
    if (t->spin <= 0 && t->index >= 0) {
        shown = TRUE;
    }
    return shown;
}

/* The round's answer, or -1 while the picture is shuffling. */
s32 fn_1_6658(M708_TARGET *t)
{
    s32 value;
    if (M708_TargetShown(t)) {
        s32 index = t->index;
        s32 **data = (s32 **)&t->order.data;
        s32 *a = *data + index;
        s32 *b = a;
        s32 *c = b;
        value = *c;
    }
    else {
        value = -1;
    }
    return value;
}

static inline void M708_TargetFadeOut(M708_TARGET *t)
{
    M708_SPR2D *spr = t->spr;
    M708_SPR2D *frame;
    fn_1_2483C(spr, 0.0f, 0.3f);
    frame = t->frame;
    fn_1_2483C(frame, 0.0f, 0.2f);
}

static inline void M708_TargetFadeIn(M708_TARGET *t)
{
    M708_SPR2D *spr = t->spr;
    M708_SPR2D *frame;
    fn_1_2483C(spr, 1.0f, 0.2f);
    frame = t->frame;
    fn_1_2483C(frame, 1.0f, 0.3f);
}

void fn_1_66DC(M708_TARGET *t)
{
    M708_TargetFadeOut(t);
}

void fn_1_675C(M708_TARGET *t)
{
    M708_TargetFadeIn(t);
}

/* Shows the round's frame, or flips through the frames while shuffling. */
void fn_1_67DC(M708_TARGET *t)
{
    u32 n;
    u32 index;

    if (t->spin > 0) {
        t->spin++;
    }
    n = t->order.size;
    if (M708_TargetShown(t)) {
        index = t->index;
    }
    else {
        index = t->spin / 2;
    }
    fn_1_247B8(t->spr, ((s32 *)t->order.data)[index % n]);
}

/* Events: 1 fade in, 2 shuffle, 3 stop on the next frame, 6 fade out. */
void fn_1_689C(M708_TARGET *t, M708_EVMSG *msg)
{
    switch (msg->p1) {
        case 1:
            M708_TargetFadeIn(t);
            break;
        case 2:
            fn_1_6A08(t);
            break;
        case 3:
            fn_1_69A8(t);
            break;
        case 6:
            M708_TargetFadeOut(t);
            break;
    }
}

void fn_1_69A8(M708_TARGET *t)
{
    t->index++;
    t->spin = 0;
    if (t->se != -1) {
        fn_1_7098(t->se);
        t->se = -1;
    }
    fn_1_7070(0x529);
}

void fn_1_6A08(M708_TARGET *t)
{
    t->spin++;
    t->se = fn_1_7070(0x528);
}

void fn_1_6A48(M708_VECTOR *vec, u32 num)
{
    M708_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_6B7C(void)
{
    lbl_1_bss_98 = fn_1_43C(20);
}

M708_SPR2D **fn_1_6BAC(M708_SPR2D **ptr, s16 del)
{
    if (ptr) {
        fn_1_24544(*ptr, 1);
        if (del > 0) {
            fn_1_C444(ptr);
        }
    }
    return ptr;
}

void *fn_1_6C04(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

/* Thunks for the picture's receiver at 0x10. */


/* The game's static initialisers, in target order. */

void fn_1_EE0(void *sub)
{
    fn_1_6D0((M708_CAMDIR *)((u8 *)sub - offsetof(M708_CAMDIR, listener)));
}

M708_CAMDIR * fn_1_EE8(void *sub, s16 del)
{
    return fn_1_61C((M708_CAMDIR *)((u8 *)sub - offsetof(M708_CAMDIR, listener)), del);
}

void fn_1_EF0(void *sub, M708_EVMSG *msg)
{
    fn_1_730((M708_CAMDIR *)((u8 *)sub - offsetof(M708_CAMDIR, recv)), msg);
}

M708_CAMDIR * fn_1_EF8(void *sub, s16 del)
{
    return fn_1_61C((M708_CAMDIR *)((u8 *)sub - offsetof(M708_CAMDIR, recv)), del);
}

void fn_1_1DF4(void *sub)
{
    fn_1_1874((M708_GAME *)((u8 *)sub - offsetof(M708_GAME, thread)));
}

M708_GAME * fn_1_1DFC(void *sub, s16 del)
{
    return fn_1_1688((M708_GAME *)((u8 *)sub - offsetof(M708_GAME, thread)), del);
}

void fn_1_1E04(void *sub, M708_EVMSG *msg)
{
    fn_1_1820((M708_GAME *)((u8 *)sub - offsetof(M708_GAME, recv)), msg);
}

M708_GAME * fn_1_1E0C(void *sub, s16 del)
{
    return fn_1_1688((M708_GAME *)((u8 *)sub - offsetof(M708_GAME, recv)), del);
}

void fn_1_25F0(void *sub, M708_EVMSG *msg)
{
    fn_1_21B0((M708_CLOCK *)((u8 *)sub - offsetof(M708_CLOCK, recv)), msg);
}

M708_CLOCK * fn_1_25F8(void *sub, s16 del)
{
    return fn_1_20A8((M708_CLOCK *)((u8 *)sub - offsetof(M708_CLOCK, recv)), del);
}

void fn_1_5684(void *sub)
{
    fn_1_4880((M708_RACE *)((u8 *)sub - offsetof(M708_RACE, listener)));
}

M708_RACE * fn_1_568C(void *sub, s16 del)
{
    return fn_1_3C98((M708_RACE *)((u8 *)sub - offsetof(M708_RACE, listener)), del);
}

void fn_1_5694(void *sub)
{
    fn_1_2D44((M708_RUNNER *)((u8 *)sub - offsetof(M708_RUNNER, listener)));
}

M708_RUNNER * fn_1_569C(void *sub, s16 del)
{
    return fn_1_2BF8((M708_RUNNER *)((u8 *)sub - offsetof(M708_RUNNER, listener)), del);
}

void fn_1_6C60(void *sub, M708_EVMSG *msg)
{
    fn_1_689C((M708_TARGET *)((u8 *)sub - offsetof(M708_TARGET, recv)), msg);
}

M708_TARGET * fn_1_6C68(void *sub, s16 del)
{
    return fn_1_6534((M708_TARGET *)((u8 *)sub - offsetof(M708_TARGET, recv)), del);
}
