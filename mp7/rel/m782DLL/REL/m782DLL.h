#ifndef M782DLL_H
#define M782DLL_H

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

/* 3D sound: screen layout per camera (lbl_1_data_408) and distance volume (lbl_1_data_4C8). */
typedef struct M782_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M782_PANINFO;

typedef struct M782_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M782_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M782_FILE_s {
    u8 data[0x50];
} M782_FILE;
extern M782_FILE __files[];
#define M782_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M782_TREENODE_s {
    struct M782_TREENODE_s *left; /* 0x00 */
    struct M782_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M782_TREENODE;

typedef struct M782_TREE_s {
    u32 size; /* 0x00 */
    M782_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M782_TREENODE *leftmost; /* 0x0C */
} M782_TREE;

typedef struct M782_TREEPAIR_s {
    u32 key;
    void *value;
} M782_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M782_MEMBLOCK_s {
    struct M782_MEMBLOCK_s *next; /* 0x00 */
    struct M782_MEMBLOCK_s *prev; /* 0x04 */
    struct M782_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M782_MEMBLOCK;

typedef struct M782_MEMMAN_s {
    M782_MEMBLOCK *freeList; /* 0x00 */
    M782_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M782_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M782_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M782_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M782_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M782_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M782_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M782_FITVIEW;

typedef struct M782_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M782_FITTARGET;

typedef struct M782_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M782_VECTOR pts; /* 0x34: HuVecF */
    M782_VECTOR rad; /* 0x40: float */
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
} M782_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M782_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M782_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M782_SET_s {
    u32 size; /* 0x00 */
    M782_TREENODE *root; /* 0x04: the header node's left */
    M782_TREENODE *leftmost; /* 0x08 */
} M782_SET;

typedef struct M782_CHNODE_s {
    struct M782_CHNODE_s *left; /* 0x00 */
    struct M782_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M782_SET set; /* 0x10 */
} M782_CHNODE;

typedef struct M782_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M782_EVMSG;

typedef struct M782_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M782_EVENT;

typedef struct M782_EVQUEUE_s {
    M782_VECTOR events; /* 0x00: M782_EVENT */
    u8 comp; /* 0x0C */
} M782_EVQUEUE;

typedef struct M782_BROADCASTER_s {
    M782_TREE channels; /* 0x00 */
    M782_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M782_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M782_EVRECV_s {
    void **vtbl;
} M782_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M782_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M782_EVHANDLER;

typedef struct M782_EVDISPATCH_s {
    M782_EVRECV base; /* 0x00 */
    M782_TREE *handlers; /* 0x04 */
} M782_EVDISPATCH;

typedef struct M782_EVFUNC_s {
    u8 (*func)(M782_EVRECV *recv, M782_EVMSG *msg);
    M782_EVMSG *msg;
} M782_EVFUNC;

typedef struct M782_INSRESULT_s {
    void *node;
    u8 inserted;
} M782_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M782_CHPAIR_s {
    s32 ch;
    M782_SET set;
} M782_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M782_DEBUGCAM_s {
    M782_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M782_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M782_LINKNODE_s {
    struct M782_LINKNODE_s *prev; /* 0x00 */
    struct M782_LINKNODE_s *next; /* 0x04 */
} M782_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M782_LISTENER_s {
    M782_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M782_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M782_GOBJMAN_s {
    M782_TREE lists; /* 0x00: map<s32, M782_LINKNODE *> */
    M782_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M782_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M782_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M782_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M782_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M782_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M782_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M782_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M782_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M782_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M782_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M782_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M782_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M782_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M782_OSTHREAD os; /* 0x008 */
    M782_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M782_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M782_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M782_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M782_MODEL_s {
    s16 id; /* 0x00 */
} M782_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M782_HOOKOBJ_s {
    M782_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M782_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's fn_1_1CF64 applies it to a model). */
typedef struct M782_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M782_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M782_CAMMOTION_s {
    M782_MODEL model; /* 0x00 */
    M782_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M782_CAMMOTION;

typedef struct M782_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M782_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M782_CHARMODEL_s {
    M782_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M782_VECTOR motions; /* 0x08: M782_CHARMOT */
} M782_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M782_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M782_CHARMODEL chr; /* 0x04 */
} M782_PLAYER;

typedef struct M782_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M782_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M782_DTORLINK_s {
    struct M782_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M782_DTORLINK;



void fn_1_223C4(void);
s32 fn_1_223C8(void);
M782_THREAD *fn_1_223EC(M782_THREAD *th, u32 stackSize);
M782_THREAD *fn_1_22468(M782_THREAD *th, s16 del);
u8 fn_1_224CC(M782_THREAD *th);
s32 fn_1_22514(M782_THREAD *th, s32 value);
s32 fn_1_22598(M782_THREAD *th, s32 value);
void *fn_1_225F8(void *arg);
M782_OSTHREAD *fn_1_22654(M782_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M782_OSTHREAD *fn_1_226DC(M782_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_22758(M782_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M782_OSTHREAD *fn_1_2281C(M782_OSTHREAD *th, s16 del);
u32 fn_1_22934(M782_OSTHREAD *th);
BOOL fn_1_229D4(u32 *stack, s32 mode);
void fn_1_22A48(u32 *stack, u32 words);
M782_TIMER *fn_1_22A94(M782_TIMER *timer, s32 type);
M782_TIMER *fn_1_22B2C(M782_TIMER *timer, s16 del);
void fn_1_22B80(M782_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_22BC8(M782_TIMER *timer);
void fn_1_22BF8(M782_TIMER *timer, float x, float y);
void fn_1_22C38(M782_TIMER *timer, s32 x, s32 y);
void fn_1_22CE8(M782_TIMER *timer, float *x, float *y);
void fn_1_22D28(M782_TIMER *timer, s32 offType);
void fn_1_22DAC(M782_TIMER *timer);
void fn_1_22DDC(M782_TIMER *timer);
void fn_1_22E08(M782_TIMER *timer);
void fn_1_22E38(M782_TIMER *timer);
u8 fn_1_22E74(M782_TIMER *timer);
void fn_1_22EB4(M782_TIMER *timer, s32 recordTime);
void fn_1_22F00(M782_TIMER *timer, u8 r, u8 g, u8 b);
HU3D_CAMERA *fn_1_9AC4(u16 mask);
M782_PANINFO *fn_1_9B28(u16 mask);
float fn_1_9B8C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M782_PANINFO *info);
s32 fn_1_9CE0(float dist);
s16 fn_1_9DD4(HuVecF *screen, M782_PANINFO *info);
s32 fn_1_9EC4(s32 seNo);
void fn_1_9EEC(s32 seNo);
void fn_1_9F14(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_9F40(void);
void fn_1_9F44(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_9FA4(s32 layout);
s32 fn_1_A3CC(u16 camMask, HuVecF *pos);
s16 fn_1_A550(u16 mask, HuVecF *pos);
void fn_1_A7E8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_ABC8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_AE88(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_B150(u16 mask, s32 seId, HuVecF *pos);
void fn_1_B548(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_B948(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_BC18(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_BED8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C078(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_C210(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_C65C(s32 seNo, s16 pitch);
void fn_1_C694(u16 mask);
void fn_1_C7B8(u16 mask, float aspect);
float fn_1_C884(float *x0, float *x1, float y0, float y1);
void fn_1_C998(float *a, float *b, float max, float min);
void fn_1_CB34(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_D2B8(s32 layout);
void fn_1_D3B8(BOOL on);
void fn_1_D3F4(BOOL on);
void fn_1_D430(u16 mask);
void fn_1_D450(u16 mask);
void fn_1_D474(float aspect);
float fn_1_D484(float h, float w);
void fn_1_D4AC(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_D588(s32 overlap);
s32 fn_1_D598(void);
void fn_1_D5A8(s32 x);
void fn_1_D5EC(s32 y);
void fn_1_D630(s32 x, s32 y);
void fn_1_D668(s32 *xs, s32 nx);
void fn_1_D6B0(s32 *ys, s32 ny);
void fn_1_D6F8(s32 *xs, s32 *ys, s32 nx, s32 ny);
M782_TREE *fn_1_D8C4(void);
M782_TREE *fn_1_D944(M782_TREE *tree, s16 del);
void fn_1_D9C8(void);
ANIMDATA *fn_1_DA64(u32 dataNum);
M782_TREE *fn_1_DB24(void);
void fn_1_DBA4(void);
void fn_1_DC40(u32 *dataNum, s32 num);
ANIMDATA *fn_1_DD30(u32 dataNum);
void fn_1_DE0C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M782_TREE *fn_1_DF54(M782_TREE *tree, s16 del);
M782_TREEPAIR *fn_1_DFD0(M782_TREE *tree, u32 *key);
void fn_1_E0F8(M782_TREENODE **result, M782_TREE *tree, u32 *key);
void fn_1_E204(M782_TREE *tree, M782_TREENODE *node);
void *fn_1_E664(M782_TREE *tree);
void *fn_1_E66C(M782_TREE *tree);
M782_TREE *fn_1_E670(M782_TREE *tree, u8 *comp, u8 *alloc);
M782_TREENODE *fn_1_E6B0(M782_TREE *tree, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair);
void fn_1_E818(M782_TREENODE *x, M782_TREENODE *root);
void fn_1_EC58(M782_TREENODE *x, M782_TREENODE **root);
void fn_1_ED20(M782_TREENODE *x, M782_TREENODE **root);
M782_TREE *fn_1_EDE8(M782_TREE *tree, s16 del);
void fn_1_EE44(void *alloc);
void fn_1_EE48(M782_TREE *tree);
void fn_1_EE4C(void *alloc, M782_TREENODE *node, s32 num);
void fn_1_EE74(void *alloc, void *pair);
void *fn_1_EE78(s32 size);
void fn_1_EEFC(void);
void *fn_1_F110(u32 size);
void *fn_1_F190(u32 size);
void fn_1_F210(void *ptr);
void fn_1_F274(void *ptr);
void *fn_1_F2D8(M782_MEMMAN *man, M782_MEMBLOCK *block, s32 size);
M782_MEMMAN *fn_1_F36C(void *buf, s32 size);
void fn_1_F3BC(M782_MEMMAN *man, void *ptr);
void fn_1_F4A0(M782_MEMMAN *man, M782_MEMBLOCK *block);
void fn_1_F4E4(M782_MEMMAN *man, void *start, s32 size);
void *fn_1_F55C(M782_MEMMAN *man, u32 size);
M782_MEMBLOCK *fn_1_F5C4(M782_MEMMAN *man, u32 size);
void fn_1_F61C(M782_CAMERA *cam, float pitch, float yaw);
void fn_1_F6E0(M782_CAMERA *cam, float pitch);
void fn_1_F938(M782_CAMERA *cam, float roll);
void fn_1_F9A4(M782_CAMERA *cam);
void fn_1_FA00(M782_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_FAA8(M782_CAMERA *cam, Mtx out);
void fn_1_FAFC(M782_CAMERA *cam, HuVecF *ofs);
void fn_1_FB64(M782_CAMERA *cam, HuVecF *ofs);
void fn_1_FBB8(M782_CAMERA *cam);
void fn_1_FC4C(M782_CAMERA *cam, HuVecF *pos);
void fn_1_FCB8(M782_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_FD70(M782_CAMERA *cam, u16 bit);
void fn_1_FDB0(M782_CAMERA *cam, u16 bit);
void fn_1_FDF0(M782_CAMERA *cam);
float fn_1_FE28(M782_CAMERA *cam, M782_FITVIEW *view, M782_VECTOR *targets);
M782_CAMFIT *fn_1_FEF4(M782_CAMFIT *fit, s16 del);
M782_VECTOR *fn_1_FFC0(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_10054(M782_VECTOR *vec, s16 del);
float fn_1_100E0(M782_CAMERA *cam, M782_FITVIEW *view, M782_FITTARGET *target);
M782_VECTOR *fn_1_1021C(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_102B0(M782_VECTOR *vec, s16 del);
void fn_1_1033C(M782_CAMFIT *fit, M782_CAMERA *cam, M782_FITVIEW *view, M782_VECTOR *targets);
s32 fn_1_103CC(M782_CAMFIT *fit, M782_CAMERA *cam, M782_VECTOR *targets);
void fn_1_10594(M782_CAMFIT *fit, M782_FITVIEW *view);
void fn_1_10734(M782_CAMFIT *fit);
void fn_1_10A0C(M782_CAMFIT *fit);
void fn_1_10AE0(M782_CAMFIT *fit, M782_FITVIEW *view);
void fn_1_10DF0(M782_CAMFIT *fit, M782_CAMERA *cam);
void fn_1_10EB8(M782_FITVIEW *view);
void fn_1_10F4C(M782_FITVIEW *view, u16 bit);
void fn_1_10FC4(M782_FITVIEW *view, u16 bit);
M782_VECTOR *fn_1_1101C(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_1107C(M782_VECTOR *vec, s16 del);
void fn_1_110D4(M782_VECTOR *vec, s32 num, void *value);
void fn_1_111CC(M782_VECTOR *vec, u32 num);
void fn_1_11300(M782_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_118F4(M782_VECTOR *vec, u32 num);
void fn_1_11B18(M782_VECTOR *vec);
void *fn_1_11B74(M782_VECTOR *vec, s16 del);
M782_CHARMODEL *fn_1_11C18(M782_CHARMODEL *chr, s32 charNo, s32 type);
M782_VECTOR *fn_1_11CA4(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_11D04(M782_VECTOR *vec, s16 del);
M782_CHARMODEL *fn_1_11D5C(M782_CHARMODEL *chr);
M782_CHARMODEL *fn_1_11DB4(M782_CHARMODEL *chr, s16 del);
void fn_1_11EC8(M782_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_11F0C(M782_CHARMODEL *chr, u32 dataNum);
void fn_1_11F9C(M782_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_12054(M782_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_12124(M782_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_12214(M782_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_12250(M782_CHARMODEL *chr, float time);
float fn_1_1228C(M782_CHARMODEL *chr);
float fn_1_122F8(M782_CHARMODEL *chr);
u8 fn_1_1232C(M782_CHARMODEL *chr);
u32 fn_1_12370(M782_CHARMODEL *chr);
void fn_1_123AC(M782_CHARMODEL *chr, u32 dataNum);
void fn_1_12400(M782_CHARMODEL *chr);
void fn_1_12448(M782_CHARMODEL *chr);
u8 fn_1_12490(M782_CHARMOT *entry, u32 dataNum);
s16 fn_1_124A4(M782_CHARMODEL *chr, u32 dataNum);
void fn_1_12638(M782_CHARMOT *begin, M782_CHARMOT *end, M782_CHARMOTFUNC *func);
void fn_1_126B0(M782_VECTOR *vec, M782_CHARMOT *pos, s32 num, M782_CHARMOT *value);
void *fn_1_12CE8(M782_VECTOR *vec, s16 del);
void fn_1_12D74(M782_VECTOR *vec);
void fn_1_12DD0(void);
void fn_1_12DD4(void);
M782_DEBUGCAM *fn_1_12DD8(M782_DEBUGCAM *dbg);
void fn_1_12E3C(M782_DEBUGCAM *dbg, s32 a, s32 b);
M782_CAMERA *fn_1_12E40(M782_CAMERA *dst, M782_CAMERA *src);
M782_BROADCASTER *fn_1_12EA0(M782_BROADCASTER *bc);
M782_EVQUEUE *fn_1_12F58(M782_EVQUEUE *queue, s16 del);
M782_EVQUEUE *fn_1_12FC0(M782_EVQUEUE *queue, s16 del);
M782_VECTOR *fn_1_13020(M782_VECTOR *vec, s16 del);
M782_TREE *fn_1_13078(M782_TREE *map, s16 del);
M782_BROADCASTER *fn_1_130FC(M782_BROADCASTER *bc, s16 del);
void fn_1_131C8(M782_TREE *map, s32 ch, void *value);
M782_CHPAIR *fn_1_13374(M782_CHPAIR *pair, s16 del);
M782_CHPAIR *fn_1_13408(M782_CHPAIR *pair, s16 del);
void fn_1_1349C(M782_TREE *map, void *value);
void *fn_1_1352C(void *owner);
void *fn_1_13600(void *owner, s16 del);
void fn_1_13704(void);
void fn_1_137D4(M782_BROADCASTER *bc, M782_EVMSG *msg);
u8 fn_1_1399C(M782_EVRECV *recv, M782_EVMSG *msg);
void fn_1_139DC(M782_EVMSG *msg, float delay);
M782_EVRECV *fn_1_13C58(M782_EVRECV *recv);
M782_EVRECV *fn_1_13C74(M782_EVRECV *recv, s16 del);
void fn_1_13D60(M782_EVRECV *recv, s32 ch);
void fn_1_13DB4(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_14078(s32 ch, s32 p1, float delay);
M782_TREE *fn_1_14330(M782_TREE *map, s16 del);
M782_SET *fn_1_143AC(M782_SET *set, s16 del);
u8 fn_1_14428(M782_SET *set, void **value);
void fn_1_144C4(M782_CHNODE **result, M782_TREE *map, s32 *ch);
void fn_1_145D0(M782_TREENODE **it);
void fn_1_14688(M782_TREE *map, M782_CHNODE *node);
void *fn_1_14E50(void *tree);
void *fn_1_14E58(void *tree);
void *fn_1_14E5C(void *tree);
void *fn_1_14E64(void *tree);
void fn_1_14E68(M782_INSRESULT *result, M782_TREE *map, void *pair);
void *fn_1_14FBC(M782_TREE *map, u8 *comp, u8 *alloc);
void fn_1_14FFC(M782_SET *set, M782_TREENODE *node);
void fn_1_1545C(M782_INSRESULT *result, M782_SET *set, void **value);
M782_SET *fn_1_15598(M782_SET *dst, M782_SET *src);
void *fn_1_1569C(M782_SET *set, u8 *comp, u8 *alloc);
void fn_1_156DC(M782_TREENODE **result, M782_SET *set, void **value);
M782_CHNODE *fn_1_157C4(M782_TREE *map, M782_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M782_TREENODE *fn_1_15904(M782_SET *set, M782_TREENODE *parent, u8 left, u8 leftmost, void **value);
M782_TREENODE *fn_1_15A50(M782_SET *set, M782_TREENODE *src);
void fn_1_16140(u32 *parentColor, u8 red);
void fn_1_1616C(M782_TREENODE *node, u8 red);
u8 fn_1_16198(M782_TREENODE *node);
void fn_1_161C8(u32 *parentColor, M782_TREENODE *parent);
void fn_1_161DC(M782_SET *set, M782_TREENODE **it);
void fn_1_16318(M782_TREENODE *z, M782_TREENODE *root);
void *fn_1_170F8(void *pair, s32 ch, M782_SET *set);
M782_SET *fn_1_17150(M782_SET *set, s16 del);
void *fn_1_171D4(void *owner, s16 del);
float fn_1_17230(float frames);
void fn_1_17248(void *alloc);
void fn_1_1724C(void *alloc);
void fn_1_17250(void *alloc);
void fn_1_17254(void *alloc);
void fn_1_17258(void *alloc);
void fn_1_1725C(void *alloc, void *ptr);
void fn_1_17284(void *alloc);
void fn_1_17288(void *alloc, void *ptr);
void fn_1_172B0(void *alloc, void *pair);
void fn_1_172DC(void *alloc, M782_CHPAIR *dst, M782_CHPAIR *src);
void *fn_1_17330(M782_CHPAIR *dst, M782_CHPAIR *src);
M782_SET *fn_1_1737C(M782_SET *dst, M782_SET *src);
void fn_1_173B8(void *alloc, u32 *ptr, u32 *value);
void *fn_1_173EC(void *alloc, u32 num);
void *fn_1_17450(M782_VECTOR *vec, s16 del);
void fn_1_174DC(M782_VECTOR *vec);
void fn_1_17538(M782_VECTOR *vec, M782_EVENT *first, M782_EVENT *last, u8 *alloc);
void fn_1_176B8(M782_VECTOR *vec, M782_EVENT *pos, s32 num, M782_EVENT *value);
void fn_1_17DBC(M782_EVQUEUE *queue);
void fn_1_17E40(M782_EVQUEUE *queue, M782_EVENT *event);
M782_EVQUEUE *fn_1_17ED4(M782_EVQUEUE *queue, u8 *comp, M782_VECTOR *src);
void fn_1_17FB8(M782_EVENT *first, M782_EVENT *last, u8 *comp);
void fn_1_180E0(M782_EVENT *first, M782_EVENT *last, u8 *comp);
void fn_1_18204(M782_EVENT *first, M782_EVENT *last, u8 *comp);
void fn_1_1838C(M782_EVENT *first, s32 len, s32 hole, M782_EVENT *value, u8 *comp);
void *fn_1_18478(void *a, void *b);
void fn_1_18480(char *msg);
M782_EVDISPATCH *fn_1_184BC(M782_EVDISPATCH *disp, s32 ch);
M782_EVDISPATCH *fn_1_18550(M782_EVDISPATCH *disp, s16 del);
void fn_1_18690(M782_EVDISPATCH *disp, M782_EVHANDLER *handler, s32 key);
void fn_1_186F8(M782_EVDISPATCH *disp, M782_EVMSG *msg);
M782_TREE **fn_1_187A0(M782_TREE **owner, s16 del);
M782_TREE *fn_1_18840(M782_TREE *tree, s16 del);
void fn_1_188C4(void *alloc, M782_TREENODE *node);
void fn_1_188EC(void *alloc, M782_TREEPAIR *pair);
M782_TREE *fn_1_188F0(M782_TREE *tree, s16 del);
M782_TREENODE **fn_1_1896C(M782_TREENODE **result, M782_TREE *tree, s32 *key);
M782_TREENODE **fn_1_18A04(M782_TREENODE **result, M782_TREE *tree, s32 *key);
void fn_1_18A9C(M782_TREE *tree, M782_TREENODE *node);
void *fn_1_18EFC(M782_TREE *tree);
void *fn_1_18F04(M782_TREE *tree);
M782_TREENODE **fn_1_18F08(M782_TREENODE **result, M782_TREE *tree, M782_TREEPAIR *pair);
M782_TREE *fn_1_18FDC(M782_TREE *tree, u8 *comp, u8 *alloc);
M782_TREENODE *fn_1_1901C(M782_TREE *tree, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair);
void fn_1_19184(void *alloc);
void fn_1_19188(void *alloc);
M782_LISTENER *fn_1_1918C(M782_LISTENER *obj, s32 eventId);
M782_LISTENER *fn_1_19210(M782_LISTENER *obj, s16 del);
M782_LISTENER *fn_1_19268(M782_LISTENER *obj, s16 del);
M782_GOBJMAN *fn_1_192D4(M782_GOBJMAN *man);
M782_TREE *fn_1_19360(M782_TREE *map, s16 del);
M782_GOBJMAN *fn_1_193E4(M782_GOBJMAN *man, s16 del);
void fn_1_19610(M782_GOBJMAN *man, M782_LISTENER *obj);
void fn_1_196F8(M782_LINKNODE *node);
void fn_1_1972C(M782_GOBJMAN *man, M782_TREEPAIR *pair);
void fn_1_19898(void);
void fn_1_19A48(s32 id, void (*func)(void));
void fn_1_19B50(s32 id, void (*func)(void));
M782_LINKNODE *fn_1_19C58(s32 id);
s32 fn_1_19CE4(s32 id);
void fn_1_19DD8(s32 id, M782_VECTOR *out);
M782_TREE *fn_1_19F08(M782_TREE *map, s16 del);
M782_TREE *fn_1_19F84(M782_TREE *map, s16 del);
M782_TREE *fn_1_1A008(M782_TREE *map, s16 del);
void fn_1_1A084(M782_TREENODE **result, M782_TREE *map, s32 *key);
M782_TREEPAIR *fn_1_1A190(M782_TREE *map, s32 *key);
u8 fn_1_1A2B8(M782_TREE *map, s32 *key);
void fn_1_1A3FC(M782_TREENODE **result, M782_TREE *map, s32 *key);
void fn_1_1A508(M782_TREE *map, M782_TREENODE *node);
void *fn_1_1A968(void *tree);
void *fn_1_1A970(void *tree);
void fn_1_1A974(M782_INSRESULT *result, M782_TREE *map, M782_TREEPAIR *pair);
void fn_1_1AAC8(M782_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1AB08(M782_TREE *map, M782_TREENODE *node);
void *fn_1_1AF68(void *tree);
void *fn_1_1AF70(void *tree);
void fn_1_1AF74(M782_INSRESULT *result, M782_TREE *map, M782_TREEPAIR *pair);
void fn_1_1B0C8(M782_TREE *map, u8 *comp, u8 *alloc);
M782_TREENODE *fn_1_1B108(M782_TREE *map, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair);
M782_TREENODE *fn_1_1B270(M782_TREE *map, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair);
void fn_1_1B3D8(M782_TREE *map, M782_TREENODE **it);
void *fn_1_1B514(void *obj, s16 del);
void fn_1_1B570(M782_LINKNODE *list, void (*func)(M782_LINKNODE *));
M782_LINKNODE *fn_1_1B660(M782_LINKNODE *node, s16 del);
void fn_1_1B6B8(void *alloc);
void fn_1_1B6BC(void *alloc);
void fn_1_1B6C0(void *alloc);
void fn_1_1B6C4(void *alloc);
void fn_1_1B6C8(void *alloc, void *ptr);
void fn_1_1B6F0(void *alloc);
void fn_1_1B6F4(void *alloc, void *ptr);
void fn_1_1B71C(void *alloc);
void fn_1_1B720(M782_LINKNODE *node);
M782_LINKNODE *fn_1_1B72C(M782_LINKNODE *node, s16 del);
void fn_1_1B790(M782_LINKNODE *node);
void fn_1_1B7B4(M782_LINKNODE *node, M782_LINKNODE *head);
void fn_1_1B7E4(M782_LINKNODE *node, M782_LINKNODE *head);
void fn_1_1B814(M782_LINKNODE *src, M782_LINKNODE *dst);
void fn_1_1B89C(M782_LINKNODE *list, u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *));
M782_LINKNODE *fn_1_1B954(u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *), M782_LINKNODE *list);
M782_LINKNODE *fn_1_1BFFC(M782_LINKNODE **list);
M782_LINKNODE *fn_1_1C050(u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *), M782_LINKNODE *a, M782_LINKNODE *b);
M782_MGCORE *fn_1_1C0FC(M782_MGCORE *core);
M782_MGCORE *fn_1_1C180(M782_MGCORE *core, s16 del);
void fn_1_1C288(M782_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1C30C(M782_MGCORE *core);
void fn_1_1C374(void);
void fn_1_1C388(OMOBJ *obj);
u8 fn_1_1C42C(M782_MGCORE *core);
void fn_1_1C498(OMOBJ *obj);
void fn_1_1C594(s32 player);
BOOL fn_1_1C608(s32 player);
void fn_1_1C67C(void);
void fn_1_1C6DC(void);
BOOL fn_1_1C73C(void);
void fn_1_1C7B8(void);
void fn_1_1C998(s32 mes);
void fn_1_1CA18(void);
void fn_1_1CA44(void);
void fn_1_1CA70(void);
void fn_1_1CA94(void);
void fn_1_1CA98(M782_THREAD *thread);
void fn_1_1CAF8(M782_THREAD *thread);
void *fn_1_1CB58(void *obj, s16 del);
void fn_1_1CBB4(void);
void fn_1_1CC34(M782_MGCORE *core);
void fn_1_1CC38(M782_MODEL *model);
M782_MODEL *fn_1_1CCB4(M782_MODEL *model, void *data);
M782_MODEL *fn_1_1CD50(M782_MODEL *model, u32 dataNum);
void fn_1_1CD94(M782_MODEL *model, u32 dataNum);
M782_MODEL *fn_1_1CE34(M782_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1CED0(s32 type);
M782_MODEL *fn_1_1CF3C(M782_MODEL *model, s32 charNo, s32 type);
M782_MODEL *fn_1_1D050(M782_MODEL *model, M782_MODEL *src);
M782_MODEL *fn_1_1D100(M782_MODEL *model, M782_MODEL *src);
void fn_1_1D1B4(M782_MODEL *model, s16 id);
void fn_1_1D1FC(M782_MODEL *model, u32 attr);
void fn_1_1D234(M782_MODEL *model, u32 attr);
u32 fn_1_1D26C(M782_MODEL *model);
void fn_1_1D2A0(M782_MODEL *model, M782_XFORMOBJ *obj);
void fn_1_1D31C(M782_MODEL *model, HuVecF *pos);
void fn_1_1D364(M782_MODEL *model, HuVecF *pos);
void fn_1_1D3AC(M782_MODEL *model, HuVecF *rot);
void fn_1_1D3F4(M782_MODEL *model, HuVecF *rot);
void fn_1_1D43C(M782_MODEL *model, float rotY);
float fn_1_1D48C(M782_MODEL *model);
void fn_1_1D4C8(M782_MODEL *model, HuVecF *scale);
void fn_1_1D510(M782_MODEL *model, float scale);
void fn_1_1D558(M782_MODEL *model, float tpLvl);
void fn_1_1D590(M782_MODEL *model, s16 layer);
void fn_1_1D5C8(M782_MODEL *model, u16 camBit);
u8 fn_1_1D600(M782_MODEL *model, u16 camBit);
s16 fn_1_1D64C(M782_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1D6B4(M782_MODEL *model, u8 dynamic);
void fn_1_1D6F8(M782_MODEL *model, HuVecF *amb);
void fn_1_1D73C(M782_MODEL *model, void *hookData);
MtxPtr fn_1_1D75C(M782_MODEL *model);
void fn_1_1D77C(M782_MODEL *model, Mtx mtx);
void fn_1_1D7E4(M782_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1D828(M782_MODEL *model, char *objName);
void fn_1_1D874(M782_MODEL *model, M782_VECTOR *out);
void fn_1_1D920(M782_MODEL *model, M782_VECTOR *out, char *exclude);
M782_VECTOR *fn_1_1D9B8(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_1DA4C(M782_VECTOR *vec, s16 del);
void fn_1_1DAD8(M782_MODEL *model, M782_VECTOR *out, M782_VECTOR *exclude);
void fn_1_1DC54(M782_MODEL *model);
void fn_1_1DC84(M782_MODEL *model, char *objName);
void fn_1_1DCE8(M782_MODEL *model, char *objName);
void fn_1_1DD4C(M782_MODEL *model);
void fn_1_1DD7C(M782_MODEL *model);
void fn_1_1DDAC(M782_MODEL *model, char *objName);
void fn_1_1DDE4(M782_MODEL *model);
void fn_1_1DE14(M782_MODEL *model, char *objName);
void fn_1_1DE78(M782_MODEL *model, char *objName);
void fn_1_1DED8(M782_MODEL *model, char *objName);
void fn_1_1DF38(M782_MODEL *model, char *objName);
void fn_1_1DFCC(M782_MODEL *model, char *objName);
void fn_1_1E060(M782_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1E0B0(M782_MODEL *model, float time);
void fn_1_1E0E8(M782_MODEL *model, float time);
void fn_1_1E120(M782_MODEL *model, float time);
void fn_1_1E158(M782_MODEL *model, float start, float end);
float fn_1_1E1D0(M782_MODEL *model);
float fn_1_1E254(M782_MODEL *model);
float fn_1_1E288(M782_MODEL *model);
float fn_1_1E2BC(M782_MODEL *model);
float fn_1_1E2F0(M782_MODEL *model);
float fn_1_1E324(M782_MODEL *model);
void fn_1_1E358(M782_MODEL *model, float speed, u8 perSecond);
void fn_1_1E460(M782_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1E500(M782_MODEL *model);
u8 fn_1_1E568(M782_MODEL *model);
u8 fn_1_1E690(M782_MODEL *model);
void fn_1_1E6D4(M782_MODEL *model);
void fn_1_1E704(M782_MODEL *model);
void fn_1_1E734(M782_MODEL *model, char *objName, u32 attr);
void fn_1_1E774(M782_MODEL *model, char *objName, s16 hookId);
void fn_1_1E7B4(M782_MODEL *model);
void fn_1_1E7E4(M782_MODEL *model, char *objName, s16 id);
void fn_1_1E838(void);
void fn_1_1E84C(void);
char **fn_1_1E860(M782_VECTOR *vec, char **pos);
void fn_1_1E8F0(M782_MT *mt, u32 seed);
void fn_1_1E964(M782_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1EB28(M782_MT *mt);
s32 fn_1_1ECB4(M782_MT *mt);
float fn_1_1EE4C(M782_MT *mt);
float fn_1_1F010(M782_MT *mt);
float fn_1_1F1D4(M782_MT *mt);
double fn_1_1F3A8(M782_MT *mt);
float fn_1_1F720(M782_MT *mt);
M782_PLAYER *fn_1_1F8F0(M782_PLAYER *player, s32 playerNo, s32 type);
M782_PLAYER *fn_1_1F958(M782_PLAYER *player, s16 del);
void fn_1_1F9B0(M782_PLAYER *player, s32 playerNo);
s32 fn_1_1F9B8(M782_PLAYER *player);
s16 fn_1_1FA20(M782_PLAYER *player);
s16 fn_1_1FA3C(M782_PLAYER *player);
u8 fn_1_1FA58(M782_PLAYER *player);
s16 fn_1_1FA84(M782_PLAYER *player);
void fn_1_1FAA0(M782_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_1FB70(void);
M782_VECTOR *fn_1_1FD28(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_1FDBC(M782_VECTOR *vec, s16 del);
u16 fn_1_1FE48(M782_PLAYER *player);
u16 fn_1_1FEF8(M782_PLAYER *player);
u16 fn_1_1FFA8(M782_PLAYER *player);
float fn_1_20058(M782_PLAYER *player);
float fn_1_20120(M782_PLAYER *player);
float fn_1_201E8(M782_PLAYER *player);
float fn_1_202B0(M782_PLAYER *player);
float fn_1_20378(M782_PLAYER *player);
float fn_1_20440(M782_PLAYER *player);
u8 fn_1_20508(M782_PLAYER *player);
u8 fn_1_205B4(M782_PLAYER *player);
u8 fn_1_20660(M782_PLAYER *player);
u16 fn_1_2070C(M782_PLAYER *player);
u16 fn_1_207B8(M782_PLAYER *player);
float fn_1_20864(M782_PLAYER *player);
void fn_1_208B4(u8 on);
M782_VECTOR *fn_1_208C4(M782_VECTOR *vec, s16 del);
void fn_1_20948(M782_VECTOR *vec, u32 num, u16 *value);
void fn_1_20A44(M782_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_20DF4(u32 seed);
s32 fn_1_20E24(void);
s32 fn_1_20E4C(s32 max);
float fn_1_20EA8(void);
float fn_1_20ED0(float max);
float fn_1_20F08(float min, float max);
void fn_1_20F58(void);
/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M782_SCOREBOX_s {
    void **vtbl; /* 0x00 */
    s16 gid; /* 0x04 */
    s32 chars; /* 0x08: number of character icons */
    s32 w; /* 0x0C */
    s32 h; /* 0x10 */
    s32 xmin; /* 0x14: -1 for no bound */
    s32 xmax; /* 0x18 */
    s32 ymin; /* 0x1C */
    s32 ymax; /* 0x20 */
    float x; /* 0x24 */
    float y; /* 0x28 */
} M782_SCOREBOX;

M782_SCOREBOX *fn_1_219C8(M782_SCOREBOX *box, s32 w, s32 h);
M782_SCOREBOX *fn_1_21A84(M782_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M782_SCOREBOX *fn_1_21B38(M782_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_21C1C(M782_SCOREBOX *box);
M782_SCOREBOX *fn_1_21CB4(M782_SCOREBOX *box, s16 del);
float fn_1_21D18(M782_SCOREBOX *box);
float fn_1_21D20(M782_SCOREBOX *box);
float fn_1_21DEC(M782_SCOREBOX *box);
s32 fn_1_21E44(M782_SCOREBOX *box);
void fn_1_21EB4(M782_SCOREBOX *box, float x, float y);
void fn_1_22108(M782_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_22170(M782_SCOREBOX *box, s32 x);
void fn_1_221AC(M782_SCOREBOX *box, s32 x);
void fn_1_221EC(M782_SCOREBOX *box, s32 y);
void fn_1_2222C(M782_SCOREBOX *box, s32 y);
void fn_1_2226C(M782_SCOREBOX *box, s32 charNo);
void fn_1_222AC(M782_SCOREBOX *box, float tpLvl);
/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M782_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M782_PTMF;

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M782_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M782_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M782_PTMFHANDLER;

typedef struct M782_BOUND_s {
    M782_PTMF ptmf;
    void *obj;
} M782_BOUND;

/* A game player (written with the player class; only what the controllers read so far). */
typedef struct M782_GPLAYER_s {
    M782_LISTENER listener; /* 0x00 */
    M782_PLAYER player; /* 0x10 */
    s32 playerNo; /* 0x28 */
    s32 modelId; /* 0x2C */
    s32 motData; /* 0x30 */
    s32 slot; /* 0x34: the station whose rows this character turns */
    s32 no; /* 0x38: 0 to 7; odd ones turn the second row */
    u32 motId; /* 0x3C */
    HuVecF pos; /* 0x40 */
    float rotY; /* 0x4C */
    u8 win; /* 0x50 */
    u8 com; /* 0x51 */
    u8 pad52[2];
    s32 wait; /* 0x54 */
    struct M782_CTRL_s *ctrl; /* 0x58 */
    M782_EVDISPATCH disp0; /* 0x5C */
    M782_EVDISPATCH disp1; /* 0x64 */
    M782_PTMF state; /* 0x6C */
} M782_GPLAYER;

/* A controller: fills input each frame (vtbl[3]). */
typedef struct M782_CTRL_s {
    void **vtbl; /* 0x00 */
    u8 input[8]; /* 0x04: [0] left button, [1] right button */
    struct M782_GPLAYER_s *player; /* 0x0C */
} M782_CTRL;

/* The computer's controller. */
typedef struct M782_COMCTRL_s {
    M782_CTRL base; /* 0x00 */
    s32 comDif; /* 0x10 */
    s32 side; /* 0x14: which button it presses */
    s32 sel; /* 0x18 */
    s32 target; /* 0x1C */
    s32 timer; /* 0x20 */
    s32 count; /* 0x24 */
    M782_PTMF state; /* 0x28 */
    s32 vals[5]; /* 0x34 */
    s32 wants[3]; /* 0x48 */
    M782_EVDISPATCH disp0; /* 0x54 */
    M782_EVDISPATCH disp1; /* 0x5C */
} M782_COMCTRL;

/* game.cpp: builds the players, shadows, cards and stage; owns their sprites and models. */
typedef struct M782_FACTORY_s {
    M782_EVRECV base; /* 0x00 */
    struct M782_GPLAYER_s *players[4]; /* 0x04 */
    M782_VECTOR anims; /* 0x14: vector<ANIMDATA *> */
    M782_VECTOR models; /* 0x20: vector<M782_MODEL *> */
} M782_FACTORY;

typedef struct M782_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M782_GOBJMAN man; /* 0x04 */
    M782_FACTORY factory; /* 0x34 */
} M782_WORLD;

/* The minigame: a core with a thread that runs its script. */
/* Lists of the objects with event ids 3 and 0, kept by one listener (bss_24). */
typedef struct M782_ROSTER_s {
    M782_LISTENER listener; /* 0x00 */
    M782_VECTOR a; /* 0x10: event id 3 */
    M782_VECTOR b; /* 0x1C: event id 0 */
} M782_ROSTER;

/* A stage camera that remembers the pose the camera motion left it in. */
typedef struct M782_STAGECAM_s {
    M782_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
} M782_STAGECAM;

/* The stage: the opening camera motion, then the four player views (bss_2C). */
typedef struct M782_STAGE_s {
    M782_LISTENER listener; /* 0x000 */
    M782_STAGECAM cams[4]; /* 0x010 */
    M782_DEBUGCAM dbg; /* 0x100 */
    s32 viewW; /* 0x128 */
    s32 viewH; /* 0x12C */
    u8 pad130[8]; /* 0x130 */
    float wait; /* 0x138 */
    s16 model; /* 0x13C */
    M782_PTMF state; /* 0x140 */
    M782_EVDISPATCH disp; /* 0x14C */
} M782_STAGE;

/* A door on the stage: flies out from its spot, swings open and shut, then flies back. */
typedef struct M782_DOOR_s {
    M782_LISTENER listener; /* 0x00 */
    M782_MODEL model; /* 0x10 */
    s32 kind; /* 0x14 */
    s32 side; /* 0x18 */
    HuVecF home; /* 0x1C */
    HuVecF pos; /* 0x28 */
    HuVecF dir; /* 0x34 */
    HuVecF rot; /* 0x40 */
    float swingSpeed; /* 0x4C */
    s32 swing; /* 0x50: 0 shut, 1 opening, 2 closing */
    M782_PTMF state; /* 0x54 */
    M782_EVDISPATCH disp; /* 0x60 */
} M782_DOOR;

/* A player's station: their model, a second model, two doors, a score box and the pick sprites. */
typedef struct M782_STATION_s {
    M782_LISTENER listener; /* 0x00 */
    M782_MODEL model; /* 0x10 */
    s32 playerNo; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 cheers; /* 0x1C */
    u8 cheering; /* 0x20 */
    M782_MODEL *sub; /* 0x24 */
    M782_DOOR *door0; /* 0x28 */
    M782_DOOR *door1; /* 0x2C */
    M782_SCOREBOX *score; /* 0x30 */
    s16 grp; /* 0x34 */
    M782_PTMF state; /* 0x38 */
    M782_EVDISPATCH disp0; /* 0x44 */
    M782_EVDISPATCH disp1; /* 0x4C */
} M782_STATION;

/* One of a player's two card rows on the table. */
typedef struct M782_CARDROW_s {
    M782_MODEL *model; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float rotY; /* 0x10 */
    float speed; /* 0x14 */
    float stopAt; /* 0x18 */
    s32 moving; /* 0x1C */
    s32 cards[5]; /* 0x20 */
    s32 cooldown; /* 0x34 */
} M782_CARDROW;

/* The card table (bss_0): two rows of five cards per player, three picks each. */
typedef struct M782_TABLE_s {
    M782_LISTENER listener; /* 0x000 */
    void *animData; /* 0x014 */
    u8 unk18; /* 0x018 */
    s32 wait; /* 0x01C */
    s32 seA[4]; /* 0x020 */
    s32 seB[4]; /* 0x030 */
    M782_MODEL *srcA; /* 0x040 */
    M782_MODEL *srcB; /* 0x044 */
    M782_CARDROW rowA[4]; /* 0x048 */
    M782_CARDROW rowB[4]; /* 0x128 */
    s32 picks[4][3]; /* 0x208 */
    s32 hands[4][3]; /* 0x238 */
    s32 found[4]; /* 0x268 */
    u8 done[4]; /* 0x278 */
    s32 order[5]; /* 0x27C */
    s32 perm[5]; /* 0x290 */
    s16 animA[4][5]; /* 0x2A4 */
    s16 animB[4][5]; /* 0x2CC */
    M782_PTMF state; /* 0x2F4 */
    M782_EVDISPATCH disp; /* 0x300 */
} M782_TABLE;

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M782_PIVOT_s {
    u8 op;
    s32 *pivot;
} M782_PIVOT;

typedef struct M782_GAME_s {
    M782_MGCORE core; /* 0x000 */
    M782_THREAD thread; /* 0x030 */
    u8 timeUp; /* 0x368 */
    u8 won; /* 0x369 */
    M782_TIMER *timer; /* 0x36C */
    M782_WORLD *world; /* 0x370 */
    u32 pad374; /* 0x374 */
} M782_GAME;

M782_CTRL *fn_1_0(M782_CTRL *ctrl, M782_GPLAYER *player);
M782_CTRL *fn_1_14(M782_CTRL *ctrl, s16 del);
void fn_1_6C(M782_CTRL *ctrl);
M782_CTRL *fn_1_BC(M782_CTRL *ctrl, M782_GPLAYER *player);
M782_CTRL *fn_1_DC(M782_CTRL *ctrl, s16 del);
void fn_1_148(M782_CTRL *ctrl, u8 *input);
M782_COMCTRL *fn_1_1F4(M782_COMCTRL *ctrl, M782_GPLAYER *player, s32 comDif, s32 side);
M782_COMCTRL *fn_1_53C(M782_COMCTRL *ctrl, s16 del);
void fn_1_5C0(M782_COMCTRL *ctrl, u8 *input);
void fn_1_610(M782_COMCTRL *ctrl, u8 *input);
void fn_1_614(M782_COMCTRL *ctrl, u8 *input);
void fn_1_7C0(M782_COMCTRL *ctrl, M782_EVMSG *msg);
void fn_1_8D4(M782_COMCTRL *ctrl, M782_EVMSG *msg);
void fn_1_918(M782_COMCTRL *ctrl, M782_EVMSG *msg);
void fn_1_95C(M782_COMCTRL *ctrl, M782_EVMSG *msg);
void fn_1_BD4(M782_COMCTRL *ctrl);
void fn_1_D2C(M782_COMCTRL *ctrl);
void fn_1_ED0(M782_COMCTRL *ctrl);
void fn_1_1074(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
M782_PTMFHANDLER *fn_1_1124(M782_PTMFHANDLER *handler, s16 del);
M782_PTMFHANDLER *fn_1_117C(M782_PTMFHANDLER *handler, s16 del);
void fn_1_11E8(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
M782_FACTORY *fn_1_1234(M782_FACTORY *factory);
M782_VECTOR *fn_1_131C(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_13B0(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_143C(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_14D0(M782_VECTOR *vec, s16 del);
M782_FACTORY *fn_1_155C(M782_FACTORY *factory, s16 del);
void fn_1_16E8(M782_FACTORY *factory);
void fn_1_1918(M782_FACTORY *factory);
void fn_1_1990(M782_FACTORY *factory);
void fn_1_1994(M782_FACTORY *factory);
void fn_1_1998(M782_FACTORY *factory);
void fn_1_199C(M782_FACTORY *factory, M782_EVMSG *msg);
void fn_1_1A14(M782_FACTORY *factory, M782_EVMSG *msg);
void fn_1_1A18(M782_FACTORY *factory, M782_EVMSG *msg);
M782_VECTOR *fn_1_1A1C(M782_VECTOR *vec, s16 del);
void *fn_1_1AA0(void *obj, s16 del);
void fn_1_1AFC(M782_VECTOR *vec);
M782_GAME *fn_1_1B98(M782_GAME *game);
M782_GAME *fn_1_1C9C(M782_GAME *game, s16 del);
void fn_1_1D80(M782_GAME *game);
void fn_1_1E48(M782_GAME *game);
void fn_1_1E80(M782_GAME *game);
u8 fn_1_2070(M782_GAME *game);
void fn_1_21B0(M782_GAME *game);
M782_WORLD **fn_1_21B4(M782_WORLD **owner, s16 del);
M782_TIMER **fn_1_2240(M782_TIMER **owner, s16 del);
void fn_1_2298(void);
double fn_1_2318(double sec);
s32 fn_1_232C(s32 sec);
void fn_1_2334(M782_THREAD *thread);
M782_GAME *fn_1_233C(M782_THREAD *thread, s16 del);
M782_ROSTER *fn_1_2344(M782_ROSTER *obj);
M782_VECTOR *fn_1_23FC(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_2490(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_251C(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_25B0(M782_VECTOR *vec, s16 del);
M782_ROSTER *fn_1_263C(M782_ROSTER *obj, s16 del);
void fn_1_274C(M782_ROSTER *obj);
M782_VECTOR *fn_1_2814(M782_VECTOR *vec, s16 del);
M782_VECTOR *fn_1_28A8(M782_VECTOR *vec, s16 del);
void fn_1_2934(M782_ROSTER *obj);
void fn_1_29FC(M782_ROSTER *obj);
void fn_1_2A34(M782_ROSTER *obj);
void fn_1_2AD0(M782_ROSTER *obj);
void fn_1_2B6C(M782_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void *fn_1_2F24(void *obj, s16 del);
void fn_1_2FE0(void);
M782_STAGE *fn_1_3060(M782_STAGE *stage);
void fn_1_33E8(M782_STAGE *stage);
void fn_1_3474(M782_STAGE *stage);
void fn_1_376C(M782_STAGE *stage);
void fn_1_3770(M782_STAGE *stage);
void fn_1_3774(M782_STAGE *stage, M782_EVMSG *msg);
void fn_1_3778(M782_STAGE *stage, M782_EVMSG *msg);
void fn_1_37BC(M782_STAGE *stage, s32 i, float t);
HuVecF fn_1_389C(M782_STAGE *stage, s32 i);
M782_STAGE *fn_1_38C4(M782_STAGE *stage, s16 del);
void *fn_1_394C(void *obj, s16 del);
void fn_1_39A8(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
M782_PTMFHANDLER *fn_1_3A58(M782_PTMFHANDLER *handler, s16 del);
void fn_1_3AC4(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
ANIMDATA *fn_1_3B10(s32 dataNum);
M782_DOOR *fn_1_3B54(M782_DOOR *door, u32 dataNum, s32 kind, s32 side, HuVecF *pos);
M782_MODEL *fn_1_3F00(M782_MODEL *model, s16 del);
M782_DOOR *fn_1_3F60(M782_DOOR *door, s16 del);
void fn_1_3FF4(M782_DOOR *door);
void fn_1_403C(M782_DOOR *door);
void fn_1_4040(M782_DOOR *door);
void fn_1_4118(M782_DOOR *door);
void fn_1_4280(M782_DOOR *door);
void fn_1_44AC(M782_DOOR *door, M782_EVMSG *msg);
void fn_1_452C(M782_DOOR *door, M782_EVMSG *msg);
void fn_1_4570(M782_DOOR *door, M782_EVMSG *msg);
void fn_1_45F8(M782_DOOR *door, s32 swing);
void fn_1_4634(M782_DOOR *door);
M782_STATION *fn_1_46D8(M782_STATION *station, u32 dataNum, s32 playerNo);
void fn_1_4BD8(M782_STATION *station, s32 *picks);
M782_STATION *fn_1_4ED0(M782_STATION *station, s16 del);
void fn_1_4FB4(M782_STATION *station);
void fn_1_5110(M782_STATION *station);
void fn_1_5114(M782_STATION *station, M782_EVMSG *msg);
void fn_1_51A0(M782_STATION *station, M782_EVMSG *msg);
void fn_1_5228(M782_STATION *station, s32 which);
void fn_1_5384(M782_STATION *station, s32 i);
M782_TABLE *fn_1_5400(M782_TABLE *table);
void fn_1_5E24(M782_TABLE *table, M782_CARDROW *row, s32 playerNo);
M782_TABLE *fn_1_5F04(M782_TABLE *table, s16 del);
void fn_1_5F8C(M782_TABLE *table);
void fn_1_5FD4(M782_TABLE *table);
void fn_1_5FD8(M782_TABLE *table);
void fn_1_6280(M782_TABLE *table);
void fn_1_6338(M782_TABLE *table, M782_CARDROW *row, s32 playerNo, s32 which);
void fn_1_6524(M782_TABLE *table, s32 playerNo);
void fn_1_67B0(M782_TABLE *table, M782_EVMSG *msg);
void fn_1_6B70(M782_TABLE *table, M782_EVMSG *msg);
void fn_1_6BDC(M782_TABLE *table, M782_EVMSG *msg);
void fn_1_6DA0(M782_TABLE *table, s32 playerNo, s32 which);
u8 fn_1_71A0(M782_TABLE *table);
s32 fn_1_71E8(M782_TABLE *table, s32 playerNo, s32 which);
void fn_1_7230(M782_TABLE *table, s32 playerNo, s32 which, s32 *cards);
void fn_1_72A4(M782_TABLE *table, s32 playerNo, s32 *hand);
s32 fn_1_72E8(M782_TABLE *table, s32 playerNo, s32 which);
s32 fn_1_73DC(M782_TABLE *table, s32 playerNo, s32 which);
M782_SCOREBOX **fn_1_7450(M782_SCOREBOX **slot, s16 del);
M782_MODEL *fn_1_74CC(M782_MODEL *model, s16 del);
void *fn_1_7524(void *obj, s16 del);
void fn_1_7580(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
void fn_1_7630(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
void fn_1_76E0(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
void fn_1_7790(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
void fn_1_77DC(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
void fn_1_7828(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
u32 *fn_1_7874(M782_VECTOR *vec, s32 i);
M782_PTMFHANDLER *fn_1_78EC(M782_PTMFHANDLER *handler, s16 del);
M782_PTMFHANDLER *fn_1_7958(M782_PTMFHANDLER *handler, s16 del);
M782_PTMFHANDLER *fn_1_79C4(M782_PTMFHANDLER *handler, s16 del);
M782_CTRL *fn_1_7A30(M782_GPLAYER *gp, s32 no, s32 unused, s32 playerNo);
M782_GPLAYER *fn_1_7B00(M782_GPLAYER *gp, s32 no, s32 playerNo);
M782_GPLAYER *fn_1_8114(M782_GPLAYER *gp, s16 del);
void fn_1_81D8(M782_GPLAYER *gp, u32 motId, u8 loop, float shift);
void fn_1_826C(M782_GPLAYER *gp);
void fn_1_8364(M782_GPLAYER *gp);
void fn_1_8368(M782_GPLAYER *gp);
void fn_1_8428(M782_GPLAYER *gp);
void fn_1_84D8(M782_GPLAYER *gp);
void fn_1_8650(M782_GPLAYER *gp, M782_EVMSG *msg);
void fn_1_8694(M782_GPLAYER *gp, M782_EVMSG *msg);
void fn_1_86D8(M782_GPLAYER *gp, M782_EVMSG *msg);
void fn_1_871C(M782_GPLAYER *gp, M782_EVMSG *msg);
void fn_1_881C(M782_GPLAYER *gp, M782_EVMSG *msg);
void fn_1_88CC(M782_GPLAYER *gp);
M782_CTRL **fn_1_8954(M782_CTRL **slot, s16 del);
void fn_1_89D0(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key);
M782_PTMFHANDLER *fn_1_8A80(M782_PTMFHANDLER *handler, s16 del);
void fn_1_8AEC(M782_PTMFHANDLER *handler, M782_EVMSG *msg);
void fn_1_8B38(void);
void fn_1_8BB8(s32 *order, s32 num);
void fn_1_8C6C(s32 *out);
void fn_1_8D48(s32 *out);
void fn_1_8E24(s32 *out);
void fn_1_8F00(s32 *order);
void fn_1_8FBC(s32 *first, s32 *last);
void fn_1_9220(s32 *a, s32 *b, s32 *c);
s32 *fn_1_9310(s32 *first, s32 *last, M782_PIVOT *pred);
s32 *fn_1_963C(s32 *first, s32 *last, M782_PIVOT *pred);
void fn_1_9A24(s32 *first, s32 *last);
#endif

s32 fn_1_EFC8(void *ptmf);
s32 fn_1_EFF8(void *a, void *b);
