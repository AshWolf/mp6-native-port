#ifndef M781DLL_H
#define M781DLL_H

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
typedef struct M781_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M781_PANINFO;

typedef struct M781_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M781_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M781_FILE_s {
    u8 data[0x50];
} M781_FILE;
extern M781_FILE __files[];
#define M781_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M781_TREENODE_s {
    struct M781_TREENODE_s *left; /* 0x00 */
    struct M781_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M781_TREENODE;

typedef struct M781_TREE_s {
    u32 size; /* 0x00 */
    M781_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M781_TREENODE *leftmost; /* 0x0C */
} M781_TREE;

typedef struct M781_TREEPAIR_s {
    u32 key;
    void *value;
} M781_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M781_MEMBLOCK_s {
    struct M781_MEMBLOCK_s *next; /* 0x00 */
    struct M781_MEMBLOCK_s *prev; /* 0x04 */
    struct M781_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M781_MEMBLOCK;

typedef struct M781_MEMMAN_s {
    M781_MEMBLOCK *freeList; /* 0x00 */
    M781_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M781_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M781_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M781_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M781_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M781_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_178); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M781_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M781_TAGPT_s *next; /* 0x18 */
} M781_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M781_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M781_FITVIEW;

typedef struct M781_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M781_FITTARGET;

typedef struct M781_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M781_VECTOR pts; /* 0x34: HuVecF */
    M781_VECTOR rad; /* 0x40: float */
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
} M781_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M781_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M781_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M781_SET_s {
    u32 size; /* 0x00 */
    M781_TREENODE *root; /* 0x04: the header node's left */
    M781_TREENODE *leftmost; /* 0x08 */
} M781_SET;

typedef struct M781_CHNODE_s {
    struct M781_CHNODE_s *left; /* 0x00 */
    struct M781_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M781_SET set; /* 0x10 */
} M781_CHNODE;

typedef struct M781_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M781_EVMSG;

typedef struct M781_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M781_EVENT;

typedef struct M781_EVQUEUE_s {
    M781_VECTOR events; /* 0x00: M781_EVENT */
    u8 comp; /* 0x0C */
} M781_EVQUEUE;

typedef struct M781_BROADCASTER_s {
    M781_TREE channels; /* 0x00 */
    M781_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M781_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M781_EVRECV_s {
    void **vtbl;
} M781_EVRECV;

typedef struct M781_EVFUNC_s {
    u8 (*func)(M781_EVRECV *recv, M781_EVMSG *msg);
    M781_EVMSG *msg;
} M781_EVFUNC;

typedef struct M781_INSRESULT_s {
    void *node;
    u8 inserted;
} M781_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M781_CHPAIR_s {
    s32 ch;
    M781_SET set;
} M781_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M781_DEBUGCAM_s {
    M781_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M781_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M781_LINKNODE_s {
    struct M781_LINKNODE_s *prev; /* 0x00 */
    struct M781_LINKNODE_s *next; /* 0x04 */
} M781_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M781_LISTENER_s {
    M781_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M781_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M781_SHADOW_s {
    M781_LISTENER listener; /* 0x00 */
    M781_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M781_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M781_VECTOR points[16]; /* 0x104: extra M781_TAGPT pointers for the next update */
} M781_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M781_ITER_s {
    u32 *p;
    u32 pad;
} M781_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M781_GOBJMAN_s {
    M781_TREE lists; /* 0x00: map<s32, M781_LINKNODE *> */
    M781_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M781_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M781_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M781_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M781_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M781_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M781_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M781_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M781_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M781_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M781_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M781_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M781_OSTHREAD os; /* 0x008 */
    M781_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M781_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M781_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M781_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M781_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M781_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M781_MODEL_s {
    s16 id; /* 0x00 */
} M781_MODEL;

/* A model with the joint motions loaded for it (vector of M781_MOTENT at 0x4). */
typedef struct M781_MOTMODEL_s {
    M781_MODEL model; /* 0x00 */
    M781_VECTOR mots; /* 0x04 */
} M781_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M781_HOOKOBJ_s {
    M781_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M781_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M781_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M781_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M781_CAMMOTION_s {
    M781_MODEL model; /* 0x00 */
    M781_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M781_CAMMOTION;

typedef struct M781_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M781_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M781_CHARMODEL_s {
    M781_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M781_VECTOR motions; /* 0x08: M781_CHARMOT */
} M781_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M781_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M781_CHARMODEL chr; /* 0x04 */
} M781_PLAYER;

typedef struct M781_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M781_CHARMOTFUNC;

/* A rotation as a quaternion (x, y, z, w). */
typedef struct M781_QUAT_s {
    float x, y, z, w;
} M781_QUAT;

/* A plane: unit normal and distance (n . p + d = 0). */
typedef struct M781_PLANE_s {
    HuVecF n;
    float d;
} M781_PLANE;

/* __register_global_object chain entry. */
typedef struct M781_DTORLINK_s {
    struct M781_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M781_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M781_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M781_PTMF;

typedef struct M781_TIMEROBJ_s M781_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M781_TIMEROBJ_s {
    M781_EVRECV recv; /* 0x00 */
    M781_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M781_PTMF state; /* 0x20 */
};

void fn_1_12E48(M781_VECTOR *vec, s32 num, void *value);
char **fn_1_20920(M781_VECTOR *vec, char **pos);
void fn_1_7058(M781_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_25BFC(void);
s32 fn_1_25C00(void);
M781_THREAD *fn_1_25C24(M781_THREAD *th, u32 stackSize);
M781_THREAD *fn_1_25CA0(M781_THREAD *th, s16 del);
u8 fn_1_25D04(M781_THREAD *th);
s32 fn_1_25D4C(M781_THREAD *th, s32 value);
s32 fn_1_25DD0(M781_THREAD *th, s32 value);
void *fn_1_25E30(void *arg);
M781_OSTHREAD *fn_1_25E8C(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M781_OSTHREAD *fn_1_25F14(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_25F90(M781_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M781_OSTHREAD *fn_1_26054(M781_OSTHREAD *th, s16 del);
u32 fn_1_2616C(M781_OSTHREAD *th);
BOOL fn_1_2620C(u32 *stack, s32 mode);
void fn_1_26280(u32 *stack, u32 words);
M781_TIMER *fn_1_262CC(M781_TIMER *timer, s32 type);
M781_TIMER *fn_1_26364(M781_TIMER *timer, s16 del);
void fn_1_263B8(M781_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_26400(M781_TIMER *timer);
void fn_1_26430(M781_TIMER *timer, float x, float y);
void fn_1_26470(M781_TIMER *timer, s32 x, s32 y);
void fn_1_26520(M781_TIMER *timer, float *x, float *y);
void fn_1_26560(M781_TIMER *timer, s32 offType);
void fn_1_265E4(M781_TIMER *timer);
void fn_1_26614(M781_TIMER *timer);
void fn_1_26640(M781_TIMER *timer);
void fn_1_26670(M781_TIMER *timer);
u8 fn_1_266AC(M781_TIMER *timer);
void fn_1_266EC(M781_TIMER *timer, s32 recordTime);
void fn_1_26738(M781_TIMER *timer, u8 r, u8 g, u8 b);
HU3D_CAMERA *fn_1_D0D0(u16 mask);
M781_PANINFO *fn_1_D134(u16 mask);
float fn_1_D198(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M781_PANINFO *info);
s32 fn_1_D2EC(float dist);
s16 fn_1_D3E0(HuVecF *screen, M781_PANINFO *info);
s32 fn_1_D4D0(s32 seNo);
void fn_1_D4F8(s32 seNo);
void fn_1_D520(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_D54C(void);
void fn_1_D550(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_D5B0(s32 layout);
s32 fn_1_D9D8(u16 camMask, HuVecF *pos);
s16 fn_1_DB5C(u16 mask, HuVecF *pos);
void fn_1_DDF4(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_E1D4(u16 mask, s32 seId, HuVecF *pos);
void fn_1_E494(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_E75C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_EB54(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_EF54(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_F224(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_F4E4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_F684(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_F81C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_FC68(s32 seNo, s16 pitch);
M781_TREE *fn_1_FCA0(void);
M781_TREE *fn_1_FD20(M781_TREE *tree, s16 del);
void fn_1_FDA4(void);
ANIMDATA *fn_1_FE40(u32 dataNum);
M781_TREE *fn_1_FF00(void);
void fn_1_FF80(void);
void fn_1_1001C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1010C(u32 dataNum);
void fn_1_101E8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M781_TREE *fn_1_10330(M781_TREE *tree, s16 del);
M781_TREEPAIR *fn_1_103AC(M781_TREE *tree, u32 *key);
void fn_1_104D4(M781_TREENODE **result, M781_TREE *tree, u32 *key);
void fn_1_105E0(M781_TREE *tree, M781_TREENODE *node);
void *fn_1_10A40(M781_TREE *tree);
void *fn_1_10A48(M781_TREE *tree);
M781_TREE *fn_1_10A4C(M781_TREE *tree, u8 *comp, u8 *alloc);
M781_TREENODE *fn_1_10A8C(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair);
void fn_1_68F4(M781_TREENODE *x, M781_TREENODE *root);
void fn_1_6D34(M781_TREENODE *x, M781_TREENODE **root);
void fn_1_6DFC(M781_TREENODE *x, M781_TREENODE **root);
M781_TREE *fn_1_10BF4(M781_TREE *tree, s16 del);
void fn_1_10C50(void *alloc);
void fn_1_10C54(M781_TREE *tree);
void fn_1_10C58(void *alloc, M781_TREENODE *node, s32 num);
void fn_1_10C80(void *alloc, void *pair);
void *fn_1_10C84(s32 size);
void fn_1_10D08(void);
void fn_1_10DD4(void *obj, void (*dtor)(void *, s32), M781_DTORLINK *link);
void fn_1_10DFC(void);
void *fn_1_10FA4(u32 size);
void *fn_1_11024(u32 size);
void fn_1_110A4(void *ptr);
void fn_1_11108(void *ptr);
void *fn_1_1116C(M781_MEMMAN *man, M781_MEMBLOCK *block, s32 size);
M781_MEMMAN *fn_1_11200(void *buf, s32 size);
void fn_1_11250(M781_MEMMAN *man, void *ptr);
void fn_1_11334(M781_MEMMAN *man, M781_MEMBLOCK *block);
void fn_1_11378(M781_MEMMAN *man, void *start, s32 size);
void *fn_1_113F0(M781_MEMMAN *man, u32 size);
M781_MEMBLOCK *fn_1_11458(M781_MEMMAN *man, u32 size);
void fn_1_114B0(M781_CAMERA *cam, float pitch, float yaw);
void fn_1_11574(M781_CAMERA *cam, float pitch);
void fn_1_117CC(M781_CAMERA *cam, float roll);
void fn_1_11838(M781_CAMERA *cam);
void fn_1_11894(M781_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1193C(M781_CAMERA *cam, Mtx out);
void fn_1_11990(M781_CAMERA *cam, HuVecF *ofs);
void fn_1_119F8(M781_CAMERA *cam, HuVecF *ofs);
void fn_1_11A4C(M781_CAMERA *cam);
void fn_1_11AE0(M781_CAMERA *cam, HuVecF *pos);
void fn_1_11B4C(M781_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_11C04(M781_CAMERA *cam, u16 bit);
void fn_1_11C44(M781_CAMERA *cam, u16 bit);
void fn_1_11C84(M781_CAMERA *cam);
float fn_1_11CBC(M781_CAMERA *cam, M781_FITVIEW *view, M781_VECTOR *targets);
M781_CAMFIT *fn_1_11D88(M781_CAMFIT *fit, s16 del);
M781_VECTOR *fn_1_11E54(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_11EE8(M781_VECTOR *vec, s16 del);
float fn_1_11F74(M781_CAMERA *cam, M781_FITVIEW *view, M781_FITTARGET *target);
void fn_1_120B0(M781_CAMFIT *fit, M781_CAMERA *cam, M781_FITVIEW *view, M781_VECTOR *targets);
s32 fn_1_12140(M781_CAMFIT *fit, M781_CAMERA *cam, M781_VECTOR *targets);
void fn_1_12308(M781_CAMFIT *fit, M781_FITVIEW *view);
void fn_1_124A8(M781_CAMFIT *fit);
void fn_1_12780(M781_CAMFIT *fit);
void fn_1_12854(M781_CAMFIT *fit, M781_FITVIEW *view);
void fn_1_12B64(M781_CAMFIT *fit, M781_CAMERA *cam);
void fn_1_12C2C(M781_FITVIEW *view);
void fn_1_12CC0(M781_FITVIEW *view, u16 bit);
void fn_1_12D38(M781_FITVIEW *view, u16 bit);
M781_VECTOR *fn_1_12D90(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_12DF0(M781_VECTOR *vec, s16 del);
void fn_1_12F40(M781_VECTOR *vec, u32 num);
void fn_1_13074(M781_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_13668(M781_VECTOR *vec, u32 num);
void fn_1_1388C(M781_VECTOR *vec);
void *fn_1_138E8(M781_VECTOR *vec, s16 del);
void fn_1_1398C(M781_CAMERA *cam, M781_CAMQUAT *src);
void fn_1_13A2C(M781_CAMERA *cam, M781_CAMQUAT *dst);
void fn_1_13A90(M781_CAMERA *cam, M781_CAMQUAT *a, M781_CAMQUAT *b, float t);
void fn_1_13BA0(M781_CAMERA *cam, M781_CAMERA *a, M781_CAMERA *b, float t);
M781_TAGPT *fn_1_13D10(M781_TAGPT *pt, s32 id);
M781_TAGPT *fn_1_13D88(M781_TAGPT *pt, M781_TAGPT *src);
M781_TAGPT *fn_1_13DCC(M781_TAGPT *pt, float *v, s32 id);
M781_TAGPT *fn_1_13E60(M781_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_13EFC(M781_TAGPT *pt, M781_TAGPT *src);
void fn_1_13F64(M781_TAGPT *pt, float *v);
void fn_1_13F88(M781_TAGPT *pt, HuVecF *v);
M781_TAGPT *fn_1_13FA4(M781_TAGPT *pt, s16 del);
void fn_1_13FF8(M781_VECTOR *out, s32 id);
void fn_1_140B8(M781_VECTOR *out, s32 id);
void fn_1_14178(M781_TAGPT *pt);
void fn_1_14198(M781_TAGPT *pt);
void fn_1_141D4(M781_TAGPT *pt, s32 id);
void fn_1_141E4(M781_TAGPT *pt);
void fn_1_141F8(M781_TAGPT *pt);
void fn_1_1420C(M781_TAGPT *pt);
void fn_1_14220(M781_TAGPT *pt);
M781_CAMMOTION *fn_1_14234(M781_CAMMOTION *cam, u32 dataNum, u16 camBit);
M781_CAMMOTION *fn_1_142CC(M781_CAMMOTION *cam, s16 del);
void fn_1_1435C(M781_CAMMOTION *cam, u16 camBit);
void fn_1_143E8(M781_CAMMOTION *cam, u16 camBit);
void fn_1_14444(M781_CAMMOTION *cam);
u8 fn_1_14498(M781_CAMMOTION *cam);
float fn_1_144CC(M781_CAMMOTION *cam);
void fn_1_14544(M781_CAMMOTION *cam);
void fn_1_145A4(M781_LISTENER *listener);
M781_CAMMOTION *fn_1_145AC(M781_LISTENER *listener, s16 del);
M781_MODEL *fn_1_145B4(M781_MODEL *model, s16 del);
M781_CHARMODEL *fn_1_1460C(M781_CHARMODEL *chr, s32 charNo, s32 type);
M781_VECTOR *fn_1_14698(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_146F8(M781_VECTOR *vec, s16 del);
M781_CHARMODEL *fn_1_14750(M781_CHARMODEL *chr);
M781_CHARMODEL *fn_1_147A8(M781_CHARMODEL *chr, s16 del);
void fn_1_148BC(M781_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_14900(M781_CHARMODEL *chr, u32 dataNum);
void fn_1_14990(M781_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_14A48(M781_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_14B18(M781_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_14C08(M781_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_14C44(M781_CHARMODEL *chr, float time);
float fn_1_14C80(M781_CHARMODEL *chr);
float fn_1_14CEC(M781_CHARMODEL *chr);
u8 fn_1_14D20(M781_CHARMODEL *chr);
u32 fn_1_14D64(M781_CHARMODEL *chr);
void fn_1_14DA0(M781_CHARMODEL *chr, u32 dataNum);
void fn_1_14DF4(M781_CHARMODEL *chr);
void fn_1_14E3C(M781_CHARMODEL *chr);
u8 fn_1_14E84(M781_CHARMOT *entry, u32 dataNum);
s16 fn_1_14E98(M781_CHARMODEL *chr, u32 dataNum);
void fn_1_1502C(M781_CHARMOT *begin, M781_CHARMOT *end, M781_CHARMOTFUNC *func);
void fn_1_150A4(M781_VECTOR *vec, M781_CHARMOT *pos, s32 num, M781_CHARMOT *value);
void *fn_1_156DC(M781_VECTOR *vec, s16 del);
void fn_1_15768(M781_VECTOR *vec);
void fn_1_157C4(void);
void fn_1_157C8(void);
M781_DEBUGCAM *fn_1_157CC(M781_DEBUGCAM *dbg);
void fn_1_15830(M781_DEBUGCAM *dbg, s32 a, s32 b);
M781_CAMERA *fn_1_15834(M781_CAMERA *dst, M781_CAMERA *src);
M781_BROADCASTER *fn_1_15894(M781_BROADCASTER *bc);
M781_EVQUEUE *fn_1_1594C(M781_EVQUEUE *queue, s16 del);
M781_EVQUEUE *fn_1_159B4(M781_EVQUEUE *queue, s16 del);
M781_VECTOR *fn_1_15A14(M781_VECTOR *vec, s16 del);
M781_TREE *fn_1_15A6C(M781_TREE *map, s16 del);
M781_BROADCASTER *fn_1_15AF0(M781_BROADCASTER *bc, s16 del);
void fn_1_15BBC(M781_TREE *map, s32 ch, void *value);
M781_CHPAIR *fn_1_15D68(M781_CHPAIR *pair, s16 del);
M781_CHPAIR *fn_1_15DFC(M781_CHPAIR *pair, s16 del);
void fn_1_15E90(M781_TREE *map, void *value);
void *fn_1_15F20(void *owner);
void *fn_1_15FF4(void *owner, s16 del);
void fn_1_160F8(void);
void fn_1_161C8(M781_BROADCASTER *bc, M781_EVMSG *msg);
u8 fn_1_16390(M781_EVRECV *recv, M781_EVMSG *msg);
void fn_1_163D0(M781_EVMSG *msg, float delay);
M781_EVRECV *fn_1_1664C(M781_EVRECV *recv);
M781_EVRECV *fn_1_16668(M781_EVRECV *recv, s16 del);
void fn_1_16754(M781_EVRECV *recv, s32 ch);
void fn_1_167A8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_16A6C(s32 ch, s32 p1, float delay);
M781_TREE *fn_1_16D24(M781_TREE *map, s16 del);
M781_SET *fn_1_16DA0(M781_SET *set, s16 del);
u8 fn_1_16E1C(M781_SET *set, void **value);
void fn_1_16EB8(M781_CHNODE **result, M781_TREE *map, s32 *ch);
void fn_1_16FC4(M781_TREENODE **it);
void fn_1_1707C(M781_TREE *map, M781_CHNODE *node);
void *fn_1_17844(void *tree);
void *fn_1_1784C(void *tree);
void *fn_1_17850(void *tree);
void *fn_1_17858(void *tree);
void fn_1_1785C(M781_INSRESULT *result, M781_TREE *map, void *pair);
void *fn_1_179B0(M781_TREE *map, u8 *comp, u8 *alloc);
void fn_1_179F0(M781_SET *set, M781_TREENODE *node);
void fn_1_17E50(M781_INSRESULT *result, M781_SET *set, void **value);
M781_SET *fn_1_17F8C(M781_SET *dst, M781_SET *src);
void *fn_1_18090(M781_SET *set, u8 *comp, u8 *alloc);
void fn_1_180D0(M781_TREENODE **result, M781_SET *set, void **value);
M781_CHNODE *fn_1_181B8(M781_TREE *map, M781_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M781_TREENODE *fn_1_182F8(M781_SET *set, M781_TREENODE *parent, u8 left, u8 leftmost, void **value);
M781_TREENODE *fn_1_18444(M781_SET *set, M781_TREENODE *src);
void fn_1_18B34(u32 *parentColor, u8 red);
void fn_1_18B60(M781_TREENODE *node, u8 red);
u8 fn_1_18B8C(M781_TREENODE *node);
void fn_1_18BBC(u32 *parentColor, M781_TREENODE *parent);
void fn_1_18BD0(M781_SET *set, M781_TREENODE **it);
void fn_1_18D0C(M781_TREENODE *z, M781_TREENODE *root);
void *fn_1_19AEC(void *pair, s32 ch, M781_SET *set);
M781_SET *fn_1_19B44(M781_SET *set, s16 del);
void *fn_1_19BC8(void *owner, s16 del);
M781_EVRECV *fn_1_19C24(M781_EVRECV *recv, s16 del);
float fn_1_2C7C(float frames);
void fn_1_19C7C(void *alloc);
void fn_1_19C80(void *alloc);
void fn_1_19C84(void *alloc);
void fn_1_19C88(void *alloc);
void fn_1_19C8C(void *alloc);
void fn_1_19C90(void *alloc, void *ptr);
void fn_1_19CB8(void *alloc);
void fn_1_19CBC(void *alloc, void *ptr);
void fn_1_19CE4(void *alloc, void *pair);
void fn_1_19D10(void *alloc, M781_CHPAIR *dst, M781_CHPAIR *src);
void *fn_1_19D64(M781_CHPAIR *dst, M781_CHPAIR *src);
M781_SET *fn_1_19DB0(M781_SET *dst, M781_SET *src);
void fn_1_19DEC(void *alloc, u32 *ptr, u32 *value);
void *fn_1_19E20(void *alloc, u32 num);
void *fn_1_19E84(M781_VECTOR *vec, s16 del);
void fn_1_19F10(M781_VECTOR *vec);
void fn_1_19F6C(M781_VECTOR *vec, M781_EVENT *first, M781_EVENT *last, u8 *alloc);
void fn_1_1A0EC(M781_VECTOR *vec, M781_EVENT *pos, s32 num, M781_EVENT *value);
void fn_1_1A7F0(M781_EVQUEUE *queue);
void fn_1_1A874(M781_EVQUEUE *queue, M781_EVENT *event);
M781_EVQUEUE *fn_1_1A908(M781_EVQUEUE *queue, u8 *comp, M781_VECTOR *src);
void fn_1_1A9EC(M781_EVENT *first, M781_EVENT *last, u8 *comp);
void fn_1_1AB14(M781_EVENT *first, M781_EVENT *last, u8 *comp);
void fn_1_1AC38(M781_EVENT *first, M781_EVENT *last, u8 *comp);
void fn_1_1ADC0(M781_EVENT *first, s32 len, s32 hole, M781_EVENT *value, u8 *comp);
void *fn_1_1AEAC(void *a, void *b);
void fn_1_1AEB4(char *msg);
M781_LISTENER *fn_1_1AEF0(M781_LISTENER *obj, s32 eventId);
M781_LISTENER *fn_1_1AF74(M781_LISTENER *obj, s16 del);
M781_LISTENER *fn_1_1AFCC(M781_LISTENER *obj, s16 del);
M781_GOBJMAN *fn_1_1B038(M781_GOBJMAN *man);
M781_TREE *fn_1_1B0C4(M781_TREE *map, s16 del);
M781_GOBJMAN *fn_1_1B148(M781_GOBJMAN *man, s16 del);
void fn_1_1B374(M781_GOBJMAN *man, M781_LISTENER *obj);
void fn_1_1B45C(M781_LINKNODE *node);
void fn_1_1B490(M781_GOBJMAN *man, M781_TREEPAIR *pair);
void fn_1_1B5FC(void);
void fn_1_1B7AC(s32 id, void (*func)(void));
void fn_1_1B8B4(s32 id, void (*func)(void));
M781_LINKNODE *fn_1_1B9BC(s32 id);
s32 fn_1_1BA48(s32 id);
void fn_1_1BB3C(s32 id, M781_VECTOR *out);
M781_TREE *fn_1_1BC6C(M781_TREE *map, s16 del);
M781_TREE *fn_1_1BCE8(M781_TREE *map, s16 del);
M781_TREE *fn_1_1BD6C(M781_TREE *map, s16 del);
void fn_1_1BDE8(M781_TREENODE **result, M781_TREE *map, s32 *key);
M781_TREEPAIR *fn_1_1BEF4(M781_TREE *map, s32 *key);
u8 fn_1_1C01C(M781_TREE *map, s32 *key);
void fn_1_1C160(M781_TREENODE **result, M781_TREE *map, s32 *key);
void fn_1_1C26C(M781_TREE *map, M781_TREENODE *node);
void *fn_1_1C6CC(void *tree);
void *fn_1_1C6D4(void *tree);
void fn_1_1C6D8(M781_INSRESULT *result, M781_TREE *map, M781_TREEPAIR *pair);
void fn_1_1C82C(M781_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1C86C(M781_TREE *map, M781_TREENODE *node);
void *fn_1_1CCCC(void *tree);
void *fn_1_1CCD4(void *tree);
void fn_1_1CCD8(M781_INSRESULT *result, M781_TREE *map, M781_TREEPAIR *pair);
void fn_1_1CE2C(M781_TREE *map, u8 *comp, u8 *alloc);
M781_TREENODE *fn_1_1CE6C(M781_TREE *map, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair);
M781_TREENODE *fn_1_1CFD4(M781_TREE *map, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair);
void fn_1_1D13C(M781_TREE *map, M781_TREENODE **it);
void *fn_1_1D278(void *obj, s16 del);
void fn_1_1D2D4(M781_LINKNODE *list, void (*func)(M781_LINKNODE *));
M781_LINKNODE *fn_1_1D3C4(M781_LINKNODE *node, s16 del);
void fn_1_1D41C(void *alloc);
void fn_1_1D420(void *alloc);
void fn_1_1D424(void *alloc);
void fn_1_1D428(void *alloc);
void fn_1_1D42C(void *alloc, void *ptr);
void fn_1_1D454(void *alloc);
void fn_1_1D458(void *alloc, void *ptr);
void fn_1_1D480(void *alloc);
void fn_1_1D484(M781_LINKNODE *node);
M781_LINKNODE *fn_1_1D490(M781_LINKNODE *node, s16 del);
void fn_1_1D4F4(M781_LINKNODE *node);
void fn_1_1D518(M781_LINKNODE *node, M781_LINKNODE *head);
void fn_1_1D548(M781_LINKNODE *node, M781_LINKNODE *head);
void fn_1_1D578(M781_LINKNODE *src, M781_LINKNODE *dst);
void fn_1_1D600(M781_LINKNODE *list, u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *));
M781_LINKNODE *fn_1_1D6B8(u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *), M781_LINKNODE *list);
M781_LINKNODE *fn_1_1DD60(M781_LINKNODE **list);
M781_LINKNODE *fn_1_1DDB4(u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *), M781_LINKNODE *a, M781_LINKNODE *b);
M781_MGCORE *fn_1_1DE60(M781_MGCORE *core);
M781_MGCORE *fn_1_1DEE4(M781_MGCORE *core, s16 del);
void fn_1_1DFEC(M781_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E070(M781_MGCORE *core);
void fn_1_1E0D8(void);
void fn_1_1E0EC(OMOBJ *obj);
u8 fn_1_1E190(M781_MGCORE *core);
void fn_1_1E1FC(OMOBJ *obj);
void fn_1_1E2F8(s32 player);
BOOL fn_1_1E36C(s32 player);
void fn_1_1E3E0(void);
void fn_1_1E440(void);
BOOL fn_1_1E4A0(void);
void fn_1_1E51C(void);
void fn_1_1E6FC(s32 mes);
void fn_1_1E77C(void);
void fn_1_1E7A8(void);
void fn_1_1E7D4(void);
void fn_1_1E7F8(void);
void fn_1_1E7FC(M781_THREAD *thread);
void fn_1_1E85C(M781_THREAD *thread);
void *fn_1_1E8BC(void *obj, s16 del);
void fn_1_1E918(void);
void fn_1_1E998(M781_MGCORE *core);
void fn_1_1ECF8(M781_MODEL *model);
M781_MODEL *fn_1_1ED74(M781_MODEL *model, void *data);
M781_MODEL *fn_1_1EE10(M781_MODEL *model, u32 dataNum);
void fn_1_1EE54(M781_MODEL *model, u32 dataNum);
M781_MODEL *fn_1_1EEF4(M781_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1EF90(s32 type);
M781_MODEL *fn_1_1EFFC(M781_MODEL *model, s32 charNo, s32 type);
M781_MODEL *fn_1_1F110(M781_MODEL *model, M781_MODEL *src);
M781_MODEL *fn_1_1F1C0(M781_MODEL *model, M781_MODEL *src);
void fn_1_1F274(M781_MODEL *model, s16 id);
void fn_1_1F2BC(M781_MODEL *model, u32 attr);
void fn_1_1F2F4(M781_MODEL *model, u32 attr);
u32 fn_1_1F32C(M781_MODEL *model);
void fn_1_1F360(M781_MODEL *model, M781_XFORMOBJ *obj);
void fn_1_1F3DC(M781_MODEL *model, HuVecF *pos);
void fn_1_1F424(M781_MODEL *model, HuVecF *pos);
void fn_1_1F46C(M781_MODEL *model, HuVecF *rot);
void fn_1_1F4B4(M781_MODEL *model, HuVecF *rot);
void fn_1_1F4FC(M781_MODEL *model, float rotY);
float fn_1_1F54C(M781_MODEL *model);
void fn_1_1F588(M781_MODEL *model, HuVecF *scale);
void fn_1_1F5D0(M781_MODEL *model, float scale);
void fn_1_1F618(M781_MODEL *model, float tpLvl);
void fn_1_1F650(M781_MODEL *model, s16 layer);
void fn_1_1F688(M781_MODEL *model, u16 camBit);
u8 fn_1_1F6C0(M781_MODEL *model, u16 camBit);
s16 fn_1_1F70C(M781_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1F774(M781_MODEL *model, u8 dynamic);
void fn_1_1F7B8(M781_MODEL *model, HuVecF *amb);
void fn_1_1F7FC(M781_MODEL *model, void *hookData);
MtxPtr fn_1_1F81C(M781_MODEL *model);
void fn_1_1F83C(M781_MODEL *model, Mtx mtx);
void fn_1_1F8A4(M781_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1F8E8(M781_MODEL *model, char *objName);
void fn_1_1F934(M781_MODEL *model, M781_VECTOR *out);
void fn_1_1F9E0(M781_MODEL *model, M781_VECTOR *out, char *exclude);
M781_VECTOR *fn_1_1FA78(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_1FB0C(M781_VECTOR *vec, s16 del);
void fn_1_1FB98(M781_MODEL *model, M781_VECTOR *out, M781_VECTOR *exclude);
void fn_1_1FD14(M781_MODEL *model);
void fn_1_1FD44(M781_MODEL *model, char *objName);
void fn_1_1FDA8(M781_MODEL *model, char *objName);
void fn_1_1FE0C(M781_MODEL *model);
void fn_1_1FE3C(M781_MODEL *model);
void fn_1_1FE6C(M781_MODEL *model, char *objName);
void fn_1_1FEA4(M781_MODEL *model);
void fn_1_1FED4(M781_MODEL *model, char *objName);
void fn_1_1FF38(M781_MODEL *model, char *objName);
void fn_1_1FF98(M781_MODEL *model, char *objName);
void fn_1_1FFF8(M781_MODEL *model, char *objName);
void fn_1_2008C(M781_MODEL *model, char *objName);
HuVecF *fn_1_20120(M781_MODEL *model, char *objName, HuVecF *pos);
void fn_1_20170(M781_MODEL *model, float time);
void fn_1_201A8(M781_MODEL *model, float time);
void fn_1_201E0(M781_MODEL *model, float time);
void fn_1_20218(M781_MODEL *model, float start, float end);
float fn_1_20290(M781_MODEL *model);
float fn_1_20314(M781_MODEL *model);
float fn_1_20348(M781_MODEL *model);
float fn_1_2037C(M781_MODEL *model);
float fn_1_203B0(M781_MODEL *model);
float fn_1_203E4(M781_MODEL *model);
void fn_1_20418(M781_MODEL *model, float speed, u8 perSecond);
void fn_1_20520(M781_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_205C0(M781_MODEL *model);
u8 fn_1_20628(M781_MODEL *model);
u8 fn_1_20750(M781_MODEL *model);
void fn_1_20794(M781_MODEL *model);
void fn_1_207C4(M781_MODEL *model);
void fn_1_207F4(M781_MODEL *model, char *objName, u32 attr);
void fn_1_20834(M781_MODEL *model, char *objName, s16 hookId);
void fn_1_20874(M781_MODEL *model);
void fn_1_208A4(M781_MODEL *model, char *objName, s16 id);
void fn_1_208F8(void);
void fn_1_2090C(void);
void fn_1_209B0(M781_MT *mt, u32 seed);
void fn_1_20A24(M781_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_20BE8(M781_MT *mt);
s32 fn_1_20D74(M781_MT *mt);
float fn_1_20F0C(M781_MT *mt);
float fn_1_210D0(M781_MT *mt);
float fn_1_21294(M781_MT *mt);
double fn_1_21468(M781_MT *mt);
float fn_1_217E0(M781_MT *mt);
M781_PLAYER *fn_1_21A90(M781_PLAYER *player, s32 playerNo, s32 type);
M781_PLAYER *fn_1_21AF8(M781_PLAYER *player, s16 del);
void fn_1_21B50(M781_PLAYER *player, s32 playerNo);
s32 fn_1_21B58(M781_PLAYER *player);
s16 fn_1_21BC0(M781_PLAYER *player);
s16 fn_1_21BDC(M781_PLAYER *player);
u8 fn_1_21BF8(M781_PLAYER *player);
s16 fn_1_21C24(M781_PLAYER *player);
void fn_1_21C40(M781_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_21D10(void);
M781_VECTOR *fn_1_21EC8(M781_VECTOR *vec, s16 del);
M781_VECTOR *fn_1_21F5C(M781_VECTOR *vec, s16 del);
u16 fn_1_21FE8(M781_PLAYER *player);
u16 fn_1_22098(M781_PLAYER *player);
u16 fn_1_22148(M781_PLAYER *player);
float fn_1_221F8(M781_PLAYER *player);
float fn_1_222C0(M781_PLAYER *player);
float fn_1_22388(M781_PLAYER *player);
float fn_1_22450(M781_PLAYER *player);
float fn_1_22518(M781_PLAYER *player);
float fn_1_225E0(M781_PLAYER *player);
u8 fn_1_226A8(M781_PLAYER *player);
u8 fn_1_22754(M781_PLAYER *player);
u8 fn_1_22800(M781_PLAYER *player);
u16 fn_1_228AC(M781_PLAYER *player);
u16 fn_1_22958(M781_PLAYER *player);
float fn_1_22A04(M781_PLAYER *player);
void fn_1_22A54(u8 on);
M781_VECTOR *fn_1_22A64(M781_VECTOR *vec, s16 del);
void fn_1_22AE8(M781_VECTOR *vec, u32 num, u16 *value);
void fn_1_22BE4(M781_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_22F94(u32 seed);
s32 fn_1_22FC4(void);
s32 fn_1_22FEC(s32 max);
float fn_1_23048(void);
float fn_1_23070(float max);
float fn_1_230A8(float min, float max);
void fn_1_230F8(void);
HuVecF *fn_1_23B68(HuVecF *dir, HuVecF *up);
float fn_1_23C04(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_23CA8(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M781_SHADOW *fn_1_23F14(M781_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M781_SHADOW *fn_1_2412C(M781_SHADOW *shadow, s16 del);
void fn_1_241C0(M781_SHADOW *shadow);
void fn_1_241D4(M781_SHADOW *shadow);
void fn_1_241E8(M781_SHADOW *shadow, u8 half);
void fn_1_24244(M781_SHADOW *shadow, GXColor *col);
void fn_1_242D4(M781_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_24368(M781_SHADOW *shadow, float lvl);
void fn_1_243A4(M781_SHADOW *shadow, HuVecF *dir);
void fn_1_243D8(M781_SHADOW *shadow, M781_VECTOR *src, u16 mask);
void fn_1_24578(M781_SHADOW *shadow, u32 point, u16 mask);
void fn_1_24628(M781_SHADOW *shadow, u32 id, u16 mask);
void fn_1_246E0(M781_SHADOW *shadow, M781_VECTOR *ids, u16 mask);
void fn_1_2478C(M781_SHADOW *shadow, u32 id, u16 mask);
void fn_1_24850(M781_SHADOW *shadow, M781_VECTOR *ids, u16 mask);
void fn_1_249F0(M781_SHADOW *shadow);
void fn_1_24DCC(void *unused);
M781_VECTOR *fn_1_24DD0(M781_VECTOR *vec);
M781_VECTOR *fn_1_24E94(M781_VECTOR *vec);
void fn_1_24F50(M781_VECTOR *vec, u32 *pos, M781_ITER *first, M781_ITER *last, u8 *tag);
void fn_1_25448(M781_VECTOR *vec, u32 *pos, M781_ITER *first, M781_ITER *last, u8 *tag);
M781_VECTOR *fn_1_25940(M781_VECTOR *vec, M781_VECTOR *src);
void fn_1_259BC(M781_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
void fn_1_1E99C(M781_QUAT *q, HuVecF *from, HuVecF *to);
void fn_1_219B0(M781_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c);
void fn_1_21A34(M781_PLANE *plane, HuVecF *normal, HuVecF *point);

#endif

s32 fn_1_10E5C(void *ptmf);
s32 fn_1_10E8C(void *a, void *b);
