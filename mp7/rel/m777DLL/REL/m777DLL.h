#ifndef M777DLL_H
#define M777DLL_H

/*
 * m702 is the first of the C++ "engine" minigames (heap.cpp, new.cpp, camera.cpp ...
 * game_object.cpp, minigame_core.cpp, mt19937.cpp, sphere.cpp, thread.cpp: the RCS Id of each
 * file sits at the start of its .rodata). lib.c holds that shared engine library, which is
 * the same code in m702, m748, m782 and the other engine RELs. As in the other C++ RELs,
 * this port is C: methods take their object as an explicit first argument.
 */

#include "REL/nomath.h"
#include "string.h"
#include "math.h"
#include "dolphin.h"
#include "humath.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"
#include "game/mgdata.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hsfload.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/wipe.h"

/* 3D sound: screen layout per camera (OLD_lbl_1_data_408) and distance volume (OLD_lbl_1_data_4C8). */
typedef struct M777_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M777_PANINFO;

typedef struct M777_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M777_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M777_FILE_s {
    u8 data[0x50];
} M777_FILE;
extern M777_FILE __files[];
#define M777_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M777_TREENODE_s {
    struct M777_TREENODE_s *left; /* 0x00 */
    struct M777_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M777_TREENODE;

typedef struct M777_TREE_s {
    u32 size; /* 0x00 */
    M777_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M777_TREENODE *leftmost; /* 0x0C */
} M777_TREE;

typedef struct M777_TREEPAIR_s {
    u32 key;
    void *value;
} M777_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M777_MEMBLOCK_s {
    struct M777_MEMBLOCK_s *next; /* 0x00 */
    struct M777_MEMBLOCK_s *prev; /* 0x04 */
    struct M777_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M777_MEMBLOCK;

typedef struct M777_MEMMAN_s {
    M777_MEMBLOCK *freeList; /* 0x00 */
    M777_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M777_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M777_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M777_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M777_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M777_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_178); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M777_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M777_TAGPT_s *next; /* 0x18 */
} M777_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M777_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M777_FITVIEW;

typedef struct M777_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M777_FITTARGET;

typedef struct M777_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M777_VECTOR pts; /* 0x34: HuVecF */
    M777_VECTOR rad; /* 0x40: float */
    float minDepth; /* 0x4C */
    float aspect; /* 0x50 */
    float tanHalf; /* 0x54 */
    float scaleX; /* 0x58 */
    float scaleY; /* 0x5C */
    float minX; /* 0x60 */
    float maxX; /* 0x64 */
    float maxY; /* 0x68 */
    float minY; /* 0x6C */
    float halfW; /* 0x70 */
    float halfH; /* 0x74 */
} M777_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M777_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M777_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M777_SET_s {
    u32 size; /* 0x00 */
    M777_TREENODE *root; /* 0x04: the header node's left */
    M777_TREENODE *leftmost; /* 0x08 */
} M777_SET;

typedef struct M777_CHNODE_s {
    struct M777_CHNODE_s *left; /* 0x00 */
    struct M777_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M777_SET set; /* 0x10 */
} M777_CHNODE;

typedef struct M777_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M777_EVMSG;

typedef struct M777_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M777_EVENT;

typedef struct M777_EVQUEUE_s {
    M777_VECTOR events; /* 0x00: M777_EVENT */
    u8 comp; /* 0x0C */
} M777_EVQUEUE;

typedef struct M777_BROADCASTER_s {
    M777_TREE channels; /* 0x00 */
    M777_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M777_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M777_EVRECV_s {
    void **vtbl;
} M777_EVRECV;

typedef struct M777_EVFUNC_s {
    u8 (*func)(M777_EVRECV *recv, M777_EVMSG *msg);
    M777_EVMSG *msg;
} M777_EVFUNC;

typedef struct M777_INSRESULT_s {
    void *node;
    u8 inserted;
} M777_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M777_CHPAIR_s {
    s32 ch;
    M777_SET set;
} M777_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M777_DEBUGCAM_s {
    M777_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M777_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M777_LINKNODE_s {
    struct M777_LINKNODE_s *prev; /* 0x00 */
    struct M777_LINKNODE_s *next; /* 0x04 */
} M777_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M777_LISTENER_s {
    M777_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M777_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M777_SHADOW_s {
    M777_LISTENER listener; /* 0x00 */
    M777_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M777_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M777_VECTOR points[16]; /* 0x104: extra M777_TAGPT pointers for the next update */
} M777_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M777_ITER_s {
    u32 *p;
    u32 pad;
} M777_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M777_GOBJMAN_s {
    M777_TREE lists; /* 0x00: map<s32, M777_LINKNODE *> */
    M777_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M777_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M777_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M777_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M777_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M777_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M777_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M777_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M777_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M777_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M777_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M777_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M777_OSTHREAD os; /* 0x008 */
    M777_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M777_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M777_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M777_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M777_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M777_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M777_MODEL_s {
    s16 id; /* 0x00 */
} M777_MODEL;

/* A model with the joint motions loaded for it (vector of M777_MOTENT at 0x4). */
typedef struct M777_MOTMODEL_s {
    M777_MODEL model; /* 0x00 */
    M777_VECTOR mots; /* 0x04 */
} M777_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M777_HOOKOBJ_s {
    M777_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M777_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M777_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M777_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M777_CAMMOTION_s {
    M777_MODEL model; /* 0x00 */
    M777_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M777_CAMMOTION;

typedef struct M777_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M777_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M777_CHARMODEL_s {
    M777_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M777_VECTOR motions; /* 0x08: M777_CHARMOT */
} M777_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M777_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M777_CHARMODEL chr; /* 0x04 */
} M777_PLAYER;

typedef struct M777_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M777_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M777_DTORLINK_s {
    struct M777_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M777_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M777_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M777_PTMF;

typedef struct M777_TIMEROBJ_s M777_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M777_TIMEROBJ_s {
    M777_EVRECV recv; /* 0x00 */
    M777_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M777_PTMF state; /* 0x20 */
};

void fn_1_709C(M777_VECTOR *vec, s32 num, void *value);
char **fn_1_2CC8(M777_VECTOR *vec, char **pos);
void fn_1_2D58(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_2CC(double sec);
s32 fn_1_380(s32 sec);
void fn_1_247A0(void);
s32 fn_1_247A4(void);
M777_THREAD *fn_1_247C8(M777_THREAD *th, u32 stackSize);
M777_THREAD *fn_1_24844(M777_THREAD *th, s16 del);
u8 fn_1_248A8(M777_THREAD *th);
s32 fn_1_248F0(M777_THREAD *th, s32 value);
s32 fn_1_24974(M777_THREAD *th, s32 value);
void *fn_1_249D4(void *arg);
M777_OSTHREAD *fn_1_24A30(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M777_OSTHREAD *fn_1_24AB8(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_24B34(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M777_OSTHREAD *fn_1_24BF8(M777_OSTHREAD *th, s16 del);
u32 fn_1_24D10(M777_OSTHREAD *th);
BOOL fn_1_24DB0(u32 *stack, s32 mode);
void fn_1_24E24(u32 *stack, u32 words);
M777_TIMER *fn_1_24E70(M777_TIMER *timer, s32 type);
M777_TIMER *fn_1_24F08(M777_TIMER *timer, s16 del);
void fn_1_24F5C(M777_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_24FA4(M777_TIMER *timer);
void fn_1_24FD4(M777_TIMER *timer, float x, float y);
void fn_1_25014(M777_TIMER *timer, s32 x, s32 y);
void fn_1_250C4(M777_TIMER *timer, float *x, float *y);
void fn_1_25104(M777_TIMER *timer, s32 offType);
void fn_1_25188(M777_TIMER *timer);
void fn_1_251B8(M777_TIMER *timer);
void fn_1_251E4(M777_TIMER *timer);
void fn_1_25214(M777_TIMER *timer);
u8 fn_1_25250(M777_TIMER *timer);
void fn_1_25290(M777_TIMER *timer, s32 recordTime);
void fn_1_252DC(M777_TIMER *timer, u8 r, u8 g, u8 b);
HU3D_CAMERA *fn_1_A23C(u16 mask);
M777_PANINFO *fn_1_A2A0(u16 mask);
float fn_1_A304(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M777_PANINFO *info);
s32 fn_1_A458(float dist);
s16 fn_1_A54C(HuVecF *screen, M777_PANINFO *info);
s32 fn_1_A63C(s32 seNo);
void fn_1_A664(s32 seNo);
void fn_1_A68C(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_A6B8(void);
void fn_1_A6BC(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_A71C(s32 layout);
s32 fn_1_AB44(u16 camMask, HuVecF *pos);
s16 fn_1_ACC8(u16 mask, HuVecF *pos);
void fn_1_AF60(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_B340(u16 mask, s32 seId, HuVecF *pos);
void fn_1_B600(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_B8C8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_BCC0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_C0C0(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C390(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_C650(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C7F0(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_C988(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_CDD4(s32 seNo, s16 pitch);
M777_TREE *fn_1_CE0C(void);
M777_TREE *fn_1_CE8C(M777_TREE *tree, s16 del);
void fn_1_CF10(void);
ANIMDATA *fn_1_CFAC(u32 dataNum);
M777_TREE *fn_1_D06C(void);
void fn_1_D0EC(void);
void fn_1_D188(u32 *dataNum, s32 num);
ANIMDATA *fn_1_D278(u32 dataNum);
void fn_1_D354(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M777_TREE *fn_1_D49C(M777_TREE *tree, s16 del);
M777_TREEPAIR *fn_1_D518(M777_TREE *tree, u32 *key);
void fn_1_D640(M777_TREENODE **result, M777_TREE *tree, u32 *key);
void fn_1_D74C(M777_TREE *tree, M777_TREENODE *node);
void *fn_1_DBAC(M777_TREE *tree);
void *fn_1_DBB4(M777_TREE *tree);
M777_TREE *fn_1_DBB8(M777_TREE *tree, u8 *comp, u8 *alloc);
M777_TREENODE *fn_1_DBF8(M777_TREE *tree, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
void fn_1_DD60(M777_TREENODE *x, M777_TREENODE *root);
void fn_1_E1A0(M777_TREENODE *x, M777_TREENODE **root);
void fn_1_E268(M777_TREENODE *x, M777_TREENODE **root);
M777_TREE *fn_1_E330(M777_TREE *tree, s16 del);
void fn_1_E38C(void *alloc);
void fn_1_E390(M777_TREE *tree);
void fn_1_E394(void *alloc, M777_TREENODE *node, s32 num);
void fn_1_E3BC(void *alloc, void *pair);
void *fn_1_E3C0(s32 size);
void fn_1_E444(void);
void fn_1_E510(void *obj, void (*dtor)(void *, s32), M777_DTORLINK *link);
void fn_1_E538(void);
void *fn_1_E6E0(u32 size);
void *fn_1_E760(u32 size);
void fn_1_E7E0(void *ptr);
void fn_1_E844(void *ptr);
void *fn_1_E8A8(M777_MEMMAN *man, M777_MEMBLOCK *block, s32 size);
M777_MEMMAN *fn_1_E93C(void *buf, s32 size);
void fn_1_E98C(M777_MEMMAN *man, void *ptr);
void fn_1_EA70(M777_MEMMAN *man, M777_MEMBLOCK *block);
void fn_1_EAB4(M777_MEMMAN *man, void *start, s32 size);
void *fn_1_EB2C(M777_MEMMAN *man, u32 size);
M777_MEMBLOCK *fn_1_EB94(M777_MEMMAN *man, u32 size);
void fn_1_EBEC(M777_CAMERA *cam, float pitch, float yaw);
void fn_1_ECB0(M777_CAMERA *cam, float pitch);
void fn_1_EF08(M777_CAMERA *cam, float roll);
void fn_1_EF74(M777_CAMERA *cam);
void fn_1_EFD0(M777_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_F078(M777_CAMERA *cam, Mtx out);
void fn_1_F0CC(M777_CAMERA *cam, HuVecF *ofs);
void fn_1_F134(M777_CAMERA *cam, HuVecF *ofs);
void fn_1_F188(M777_CAMERA *cam);
void fn_1_F21C(M777_CAMERA *cam, HuVecF *pos);
void fn_1_F288(M777_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_F340(M777_CAMERA *cam, u16 bit);
void fn_1_F380(M777_CAMERA *cam, u16 bit);
void fn_1_F3C0(M777_CAMERA *cam);
float fn_1_F3F8(M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets);
M777_CAMFIT *fn_1_F4C4(M777_CAMFIT *fit, s16 del);
M777_VECTOR *fn_1_F590(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_F624(M777_VECTOR *vec, s16 del);
float fn_1_F6B0(M777_CAMERA *cam, M777_FITVIEW *view, M777_FITTARGET *target);
void fn_1_F7EC(M777_CAMFIT *fit, M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets);
s32 fn_1_F87C(M777_CAMFIT *fit, M777_CAMERA *cam, M777_VECTOR *targets);
void fn_1_FA44(M777_CAMFIT *fit, M777_FITVIEW *view);
void fn_1_FBE4(M777_CAMFIT *fit);
void fn_1_FEBC(M777_CAMFIT *fit);
void fn_1_FF90(M777_CAMFIT *fit, M777_FITVIEW *view);
void fn_1_102A0(M777_CAMFIT *fit, M777_CAMERA *cam);
void fn_1_10368(M777_FITVIEW *view);
void fn_1_103FC(M777_FITVIEW *view, u16 bit);
void fn_1_10474(M777_FITVIEW *view, u16 bit);
M777_VECTOR *fn_1_104CC(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_1052C(M777_VECTOR *vec, s16 del);
void fn_1_10584(M777_VECTOR *vec, u32 num);
void fn_1_106B8(M777_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_10CAC(M777_VECTOR *vec, u32 num);
void fn_1_10ED0(M777_VECTOR *vec);
void *fn_1_10F2C(M777_VECTOR *vec, s16 del);
void fn_1_10FD0(M777_CAMERA *cam, M777_CAMQUAT *src);
void fn_1_11070(M777_CAMERA *cam, M777_CAMQUAT *dst);
void fn_1_110D4(M777_CAMERA *cam, M777_CAMQUAT *a, M777_CAMQUAT *b, float t);
void fn_1_111E4(M777_CAMERA *cam, M777_CAMERA *a, M777_CAMERA *b, float t);
M777_TAGPT *fn_1_11354(M777_TAGPT *pt, s32 id);
M777_TAGPT *fn_1_113CC(M777_TAGPT *pt, M777_TAGPT *src);
M777_TAGPT *fn_1_11410(M777_TAGPT *pt, float *v, s32 id);
M777_TAGPT *fn_1_114A4(M777_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_11540(M777_TAGPT *pt, M777_TAGPT *src);
void fn_1_115A8(M777_TAGPT *pt, float *v);
void fn_1_115CC(M777_TAGPT *pt, HuVecF *v);
M777_TAGPT *fn_1_115E8(M777_TAGPT *pt, s16 del);
void fn_1_1163C(M777_VECTOR *out, s32 id);
void fn_1_116FC(M777_VECTOR *out, s32 id);
void fn_1_117BC(M777_TAGPT *pt);
void fn_1_117DC(M777_TAGPT *pt);
void fn_1_11818(M777_TAGPT *pt, s32 id);
void fn_1_11828(M777_TAGPT *pt);
void fn_1_1183C(M777_TAGPT *pt);
void fn_1_11850(M777_TAGPT *pt);
void fn_1_11864(M777_TAGPT *pt);
M777_CAMMOTION *fn_1_11878(M777_CAMMOTION *cam, u32 dataNum, u16 camBit);
M777_CAMMOTION *fn_1_11910(M777_CAMMOTION *cam, s16 del);
void fn_1_119A0(M777_CAMMOTION *cam, u16 camBit);
void fn_1_11A2C(M777_CAMMOTION *cam, u16 camBit);
void fn_1_11A88(M777_CAMMOTION *cam);
u8 fn_1_11ADC(M777_CAMMOTION *cam);
float fn_1_11B10(M777_CAMMOTION *cam);
void fn_1_11B88(M777_CAMMOTION *cam);
void fn_1_11BE8(M777_LISTENER *listener);
M777_CAMMOTION *fn_1_11BF0(M777_LISTENER *listener, s16 del);
M777_MODEL *fn_1_11BF8(M777_MODEL *model, s16 del);
M777_CHARMODEL *fn_1_11C50(M777_CHARMODEL *chr, s32 charNo, s32 type);
M777_VECTOR *fn_1_11CDC(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_11D3C(M777_VECTOR *vec, s16 del);
M777_CHARMODEL *fn_1_11D94(M777_CHARMODEL *chr);
M777_CHARMODEL *fn_1_11DEC(M777_CHARMODEL *chr, s16 del);
void fn_1_11F00(M777_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_11F44(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_11FD4(M777_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1208C(M777_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_1215C(M777_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_1224C(M777_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_12288(M777_CHARMODEL *chr, float time);
float fn_1_122C4(M777_CHARMODEL *chr);
float fn_1_12330(M777_CHARMODEL *chr);
u8 fn_1_12364(M777_CHARMODEL *chr);
u32 fn_1_123A8(M777_CHARMODEL *chr);
void fn_1_123E4(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_12438(M777_CHARMODEL *chr);
void fn_1_12480(M777_CHARMODEL *chr);
u8 fn_1_124C8(M777_CHARMOT *entry, u32 dataNum);
s16 fn_1_124DC(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_12670(M777_CHARMOT *begin, M777_CHARMOT *end, M777_CHARMOTFUNC *func);
void fn_1_126E8(M777_VECTOR *vec, M777_CHARMOT *pos, s32 num, M777_CHARMOT *value);
void *fn_1_12D20(M777_VECTOR *vec, s16 del);
void fn_1_12DAC(M777_VECTOR *vec);
void fn_1_12E08(void);
void fn_1_12E0C(void);
M777_DEBUGCAM *fn_1_12E10(M777_DEBUGCAM *dbg);
void fn_1_12E74(M777_DEBUGCAM *dbg, s32 a, s32 b);
M777_CAMERA *fn_1_12E78(M777_CAMERA *dst, M777_CAMERA *src);
M777_BROADCASTER *fn_1_12ED8(M777_BROADCASTER *bc);
M777_EVQUEUE *fn_1_12F90(M777_EVQUEUE *queue, s16 del);
M777_EVQUEUE *fn_1_12FF8(M777_EVQUEUE *queue, s16 del);
M777_VECTOR *fn_1_13058(M777_VECTOR *vec, s16 del);
M777_TREE *fn_1_130B0(M777_TREE *map, s16 del);
M777_BROADCASTER *fn_1_13134(M777_BROADCASTER *bc, s16 del);
void fn_1_13200(M777_TREE *map, s32 ch, void *value);
M777_CHPAIR *fn_1_133AC(M777_CHPAIR *pair, s16 del);
M777_CHPAIR *fn_1_13440(M777_CHPAIR *pair, s16 del);
void fn_1_134D4(M777_TREE *map, void *value);
void *fn_1_13564(void *owner);
void *fn_1_13638(void *owner, s16 del);
void fn_1_1373C(void);
void fn_1_1380C(M777_BROADCASTER *bc, M777_EVMSG *msg);
u8 fn_1_139D4(M777_EVRECV *recv, M777_EVMSG *msg);
void fn_1_13A14(M777_EVMSG *msg, float delay);
M777_EVRECV *fn_1_13C90(M777_EVRECV *recv);
M777_EVRECV *fn_1_13CAC(M777_EVRECV *recv, s16 del);
void fn_1_13D98(M777_EVRECV *recv, s32 ch);
void fn_1_13DEC(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_140B0(s32 ch, s32 p1, float delay);
M777_TREE *fn_1_14368(M777_TREE *map, s16 del);
M777_SET *fn_1_143E4(M777_SET *set, s16 del);
u8 fn_1_14460(M777_SET *set, void **value);
void fn_1_144FC(M777_CHNODE **result, M777_TREE *map, s32 *ch);
void fn_1_14608(M777_TREENODE **it);
void fn_1_146C0(M777_TREE *map, M777_CHNODE *node);
void *fn_1_14E88(void *tree);
void *fn_1_14E90(void *tree);
void *fn_1_14E94(void *tree);
void *fn_1_14E9C(void *tree);
void fn_1_14EA0(M777_INSRESULT *result, M777_TREE *map, void *pair);
void *fn_1_14FF4(M777_TREE *map, u8 *comp, u8 *alloc);
void fn_1_15034(M777_SET *set, M777_TREENODE *node);
void fn_1_15494(M777_INSRESULT *result, M777_SET *set, void **value);
M777_SET *fn_1_155D0(M777_SET *dst, M777_SET *src);
void *fn_1_156D4(M777_SET *set, u8 *comp, u8 *alloc);
void fn_1_15714(M777_TREENODE **result, M777_SET *set, void **value);
M777_CHNODE *fn_1_157FC(M777_TREE *map, M777_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M777_TREENODE *fn_1_1593C(M777_SET *set, M777_TREENODE *parent, u8 left, u8 leftmost, void **value);
M777_TREENODE *fn_1_15A88(M777_SET *set, M777_TREENODE *src);
void fn_1_16178(u32 *parentColor, u8 red);
void fn_1_161A4(M777_TREENODE *node, u8 red);
u8 fn_1_161D0(M777_TREENODE *node);
void fn_1_16200(u32 *parentColor, M777_TREENODE *parent);
void fn_1_16214(M777_SET *set, M777_TREENODE **it);
void fn_1_16350(M777_TREENODE *z, M777_TREENODE *root);
void *fn_1_17130(void *pair, s32 ch, M777_SET *set);
M777_SET *fn_1_17188(M777_SET *set, s16 del);
void *fn_1_1720C(void *owner, s16 del);
M777_EVRECV *fn_1_17268(M777_EVRECV *recv, s16 del);
float fn_1_172C0(float frames);
void fn_1_172D8(void *alloc);
void fn_1_172DC(void *alloc);
void fn_1_172E0(void *alloc);
void fn_1_172E4(void *alloc);
void fn_1_172E8(void *alloc);
void fn_1_172EC(void *alloc, void *ptr);
void fn_1_17314(void *alloc);
void fn_1_17318(void *alloc, void *ptr);
void fn_1_17340(void *alloc, void *pair);
void fn_1_1736C(void *alloc, M777_CHPAIR *dst, M777_CHPAIR *src);
void *fn_1_173C0(M777_CHPAIR *dst, M777_CHPAIR *src);
M777_SET *fn_1_1740C(M777_SET *dst, M777_SET *src);
void fn_1_17448(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1747C(void *alloc, u32 num);
void *fn_1_174E0(M777_VECTOR *vec, s16 del);
void fn_1_1756C(M777_VECTOR *vec);
void fn_1_175C8(M777_VECTOR *vec, M777_EVENT *first, M777_EVENT *last, u8 *alloc);
void fn_1_17748(M777_VECTOR *vec, M777_EVENT *pos, s32 num, M777_EVENT *value);
void fn_1_17E4C(M777_EVQUEUE *queue);
void fn_1_17ED0(M777_EVQUEUE *queue, M777_EVENT *event);
M777_EVQUEUE *fn_1_17F64(M777_EVQUEUE *queue, u8 *comp, M777_VECTOR *src);
void fn_1_18048(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_18170(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_18294(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_1841C(M777_EVENT *first, s32 len, s32 hole, M777_EVENT *value, u8 *comp);
void *fn_1_18508(void *a, void *b);
void fn_1_18510(char *msg);
M777_LISTENER *fn_1_1854C(M777_LISTENER *obj, s32 eventId);
M777_LISTENER *fn_1_185D0(M777_LISTENER *obj, s16 del);
M777_LISTENER *fn_1_18628(M777_LISTENER *obj, s16 del);
M777_GOBJMAN *fn_1_18694(M777_GOBJMAN *man);
M777_TREE *fn_1_18720(M777_TREE *map, s16 del);
M777_GOBJMAN *fn_1_187A4(M777_GOBJMAN *man, s16 del);
void fn_1_189D0(M777_GOBJMAN *man, M777_LISTENER *obj);
void fn_1_18AB8(M777_LINKNODE *node);
void fn_1_18AEC(M777_GOBJMAN *man, M777_TREEPAIR *pair);
void fn_1_18C58(void);
void fn_1_18E08(s32 id, void (*func)(void));
void fn_1_18F10(s32 id, void (*func)(void));
M777_LINKNODE *fn_1_19018(s32 id);
s32 fn_1_190A4(s32 id);
void fn_1_19198(s32 id, M777_VECTOR *out);
M777_TREE *fn_1_192C8(M777_TREE *map, s16 del);
M777_TREE *fn_1_19344(M777_TREE *map, s16 del);
M777_TREE *fn_1_193C8(M777_TREE *map, s16 del);
void fn_1_19444(M777_TREENODE **result, M777_TREE *map, s32 *key);
M777_TREEPAIR *fn_1_19550(M777_TREE *map, s32 *key);
u8 fn_1_19678(M777_TREE *map, s32 *key);
void fn_1_197BC(M777_TREENODE **result, M777_TREE *map, s32 *key);
void fn_1_198C8(M777_TREE *map, M777_TREENODE *node);
void *fn_1_19D28(void *tree);
void *fn_1_19D30(void *tree);
void fn_1_19D34(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair);
void fn_1_19E88(M777_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19EC8(M777_TREE *map, M777_TREENODE *node);
void *fn_1_1A328(void *tree);
void *fn_1_1A330(void *tree);
void fn_1_1A334(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair);
void fn_1_1A488(M777_TREE *map, u8 *comp, u8 *alloc);
M777_TREENODE *fn_1_1A4C8(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
M777_TREENODE *fn_1_1A630(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
void fn_1_1A798(M777_TREE *map, M777_TREENODE **it);
void *fn_1_1A8D4(void *obj, s16 del);
void fn_1_1A930(M777_LINKNODE *list, void (*func)(M777_LINKNODE *));
M777_LINKNODE *fn_1_1AA20(M777_LINKNODE *node, s16 del);
void fn_1_1AA78(void *alloc);
void fn_1_1AA7C(void *alloc);
void fn_1_1AA80(void *alloc);
void fn_1_1AA84(void *alloc);
void fn_1_1AA88(void *alloc, void *ptr);
void fn_1_1AAB0(void *alloc);
void fn_1_1AAB4(void *alloc, void *ptr);
void fn_1_1AADC(void *alloc);
M777_HOOKOBJ *fn_1_1AAE0(M777_HOOKOBJ *obj);
M777_HOOKOBJ *fn_1_1AB34(M777_HOOKOBJ *obj, s16 del);
void fn_1_1ABA8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1ABEC(GXTexObj *obj, void *image, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode wrapS, GXTexWrapMode wrapT, s32 mips, s32 aniso);
void fn_1_1AD4C(GXTexObj *obj, GXTexMapID map);
GXTexFmt fn_1_1AD7C(GXTexObj *obj);
void fn_1_1ADA4(void);
void fn_1_1ADA8(M777_LINKNODE *node);
M777_LINKNODE *fn_1_1ADB4(M777_LINKNODE *node, s16 del);
void fn_1_1AE18(M777_LINKNODE *node);
void fn_1_1AE3C(M777_LINKNODE *node, M777_LINKNODE *head);
void fn_1_1AE6C(M777_LINKNODE *node, M777_LINKNODE *head);
void fn_1_1AE9C(M777_LINKNODE *src, M777_LINKNODE *dst);
void fn_1_1AF24(M777_LINKNODE *list, u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *));
M777_LINKNODE *fn_1_1AFDC(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *list);
M777_LINKNODE *fn_1_1B684(M777_LINKNODE **list);
M777_LINKNODE *fn_1_1B6D8(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *a, M777_LINKNODE *b);
M777_MGCORE *fn_1_1B784(M777_MGCORE *core);
M777_MGCORE *fn_1_1B808(M777_MGCORE *core, s16 del);
void fn_1_1B910(M777_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1B994(M777_MGCORE *core);
void fn_1_1B9FC(void);
void fn_1_1BA10(OMOBJ *obj);
u8 fn_1_1BAB4(M777_MGCORE *core);
void fn_1_1BB20(OMOBJ *obj);
void fn_1_1BC1C(s32 player);
BOOL fn_1_1BC90(s32 player);
void fn_1_1BD04(void);
void fn_1_1BD64(void);
BOOL fn_1_1BDC4(void);
void fn_1_1BE40(void);
void fn_1_1C020(s32 mes);
void fn_1_1C0A0(void);
void fn_1_1C0CC(void);
void fn_1_1C0F8(void);
void fn_1_1C11C(void);
void fn_1_1C120(M777_THREAD *thread);
void fn_1_1C180(M777_THREAD *thread);
void *fn_1_1C1E0(void *obj, s16 del);
void fn_1_1C23C(void);
void fn_1_1C2BC(M777_MGCORE *core);
s32 fn_1_1C2C0(u8 dataFmt);
void fn_1_1C330(GXTexObj *obj, ANIMDATA *anim, M777_VECTOR *buf, s32 aniso);
void fn_1_1C5AC(M777_VECTOR *vec, u8 *pos, u8 **first, u8 **last, u8 *tag);
void fn_1_1CA1C(M777_VECTOR *vec, u32 num);
void fn_1_1CB30(M777_MODEL *model);
M777_MODEL *fn_1_1CBAC(M777_MODEL *model, void *data);
M777_MODEL *fn_1_1CC48(M777_MODEL *model, u32 dataNum);
void fn_1_1CC8C(M777_MODEL *model, u32 dataNum);
M777_MODEL *fn_1_1CD2C(M777_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1CDC8(s32 type);
M777_MODEL *fn_1_1CE34(M777_MODEL *model, s32 charNo, s32 type);
M777_MODEL *fn_1_1CF48(M777_MODEL *model, M777_MODEL *src);
M777_MODEL *fn_1_1CFF8(M777_MODEL *model, M777_MODEL *src);
void fn_1_1D0AC(M777_MODEL *model, s16 id);
void fn_1_1D0F4(M777_MODEL *model, u32 attr);
void fn_1_1D12C(M777_MODEL *model, u32 attr);
u32 fn_1_1D164(M777_MODEL *model);
void fn_1_1D198(M777_MODEL *model, M777_XFORMOBJ *obj);
void fn_1_1D214(M777_MODEL *model, HuVecF *pos);
void fn_1_1D25C(M777_MODEL *model, HuVecF *pos);
void fn_1_1D2A4(M777_MODEL *model, HuVecF *rot);
void fn_1_1D2EC(M777_MODEL *model, HuVecF *rot);
void fn_1_1D334(M777_MODEL *model, float rotY);
float fn_1_1D384(M777_MODEL *model);
void fn_1_1D3C0(M777_MODEL *model, HuVecF *scale);
void fn_1_1D408(M777_MODEL *model, float scale);
void fn_1_1D450(M777_MODEL *model, float tpLvl);
void fn_1_1D488(M777_MODEL *model, s16 layer);
void fn_1_1D4C0(M777_MODEL *model, u16 camBit);
u8 fn_1_1D4F8(M777_MODEL *model, u16 camBit);
s16 fn_1_1D544(M777_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1D5AC(M777_MODEL *model, u8 dynamic);
void fn_1_1D5F0(M777_MODEL *model, HuVecF *amb);
void fn_1_1D634(M777_MODEL *model, void *hookData);
MtxPtr fn_1_1D654(M777_MODEL *model);
void fn_1_1D674(M777_MODEL *model, Mtx mtx);
void fn_1_1D6DC(M777_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1D720(M777_MODEL *model, char *objName);
void fn_1_1D76C(M777_MODEL *model, M777_VECTOR *out);
void fn_1_1D818(M777_MODEL *model, M777_VECTOR *out, char *exclude);
M777_VECTOR *fn_1_1D8B0(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_1D944(M777_VECTOR *vec, s16 del);
void fn_1_1D9D0(M777_MODEL *model, M777_VECTOR *out, M777_VECTOR *exclude);
void fn_1_1DB4C(M777_MODEL *model);
void fn_1_1DB7C(M777_MODEL *model, char *objName);
void fn_1_1DBE0(M777_MODEL *model, char *objName);
void fn_1_1DC44(M777_MODEL *model);
void fn_1_1DC74(M777_MODEL *model);
void fn_1_1DCA4(M777_MODEL *model, char *objName);
void fn_1_1DCDC(M777_MODEL *model);
void fn_1_1DD0C(M777_MODEL *model, char *objName);
void fn_1_1DD70(M777_MODEL *model, char *objName);
void fn_1_1DDD0(M777_MODEL *model, char *objName);
void fn_1_1DE30(M777_MODEL *model, char *objName);
void fn_1_1DEC4(M777_MODEL *model, char *objName);
HuVecF *fn_1_1DF58(M777_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1DFA8(M777_MODEL *model, float time);
void fn_1_1DFE0(M777_MODEL *model, float time);
void fn_1_1E018(M777_MODEL *model, float time);
void fn_1_1E050(M777_MODEL *model, float start, float end);
float fn_1_1E0C8(M777_MODEL *model);
float fn_1_1E14C(M777_MODEL *model);
float fn_1_1E180(M777_MODEL *model);
float fn_1_1E1B4(M777_MODEL *model);
float fn_1_1E1E8(M777_MODEL *model);
float fn_1_1E21C(M777_MODEL *model);
void fn_1_1E250(M777_MODEL *model, float speed, u8 perSecond);
void fn_1_1E358(M777_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1E3F8(M777_MODEL *model);
u8 fn_1_1E460(M777_MODEL *model);
u8 fn_1_1E588(M777_MODEL *model);
void fn_1_1E5CC(M777_MODEL *model);
void fn_1_1E5FC(M777_MODEL *model);
void fn_1_1E62C(M777_MODEL *model, char *objName, u32 attr);
void fn_1_1E66C(M777_MODEL *model, char *objName, s16 hookId);
void fn_1_1E6AC(M777_MODEL *model);
void fn_1_1E6DC(M777_MODEL *model, char *objName, s16 id);
void fn_1_1E730(void);
void fn_1_1E744(void);
M777_MOTMODEL *fn_1_1E758(M777_MOTMODEL *mm, u32 dataNum);
M777_VECTOR *fn_1_1E7C4(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_1E824(M777_VECTOR *vec, s16 del);
M777_MOTMODEL *fn_1_1E87C(M777_MOTMODEL *mm, M777_MODEL *src);
M777_MOTMODEL *fn_1_1E8E8(M777_MOTMODEL *mm, s16 del);
void fn_1_1E974(M777_MOTMODEL *mm, u32 dataNum);
void fn_1_1EA10(M777_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_1EAD4(M777_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1EBC8(M777_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_1ECDC(M777_MOTMODEL *mm, u32 dataNum);
void fn_1_1ED54(M777_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1EE24(M777_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_1EE60(M777_MOTMODEL *mm);
u8 fn_1_1EEA4(M777_MOTENT *ent, u32 dataNum);
s16 fn_1_1EEB8(M777_MOTMODEL *mm, u32 dataNum);
void fn_1_1F034(M777_VECTOR *vec, M777_MOTENT *pos, u32 num, M777_MOTENT *value);
M777_VECTOR *fn_1_1F66C(M777_VECTOR *vec, s16 del);
void fn_1_1F6F8(M777_VECTOR *vec);
void fn_1_1F754(M777_MT *mt, u32 seed);
void fn_1_1F7C8(M777_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1F98C(M777_MT *mt);
s32 fn_1_1FB18(M777_MT *mt);
float fn_1_1FCB0(M777_MT *mt);
float fn_1_1FE74(M777_MT *mt);
float fn_1_20038(M777_MT *mt);
double fn_1_2020C(M777_MT *mt);
float fn_1_20584(M777_MT *mt);
M777_PLAYER *fn_1_20754(M777_PLAYER *player, s32 playerNo, s32 type);
M777_PLAYER *fn_1_207BC(M777_PLAYER *player, s16 del);
void fn_1_20814(M777_PLAYER *player, s32 playerNo);
s32 fn_1_2081C(M777_PLAYER *player);
s16 fn_1_20884(M777_PLAYER *player);
s16 fn_1_208A0(M777_PLAYER *player);
u8 fn_1_208BC(M777_PLAYER *player);
s16 fn_1_208E8(M777_PLAYER *player);
void fn_1_20904(M777_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_209D4(void);
M777_VECTOR *fn_1_20B8C(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_20C20(M777_VECTOR *vec, s16 del);
u16 fn_1_20CAC(M777_PLAYER *player);
u16 fn_1_20D5C(M777_PLAYER *player);
u16 fn_1_20E0C(M777_PLAYER *player);
float fn_1_20EBC(M777_PLAYER *player);
float fn_1_20F84(M777_PLAYER *player);
float fn_1_2104C(M777_PLAYER *player);
float fn_1_21114(M777_PLAYER *player);
float fn_1_211DC(M777_PLAYER *player);
float fn_1_212A4(M777_PLAYER *player);
u8 fn_1_2136C(M777_PLAYER *player);
u8 fn_1_21418(M777_PLAYER *player);
u8 fn_1_214C4(M777_PLAYER *player);
u16 fn_1_21570(M777_PLAYER *player);
u16 fn_1_2161C(M777_PLAYER *player);
float fn_1_216C8(M777_PLAYER *player);
void fn_1_21718(u8 on);
M777_VECTOR *fn_1_21728(M777_VECTOR *vec, s16 del);
void fn_1_217AC(M777_VECTOR *vec, u32 num, u16 *value);
void fn_1_218A8(M777_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_21C58(u32 seed);
s32 fn_1_21C88(void);
s32 fn_1_21CB0(s32 max);
float fn_1_21D0C(void);
float fn_1_21D34(float max);
float fn_1_21D6C(float min, float max);
void fn_1_21DBC(void);
HuVecF *fn_1_2282C(HuVecF *dir, HuVecF *up);
float fn_1_228C8(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_2296C(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M777_SHADOW *fn_1_22BD8(M777_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M777_SHADOW *fn_1_22DF0(M777_SHADOW *shadow, s16 del);
void fn_1_22E84(M777_SHADOW *shadow);
void fn_1_22E98(M777_SHADOW *shadow);
void fn_1_22EAC(M777_SHADOW *shadow, u8 half);
void fn_1_22F08(M777_SHADOW *shadow, GXColor *col);
void fn_1_22F98(M777_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_2302C(M777_SHADOW *shadow, float lvl);
void fn_1_23068(M777_SHADOW *shadow, HuVecF *dir);
void fn_1_2309C(M777_SHADOW *shadow, M777_VECTOR *src, u16 mask);
void fn_1_2323C(M777_SHADOW *shadow, u32 point, u16 mask);
void fn_1_232EC(M777_SHADOW *shadow, u32 id, u16 mask);
void fn_1_233A4(M777_SHADOW *shadow, M777_VECTOR *ids, u16 mask);
void fn_1_23450(M777_SHADOW *shadow, u32 id, u16 mask);
void fn_1_23514(M777_SHADOW *shadow, M777_VECTOR *ids, u16 mask);
void fn_1_236B4(M777_SHADOW *shadow);
void fn_1_23A90(void *unused);
M777_VECTOR *fn_1_23A94(M777_VECTOR *vec);
M777_VECTOR *fn_1_23AC4(M777_VECTOR *vec);
void fn_1_23AF4(M777_VECTOR *vec, u32 *pos, M777_ITER *first, M777_ITER *last, u8 *tag);
void fn_1_23FEC(M777_VECTOR *vec, u32 *pos, M777_ITER *first, M777_ITER *last, u8 *tag);
M777_VECTOR *fn_1_244E4(M777_VECTOR *vec, M777_VECTOR *src);
void fn_1_24560(M777_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
#endif

s32 fn_1_E598(void *ptmf);
s32 fn_1_E5C8(void *a, void *b);
