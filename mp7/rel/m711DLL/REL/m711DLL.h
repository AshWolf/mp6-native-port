#ifndef M711DLL_H
#define M711DLL_H

/*
 * m711 is one of the C++ "engine" minigames. lib.c holds the shared engine library (heap.cpp,
 * new.cpp, camera.cpp, game_object.cpp, minigame_core.cpp, mt19937.cpp, sphere.cpp,
 * thread.cpp ...), ported from m756 (which took it from m777); scorebox.c is scene_shadow.cpp
 * and post.c the startup/thread code, both from m756. As in the other C++ RELs, this port is
 * C: methods take their object as an explicit first argument.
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
typedef struct M711_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M711_PANINFO;

typedef struct M711_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M711_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M711_FILE_s {
    u8 data[0x50];
} M711_FILE;
extern M711_FILE __files[];
#define M711_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M711_TREENODE_s {
    struct M711_TREENODE_s *left; /* 0x00 */
    struct M711_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M711_TREENODE;

typedef struct M711_TREE_s {
    u32 size; /* 0x00 */
    M711_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M711_TREENODE *leftmost; /* 0x0C */
} M711_TREE;

typedef struct M711_TREEPAIR_s {
    u32 key;
    void *value;
} M711_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M711_MEMBLOCK_s {
    struct M711_MEMBLOCK_s *next; /* 0x00 */
    struct M711_MEMBLOCK_s *prev; /* 0x04 */
    struct M711_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M711_MEMBLOCK;

typedef struct M711_MEMMAN_s {
    M711_MEMBLOCK *freeList; /* 0x00 */
    M711_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M711_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M711_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M711_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M711_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M711_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_398); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M711_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M711_TAGPT_s *next; /* 0x18 */
} M711_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M711_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M711_FITVIEW;

typedef struct M711_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M711_FITTARGET;

typedef struct M711_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M711_VECTOR pts; /* 0x34: HuVecF */
    M711_VECTOR rad; /* 0x40: float */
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
} M711_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M711_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M711_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M711_SET_s {
    u32 size; /* 0x00 */
    M711_TREENODE *root; /* 0x04: the header node's left */
    M711_TREENODE *leftmost; /* 0x08 */
} M711_SET;

typedef struct M711_CHNODE_s {
    struct M711_CHNODE_s *left; /* 0x00 */
    struct M711_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M711_SET set; /* 0x10 */
} M711_CHNODE;

typedef struct M711_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M711_EVMSG;

typedef struct M711_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M711_EVENT;

typedef struct M711_EVQUEUE_s {
    M711_VECTOR events; /* 0x00: M711_EVENT */
    u8 comp; /* 0x0C */
} M711_EVQUEUE;

typedef struct M711_BROADCASTER_s {
    M711_TREE channels; /* 0x00 */
    M711_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M711_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M711_EVRECV_s {
    void **vtbl;
} M711_EVRECV;

typedef struct M711_EVFUNC_s {
    u8 (*func)(M711_EVRECV *recv, M711_EVMSG *msg);
    M711_EVMSG *msg;
} M711_EVFUNC;

typedef struct M711_INSRESULT_s {
    void *node;
    u8 inserted;
} M711_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M711_CHPAIR_s {
    s32 ch;
    M711_SET set;
} M711_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M711_DEBUGCAM_s {
    M711_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M711_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M711_LINKNODE_s {
    struct M711_LINKNODE_s *prev; /* 0x00 */
    struct M711_LINKNODE_s *next; /* 0x04 */
} M711_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M711_LISTENER_s {
    M711_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M711_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M711_SHADOW_s {
    M711_LISTENER listener; /* 0x00 */
    M711_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M711_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M711_VECTOR points[16]; /* 0x104: extra M711_TAGPT pointers for the next update */
} M711_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M711_ITER_s {
    u32 *p;
    u32 pad;
} M711_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M711_GOBJMAN_s {
    M711_TREE lists; /* 0x00: map<s32, M711_LINKNODE *> */
    M711_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M711_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M711_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M711_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M711_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M711_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M711_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M711_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M711_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M711_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M711_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M711_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M711_OSTHREAD os; /* 0x008 */
    M711_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M711_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M711_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M711_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M711_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M711_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M711_MODEL_s {
    s16 id; /* 0x00 */
} M711_MODEL;

/* A model with the joint motions loaded for it (vector of M711_MOTENT at 0x4). */
typedef struct M711_MOTMODEL_s {
    M711_MODEL model; /* 0x00 */
    M711_VECTOR mots; /* 0x04 */
} M711_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M711_HOOKOBJ_s {
    M711_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M711_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M711_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M711_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M711_CAMMOTION_s {
    M711_MODEL model; /* 0x00 */
    M711_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M711_CAMMOTION;

typedef struct M711_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M711_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M711_CHARMODEL_s {
    M711_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M711_VECTOR motions; /* 0x08: M711_CHARMOT */
} M711_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M711_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M711_CHARMODEL chr; /* 0x04 */
} M711_PLAYER;

typedef struct M711_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M711_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M711_DTORLINK_s {
    struct M711_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M711_DTORLINK;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M711_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M711_PTMF;

typedef struct M711_TIMEROBJ_s M711_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M711_TIMEROBJ_s {
    M711_EVRECV recv; /* 0x00 */
    M711_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M711_PTMF state; /* 0x20 */
};

/* game.c functions the library calls */
void fn_1_40EC(M711_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_5DC(double sec);
s32 fn_1_5F0(s32 sec);

HU3D_CAMERA *fn_1_E750(u16 mask);
M711_PANINFO *fn_1_E7B4(u16 mask);
float fn_1_E818(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M711_PANINFO *info);
s32 fn_1_E96C(float dist);
s16 fn_1_EA60(HuVecF *screen, M711_PANINFO *info);
s32 fn_1_EB50(s32 seNo);
void fn_1_EB78(s32 seNo);
void fn_1_EBA0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_EBCC(void);
void fn_1_EBD0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_EC30(s32 layout);
s32 fn_1_F058(u16 camMask, HuVecF *pos);
s16 fn_1_F1DC(u16 mask, HuVecF *pos);
void fn_1_F474(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_F854(u16 mask, s32 seId, HuVecF *pos);
void fn_1_FB14(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_FDDC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_101D4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_105D4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_108A4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_10B64(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_10D04(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_10E9C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_112E8(s32 seNo, s16 pitch);
M711_TREE *fn_1_11320(void);
M711_TREE *fn_1_113A0(M711_TREE *tree, s16 del);
void fn_1_11424(void);
ANIMDATA *fn_1_114C0(u32 dataNum);
M711_TREE *fn_1_11580(void);
void fn_1_11600(void);
void fn_1_1169C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1178C(u32 dataNum);
void fn_1_11868(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M711_TREE *fn_1_119B0(M711_TREE *tree, s16 del);
M711_TREEPAIR *fn_1_11A2C(M711_TREE *tree, u32 *key);
void fn_1_11B54(M711_TREENODE **result, M711_TREE *tree, u32 *key);
void fn_1_11C60(M711_TREE *tree, M711_TREENODE *node);
void *fn_1_120C0(M711_TREE *tree);
void *fn_1_120C8(M711_TREE *tree);
M711_TREE *fn_1_120CC(M711_TREE *tree, u8 *comp, u8 *alloc);
M711_TREENODE *fn_1_1210C(M711_TREE *tree, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair);
void fn_1_12274(M711_TREENODE *x, M711_TREENODE *root);
void fn_1_126B4(M711_TREENODE *x, M711_TREENODE **root);
void fn_1_1277C(M711_TREENODE *x, M711_TREENODE **root);
M711_TREE *fn_1_12844(M711_TREE *tree, s16 del);
void fn_1_128A0(void *alloc);
void fn_1_128A4(M711_TREE *tree);
void fn_1_128A8(void *alloc, M711_TREENODE *node, s32 num);
void fn_1_128D0(void *alloc, void *pair);
void *fn_1_128D4(s32 size);
void fn_1_12958(void);
void fn_1_12A24(void *obj, void (*dtor)(void *, s32), M711_DTORLINK *link);
void fn_1_12A4C(void);
void *fn_1_12BF4(u32 size);
void *fn_1_12C74(u32 size);
void fn_1_12CF4(void *ptr);
void fn_1_12D58(void *ptr);
void *fn_1_12DBC(M711_MEMMAN *man, M711_MEMBLOCK *block, s32 size);
M711_MEMMAN *fn_1_12E50(void *buf, s32 size);
void fn_1_12EA0(M711_MEMMAN *man, void *ptr);
void fn_1_12F84(M711_MEMMAN *man, M711_MEMBLOCK *block);
void fn_1_12FC8(M711_MEMMAN *man, void *start, s32 size);
void *fn_1_13040(M711_MEMMAN *man, u32 size);
M711_MEMBLOCK *fn_1_130A8(M711_MEMMAN *man, u32 size);
void fn_1_13100(M711_CAMERA *cam, float pitch, float yaw);
void fn_1_131C4(M711_CAMERA *cam, float pitch);
void fn_1_1341C(M711_CAMERA *cam, float roll);
void fn_1_13488(M711_CAMERA *cam);
void fn_1_134E4(M711_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1358C(M711_CAMERA *cam, Mtx out);
void fn_1_135E0(M711_CAMERA *cam, HuVecF *ofs);
void fn_1_13648(M711_CAMERA *cam, HuVecF *ofs);
void fn_1_1369C(M711_CAMERA *cam);
void fn_1_13730(M711_CAMERA *cam, HuVecF *pos);
void fn_1_1379C(M711_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_13854(M711_CAMERA *cam, u16 bit);
void fn_1_13894(M711_CAMERA *cam, u16 bit);
void fn_1_138D4(M711_CAMERA *cam);
float fn_1_1390C(M711_CAMERA *cam, M711_FITVIEW *view, M711_VECTOR *targets);
M711_CAMFIT *fn_1_139D8(M711_CAMFIT *fit, s16 del);
M711_VECTOR *fn_1_13AA4(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_13B38(M711_VECTOR *vec, s16 del);
float fn_1_13BC4(M711_CAMERA *cam, M711_FITVIEW *view, M711_FITTARGET *target);
void fn_1_13D00(M711_CAMFIT *fit, M711_CAMERA *cam, M711_FITVIEW *view, M711_VECTOR *targets);
s32 fn_1_13D90(M711_CAMFIT *fit, M711_CAMERA *cam, M711_VECTOR *targets);
void fn_1_13F58(M711_CAMFIT *fit, M711_FITVIEW *view);
void fn_1_140F8(M711_CAMFIT *fit);
void fn_1_143D0(M711_CAMFIT *fit);
void fn_1_144A4(M711_CAMFIT *fit, M711_FITVIEW *view);
void fn_1_147B4(M711_CAMFIT *fit, M711_CAMERA *cam);
void fn_1_1487C(M711_FITVIEW *view);
void fn_1_14910(M711_FITVIEW *view, u16 bit);
void fn_1_14988(M711_FITVIEW *view, u16 bit);
M711_VECTOR *fn_1_149E0(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_14A40(M711_VECTOR *vec, s16 del);
void fn_1_14A98(M711_VECTOR *vec, s32 num, void *value);
void fn_1_14B90(M711_VECTOR *vec, u32 num);
void fn_1_14CC4(M711_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_152B8(M711_VECTOR *vec, u32 num);
void fn_1_154DC(M711_VECTOR *vec);
void *fn_1_15538(M711_VECTOR *vec, s16 del);
void fn_1_155DC(M711_CAMERA *cam, M711_CAMQUAT *src);
void fn_1_1567C(M711_CAMERA *cam, M711_CAMQUAT *dst);
void fn_1_156E0(M711_CAMERA *cam, M711_CAMQUAT *a, M711_CAMQUAT *b, float t);
void fn_1_157F0(M711_CAMERA *cam, M711_CAMERA *a, M711_CAMERA *b, float t);
M711_TAGPT *fn_1_15960(M711_TAGPT *pt, s32 id);
M711_TAGPT *fn_1_159D8(M711_TAGPT *pt, M711_TAGPT *src);
M711_TAGPT *fn_1_15A1C(M711_TAGPT *pt, float *v, s32 id);
M711_TAGPT *fn_1_15AB0(M711_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_15B4C(M711_TAGPT *pt, M711_TAGPT *src);
void fn_1_15BB4(M711_TAGPT *pt, float *v);
void fn_1_15BD8(M711_TAGPT *pt, HuVecF *v);
M711_TAGPT *fn_1_15BF4(M711_TAGPT *pt, s16 del);
void fn_1_15C48(M711_VECTOR *out, s32 id);
void fn_1_15D08(M711_VECTOR *out, s32 id);
void fn_1_15DC8(M711_TAGPT *pt);
void fn_1_15DE8(M711_TAGPT *pt);
void fn_1_15E24(M711_TAGPT *pt, s32 id);
void fn_1_15E34(M711_TAGPT *pt);
void fn_1_15E48(M711_TAGPT *pt);
void fn_1_15E5C(M711_TAGPT *pt);
void fn_1_15E70(M711_TAGPT *pt);
M711_CAMMOTION *fn_1_15E84(M711_CAMMOTION *cam, u32 dataNum, u16 camBit);
M711_CAMMOTION *fn_1_15F1C(M711_CAMMOTION *cam, s16 del);
void fn_1_15FAC(M711_CAMMOTION *cam, u16 camBit);
void fn_1_16038(M711_CAMMOTION *cam, u16 camBit);
void fn_1_16094(M711_CAMMOTION *cam);
u8 fn_1_160E8(M711_CAMMOTION *cam);
float fn_1_1611C(M711_CAMMOTION *cam);
void fn_1_16194(M711_CAMMOTION *cam);
void fn_1_161F4(M711_LISTENER *listener);
M711_CAMMOTION *fn_1_161FC(M711_LISTENER *listener, s16 del);
M711_MODEL *fn_1_16204(M711_MODEL *model, s16 del);
void fn_1_1625C(void);
void fn_1_16260(void);
M711_DEBUGCAM *fn_1_16264(M711_DEBUGCAM *dbg);
void fn_1_162C8(M711_DEBUGCAM *dbg, s32 a, s32 b);
M711_CAMERA *fn_1_162CC(M711_CAMERA *dst, M711_CAMERA *src);
M711_BROADCASTER *fn_1_1632C(M711_BROADCASTER *bc);
M711_EVQUEUE *fn_1_163E4(M711_EVQUEUE *queue, s16 del);
M711_EVQUEUE *fn_1_1644C(M711_EVQUEUE *queue, s16 del);
M711_VECTOR *fn_1_164AC(M711_VECTOR *vec, s16 del);
M711_TREE *fn_1_16504(M711_TREE *map, s16 del);
M711_BROADCASTER *fn_1_16588(M711_BROADCASTER *bc, s16 del);
void fn_1_16654(M711_TREE *map, s32 ch, void *value);
M711_CHPAIR *fn_1_16800(M711_CHPAIR *pair, s16 del);
M711_CHPAIR *fn_1_16894(M711_CHPAIR *pair, s16 del);
void fn_1_16928(M711_TREE *map, void *value);
void *fn_1_169B8(void *owner);
void *fn_1_16A8C(void *owner, s16 del);
void fn_1_16B90(void);
void fn_1_16C60(M711_BROADCASTER *bc, M711_EVMSG *msg);
u8 fn_1_16E28(M711_EVRECV *recv, M711_EVMSG *msg);
void fn_1_16E68(M711_EVMSG *msg, float delay);
M711_EVRECV *fn_1_170E4(M711_EVRECV *recv);
M711_EVRECV *fn_1_17100(M711_EVRECV *recv, s16 del);
void fn_1_171EC(M711_EVRECV *recv, s32 ch);
void fn_1_17240(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_17504(s32 ch, s32 p1, float delay);
M711_TREE *fn_1_177BC(M711_TREE *map, s16 del);
M711_SET *fn_1_17838(M711_SET *set, s16 del);
u8 fn_1_178B4(M711_SET *set, void **value);
void fn_1_17950(M711_CHNODE **result, M711_TREE *map, s32 *ch);
void fn_1_17A5C(M711_TREENODE **it);
void fn_1_17B14(M711_TREE *map, M711_CHNODE *node);
void *fn_1_182DC(void *tree);
void *fn_1_182E4(void *tree);
void *fn_1_182E8(void *tree);
void *fn_1_182F0(void *tree);
void fn_1_182F4(M711_INSRESULT *result, M711_TREE *map, void *pair);
void *fn_1_18448(M711_TREE *map, u8 *comp, u8 *alloc);
void fn_1_18488(M711_SET *set, M711_TREENODE *node);
void fn_1_188E8(M711_INSRESULT *result, M711_SET *set, void **value);
M711_SET *fn_1_18A24(M711_SET *dst, M711_SET *src);
void *fn_1_18B28(M711_SET *set, u8 *comp, u8 *alloc);
void fn_1_18B68(M711_TREENODE **result, M711_SET *set, void **value);
M711_CHNODE *fn_1_18C50(M711_TREE *map, M711_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M711_TREENODE *fn_1_18D90(M711_SET *set, M711_TREENODE *parent, u8 left, u8 leftmost, void **value);
M711_TREENODE *fn_1_18EDC(M711_SET *set, M711_TREENODE *src);
void fn_1_195CC(u32 *parentColor, u8 red);
void fn_1_195F8(M711_TREENODE *node, u8 red);
u8 fn_1_19624(M711_TREENODE *node);
void fn_1_19654(u32 *parentColor, M711_TREENODE *parent);
void fn_1_19668(M711_SET *set, M711_TREENODE **it);
void fn_1_197A4(M711_TREENODE *z, M711_TREENODE *root);
void *fn_1_1A584(void *pair, s32 ch, M711_SET *set);
M711_SET *fn_1_1A5DC(M711_SET *set, s16 del);
void *fn_1_1A660(void *owner, s16 del);
M711_EVRECV *fn_1_1A6BC(M711_EVRECV *recv, s16 del);
float fn_1_1A714(float frames);
void fn_1_1A72C(void *alloc);
void fn_1_1A730(void *alloc);
void fn_1_1A734(void *alloc);
void fn_1_1A738(void *alloc);
void fn_1_1A73C(void *alloc);
void fn_1_1A740(void *alloc, void *ptr);
void fn_1_1A768(void *alloc);
void fn_1_1A76C(void *alloc, void *ptr);
void fn_1_1A794(void *alloc, void *pair);
void fn_1_1A7C0(void *alloc, M711_CHPAIR *dst, M711_CHPAIR *src);
void *fn_1_1A814(M711_CHPAIR *dst, M711_CHPAIR *src);
M711_SET *fn_1_1A860(M711_SET *dst, M711_SET *src);
void fn_1_1A89C(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1A8D0(void *alloc, u32 num);
void *fn_1_1A934(M711_VECTOR *vec, s16 del);
void fn_1_1A9C0(M711_VECTOR *vec);
void fn_1_1AA1C(M711_VECTOR *vec, M711_EVENT *first, M711_EVENT *last, u8 *alloc);
void fn_1_1AB9C(M711_VECTOR *vec, M711_EVENT *pos, s32 num, M711_EVENT *value);
void fn_1_1B2A0(M711_EVQUEUE *queue);
void fn_1_1B324(M711_EVQUEUE *queue, M711_EVENT *event);
M711_EVQUEUE *fn_1_1B3B8(M711_EVQUEUE *queue, u8 *comp, M711_VECTOR *src);
void fn_1_1B49C(M711_EVENT *first, M711_EVENT *last, u8 *comp);
void fn_1_1B5C4(M711_EVENT *first, M711_EVENT *last, u8 *comp);
void fn_1_1B6E8(M711_EVENT *first, M711_EVENT *last, u8 *comp);
void fn_1_1B870(M711_EVENT *first, s32 len, s32 hole, M711_EVENT *value, u8 *comp);
void *fn_1_1B95C(void *a, void *b);
void fn_1_1B964(char *msg);
M711_LISTENER *fn_1_1B9A0(M711_LISTENER *obj, s32 eventId);
M711_LISTENER *fn_1_1BA24(M711_LISTENER *obj, s16 del);
M711_LISTENER *fn_1_1BA7C(M711_LISTENER *obj, s16 del);
M711_GOBJMAN *fn_1_1BAE8(M711_GOBJMAN *man);
M711_TREE *fn_1_1BB74(M711_TREE *map, s16 del);
M711_GOBJMAN *fn_1_1BBF8(M711_GOBJMAN *man, s16 del);
void fn_1_1BE24(M711_GOBJMAN *man, M711_LISTENER *obj);
void fn_1_1BF0C(M711_LINKNODE *node);
void fn_1_1BF40(M711_GOBJMAN *man, M711_TREEPAIR *pair);
void fn_1_1C0AC(void);
void fn_1_1C25C(s32 id, void (*func)(void));
void fn_1_1C364(s32 id, void (*func)(void));
M711_LINKNODE *fn_1_1C46C(s32 id);
s32 fn_1_1C4F8(s32 id);
void fn_1_1C5EC(s32 id, M711_VECTOR *out);
M711_TREE *fn_1_1C71C(M711_TREE *map, s16 del);
M711_TREE *fn_1_1C798(M711_TREE *map, s16 del);
M711_TREE *fn_1_1C81C(M711_TREE *map, s16 del);
void fn_1_1C898(M711_TREENODE **result, M711_TREE *map, s32 *key);
M711_TREEPAIR *fn_1_1C9A4(M711_TREE *map, s32 *key);
u8 fn_1_1CACC(M711_TREE *map, s32 *key);
void fn_1_1CC10(M711_TREENODE **result, M711_TREE *map, s32 *key);
void fn_1_1CD1C(M711_TREE *map, M711_TREENODE *node);
void *fn_1_1D17C(void *tree);
void *fn_1_1D184(void *tree);
void fn_1_1D188(M711_INSRESULT *result, M711_TREE *map, M711_TREEPAIR *pair);
void fn_1_1D2DC(M711_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1D31C(M711_TREE *map, M711_TREENODE *node);
void *fn_1_1D77C(void *tree);
void *fn_1_1D784(void *tree);
void fn_1_1D788(M711_INSRESULT *result, M711_TREE *map, M711_TREEPAIR *pair);
void fn_1_1D8DC(M711_TREE *map, u8 *comp, u8 *alloc);
M711_TREENODE *fn_1_1D91C(M711_TREE *map, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair);
M711_TREENODE *fn_1_1DA84(M711_TREE *map, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair);
void fn_1_1DBEC(M711_TREE *map, M711_TREENODE **it);
void *fn_1_1DD28(void *obj, s16 del);
void fn_1_1DD84(M711_LINKNODE *list, void (*func)(M711_LINKNODE *));
M711_LINKNODE *fn_1_1DE74(M711_LINKNODE *node, s16 del);
void fn_1_1DECC(void *alloc);
void fn_1_1DED0(void *alloc);
void fn_1_1DED4(void *alloc);
void fn_1_1DED8(void *alloc);
void fn_1_1DEDC(void *alloc, void *ptr);
void fn_1_1DF04(void *alloc);
void fn_1_1DF08(void *alloc, void *ptr);
void fn_1_1DF30(void *alloc);
void fn_1_1DF34(M711_LINKNODE *node);
M711_LINKNODE *fn_1_1DF40(M711_LINKNODE *node, s16 del);
void fn_1_1DFA4(M711_LINKNODE *node);
void fn_1_1DFC8(M711_LINKNODE *node, M711_LINKNODE *head);
void fn_1_1DFF8(M711_LINKNODE *node, M711_LINKNODE *head);
void fn_1_1E028(M711_LINKNODE *src, M711_LINKNODE *dst);
void fn_1_1E0B0(M711_LINKNODE *list, u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *));
M711_LINKNODE *fn_1_1E168(u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *), M711_LINKNODE *list);
M711_LINKNODE *fn_1_1E810(M711_LINKNODE **list);
M711_LINKNODE *fn_1_1E864(u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *), M711_LINKNODE *a, M711_LINKNODE *b);
void fn_1_1E910(s32 ch);
BOOL fn_1_1E9A8(void);
void fn_1_1EA34(void);
void fn_1_1EAA4(void);
s32 fn_1_1EB6C(void);
void fn_1_1EB7C(void);
M711_LINKNODE *fn_1_1EBD4(M711_LINKNODE *node, s16 del);
M711_MGCORE *fn_1_1EC2C(M711_MGCORE *core);
M711_MGCORE *fn_1_1ECB0(M711_MGCORE *core, s16 del);
void fn_1_1EDB8(M711_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1EE3C(M711_MGCORE *core);
void fn_1_1EEA4(void);
void fn_1_1EEB8(OMOBJ *obj);
u8 fn_1_1EF5C(M711_MGCORE *core);
void fn_1_1EFC8(OMOBJ *obj);
void fn_1_1F0C4(s32 player);
BOOL fn_1_1F138(s32 player);
void fn_1_1F1AC(void);
void fn_1_1F20C(void);
BOOL fn_1_1F26C(void);
void fn_1_1F2E8(void);
void fn_1_1F4C8(s32 mes);
void fn_1_1F548(void);
void fn_1_1F574(void);
void fn_1_1F5A0(void);
void fn_1_1F5C4(void);
void fn_1_1F5C8(M711_THREAD *thread);
void fn_1_1F628(M711_THREAD *thread);
void *fn_1_1F688(void *obj, s16 del);
void fn_1_1F6E4(void);
void fn_1_1F764(M711_MGCORE *core);
void fn_1_1F768(M711_MODEL *model);
M711_MODEL *fn_1_1F7E4(M711_MODEL *model, void *data);
M711_MODEL *fn_1_1F880(M711_MODEL *model, u32 dataNum);
void fn_1_1F8C4(M711_MODEL *model, u32 dataNum);
M711_MODEL *fn_1_1F964(M711_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1FA00(s32 type);
M711_MODEL *fn_1_1FA6C(M711_MODEL *model, s32 charNo, s32 type);
M711_MODEL *fn_1_1FB80(M711_MODEL *model, M711_MODEL *src);
M711_MODEL *fn_1_1FC30(M711_MODEL *model, M711_MODEL *src);
void fn_1_1FCE4(M711_MODEL *model, s16 id);
void fn_1_1FD2C(M711_MODEL *model, u32 attr);
void fn_1_1FD64(M711_MODEL *model, u32 attr);
u32 fn_1_1FD9C(M711_MODEL *model);
void fn_1_1FDD0(M711_MODEL *model, M711_XFORMOBJ *obj);
void fn_1_1FE4C(M711_MODEL *model, HuVecF *pos);
void fn_1_1FE94(M711_MODEL *model, HuVecF *pos);
void fn_1_1FEDC(M711_MODEL *model, HuVecF *rot);
void fn_1_1FF24(M711_MODEL *model, HuVecF *rot);
void fn_1_1FF6C(M711_MODEL *model, float rotY);
float fn_1_1FFBC(M711_MODEL *model);
void fn_1_1FFF8(M711_MODEL *model, HuVecF *scale);
void fn_1_20040(M711_MODEL *model, float scale);
void fn_1_20088(M711_MODEL *model, float tpLvl);
void fn_1_200C0(M711_MODEL *model, s16 layer);
void fn_1_200F8(M711_MODEL *model, u16 camBit);
u8 fn_1_20130(M711_MODEL *model, u16 camBit);
s16 fn_1_2017C(M711_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_201E4(M711_MODEL *model, u8 dynamic);
void fn_1_20228(M711_MODEL *model, HuVecF *amb);
void fn_1_2026C(M711_MODEL *model, void *hookData);
MtxPtr fn_1_2028C(M711_MODEL *model);
void fn_1_202AC(M711_MODEL *model, Mtx mtx);
void fn_1_20314(M711_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_20358(M711_MODEL *model, char *objName);
void fn_1_203A4(M711_MODEL *model, M711_VECTOR *out);
void fn_1_20450(M711_MODEL *model, M711_VECTOR *out, char *exclude);
M711_VECTOR *fn_1_204E8(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_2057C(M711_VECTOR *vec, s16 del);
void fn_1_20608(M711_MODEL *model, M711_VECTOR *out, M711_VECTOR *exclude);
void fn_1_20784(M711_MODEL *model);
void fn_1_207B4(M711_MODEL *model, char *objName);
void fn_1_20818(M711_MODEL *model, char *objName);
void fn_1_2087C(M711_MODEL *model);
void fn_1_208AC(M711_MODEL *model);
void fn_1_208DC(M711_MODEL *model, char *objName);
void fn_1_20914(M711_MODEL *model);
void fn_1_20944(M711_MODEL *model, char *objName);
void fn_1_209A8(M711_MODEL *model, char *objName);
void fn_1_20A08(M711_MODEL *model, char *objName);
void fn_1_20A68(M711_MODEL *model, char *objName);
void fn_1_20AFC(M711_MODEL *model, char *objName);
HuVecF *fn_1_20B90(M711_MODEL *model, char *objName, HuVecF *pos);
void fn_1_20BE0(M711_MODEL *model, float time);
void fn_1_20C18(M711_MODEL *model, float time);
void fn_1_20C50(M711_MODEL *model, float time);
void fn_1_20C88(M711_MODEL *model, float start, float end);
float fn_1_20D00(M711_MODEL *model);
float fn_1_20D84(M711_MODEL *model);
float fn_1_20DB8(M711_MODEL *model);
float fn_1_20DEC(M711_MODEL *model);
float fn_1_20E20(M711_MODEL *model);
float fn_1_20E54(M711_MODEL *model);
void fn_1_20E88(M711_MODEL *model, float speed, u8 perSecond);
void fn_1_20F90(M711_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_21030(M711_MODEL *model);
u8 fn_1_21098(M711_MODEL *model);
u8 fn_1_211C0(M711_MODEL *model);
void fn_1_21204(M711_MODEL *model);
void fn_1_21234(M711_MODEL *model);
void fn_1_21264(M711_MODEL *model, char *objName, u32 attr);
void fn_1_212A4(M711_MODEL *model, char *objName, s16 hookId);
void fn_1_212E4(M711_MODEL *model);
void fn_1_21314(M711_MODEL *model, char *objName, s16 id);
void fn_1_21368(void);
void fn_1_2137C(void);
char **fn_1_21390(M711_VECTOR *vec, char **pos);
void fn_1_21420(M711_MT *mt, u32 seed);
void fn_1_21494(M711_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_21658(M711_MT *mt);
s32 fn_1_217E4(M711_MT *mt);
float fn_1_2197C(M711_MT *mt);
float fn_1_21B40(M711_MT *mt);
float fn_1_21D04(M711_MT *mt);
double fn_1_21ED8(M711_MT *mt);
float fn_1_22250(M711_MT *mt);
void fn_1_22420(u32 seed);
s32 fn_1_22450(void);
s32 fn_1_22478(s32 max);
float fn_1_224D4(void);
float fn_1_224FC(float max);
float fn_1_22534(float min, float max);
void fn_1_22584(void);
HuVecF *fn_1_22FF4(HuVecF *dir, HuVecF *up);
float fn_1_23090(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_23134(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M711_SHADOW *fn_1_233A0(M711_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M711_SHADOW *fn_1_235B8(M711_SHADOW *shadow, s16 del);
void fn_1_2364C(M711_SHADOW *shadow);
void fn_1_23660(M711_SHADOW *shadow);
void fn_1_23674(M711_SHADOW *shadow, u8 half);
void fn_1_236D0(M711_SHADOW *shadow, GXColor *col);
void fn_1_23760(M711_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_237F4(M711_SHADOW *shadow, float lvl);
void fn_1_23830(M711_SHADOW *shadow, HuVecF *dir);
void fn_1_23864(M711_SHADOW *shadow, M711_VECTOR *src, u16 mask);
void fn_1_23A04(M711_SHADOW *shadow, u32 point, u16 mask);
void fn_1_23AB4(M711_SHADOW *shadow, u32 id, u16 mask);
void fn_1_23B6C(M711_SHADOW *shadow, M711_VECTOR *ids, u16 mask);
void fn_1_23C18(M711_SHADOW *shadow, u32 id, u16 mask);
void fn_1_23CDC(M711_SHADOW *shadow, M711_VECTOR *ids, u16 mask);
void fn_1_23E7C(M711_SHADOW *shadow);
void fn_1_24258(void *unused);
M711_VECTOR *fn_1_2425C(M711_VECTOR *vec);
M711_VECTOR *fn_1_2428C(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_24320(M711_VECTOR *vec);
M711_VECTOR *fn_1_24350(M711_VECTOR *vec, s16 del);
void fn_1_243DC(M711_VECTOR *vec, u32 *pos, M711_ITER *first, M711_ITER *last, u8 *tag);
void fn_1_248D4(M711_VECTOR *vec, u32 *pos, M711_ITER *first, M711_ITER *last, u8 *tag);
M711_VECTOR *fn_1_24DCC(M711_VECTOR *vec, M711_VECTOR *src);
void fn_1_24E48(M711_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
void fn_1_25088(void);
s32 fn_1_2508C(void);
M711_THREAD *fn_1_250B0(M711_THREAD *th, u32 stackSize);
M711_THREAD *fn_1_2512C(M711_THREAD *th, s16 del);
u8 fn_1_25190(M711_THREAD *th);
s32 fn_1_251D8(M711_THREAD *th, s32 value);
s32 fn_1_2525C(M711_THREAD *th, s32 value);
void *fn_1_252BC(void *arg);
M711_OSTHREAD *fn_1_25318(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M711_OSTHREAD *fn_1_253A0(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2541C(M711_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M711_OSTHREAD *fn_1_254E0(M711_OSTHREAD *th, s16 del);
u32 fn_1_255F8(M711_OSTHREAD *th);
BOOL fn_1_25698(u32 *stack, s32 mode);
void fn_1_2570C(u32 *stack, u32 words);
#endif

s32 fn_1_12AAC(void *ptmf);
s32 fn_1_12ADC(void *a, void *b);
