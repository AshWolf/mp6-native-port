#ifndef M779DLL_H
#define M779DLL_H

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
typedef struct M779_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M779_PANINFO;

typedef struct M779_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M779_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M779_FILE_s {
    u8 data[0x50];
} M779_FILE;
extern M779_FILE __files[];
#define M779_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M779_TREENODE_s {
    struct M779_TREENODE_s *left; /* 0x00 */
    struct M779_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M779_TREENODE;

typedef struct M779_TREE_s {
    u32 size; /* 0x00 */
    M779_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M779_TREENODE *leftmost; /* 0x0C */
} M779_TREE;

typedef struct M779_TREEPAIR_s {
    u32 key;
    void *value;
} M779_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M779_MEMBLOCK_s {
    struct M779_MEMBLOCK_s *next; /* 0x00 */
    struct M779_MEMBLOCK_s *prev; /* 0x04 */
    struct M779_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M779_MEMBLOCK;

typedef struct M779_MEMMAN_s {
    M779_MEMBLOCK *freeList; /* 0x00 */
    M779_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M779_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M779_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M779_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M779_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M779_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_4C0); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M779_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M779_TAGPT_s *next; /* 0x18 */
} M779_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M779_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M779_FITVIEW;

typedef struct M779_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M779_FITTARGET;

typedef struct M779_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M779_VECTOR pts; /* 0x34: HuVecF */
    M779_VECTOR rad; /* 0x40: float */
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
} M779_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M779_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M779_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M779_SET_s {
    u32 size; /* 0x00 */
    M779_TREENODE *root; /* 0x04: the header node's left */
    M779_TREENODE *leftmost; /* 0x08 */
} M779_SET;

typedef struct M779_CHNODE_s {
    struct M779_CHNODE_s *left; /* 0x00 */
    struct M779_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M779_SET set; /* 0x10 */
} M779_CHNODE;

typedef struct M779_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M779_EVMSG;

typedef struct M779_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M779_EVENT;

typedef struct M779_EVQUEUE_s {
    M779_VECTOR events; /* 0x00: M779_EVENT */
    u8 comp; /* 0x0C */
} M779_EVQUEUE;

typedef struct M779_BROADCASTER_s {
    M779_TREE channels; /* 0x00 */
    M779_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M779_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M779_EVRECV_s {
    void **vtbl;
} M779_EVRECV;

typedef struct M779_EVFUNC_s {
    u8 (*func)(M779_EVRECV *recv, M779_EVMSG *msg);
    M779_EVMSG *msg;
} M779_EVFUNC;

typedef struct M779_INSRESULT_s {
    void *node;
    u8 inserted;
} M779_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M779_CHPAIR_s {
    s32 ch;
    M779_SET set;
} M779_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M779_DEBUGCAM_s {
    M779_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M779_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M779_LINKNODE_s {
    struct M779_LINKNODE_s *prev; /* 0x00 */
    struct M779_LINKNODE_s *next; /* 0x04 */
} M779_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M779_LISTENER_s {
    M779_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M779_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M779_SHADOW_s {
    M779_LISTENER listener; /* 0x00 */
    M779_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M779_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M779_VECTOR points[16]; /* 0x104: extra M779_TAGPT pointers for the next update */
} M779_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M779_ITER_s {
    u32 *p;
    u32 pad;
} M779_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M779_GOBJMAN_s {
    M779_TREE lists; /* 0x00: map<s32, M779_LINKNODE *> */
    M779_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M779_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M779_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M779_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M779_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M779_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M779_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M779_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M779_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M779_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M779_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M779_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M779_OSTHREAD os; /* 0x008 */
    M779_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M779_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M779_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M779_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M779_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M779_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M779_MODEL_s {
    s16 id; /* 0x00 */
} M779_MODEL;

/* A model with the joint motions loaded for it (vector of M779_MOTENT at 0x4). */
typedef struct M779_MOTMODEL_s {
    M779_MODEL model; /* 0x00 */
    M779_VECTOR mots; /* 0x04 */
} M779_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M779_HOOKOBJ_s {
    M779_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M779_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M779_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M779_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M779_CAMMOTION_s {
    M779_MODEL model; /* 0x00 */
    M779_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M779_CAMMOTION;

typedef struct M779_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M779_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M779_CHARMODEL_s {
    M779_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M779_VECTOR motions; /* 0x08: M779_CHARMOT */
} M779_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M779_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M779_CHARMODEL chr; /* 0x04 */
} M779_PLAYER;

typedef struct M779_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M779_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M779_DTORLINK_s {
    struct M779_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M779_DTORLINK;



/* scorebox.cpp: a player's score box. */
typedef struct M779_SCOREBOX_s {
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
} M779_SCOREBOX;

/* An eased value: max frames from from to to (sub2.cpp). */
typedef struct M779_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M779_EASE;

/* A 2D sprite drawn by the sprite manager (0x50, sub2.cpp), sorted by prio. */
typedef struct M779_SPR2D_s {
    u32 dataNum; /* 0x00: -1 for a plain rectangle */
    s32 prio; /* 0x04 */
    s32 bmpNum; /* 0x08 */
    s32 bmpNo; /* 0x0C */
    float u0; /* 0x10 */
    float u1; /* 0x14 */
    float v0; /* 0x18 */
    float v1; /* 0x1C */
    float w; /* 0x20 */
    float h; /* 0x24 */
    float x; /* 0x28 */
    float y; /* 0x2C */
    float sx; /* 0x30 */
    float sy; /* 0x34 */
    GXColor color; /* 0x38 */
    M779_EASE fade; /* 0x3C */
} M779_SPR2D;

/* The sprite manager (0x14, lbl_1_bss_F04): draws every M779_SPR2D in a sprite group's function. */
typedef struct M779_SPRMAN_s {
    M779_LISTENER listener; /* 0x00 */
    s16 grp; /* 0x10 */
    u8 pad12[2];
} M779_SPRMAN;

typedef BOOL (*M779_SPRLESS)(M779_SPR2D *a, M779_SPR2D *b);

/* A row of icons on a score box (0x50, sub1.cpp): each icon is a pair of sprites. */
typedef struct M779_ICON_s {
    M779_SPR2D spr[2]; /* 0x00 */
} M779_ICON;

typedef struct M779_ICONROW_s {
    M779_LISTENER listener; /* 0x00 */
    M779_SCOREBOX box; /* 0x10 */
    M779_VECTOR icons; /* 0x3C: vector<M779_ICON> */
    s32 num; /* 0x48 */
    s32 value; /* 0x4C: icons lit */
} M779_ICONROW;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M779_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M779_PTMF;

typedef struct M779_TIMEROBJ_s M779_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M779_TIMEROBJ_s {
    M779_EVRECV recv; /* 0x00 */
    M779_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M779_PTMF state; /* 0x20 */
};

HU3D_CAMERA *fn_1_F4C8(u16 mask);
M779_PANINFO *fn_1_F52C(u16 mask);
float fn_1_F590(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M779_PANINFO *info);
s32 fn_1_F6E4(float dist);
s16 fn_1_F7D8(HuVecF *screen, M779_PANINFO *info);
s32 fn_1_F8C8(s32 seNo);
void fn_1_F8F0(s32 seNo);
void fn_1_F918(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_F944(void);
void fn_1_F948(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_F9A8(s32 layout);
s32 fn_1_FDD0(u16 camMask, HuVecF *pos);
s16 fn_1_FF54(u16 mask, HuVecF *pos);
void fn_1_101EC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_105CC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1088C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_10B54(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10F4C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_1134C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1161C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_118DC(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_11A7C(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_11C14(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_12060(s32 seNo, s16 pitch);
M779_TREE *fn_1_12098(void);
M779_TREE *fn_1_12118(M779_TREE *tree, s16 del);
void fn_1_1219C(void);
ANIMDATA *fn_1_12238(u32 dataNum);
M779_TREE *fn_1_122F8(void);
void fn_1_12378(void);
void fn_1_12414(u32 *dataNum, s32 num);
ANIMDATA *fn_1_12504(u32 dataNum);
void fn_1_125E0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M779_TREE *fn_1_12728(M779_TREE *tree, s16 del);
M779_TREEPAIR *fn_1_127A4(M779_TREE *tree, u32 *key);
void fn_1_128CC(M779_TREENODE **result, M779_TREE *tree, u32 *key);
void fn_1_129D8(M779_TREE *tree, M779_TREENODE *node);
void *fn_1_12E38(M779_TREE *tree);
void *fn_1_12E40(M779_TREE *tree);
M779_TREE *fn_1_12E44(M779_TREE *tree, u8 *comp, u8 *alloc);
M779_TREENODE *fn_1_12E84(M779_TREE *tree, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair);
void fn_1_12FEC(M779_TREENODE *x, M779_TREENODE *root);
void fn_1_1342C(M779_TREENODE *x, M779_TREENODE **root);
void fn_1_134F4(M779_TREENODE *x, M779_TREENODE **root);
M779_TREE *fn_1_135BC(M779_TREE *tree, s16 del);
void fn_1_13618(void *alloc);
void fn_1_1361C(M779_TREE *tree);
void fn_1_13620(void *alloc, M779_TREENODE *node, s32 num);
void fn_1_13648(void *alloc, void *pair);
void *fn_1_1364C(s32 size);
void fn_1_136D0(void);
void fn_1_1379C(void *obj, void (*dtor)(void *, s32), M779_DTORLINK *link);
void fn_1_137C4(void);
void *fn_1_1396C(u32 size);
void *fn_1_139EC(u32 size);
void fn_1_13A6C(void *ptr);
void fn_1_13AD0(void *ptr);
void *fn_1_13B34(M779_MEMMAN *man, M779_MEMBLOCK *block, s32 size);
M779_MEMMAN *fn_1_13BC8(void *buf, s32 size);
void fn_1_13C18(M779_MEMMAN *man, void *ptr);
void fn_1_13CFC(M779_MEMMAN *man, M779_MEMBLOCK *block);
void fn_1_13D40(M779_MEMMAN *man, void *start, s32 size);
void *fn_1_13DB8(M779_MEMMAN *man, u32 size);
M779_MEMBLOCK *fn_1_13E20(M779_MEMMAN *man, u32 size);
void fn_1_13E78(M779_CAMERA *cam, float pitch, float yaw);
void fn_1_13F3C(M779_CAMERA *cam, float pitch);
void fn_1_14194(M779_CAMERA *cam, float roll);
void fn_1_14200(M779_CAMERA *cam);
void fn_1_1425C(M779_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_14304(M779_CAMERA *cam, Mtx out);
void fn_1_14358(M779_CAMERA *cam, HuVecF *ofs);
void fn_1_143C0(M779_CAMERA *cam, HuVecF *ofs);
void fn_1_14414(M779_CAMERA *cam);
void fn_1_144A8(M779_CAMERA *cam, HuVecF *pos);
void fn_1_14514(M779_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_145CC(M779_CAMERA *cam, u16 bit);
void fn_1_1460C(M779_CAMERA *cam, u16 bit);
void fn_1_1464C(M779_CAMERA *cam);
float fn_1_14684(M779_CAMERA *cam, M779_FITVIEW *view, M779_VECTOR *targets);
M779_CAMFIT *fn_1_14750(M779_CAMFIT *fit, s16 del);
M779_VECTOR *fn_1_1481C(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_148B0(M779_VECTOR *vec, s16 del);
float fn_1_1493C(M779_CAMERA *cam, M779_FITVIEW *view, M779_FITTARGET *target);
void fn_1_14A78(M779_CAMFIT *fit, M779_CAMERA *cam, M779_FITVIEW *view, M779_VECTOR *targets);
s32 fn_1_14B08(M779_CAMFIT *fit, M779_CAMERA *cam, M779_VECTOR *targets);
void fn_1_14CD0(M779_CAMFIT *fit, M779_FITVIEW *view);
void fn_1_14E70(M779_CAMFIT *fit);
void fn_1_15148(M779_CAMFIT *fit);
void fn_1_1521C(M779_CAMFIT *fit, M779_FITVIEW *view);
void fn_1_1552C(M779_CAMFIT *fit, M779_CAMERA *cam);
void fn_1_155F4(M779_FITVIEW *view);
void fn_1_15688(M779_FITVIEW *view, u16 bit);
void fn_1_15700(M779_FITVIEW *view, u16 bit);
M779_VECTOR *fn_1_15758(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_157B8(M779_VECTOR *vec, s16 del);
void fn_1_15810(M779_VECTOR *vec, s32 num, void *value);
void fn_1_15908(M779_VECTOR *vec, u32 num);
void fn_1_15A3C(M779_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_16030(M779_VECTOR *vec, u32 num);
void fn_1_16254(M779_VECTOR *vec);
void *fn_1_162B0(M779_VECTOR *vec, s16 del);
void fn_1_16354(M779_CAMERA *cam, M779_CAMQUAT *src);
void fn_1_163F4(M779_CAMERA *cam, M779_CAMQUAT *dst);
void fn_1_16458(M779_CAMERA *cam, M779_CAMQUAT *a, M779_CAMQUAT *b, float t);
void fn_1_16568(M779_CAMERA *cam, M779_CAMERA *a, M779_CAMERA *b, float t);
M779_TAGPT *fn_1_166D8(M779_TAGPT *pt, s32 id);
M779_TAGPT *fn_1_16750(M779_TAGPT *pt, M779_TAGPT *src);
M779_TAGPT *fn_1_16794(M779_TAGPT *pt, float *v, s32 id);
M779_TAGPT *fn_1_16828(M779_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_168C4(M779_TAGPT *pt, M779_TAGPT *src);
void fn_1_1692C(M779_TAGPT *pt, float *v);
void fn_1_16950(M779_TAGPT *pt, HuVecF *v);
M779_TAGPT *fn_1_1696C(M779_TAGPT *pt, s16 del);
void fn_1_169C0(M779_VECTOR *out, s32 id);
void fn_1_16A80(M779_VECTOR *out, s32 id);
void fn_1_16B40(M779_TAGPT *pt);
void fn_1_16B60(M779_TAGPT *pt);
void fn_1_16B9C(M779_TAGPT *pt, s32 id);
void fn_1_16BAC(M779_TAGPT *pt);
void fn_1_16BC0(M779_TAGPT *pt);
void fn_1_16BD4(M779_TAGPT *pt);
void fn_1_16BE8(M779_TAGPT *pt);
M779_CAMMOTION *fn_1_16BFC(M779_CAMMOTION *cam, u32 dataNum, u16 camBit);
M779_CAMMOTION *fn_1_16C94(M779_CAMMOTION *cam, s16 del);
void fn_1_16D24(M779_CAMMOTION *cam, u16 camBit);
void fn_1_16DB0(M779_CAMMOTION *cam, u16 camBit);
void fn_1_16E0C(M779_CAMMOTION *cam);
u8 fn_1_16E60(M779_CAMMOTION *cam);
float fn_1_16E94(M779_CAMMOTION *cam);
void fn_1_16F0C(M779_CAMMOTION *cam);
void fn_1_16F6C(M779_LISTENER *listener);
M779_CAMMOTION *fn_1_16F74(M779_LISTENER *listener, s16 del);
M779_MODEL *fn_1_16F7C(M779_MODEL *model, s16 del);
void fn_1_16FD4(void);
void fn_1_16FD8(void);
M779_DEBUGCAM *fn_1_16FDC(M779_DEBUGCAM *dbg);
void fn_1_17040(M779_DEBUGCAM *dbg, s32 a, s32 b);
M779_CAMERA *fn_1_17044(M779_CAMERA *dst, M779_CAMERA *src);
M779_BROADCASTER *fn_1_170A4(M779_BROADCASTER *bc);
M779_EVQUEUE *fn_1_1715C(M779_EVQUEUE *queue, s16 del);
M779_EVQUEUE *fn_1_171C4(M779_EVQUEUE *queue, s16 del);
M779_VECTOR *fn_1_17224(M779_VECTOR *vec, s16 del);
M779_TREE *fn_1_1727C(M779_TREE *map, s16 del);
M779_BROADCASTER *fn_1_17300(M779_BROADCASTER *bc, s16 del);
void fn_1_173CC(M779_TREE *map, s32 ch, void *value);
M779_CHPAIR *fn_1_17578(M779_CHPAIR *pair, s16 del);
M779_CHPAIR *fn_1_1760C(M779_CHPAIR *pair, s16 del);
void fn_1_176A0(M779_TREE *map, void *value);
void *fn_1_17730(void *owner);
void *fn_1_17804(void *owner, s16 del);
void fn_1_17908(void);
void fn_1_179D8(M779_BROADCASTER *bc, M779_EVMSG *msg);
u8 fn_1_17BA0(M779_EVRECV *recv, M779_EVMSG *msg);
void fn_1_17BE0(M779_EVMSG *msg, float delay);
M779_EVRECV *fn_1_17E5C(M779_EVRECV *recv);
M779_EVRECV *fn_1_17E78(M779_EVRECV *recv, s16 del);
void fn_1_17F64(M779_EVRECV *recv, s32 ch);
void fn_1_17FB8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1827C(s32 ch, s32 p1, float delay);
M779_TREE *fn_1_18534(M779_TREE *map, s16 del);
M779_SET *fn_1_185B0(M779_SET *set, s16 del);
u8 fn_1_1862C(M779_SET *set, void **value);
void fn_1_186C8(M779_CHNODE **result, M779_TREE *map, s32 *ch);
void fn_1_187D4(M779_TREENODE **it);
void fn_1_1888C(M779_TREE *map, M779_CHNODE *node);
void *fn_1_19054(void *tree);
void *fn_1_1905C(void *tree);
void *fn_1_19060(void *tree);
void *fn_1_19068(void *tree);
void fn_1_1906C(M779_INSRESULT *result, M779_TREE *map, void *pair);
void *fn_1_191C0(M779_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19200(M779_SET *set, M779_TREENODE *node);
void fn_1_19660(M779_INSRESULT *result, M779_SET *set, void **value);
M779_SET *fn_1_1979C(M779_SET *dst, M779_SET *src);
void *fn_1_198A0(M779_SET *set, u8 *comp, u8 *alloc);
void fn_1_198E0(M779_TREENODE **result, M779_SET *set, void **value);
M779_CHNODE *fn_1_199C8(M779_TREE *map, M779_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M779_TREENODE *fn_1_19B08(M779_SET *set, M779_TREENODE *parent, u8 left, u8 leftmost, void **value);
M779_TREENODE *fn_1_19C54(M779_SET *set, M779_TREENODE *src);
void fn_1_1A344(u32 *parentColor, u8 red);
void fn_1_1A370(M779_TREENODE *node, u8 red);
u8 fn_1_1A39C(M779_TREENODE *node);
void fn_1_1A3CC(u32 *parentColor, M779_TREENODE *parent);
void fn_1_1A3E0(M779_SET *set, M779_TREENODE **it);
void fn_1_1A51C(M779_TREENODE *z, M779_TREENODE *root);
void *fn_1_1B2FC(void *pair, s32 ch, M779_SET *set);
M779_SET *fn_1_1B354(M779_SET *set, s16 del);
void *fn_1_1B3D8(void *owner, s16 del);
M779_EVRECV *fn_1_1B434(M779_EVRECV *recv, s16 del);
float fn_1_1B48C(float frames);
void fn_1_1B4A4(void *alloc);
void fn_1_1B4A8(void *alloc);
void fn_1_1B4AC(void *alloc);
void fn_1_1B4B0(void *alloc);
void fn_1_1B4B4(void *alloc);
void fn_1_1B4B8(void *alloc, void *ptr);
void fn_1_1B4E0(void *alloc);
void fn_1_1B4E4(void *alloc, void *ptr);
void fn_1_1B50C(void *alloc, void *pair);
void fn_1_1B538(void *alloc, M779_CHPAIR *dst, M779_CHPAIR *src);
void *fn_1_1B58C(M779_CHPAIR *dst, M779_CHPAIR *src);
M779_SET *fn_1_1B5D8(M779_SET *dst, M779_SET *src);
void fn_1_1B614(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1B648(void *alloc, u32 num);
void *fn_1_1B6AC(M779_VECTOR *vec, s16 del);
void fn_1_1B738(M779_VECTOR *vec);
void fn_1_1B794(M779_VECTOR *vec, M779_EVENT *first, M779_EVENT *last, u8 *alloc);
void fn_1_1B914(M779_VECTOR *vec, M779_EVENT *pos, s32 num, M779_EVENT *value);
void fn_1_1C018(M779_EVQUEUE *queue);
void fn_1_1C09C(M779_EVQUEUE *queue, M779_EVENT *event);
M779_EVQUEUE *fn_1_1C130(M779_EVQUEUE *queue, u8 *comp, M779_VECTOR *src);
void fn_1_1C214(M779_EVENT *first, M779_EVENT *last, u8 *comp);
void fn_1_1C33C(M779_EVENT *first, M779_EVENT *last, u8 *comp);
void fn_1_1C460(M779_EVENT *first, M779_EVENT *last, u8 *comp);
void fn_1_1C5E8(M779_EVENT *first, s32 len, s32 hole, M779_EVENT *value, u8 *comp);
void *fn_1_1C6D4(void *a, void *b);
void fn_1_1C6DC(char *msg);
M779_LISTENER *fn_1_1C718(M779_LISTENER *obj, s32 eventId);
M779_LISTENER *fn_1_1C79C(M779_LISTENER *obj, s16 del);
M779_LISTENER *fn_1_1C7F4(M779_LISTENER *obj, s16 del);
M779_GOBJMAN *fn_1_1C860(M779_GOBJMAN *man);
M779_TREE *fn_1_1C8EC(M779_TREE *map, s16 del);
M779_GOBJMAN *fn_1_1C970(M779_GOBJMAN *man, s16 del);
void fn_1_1CB9C(M779_GOBJMAN *man, M779_LISTENER *obj);
void fn_1_1CC84(M779_LINKNODE *node);
void fn_1_1CCB8(M779_GOBJMAN *man, M779_TREEPAIR *pair);
void fn_1_1CE24(void);
void fn_1_1CFD4(s32 id, void (*func)(void));
void fn_1_1D0DC(s32 id, void (*func)(void));
M779_LINKNODE *fn_1_1D1E4(s32 id);
s32 fn_1_1D270(s32 id);
void fn_1_1D364(s32 id, M779_VECTOR *out);
M779_TREE *fn_1_1D494(M779_TREE *map, s16 del);
M779_TREE *fn_1_1D510(M779_TREE *map, s16 del);
M779_TREE *fn_1_1D594(M779_TREE *map, s16 del);
void fn_1_1D610(M779_TREENODE **result, M779_TREE *map, s32 *key);
M779_TREEPAIR *fn_1_1D71C(M779_TREE *map, s32 *key);
u8 fn_1_1D844(M779_TREE *map, s32 *key);
void fn_1_1D988(M779_TREENODE **result, M779_TREE *map, s32 *key);
void fn_1_1DA94(M779_TREE *map, M779_TREENODE *node);
void *fn_1_1DEF4(void *tree);
void *fn_1_1DEFC(void *tree);
void fn_1_1DF00(M779_INSRESULT *result, M779_TREE *map, M779_TREEPAIR *pair);
void fn_1_1E054(M779_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1E094(M779_TREE *map, M779_TREENODE *node);
void *fn_1_1E4F4(void *tree);
void *fn_1_1E4FC(void *tree);
void fn_1_1E500(M779_INSRESULT *result, M779_TREE *map, M779_TREEPAIR *pair);
void fn_1_1E654(M779_TREE *map, u8 *comp, u8 *alloc);
M779_TREENODE *fn_1_1E694(M779_TREE *map, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair);
M779_TREENODE *fn_1_1E7FC(M779_TREE *map, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair);
void fn_1_1E964(M779_TREE *map, M779_TREENODE **it);
void *fn_1_1EAA0(void *obj, s16 del);
void fn_1_1EAFC(M779_LINKNODE *list, void (*func)(M779_LINKNODE *));
M779_LINKNODE *fn_1_1EBEC(M779_LINKNODE *node, s16 del);
void fn_1_1EC44(void *alloc);
void fn_1_1EC48(void *alloc);
void fn_1_1EC4C(void *alloc);
void fn_1_1EC50(void *alloc);
void fn_1_1EC54(void *alloc, void *ptr);
void fn_1_1EC7C(void *alloc);
void fn_1_1EC80(void *alloc, void *ptr);
void fn_1_1ECA8(void *alloc);
M779_HOOKOBJ *fn_1_1ECAC(M779_HOOKOBJ *obj);
M779_HOOKOBJ *fn_1_1ED00(M779_HOOKOBJ *obj, s16 del);
void fn_1_1ED74(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1EDB8(M779_LINKNODE *node);
M779_LINKNODE *fn_1_1EDC4(M779_LINKNODE *node, s16 del);
void fn_1_1EE28(M779_LINKNODE *node);
void fn_1_1EE4C(M779_LINKNODE *node, M779_LINKNODE *head);
void fn_1_1EE7C(M779_LINKNODE *node, M779_LINKNODE *head);
void fn_1_1EEAC(M779_LINKNODE *src, M779_LINKNODE *dst);
void fn_1_1EF34(M779_LINKNODE *list, u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *));
M779_LINKNODE *fn_1_1EFEC(u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *), M779_LINKNODE *list);
M779_LINKNODE *fn_1_1F694(M779_LINKNODE **list);
M779_LINKNODE *fn_1_1F6E8(u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *), M779_LINKNODE *a, M779_LINKNODE *b);
void fn_1_1F794(s32 ch);
u8 fn_1_1F82C(void);
void fn_1_1F8B8(void);
void fn_1_1F928(void);
s32 fn_1_1F9F0(void);
void fn_1_1FA00(void);
M779_LINKNODE *fn_1_1FA58(M779_LINKNODE *node, s16 del);
M779_MGCORE *fn_1_1FAB0(M779_MGCORE *core);
M779_MGCORE *fn_1_1FB34(M779_MGCORE *core, s16 del);
void fn_1_1FC3C(M779_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1FCC0(M779_MGCORE *core);
void fn_1_1FD28(void);
void fn_1_1FD3C(OMOBJ *obj);
u8 fn_1_1FDE0(M779_MGCORE *core);
void fn_1_1FE4C(OMOBJ *obj);
void fn_1_1FF48(s32 player);
BOOL fn_1_1FFBC(s32 player);
void fn_1_20030(void);
void fn_1_20090(void);
u8 fn_1_200F0(void);
void fn_1_2016C(void);
void fn_1_2034C(s32 mes);
void fn_1_203CC(void);
void fn_1_203F8(void);
void fn_1_20424(void);
void fn_1_20448(void);
void fn_1_2044C(M779_THREAD *thread);
void fn_1_204AC(M779_THREAD *thread);
void *fn_1_2050C(void *obj, s16 del);
void fn_1_20568(void);
void fn_1_205E8(M779_MGCORE *core);
void fn_1_205EC(M779_MODEL *model);
M779_MODEL *fn_1_20668(M779_MODEL *model, void *data);
M779_MODEL *fn_1_20704(M779_MODEL *model, u32 dataNum);
void fn_1_20748(M779_MODEL *model, u32 dataNum);
M779_MODEL *fn_1_207E8(M779_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_20884(s32 type);
M779_MODEL *fn_1_208F0(M779_MODEL *model, s32 charNo, s32 type);
M779_MODEL *fn_1_20A04(M779_MODEL *model, M779_MODEL *src);
M779_MODEL *fn_1_20AB4(M779_MODEL *model, M779_MODEL *src);
void fn_1_20B68(M779_MODEL *model, s16 id);
void fn_1_20BB0(M779_MODEL *model, u32 attr);
void fn_1_20BE8(M779_MODEL *model, u32 attr);
u32 fn_1_20C20(M779_MODEL *model);
void fn_1_20C54(M779_MODEL *model, M779_XFORMOBJ *obj);
void fn_1_20CD0(M779_MODEL *model, HuVecF *pos);
void fn_1_20D18(M779_MODEL *model, HuVecF *pos);
void fn_1_20D60(M779_MODEL *model, HuVecF *rot);
void fn_1_20DA8(M779_MODEL *model, HuVecF *rot);
void fn_1_20DF0(M779_MODEL *model, float rotY);
float fn_1_20E40(M779_MODEL *model);
void fn_1_20E7C(M779_MODEL *model, HuVecF *scale);
void fn_1_20EC4(M779_MODEL *model, float scale);
void fn_1_20F0C(M779_MODEL *model, float tpLvl);
void fn_1_20F44(M779_MODEL *model, s16 layer);
void fn_1_20F7C(M779_MODEL *model, u16 camBit);
u8 fn_1_20FB4(M779_MODEL *model, u16 camBit);
s16 fn_1_21000(M779_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_21068(M779_MODEL *model, u8 dynamic);
void fn_1_210AC(M779_MODEL *model, HuVecF *amb);
void fn_1_210F0(M779_MODEL *model, void *hookData);
MtxPtr fn_1_21110(M779_MODEL *model);
void fn_1_21130(M779_MODEL *model, Mtx mtx);
void fn_1_21198(M779_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_211DC(M779_MODEL *model, char *objName);
void fn_1_21228(M779_MODEL *model, M779_VECTOR *out);
void fn_1_212D4(M779_MODEL *model, M779_VECTOR *out, char *exclude);
M779_VECTOR *fn_1_2136C(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_21400(M779_VECTOR *vec, s16 del);
void fn_1_2148C(M779_MODEL *model, M779_VECTOR *out, M779_VECTOR *exclude);
void fn_1_21608(M779_MODEL *model);
void fn_1_21638(M779_MODEL *model, char *objName);
void fn_1_2169C(M779_MODEL *model, char *objName);
void fn_1_21700(M779_MODEL *model);
void fn_1_21730(M779_MODEL *model);
void fn_1_21760(M779_MODEL *model, char *objName);
void fn_1_21798(M779_MODEL *model);
void fn_1_217C8(M779_MODEL *model, char *objName);
void fn_1_2182C(M779_MODEL *model, char *objName);
void fn_1_2188C(M779_MODEL *model, char *objName);
void fn_1_218EC(M779_MODEL *model, char *objName);
void fn_1_21980(M779_MODEL *model, char *objName);
HuVecF *fn_1_21A14(M779_MODEL *model, char *objName, HuVecF *pos);
void fn_1_21A64(M779_MODEL *model, float time);
void fn_1_21A9C(M779_MODEL *model, float time);
void fn_1_21AD4(M779_MODEL *model, float time);
void fn_1_21B0C(M779_MODEL *model, float start, float end);
float fn_1_21B84(M779_MODEL *model);
float fn_1_21C08(M779_MODEL *model);
float fn_1_21C3C(M779_MODEL *model);
float fn_1_21C70(M779_MODEL *model);
float fn_1_21CA4(M779_MODEL *model);
float fn_1_21CD8(M779_MODEL *model);
void fn_1_21D0C(M779_MODEL *model, float speed, u8 perSecond);
void fn_1_21E14(M779_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_21EB4(M779_MODEL *model);
u8 fn_1_21F1C(M779_MODEL *model);
u8 fn_1_22044(M779_MODEL *model);
void fn_1_22088(M779_MODEL *model);
void fn_1_220B8(M779_MODEL *model);
void fn_1_220E8(M779_MODEL *model, char *objName, u32 attr);
void fn_1_22128(M779_MODEL *model, char *objName, s16 hookId);
void fn_1_22168(M779_MODEL *model);
void fn_1_22198(M779_MODEL *model, char *objName, s16 id);
void fn_1_221EC(void);
void fn_1_22200(void);
char **fn_1_22214(M779_VECTOR *vec, char **pos);
void fn_1_222A4(M779_MT *mt, u32 seed);
void fn_1_22318(M779_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_224DC(M779_MT *mt);
s32 fn_1_22668(M779_MT *mt);
float fn_1_22800(M779_MT *mt);
float fn_1_229C4(M779_MT *mt);
float fn_1_22B88(M779_MT *mt);
double fn_1_22D5C(M779_MT *mt);
float fn_1_230D4(M779_MT *mt);
void fn_1_232A4(u32 seed);
s32 fn_1_232D4(void);
s32 fn_1_232FC(s32 max);
float fn_1_23358(void);
float fn_1_23380(float max);
float fn_1_233B8(float min, float max);
void fn_1_23408(void);
/* ---- game.c types ---- */

/* A falling item (0x50, in the list at lbl_1_bss_10). */
typedef struct M779_ITEM_s {
    M779_LINKNODE node; /* 0x00 */
    M779_PTMF state; /* 0x08 */
    u8 alive; /* 0x14: can still be caught */
    u8 dead; /* 0x15 */
    u8 side; /* 0x16: 0 right hook, 1 left hook */
    u8 pad17;
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    u8 pad3C[8];
    float tpLvl; /* 0x44 */
    u8 pad48[4];
    M779_MODEL model; /* 0x4C */
    u8 pad4E[2];
} M779_ITEM;

/* The item dropper (0x18, lbl_1_bss_20 points at it): a listener with the four item models. */
typedef struct M779_DROPPER_s {
    M779_LISTENER listener; /* 0x00 */
    M779_MODEL models[4]; /* 0x10: left, right items and their shadows (?) */
} M779_DROPPER;

/* The sprite bank (0x18, lbl_1_bss_1C): the drop and star particle textures. */
typedef struct M779_SPRITES_s {
    M779_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[2]; /* 0x10 */
} M779_SPRITES;

/* A particle effect (0x10), in one of the lists at lbl_1_bss_444, 45C or 474. */
typedef struct M779_EFFECT_s {
    M779_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    s32 unkC; /* 0x0C */
} M779_EFFECT;

typedef M779_EFFECT M779_SPLASH; /* an item landing in the water */
typedef M779_EFFECT M779_CATCHFX; /* sparkles for a caught item */
typedef M779_EFFECT M779_SPLASH2; /* spray from a jet */

extern M779_SPRITES *lbl_1_bss_1C;

/* bind2nd(less<s32>(), *pivot) and its negation for the group-order sort's partitions. */
typedef struct M779_PIVOT_s {
    u8 op;
    s32 *pivot;
} M779_PIVOT;

/* The pool stage (0x18, lbl_1_bss_18): two models that shake when an item lands. */
typedef struct M779_SPLASHMAN_s {
    M779_LISTENER listener; /* 0x00 */
    M779_MODEL model; /* 0x10 */
    M779_MODEL model2; /* 0x12 */
    s32 shake; /* 0x14: frames left */
} M779_SPLASHMAN;

/* A waving flag with a swimmer's character on it (0xF9C): an 18 by 18 mesh drawn in a model hook. */
typedef struct M779_FLAG_s {
    M779_LISTENER listener; /* 0x00 */
    M779_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF vel; /* 0x34 */
    HuVecF verts[18][18]; /* 0x40 */
    float w; /* 0xF70 */
    float unkF74; /* 0xF74 */
    float h; /* 0xF78 */
    u8 active; /* 0xF7C */
    u8 padF7D[3];
    s32 delay; /* 0xF80 */
    float speed; /* 0xF84 */
    float bob; /* 0xF88 */
    float bobAng; /* 0xF8C */
    s32 waveDelay; /* 0xF90 */
    float waveAmp; /* 0xF94 */
    float wavePhase; /* 0xF98 */
} M779_FLAG;

/* A swimmer (0xA4, in the list at lbl_1_bss_498). */
typedef struct M779_SWIMMER_s {
    M779_LINKNODE node; /* 0x00 */
    HuVecF pos; /* 0x08 */
    M779_PTMF state; /* 0x14 */
    s32 playerNo; /* 0x20 */
    s32 charNo; /* 0x24 */
    s32 team; /* 0x28 */
    u8 first; /* 0x2C: uses the main stick */
    u8 pad2D[3];
    s32 padNo; /* 0x30: -1 for the computer */
    s32 motNo; /* 0x34 */
    s32 comDif; /* 0x38 */
    HuVecF vel; /* 0x3C */
    HuVecF scale; /* 0x48 */
    float rotY; /* 0x54 */
    float rotTarget; /* 0x58 */
    u8 pad5C[4];
    float speed; /* 0x60 */
    s32 timer; /* 0x64 */
    M779_MODEL model; /* 0x68 */
    u8 out; /* 0x6A */
    u8 done; /* 0x6B */
    u8 win; /* 0x6C */
    u8 pad6D[3];
    s32 aiMode; /* 0x70 */
    s32 aiTimer; /* 0x74 */
    s32 idleTime; /* 0x78 */
    s32 delay; /* 0x7C */
    s32 diveTimer; /* 0x80 */
    HuVecF target; /* 0x84 */
    s32 frame; /* 0x90 */
    M779_VECTOR mots; /* 0x94: vector<s16> */
    M779_FLAG *flag; /* 0xA0 */
} M779_SWIMMER;

/* A water jet (0x50, in the list at lbl_1_bss_1E8). */
typedef struct M779_JET_s {
    M779_LINKNODE node; /* 0x00 */
    M779_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    u8 pad3C[8];
    float tpLvl; /* 0x44 */
    float scale; /* 0x48 */
    M779_MODEL model; /* 0x4C */
    s16 hookMdl; /* 0x4E: draws the ring on the water */
} M779_JET;

/* The jet launcher (0x14, lbl_1_bss_34). */
typedef struct M779_JETS_s {
    M779_LISTENER listener; /* 0x00 */
    M779_MODEL model; /* 0x10 */
    u8 pad12[2];
} M779_JETS;


extern M779_JETS *lbl_1_bss_34;

/* The four hooks' controller (0x20, lbl_1_bss_38). */
typedef struct M779_HOOKS_s {
    M779_LISTENER listener; /* 0x00 */
    M779_MODEL model; /* 0x10: the item model the hooks carry */
    u8 pad12[2];
    s32 state; /* 0x14 */
    s32 timer; /* 0x18 */
    s32 wait; /* 0x1C */
} M779_HOOKS;

/* One hook (0xC0, in the list at lbl_1_bss_39C): a crane at a corner of the pool. */
typedef struct M779_HOOK_s {
    M779_LINKNODE node; /* 0x00 */
    M779_VECTOR mots; /* 0x08: vector<s16> of the base's joint motions */
    M779_PTMF state; /* 0x14 */
    s32 motNo; /* 0x20 */
    M779_MODEL base; /* 0x24 */
    M779_MODEL itemL; /* 0x26: on itemhook_L */
    M779_MODEL itemR; /* 0x28: on itemhook_R */
    M779_MODEL arm; /* 0x2A */
    s16 ringMdl; /* 0x2C */
    u8 pad2E[2];
    s32 index; /* 0x30 */
    HuVecF ofs; /* 0x34: how far it has swung out */
    HuVecF pos; /* 0x40 */
    HuVecF drawPos; /* 0x4C */
    HuVecF rot; /* 0x58 */
    float targetAng; /* 0x64 */
    float baseAng; /* 0x68 */
    float bob; /* 0x6C */
    s32 frame; /* 0x70 */
    s32 dropStep; /* 0x74 */
    u8 showItems; /* 0x78 */
    u8 pad79[3];
    float itemTp; /* 0x7C */
    s32 mode; /* 0x80 */
    s32 timer; /* 0x84 */
    float turnSpeed; /* 0x88 */
    u8 flag8C; /* 0x8C */
    u8 flag8D; /* 0x8D */
    u8 pad8E[2];
    HuVecF hookL0; /* 0x90 */
    HuVecF hookR0; /* 0x9C */
    HuVecF hookL; /* 0xA8 */
    HuVecF hookR; /* 0xB4 */
} M779_HOOK;

extern M779_HOOKS *lbl_1_bss_38;

/* The camera (0x78, lbl_1_bss_3C): the opening motion, then a fixed view over the pool,
 * with a shadow scene and a debug camera. */
typedef struct M779_CAMOBJ_s {
    M779_LISTENER listener; /* 0x00 */
    M779_CAMERA cam; /* 0x10 */
    s32 unk34; /* 0x34 */
    M779_PTMF state; /* 0x38 */
    s32 unk44; /* 0x44 */
    s16 motion; /* 0x48: the opening camera motion's model, -1 when none */
    u8 pad4A[2];
    M779_SHADOW *shadow; /* 0x4C */
    M779_DEBUGCAM debug; /* 0x50 */
} M779_CAMOBJ;

extern M779_CAMOBJ *lbl_1_bss_3C;

extern M779_SPLASHMAN *lbl_1_bss_18;
extern M779_DROPPER *lbl_1_bss_20;
extern M779_LINKNODE lbl_1_bss_4DC; /* lib.c: the listener list */

/* The minigame object (0x3A0): core, script thread, object manager and the timer. */
typedef struct M779_GAME_s {
    M779_MGCORE core; /* 0x000 */
    M779_THREAD thread; /* 0x030 */
    M779_GOBJMAN man; /* 0x368 */
    M779_TIMER timer; /* 0x398 */
    u8 noResult; /* 0x39C: flag 0x30005 */
} M779_GAME;

/* Game functions used before their definitions are written. */

/* Game and post functions the library calls (m777 names: 2D58, 2CC, 380, 247A0, 24974). */
HuVecF *fn_1_23E78(HuVecF *dir, HuVecF *up);
float fn_1_23F14(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_23FB8(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M779_SHADOW *fn_1_24224(M779_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M779_SHADOW *fn_1_2443C(M779_SHADOW *shadow, s16 del);
void fn_1_244D0(M779_SHADOW *shadow);
void fn_1_244E4(M779_SHADOW *shadow);
void fn_1_244F8(M779_SHADOW *shadow, u8 half);
void fn_1_24554(M779_SHADOW *shadow, GXColor *col);
void fn_1_245E4(M779_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_24678(M779_SHADOW *shadow, float lvl);
void fn_1_246B4(M779_SHADOW *shadow, HuVecF *dir);
void fn_1_246E8(M779_SHADOW *shadow, M779_VECTOR *src, u16 mask);
void fn_1_24888(M779_SHADOW *shadow, u32 point, u16 mask);
void fn_1_24938(M779_SHADOW *shadow, u32 id, u16 mask);
void fn_1_249F0(M779_SHADOW *shadow, M779_VECTOR *ids, u16 mask);
void fn_1_24A9C(M779_SHADOW *shadow, u32 id, u16 mask);
void fn_1_24B60(M779_SHADOW *shadow, M779_VECTOR *ids, u16 mask);
void fn_1_24D00(M779_SHADOW *shadow);
void fn_1_250DC(void *unused);
M779_VECTOR *fn_1_250E0(M779_VECTOR *vec);
M779_VECTOR *fn_1_25110(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_251A4(M779_VECTOR *vec);
M779_VECTOR *fn_1_251D4(M779_VECTOR *vec, s16 del);
void fn_1_25260(M779_VECTOR *vec, u32 *pos, M779_ITER *first, M779_ITER *last, u8 *tag);
void fn_1_25758(M779_VECTOR *vec, u32 *pos, M779_ITER *first, M779_ITER *last, u8 *tag);
M779_VECTOR *fn_1_25C50(M779_VECTOR *vec, M779_VECTOR *src);
void fn_1_25CCC(M779_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
M779_SCOREBOX *fn_1_25E68(M779_SCOREBOX *box, s32 w, s32 h);
M779_SCOREBOX *fn_1_25F24(M779_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M779_SCOREBOX *fn_1_25FD8(M779_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_260BC(M779_SCOREBOX *box);
M779_SCOREBOX *fn_1_26154(M779_SCOREBOX *box, s16 del);
float fn_1_261B8(M779_SCOREBOX *box);
float fn_1_261C0(M779_SCOREBOX *box);
float fn_1_2628C(M779_SCOREBOX *box);
s32 fn_1_262E4(M779_SCOREBOX *box);
void fn_1_26354(M779_SCOREBOX *box, float x, float y);
void fn_1_265A8(M779_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_26610(M779_SCOREBOX *box, s32 x);
void fn_1_2664C(M779_SCOREBOX *box, s32 x);
void fn_1_2668C(M779_SCOREBOX *box, s32 y);
void fn_1_266CC(M779_SCOREBOX *box, s32 y);
void fn_1_2670C(M779_SCOREBOX *box, s32 charNo);
void fn_1_2674C(M779_SCOREBOX *box, float tpLvl);
void fn_1_2811C(void);
s32 fn_1_28120(void);
M779_THREAD *fn_1_28144(M779_THREAD *th, u32 stackSize);
M779_THREAD *fn_1_281C0(M779_THREAD *th, s16 del);
u8 fn_1_28224(M779_THREAD *th);
s32 fn_1_2826C(M779_THREAD *th, s32 value);
s32 fn_1_282F0(M779_THREAD *th, s32 value);
void *fn_1_28350(void *arg);
M779_OSTHREAD *fn_1_2A218(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M779_OSTHREAD *fn_1_2A2A0(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2A31C(M779_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M779_OSTHREAD *fn_1_2A3E0(M779_OSTHREAD *th, s16 del);
u32 fn_1_2A4F8(M779_OSTHREAD *th);
BOOL fn_1_2A598(u32 *stack, s32 mode);
void fn_1_2A60C(u32 *stack, u32 words);
M779_TIMER *fn_1_2A658(M779_TIMER *timer, s32 type);
M779_TIMER *fn_1_2A6F0(M779_TIMER *timer, s16 del);
void fn_1_2A744(M779_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2A78C(M779_TIMER *timer);
void fn_1_2A7BC(M779_TIMER *timer, float x, float y);
void fn_1_2A7FC(M779_TIMER *timer, s32 x, s32 y);
void fn_1_2A8AC(M779_TIMER *timer, float *x, float *y);
void fn_1_2A8EC(M779_TIMER *timer, s32 offType);
void fn_1_2A970(M779_TIMER *timer);
void fn_1_2A9A0(M779_TIMER *timer);
void fn_1_2A9CC(M779_TIMER *timer);
void fn_1_2A9FC(M779_TIMER *timer);
u8 fn_1_2AA38(M779_TIMER *timer);
void fn_1_2AA78(M779_TIMER *timer, s32 recordTime);
void fn_1_2AAC4(M779_TIMER *timer, u8 r, u8 g, u8 b);
M779_SPRMAN *fn_1_283AC(M779_SPRMAN *man);
M779_SPRMAN *fn_1_28458(M779_SPRMAN *man, s16 del);
void fn_1_284F8(M779_SPRMAN *man);
void fn_1_28610(HUSPRITE *sp);
M779_SPR2D *fn_1_287BC(M779_SPR2D *spr, u32 dataNum, s32 prio);
M779_SPR2D *fn_1_28870(M779_SPR2D *spr, GXColor *color, float w, float h, s32 prio);
M779_SPR2D *fn_1_28984(M779_SPR2D *spr, M779_SPR2D *src);
void fn_1_28A7C(M779_SPR2D *spr);
M779_SPR2D *fn_1_28B98(M779_SPR2D *spr, s16 del);
float fn_1_28CCC(M779_SPR2D *spr);
float fn_1_28CDC(M779_SPR2D *spr);
float fn_1_28CEC(M779_SPR2D *spr);
s32 fn_1_28CF4(M779_SPR2D *spr);
void fn_1_28CFC(M779_SPR2D *spr, u32 dataNum, u8 setSize);
void fn_1_28E0C(M779_SPR2D *spr, s32 bmpNo);
void fn_1_28E14(M779_SPR2D *spr, float u0, float u1, float v0, float v1);
void fn_1_28E28(M779_SPR2D *spr, GXColor *color);
void fn_1_28E4C(M779_SPR2D *spr, u8 r, u8 g, u8 b, u8 a);
void fn_1_28E60(M779_SPR2D *spr, float x, float y);
void fn_1_28E6C(M779_SPR2D *spr, float w, float h);
void fn_1_28E78(M779_SPR2D *spr, float scale);
void fn_1_28E84(M779_SPR2D *spr, float sx, float sy);
void fn_1_28E90(M779_SPR2D *spr, float alpha, float sec);
void fn_1_28F48(float alpha, float sec);
float fn_1_28FFC(void);
void fn_1_2900C(M779_SPR2D *spr);
BOOL fn_1_29038(M779_SPR2D *a, M779_SPR2D *b);
void fn_1_29058(void);
void fn_1_29188(M779_SPR2D *spr);
void *fn_1_2956C(void *obj, s16 del);
void fn_1_295C8(M779_EASE *ease, float to, s32 num);
void fn_1_2960C(M779_EASE *ease, float from, float to, s32 num);
float fn_1_29640(M779_EASE *ease);
void fn_1_29720(M779_VECTOR *vec);
M779_SPR2D **fn_1_29924(M779_SPR2D **first, M779_SPR2D **last, M779_SPR2D **out, M779_SPR2D **value);
M779_SPR2D **fn_1_29958(M779_SPR2D **first, M779_SPR2D **last, M779_SPR2D **out);
void fn_1_2999C(M779_SPR2D **first, M779_SPR2D **last, M779_SPRLESS less);
void fn_1_29D7C(M779_SPR2D **a, M779_SPR2D **b, M779_SPR2D **c, M779_SPRLESS less);
void fn_1_29E9C(M779_SPR2D **first, M779_SPR2D **last, M779_SPRLESS less);
void fn_1_29F58(void);
M779_VECTOR *fn_1_2A050(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_2A0E4(M779_VECTOR *vec, s16 del);
M779_SPR2D **fn_1_2A170(M779_VECTOR *vec, M779_SPR2D **first, M779_SPR2D **last);
M779_ICONROW *fn_1_267C0(M779_ICONROW *row, s32 num, u32 *dataNums);
M779_VECTOR *fn_1_26878(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_268D8(M779_VECTOR *vec, s16 del);
M779_ICONROW *fn_1_26930(M779_ICONROW *row, s32 num, s32 charNo, u32 *dataNums);
M779_ICONROW *fn_1_269F0(M779_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums);
void fn_1_26AB8(M779_ICONROW *row, s32 num, u32 *dataNums);
M779_ICON *fn_1_26BE8(M779_ICON *icon, s16 del);
M779_ICONROW *fn_1_26C4C(M779_ICONROW *row, s16 del);
s32 fn_1_26CF0(M779_ICONROW *row);
s32 fn_1_26CF8(M779_ICONROW *row, s32 n);
s32 fn_1_26E24(M779_ICONROW *row);
s32 fn_1_26F54(M779_ICONROW *row);
void fn_1_27084(M779_ICONROW *row, float x, float y);
BOOL fn_1_27214(M779_ICONROW *row);
BOOL fn_1_27230(M779_ICONROW *row);
void fn_1_27244(void);
void fn_1_2727C(void);
void fn_1_272B4(M779_ICONROW *row);
void fn_1_273A0(M779_VECTOR *vec, M779_ICON *pos, u32 num, M779_ICON *value);
void fn_1_27CE0(M779_VECTOR *vec, u32 num);
void fn_1_27F2C(M779_VECTOR *vec);
M779_VECTOR *fn_1_27FAC(M779_VECTOR *vec, s16 del);
M779_DROPPER *fn_1_0(M779_DROPPER *drop);
M779_MODEL *fn_1_110(M779_MODEL *model, s16 del);
M779_DROPPER *fn_1_170(M779_DROPPER *drop, s16 del);
void fn_1_2A0(M779_DROPPER *drop);
void fn_1_2D0(M779_DROPPER *drop, HuVecF *pos, u8 side);
void fn_1_378(M779_LISTENER *obj, s32 ch);
M779_ITEM *fn_1_3A0(M779_ITEM *item, M779_MODEL *src, M779_MODEL *unused, HuVecF *pos, u8 side);
M779_LINKNODE *fn_1_564(M779_LINKNODE *node, s16 del);
M779_ITEM *fn_1_5BC(M779_ITEM *item, s16 del);
void fn_1_640(void);
void fn_1_72C(void);
void fn_1_75C(M779_ITEM *item);
void fn_1_7F4(M779_ITEM *item);
void fn_1_91C(M779_ITEM *item);
void fn_1_AE0(M779_ITEM *item);
void fn_1_B74(M779_ITEM *item);
BOOL fn_1_CB0(HuVecF *pos, HuVecF *out);
BOOL fn_1_F78(HuVecF *pos, HuVecF *out);
M779_DROPPER *fn_1_1094(M779_DROPPER *drop, s16 del);
M779_LISTENER *fn_1_10F0(M779_LISTENER *obj, s16 del);
M779_LINKNODE *fn_1_115C(M779_LINKNODE *node, s16 del);
void fn_1_11B4(void);
double fn_1_11B8(double sec);
float fn_1_11CC(float sec);
void fn_1_11E0(M779_LINKNODE *head, void (*func)(void *));
void fn_1_1240(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_12A0(void);
M779_LINKNODE *fn_1_12F8(M779_LINKNODE *node, s16 del);
float fn_1_1350(float a, float b);
float fn_1_1408(float a, float b, float max);
double fn_1_156C(HuVecF *a, HuVecF *b);
double fn_1_159C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
u8 fn_1_16EC(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
double fn_1_18DC(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
M779_GAME *fn_1_1D40(M779_GAME *game);
M779_GAME *fn_1_1DB4(M779_GAME *game, s16 del);
void fn_1_1E4C(M779_GAME *game);
void fn_1_1FD8(M779_GAME *game);
void fn_1_2014(M779_GAME *game);
void fn_1_2174(M779_GAME *game);
u8 fn_1_2238(M779_GAME *game);
void fn_1_229C(void);
s32 fn_1_22C0(s32 sec);
void fn_1_22C8(void);
void fn_1_2344(M779_THREAD *th, s32 value);
void fn_1_234C(M779_THREAD *th, s16 del);
M779_JETS *fn_1_2354(M779_JETS *jets);
M779_JETS *fn_1_2564(M779_JETS *jets, s16 del);
void fn_1_2628(M779_JETS *jets);
void fn_1_2658(M779_JETS *jets, HuVecF *pos, float ang);
void fn_1_26B8(M779_LISTENER *obj, s32 ch);
M779_JET *fn_1_2720(M779_JET *jet, M779_MODEL *src, HuVecF *pos, float ang);
M779_LINKNODE *fn_1_29AC(M779_LINKNODE *node, s16 del);
M779_JET *fn_1_2A04(M779_JET *jet, s16 del);
void fn_1_2A90(void);
void fn_1_2B84(void);
void fn_1_2BB4(M779_JET *jet);
void fn_1_2C54(M779_JET *jet);
void fn_1_2D14(M779_JET *jet);
void fn_1_2F1C(M779_JET *jet);
void fn_1_2FBC(M779_JET *jet);
void fn_1_3008(M779_JET *jet);
void fn_1_30CC(void);
BOOL fn_1_30D0(HuVecF *pos, HuVecF *out);
BOOL fn_1_32E4(HuVecF *pos, HuVecF *out);
void fn_1_3400(void);
void fn_1_34A8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_34F0(M779_JET *jet, Mtx *mtx);
void fn_1_3520(M779_JET *jet, Mtx *mtx);
M779_JETS *fn_1_37BC(M779_JETS *jets, s16 del);
void fn_1_3818(M779_LINKNODE *head, void (*func)(void *));
void fn_1_3878(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_38D8(void);
M779_LINKNODE *fn_1_3930(M779_LINKNODE *node, s16 del);
M779_HOOKS *fn_1_3988(M779_HOOKS *hooks);
M779_HOOKS *fn_1_3CA8(M779_HOOKS *hooks, s16 del);
void fn_1_3D6C(HuVecF *out);
void fn_1_3E24(void);
void fn_1_43B4(M779_HOOKS *hooks);
void fn_1_4B24(M779_LISTENER *obj, s32 ch);
M779_HOOK *fn_1_4B4C(M779_HOOK *hook, M779_MODEL *item, const HuVecF *pos, s32 index);
M779_VECTOR *fn_1_4EB0(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_4F44(M779_VECTOR *vec, s16 del);
M779_HOOK *fn_1_4FD0(M779_HOOK *hook, s16 del);
s16 fn_1_5124(M779_HOOK *hook, u32 dataNum);
void fn_1_51BC(void);
void fn_1_5350(void);
void fn_1_5380(M779_HOOK *hook);
void fn_1_53CC(M779_HOOK *hook);
void fn_1_55B8(M779_HOOK *hook, s32 no, u8 once);
void fn_1_5674(M779_HOOK *hook);
void fn_1_580C(M779_HOOK *hook);
void fn_1_5C58(M779_HOOK *hook);
void fn_1_5D14(M779_HOOK *hook);
void fn_1_5E48(M779_HOOK *hook);
void fn_1_60C4(M779_HOOK *hook);
void fn_1_6308(M779_HOOK *hook);
void fn_1_65F8(M779_HOOK *hook);
void fn_1_6818(HU3D_MODEL *model, Mtx *mtx);
void fn_1_6860(M779_HOOK *hook, Mtx *mtx);
void fn_1_6890(M779_HOOK *hook, Mtx *mtx);
M779_HOOKS *fn_1_6B1C(M779_HOOKS *hooks, s16 del);
M779_VECTOR *fn_1_6B78(M779_VECTOR *vec, s16 del);
M779_LINKNODE *fn_1_6BFC(M779_LINKNODE *node, s16 del);
s16 *fn_1_6C54(M779_VECTOR *vec, u32 i);
void fn_1_6CCC(M779_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_707C(M779_VECTOR *vec, u32 num);
M779_LINKNODE *fn_1_71A4(M779_LINKNODE *node, s16 del);
void fn_1_71FC(M779_LINKNODE *head, void (*func)(void *));
void fn_1_725C(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_72BC(void);
void fn_1_73A8(void);
M779_CAMOBJ *fn_1_7428(M779_CAMOBJ *cam);
M779_CAMOBJ *fn_1_755C(M779_CAMOBJ *cam, s16 del);
void fn_1_7628(M779_CAMOBJ *cam);
void fn_1_76E8(M779_CAMOBJ *cam);
M779_VECTOR *fn_1_7844(M779_VECTOR *vec, s16 del);
M779_VECTOR *fn_1_78D8(M779_VECTOR *vec, s16 del);
void fn_1_7964(M779_CAMOBJ *cam);
void fn_1_7968(M779_CAMOBJ *cam);
void fn_1_796C(M779_CAMOBJ *cam);
void fn_1_7A64(M779_CAMOBJ *cam);
void fn_1_7AA8(M779_CAMOBJ *cam, s32 ch);
void fn_1_7BE0(M779_CAMOBJ *cam);
void fn_1_7D58(M779_CAMOBJ *cam);
void fn_1_7DCC(M779_CAMOBJ *cam);
M779_CAMOBJ *fn_1_7E04(M779_CAMOBJ *cam, s16 del);
M779_VECTOR *fn_1_7E60(M779_VECTOR *vec, s16 del);
void fn_1_7EE4(M779_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_829C(void);
M779_FITTARGET *fn_1_82D8(M779_FITTARGET *t);
M779_SPRITES *fn_1_82DC(M779_SPRITES *spr);
M779_SPRITES *fn_1_83C0(M779_SPRITES *spr, s16 del);
ANIMDATA *fn_1_8494(s32 no);
void fn_1_84CC(M779_SPRITES *spr, s32 ch);
void fn_1_84E4(M779_SPRITES *spr);
M779_SPLASH2 *fn_1_850C(M779_SPLASH2 *fx, HuVecF *pos);
M779_LINKNODE *fn_1_8600(M779_LINKNODE *node, s16 del);
M779_EFFECT *fn_1_8658(M779_EFFECT *eff, s16 del);
void fn_1_86C0(void);
void fn_1_8790(void);
void fn_1_87C0(M779_EFFECT *eff);
void fn_1_8844(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M779_SPLASH *fn_1_8A9C(M779_SPLASH *fx, HuVecF *pos);
M779_LINKNODE *fn_1_8B90(M779_LINKNODE *node, s16 del);
M779_EFFECT *fn_1_8BE8(M779_EFFECT *eff, s16 del);
void fn_1_8C50(void);
void fn_1_8D20(void);
void fn_1_8D50(M779_EFFECT *eff);
void fn_1_8DD4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M779_CATCHFX *fn_1_9074(M779_CATCHFX *fx, HuVecF *pos);
M779_LINKNODE *fn_1_916C(M779_LINKNODE *node, s16 del);
M779_EFFECT *fn_1_91C4(M779_EFFECT *eff, s16 del);
void fn_1_922C(void);
void fn_1_92FC(void);
void fn_1_932C(M779_EFFECT *eff);
void fn_1_93B0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void *fn_1_9684(void *obj, s16 del);
void fn_1_96E0(M779_LINKNODE *head, void (*func)(void *));
void fn_1_9740(M779_LINKNODE *head, void (*func)(void *));
void fn_1_97A0(M779_LINKNODE *head, void (*func)(void *));
void fn_1_9800(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_9860(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_98C0(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_9920(void);
M779_LINKNODE *fn_1_99D0(M779_LINKNODE *head, s16 del);
M779_LINKNODE *fn_1_9A28(M779_LINKNODE *head, s16 del);
M779_LINKNODE *fn_1_9A80(M779_LINKNODE *head, s16 del);
M779_SPLASHMAN *fn_1_9AD8(M779_SPLASHMAN *man);
M779_SPLASHMAN *fn_1_9C08(M779_SPLASHMAN *man, s16 del);
void fn_1_9CEC(M779_SPLASHMAN *man);
void fn_1_9D34(M779_SPLASHMAN *man);
void fn_1_9E20(M779_SPLASHMAN *man, s32 ch);
void *fn_1_9E48(void *obj, s16 del);
M779_FLAG *fn_1_9EA4(M779_FLAG *flag, s32 charNo);
M779_FLAG *fn_1_A0F4(M779_FLAG *flag, s16 del);
void fn_1_A1AC(M779_FLAG *flag);
void fn_1_A304(M779_FLAG *flag, Mtx *view);
void fn_1_A598(M779_FLAG *flag);
void fn_1_A6BC(M779_FLAG *flag);
void fn_1_A854(M779_FLAG *flag);
void fn_1_AC4C(M779_FLAG *flag, HuVecF *pos, HuVecF *rot);
M779_FLAG *fn_1_AD80(M779_FLAG *flag, s16 del);
void fn_1_AE00(HuVecF *out, s32 no);
void fn_1_AEB4(void);
M779_SWIMMER *fn_1_AF58(M779_SWIMMER *sw, s32 playerNo, s32 team, u8 first);
M779_SWIMMER *fn_1_B318(M779_SWIMMER *sw, s16 del);
s16 fn_1_B41C(M779_SWIMMER *sw, u32 dataNum);
void fn_1_B498(void);
void fn_1_B544(M779_SWIMMER *sw);
void fn_1_B56C(M779_SWIMMER *sw);
BOOL fn_1_B594(u8 noResult);
void fn_1_B6E0(u8 noResult);
void fn_1_B930(void);
void fn_1_B9D8(void);
void fn_1_BA60(HuVecF *out);
u8 fn_1_BB14(HuVecF *out, HuVecF *pos);
void fn_1_BD3C(M779_SWIMMER *sw);
void fn_1_BE44(M779_SWIMMER *sw);
u8 fn_1_BEC0(void);
void fn_1_BF54(M779_SWIMMER *sw);
void fn_1_BF98(M779_SWIMMER *sw);
void fn_1_BFDC(M779_SWIMMER *sw);
void fn_1_C00C(M779_SWIMMER *sw);
void fn_1_C03C(M779_SWIMMER *sw);
void fn_1_C094(M779_SWIMMER *sw);
void fn_1_C13C(M779_SWIMMER *sw);
void fn_1_C4CC(M779_SWIMMER *sw, s32 no, u8 once);
void fn_1_C580(M779_SWIMMER *sw);
void fn_1_C658(M779_SWIMMER *sw);
void fn_1_CE50(M779_SWIMMER *sw);
void fn_1_D1F8(M779_SWIMMER *sw);
void fn_1_D36C(M779_SWIMMER *sw);
void fn_1_D4A8(M779_SWIMMER *sw);
u8 fn_1_D4D8(M779_SWIMMER *sw, HuVecF *stick);
void fn_1_D71C(M779_SWIMMER *sw, HuVecF *out);
void fn_1_D890(M779_SWIMMER *sw);
u8 fn_1_D9CC(M779_SWIMMER *sw, HuVecF *out);
void fn_1_E078(M779_SWIMMER *sw, HuVecF *out);
void **fn_1_E344(void **ptr, s16 del);
M779_LINKNODE *fn_1_E3C0(M779_LINKNODE *head, s16 del);
void fn_1_E418(void);
M779_LINKNODE *fn_1_E4A4(M779_LINKNODE *head, s16 del);
void fn_1_E4FC(M779_LINKNODE *head, void (*func)(void *));
void fn_1_E55C(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *));
void fn_1_E5BC(s32 *order, s32 num);
void fn_1_E670(s32 *out);
void fn_1_E74C(s32 *out);
void fn_1_E828(s32 *out);
void fn_1_E904(s32 *order);
void fn_1_E9C0(s32 *first, s32 *last);
void fn_1_EC24(s32 *a, s32 *b, s32 *c);
s32 *fn_1_ED14(s32 *first, s32 *last, M779_PIVOT *pred);
s32 *fn_1_F040(s32 *first, s32 *last, M779_PIVOT *pred);
void fn_1_F428(s32 *first, s32 *last);
#endif

s32 fn_1_13824(void *ptmf);
s32 fn_1_13854(void *a, void *b);
