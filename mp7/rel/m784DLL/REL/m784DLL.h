#ifndef M784DLL_H
#define M784DLL_H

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
typedef struct M784_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M784_PANINFO;

typedef struct M784_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M784_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M784_FILE_s {
    u8 data[0x50];
} M784_FILE;
extern M784_FILE __files[];
#define M784_STDERR stderr
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M784_TREENODE_s {
    struct M784_TREENODE_s *left; /* 0x00 */
    struct M784_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M784_TREENODE;

typedef struct M784_TREE_s {
    u32 size; /* 0x00 */
    M784_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M784_TREENODE *leftmost; /* 0x0C */
} M784_TREE;

typedef struct M784_TREEPAIR_s {
    u32 key;
    void *value;
} M784_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M784_MEMBLOCK_s {
    struct M784_MEMBLOCK_s *next; /* 0x00 */
    struct M784_MEMBLOCK_s *prev; /* 0x04 */
    struct M784_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x24];
} M784_MEMBLOCK;

typedef struct M784_MEMMAN_s {
    M784_MEMBLOCK *freeList; /* 0x00 */
    M784_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M784_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M784_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M784_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M784_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M784_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M784_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M784_FITVIEW;

typedef struct M784_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M784_FITTARGET;

typedef struct M784_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M784_VECTOR pts; /* 0x34: HuVecF */
    M784_VECTOR rad; /* 0x40: float */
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
} M784_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M784_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M784_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M784_SET_s {
    u32 size; /* 0x00 */
    M784_TREENODE *root; /* 0x04: the header node's left */
    M784_TREENODE *leftmost; /* 0x08 */
} M784_SET;

typedef struct M784_CHNODE_s {
    struct M784_CHNODE_s *left; /* 0x00 */
    struct M784_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 pad64;
    s32 ch; /* 0x0C */
    M784_SET set; /* 0x10 */
} M784_CHNODE;

typedef struct M784_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M784_EVMSG;

typedef struct M784_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M784_EVENT;

typedef struct M784_EVQUEUE_s {
    M784_VECTOR events; /* 0x00: M784_EVENT */
    u8 comp; /* 0x0C */
} M784_EVQUEUE;

typedef struct M784_BROADCASTER_s {
    M784_TREE channels; /* 0x00 */
    M784_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M784_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M784_EVRECV_s {
    void **vtbl;
} M784_EVRECV;

typedef struct M784_EVFUNC_s {
    u8 (*func)(M784_EVRECV *recv, M784_EVMSG *msg);
    M784_EVMSG *msg;
} M784_EVFUNC;

typedef struct M784_INSRESULT_s {
    void *node;
    u8 inserted;
} M784_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M784_CHPAIR_s {
    s32 ch;
    M784_SET set;
} M784_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M784_DEBUGCAM_s {
    M784_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M784_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M784_LINKNODE_s {
    struct M784_LINKNODE_s *prev; /* 0x00 */
    struct M784_LINKNODE_s *next; /* 0x04 */
} M784_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M784_LISTENER_s {
    M784_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M784_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M784_GOBJMAN_s {
    M784_TREE lists; /* 0x00: map<s32, M784_LINKNODE *> */
    M784_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M784_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M784_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M784_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M784_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M784_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M784_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M784_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M784_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M784_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} M784_OSSEM;

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M784_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M784_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M784_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M784_OSTHREAD os; /* 0x008 */
    M784_OSSEM sem; /* 0x328 */
    s32 value; /* 0x334 */
    void *coro;
    u8 done;
} M784_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M784_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M784_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M784_MODEL_s {
    s16 id; /* 0x00 */
} M784_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M784_HOOKOBJ_s {
    M784_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M784_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's fn_1_1CF64 applies it to a model). */
typedef struct M784_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M784_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M784_CAMMOTION_s {
    M784_MODEL model; /* 0x00 */
    M784_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M784_CAMMOTION;

typedef struct M784_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M784_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M784_CHARMODEL_s {
    M784_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M784_VECTOR motions; /* 0x08: M784_CHARMOT */
} M784_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M784_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M784_CHARMODEL chr; /* 0x04 */
} M784_PLAYER;

typedef struct M784_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M784_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M784_DTORLINK_s {
    struct M784_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M784_DTORLINK;


/* An angle kept inside [min, max), wrapping around. */
typedef struct M784_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M784_WRAPANGLE;

/* A computer player's pad: a stick that turns toward a wanted direction, and buttons. */
typedef struct M784_COMPAD_s {
    u16 camBit; /* 0x00 */
    M784_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M784_COMPAD;

/* scorebox.cpp: a player's score box. */
typedef struct M784_SCOREBOX_s {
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
} M784_SCOREBOX;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M784_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M784_PTMF;

/* A player's entry in the world (0x28). */
typedef struct M784_WPLAYER_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    s32 unk18; /* 0x18 */
    s32 animNo; /* 0x1C: the picture under the player */
    s32 unk20; /* 0x20 */
    u8 inside; /* 0x24: standing on a spot */
    u8 out; /* 0x25: the player's side is out */
    u8 pad26[2];
} M784_WPLAYER;

/* A spot on a side's board (0x24). */
typedef struct M784_SPOT_s {
    HuVecF pos; /* 0x00 */
    s32 value; /* 0x0C */
    s32 open; /* 0x10 */
    s32 unk14; /* 0x14 */
    u32 mask; /* 0x18 */
    s32 animNo; /* 0x1C */
    u8 unk20; /* 0x20 */
    u8 lit; /* 0x21 */
    u8 pad22[2];
} M784_SPOT;

/* The world (lbl_1_bss_10). */
typedef struct M784_WORLD_s {
    M784_LISTENER listener; /* 0x000 */
    M784_EVRECV recv; /* 0x010 */
    M784_VECTOR a; /* 0x014 */
    M784_WPLAYER players[8]; /* 0x020: two per side */
    s32 frame; /* 0x160 */
    s32 phase; /* 0x164: 8 once the results are shown */
    s32 sideLeft[4]; /* 0x168 */
    s32 sideRemain[4]; /* 0x178: spots still to fill */
    s32 unk188[4]; /* 0x188 */
    s32 outCount; /* 0x198 */
    M784_SPOT spots[4][6]; /* 0x19C */
    M784_PTMF state; /* 0x4FC */
} M784_WORLD;

/* The second world object (lbl_1_bss_28): the four player stage models at 0x18. */
/* The part of a model object a lid spins (rot at 0x28). */
typedef HSF_OBJECT M784_OBJXFORM;

/* A lid over a spot that flies off when it opens (0x38). */
typedef struct M784_LID_s {
    M784_MODEL *model; /* 0x00 */
    HuVecF vel; /* 0x04 */
    HuVecF pos; /* 0x10 */
    HuVecF home; /* 0x1C */
    HuVecF unk28; /* 0x28 */
    M784_OBJXFORM *obj; /* 0x34 */
} M784_LID;

typedef struct M784_STAGEW_s {
    M784_LISTENER listener; /* 0x000 */
    M784_EVRECV recv; /* 0x010 */
    M784_MODEL *model; /* 0x014 */
    M784_MODEL *models[4]; /* 0x018 */
    M784_MODEL *boards[4]; /* 0x028 */
    M784_MODEL *holes[4][6]; /* 0x038 */
    u32 slots[8]; /* 0x0F8 */
    s32 timer; /* 0x118 */
    M784_LID lids[4][6]; /* 0x11C */
    s32 se; /* 0x660 */
    M784_PTMF state; /* 0x664 */
} M784_STAGEW;

/* The camera director (0x20C, lbl_1_bss_2C): splits the screen into four views. */
typedef struct M784_CAMDIR_s {
    M784_LISTENER listener; /* 0x000 */
    M784_EVRECV recv; /* 0x010 */
    u8 pad14[0x1A0];
    M784_DEBUGCAM dbg; /* 0x1B4 */
    s32 timer; /* 0x1DC */
    s32 split[3]; /* 0x1E0: where the views meet */
    u8 pad1EC[0x10];
    u8 sliding; /* 0x1FC */
    u8 pad1FD[3];
    M784_PTMF state; /* 0x200 */
} M784_CAMDIR;

/* Debug outlines over every spot (0x13C). */
typedef struct M784_SPOTDBG_s {
    M784_LISTENER listener; /* 0x000 */
    M784_HOOKOBJ hook; /* 0x010 */
    HuVecF pos[4][6]; /* 0x018 */
    float size; /* 0x138 */
} M784_SPOTDBG;

/* A particle effect object (a game object holding a particle model). */
typedef struct M784_PART_s {
    M784_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    u8 pad12[6];
    HU3D_PARTICLE *part; /* 0x18 */
    HuVecF unk1C; /* 0x1C */
    HuVecF pos; /* 0x28 */
    u8 done; /* 0x34 */
    u8 pad35[3];
    float time; /* 0x38 */
    s32 frame; /* 0x3C */
} M784_PART;

/* Confetti thrown over a spot (0x9C). */
typedef struct M784_CONFETTI_s {
    M784_PART base; /* 0x00 */
    u8 pad40[0x34];
    M784_EVRECV recv; /* 0x74 */
    M784_PTMF state; /* 0x78 */
    s32 timer; /* 0x84 */
    u32 pad88;
    s32 dir; /* 0x8C */
    s32 spot; /* 0x90 */
    s32 side; /* 0x94 */
    s32 kind; /* 0x98 */
} M784_CONFETTI;

/* Sparkles over a lit spot, and a ring that bursts out (both 0x80). */
typedef struct M784_GLOW_s {
    M784_PART base; /* 0x00 */
    u32 pad40;
    s32 max; /* 0x44 */
    s32 side; /* 0x48 */
    s32 spot; /* 0x4C */
    u8 pad50[0x14];
    float scaleMax; /* 0x64 */
    float speed; /* 0x68 */
    u8 pad6C[8];
    M784_PTMF state; /* 0x74 */
} M784_GLOW;

/* The stage: a vector at 0 and the stage models at 0xC (lbl_1_bss_5C). */
typedef struct M784_STAGE_s {
    M784_VECTOR a; /* 0x00 */
    M784_VECTOR models; /* 0x0C */
} M784_STAGE;

/* What the minigame object holds (0x4C). */
typedef struct M784_SCENE_s {
    u8 events[4]; /* 0x00 */
    M784_GOBJMAN man; /* 0x04 */
    M784_STAGE stage; /* 0x34 */
} M784_SCENE;

/* The minigame object (0x378): core, script thread and event receiver. */
typedef struct M784_GAME_s {
    M784_MGCORE core; /* 0x000 */
    M784_THREAD thread; /* 0x030 */
    M784_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    M784_SCENE *scene; /* 0x370 */
} M784_GAME;

typedef struct M784_TIMEROBJ_s M784_TIMEROBJ;

/* A player's controller (the pad, or a computer): vtbl[2] deletes it, vtbl[4] reads it. */
typedef struct M784_CTRL_s {
    void **vtbl; /* 0x00: an event receiver */
    u32 pad4;
    u8 isCom; /* 0x08 */
    u8 pad9[3];
    u32 btn; /* 0x0C: buttons pressed this frame */
    float stickX; /* 0x10 */
    float stickY; /* 0x14 */
    float stick2X; /* 0x18 */
    float stick2Y; /* 0x1C */
    s32 playerNo; /* 0x20 */
    s32 side; /* 0x24 */
    s32 target; /* 0x28: the spot the computer goes for */
} M784_CTRL;

/* A computer player's controller (0x50). */
typedef struct M784_COMCTRL_s {
    M784_CTRL base; /* 0x00 */
    HuVecF goal; /* 0x2C */
    s32 level; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 timer; /* 0x40 */
    M784_PTMF state; /* 0x44 */
} M784_COMCTRL;

/* The minigame timer (0x2C, lbl_1_bss_58). */
struct M784_TIMEROBJ_s {
    M784_EVRECV recv; /* 0x00 */
    M784_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M784_PTMF state; /* 0x20 */
};

/* The mark on the floor under a player (0x2C). */
typedef struct M784_MARK_s {
    M784_LISTENER listener; /* 0x00 */
    M784_HOOKOBJ hook; /* 0x10 */
    HuVecF pos; /* 0x18 */
    s32 playerNo; /* 0x24 */
    void *anim; /* 0x28 */
} M784_MARK;

/* A player in the game (0x88): walks along its board and taps the picture it stands by. */
typedef struct M784_GPLAYER_s {
    M784_LISTENER listener; /* 0x00 */
    M784_PLAYER player; /* 0x10 */
    M784_EVRECV recv; /* 0x28 */
    M784_CTRL *ctrl; /* 0x2C */
    s16 charMot; /* 0x30 */
    u8 pad32[2];
    s32 playerNo; /* 0x34 */
    s32 side; /* 0x38 */
    s32 hits; /* 0x3C */
    u32 pad40;
    float rotY; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF rot; /* 0x54 */
    HuVecF hookPos; /* 0x60 */
    M784_MODEL *item; /* 0x6C */
    char *hook0; /* 0x70 */
    char *hook1; /* 0x74 */
    s32 timer; /* 0x78 */
    M784_PTMF state; /* 0x7C */
} M784_GPLAYER;

/* The sign over a player that shows the picture under them (0x78). */
typedef struct M784_SIGN_s {
    M784_LISTENER listener; /* 0x00 */
    M784_HOOKOBJ hook; /* 0x10 */
    M784_EVRECV recv; /* 0x18 */
    ANIMDATA *anims[6]; /* 0x1C */
    ANIMDATA *frame; /* 0x34 */
    ANIMDATA *shadow; /* 0x38 */
    HuVecF pos; /* 0x3C */
    HuVecF ofs; /* 0x48 */
    s32 playerNo; /* 0x54 */
    s32 side; /* 0x58 */
    s32 animNo; /* 0x5C */
    s32 unk60; /* 0x60 */
    float scale; /* 0x64 */
    u8 unk68; /* 0x68 */
    M784_PTMF state; /* 0x6C */
} M784_SIGN;

HU3D_CAMERA *fn_1_BC50(u16 mask);
M784_PANINFO *fn_1_BCB4(u16 mask);
float fn_1_BD18(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M784_PANINFO *info);
s32 fn_1_BE6C(float dist);
s16 fn_1_BF60(HuVecF *screen, M784_PANINFO *info);
s32 fn_1_C050(s32 seNo);
void fn_1_C078(s32 seNo);
void fn_1_C0A0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_C0CC(void);
void fn_1_C0D0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_C130(s32 layout);
s32 fn_1_C558(u16 camMask, HuVecF *pos);
s16 fn_1_C6DC(u16 mask, HuVecF *pos);
void fn_1_C974(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_CD54(u16 mask, s32 seId, HuVecF *pos);
void fn_1_D014(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_D2DC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_D6D4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_DAD4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_DDA4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_E064(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_E204(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_E39C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_E7E8(s32 seNo, s16 pitch);
void fn_1_E820(u16 mask);
void fn_1_E944(u16 mask, float aspect);
float fn_1_EA10(float *x0, float *x1, float y0, float y1);
void fn_1_EB24(float *a, float *b, float max, float min);
void fn_1_ECC0(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_F444(s32 layout);
void fn_1_F544(BOOL on);
void fn_1_F580(BOOL on);
void fn_1_F5BC(u16 mask);
void fn_1_F5DC(u16 mask);
void fn_1_F600(float aspect);
float fn_1_F610(float h, float w);
void fn_1_F638(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_F714(s32 overlap);
s32 fn_1_F724(void);
void fn_1_F734(s32 x);
void fn_1_F778(s32 y);
void fn_1_F7BC(s32 x, s32 y);
void fn_1_F7F4(s32 *xs, s32 nx);
void fn_1_F83C(s32 *ys, s32 ny);
void fn_1_F884(s32 *xs, s32 *ys, s32 nx, s32 ny);
M784_TREE *fn_1_FA50(void);
M784_TREE *fn_1_FAD0(M784_TREE *tree, s16 del);
void fn_1_FB54(void);
ANIMDATA *fn_1_FBF0(u32 dataNum);
M784_TREE *fn_1_FCB0(void);
void fn_1_FD30(void);
void fn_1_FDCC(u32 *dataNum, s32 num);
ANIMDATA *fn_1_FEBC(u32 dataNum);
void fn_1_FF98(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M784_TREE *fn_1_100E0(M784_TREE *tree, s16 del);
M784_TREEPAIR *fn_1_1015C(M784_TREE *tree, u32 *key);
void fn_1_10284(M784_TREENODE **result, M784_TREE *tree, u32 *key);
void fn_1_10390(M784_TREE *tree, M784_TREENODE *node);
void *fn_1_107F0(M784_TREE *tree);
void *fn_1_107F8(M784_TREE *tree);
M784_TREE *fn_1_107FC(M784_TREE *tree, u8 *comp, u8 *alloc);
M784_TREENODE *fn_1_1083C(M784_TREE *tree, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair);
void fn_1_109A4(M784_TREENODE *x, M784_TREENODE *root);
void fn_1_10DE4(M784_TREENODE *x, M784_TREENODE **root);
void fn_1_10EAC(M784_TREENODE *x, M784_TREENODE **root);
M784_TREE *fn_1_10F74(M784_TREE *tree, s16 del);
void fn_1_10FD0(void *alloc);
void fn_1_10FD4(M784_TREE *tree);
void fn_1_10FD8(void *alloc, M784_TREENODE *node, s32 num);
void fn_1_11000(void *alloc, void *pair);
void *fn_1_11004(s32 size);
void fn_1_11088(void);
void *fn_1_1129C(u32 size);
void *fn_1_1131C(u32 size);
void fn_1_1139C(void *ptr);
void fn_1_11400(void *ptr);
void *fn_1_11464(M784_MEMMAN *man, M784_MEMBLOCK *block, s32 size);
M784_MEMMAN *fn_1_114F8(void *buf, s32 size);
void fn_1_11548(M784_MEMMAN *man, void *ptr);
void fn_1_1162C(M784_MEMMAN *man, M784_MEMBLOCK *block);
void fn_1_11670(M784_MEMMAN *man, void *start, s32 size);
void *fn_1_116E8(M784_MEMMAN *man, u32 size);
M784_MEMBLOCK *fn_1_11750(M784_MEMMAN *man, u32 size);
void fn_1_117A8(M784_CAMERA *cam, float pitch, float yaw);
void fn_1_1186C(M784_CAMERA *cam, float pitch);
void fn_1_11AC4(M784_CAMERA *cam, float roll);
void fn_1_11B30(M784_CAMERA *cam);
void fn_1_11B8C(M784_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_11C34(M784_CAMERA *cam, Mtx out);
void fn_1_11C88(M784_CAMERA *cam, HuVecF *ofs);
void fn_1_11CF0(M784_CAMERA *cam, HuVecF *ofs);
void fn_1_11D44(M784_CAMERA *cam);
void fn_1_11DD8(M784_CAMERA *cam, HuVecF *pos);
void fn_1_11E44(M784_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_11EFC(M784_CAMERA *cam, u16 bit);
void fn_1_11F3C(M784_CAMERA *cam, u16 bit);
void fn_1_11F7C(M784_CAMERA *cam);
float fn_1_11FB4(M784_CAMERA *cam, M784_FITVIEW *view, M784_VECTOR *targets);
M784_CAMFIT *fn_1_12080(M784_CAMFIT *fit, s16 del);
M784_VECTOR *fn_1_1214C(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_121E0(M784_VECTOR *vec, s16 del);
float fn_1_1226C(M784_CAMERA *cam, M784_FITVIEW *view, M784_FITTARGET *target);
M784_VECTOR *fn_1_123A8(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_1243C(M784_VECTOR *vec, s16 del);
void fn_1_124C8(M784_CAMFIT *fit, M784_CAMERA *cam, M784_FITVIEW *view, M784_VECTOR *targets);
s32 fn_1_12558(M784_CAMFIT *fit, M784_CAMERA *cam, M784_VECTOR *targets);
void fn_1_12720(M784_CAMFIT *fit, M784_FITVIEW *view);
void fn_1_128C0(M784_CAMFIT *fit);
void fn_1_12B98(M784_CAMFIT *fit);
void fn_1_12C6C(M784_CAMFIT *fit, M784_FITVIEW *view);
void fn_1_12F7C(M784_CAMFIT *fit, M784_CAMERA *cam);
void fn_1_13044(M784_FITVIEW *view);
void fn_1_130D8(M784_FITVIEW *view, u16 bit);
void fn_1_13150(M784_FITVIEW *view, u16 bit);
M784_VECTOR *fn_1_131A8(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_13208(M784_VECTOR *vec, s16 del);
void fn_1_13260(M784_VECTOR *vec, s32 num, void *value);
void fn_1_13358(M784_VECTOR *vec, u32 num);
void fn_1_1348C(M784_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_13A80(M784_VECTOR *vec, u32 num);
void fn_1_13CA4(M784_VECTOR *vec);
void *fn_1_13D00(M784_VECTOR *vec, s16 del);
void fn_1_13DA4(M784_CAMERA *cam, M784_CAMQUAT *src);
void fn_1_13E44(M784_CAMERA *cam, M784_CAMQUAT *dst);
void fn_1_13EA8(M784_CAMERA *cam, M784_CAMQUAT *a, M784_CAMQUAT *b, float t);
void fn_1_13FB8(M784_CAMERA *cam, M784_CAMERA *a, M784_CAMERA *b, float t);
M784_CAMMOTION *fn_1_14128(M784_CAMMOTION *cam, u32 dataNum, u16 camBit);
M784_CAMMOTION *fn_1_141C0(M784_CAMMOTION *cam, s16 del);
void fn_1_14250(M784_CAMMOTION *cam, u16 camBit);
void fn_1_142DC(M784_CAMMOTION *cam, u16 camBit);
void fn_1_14338(M784_CAMMOTION *cam);
u8 fn_1_1438C(M784_CAMMOTION *cam);
float fn_1_143C0(M784_CAMMOTION *cam);
void fn_1_14438(M784_CAMMOTION *cam);
void fn_1_14498(M784_LISTENER *listener);
M784_CAMMOTION *fn_1_144A0(M784_LISTENER *listener, s16 del);
M784_MODEL *fn_1_144A8(M784_MODEL *model, s16 del);
M784_CHARMODEL *fn_1_14500(M784_CHARMODEL *chr, s32 charNo, s32 type);
M784_VECTOR *fn_1_1458C(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_145EC(M784_VECTOR *vec, s16 del);
M784_MODEL *fn_1_14644(M784_MODEL *model, s16 del);
M784_CHARMODEL *fn_1_146A4(M784_CHARMODEL *chr);
M784_CHARMODEL *fn_1_146FC(M784_CHARMODEL *chr, s16 del);
void fn_1_14810(M784_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_14854(M784_CHARMODEL *chr, u32 dataNum);
void fn_1_148E4(M784_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1499C(M784_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_14A6C(M784_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_14B5C(M784_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_14B98(M784_CHARMODEL *chr, float time);
float fn_1_14BD4(M784_CHARMODEL *chr);
float fn_1_14C40(M784_CHARMODEL *chr);
u8 fn_1_14C74(M784_CHARMODEL *chr);
u32 fn_1_14CB8(M784_CHARMODEL *chr);
void fn_1_14CF4(M784_CHARMODEL *chr, u32 dataNum);
void fn_1_14D48(M784_CHARMODEL *chr);
void fn_1_14D90(M784_CHARMODEL *chr);
u8 fn_1_14DD8(M784_CHARMOT *entry, u32 dataNum);
s16 fn_1_14DEC(M784_CHARMODEL *chr, u32 dataNum);
void fn_1_14F80(M784_CHARMOT *begin, M784_CHARMOT *end, M784_CHARMOTFUNC *func);
void fn_1_14FF8(M784_VECTOR *vec, M784_CHARMOT *pos, s32 num, M784_CHARMOT *value);
void *fn_1_15630(M784_VECTOR *vec, s16 del);
void fn_1_156BC(M784_VECTOR *vec);
void fn_1_15718(void);
void fn_1_1571C(void);
M784_DEBUGCAM *fn_1_15720(M784_DEBUGCAM *dbg);
void fn_1_15784(M784_DEBUGCAM *dbg, s32 a, s32 b);
M784_CAMERA *fn_1_15788(M784_CAMERA *dst, M784_CAMERA *src);
M784_BROADCASTER *fn_1_157E8(M784_BROADCASTER *bc);
M784_EVQUEUE *fn_1_158A0(M784_EVQUEUE *queue, s16 del);
M784_EVQUEUE *fn_1_15908(M784_EVQUEUE *queue, s16 del);
M784_VECTOR *fn_1_15968(M784_VECTOR *vec, s16 del);
M784_TREE *fn_1_159C0(M784_TREE *map, s16 del);
M784_BROADCASTER *fn_1_15A44(M784_BROADCASTER *bc, s16 del);
void fn_1_15B10(M784_TREE *map, s32 ch, void *value);
M784_CHPAIR *fn_1_15CBC(M784_CHPAIR *pair, s16 del);
M784_CHPAIR *fn_1_15D50(M784_CHPAIR *pair, s16 del);
void fn_1_15DE4(M784_TREE *map, void *value);
void *fn_1_15E74(void *owner);
void *fn_1_15F48(void *owner, s16 del);
void fn_1_1604C(void);
void fn_1_1611C(M784_BROADCASTER *bc, M784_EVMSG *msg);
u8 fn_1_162E4(M784_EVRECV *recv, M784_EVMSG *msg);
void fn_1_16324(M784_EVMSG *msg, float delay);
M784_EVRECV *fn_1_165A0(M784_EVRECV *recv);
M784_EVRECV *fn_1_165BC(M784_EVRECV *recv, s16 del);
void fn_1_166A8(M784_EVRECV *recv, s32 ch);
void fn_1_166FC(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_169C0(s32 ch, s32 p1, float delay);
M784_TREE *fn_1_16C78(M784_TREE *map, s16 del);
M784_SET *fn_1_16CF4(M784_SET *set, s16 del);
u8 fn_1_16D70(M784_SET *set, void **value);
void fn_1_16E0C(M784_CHNODE **result, M784_TREE *map, s32 *ch);
void fn_1_16F18(M784_TREENODE **it);
void fn_1_16FD0(M784_TREE *map, M784_CHNODE *node);
void *fn_1_17798(void *tree);
void *fn_1_177A0(void *tree);
void *fn_1_177A4(void *tree);
void *fn_1_177AC(void *tree);
void fn_1_177B0(M784_INSRESULT *result, M784_TREE *map, void *pair);
void *fn_1_17904(M784_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17944(M784_SET *set, M784_TREENODE *node);
void fn_1_17DA4(M784_INSRESULT *result, M784_SET *set, void **value);
M784_SET *fn_1_17EE0(M784_SET *dst, M784_SET *src);
void *fn_1_17FE4(M784_SET *set, u8 *comp, u8 *alloc);
void fn_1_18024(M784_TREENODE **result, M784_SET *set, void **value);
M784_CHNODE *fn_1_1810C(M784_TREE *map, M784_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M784_TREENODE *fn_1_1824C(M784_SET *set, M784_TREENODE *parent, u8 left, u8 leftmost, void **value);
M784_TREENODE *fn_1_18398(M784_SET *set, M784_TREENODE *src);
void fn_1_18A88(u32 *parentColor, u8 red);
void fn_1_18AB4(M784_TREENODE *node, u8 red);
u8 fn_1_18AE0(M784_TREENODE *node);
void fn_1_18B10(u32 *parentColor, M784_TREENODE *parent);
void fn_1_18B24(M784_SET *set, M784_TREENODE **it);
void fn_1_18C60(M784_TREENODE *z, M784_TREENODE *root);
void *fn_1_19A40(void *pair, s32 ch, M784_SET *set);
M784_SET *fn_1_19A98(M784_SET *set, s16 del);
void *fn_1_19B1C(void *owner, s16 del);
M784_EVRECV *fn_1_19B78(M784_EVRECV *recv, s16 del);
float fn_1_19BD0(float frames);
void fn_1_19BE8(void *alloc);
void fn_1_19BEC(void *alloc);
void fn_1_19BF0(void *alloc);
void fn_1_19BF4(void *alloc);
void fn_1_19BF8(void *alloc);
void fn_1_19BFC(void *alloc, void *ptr);
void fn_1_19C24(void *alloc);
void fn_1_19C28(void *alloc, void *ptr);
void fn_1_19C50(void *alloc, void *pair);
void fn_1_19C7C(void *alloc, M784_CHPAIR *dst, M784_CHPAIR *src);
void *fn_1_19CD0(M784_CHPAIR *dst, M784_CHPAIR *src);
M784_SET *fn_1_19D1C(M784_SET *dst, M784_SET *src);
void fn_1_19D58(void *alloc, u32 *ptr, u32 *value);
void *fn_1_19D8C(void *alloc, u32 num);
void *fn_1_19DF0(M784_VECTOR *vec, s16 del);
void fn_1_19E7C(M784_VECTOR *vec);
void fn_1_19ED8(M784_VECTOR *vec, M784_EVENT *first, M784_EVENT *last, u8 *alloc);
void fn_1_1A058(M784_VECTOR *vec, M784_EVENT *pos, s32 num, M784_EVENT *value);
void fn_1_1A75C(M784_EVQUEUE *queue);
void fn_1_1A7E0(M784_EVQUEUE *queue, M784_EVENT *event);
M784_EVQUEUE *fn_1_1A874(M784_EVQUEUE *queue, u8 *comp, M784_VECTOR *src);
void fn_1_1A958(M784_EVENT *first, M784_EVENT *last, u8 *comp);
void fn_1_1AA80(M784_EVENT *first, M784_EVENT *last, u8 *comp);
void fn_1_1ABA4(M784_EVENT *first, M784_EVENT *last, u8 *comp);
void fn_1_1AD2C(M784_EVENT *first, s32 len, s32 hole, M784_EVENT *value, u8 *comp);
void *fn_1_1AE18(void *a, void *b);
void fn_1_1AE20(char *msg);
M784_LISTENER *fn_1_1AE5C(M784_LISTENER *obj, s32 eventId);
M784_LISTENER *fn_1_1AEE0(M784_LISTENER *obj, s16 del);
M784_LISTENER *fn_1_1AF38(M784_LISTENER *obj, s16 del);
M784_GOBJMAN *fn_1_1AFA4(M784_GOBJMAN *man);
M784_TREE *fn_1_1B030(M784_TREE *map, s16 del);
M784_GOBJMAN *fn_1_1B0B4(M784_GOBJMAN *man, s16 del);
void fn_1_1B2E0(M784_GOBJMAN *man, M784_LISTENER *obj);
void fn_1_1B3C8(M784_LINKNODE *node);
void fn_1_1B3FC(M784_GOBJMAN *man, M784_TREEPAIR *pair);
void fn_1_1B568(void);
void fn_1_1B718(s32 id, void (*func)(void));
void fn_1_1B820(s32 id, void (*func)(void));
M784_LINKNODE *fn_1_1B928(s32 id);
s32 fn_1_1B9B4(s32 id);
void fn_1_1BAA8(s32 id, M784_VECTOR *out);
M784_TREE *fn_1_1BBD8(M784_TREE *map, s16 del);
M784_TREE *fn_1_1BC54(M784_TREE *map, s16 del);
M784_TREE *fn_1_1BCD8(M784_TREE *map, s16 del);
void fn_1_1BD54(M784_TREENODE **result, M784_TREE *map, s32 *key);
M784_TREEPAIR *fn_1_1BE60(M784_TREE *map, s32 *key);
u8 fn_1_1BF88(M784_TREE *map, s32 *key);
void fn_1_1C0CC(M784_TREENODE **result, M784_TREE *map, s32 *key);
void fn_1_1C1D8(M784_TREE *map, M784_TREENODE *node);
void *fn_1_1C638(void *tree);
void *fn_1_1C640(void *tree);
void fn_1_1C644(M784_INSRESULT *result, M784_TREE *map, M784_TREEPAIR *pair);
void fn_1_1C798(M784_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1C7D8(M784_TREE *map, M784_TREENODE *node);
void *fn_1_1CC38(void *tree);
void *fn_1_1CC40(void *tree);
void fn_1_1CC44(M784_INSRESULT *result, M784_TREE *map, M784_TREEPAIR *pair);
void fn_1_1CD98(M784_TREE *map, u8 *comp, u8 *alloc);
M784_TREENODE *fn_1_1CDD8(M784_TREE *map, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair);
M784_TREENODE *fn_1_1CF40(M784_TREE *map, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair);
void fn_1_1D0A8(M784_TREE *map, M784_TREENODE **it);
void *fn_1_1D1E4(void *obj, s16 del);
void fn_1_1D240(M784_LINKNODE *list, void (*func)(M784_LINKNODE *));
M784_LINKNODE *fn_1_1D330(M784_LINKNODE *node, s16 del);
void fn_1_1D388(void *alloc);
void fn_1_1D38C(void *alloc);
void fn_1_1D390(void *alloc);
void fn_1_1D394(void *alloc);
void fn_1_1D398(void *alloc, void *ptr);
void fn_1_1D3C0(void *alloc);
void fn_1_1D3C4(void *alloc, void *ptr);
void fn_1_1D3EC(void *alloc);
M784_HOOKOBJ *fn_1_1D3F0(M784_HOOKOBJ *obj);
M784_HOOKOBJ *fn_1_1D444(M784_HOOKOBJ *obj, s16 del);
void fn_1_1D4B8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1D4FC(M784_LINKNODE *node);
M784_LINKNODE *fn_1_1D508(M784_LINKNODE *node, s16 del);
void fn_1_1D56C(M784_LINKNODE *node);
void fn_1_1D590(M784_LINKNODE *node, M784_LINKNODE *head);
void fn_1_1D5C0(M784_LINKNODE *node, M784_LINKNODE *head);
void fn_1_1D5F0(M784_LINKNODE *src, M784_LINKNODE *dst);
void fn_1_1D678(M784_LINKNODE *list, u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *));
M784_LINKNODE *fn_1_1D730(u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *), M784_LINKNODE *list);
M784_LINKNODE *fn_1_1DDD8(M784_LINKNODE **list);
M784_LINKNODE *fn_1_1DE2C(u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *), M784_LINKNODE *a, M784_LINKNODE *b);
M784_MGCORE *fn_1_1DED8(M784_MGCORE *core);
M784_MGCORE *fn_1_1DF5C(M784_MGCORE *core, s16 del);
void fn_1_1E064(M784_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E0E8(M784_MGCORE *core);
void fn_1_1E150(void);
void fn_1_1E164(OMOBJ *obj);
u8 fn_1_1E208(M784_MGCORE *core);
void fn_1_1E274(OMOBJ *obj);
void fn_1_1E370(s32 player);
BOOL fn_1_1E3E4(s32 player);
void fn_1_1E458(void);
void fn_1_1E4B8(void);
BOOL fn_1_1E518(void);
void fn_1_1E594(void);
void fn_1_1E774(s32 mes);
void fn_1_1E7F4(void);
void fn_1_1E820(void);
void fn_1_1E84C(void);
void fn_1_1E870(void);
void fn_1_1E874(M784_THREAD *thread);
void fn_1_1E8D4(M784_THREAD *thread);
void *fn_1_1E934(void *obj, s16 del);
void fn_1_1E990(void);
void fn_1_1EA10(M784_MGCORE *core);
void fn_1_1EA14(M784_MODEL *model);
M784_MODEL *fn_1_1EA90(M784_MODEL *model, void *data);
M784_MODEL *fn_1_1EB2C(M784_MODEL *model, u32 dataNum);
void fn_1_1EB70(M784_MODEL *model, u32 dataNum);
M784_MODEL *fn_1_1EC10(M784_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1ECAC(s32 type);
M784_MODEL *fn_1_1ED18(M784_MODEL *model, s32 charNo, s32 type);
M784_MODEL *fn_1_1EE2C(M784_MODEL *model, M784_MODEL *src);
M784_MODEL *fn_1_1EEDC(M784_MODEL *model, M784_MODEL *src);
void fn_1_1EF90(M784_MODEL *model, s16 id);
void fn_1_1EFD8(M784_MODEL *model, u32 attr);
void fn_1_1F010(M784_MODEL *model, u32 attr);
u32 fn_1_1F048(M784_MODEL *model);
void fn_1_1F07C(M784_MODEL *model, M784_XFORMOBJ *obj);
void fn_1_1F0F8(M784_MODEL *model, HuVecF *pos);
void fn_1_1F140(M784_MODEL *model, HuVecF *pos);
void fn_1_1F188(M784_MODEL *model, HuVecF *rot);
void fn_1_1F1D0(M784_MODEL *model, HuVecF *rot);
void fn_1_1F218(M784_MODEL *model, float rotY);
float fn_1_1F268(M784_MODEL *model);
void fn_1_1F2A4(M784_MODEL *model, HuVecF *scale);
void fn_1_1F2EC(M784_MODEL *model, float scale);
void fn_1_1F334(M784_MODEL *model, float tpLvl);
void fn_1_1F36C(M784_MODEL *model, s16 layer);
void fn_1_1F3A4(M784_MODEL *model, u16 camBit);
u8 fn_1_1F3DC(M784_MODEL *model, u16 camBit);
s16 fn_1_1F428(M784_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1F490(M784_MODEL *model, u8 dynamic);
void fn_1_1F4D4(M784_MODEL *model, HuVecF *amb);
void fn_1_1F518(M784_MODEL *model, void *hookData);
MtxPtr fn_1_1F538(M784_MODEL *model);
void fn_1_1F558(M784_MODEL *model, Mtx mtx);
void fn_1_1F5C0(M784_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1F604(M784_MODEL *model, char *objName);
void fn_1_1F650(M784_MODEL *model, M784_VECTOR *out);
void fn_1_1F6FC(M784_MODEL *model, M784_VECTOR *out, char *exclude);
M784_VECTOR *fn_1_1F794(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_1F828(M784_VECTOR *vec, s16 del);
void fn_1_1F8B4(M784_MODEL *model, M784_VECTOR *out, M784_VECTOR *exclude);
void fn_1_1FA30(M784_MODEL *model);
void fn_1_1FA60(M784_MODEL *model, char *objName);
void fn_1_1FAC4(M784_MODEL *model, char *objName);
void fn_1_1FB28(M784_MODEL *model);
void fn_1_1FB58(M784_MODEL *model);
void fn_1_1FB88(M784_MODEL *model, char *objName);
void fn_1_1FBC0(M784_MODEL *model);
void fn_1_1FBF0(M784_MODEL *model, char *objName);
void fn_1_1FC54(M784_MODEL *model, char *objName);
void fn_1_1FCB4(M784_MODEL *model, char *objName);
void fn_1_1FD14(M784_MODEL *model, char *objName);
void fn_1_1FDA8(M784_MODEL *model, char *objName);
void fn_1_1FE3C(M784_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1FE8C(M784_MODEL *model, float time);
void fn_1_1FEC4(M784_MODEL *model, float time);
void fn_1_1FEFC(M784_MODEL *model, float time);
void fn_1_1FF34(M784_MODEL *model, float start, float end);
float fn_1_1FFAC(M784_MODEL *model);
float fn_1_20030(M784_MODEL *model);
float fn_1_20064(M784_MODEL *model);
float fn_1_20098(M784_MODEL *model);
float fn_1_200CC(M784_MODEL *model);
float fn_1_20100(M784_MODEL *model);
void fn_1_20134(M784_MODEL *model, float speed, u8 perSecond);
void fn_1_2023C(M784_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_202DC(M784_MODEL *model);
u8 fn_1_20344(M784_MODEL *model);
u8 fn_1_2046C(M784_MODEL *model);
void fn_1_204B0(M784_MODEL *model);
void fn_1_204E0(M784_MODEL *model);
void fn_1_20510(M784_MODEL *model, char *objName, u32 attr);
void fn_1_20550(M784_MODEL *model, char *objName, s16 hookId);
void fn_1_20590(M784_MODEL *model);
void fn_1_205C0(M784_MODEL *model, char *objName, s16 id);
void fn_1_20614(void);
void fn_1_20628(void);
char **fn_1_2063C(M784_VECTOR *vec, char **pos);
void fn_1_206CC(M784_MT *mt, u32 seed);
void fn_1_20740(M784_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_20904(M784_MT *mt);
s32 fn_1_20A90(M784_MT *mt);
float fn_1_20C28(M784_MT *mt);
float fn_1_20DEC(M784_MT *mt);
float fn_1_20FB0(M784_MT *mt);
double fn_1_21184(M784_MT *mt);
float fn_1_214FC(M784_MT *mt);
M784_PLAYER *fn_1_216CC(M784_PLAYER *player, s32 playerNo, s32 type);
M784_PLAYER *fn_1_21734(M784_PLAYER *player, s16 del);
void fn_1_2178C(M784_PLAYER *player, s32 playerNo);
s32 fn_1_21794(M784_PLAYER *player);
s16 fn_1_217FC(M784_PLAYER *player);
s16 fn_1_21818(M784_PLAYER *player);
u8 fn_1_21834(M784_PLAYER *player);
s16 fn_1_21860(M784_PLAYER *player);
void fn_1_2187C(M784_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2194C(void);
M784_VECTOR *fn_1_21B04(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_21B98(M784_VECTOR *vec, s16 del);
u16 fn_1_21C24(M784_PLAYER *player);
u16 fn_1_21CD4(M784_PLAYER *player);
u16 fn_1_21D84(M784_PLAYER *player);
float fn_1_21E34(M784_PLAYER *player);
float fn_1_21EFC(M784_PLAYER *player);
float fn_1_21FC4(M784_PLAYER *player);
float fn_1_2208C(M784_PLAYER *player);
float fn_1_22154(M784_PLAYER *player);
float fn_1_2221C(M784_PLAYER *player);
u8 fn_1_222E4(M784_PLAYER *player);
u8 fn_1_22390(M784_PLAYER *player);
u8 fn_1_2243C(M784_PLAYER *player);
u16 fn_1_224E8(M784_PLAYER *player);
u16 fn_1_22594(M784_PLAYER *player);
float fn_1_22640(M784_PLAYER *player);
void fn_1_22690(u8 on);
M784_VECTOR *fn_1_226A0(M784_VECTOR *vec, s16 del);
void fn_1_22724(M784_VECTOR *vec, u32 num, u16 *value);
void fn_1_22820(M784_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_22BD0(u32 seed);
s32 fn_1_22C00(void);
s32 fn_1_22C28(s32 max);
float fn_1_22C84(void);
float fn_1_22CAC(float max);
float fn_1_22CE4(float min, float max);
void fn_1_22D34(void);
ANIMDATA *fn_1_0(u32 dataNum);
M784_SIGN *fn_1_44(M784_SIGN *sign, s32 playerNo, s32 side);
M784_SIGN *fn_1_2E8(M784_SIGN *sign, s16 del);
void fn_1_3A8(M784_SIGN *sign);
void fn_1_3F0(M784_SIGN *sign, M784_EVMSG *msg);
void fn_1_4D8(M784_SIGN *sign);
void fn_1_580(M784_SIGN *sign);
void fn_1_5A8(M784_SIGN *sign);
void fn_1_60C(M784_SIGN *sign);
u8 fn_1_670(M784_SIGN *sign);
void fn_1_8AC(M784_SIGN *sign, Mtx *view);
M784_SIGN *fn_1_1210(M784_SIGN *sign, s16 del);
void fn_1_1290(M784_SIGN *sign);
void fn_1_1294(void);
ANIMDATA *fn_1_1320(u32 dataNum);
M784_CAMDIR *fn_1_136C(M784_CAMDIR *dir);
M784_CAMDIR *fn_1_173C(M784_CAMDIR *dir, s16 del);
void fn_1_17D8(M784_CAMDIR *dir);
void fn_1_1820(M784_CAMDIR *dir);
void fn_1_1824(M784_CAMDIR *dir);
void fn_1_1868(M784_CAMDIR *dir);
void fn_1_1970(M784_CAMDIR *dir);
void fn_1_19F8(M784_CAMDIR *dir);
void fn_1_19FC(M784_CAMDIR *dir, M784_EVMSG *msg);
void fn_1_1AF8(M784_CAMDIR *dir);
u8 fn_1_1B70(M784_CAMDIR *dir);
void *fn_1_1EE4(void *obj, s16 del);
float fn_1_1F40(float sec);
void fn_1_1F54(void);
M784_SPOTDBG *fn_1_1F98(M784_SPOTDBG *dbg);
M784_SPOTDBG *fn_1_20D8(M784_SPOTDBG *dbg, s16 del);
void fn_1_217C(M784_SPOTDBG *dbg);
void fn_1_2180(M784_SPOTDBG *dbg, Mtx *view);
void fn_1_2654(void);
M784_PART *fn_1_2698(M784_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max);
M784_PART *fn_1_27AC(M784_PART *obj, s16 del);
void fn_1_2824(M784_PART *obj);
void fn_1_2828(M784_PART *obj);
M784_CONFETTI *fn_1_282C(M784_CONFETTI *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 dir, s32 side, s32 spot, s32 kind);
void fn_1_2B24(M784_CONFETTI *obj, HU3D_PARTICLE_DATA *data, s16 model, s32 no, s32 dir);
M784_CONFETTI *fn_1_2EDC(M784_CONFETTI *obj, s16 del);
void fn_1_2F84(M784_CONFETTI *obj);
void fn_1_2FCC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_3028(M784_CONFETTI *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_358C(M784_CONFETTI *obj);
void fn_1_3638(M784_CONFETTI *obj);
void fn_1_363C(M784_CONFETTI *obj, M784_EVMSG *msg);
M784_GLOW *fn_1_3700(M784_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scaleMax, s32 side, s32 spot);
M784_GLOW *fn_1_39C0(M784_GLOW *obj, s16 del);
void fn_1_3A4C(M784_GLOW *obj, HU3D_PARTICLE_DATA *data);
void fn_1_3BCC(M784_GLOW *obj);
void fn_1_3C70(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_3CCC(M784_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M784_GLOW *fn_1_3DDC(M784_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 side);
M784_GLOW *fn_1_4090(M784_GLOW *obj, s16 del);
void fn_1_411C(M784_GLOW *obj, HU3D_PARTICLE_DATA *data, s32 no);
void fn_1_424C(M784_GLOW *obj);
void fn_1_42D0(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_432C(M784_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_44F8(M784_PART *obj);
void fn_1_44FC(M784_PART *obj);
void fn_1_4500(M784_PART *obj);
void fn_1_4504(M784_PART *obj);
void fn_1_4508(void);
ANIMDATA *fn_1_4594(u32 dataNum);
M784_VECTOR *fn_1_45E0(M784_VECTOR *cache);
M784_VECTOR *fn_1_46BC(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_4750(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_47DC(M784_VECTOR *cache, s16 del);
void fn_1_4890(M784_VECTOR *cache, HuVecF *pos, s32 max0, s32 max1, s32 layer, s32 dir, s32 side, s32 spot);
void fn_1_49C0(M784_VECTOR *cache, HuVecF *pos, s32 max, float scaleMax, s32 side, s32 spot);
void fn_1_4A6C(M784_VECTOR *cache, HuVecF *pos, s32 max, float scale, s32 side);
M784_VECTOR *fn_1_4B10(M784_VECTOR *vec, s16 del);
void fn_1_4B94(M784_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void *fn_1_4F4C(void *obj, s16 del);
ANIMDATA *fn_1_4FA8(u32 dataNum);
M784_STAGE *fn_1_4FEC(M784_STAGE *stage);
M784_VECTOR *fn_1_5064(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_50F8(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_5184(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_5218(M784_VECTOR *vec, s16 del);
M784_STAGE *fn_1_52A4(M784_STAGE *stage, s16 del);
void fn_1_538C(M784_STAGE *stage);
void fn_1_53D0(M784_STAGE *stage);
void fn_1_5414(M784_STAGE *stage);
void fn_1_5478(M784_STAGE *stage);
void fn_1_54BC(M784_STAGE *stage);
void fn_1_5500(M784_STAGE *stage);
void fn_1_5564(M784_STAGE *stage);
void *fn_1_55A8(void *obj, s16 del);
void fn_1_5604(void);
M784_GAME *fn_1_5638(M784_GAME *game);
M784_GAME *fn_1_577C(M784_GAME *game, s16 del);
void fn_1_5864(M784_GAME *game);
void fn_1_58EC(M784_GAME *game);
void fn_1_5924(M784_GAME *game);
u8 fn_1_5B74(M784_GAME *game);
M784_VECTOR *fn_1_5D90(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_5E24(M784_VECTOR *vec, s16 del);
void fn_1_5EB0(M784_GAME *game);
void fn_1_5EB4(M784_GAME *game);
M784_SCENE **fn_1_5EB8(M784_SCENE **slot, s16 del);
void fn_1_5F44(void);
double fn_1_5FF4(double sec);
s32 fn_1_6008(s32 sec);
s32 fn_1_6030(s32 max);
M784_WORLD *fn_1_6058(M784_WORLD *world);
M784_VECTOR *fn_1_61B4(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_6248(M784_VECTOR *vec, s16 del);
M784_WORLD *fn_1_62D4(M784_WORLD *world, s16 del);
void fn_1_63CC(M784_WORLD *world);
void fn_1_6408(M784_WORLD *world);
M784_VECTOR *fn_1_6544(M784_VECTOR *vec, s16 del);
M784_VECTOR *fn_1_65D8(M784_VECTOR *vec, s16 del);
void fn_1_6664(M784_WORLD *world);
void fn_1_6A60(M784_WORLD *world);
s32 fn_1_6B74(M784_WORLD *world, u32 i);
void fn_1_6BB8(M784_WORLD *world);
void fn_1_6BBC(M784_WORLD *world);
void fn_1_6BC0(M784_WORLD *world);
void fn_1_6BC4(M784_WORLD *world, M784_EVMSG *msg);
u32 *fn_1_6C50(M784_VECTOR *vec, u32 i);
void fn_1_6CC8(void);
void *fn_1_6EEC(void *obj, s16 del);
void fn_1_6FA8(void);
void *fn_1_7028(s32 dataNum);
M784_STAGEW *fn_1_706C(M784_STAGEW *stage);
u32 *fn_1_760C(u32 *slot);
M784_STAGEW *fn_1_7618(M784_STAGEW *stage, s16 del);
void fn_1_76B4(M784_STAGEW *stage);
void fn_1_76FC(M784_STAGEW *stage);
void fn_1_7700(M784_STAGEW *stage);
void fn_1_7768(M784_STAGEW *stage);
void fn_1_787C(M784_STAGEW *stage);
void fn_1_7974(M784_STAGEW *stage);
void fn_1_7A94(M784_STAGEW *stage);
void fn_1_7C10(M784_STAGEW *stage);
void fn_1_7C14(M784_STAGEW *stage, M784_EVMSG *msg);
void fn_1_7D44(M784_STAGEW *stage);
void fn_1_8110(M784_STAGEW *stage, M784_LID *lid);
void *fn_1_814C(void *obj, s16 del);
void fn_1_81A8(void);
M784_GPLAYER *fn_1_81EC(M784_GPLAYER *gp, s32 playerNo);
M784_GPLAYER *fn_1_8724(M784_GPLAYER *gp, s16 del);
void fn_1_87EC(M784_GPLAYER *gp);
void fn_1_87F0(M784_GPLAYER *gp);
void fn_1_8A4C(M784_GPLAYER *gp);
void fn_1_8B14(M784_GPLAYER *gp);
void fn_1_8C0C(M784_GPLAYER *gp);
void fn_1_8CC8(M784_GPLAYER *gp);
void fn_1_8D64(M784_GPLAYER *gp);
void fn_1_95AC(M784_GPLAYER *gp);
void fn_1_9698(M784_GPLAYER *gp);
void fn_1_996C(M784_GPLAYER *gp);
void fn_1_9A10(M784_GPLAYER *gp);
void fn_1_9A14(M784_GPLAYER *gp);
void fn_1_9A90(M784_GPLAYER *gp, M784_EVMSG *msg);
u8 fn_1_9D60(M784_GPLAYER *gp, float target, float step);
M784_CTRL **fn_1_9F44(M784_CTRL **slot, s16 del);
void fn_1_9FC0(void);
void *fn_1_A110(s32 dataNum);
M784_MARK *fn_1_A154(M784_MARK *mark, s32 playerNo);
M784_MARK *fn_1_A2A4(M784_MARK *mark, s16 del);
void fn_1_A348(M784_MARK *mark);
void fn_1_A3C8(M784_MARK *mark, Mtx *view);
void fn_1_A7F8(void);
M784_CTRL *fn_1_A854(M784_CTRL *ctrl);
M784_CTRL *fn_1_A8E8(M784_CTRL *ctrl, s16 del);
void fn_1_A94C(M784_CTRL *ctrl);
M784_CTRL *fn_1_A950(M784_CTRL *ctrl, s32 playerNo, s32 side);
M784_CTRL *fn_1_AA1C(M784_CTRL *ctrl, s16 del);
void fn_1_AA94(M784_CTRL *ctrl, M784_GPLAYER *gp);
M784_COMCTRL *fn_1_AB04(M784_COMCTRL *ctrl, s32 level, s32 playerNo, s32 side);
M784_COMCTRL *fn_1_ACC0(M784_COMCTRL *ctrl, s16 del);
void fn_1_AD38(M784_COMCTRL *ctrl);
void fn_1_AD80(M784_COMCTRL *ctrl, void *arg);
void fn_1_ADC4(M784_COMCTRL *ctrl);
void fn_1_B0BC(M784_COMCTRL *ctrl);
void fn_1_B3DC(M784_COMCTRL *ctrl);
void fn_1_B5A0(M784_COMCTRL *ctrl, M784_EVMSG *msg);
void fn_1_B66C(M784_COMCTRL *ctrl);
void fn_1_B760(M784_COMCTRL *ctrl);
void fn_1_B764(void);
M784_TIMEROBJ *fn_1_B798(M784_TIMEROBJ *t);
M784_TIMEROBJ *fn_1_B8B0(M784_TIMEROBJ *t, s16 del);
void fn_1_B954(M784_TIMEROBJ *t);
void fn_1_B99C(M784_TIMEROBJ *t);
u8 fn_1_B9B0(M784_TIMEROBJ *t);
void fn_1_BA08(M784_TIMEROBJ *t);
void fn_1_BA0C(M784_TIMEROBJ *t);
void fn_1_BA8C(M784_TIMEROBJ *t);
void fn_1_BB04(M784_TIMEROBJ *t, M784_EVMSG *msg);
void *fn_1_BBB0(void *obj, s16 del);
void fn_1_BC0C(void);
void fn_1_23848(void);
s32 fn_1_2384C(void);
M784_THREAD *fn_1_23870(M784_THREAD *th, u32 stackSize);
M784_THREAD *fn_1_238EC(M784_THREAD *th, s16 del);
u8 fn_1_23950(M784_THREAD *th);
s32 fn_1_23998(M784_THREAD *th, s32 value);
s32 fn_1_23A1C(M784_THREAD *th, s32 value);
void *fn_1_23A7C(void *arg);
M784_OSTHREAD *fn_1_23AD8(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M784_OSTHREAD *fn_1_23B60(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_23BDC(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M784_OSTHREAD *fn_1_23CA0(M784_OSTHREAD *th, s16 del);
u32 fn_1_23DB8(M784_OSTHREAD *th);
BOOL fn_1_23E58(u32 *stack, s32 mode);
void fn_1_23ECC(u32 *stack, u32 words);
#endif

s32 fn_1_11154(void *ptmf);
s32 fn_1_11184(void *a, void *b);
void fn_1_14498(M784_LISTENER *listener);
M784_CAMMOTION *fn_1_144A0(M784_LISTENER *listener, s16 del);
void fn_1_12F8(void *sub, s16 del);
void fn_1_1300(void *sub, Mtx *view);
void fn_1_1308(void *sub, s16 del);
void fn_1_1310(void *sub, M784_EVMSG *msg);
void fn_1_1318(void *sub, s16 del);
void fn_1_1F88(void *sub, M784_EVMSG *msg);
void fn_1_1F90(void *sub, s16 del);
void fn_1_2688(void *sub, Mtx *view);
void fn_1_2690(void *sub, s16 del);
void fn_1_4584(void *sub, M784_EVMSG *msg);
void fn_1_458C(void *sub, s16 del);
void fn_1_6010(void *sub);
void fn_1_6018(void *sub, s16 del);
void fn_1_6020(void *sub);
void fn_1_6028(void *sub, s16 del);
void fn_1_6EDC(void *sub, M784_EVMSG *msg);
void fn_1_6EE4(void *sub, s16 del);
void fn_1_81DC(void *sub, M784_EVMSG *msg);
void fn_1_81E4(void *sub, s16 del);
void fn_1_A100(void *sub, M784_EVMSG *msg);
void fn_1_A108(void *sub, s16 del);
void fn_1_A844(void *sub, Mtx *view);
void fn_1_A84C(void *sub, s16 del);
void fn_1_BC40(void *sub);
void fn_1_BC48(void *sub, s16 del);
