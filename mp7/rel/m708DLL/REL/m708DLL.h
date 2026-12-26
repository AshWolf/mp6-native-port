#ifndef M708DLL_H
#define M708DLL_H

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
typedef struct M708_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M708_PANINFO;

typedef struct M708_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M708_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M708_FILE_s {
    u8 data[0x50];
} M708_FILE;
extern M708_FILE __files[];
#define M708_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M708_TREENODE_s {
    struct M708_TREENODE_s *left; /* 0x00 */
    struct M708_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M708_TREENODE;

typedef struct M708_TREE_s {
    u32 size; /* 0x00 */
    M708_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M708_TREENODE *leftmost; /* 0x0C */
} M708_TREE;

typedef struct M708_TREEPAIR_s {
    u32 key;
    void *value;
} M708_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M708_MEMBLOCK_s {
    struct M708_MEMBLOCK_s *next; /* 0x00 */
    struct M708_MEMBLOCK_s *prev; /* 0x04 */
    struct M708_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M708_MEMBLOCK;

typedef struct M708_MEMMAN_s {
    M708_MEMBLOCK *freeList; /* 0x00 */
    M708_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M708_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M708_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M708_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M708_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M708_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_4C0); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M708_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M708_TAGPT_s *next; /* 0x18 */
} M708_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M708_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M708_FITVIEW;

typedef struct M708_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M708_FITTARGET;

typedef struct M708_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M708_VECTOR pts; /* 0x34: HuVecF */
    M708_VECTOR rad; /* 0x40: float */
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
} M708_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M708_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M708_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M708_SET_s {
    u32 size; /* 0x00 */
    M708_TREENODE *root; /* 0x04: the header node's left */
    M708_TREENODE *leftmost; /* 0x08 */
} M708_SET;

typedef struct M708_CHNODE_s {
    struct M708_CHNODE_s *left; /* 0x00 */
    struct M708_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M708_SET set; /* 0x10 */
} M708_CHNODE;

typedef struct M708_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M708_EVMSG;

typedef struct M708_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M708_EVENT;

typedef struct M708_EVQUEUE_s {
    M708_VECTOR events; /* 0x00: M708_EVENT */
    u8 comp; /* 0x0C */
} M708_EVQUEUE;

typedef struct M708_BROADCASTER_s {
    M708_TREE channels; /* 0x00 */
    M708_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M708_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M708_EVRECV_s {
    void **vtbl;
} M708_EVRECV;

typedef struct M708_EVFUNC_s {
    u8 (*func)(M708_EVRECV *recv, M708_EVMSG *msg);
    M708_EVMSG *msg;
} M708_EVFUNC;

typedef struct M708_INSRESULT_s {
    void *node;
    u8 inserted;
} M708_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M708_CHPAIR_s {
    s32 ch;
    M708_SET set;
} M708_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M708_DEBUGCAM_s {
    M708_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M708_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M708_LINKNODE_s {
    struct M708_LINKNODE_s *prev; /* 0x00 */
    struct M708_LINKNODE_s *next; /* 0x04 */
} M708_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M708_LISTENER_s {
    M708_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M708_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M708_SHADOW_s {
    M708_LISTENER listener; /* 0x00 */
    M708_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M708_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M708_VECTOR points[16]; /* 0x104: extra M708_TAGPT pointers for the next update */
} M708_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M708_ITER_s {
    u32 *p;
    u32 pad;
} M708_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M708_GOBJMAN_s {
    M708_TREE lists; /* 0x00: map<s32, M708_LINKNODE *> */
    M708_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M708_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M708_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M708_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M708_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M708_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M708_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M708_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M708_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M708_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M708_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M708_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M708_OSTHREAD os; /* 0x008 */
    M708_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M708_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M708_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M708_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M708_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M708_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M708_MODEL_s {
    s16 id; /* 0x00 */
} M708_MODEL;

/* A model with the joint motions loaded for it (vector of M708_MOTENT at 0x4). */
typedef struct M708_MOTMODEL_s {
    M708_MODEL model; /* 0x00 */
    M708_VECTOR mots; /* 0x04 */
} M708_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M708_HOOKOBJ_s {
    M708_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M708_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M708_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M708_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M708_CAMMOTION_s {
    M708_MODEL model; /* 0x00 */
    M708_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M708_CAMMOTION;

typedef struct M708_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M708_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M708_CHARMODEL_s {
    M708_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M708_VECTOR motions; /* 0x08: M708_CHARMOT */
} M708_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M708_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M708_CHARMODEL chr; /* 0x04 */
} M708_PLAYER;

typedef struct M708_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M708_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M708_DTORLINK_s {
    struct M708_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M708_DTORLINK;



/* scorebox.cpp: a player's score box. */
typedef struct M708_SCOREBOX_s {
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
} M708_SCOREBOX;

/* An eased value: max frames from from to to (sub2.cpp). */
typedef struct M708_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M708_EASE;

/* A 2D sprite drawn by the sprite manager (0x50, sub2.cpp), sorted by prio. */
typedef struct M708_SPR2D_s {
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
    M708_EASE fade; /* 0x3C */
} M708_SPR2D;

/* The sprite manager (0x14, lbl_1_bss_F04): draws every M708_SPR2D in a sprite group's function. */
typedef struct M708_SPRMAN_s {
    M708_LISTENER listener; /* 0x00 */
    s16 grp; /* 0x10 */
    u8 pad12[2];
} M708_SPRMAN;

typedef BOOL (*M708_SPRLESS)(M708_SPR2D *a, M708_SPR2D *b);

/* A row of icons on a score box (0x50, sub1.cpp): each icon is a pair of sprites. */
typedef struct M708_ICON_s {
    M708_SPR2D spr[2]; /* 0x00 */
} M708_ICON;

typedef struct M708_ICONROW_s {
    M708_LISTENER listener; /* 0x00 */
    M708_SCOREBOX box; /* 0x10 */
    M708_VECTOR icons; /* 0x3C: vector<M708_ICON> */
    s32 num; /* 0x48 */
    s32 value; /* 0x4C: icons lit */
} M708_ICONROW;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M708_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M708_PTMF;

void fn_1_4AD4(M708_VECTOR *vec, s32 num, void *value);
void fn_1_6A48(M708_VECTOR *vec, u32 num);
float fn_1_ECC(float sec);
void fn_1_D44(M708_EASE *ease, float to, s32 num);
float fn_1_DBC(M708_EASE *ease);
/* Game and post functions the library calls (m779 names 22214, 2811C, 282F0, 11B8, 22C0, 7EE4). */
char **fn_1_4BCC(M708_VECTOR *vec, char **pos);
double fn_1_368(double sec);
s32 fn_1_43C(s32 sec);
void fn_1_4C5C(M708_VECTOR *vec, u32 *pos, s32 num, u32 *value);
/* Game and post functions the library calls (m777 names: 2D58, 2CC, 380, 247A0, 24974). */
HU3D_CAMERA *fn_1_6C70(u16 mask);
M708_PANINFO *fn_1_6CD4(u16 mask);
float fn_1_6D38(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M708_PANINFO *info);
s32 fn_1_6E8C(float dist);
s16 fn_1_6F80(HuVecF *screen, M708_PANINFO *info);
s32 fn_1_7070(s32 seNo);
void fn_1_7098(s32 seNo);
void fn_1_70C0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_70EC(void);
void fn_1_70F0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_7150(s32 layout);
s32 fn_1_7578(u16 camMask, HuVecF *pos);
s16 fn_1_76FC(u16 mask, HuVecF *pos);
void fn_1_7994(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_7D74(u16 mask, s32 seId, HuVecF *pos);
void fn_1_8034(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_82FC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_86F4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_8AF4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_8DC4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_9084(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_9224(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_93BC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_9808(s32 seNo, s16 pitch);
void fn_1_9840(u16 mask);
void fn_1_9964(u16 mask, float aspect);
float fn_1_9A30(float *x0, float *x1, float y0, float y1);
void fn_1_9B44(float *a, float *b, float max, float min);
void fn_1_9CE0(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_A464(s32 layout);
void fn_1_A564(BOOL on);
void fn_1_A5A0(BOOL on);
void fn_1_A5DC(u16 mask);
void fn_1_A5FC(u16 mask);
void fn_1_A620(float aspect);
float fn_1_A630(float h, float w);
void fn_1_A658(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_A734(s32 overlap);
s32 fn_1_A744(void);
void fn_1_A754(s32 x);
void fn_1_A798(s32 y);
void fn_1_A7DC(s32 x, s32 y);
void fn_1_A814(s32 *xs, s32 nx);
void fn_1_A85C(s32 *ys, s32 ny);
void fn_1_A8A4(s32 *xs, s32 *ys, s32 nx, s32 ny);
M708_TREE *fn_1_AA70(void);
M708_TREE *fn_1_AAF0(M708_TREE *tree, s16 del);
void fn_1_AB74(void);
ANIMDATA *fn_1_AC10(u32 dataNum);
M708_TREE *fn_1_ACD0(void);
void fn_1_AD50(void);
void fn_1_ADEC(u32 *dataNum, s32 num);
ANIMDATA *fn_1_AEDC(u32 dataNum);
void fn_1_AFB8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M708_TREE *fn_1_B100(M708_TREE *tree, s16 del);
M708_TREEPAIR *fn_1_B17C(M708_TREE *tree, u32 *key);
void fn_1_B2A4(M708_TREENODE **result, M708_TREE *tree, u32 *key);
void fn_1_B3B0(M708_TREE *tree, M708_TREENODE *node);
void *fn_1_B810(M708_TREE *tree);
void *fn_1_B818(M708_TREE *tree);
M708_TREE *fn_1_B81C(M708_TREE *tree, u8 *comp, u8 *alloc);
M708_TREENODE *fn_1_B85C(M708_TREE *tree, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair);
void fn_1_B9C4(M708_TREENODE *x, M708_TREENODE *root);
void fn_1_BE04(M708_TREENODE *x, M708_TREENODE **root);
void fn_1_BECC(M708_TREENODE *x, M708_TREENODE **root);
M708_TREE *fn_1_BF94(M708_TREE *tree, s16 del);
void fn_1_BFF0(void *alloc);
void fn_1_BFF4(M708_TREE *tree);
void fn_1_BFF8(void *alloc, M708_TREENODE *node, s32 num);
void fn_1_C020(void *alloc, void *pair);
void *fn_1_C024(s32 size);
void fn_1_C0A8(void);
void fn_1_C174(void *obj, void (*dtor)(void *, s32), M708_DTORLINK *link);
void fn_1_C19C(void);
void *fn_1_C344(u32 size);
void *fn_1_C3C4(u32 size);
void fn_1_C444(void *ptr);
void fn_1_C4A8(void *ptr);
void *fn_1_C50C(M708_MEMMAN *man, M708_MEMBLOCK *block, s32 size);
M708_MEMMAN *fn_1_C5A0(void *buf, s32 size);
void fn_1_C5F0(M708_MEMMAN *man, void *ptr);
void fn_1_C6D4(M708_MEMMAN *man, M708_MEMBLOCK *block);
void fn_1_C718(M708_MEMMAN *man, void *start, s32 size);
void *fn_1_C790(M708_MEMMAN *man, u32 size);
M708_MEMBLOCK *fn_1_C7F8(M708_MEMMAN *man, u32 size);
void fn_1_C850(M708_CAMERA *cam, float pitch, float yaw);
void fn_1_C914(M708_CAMERA *cam, float pitch);
void fn_1_CB6C(M708_CAMERA *cam, float roll);
void fn_1_CBD8(M708_CAMERA *cam);
void fn_1_CC34(M708_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_CCDC(M708_CAMERA *cam, Mtx out);
void fn_1_CD30(M708_CAMERA *cam, HuVecF *ofs);
void fn_1_CD98(M708_CAMERA *cam, HuVecF *ofs);
void fn_1_CDEC(M708_CAMERA *cam);
void fn_1_CE80(M708_CAMERA *cam, HuVecF *pos);
void fn_1_CEEC(M708_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_CFA4(M708_CAMERA *cam, u16 bit);
void fn_1_CFE4(M708_CAMERA *cam, u16 bit);
void fn_1_D024(M708_CAMERA *cam);
float fn_1_D05C(M708_CAMERA *cam, M708_FITVIEW *view, M708_VECTOR *targets);
M708_CAMFIT *fn_1_D128(M708_CAMFIT *fit, s16 del);
M708_VECTOR *fn_1_D1F4(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_D288(M708_VECTOR *vec, s16 del);
float fn_1_D314(M708_CAMERA *cam, M708_FITVIEW *view, M708_FITTARGET *target);
M708_VECTOR *fn_1_D450(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_D4E4(M708_VECTOR *vec, s16 del);
void fn_1_D570(M708_CAMFIT *fit, M708_CAMERA *cam, M708_FITVIEW *view, M708_VECTOR *targets);
s32 fn_1_D600(M708_CAMFIT *fit, M708_CAMERA *cam, M708_VECTOR *targets);
void fn_1_D7C8(M708_CAMFIT *fit, M708_FITVIEW *view);
void fn_1_D968(M708_CAMFIT *fit);
void fn_1_DC40(M708_CAMFIT *fit);
void fn_1_DD14(M708_CAMFIT *fit, M708_FITVIEW *view);
void fn_1_E024(M708_CAMFIT *fit, M708_CAMERA *cam);
void fn_1_E0EC(M708_FITVIEW *view);
void fn_1_E180(M708_FITVIEW *view, u16 bit);
void fn_1_E1F8(M708_FITVIEW *view, u16 bit);
M708_VECTOR *fn_1_E250(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_E2B0(M708_VECTOR *vec, s16 del);
M708_CHARMODEL *fn_1_F8A0(M708_CHARMODEL *chr, s32 charNo, s32 type);
M708_VECTOR *fn_1_F92C(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_F98C(M708_VECTOR *vec, s16 del);
M708_CHARMODEL *fn_1_F9E4(M708_CHARMODEL *chr);
M708_CHARMODEL *fn_1_FA3C(M708_CHARMODEL *chr, s16 del);
void fn_1_FB50(M708_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_FB94(M708_CHARMODEL *chr, u32 dataNum);
void fn_1_FC24(M708_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_FCDC(M708_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_FDAC(M708_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_FE9C(M708_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_FED8(M708_CHARMODEL *chr, float time);
float fn_1_FF14(M708_CHARMODEL *chr);
float fn_1_FF80(M708_CHARMODEL *chr);
u8 fn_1_FFB4(M708_CHARMODEL *chr);
u32 fn_1_FFF8(M708_CHARMODEL *chr);
void fn_1_10034(M708_CHARMODEL *chr, u32 dataNum);
void fn_1_10088(M708_CHARMODEL *chr);
void fn_1_100D0(M708_CHARMODEL *chr);
u8 fn_1_10118(M708_CHARMOT *entry, u32 dataNum);
s16 fn_1_1012C(M708_CHARMODEL *chr, u32 dataNum);
void fn_1_102C0(M708_CHARMOT *begin, M708_CHARMOT *end, M708_CHARMOTFUNC *func);
void fn_1_10338(M708_VECTOR *vec, M708_CHARMOT *pos, s32 num, M708_CHARMOT *value);
void *fn_1_10970(M708_VECTOR *vec, s16 del);
void fn_1_109FC(M708_VECTOR *vec);
void fn_1_E308(M708_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_E8FC(M708_VECTOR *vec, u32 num);
void fn_1_EB20(M708_VECTOR *vec);
void *fn_1_EB7C(M708_VECTOR *vec, s16 del);
void fn_1_EC20(M708_CAMERA *cam, M708_CAMQUAT *src);
void fn_1_ECC0(M708_CAMERA *cam, M708_CAMQUAT *dst);
void fn_1_ED24(M708_CAMERA *cam, M708_CAMQUAT *a, M708_CAMQUAT *b, float t);
void fn_1_EE34(M708_CAMERA *cam, M708_CAMERA *a, M708_CAMERA *b, float t);
M708_TAGPT *fn_1_EFA4(M708_TAGPT *pt, s32 id);
M708_TAGPT *fn_1_F01C(M708_TAGPT *pt, M708_TAGPT *src);
M708_TAGPT *fn_1_F060(M708_TAGPT *pt, float *v, s32 id);
M708_TAGPT *fn_1_F0F4(M708_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_F190(M708_TAGPT *pt, M708_TAGPT *src);
void fn_1_F1F8(M708_TAGPT *pt, float *v);
void fn_1_F21C(M708_TAGPT *pt, HuVecF *v);
M708_TAGPT *fn_1_F238(M708_TAGPT *pt, s16 del);
void fn_1_F28C(M708_VECTOR *out, s32 id);
void fn_1_F34C(M708_VECTOR *out, s32 id);
void fn_1_F40C(M708_TAGPT *pt);
void fn_1_F42C(M708_TAGPT *pt);
void fn_1_F468(M708_TAGPT *pt, s32 id);
void fn_1_F478(M708_TAGPT *pt);
void fn_1_F48C(M708_TAGPT *pt);
void fn_1_F4A0(M708_TAGPT *pt);
void fn_1_F4B4(M708_TAGPT *pt);
M708_CAMMOTION *fn_1_F4C8(M708_CAMMOTION *cam, u32 dataNum, u16 camBit);
M708_CAMMOTION *fn_1_F560(M708_CAMMOTION *cam, s16 del);
void fn_1_F5F0(M708_CAMMOTION *cam, u16 camBit);
void fn_1_F67C(M708_CAMMOTION *cam, u16 camBit);
void fn_1_F6D8(M708_CAMMOTION *cam);
u8 fn_1_F72C(M708_CAMMOTION *cam);
float fn_1_F760(M708_CAMMOTION *cam);
void fn_1_F7D8(M708_CAMMOTION *cam);
void fn_1_F838(M708_LISTENER *listener);
M708_CAMMOTION *fn_1_F840(M708_LISTENER *listener, s16 del);
M708_MODEL *fn_1_F848(M708_MODEL *model, s16 del);
void fn_1_10A58(void);
void fn_1_10A5C(void);
M708_DEBUGCAM *fn_1_10A60(M708_DEBUGCAM *dbg);
void fn_1_10AC4(M708_DEBUGCAM *dbg, s32 a, s32 b);
M708_CAMERA *fn_1_10AC8(M708_CAMERA *dst, M708_CAMERA *src);
M708_BROADCASTER *fn_1_10B28(M708_BROADCASTER *bc);
M708_EVQUEUE *fn_1_10BE0(M708_EVQUEUE *queue, s16 del);
M708_EVQUEUE *fn_1_10C48(M708_EVQUEUE *queue, s16 del);
M708_VECTOR *fn_1_10CA8(M708_VECTOR *vec, s16 del);
M708_TREE *fn_1_10D00(M708_TREE *map, s16 del);
M708_BROADCASTER *fn_1_10D84(M708_BROADCASTER *bc, s16 del);
void fn_1_10E50(M708_TREE *map, s32 ch, void *value);
M708_CHPAIR *fn_1_10FFC(M708_CHPAIR *pair, s16 del);
M708_CHPAIR *fn_1_11090(M708_CHPAIR *pair, s16 del);
void fn_1_11124(M708_TREE *map, void *value);
void *fn_1_111B4(void *owner);
void *fn_1_11288(void *owner, s16 del);
void fn_1_1138C(void);
void fn_1_1145C(M708_BROADCASTER *bc, M708_EVMSG *msg);
u8 fn_1_11624(M708_EVRECV *recv, M708_EVMSG *msg);
void fn_1_11664(M708_EVMSG *msg, float delay);
M708_EVRECV *fn_1_118E0(M708_EVRECV *recv);
M708_EVRECV *fn_1_118FC(M708_EVRECV *recv, s16 del);
void fn_1_119E8(M708_EVRECV *recv, s32 ch);
void fn_1_11A3C(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_11D00(s32 ch, s32 p1, float delay);
M708_TREE *fn_1_11FB8(M708_TREE *map, s16 del);
M708_SET *fn_1_12034(M708_SET *set, s16 del);
u8 fn_1_120B0(M708_SET *set, void **value);
void fn_1_1214C(M708_CHNODE **result, M708_TREE *map, s32 *ch);
void fn_1_12258(M708_TREENODE **it);
void fn_1_12310(M708_TREE *map, M708_CHNODE *node);
void *fn_1_12AD8(void *tree);
void *fn_1_12AE0(void *tree);
void *fn_1_12AE4(void *tree);
void *fn_1_12AEC(void *tree);
void fn_1_12AF0(M708_INSRESULT *result, M708_TREE *map, void *pair);
void *fn_1_12C44(M708_TREE *map, u8 *comp, u8 *alloc);
void fn_1_12C84(M708_SET *set, M708_TREENODE *node);
void fn_1_130E4(M708_INSRESULT *result, M708_SET *set, void **value);
M708_SET *fn_1_13220(M708_SET *dst, M708_SET *src);
void *fn_1_13324(M708_SET *set, u8 *comp, u8 *alloc);
void fn_1_13364(M708_TREENODE **result, M708_SET *set, void **value);
M708_CHNODE *fn_1_1344C(M708_TREE *map, M708_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M708_TREENODE *fn_1_1358C(M708_SET *set, M708_TREENODE *parent, u8 left, u8 leftmost, void **value);
M708_TREENODE *fn_1_136D8(M708_SET *set, M708_TREENODE *src);
void fn_1_13DC8(u32 *parentColor, u8 red);
void fn_1_13DF4(M708_TREENODE *node, u8 red);
u8 fn_1_13E20(M708_TREENODE *node);
void fn_1_13E50(u32 *parentColor, M708_TREENODE *parent);
void fn_1_13E64(M708_SET *set, M708_TREENODE **it);
void fn_1_13FA0(M708_TREENODE *z, M708_TREENODE *root);
void *fn_1_14D80(void *pair, s32 ch, M708_SET *set);
M708_SET *fn_1_14DD8(M708_SET *set, s16 del);
void *fn_1_14E5C(void *owner, s16 del);
M708_EVRECV *fn_1_14EB8(M708_EVRECV *recv, s16 del);
float fn_1_14F10(float frames);
void fn_1_14F28(void *alloc);
void fn_1_14F2C(void *alloc);
void fn_1_14F30(void *alloc);
void fn_1_14F34(void *alloc);
void fn_1_14F38(void *alloc);
void fn_1_14F3C(void *alloc, void *ptr);
void fn_1_14F64(void *alloc);
void fn_1_14F68(void *alloc, void *ptr);
void fn_1_14F90(void *alloc, void *pair);
void fn_1_14FBC(void *alloc, M708_CHPAIR *dst, M708_CHPAIR *src);
void *fn_1_15010(M708_CHPAIR *dst, M708_CHPAIR *src);
M708_SET *fn_1_1505C(M708_SET *dst, M708_SET *src);
void fn_1_15098(void *alloc, u32 *ptr, u32 *value);
void *fn_1_150CC(void *alloc, u32 num);
void *fn_1_15130(M708_VECTOR *vec, s16 del);
void fn_1_151BC(M708_VECTOR *vec);
void fn_1_15218(M708_VECTOR *vec, M708_EVENT *first, M708_EVENT *last, u8 *alloc);
void fn_1_15398(M708_VECTOR *vec, M708_EVENT *pos, s32 num, M708_EVENT *value);
void fn_1_15A9C(M708_EVQUEUE *queue);
void fn_1_15B20(M708_EVQUEUE *queue, M708_EVENT *event);
M708_EVQUEUE *fn_1_15BB4(M708_EVQUEUE *queue, u8 *comp, M708_VECTOR *src);
void fn_1_15C98(M708_EVENT *first, M708_EVENT *last, u8 *comp);
void fn_1_15DC0(M708_EVENT *first, M708_EVENT *last, u8 *comp);
void fn_1_15EE4(M708_EVENT *first, M708_EVENT *last, u8 *comp);
void fn_1_1606C(M708_EVENT *first, s32 len, s32 hole, M708_EVENT *value, u8 *comp);
void *fn_1_16158(void *a, void *b);
void fn_1_16160(char *msg);
M708_LISTENER *fn_1_1619C(M708_LISTENER *obj, s32 eventId);
M708_LISTENER *fn_1_16220(M708_LISTENER *obj, s16 del);
M708_LISTENER *fn_1_16278(M708_LISTENER *obj, s16 del);
M708_GOBJMAN *fn_1_162E4(M708_GOBJMAN *man);
M708_TREE *fn_1_16370(M708_TREE *map, s16 del);
M708_GOBJMAN *fn_1_163F4(M708_GOBJMAN *man, s16 del);
void fn_1_16620(M708_GOBJMAN *man, M708_LISTENER *obj);
void fn_1_16708(M708_LINKNODE *node);
void fn_1_1673C(M708_GOBJMAN *man, M708_TREEPAIR *pair);
void fn_1_168A8(void);
void fn_1_16A58(s32 id, void (*func)(void));
void fn_1_16B60(s32 id, void (*func)(void));
M708_LINKNODE *fn_1_16C68(s32 id);
s32 fn_1_16CF4(s32 id);
void fn_1_16DE8(s32 id, M708_VECTOR *out);
M708_TREE *fn_1_16F18(M708_TREE *map, s16 del);
M708_TREE *fn_1_16F94(M708_TREE *map, s16 del);
M708_TREE *fn_1_17018(M708_TREE *map, s16 del);
void fn_1_17094(M708_TREENODE **result, M708_TREE *map, s32 *key);
M708_TREEPAIR *fn_1_171A0(M708_TREE *map, s32 *key);
u8 fn_1_172C8(M708_TREE *map, s32 *key);
void fn_1_1740C(M708_TREENODE **result, M708_TREE *map, s32 *key);
void fn_1_17518(M708_TREE *map, M708_TREENODE *node);
void *fn_1_17978(void *tree);
void *fn_1_17980(void *tree);
void fn_1_17984(M708_INSRESULT *result, M708_TREE *map, M708_TREEPAIR *pair);
void fn_1_17AD8(M708_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17B18(M708_TREE *map, M708_TREENODE *node);
void *fn_1_17F78(void *tree);
void *fn_1_17F80(void *tree);
void fn_1_17F84(M708_INSRESULT *result, M708_TREE *map, M708_TREEPAIR *pair);
void fn_1_180D8(M708_TREE *map, u8 *comp, u8 *alloc);
M708_TREENODE *fn_1_18118(M708_TREE *map, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair);
M708_TREENODE *fn_1_18280(M708_TREE *map, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair);
void fn_1_183E8(M708_TREE *map, M708_TREENODE **it);
void *fn_1_18524(void *obj, s16 del);
void fn_1_18580(M708_LINKNODE *list, void (*func)(M708_LINKNODE *));
M708_LINKNODE *fn_1_18670(M708_LINKNODE *node, s16 del);
void fn_1_186C8(void *alloc);
void fn_1_186CC(void *alloc);
void fn_1_186D0(void *alloc);
void fn_1_186D4(void *alloc);
void fn_1_186D8(void *alloc, void *ptr);
void fn_1_18700(void *alloc);
void fn_1_18704(void *alloc, void *ptr);
void fn_1_1872C(void *alloc);
M708_MOTMODEL *fn_1_1B870(M708_MOTMODEL *mm, u32 dataNum);
M708_VECTOR *fn_1_1B8DC(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_1B93C(M708_VECTOR *vec, s16 del);
M708_MOTMODEL *fn_1_1B994(M708_MOTMODEL *mm, M708_MODEL *src);
M708_MOTMODEL *fn_1_1BA00(M708_MOTMODEL *mm, s16 del);
void fn_1_1BA8C(M708_MOTMODEL *mm, u32 dataNum);
void fn_1_1BB28(M708_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_1BBEC(M708_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1BCE0(M708_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_1BDF4(M708_MOTMODEL *mm, u32 dataNum);
void fn_1_1BE6C(M708_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1BF3C(M708_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_1BF78(M708_MOTMODEL *mm);
u8 fn_1_1BFBC(M708_MOTENT *ent, u32 dataNum);
s16 fn_1_1BFD0(M708_MOTMODEL *mm, u32 dataNum);
void fn_1_1C14C(M708_VECTOR *vec, M708_MOTENT *pos, u32 num, M708_MOTENT *value);
M708_VECTOR *fn_1_1C784(M708_VECTOR *vec, s16 del);
void fn_1_1C810(M708_VECTOR *vec);
M708_PLAYER *fn_1_1D86C(M708_PLAYER *player, s32 playerNo, s32 type);
M708_PLAYER *fn_1_1D8D4(M708_PLAYER *player, s16 del);
void fn_1_1D92C(M708_PLAYER *player, s32 playerNo);
s32 fn_1_1D934(M708_PLAYER *player);
s16 fn_1_1D99C(M708_PLAYER *player);
s16 fn_1_1D9B8(M708_PLAYER *player);
u8 fn_1_1D9D4(M708_PLAYER *player);
s16 fn_1_1DA00(M708_PLAYER *player);
void fn_1_1DA1C(M708_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_1DAEC(void);
M708_VECTOR *fn_1_1DCA4(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_1DD38(M708_VECTOR *vec, s16 del);
u16 fn_1_1DDC4(M708_PLAYER *player);
u16 fn_1_1DE74(M708_PLAYER *player);
u16 fn_1_1DF24(M708_PLAYER *player);
float fn_1_1DFD4(M708_PLAYER *player);
float fn_1_1E09C(M708_PLAYER *player);
float fn_1_1E164(M708_PLAYER *player);
float fn_1_1E22C(M708_PLAYER *player);
float fn_1_1E2F4(M708_PLAYER *player);
float fn_1_1E3BC(M708_PLAYER *player);
u8 fn_1_1E484(M708_PLAYER *player);
u8 fn_1_1E530(M708_PLAYER *player);
u8 fn_1_1E5DC(M708_PLAYER *player);
u16 fn_1_1E688(M708_PLAYER *player);
u16 fn_1_1E734(M708_PLAYER *player);
float fn_1_1E7E0(M708_PLAYER *player);
void fn_1_1E830(u8 on);
M708_VECTOR *fn_1_1E840(M708_VECTOR *vec, s16 del);
void fn_1_1E8C4(M708_VECTOR *vec, u32 num, u16 *value);
void fn_1_1E9C0(M708_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_18730(M708_LINKNODE *node);
M708_LINKNODE *fn_1_1873C(M708_LINKNODE *node, s16 del);
void fn_1_187A0(M708_LINKNODE *node);
void fn_1_187C4(M708_LINKNODE *node, M708_LINKNODE *head);
void fn_1_187F4(M708_LINKNODE *node, M708_LINKNODE *head);
void fn_1_18824(M708_LINKNODE *src, M708_LINKNODE *dst);
void fn_1_188AC(M708_LINKNODE *list, u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *));
M708_LINKNODE *fn_1_18964(u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *), M708_LINKNODE *list);
M708_LINKNODE *fn_1_1900C(M708_LINKNODE **list);
M708_LINKNODE *fn_1_19060(u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *), M708_LINKNODE *a, M708_LINKNODE *b);
M708_MGCORE *fn_1_1910C(M708_MGCORE *core);
M708_MGCORE *fn_1_19190(M708_MGCORE *core, s16 del);
void fn_1_19298(M708_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1931C(M708_MGCORE *core);
void fn_1_19384(void);
void fn_1_19398(OMOBJ *obj);
u8 fn_1_1943C(M708_MGCORE *core);
void fn_1_194A8(OMOBJ *obj);
void fn_1_195A4(s32 player);
BOOL fn_1_19618(s32 player);
void fn_1_1968C(void);
void fn_1_196EC(void);
u8 fn_1_1974C(void);
void fn_1_197C8(void);
void fn_1_199A8(s32 mes);
void fn_1_19A28(void);
void fn_1_19A54(void);
void fn_1_19A80(void);
void fn_1_19AA4(void);
void fn_1_19AA8(M708_THREAD *thread);
void fn_1_19B08(M708_THREAD *thread);
void *fn_1_19B68(void *obj, s16 del);
void fn_1_19BC4(void);
void fn_1_19C44(M708_MGCORE *core);
void fn_1_19C48(M708_MODEL *model);
M708_MODEL *fn_1_19CC4(M708_MODEL *model, void *data);
M708_MODEL *fn_1_19D60(M708_MODEL *model, u32 dataNum);
void fn_1_19DA4(M708_MODEL *model, u32 dataNum);
M708_MODEL *fn_1_19E44(M708_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_19EE0(s32 type);
M708_MODEL *fn_1_19F4C(M708_MODEL *model, s32 charNo, s32 type);
M708_MODEL *fn_1_1A060(M708_MODEL *model, M708_MODEL *src);
M708_MODEL *fn_1_1A110(M708_MODEL *model, M708_MODEL *src);
void fn_1_1A1C4(M708_MODEL *model, s16 id);
void fn_1_1A20C(M708_MODEL *model, u32 attr);
void fn_1_1A244(M708_MODEL *model, u32 attr);
u32 fn_1_1A27C(M708_MODEL *model);
void fn_1_1A2B0(M708_MODEL *model, M708_XFORMOBJ *obj);
void fn_1_1A32C(M708_MODEL *model, HuVecF *pos);
void fn_1_1A374(M708_MODEL *model, HuVecF *pos);
void fn_1_1A3BC(M708_MODEL *model, HuVecF *rot);
void fn_1_1A404(M708_MODEL *model, HuVecF *rot);
void fn_1_1A44C(M708_MODEL *model, float rotY);
float fn_1_1A49C(M708_MODEL *model);
void fn_1_1A4D8(M708_MODEL *model, HuVecF *scale);
void fn_1_1A520(M708_MODEL *model, float scale);
void fn_1_1A568(M708_MODEL *model, float tpLvl);
void fn_1_1A5A0(M708_MODEL *model, s16 layer);
void fn_1_1A5D8(M708_MODEL *model, u16 camBit);
u8 fn_1_1A610(M708_MODEL *model, u16 camBit);
s16 fn_1_1A65C(M708_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1A6C4(M708_MODEL *model, u8 dynamic);
void fn_1_1A708(M708_MODEL *model, HuVecF *amb);
void fn_1_1A74C(M708_MODEL *model, void *hookData);
MtxPtr fn_1_1A76C(M708_MODEL *model);
void fn_1_1A78C(M708_MODEL *model, Mtx mtx);
void fn_1_1A7F4(M708_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1A838(M708_MODEL *model, char *objName);
void fn_1_1A884(M708_MODEL *model, M708_VECTOR *out);
void fn_1_1A930(M708_MODEL *model, M708_VECTOR *out, char *exclude);
M708_VECTOR *fn_1_1A9C8(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_1AA5C(M708_VECTOR *vec, s16 del);
void fn_1_1AAE8(M708_MODEL *model, M708_VECTOR *out, M708_VECTOR *exclude);
void fn_1_1AC64(M708_MODEL *model);
void fn_1_1AC94(M708_MODEL *model, char *objName);
void fn_1_1ACF8(M708_MODEL *model, char *objName);
void fn_1_1AD5C(M708_MODEL *model);
void fn_1_1AD8C(M708_MODEL *model);
void fn_1_1ADBC(M708_MODEL *model, char *objName);
void fn_1_1ADF4(M708_MODEL *model);
void fn_1_1AE24(M708_MODEL *model, char *objName);
void fn_1_1AE88(M708_MODEL *model, char *objName);
void fn_1_1AEE8(M708_MODEL *model, char *objName);
void fn_1_1AF48(M708_MODEL *model, char *objName);
void fn_1_1AFDC(M708_MODEL *model, char *objName);
HuVecF *fn_1_1B070(M708_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1B0C0(M708_MODEL *model, float time);
void fn_1_1B0F8(M708_MODEL *model, float time);
void fn_1_1B130(M708_MODEL *model, float time);
void fn_1_1B168(M708_MODEL *model, float start, float end);
float fn_1_1B1E0(M708_MODEL *model);
float fn_1_1B264(M708_MODEL *model);
float fn_1_1B298(M708_MODEL *model);
float fn_1_1B2CC(M708_MODEL *model);
float fn_1_1B300(M708_MODEL *model);
float fn_1_1B334(M708_MODEL *model);
void fn_1_1B368(M708_MODEL *model, float speed, u8 perSecond);
void fn_1_1B470(M708_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1B510(M708_MODEL *model);
u8 fn_1_1B578(M708_MODEL *model);
u8 fn_1_1B6A0(M708_MODEL *model);
void fn_1_1B6E4(M708_MODEL *model);
void fn_1_1B714(M708_MODEL *model);
void fn_1_1B744(M708_MODEL *model, char *objName, u32 attr);
void fn_1_1B784(M708_MODEL *model, char *objName, s16 hookId);
void fn_1_1B7C4(M708_MODEL *model);
void fn_1_1B7F4(M708_MODEL *model, char *objName, s16 id);
void fn_1_1B848(void);
void fn_1_1B85C(void);
void fn_1_1C86C(M708_MT *mt, u32 seed);
void fn_1_1C8E0(M708_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1CAA4(M708_MT *mt);
s32 fn_1_1CC30(M708_MT *mt);
float fn_1_1CDC8(M708_MT *mt);
float fn_1_1CF8C(M708_MT *mt);
float fn_1_1D150(M708_MT *mt);
double fn_1_1D324(M708_MT *mt);
float fn_1_1D69C(M708_MT *mt);
void fn_1_1ED70(u32 seed);
s32 fn_1_1EDA0(void);
s32 fn_1_1EDC8(s32 max);
float fn_1_1EE24(void);
float fn_1_1EE4C(float max);
float fn_1_1EE84(float min, float max);
void fn_1_1EED4(void);
HuVecF *fn_1_1F944(HuVecF *dir, HuVecF *up);
float fn_1_1F9E0(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_1FA84(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M708_SHADOW *fn_1_1FCF0(M708_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M708_SHADOW *fn_1_1FF08(M708_SHADOW *shadow, s16 del);
void fn_1_1FF9C(M708_SHADOW *shadow);
void fn_1_1FFB0(M708_SHADOW *shadow);
void fn_1_1FFC4(M708_SHADOW *shadow, u8 half);
void fn_1_20020(M708_SHADOW *shadow, GXColor *col);
void fn_1_200B0(M708_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_20144(M708_SHADOW *shadow, float lvl);
void fn_1_20180(M708_SHADOW *shadow, HuVecF *dir);
void fn_1_201B4(M708_SHADOW *shadow, M708_VECTOR *src, u16 mask);
void fn_1_20354(M708_SHADOW *shadow, u32 point, u16 mask);
void fn_1_20404(M708_SHADOW *shadow, u32 id, u16 mask);
void fn_1_204BC(M708_SHADOW *shadow, M708_VECTOR *ids, u16 mask);
void fn_1_20568(M708_SHADOW *shadow, u32 id, u16 mask);
void fn_1_2062C(M708_SHADOW *shadow, M708_VECTOR *ids, u16 mask);
void fn_1_207CC(M708_SHADOW *shadow);
void fn_1_20BA8(void *unused);
M708_VECTOR *fn_1_20BAC(M708_VECTOR *vec);
M708_VECTOR *fn_1_20BDC(M708_VECTOR *vec);
void fn_1_20C0C(M708_VECTOR *vec, u32 *pos, M708_ITER *first, M708_ITER *last, u8 *tag);
void fn_1_21104(M708_VECTOR *vec, u32 *pos, M708_ITER *first, M708_ITER *last, u8 *tag);
M708_VECTOR *fn_1_215FC(M708_VECTOR *vec, M708_VECTOR *src);
void fn_1_21678(M708_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
M708_SCOREBOX *fn_1_21814(M708_SCOREBOX *box, s32 w, s32 h);
M708_SCOREBOX *fn_1_218D0(M708_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M708_SCOREBOX *fn_1_21984(M708_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_21A68(M708_SCOREBOX *box);
M708_SCOREBOX *fn_1_21B00(M708_SCOREBOX *box, s16 del);
float fn_1_21B64(M708_SCOREBOX *box);
float fn_1_21B6C(M708_SCOREBOX *box);
float fn_1_21C38(M708_SCOREBOX *box);
s32 fn_1_21C90(M708_SCOREBOX *box);
void fn_1_21D00(M708_SCOREBOX *box, float x, float y);
void fn_1_21F54(M708_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_21FBC(M708_SCOREBOX *box, s32 x);
void fn_1_21FF8(M708_SCOREBOX *box, s32 x);
void fn_1_22038(M708_SCOREBOX *box, s32 y);
void fn_1_22078(M708_SCOREBOX *box, s32 y);
void fn_1_220B8(M708_SCOREBOX *box, s32 charNo);
void fn_1_220F8(M708_SCOREBOX *box, float tpLvl);
M708_ICONROW *fn_1_2216C(M708_ICONROW *row, s32 num, u32 *dataNums);
M708_VECTOR *fn_1_22224(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_22284(M708_VECTOR *vec, s16 del);
M708_ICONROW *fn_1_222DC(M708_ICONROW *row, s32 num, s32 charNo, u32 *dataNums);
M708_ICONROW *fn_1_2239C(M708_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums);
void fn_1_22464(M708_ICONROW *row, s32 num, u32 *dataNums);
M708_ICON *fn_1_22594(M708_ICON *icon, s16 del);
M708_ICONROW *fn_1_225F8(M708_ICONROW *row, s16 del);
s32 fn_1_2269C(M708_ICONROW *row);
s32 fn_1_226A4(M708_ICONROW *row, s32 n);
s32 fn_1_227D0(M708_ICONROW *row);
s32 fn_1_22900(M708_ICONROW *row);
void fn_1_22A30(M708_ICONROW *row, float x, float y);
BOOL fn_1_22BC0(M708_ICONROW *row);
BOOL fn_1_22BDC(M708_ICONROW *row);
void fn_1_22BF0(void);
void fn_1_22C28(void);
void fn_1_22C60(M708_ICONROW *row);
void fn_1_22D4C(M708_VECTOR *vec, M708_ICON *pos, u32 num, M708_ICON *value);
void fn_1_2368C(M708_VECTOR *vec, u32 num);
void fn_1_238D8(M708_VECTOR *vec);
M708_VECTOR *fn_1_23958(M708_VECTOR *vec, s16 del);
void fn_1_23AC8(void);
s32 fn_1_23ACC(void);
M708_THREAD *fn_1_23AF0(M708_THREAD *th, u32 stackSize);
M708_THREAD *fn_1_23B6C(M708_THREAD *th, s16 del);
u8 fn_1_23BD0(M708_THREAD *th);
s32 fn_1_23C18(M708_THREAD *th, s32 value);
s32 fn_1_23C9C(M708_THREAD *th, s32 value);
void *fn_1_23CFC(void *arg);
M708_SPRMAN *fn_1_23D58(M708_SPRMAN *man);
M708_SPRMAN *fn_1_23E04(M708_SPRMAN *man, s16 del);
void fn_1_23EA4(M708_SPRMAN *man);
void fn_1_23FBC(HUSPRITE *sp);
M708_SPR2D *fn_1_24168(M708_SPR2D *spr, u32 dataNum, s32 prio);
M708_SPR2D *fn_1_2421C(M708_SPR2D *spr, GXColor *color, float w, float h, s32 prio);
M708_SPR2D *fn_1_24330(M708_SPR2D *spr, M708_SPR2D *src);
void fn_1_24428(M708_SPR2D *spr);
M708_SPR2D *fn_1_24544(M708_SPR2D *spr, s16 del);
float fn_1_24678(M708_SPR2D *spr);
float fn_1_24688(M708_SPR2D *spr);
float fn_1_24698(M708_SPR2D *spr);
s32 fn_1_246A0(M708_SPR2D *spr);
void fn_1_246A8(M708_SPR2D *spr, u32 dataNum, u8 setSize);
void fn_1_247B8(M708_SPR2D *spr, s32 bmpNo);
void fn_1_247C0(M708_SPR2D *spr, float u0, float u1, float v0, float v1);
void fn_1_247D4(M708_SPR2D *spr, GXColor *color);
void fn_1_247F8(M708_SPR2D *spr, u8 r, u8 g, u8 b, u8 a);
void fn_1_2480C(M708_SPR2D *spr, float x, float y);
void fn_1_24818(M708_SPR2D *spr, float w, float h);
void fn_1_24824(M708_SPR2D *spr, float scale);
void fn_1_24830(M708_SPR2D *spr, float sx, float sy);
void fn_1_2483C(M708_SPR2D *spr, float alpha, float sec);
void fn_1_248F4(float alpha, float sec);
float fn_1_249A8(void);
void fn_1_249B8(M708_SPR2D *spr);
BOOL fn_1_249E4(M708_SPR2D *a, M708_SPR2D *b);
void fn_1_24A04(void);
void fn_1_24B34(M708_SPR2D *spr);
void *fn_1_24F18(void *obj, s16 del);
void fn_1_24F74(M708_VECTOR *vec);
M708_SPR2D **fn_1_25178(M708_SPR2D **first, M708_SPR2D **last, M708_SPR2D **out, M708_SPR2D **value);
M708_SPR2D **fn_1_251AC(M708_SPR2D **first, M708_SPR2D **last, M708_SPR2D **out);
void fn_1_251F0(M708_SPR2D **first, M708_SPR2D **last, M708_SPRLESS less);
void fn_1_255D0(M708_SPR2D **a, M708_SPR2D **b, M708_SPR2D **c, M708_SPRLESS less);
void fn_1_256F0(M708_SPR2D **first, M708_SPR2D **last, M708_SPRLESS less);
void fn_1_257AC(void);
M708_VECTOR *fn_1_258A4(M708_VECTOR *vec, s16 del);
M708_VECTOR *fn_1_25938(M708_VECTOR *vec, s16 del);
M708_SPR2D **fn_1_259C4(M708_VECTOR *vec, M708_SPR2D **first, M708_SPR2D **last);
M708_OSTHREAD *fn_1_25A6C(M708_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M708_OSTHREAD *fn_1_25AF4(M708_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_25B70(M708_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M708_OSTHREAD *fn_1_25C34(M708_OSTHREAD *th, s16 del);
u32 fn_1_25D4C(M708_OSTHREAD *th);
BOOL fn_1_25DEC(u32 *stack, s32 mode);
void fn_1_25E60(u32 *stack, u32 words);
M708_TIMER *fn_1_25EAC(M708_TIMER *timer, s32 type);
M708_TIMER *fn_1_25F44(M708_TIMER *timer, s16 del);
void fn_1_25F98(M708_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_25FE0(M708_TIMER *timer);
void fn_1_26010(M708_TIMER *timer, float x, float y);
void fn_1_26050(M708_TIMER *timer, s32 x, s32 y);
void fn_1_26100(M708_TIMER *timer, float *x, float *y);
void fn_1_26140(M708_TIMER *timer, s32 offType);
void fn_1_261C4(M708_TIMER *timer);
void fn_1_261F4(M708_TIMER *timer);
void fn_1_26220(M708_TIMER *timer);
void fn_1_26250(M708_TIMER *timer);
u8 fn_1_2628C(M708_TIMER *timer);
void fn_1_262CC(M708_TIMER *timer, s32 recordTime);
void fn_1_26318(M708_TIMER *timer, u8 r, u8 g, u8 b);
#endif

s32 fn_1_C1FC(void *ptmf);
s32 fn_1_C22C(void *a, void *b);
