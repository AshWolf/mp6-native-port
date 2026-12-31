/* Shared by the MP7 minigame modules: the eight-player configuration. */
#include "mp7compat.h"
#include "mp7_board.h"

#include <stdio.h>
#include <stdlib.h>

GW_PLAYER_CONF mp7PlayerConf[8];

/* mp7compat.h renames GwPlayerConf for game code; this is the engine's four-slot one. */
#undef GwPlayerConf
#define GwPlayerConf lbl_80265728 /* the decomp's name for it (mp6_decomp_names.h) */

void mp6_mg_faces_load(void); /* src/mp4/mg_faces.c: the players' own faces in MP7's pictures */

void mp7PlayerConfSetup(void)
{
    int i;
    mp6_mg_faces_load();
    for (i = 0; i < 4; i++) {
        mp7PlayerConf[i] = GwPlayerConf[i];
        if (mp7PlayerConf[i].padNo < 0 || mp7PlayerConf[i].padNo > 3) mp7PlayerConf[i].padNo = i;
        mp7PlayerConf[i].grpNo = i;
        /* The test tool's all-computer runs: this path does not apply the lever to slot 0. */
        if (getenv("MP6_TEST_ALL_COM") != NULL) mp7PlayerConf[i].type = 1;
    }
    for (i = 4; i < 8; i++) {
        mp7PlayerConf[i] = mp7PlayerConf[i - 4];
        mp7PlayerConf[i].charNo = mp7_board_partner(i - 4);
    }
    for (i = 0; i < 8; i++) {
        printf("[MP7] player %d: char %d pad %d team %d type %d\n", i, mp7PlayerConf[i].charNo,
               mp7PlayerConf[i].padNo, mp7PlayerConf[i].grpNo, mp7PlayerConf[i].type);
    }
    fflush(stdout);
}

void mp7PlayerConfSetup4(void)
{
    int i;
    mp6_mg_faces_load();
    for (i = 0; i < 8; i++) {
        mp7PlayerConf[i] = GwPlayerConf[i & 3];
        if (mp7PlayerConf[i].padNo < 0 || mp7PlayerConf[i].padNo > 3) mp7PlayerConf[i].padNo = i & 3;
        if (getenv("MP6_TEST_ALL_COM") != NULL) mp7PlayerConf[i].type = 1;
    }
}

static u32 g_records[256];
void mp7RecordSet(int no, u32 value) { g_records[no & 255] = value; }
u32 mp7RecordGet(int no) { return g_records[no & 255]; }

/* MP6's winner banner takes four characters; with two-player teams only two ever win. */
u16 MgSeq8PWinSet(s16 c1, s16 c2, s16 c3, s16 c4, s16 c5, s16 c6, s16 c7, s16 c8)
{
    s16 in[8] = { c1, c2, c3, c4, c5, c6, c7, c8 };
    s16 out[4] = { -1, -1, -1, -1 };
    int i, n = 0;
    for (i = 0; i < 8 && n < 4; i++) {
        if (in[i] >= 0) out[n++] = in[i];
    }
    return MgSeqWinnerSet(out[0], out[1], out[2], out[3]);
}

/* The port's coroutine backend (src/host/host.h). */
typedef struct Mp6Coro Mp6Coro;
Mp6Coro *mp6_coro_create(void (*fn)(void *), void *arg, void *stack, size_t stack_size);
void mp6_coro_switch(Mp6Coro *to);
void mp6_coro_destroy(Mp6Coro *c);

void *mp7CoCreate(void (*fn)(void *), void *arg) { return mp6_coro_create(fn, arg, NULL, 1024 * 1024); }
void mp7CoResume(void *co) { mp6_coro_switch((Mp6Coro *)co); }
void mp7CoYield(void) { mp6_coro_switch(NULL); }
void mp7CoDestroy(void *co) { mp6_coro_destroy((Mp6Coro *)co); }

/* MP7's abort and assertion handlers. */
void fn_800F6464(void)
{
    printf("[MP7] abort\n");
    fflush(stdout);
    abort();
}

void __msl_assertion_failed(const char *condition, const char *file, int line)
{
    printf("[MP7] assert %s:%d: %s\n", file, line, condition);
    fflush(stdout);
    abort();
}

/* Thread queries left in the games' unused thread classes; the port has no OS threads. */
OSThread *OSGetCurrentThread(void) { return NULL; }
s32 OSGetThreadPriority(OSThread *thread) { return 16; }
BOOL OSIsThreadTerminated(OSThread *thread) { return TRUE; }

/* The C++ runtime's array constructor. */
void __construct_array(void *block, void (*ctor)(void *), void *dtor, u32 size, u32 num)
{
    u32 i;
    for (i = 0; i < num; i++) ctor((u8 *)block + i * size);
}

/* And its array destructor: last element first. */
void __destroy_arr(void *block, void *dtor, u32 size, u32 num)
{
    u32 i;
    for (i = num; i > 0; i--) ((void (*)(void *, s16))dtor)((u8 *)block + (i - 1) * size, -1);
}

/* Engine and runtime symbols the later games refer to directly. */
void fn_800A7FB0(Quaternion *src, Quaternion *dst) { PSQUATNormalize(src, dst); }
int __float_nan[1] = { 0x7FFFFFFF };
int __float_huge[1] = { 0x7F800000 };

/* MP7's own table (main.dol sndGrpTable): the group of its bank each ported game uses. */
void mp7_snd_load(int grp); /* src/audio/msm_bank.c */
void mp7_snd_unload(void);

void mp7SoundBegin(int game)
{
    static const struct { s16 game, grp; } kGroup[] = {
         { 703, 32 }, { 704, 33 }, { 706, 35 }, { 707, 36 }, { 708, 37 }, { 710, 39 }, { 711, 40 }, { 712, 41 }, { 713, 42 }, { 714, 43 }, { 728, 57 },
        { 734, 63 }, { 736, 65 }, { 743, 72 }, { 746, 75 }, { 755, 84 },
        { 757, 86 }, { 760, 89 }, { 762, 91 }, { 763, 92 }, { 764, 93 }, { 765, 94 },
        { 777, 106 }, { 778, 107 }, { 779, 108 }, { 780, 109 }, { 781, 110 },
        { 782, 111 }, { 783, 112 }, { 784, 113 }, { 789, 118 }, { 790, 119 }, { 791, 120 },
    };
    int i;
    for (i = 0; i < (int)(sizeof(kGroup) / sizeof(kGroup[0])); i++) {
        if (kGroup[i].game == game) mp7_snd_load(kGroup[i].grp);
    }
}

void mp7SoundEnd(void) { mp7_snd_unload(); }
