#ifndef M783DLL_H
#define M783DLL_H

/*
 * m702 is the first of the C++ "engine" minigames (heap.cpp, new.cpp, camera.cpp ...
 * game_object.cpp, minigame_core.cpp, mt19937.cpp, sphere.cpp, thread.cpp: the RCS Id of each
 * file sits at the start of its .rodata). lib.c holds that shared engine library, which is
 * the same code in m702, m748, m782 and the other engine RELs. As in the other C++ RELs,
 * this port is C: methods take their object as an explicit first argument.
 */

#include "REL/nomath.h"
/* nomath.h leaves these out: without a prototype MWCC takes them as returning int. */
double tan(double x);
double atan(double x);
double asin(double x);
double sqrt(double x);
double floor(double x);
double ceil(double x);
double pow(double x, double y);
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
typedef struct M783_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M783_PANINFO;

typedef struct M783_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M783_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M783_FILE_s {
    u8 data[0x50];
} M783_FILE;
extern M783_FILE __files[];
#define M783_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M783_TREENODE_s {
    struct M783_TREENODE_s *left; /* 0x00 */
    struct M783_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M783_TREENODE;

typedef struct M783_TREE_s {
    u32 size; /* 0x00 */
    M783_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M783_TREENODE *leftmost; /* 0x0C */
} M783_TREE;

typedef struct M783_TREEPAIR_s {
    u32 key;
    void *value;
} M783_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M783_MEMBLOCK_s {
    struct M783_MEMBLOCK_s *next; /* 0x00 */
    struct M783_MEMBLOCK_s *prev; /* 0x04 */
    struct M783_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M783_MEMBLOCK;

typedef struct M783_MEMMAN_s {
    M783_MEMBLOCK *freeList; /* 0x00 */
    M783_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M783_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M783_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M783_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M783_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M783_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_178); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M783_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M783_TAGPT_s *next; /* 0x18 */
} M783_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M783_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M783_FITVIEW;

typedef struct M783_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M783_FITTARGET;

typedef struct M783_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M783_VECTOR pts; /* 0x34: HuVecF */
    M783_VECTOR rad; /* 0x40: float */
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
} M783_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M783_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M783_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M783_SET_s {
    u32 size; /* 0x00 */
    M783_TREENODE *root; /* 0x04: the header node's left */
    M783_TREENODE *leftmost; /* 0x08 */
} M783_SET;

typedef struct M783_CHNODE_s {
    struct M783_CHNODE_s *left; /* 0x00 */
    struct M783_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M783_SET set; /* 0x10 */
} M783_CHNODE;

typedef struct M783_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M783_EVMSG;

typedef struct M783_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M783_EVENT;

typedef struct M783_EVQUEUE_s {
    M783_VECTOR events; /* 0x00: M783_EVENT */
    u8 comp; /* 0x0C */
} M783_EVQUEUE;

typedef struct M783_BROADCASTER_s {
    M783_TREE channels; /* 0x00 */
    M783_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M783_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M783_EVRECV_s {
    void **vtbl;
} M783_EVRECV;

typedef struct M783_EVFUNC_s {
    u8 (*func)(M783_EVRECV *recv, M783_EVMSG *msg);
    M783_EVMSG *msg;
} M783_EVFUNC;

typedef struct M783_INSRESULT_s {
    void *node;
    u8 inserted;
} M783_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M783_CHPAIR_s {
    s32 ch;
    M783_SET set;
} M783_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M783_DEBUGCAM_s {
    M783_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M783_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M783_LINKNODE_s {
    struct M783_LINKNODE_s *prev; /* 0x00 */
    struct M783_LINKNODE_s *next; /* 0x04 */
} M783_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M783_LISTENER_s {
    M783_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M783_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M783_SHADOW_s {
    M783_LISTENER listener; /* 0x00 */
    M783_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M783_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M783_VECTOR points[16]; /* 0x104: extra M783_TAGPT pointers for the next update */
} M783_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M783_ITER_s {
    u32 *p;
    u32 pad;
} M783_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M783_GOBJMAN_s {
    M783_TREE lists; /* 0x00: map<s32, M783_LINKNODE *> */
    M783_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M783_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M783_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M783_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M783_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M783_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M783_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M783_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M783_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M783_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M783_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M783_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M783_OSTHREAD os; /* 0x008 */
    M783_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M783_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M783_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M783_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M783_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M783_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M783_MODEL_s {
    s16 id; /* 0x00 */
} M783_MODEL;

/* A model with the joint motions loaded for it (vector of M783_MOTENT at 0x4). */
typedef struct M783_MOTMODEL_s {
    M783_MODEL model; /* 0x00 */
    M783_VECTOR mots; /* 0x04 */
} M783_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M783_HOOKOBJ_s {
    M783_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M783_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M783_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M783_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M783_CAMMOTION_s {
    M783_MODEL model; /* 0x00 */
    M783_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M783_CAMMOTION;

typedef struct M783_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M783_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M783_CHARMODEL_s {
    M783_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M783_VECTOR motions; /* 0x08: M783_CHARMOT */
} M783_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M783_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M783_CHARMODEL chr; /* 0x04 */
} M783_PLAYER;

typedef struct M783_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M783_CHARMOTFUNC;

/* A rotation as a quaternion (x, y, z, w). */
typedef struct M783_QUAT_s {
    float x, y, z, w;
} M783_QUAT;

/* A plane: unit normal and distance (n . p + d = 0). */
typedef struct M783_PLANE_s {
    HuVecF n;
    float d;
} M783_PLANE;

/* __register_global_object chain entry. */
typedef struct M783_DTORLINK_s {
    struct M783_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M783_DTORLINK;


/* sphere.cpp (math.c): a sphere. */
typedef struct M783_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M783_SPHERE;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M783_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M783_PTMF;

typedef struct M783_TIMEROBJ_s M783_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M783_TIMEROBJ_s {
    M783_EVRECV recv; /* 0x00 */
    M783_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M783_PTMF state; /* 0x20 */
};


void fn_1_2692C(void);
s32 fn_1_26930(void);
M783_THREAD *fn_1_26954(M783_THREAD *th, u32 stackSize);
M783_THREAD *fn_1_269D0(M783_THREAD *th, s16 del);
u8 fn_1_26A34(M783_THREAD *th);
s32 fn_1_26A7C(M783_THREAD *th, s32 value);
s32 fn_1_26B00(M783_THREAD *th, s32 value);
void *fn_1_26B60(void *arg);
M783_OSTHREAD *fn_1_26BBC(M783_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M783_OSTHREAD *fn_1_26C44(M783_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_26CC0(M783_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M783_OSTHREAD *fn_1_26D84(M783_OSTHREAD *th, s16 del);
u32 fn_1_26E9C(M783_OSTHREAD *th);
BOOL fn_1_26F3C(u32 *stack, s32 mode);
void fn_1_26FB0(u32 *stack, u32 words);
M783_TIMER *fn_1_26FFC(M783_TIMER *timer, s32 type);
M783_TIMER *fn_1_27094(M783_TIMER *timer, s16 del);
void fn_1_270E8(M783_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_27130(M783_TIMER *timer);
void fn_1_27160(M783_TIMER *timer, float x, float y);
void fn_1_271A0(M783_TIMER *timer, s32 x, s32 y);
void fn_1_27250(M783_TIMER *timer, float *x, float *y);
void fn_1_27290(M783_TIMER *timer, s32 offType);
void fn_1_27314(M783_TIMER *timer);
void fn_1_27344(M783_TIMER *timer);
void fn_1_27370(M783_TIMER *timer);
void fn_1_273A0(M783_TIMER *timer);
u8 fn_1_273DC(M783_TIMER *timer);
void fn_1_2741C(M783_TIMER *timer, s32 recordTime);
void fn_1_27468(M783_TIMER *timer, u8 r, u8 g, u8 b);
BOOL fn_1_26360(M783_SPHERE *a, M783_SPHERE *b);
BOOL fn_1_26408(M783_SPHERE *a, M783_SPHERE *b, float ratio, float push);
BOOL fn_1_265D8(float *t, HuVecF *a0, M783_SPHERE *a1, HuVecF *b0, M783_SPHERE *b1);
/* game.c functions the library calls */
void fn_1_9370(M783_VECTOR *vec, s32 num, void *value);
char **fn_1_CD14(M783_VECTOR *vec, char **pos);
void fn_1_3E90(M783_VECTOR *vec, u32 num);
void fn_1_4470(M783_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_4AAC(M783_VECTOR *vec);
void *fn_1_4A20(M783_VECTOR *vec, s16 del);
void fn_1_3FC4(M783_VECTOR *vec, u32 num, u16 *value);
void fn_1_40C0(M783_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_1538(M783_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_2F70(double sec);
s32 fn_1_1B44(s32 sec);
HU3D_CAMERA *fn_1_F3B8(u16 mask);
M783_PANINFO *fn_1_F41C(u16 mask);
float fn_1_F480(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M783_PANINFO *info);
s32 fn_1_F5D4(float dist);
s16 fn_1_F6C8(HuVecF *screen, M783_PANINFO *info);
s32 fn_1_F7B8(s32 seNo);
void fn_1_F7E0(s32 seNo);
void fn_1_F808(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_F834(void);
void fn_1_F838(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_F898(s32 layout);
s32 fn_1_FCC0(u16 camMask, HuVecF *pos);
s16 fn_1_FE44(u16 mask, HuVecF *pos);
void fn_1_100DC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_104BC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1077C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_10A44(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10E3C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_1123C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1150C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_117CC(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1196C(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_11B04(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_11F50(s32 seNo, s16 pitch);
void fn_1_11F88(u16 mask);
void fn_1_120AC(u16 mask, float aspect);
float fn_1_12178(float *x0, float *x1, float y0, float y1);
void fn_1_1228C(float *a, float *b, float max, float min);
void fn_1_12428(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_12BAC(s32 layout);
void fn_1_12CAC(BOOL on);
void fn_1_12CE8(BOOL on);
void fn_1_12D24(u16 mask);
void fn_1_12D44(u16 mask);
void fn_1_12D68(float aspect);
float fn_1_12D78(float h, float w);
void fn_1_12DA0(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_12E7C(s32 overlap);
s32 fn_1_12E8C(void);
void fn_1_12E9C(s32 x);
void fn_1_12EE0(s32 y);
void fn_1_12F24(s32 x, s32 y);
void fn_1_12F5C(s32 *xs, s32 nx);
void fn_1_12FA4(s32 *ys, s32 ny);
void fn_1_12FEC(s32 *xs, s32 *ys, s32 nx, s32 ny);
M783_TREE *fn_1_131B8(void);
M783_TREE *fn_1_13238(M783_TREE *tree, s16 del);
void fn_1_132BC(void);
ANIMDATA *fn_1_13358(u32 dataNum);
M783_TREE *fn_1_13418(void);
void fn_1_13498(void);
void fn_1_13534(u32 *dataNum, s32 num);
ANIMDATA *fn_1_13624(u32 dataNum);
void fn_1_13700(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M783_TREE *fn_1_13848(M783_TREE *tree, s16 del);
M783_TREEPAIR *fn_1_138C4(M783_TREE *tree, u32 *key);
void fn_1_139EC(M783_TREENODE **result, M783_TREE *tree, u32 *key);
void fn_1_13AF8(M783_TREE *tree, M783_TREENODE *node);
void *fn_1_13F58(M783_TREE *tree);
void *fn_1_13F60(M783_TREE *tree);
M783_TREE *fn_1_13F64(M783_TREE *tree, u8 *comp, u8 *alloc);
M783_TREENODE *fn_1_13FA4(M783_TREE *tree, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair);
void fn_1_1410C(M783_TREENODE *x, M783_TREENODE *root);
void fn_1_1454C(M783_TREENODE *x, M783_TREENODE **root);
void fn_1_14614(M783_TREENODE *x, M783_TREENODE **root);
M783_TREE *fn_1_146DC(M783_TREE *tree, s16 del);
void fn_1_14738(void *alloc);
void fn_1_1473C(M783_TREE *tree);
void fn_1_14740(void *alloc, M783_TREENODE *node, s32 num);
void fn_1_14768(void *alloc, void *pair);
void *fn_1_1476C(s32 size);
void fn_1_147F0(void);
void fn_1_148BC(void *obj, void (*dtor)(void *, s32), M783_DTORLINK *link);
void fn_1_148E4(void);
void *fn_1_14A8C(u32 size);
void *fn_1_14B0C(u32 size);
void fn_1_14B8C(void *ptr);
void fn_1_14BF0(void *ptr);
void *fn_1_14C54(M783_MEMMAN *man, M783_MEMBLOCK *block, s32 size);
M783_MEMMAN *fn_1_14CE8(void *buf, s32 size);
void fn_1_14D38(M783_MEMMAN *man, void *ptr);
void fn_1_14E1C(M783_MEMMAN *man, M783_MEMBLOCK *block);
void fn_1_14E60(M783_MEMMAN *man, void *start, s32 size);
void *fn_1_14ED8(M783_MEMMAN *man, u32 size);
M783_MEMBLOCK *fn_1_14F40(M783_MEMMAN *man, u32 size);
void fn_1_14F98(M783_CAMERA *cam, float pitch, float yaw);
void fn_1_1505C(M783_CAMERA *cam, float pitch);
void fn_1_152B4(M783_CAMERA *cam, float roll);
void fn_1_15320(M783_CAMERA *cam);
void fn_1_1537C(M783_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_15424(M783_CAMERA *cam, Mtx out);
void fn_1_15478(M783_CAMERA *cam, HuVecF *ofs);
void fn_1_154E0(M783_CAMERA *cam, HuVecF *ofs);
void fn_1_15534(M783_CAMERA *cam);
void fn_1_155C8(M783_CAMERA *cam, HuVecF *pos);
void fn_1_15634(M783_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_156EC(M783_CAMERA *cam, u16 bit);
void fn_1_1572C(M783_CAMERA *cam, u16 bit);
void fn_1_1576C(M783_CAMERA *cam);
float fn_1_157A4(M783_CAMERA *cam, M783_FITVIEW *view, M783_VECTOR *targets);
M783_CAMFIT *fn_1_15870(M783_CAMFIT *fit, s16 del);
M783_VECTOR *fn_1_1593C(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_159D0(M783_VECTOR *vec, s16 del);
float fn_1_15A5C(M783_CAMERA *cam, M783_FITVIEW *view, M783_FITTARGET *target);
void fn_1_15B98(M783_CAMFIT *fit, M783_CAMERA *cam, M783_FITVIEW *view, M783_VECTOR *targets);
s32 fn_1_15C28(M783_CAMFIT *fit, M783_CAMERA *cam, M783_VECTOR *targets);
void fn_1_15DF0(M783_CAMFIT *fit, M783_FITVIEW *view);
void fn_1_15F90(M783_CAMFIT *fit);
void fn_1_16268(M783_CAMFIT *fit);
void fn_1_1633C(M783_CAMFIT *fit, M783_FITVIEW *view);
void fn_1_1664C(M783_CAMFIT *fit, M783_CAMERA *cam);
void fn_1_16714(M783_FITVIEW *view);
void fn_1_167A8(M783_FITVIEW *view, u16 bit);
void fn_1_16820(M783_FITVIEW *view, u16 bit);
void fn_1_16878(M783_VECTOR *vec, u32 num);
void fn_1_16A9C(M783_CAMERA *cam, M783_CAMQUAT *src);
void fn_1_16B3C(M783_CAMERA *cam, M783_CAMQUAT *dst);
void fn_1_16BA0(M783_CAMERA *cam, M783_CAMQUAT *a, M783_CAMQUAT *b, float t);
void fn_1_16CB0(M783_CAMERA *cam, M783_CAMERA *a, M783_CAMERA *b, float t);
M783_TAGPT *fn_1_16E20(M783_TAGPT *pt, s32 id);
M783_TAGPT *fn_1_16E98(M783_TAGPT *pt, M783_TAGPT *src);
M783_TAGPT *fn_1_16EDC(M783_TAGPT *pt, float *v, s32 id);
M783_TAGPT *fn_1_16F70(M783_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_1700C(M783_TAGPT *pt, M783_TAGPT *src);
void fn_1_17074(M783_TAGPT *pt, float *v);
void fn_1_17098(M783_TAGPT *pt, HuVecF *v);
M783_TAGPT *fn_1_170B4(M783_TAGPT *pt, s16 del);
void fn_1_17108(M783_VECTOR *out, s32 id);
void fn_1_171C8(M783_VECTOR *out, s32 id);
void fn_1_17288(M783_TAGPT *pt);
void fn_1_172A8(M783_TAGPT *pt);
void fn_1_172E4(M783_TAGPT *pt, s32 id);
void fn_1_172F4(M783_TAGPT *pt);
void fn_1_17308(M783_TAGPT *pt);
void fn_1_1731C(M783_TAGPT *pt);
void fn_1_17330(M783_TAGPT *pt);
M783_CAMMOTION *fn_1_17344(M783_CAMMOTION *cam, u32 dataNum, u16 camBit);
M783_CAMMOTION *fn_1_173DC(M783_CAMMOTION *cam, s16 del);
void fn_1_1746C(M783_CAMMOTION *cam, u16 camBit);
void fn_1_174F8(M783_CAMMOTION *cam, u16 camBit);
void fn_1_17554(M783_CAMMOTION *cam);
u8 fn_1_175A8(M783_CAMMOTION *cam);
float fn_1_175DC(M783_CAMMOTION *cam);
void fn_1_17654(M783_CAMMOTION *cam);
void fn_1_176B4(M783_LISTENER *listener);
M783_CAMMOTION *fn_1_176BC(M783_LISTENER *listener, s16 del);
M783_MODEL *fn_1_176C4(M783_MODEL *model, s16 del);
M783_CHARMODEL *fn_1_1771C(M783_CHARMODEL *chr, s32 charNo, s32 type);
M783_VECTOR *fn_1_177A8(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_17808(M783_VECTOR *vec, s16 del);
M783_CHARMODEL *fn_1_17860(M783_CHARMODEL *chr);
M783_CHARMODEL *fn_1_178B8(M783_CHARMODEL *chr, s16 del);
void fn_1_179CC(M783_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_17A10(M783_CHARMODEL *chr, u32 dataNum);
void fn_1_17AA0(M783_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_17B58(M783_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_17C28(M783_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_17D18(M783_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_17D54(M783_CHARMODEL *chr, float time);
float fn_1_17D90(M783_CHARMODEL *chr);
float fn_1_17DFC(M783_CHARMODEL *chr);
u8 fn_1_17E30(M783_CHARMODEL *chr);
u32 fn_1_17E74(M783_CHARMODEL *chr);
void fn_1_17EB0(M783_CHARMODEL *chr, u32 dataNum);
void fn_1_17F04(M783_CHARMODEL *chr);
void fn_1_17F4C(M783_CHARMODEL *chr);
u8 fn_1_17F94(M783_CHARMOT *entry, u32 dataNum);
s16 fn_1_17FA8(M783_CHARMODEL *chr, u32 dataNum);
void fn_1_1813C(M783_CHARMOT *begin, M783_CHARMOT *end, M783_CHARMOTFUNC *func);
void fn_1_181B4(M783_VECTOR *vec, M783_CHARMOT *pos, s32 num, M783_CHARMOT *value);
void *fn_1_187EC(M783_VECTOR *vec, s16 del);
void fn_1_18878(M783_VECTOR *vec);
void fn_1_188D4(void);
void fn_1_188D8(void);
M783_DEBUGCAM *fn_1_188DC(M783_DEBUGCAM *dbg);
void fn_1_18940(M783_DEBUGCAM *dbg, s32 a, s32 b);
M783_CAMERA *fn_1_18944(M783_CAMERA *dst, M783_CAMERA *src);
M783_BROADCASTER *fn_1_189A4(M783_BROADCASTER *bc);
M783_EVQUEUE *fn_1_18A5C(M783_EVQUEUE *queue, s16 del);
M783_EVQUEUE *fn_1_18AC4(M783_EVQUEUE *queue, s16 del);
M783_VECTOR *fn_1_18B24(M783_VECTOR *vec, s16 del);
M783_TREE *fn_1_18B7C(M783_TREE *map, s16 del);
M783_BROADCASTER *fn_1_18C00(M783_BROADCASTER *bc, s16 del);
void fn_1_18CCC(M783_TREE *map, s32 ch, void *value);
M783_CHPAIR *fn_1_18E78(M783_CHPAIR *pair, s16 del);
M783_CHPAIR *fn_1_18F0C(M783_CHPAIR *pair, s16 del);
void fn_1_18FA0(M783_TREE *map, void *value);
void *fn_1_19030(void *owner);
void *fn_1_19104(void *owner, s16 del);
void fn_1_19208(void);
void fn_1_192D8(M783_BROADCASTER *bc, M783_EVMSG *msg);
u8 fn_1_194A0(M783_EVRECV *recv, M783_EVMSG *msg);
void fn_1_194E0(M783_EVMSG *msg, float delay);
M783_EVRECV *fn_1_1975C(M783_EVRECV *recv);
M783_EVRECV *fn_1_19778(M783_EVRECV *recv, s16 del);
void fn_1_19864(M783_EVRECV *recv, s32 ch);
void fn_1_198B8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_19B7C(s32 ch, s32 p1, float delay);
M783_TREE *fn_1_19E34(M783_TREE *map, s16 del);
M783_SET *fn_1_19EB0(M783_SET *set, s16 del);
u8 fn_1_19F2C(M783_SET *set, void **value);
void fn_1_19FC8(M783_CHNODE **result, M783_TREE *map, s32 *ch);
void fn_1_1A0D4(M783_TREENODE **it);
void fn_1_1A18C(M783_TREE *map, M783_CHNODE *node);
void *fn_1_1A954(void *tree);
void *fn_1_1A95C(void *tree);
void *fn_1_1A960(void *tree);
void *fn_1_1A968(void *tree);
void fn_1_1A96C(M783_INSRESULT *result, M783_TREE *map, void *pair);
void *fn_1_1AAC0(M783_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1AB00(M783_SET *set, M783_TREENODE *node);
void fn_1_1AF60(M783_INSRESULT *result, M783_SET *set, void **value);
M783_SET *fn_1_1B09C(M783_SET *dst, M783_SET *src);
void *fn_1_1B1A0(M783_SET *set, u8 *comp, u8 *alloc);
void fn_1_1B1E0(M783_TREENODE **result, M783_SET *set, void **value);
M783_CHNODE *fn_1_1B2C8(M783_TREE *map, M783_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M783_TREENODE *fn_1_1B408(M783_SET *set, M783_TREENODE *parent, u8 left, u8 leftmost, void **value);
M783_TREENODE *fn_1_1B554(M783_SET *set, M783_TREENODE *src);
void fn_1_1BC44(u32 *parentColor, u8 red);
void fn_1_1BC70(M783_TREENODE *node, u8 red);
u8 fn_1_1BC9C(M783_TREENODE *node);
void fn_1_1BCCC(u32 *parentColor, M783_TREENODE *parent);
void fn_1_1BCE0(M783_SET *set, M783_TREENODE **it);
void fn_1_1BE1C(M783_TREENODE *z, M783_TREENODE *root);
void *fn_1_1CBFC(void *pair, s32 ch, M783_SET *set);
M783_SET *fn_1_1CC54(M783_SET *set, s16 del);
void *fn_1_1CCD8(void *owner, s16 del);
M783_EVRECV *fn_1_1CD34(M783_EVRECV *recv, s16 del);
float fn_1_1CD8C(float frames);
void fn_1_1CDA4(void *alloc);
void fn_1_1CDA8(void *alloc);
void fn_1_1CDAC(void *alloc);
void fn_1_1CDB0(void *alloc);
void fn_1_1CDB4(void *alloc);
void fn_1_1CDB8(void *alloc, void *ptr);
void fn_1_1CDE0(void *alloc);
void fn_1_1CDE4(void *alloc, void *ptr);
void fn_1_1CE0C(void *alloc, void *pair);
void fn_1_1CE38(void *alloc, M783_CHPAIR *dst, M783_CHPAIR *src);
void *fn_1_1CE8C(M783_CHPAIR *dst, M783_CHPAIR *src);
M783_SET *fn_1_1CED8(M783_SET *dst, M783_SET *src);
void fn_1_1CF14(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1CF48(void *alloc, u32 num);
void *fn_1_1CFAC(M783_VECTOR *vec, s16 del);
void fn_1_1D038(M783_VECTOR *vec);
void fn_1_1D094(M783_VECTOR *vec, M783_EVENT *first, M783_EVENT *last, u8 *alloc);
void fn_1_1D214(M783_VECTOR *vec, M783_EVENT *pos, s32 num, M783_EVENT *value);
void fn_1_1D918(M783_EVQUEUE *queue);
void fn_1_1D99C(M783_EVQUEUE *queue, M783_EVENT *event);
M783_EVQUEUE *fn_1_1DA30(M783_EVQUEUE *queue, u8 *comp, M783_VECTOR *src);
void fn_1_1DB14(M783_EVENT *first, M783_EVENT *last, u8 *comp);
void fn_1_1DC3C(M783_EVENT *first, M783_EVENT *last, u8 *comp);
void fn_1_1DD60(M783_EVENT *first, M783_EVENT *last, u8 *comp);
void fn_1_1DEE8(M783_EVENT *first, s32 len, s32 hole, M783_EVENT *value, u8 *comp);
void *fn_1_1DFD4(void *a, void *b);
void fn_1_1DFDC(char *msg);
M783_LISTENER *fn_1_1E018(M783_LISTENER *obj, s32 eventId);
M783_LISTENER *fn_1_1E09C(M783_LISTENER *obj, s16 del);
M783_LISTENER *fn_1_1E0F4(M783_LISTENER *obj, s16 del);
M783_GOBJMAN *fn_1_1E160(M783_GOBJMAN *man);
M783_TREE *fn_1_1E1EC(M783_TREE *map, s16 del);
M783_GOBJMAN *fn_1_1E270(M783_GOBJMAN *man, s16 del);
void fn_1_1E49C(M783_GOBJMAN *man, M783_LISTENER *obj);
void fn_1_1E584(M783_LINKNODE *node);
void fn_1_1E5B8(M783_GOBJMAN *man, M783_TREEPAIR *pair);
void fn_1_1E724(void);
void fn_1_1E8D4(s32 id, void (*func)(void));
void fn_1_1E9DC(s32 id, void (*func)(void));
M783_LINKNODE *fn_1_1EAE4(s32 id);
s32 fn_1_1EB70(s32 id);
void fn_1_1EC64(s32 id, M783_VECTOR *out);
M783_TREE *fn_1_1ED94(M783_TREE *map, s16 del);
M783_TREE *fn_1_1EE10(M783_TREE *map, s16 del);
M783_TREE *fn_1_1EE94(M783_TREE *map, s16 del);
void fn_1_1EF10(M783_TREENODE **result, M783_TREE *map, s32 *key);
M783_TREEPAIR *fn_1_1F01C(M783_TREE *map, s32 *key);
u8 fn_1_1F144(M783_TREE *map, s32 *key);
void fn_1_1F288(M783_TREENODE **result, M783_TREE *map, s32 *key);
void fn_1_1F394(M783_TREE *map, M783_TREENODE *node);
void *fn_1_1F7F4(void *tree);
void *fn_1_1F7FC(void *tree);
void fn_1_1F800(M783_INSRESULT *result, M783_TREE *map, M783_TREEPAIR *pair);
void fn_1_1F954(M783_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1F994(M783_TREE *map, M783_TREENODE *node);
void *fn_1_1FDF4(void *tree);
void *fn_1_1FDFC(void *tree);
void fn_1_1FE00(M783_INSRESULT *result, M783_TREE *map, M783_TREEPAIR *pair);
void fn_1_1FF54(M783_TREE *map, u8 *comp, u8 *alloc);
M783_TREENODE *fn_1_1FF94(M783_TREE *map, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair);
M783_TREENODE *fn_1_200FC(M783_TREE *map, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair);
void fn_1_20264(M783_TREE *map, M783_TREENODE **it);
void *fn_1_203A0(void *obj, s16 del);
void fn_1_203FC(M783_LINKNODE *list, void (*func)(M783_LINKNODE *));
M783_LINKNODE *fn_1_204EC(M783_LINKNODE *node, s16 del);
void fn_1_20544(void *alloc);
void fn_1_20548(void *alloc);
void fn_1_2054C(void *alloc);
void fn_1_20550(void *alloc);
void fn_1_20554(void *alloc, void *ptr);
void fn_1_2057C(void *alloc);
void fn_1_20580(void *alloc, void *ptr);
void fn_1_205A8(void *alloc);
M783_HOOKOBJ *fn_1_205AC(M783_HOOKOBJ *obj);
M783_HOOKOBJ *fn_1_20600(M783_HOOKOBJ *obj, s16 del);
void fn_1_20674(HU3D_MODEL *model, Mtx *mtx);
void fn_1_206B8(M783_LINKNODE *node);
M783_LINKNODE *fn_1_206C4(M783_LINKNODE *node, s16 del);
void fn_1_20728(M783_LINKNODE *node);
void fn_1_2074C(M783_LINKNODE *node, M783_LINKNODE *head);
void fn_1_2077C(M783_LINKNODE *node, M783_LINKNODE *head);
void fn_1_207AC(M783_LINKNODE *src, M783_LINKNODE *dst);
void fn_1_20834(M783_LINKNODE *list, u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *));
M783_LINKNODE *fn_1_208EC(u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *), M783_LINKNODE *list);
M783_LINKNODE *fn_1_20F94(M783_LINKNODE **list);
M783_LINKNODE *fn_1_20FE8(u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *), M783_LINKNODE *a, M783_LINKNODE *b);
M783_MGCORE *fn_1_21094(M783_MGCORE *core);
M783_MGCORE *fn_1_21118(M783_MGCORE *core, s16 del);
void fn_1_21220(M783_MGCORE *core, s32 objMax, s32 prio);
void fn_1_212A4(M783_MGCORE *core);
void fn_1_2130C(void);
void fn_1_21320(OMOBJ *obj);
u8 fn_1_213C4(M783_MGCORE *core);
void fn_1_21430(OMOBJ *obj);
void fn_1_2152C(s32 player);
BOOL fn_1_215A0(s32 player);
void fn_1_21614(void);
void fn_1_21674(void);
BOOL fn_1_216D4(void);
void fn_1_21750(void);
void fn_1_21930(s32 mes);
void fn_1_219B0(void);
void fn_1_219DC(void);
void fn_1_21A08(void);
void fn_1_21A2C(void);
void fn_1_21A30(M783_THREAD *thread);
void fn_1_21A90(M783_THREAD *thread);
void *fn_1_21AF0(void *obj, s16 del);
void fn_1_21B4C(void);
void fn_1_21BCC(M783_MGCORE *core);
void fn_1_21BD0(M783_MODEL *model);
M783_MODEL *fn_1_21C4C(M783_MODEL *model, void *data);
M783_MODEL *fn_1_21CE8(M783_MODEL *model, u32 dataNum);
void fn_1_21D2C(M783_MODEL *model, u32 dataNum);
M783_MODEL *fn_1_21DCC(M783_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_21E68(s32 type);
M783_MODEL *fn_1_21ED4(M783_MODEL *model, s32 charNo, s32 type);
M783_MODEL *fn_1_21FE8(M783_MODEL *model, M783_MODEL *src);
M783_MODEL *fn_1_22098(M783_MODEL *model, M783_MODEL *src);
void fn_1_2214C(M783_MODEL *model, s16 id);
void fn_1_22194(M783_MODEL *model, u32 attr);
void fn_1_221CC(M783_MODEL *model, u32 attr);
u32 fn_1_22204(M783_MODEL *model);
void fn_1_22238(M783_MODEL *model, M783_XFORMOBJ *obj);
void fn_1_222B4(M783_MODEL *model, HuVecF *pos);
void fn_1_222FC(M783_MODEL *model, HuVecF *pos);
void fn_1_22344(M783_MODEL *model, HuVecF *rot);
void fn_1_2238C(M783_MODEL *model, HuVecF *rot);
void fn_1_223D4(M783_MODEL *model, float rotY);
float fn_1_22424(M783_MODEL *model);
void fn_1_22460(M783_MODEL *model, HuVecF *scale);
void fn_1_224A8(M783_MODEL *model, float scale);
void fn_1_224F0(M783_MODEL *model, float tpLvl);
void fn_1_22528(M783_MODEL *model, s16 layer);
void fn_1_22560(M783_MODEL *model, u16 camBit);
u8 fn_1_22598(M783_MODEL *model, u16 camBit);
s16 fn_1_225E4(M783_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_2264C(M783_MODEL *model, u8 dynamic);
void fn_1_22690(M783_MODEL *model, HuVecF *amb);
void fn_1_226D4(M783_MODEL *model, void *hookData);
MtxPtr fn_1_226F4(M783_MODEL *model);
void fn_1_22714(M783_MODEL *model, Mtx mtx);
void fn_1_2277C(M783_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_227C0(M783_MODEL *model, char *objName);
void fn_1_2280C(M783_MODEL *model, M783_VECTOR *out);
void fn_1_228B8(M783_MODEL *model, M783_VECTOR *out, char *exclude);
M783_VECTOR *fn_1_22950(M783_VECTOR *vec, s16 del);
M783_VECTOR *fn_1_229E4(M783_VECTOR *vec, s16 del);
void fn_1_22A70(M783_MODEL *model, M783_VECTOR *out, M783_VECTOR *exclude);
void fn_1_22BEC(M783_MODEL *model);
void fn_1_22C1C(M783_MODEL *model, char *objName);
void fn_1_22C80(M783_MODEL *model, char *objName);
void fn_1_22CE4(M783_MODEL *model);
void fn_1_22D14(M783_MODEL *model);
void fn_1_22D44(M783_MODEL *model, char *objName);
void fn_1_22D7C(M783_MODEL *model);
void fn_1_22DAC(M783_MODEL *model, char *objName);
void fn_1_22E10(M783_MODEL *model, char *objName);
void fn_1_22E70(M783_MODEL *model, char *objName);
void fn_1_22ED0(M783_MODEL *model, char *objName);
void fn_1_22F64(M783_MODEL *model, char *objName);
HuVecF *fn_1_22FF8(M783_MODEL *model, char *objName, HuVecF *pos);
void fn_1_23048(M783_MODEL *model, float time);
void fn_1_23080(M783_MODEL *model, float time);
void fn_1_230B8(M783_MODEL *model, float time);
void fn_1_230F0(M783_MODEL *model, float start, float end);
float fn_1_23168(M783_MODEL *model);
float fn_1_231EC(M783_MODEL *model);
float fn_1_23220(M783_MODEL *model);
float fn_1_23254(M783_MODEL *model);
float fn_1_23288(M783_MODEL *model);
float fn_1_232BC(M783_MODEL *model);
void fn_1_232F0(M783_MODEL *model, float speed, u8 perSecond);
void fn_1_233F8(M783_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_23498(M783_MODEL *model);
u8 fn_1_23500(M783_MODEL *model);
u8 fn_1_23628(M783_MODEL *model);
void fn_1_2366C(M783_MODEL *model);
void fn_1_2369C(M783_MODEL *model);
void fn_1_236CC(M783_MODEL *model, char *objName, u32 attr);
void fn_1_2370C(M783_MODEL *model, char *objName, s16 hookId);
void fn_1_2374C(M783_MODEL *model);
void fn_1_2377C(M783_MODEL *model, char *objName, s16 id);
void fn_1_237D0(void);
void fn_1_237E4(void);
void fn_1_237F8(M783_MT *mt, u32 seed);
void fn_1_2386C(M783_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_23A30(M783_MT *mt);
s32 fn_1_23BBC(M783_MT *mt);
float fn_1_23D54(M783_MT *mt);
float fn_1_23F18(M783_MT *mt);
float fn_1_240DC(M783_MT *mt);
double fn_1_242B0(M783_MT *mt);
float fn_1_24628(M783_MT *mt);
void fn_1_247F8(M783_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c);
void fn_1_2487C(M783_PLANE *plane, HuVecF *normal, HuVecF *point);
M783_PLAYER *fn_1_248D8(M783_PLAYER *player, s32 playerNo, s32 type);
M783_PLAYER *fn_1_24940(M783_PLAYER *player, s16 del);
void fn_1_24998(M783_PLAYER *player, s32 playerNo);
s32 fn_1_249A0(M783_PLAYER *player);
s16 fn_1_24A08(M783_PLAYER *player);
s16 fn_1_24A24(M783_PLAYER *player);
u8 fn_1_24A40(M783_PLAYER *player);
s16 fn_1_24A6C(M783_PLAYER *player);
void fn_1_24A88(M783_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_24B58(void);
u16 fn_1_24D10(M783_PLAYER *player);
u16 fn_1_24DC0(M783_PLAYER *player);
u16 fn_1_24E70(M783_PLAYER *player);
float fn_1_24F20(M783_PLAYER *player);
float fn_1_24FE8(M783_PLAYER *player);
float fn_1_250B0(M783_PLAYER *player);
float fn_1_25178(M783_PLAYER *player);
float fn_1_25240(M783_PLAYER *player);
float fn_1_25308(M783_PLAYER *player);
u8 fn_1_253D0(M783_PLAYER *player);
u8 fn_1_2547C(M783_PLAYER *player);
u8 fn_1_25528(M783_PLAYER *player);
u16 fn_1_255D4(M783_PLAYER *player);
u16 fn_1_25680(M783_PLAYER *player);
float fn_1_2572C(M783_PLAYER *player);
void fn_1_2577C(u8 on);
void fn_1_2578C(u32 seed);
s32 fn_1_257BC(void);
s32 fn_1_257E4(s32 max);
float fn_1_25840(void);
float fn_1_25868(float max);
float fn_1_258A0(float min, float max);
void fn_1_258F0(void);
#endif

s32 fn_1_14944(void *ptmf);
s32 fn_1_14974(void *a, void *b);
