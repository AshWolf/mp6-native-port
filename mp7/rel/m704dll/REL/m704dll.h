#ifndef M704DLL_H
#define M704DLL_H

/*
 * m704 was written in C++ (the Sequence Manager framework of m712, m717 and m724). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_476C(sizeof) followed by the constructor, and `delete p` is
 * the deleting destructor called as dtor(p, 1).
 */

#include "REL/nomath.h"
#include "string.h"
#include "math.h"
#include "dolphin.h"
#include "humath.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hsfload.h"
#include "game/hu3d.h"
#include "game/mic.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M704_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M704_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M704_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M704_PTMF;

/* A collision body registered with a collision manager (sub6.c). */
typedef struct M704_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 group; // 0x2
    s16 type; // 0x4, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz)
    u16 mask; // 0x6, groups this body checks against
    s16 hit; // 0x8, groups hit this frame
    s16 checked; // 0xA
    HuVecF pos; // 0xC
    HuVecF end; // 0x18, end.x is the radius of a sphere or cylinder
    u8 pad24[0x2C];
} M704_COLOBJ; // size 0x50

/* The collision manager: every body that takes part in hit checks. */
typedef struct M704_COLMAN_s {
    M704_COLOBJ *col[50]; // 0x0
    s32 num; // 0xC8
} M704_COLMAN; // size 0xCC

/* A body that walls push back (see fn_1_19254). */
typedef struct M704_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M704_WALLOBJ;

typedef struct M704_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M704_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M704_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M704_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M704_WALLOBJ *obj[10]; // 0x1A4
    s32 objNum; // 0x1CC
} M704_WALL; // size 0x1D0


/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M704_BASE_s {
    OMOBJ *obj; // 0x0
    M704_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M704_BASE; // size 0x10

/* A model whose draw hook calls a virtual function (main.c). */
typedef struct M704_HOOKMDL_s {
    HU3D_MODEL *model; // 0x0
    s16 mdl; // 0x4
    u8 pad6[2];
    M704_VTBL *vtbl; // 0x8
} M704_HOOKMDL; // size 0xC

/* A stage model to load (size 0x20). */
typedef struct M704_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    char **shadowObj; // 0x1C
} M704_STAGEMDL;

/* A motion to load onto a stage model (size 0x8). */
typedef struct M704_STAGEMOT_s {
    u32 dataNum; // 0x0
    s16 mdlNo; // 0x4
    u8 setF; // 0x6
    u8 pad7;
} M704_STAGEMOT;

/* One screen rectangle: x, y, width and height. */
typedef struct M704_RECT_s {
    float x;
    float y;
    float w;
    float h;
} M704_RECT;

/* One player's part of the split screen: where its scissor and viewport start and where they
   end up (size 0x40). */
typedef struct M704_VIEW_s {
    M704_RECT scissor; // 0x0
    M704_RECT view; // 0x10
    M704_RECT scissorEnd; // 0x20
    M704_RECT viewEnd; // 0x30
} M704_VIEW;

/* One camera of the camera module (size 0x70), sub2.c. */
typedef struct M704_CAMERA_s {
    s16 mdl[16]; // 0x0, camera motion models
    s16 cur; // 0x20, the motion playing, -1 none
    u8 playF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway, 3 follow
    u8 pad26[2];
    s32 quakeTime; // 0x28
    float quakePower; // 0x2C
    float quakeSpeed; // 0x30
    float quakeScale; // 0x34
    float swayAngle; // 0x38
    u8 swayStopF; // 0x3C
    u8 pad3D[3];
    HuVecF pos; // 0x40
    HuVecF target; // 0x4C
    HuVecF basePos; // 0x58
    HuVecF baseTarget; // 0x64
} M704_CAMERA;

typedef struct M704_CAMWORK_s {
    s16 mot[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M704_CAMERA cam[4]; // 0x24
} M704_CAMWORK; // size 0x1E4

/* The game object (size 0x364). */
typedef struct M704_GAME_s {
    M704_BASE base; // 0x0
    ANIMDATA *anim[2]; // 0x10
    HU3D_MODELID colMdl[256]; // 0x18, the models handed to the collision map
    s16 laneMdl[2][16]; // 0x218
    s16 mdl258[16]; // 0x258
    s16 part0Mdl[16]; // 0x278
    s16 part1Mdl[8]; // 0x298
    s16 part2Mdl[24]; // 0x2A8
    s16 part0Mdl2[16]; // 0x2D8, the see-through copies of the parts
    s16 part1Mdl2[8]; // 0x2F8
    s16 part2Mdl2[24]; // 0x308
    s16 goalMdl[2]; // 0x338
    s16 bgmNo; // 0x33C
    u8 multiF; // 0x33E, every player has a timer of their own
    u8 doneF[4]; // 0x33F
    u8 pad343;
    s16 winner; // 0x344
    u8 pad346[2];
    s32 record; // 0x348
    u8 recordF; // 0x34C
    u8 timeUpF; // 0x34D
    u8 pad34E[2];
    s32 mode; // 0x350
    s32 time; // 0x354
    u8 pad358[8];
    u8 introDoneF; // 0x360
    u8 endF; // 0x361
    u8 viewF; // 0x362
    u8 pad363;
} M704_GAME;

/* The part of a track piece that answers questions about it through virtual functions:
   func[0] its angle round the drum, func[1] turns it, func[2] saves the angle, func[3] its size. */
typedef struct M704_PARTIF_s {
    M704_VTBL *vtbl; // 0x0
    float t; // 0x4, the angle round the drum
    float prevT; // 0x8
    float size; // 0xC, the distance from the drum's axis
} M704_PARTIF; // size 0x10

#define M704_PartCallF(part, n) (((float (*)(M704_PARTIF *))(part)->iface.vtbl->func[n])(&(part)->iface))

/* What every track piece starts with (sub5.c). */
typedef struct M704_PART_s {
    M704_BASE base; // 0x0
    M704_PARTIF iface; // 0x10
    M704_PTMF state; // 0x20
} M704_PART; // size 0x2C

/* A gap in the track (kind 2, size 0xA8). */
typedef struct M704_GAPDATA_s {
    MGACTOR *actor; // 0x2C
    s16 lane; // 0x30
    s16 slot; // 0x32
    s16 mdl; // 0x34
    u8 pad36[2];
    HuVecF pos; // 0x38
    float fade; // 0x44
    u16 hitF; // 0x48
    u8 pad4A[2];
    HuVecF hitPos; // 0x4C
    M704_COLOBJ col; // 0x58
} M704_GAPDATA;

typedef struct M704_GAP_s {
    M704_BASE base; // 0x0
    M704_PARTIF iface; // 0x10
    M704_PTMF state; // 0x20
    M704_GAPDATA data; // 0x2C
} M704_GAP; // size 0xA8

/* A lift that carries the player up (kind 4, size 0x5C). */
typedef struct M704_LIFT_s {
    M704_BASE base; // 0x0
    M704_PARTIF iface; // 0x10
    M704_PTMF state; // 0x20
    s16 lane; // 0x2C
    s16 slot; // 0x2E
    s16 mdl; // 0x30
    s16 colMdl; // 0x32
    s16 colNo; // 0x34
    u8 pad36[2];
    s32 mode; // 0x38
    float timer; // 0x3C
    HuVecF pos; // 0x40
    HuVecF rot; // 0x4C
    float tpLvl; // 0x58
} M704_LIFT; // size 0x5C

/* A barrier that slides from side to side across the lane (kind 3, size 0xBC). */
typedef struct M704_BARRIERDATA_s {
    MGACTOR *actor; // 0x2C
    s16 lane; // 0x30
    s16 slot; // 0x32
    s16 mdl; // 0x34
    u8 pad36[2];
    s32 flag; // 0x38, how fast it slides
    HuVecF pos; // 0x3C
    u8 pad48[4];
    s16 side; // 0x4C, 0 sliding in, 1 sliding out
    u8 pad4E[2];
    float speed; // 0x50
    float rot; // 0x54
    float f58; // 0x58
    u16 hitF; // 0x5C
    u8 pad5E[2];
    HuVecF hitPos; // 0x60
    M704_COLOBJ col; // 0x6C
} M704_BARRIERDATA;

typedef struct M704_BARRIER_s {
    M704_BASE base; // 0x0
    M704_PARTIF iface; // 0x10
    M704_PTMF state; // 0x20
    M704_BARRIERDATA data; // 0x2C
} M704_BARRIER; // size 0xBC

/* A row of blocks that pop up as the player comes near (kinds 5 and 6, size 0x70). */
typedef struct M704_BLOCKS_s {
    M704_BASE base; // 0x0
    M704_PARTIF iface; // 0x10
    M704_PTMF state; // 0x20
    s16 lane; // 0x2C
    s16 slot; // 0x2E
    s16 mdlA[6]; // 0x30, the blocks
    s16 mdlB[6]; // 0x3C, their pop-up copies
    s16 colNo[6]; // 0x48
    s32 type; // 0x54, 0 for kind 5, 1 for kind 6
    s32 num; // 0x58
    u8 pad5C[8];
    HuVecF rot; // 0x64
} M704_BLOCKS; // size 0x70

/* One track piece in a player's lane (size 0x8). */
typedef struct M704_PARTREF_s {
    M704_PART *part; // 0x0
    s16 kind; // 0x4
    u8 pad6[2];
} M704_PARTREF;

/* The dust kicked up when a player lands (sub4.c, size 0x20). */
typedef struct M704_OBJFC_s {
    M704_BASE base; // 0x0
    ANIMDATA *anim; // 0x10
    HU3D_PARTICLE *particle; // 0x14
    s16 no; // 0x18
    s16 mdl; // 0x1A
    float radius; // 0x1C
} M704_OBJFC;

/* The dust trail behind a running player (sub4.c, size 0x20). */
typedef struct M704_OBJF8_s {
    M704_BASE base; // 0x0
    ANIMDATA *anim; // 0x10
    HU3D_PARTICLE *particle; // 0x14
    s16 no; // 0x18
    s16 mdl; // 0x1A
    s16 next; // 0x1C
    u8 pad1E[2];
} M704_OBJF8;

/* One piece of a lane's layout: which lap, where round the drum and what kind (size 0x1C). */
typedef struct M704_LANEPART_s {
    s32 lap; // 0x0
    float rot; // 0x4
    s16 kind; // 0x8
    s16 sub; // 0xA
    s32 flag; // 0xC
    HuVecF ofs; // 0x10
} M704_LANEPART;

/* The colour fade of the running dust. */
typedef struct M704_DUSTCOLOR_s {
    GXColor from; // 0x0
    GXColor to; // 0x4
    float speed; // 0x8
} M704_DUSTCOLOR;
/* sub7.c (size 0x64). */
typedef struct M704_OBJ100_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    s16 no; // 0x1C
    s16 srcMdl; // 0x1E
    s16 mdl; // 0x20
    u8 pad22[4];
    u8 activeF; // 0x26
    u8 pad27;
    HuVecF pos; // 0x28
    HuVecF hookPos; // 0x34, where the item hangs
    HuVecF rot; // 0x40
    s32 timer; // 0x4C
    s32 step; // 0x50
    s32 phase; // 0x54
    HuVecF startPos; // 0x58
} M704_OBJ100;

/* One step of the item's flight (size 0x40). */
typedef struct M704_FLYSTEP_s {
    s32 time; // 0x0
    HuVecF from; // 0x4
    HuVecF to; // 0x10
    s32 flag; // 0x1C, how the position moves, plus 0x100 and 0x200 to start or end at the start x
    HuVecF rotFrom; // 0x20
    HuVecF rotTo; // 0x2C
    s32 rotMode; // 0x38
    s32 phase; // 0x3C
} M704_FLYSTEP;

/* The computer's part of a player (size 0x88). */
typedef struct M704_PLAYERCOM_s {
    u8 comF; // 0x0 (0x104)
    u8 pad1;
    s16 comDif; // 0x2 (0x106)
    float stkX; // 0x4 (0x108)
    float stkY; // 0x8 (0x10C)
    u16 btnDown; // 0xC (0x110)
    u16 btn; // 0xE (0x112)
    u32 btnMask; // 0x10 (0x114)
    u8 pad14[4];
    s32 i18; // 0x18 (0x11C)
    s32 i1C; // 0x1C (0x120)
    float wait; // 0x20 (0x124)
    s32 mode; // 0x24 (0x128)
    float timer; // 0x28 (0x12C)
    float angle; // 0x2C (0x130)
    float jumpTimer; // 0x30 (0x134)
    s32 kind; // 0x34 (0x138), the kind of piece ahead
    M704_COLOBJ col; // 0x38 (0x13C), the area the computer looks ahead in
} M704_PLAYERCOM;

/* A player (sub3.c, size 0x18C). */
typedef struct M704_PLAYER_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    MGPLAYER *mgPlayer; // 0x1C
    HU3D_MODEL *model; // 0x20
    float stkX; // 0x24
    float stkY; // 0x28
    u16 btnDown; // 0x2C
    u16 btn; // 0x2E
    s32 no; // 0x30
    s32 team; // 0x34
    s32 padNo; // 0x38
    s32 charNo; // 0x3C
    s16 mdl; // 0x40
    s16 mdl2; // 0x42
    s16 lightId; // 0x44
    u8 pad46[6];
    s32 lane; // 0x4C
    s32 lap; // 0x50
    float laneT; // 0x54
    float prevLaneT; // 0x58
    HuVecF pos; // 0x5C
    HuVecF prevPos; // 0x68
    s16 mode; // 0x74
    s16 mode2; // 0x76
    u8 pad78[0xC];
    float time; // 0x84
    float speed; // 0x88
    float speed2; // 0x8C
    s32 i90; // 0x90
    u8 pad94[0xC];
    float fA0; // 0xA0
    u8 padA4[0xC];
    u16 flags; // 0xB0
    u8 padB2[2];
    HuVecF hitPoint; // 0xB4
    u8 cC0; // 0xC0
    u8 padC1[7];
    u8 cC8; // 0xC8
    u8 padC9[3];
    float fCC; // 0xCC
    M704_LIFT *lift; // 0xD0
    HuVecF colOfs; // 0xD4
    u8 cE0; // 0xE0
    u8 cE1; // 0xE1
    u8 padE2[2];
    s32 motId[4]; // 0xE4
    u32 curMot; // 0xF4
    M704_OBJF8 *objF8; // 0xF8
    M704_OBJFC *objFC; // 0xFC
    M704_OBJ100 *obj100; // 0x100
    M704_PLAYERCOM com; // 0x104
} M704_PLAYER;

/* One step of the track pattern for a lap (size 0x8). */
typedef struct M704_LANESTEP_s {
    s32 kind; // 0x0, model kind, -1 none
    s32 sub; // 0x4
} M704_LANESTEP;

/* One track piece on the drum (size 0xC). */
typedef struct M704_DRUMSLOT_s {
    s16 mdl; // 0x0
    s16 mdl2; // 0x2
    s16 colMdl; // 0x4
    s16 colNo; // 0x6
    float rot; // 0x8
} M704_DRUMSLOT;

/* A pattern of track kinds (size 0xC), sub4.c. */
typedef struct M704_PATTERN_s {
    const s32 *kind; // 0x0
    s32 sub; // 0x4
    s32 light; // 0x8, 0 light off, 1 light on, 2 the colour fade
} M704_PATTERN;

/* The drum each player runs on (sub4.c, size 0x26C). */
typedef struct M704_OBJ38_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    s16 no; // 0x1C
    s16 srcMdl[9]; // 0x1E
    s16 mdl[9][4]; // 0x30
    s16 nextCopy[9]; // 0x78
    s16 colNo[4]; // 0x8A
    s16 nextCol[2]; // 0x92
    s16 lightId; // 0x96
    u8 goalF; // 0x98
    u8 lightF; // 0x99
    u8 pad9A[2];
    s32 lane; // 0x9C
    s32 lap; // 0xA0
    float laneT; // 0xA4
    float amb; // 0xA8
    HuVecF ambFrom; // 0xAC
    u8 padB8[0xC];
    M704_LANESTEP step[11][4]; // 0xC4
    M704_DRUMSLOT slot[4]; // 0x224
    s32 slotNext; // 0x254
    HU3D_LIGHT *light; // 0x258
    s16 lightNo; // 0x25C
    u8 pad25E[2];
    float lightRange; // 0x260
    float lightBright; // 0x264
    float rot; // 0x268
} M704_OBJ38;

/* The turning wheel beside each drum (sub4.c, size 0x28). */
typedef struct M704_OBJ48_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    s16 no; // 0x1C
    s16 srcMdl[1]; // 0x1E
    s16 mdl[1]; // 0x20
    u8 pad22[2];
    float rot; // 0x24
} M704_OBJ48;

/* The background that scrolls behind each player (sub4.c, size 0x70). */
typedef struct M704_OBJ58_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    s16 no; // 0x1C
    s16 srcMdl[8]; // 0x1E
    s16 skyMdl[1]; // 0x2E
    s16 farMdl; // 0x30
    s16 wallMdl[2]; // 0x32
    s16 wall2Mdl[2]; // 0x36
    u8 pad3A[2];
    float wallX; // 0x3C
    s16 hillMdl[2]; // 0x40
    s16 hill2Mdl[2]; // 0x44
    float hillX; // 0x48
    u8 pad4C[4];
    float goalX; // 0x50
    s16 goalMdl; // 0x54
    s16 goal2Mdl; // 0x56
    u8 pad58[4];
    HuVecF pos; // 0x5C
    float skyRot; // 0x68
    float cloudRot; // 0x6C
} M704_OBJ58;
/* One player's lane of track pieces (size 0x164). */
typedef struct M704_LANE_s {
    s16 mdl[6]; // 0x0, the gap models, used in turn
    s32 mdlNext; // 0xC
    s16 lightId[6]; // 0x10
    u8 pad1C[0x10];
    s16 liftMdl[4]; // 0x2C
    s16 liftNo[4]; // 0x34
    s32 liftNext; // 0x3C
    s16 blockNo[3][24]; // 0x40, the block models of each kind, used in turn
    s16 blockNum[3]; // 0xD0
    s16 blockNext[3]; // 0xD6
    s32 readPos; // 0xDC, the next entry of the track table to place
    M704_PARTREF part[16]; // 0xE0
    s32 slotNext; // 0x160
} M704_LANE; // size 0x164

/* The track (sub5.c, size 0x1E4C). */
typedef struct M704_OBJ68_s {
    M704_BASE base; // 0x0
    M704_PTMF state; // 0x10
    M704_LANEPART part[225]; // 0x1C, every piece of every lane in race order
    s32 partNum; // 0x18B8
    M704_LANE lane[4]; // 0x18BC
} M704_OBJ68;

/* The table of each stretch of the race: its pieces and how many. */
typedef struct M704_LANETBL_s {
    const M704_LANEPART *part; // 0x0
    s32 num; // 0x4
} M704_LANETBL;

typedef struct M704_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    MGTIMER *recTimer; // 0x8
    MGTIMER *timers[4]; // 0xC, one per player in the multi-timer mode
    HUSPR_GROUPID scoreBox[4]; // 0x1C
    M704_GAME *game; // 0x24
    M704_PLAYER *player[4]; // 0x28
    M704_OBJ38 *obj38[4]; // 0x38
    M704_OBJ48 *obj48[4]; // 0x48
    M704_OBJ58 *obj58[4]; // 0x58
    M704_OBJ68 *obj68; // 0x68
    u8 pad6C[4];
} M704_WORK; // size 0x70

extern M704_WORK lbl_1_bss_0;


/* Defined in files not yet in C. */

/* Prototypes (tools/addprotos.py appends here). */

float fn_1_2940(float start, float end, s32 time, s32 maxTime);
float fn_1_29A4(float start, float end, s32 time, s32 maxTime);
float fn_1_2A20(float start, float end, s32 time, s32 maxTime);
float fn_1_2AA4(float start, float mid, float end, float t);
float fn_1_2B08(float pos, float *speed);
HuVecF fn_1_2B5C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2D78(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2FDC(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_3258(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_34CC(HuVecF *in, HuVecF *out);
void fn_1_367C(float *angle);
void fn_1_371C(HuVecF *angle);
float fn_1_38F4(float x, float z);
void fn_1_3A28(float *x, float *z, float max);
void fn_1_3BD0(s32 *x, s32 *z, float max);
void fn_1_3E20(float *x, float *z, float max, float speed);
void fn_1_3FFC(HuVecF *pos, s32 cameraBit);
void fn_1_4294(s16 mdl, float r, float g, float b);
void fn_1_4360(s16 mdl, char *objName, float r, float g, float b);
void fn_1_4498(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void *fn_1_476C(u32 size);
void *fn_1_479C(u32 size);
void fn_1_47CC(void *p);
void fn_1_47F4(void *p);
void fn_1_481C(void);
u8 fn_1_182F0(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_183CC(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_18488(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_18530(HuVecF *pos, M704_COLOBJ *c);
u8 fn_1_185AC(M704_COLOBJ *a, M704_COLOBJ *b);
void fn_1_189CC(M704_COLMAN *this);
M704_WALL *fn_1_18F78(M704_WALL *this);
M704_WALL *fn_1_18FB4(M704_WALL *this, s16 del);
void fn_1_19000(M704_WALL *this, HuVecF *pt, s32 num);
void fn_1_19190(M704_WALL *this);
void fn_1_19254(M704_WALL *this, s32 objNo, s32 segNo);
void fn_1_198(void);
void fn_1_1DC(void);
void fn_1_37C(s16 mode, s16 time);
void fn_1_39C(s16 mode, s16 time);
void fn_1_3A0(s16 mode, s16 time);
void fn_1_3A4(s16 mode, s16 time);
void fn_1_3A8(s16 mode, s16 time);
void fn_1_3AC(s16 mode, s16 time);
void fn_1_3B0(s16 mode, s16 time);
void fn_1_3B4(s16 mode, s16 time);
void fn_1_3B8(s16 mode, s16 time);
void fn_1_3E0(s16 mode, s16 time);
s32 fn_1_4A0(s32 no);
M704_BASE *fn_1_4F8(M704_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M704_BASE *fn_1_5B0(M704_BASE *this, s16 del);
void fn_1_65C(OMOBJ *obj);
M704_GAME *fn_1_6A4(M704_GAME *this);
M704_GAME *fn_1_788(M704_GAME *this, s16 del);
void fn_1_990(M704_GAME *this);
void fn_1_1540(M704_GAME *this);
void fn_1_1BB8(M704_GAME *this);
void fn_1_1DCC(M704_GAME *this);
void fn_1_1EC0(M704_GAME *this);
void fn_1_1F44(M704_GAME *this);
s16 fn_1_2094(M704_GAME *this, s32 kind, s32 no);
s16 fn_1_2100(M704_GAME *this, s32 kind, s32 no);
void fn_1_216C(M704_GAME *this);
void fn_1_23D8(M704_GAME *this);
void fn_1_2594(M704_GAME *this);
void fn_1_276C(M704_GAME *this, float *x, float *y, float *w, float *h);
void fn_1_4858(void);
void fn_1_4BB8(s32 camNo);
void fn_1_4D50(void);
void fn_1_4DF8(s32 camNo);
void fn_1_4E78(s32 dataNum);
void fn_1_4F88(s16 no, s32 camNo);
void fn_1_5030(s16 no, s32 camNo);
void fn_1_50D8(s32 camNo);
u8 fn_1_5144(s32 camNo);
void fn_1_51DC(s32 time, float power, s32 camNo);
void fn_1_52EC(s32 camNo);
void fn_1_558C(s32 camNo);
void fn_1_5638(s32 camNo);
void fn_1_581C(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_58B0(s32 camNo);
HuVecF fn_1_5D14(HuVecF pos, HuVecF target);
void fn_1_5DD0(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_6358(OMOBJ *obj);
void fn_1_6398(s32 camNo);
M704_PLAYER *fn_1_7380(M704_PLAYER *this, s32 no, s32 team);
M704_PLAYERCOM *fn_1_744C(M704_PLAYERCOM *this, s16 del);
M704_PLAYER *fn_1_74A4(M704_PLAYER *this, s16 del);
void fn_1_756C(M704_PLAYER *this);
void fn_1_79B0(M704_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift);
s32 fn_1_7A68(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_7B98(MGACTOR *actor, int param);
void fn_1_7D60(M704_PLAYER *this);
void fn_1_7D6C(M704_PLAYER *this);
void fn_1_7DE0(M704_PLAYER *this);
void fn_1_8144(M704_PLAYER *this);
void fn_1_829C(M704_PLAYER *this);
void fn_1_84B4(M704_PLAYER *this);
void fn_1_917C(M704_PLAYER *this);
void fn_1_92F0(void);
void fn_1_92F4(M704_PLAYER *this);
void fn_1_98C8(M704_PLAYER *this);
void fn_1_99D4(M704_PLAYER *this);
void fn_1_9B40(M704_PLAYER *this);
u8 fn_1_9BF0(M704_PLAYER *this);
u8 fn_1_9FB4(M704_PLAYER *this);
u8 fn_1_A070(M704_PLAYER *this);
void fn_1_A21C(M704_PLAYER *this);
void fn_1_A3BC(M704_PLAYER *this, s16 mot, s16 frame, u8 shiftF);
void fn_1_AACC(M704_PLAYER *this);
void fn_1_ACA8(M704_PLAYER *this);
void fn_1_AF14(M704_PLAYER *this);
void fn_1_B254(M704_PLAYER *this);
void fn_1_B3E4(M704_PLAYER *this);
void fn_1_B6C8(M704_PLAYER *this);
float fn_1_B92C(M704_PLAYER *this, M704_PARTREF *ref);
float fn_1_BA14(M704_PLAYER *this, M704_PARTREF *ref);
M704_PARTREF *fn_1_BAC4(M704_PLAYER *this, float ofs);
u8 fn_1_BCB4(M704_PLAYER *this);
u8 fn_1_C0F4(M704_PLAYER *this, M704_PARTREF *ref, float dist);
u8 fn_1_C444(M704_PLAYER *this, M704_PARTREF *ref, float dist);
u8 fn_1_C83C(M704_PLAYER *this, M704_PARTREF *ref, float dist);
u8 fn_1_C9C0(M704_PLAYER *this, M704_PARTREF *ref, float dist);
u8 fn_1_CCF0(M704_PLAYER *this, M704_PARTREF *ref, float dist);
void fn_1_D098(M704_PLAYER *this);
void fn_1_D0E4(M704_PLAYER *this);
s32 fn_1_D1B4(s16 no, s16 charNo, s16 seNo, u8 flag);
void fn_1_D254(MGPLAYER *mgPlayer);
void fn_1_D37C(MGPLAYER *player);
void fn_1_E2EC(MGPLAYER *player);
void fn_1_E9D4(MGPLAYER *player);
void fn_1_E9D8(void);
void *fn_1_EA14(void *this, s16 del);
float fn_1_EA60(float *this);
float fn_1_EA68(float *this);
M704_OBJ38 *fn_1_EA70(M704_OBJ38 *this, s32 no, s16 *mdl);
M704_OBJ38 *fn_1_EB44(M704_OBJ38 *this, s16 del);
void fn_1_EC14(M704_OBJ38 *this);
void fn_1_F318(M704_OBJ38 *this);
void fn_1_F360(M704_OBJ38 *this, s32 i);
void fn_1_F4B8(M704_OBJ38 *this, float d);
void fn_1_1001C(M704_OBJ38 *this, float d);
void fn_1_10050(M704_OBJ38 *this, s32 i, s32 j, s32 kind, s32 sub);
void fn_1_1007C(M704_OBJ38 *this);
void fn_1_100C4(M704_OBJ38 *this);
void fn_1_102E0(M704_OBJ38 *this);
M704_OBJ58 *fn_1_102E4(M704_OBJ58 *this, s16 no, s16 *mdl);
M704_OBJ58 *fn_1_10398(M704_OBJ58 *this, s16 del);
void fn_1_10494(M704_OBJ58 *this);
void fn_1_10A30(M704_OBJ58 *this, float d);
void fn_1_10E70(M704_OBJ58 *this, float d);
void fn_1_10EA4(M704_OBJ58 *this);
void fn_1_10EEC(M704_OBJ58 *this);
void fn_1_10FE0(M704_OBJ58 *this);
void fn_1_11094(M704_OBJ58 *this);
M704_OBJ48 *fn_1_11098(M704_OBJ48 *this, s16 no, s16 *mdl);
M704_OBJ48 *fn_1_1114C(M704_OBJ48 *this, s16 del);
void fn_1_111DC(M704_OBJ48 *this);
void fn_1_1133C(M704_OBJ48 *this, float d);
void fn_1_11380(M704_OBJ48 *this, float d);
void fn_1_113C8(M704_OBJ48 *this, float rot);
void fn_1_11480(M704_OBJ48 *this);
void fn_1_114C8(M704_OBJ48 *this);
void fn_1_115FC(M704_OBJ48 *this);
void fn_1_116C4(M704_OBJ48 *this);
M704_OBJFC *fn_1_11734(M704_OBJFC *this, s16 no);
M704_OBJFC *fn_1_1186C(M704_OBJFC *this, s16 del);
void fn_1_118E4(M704_OBJFC *this, HuVecF pos);
void fn_1_11C18(M704_OBJFC *this);
void fn_1_11DBC(M704_OBJFC *this);
void fn_1_11F70(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M704_OBJF8 *fn_1_1211C(M704_OBJF8 *this, s16 no);
M704_OBJF8 *fn_1_12280(M704_OBJF8 *this, s16 del);
void fn_1_122F8(M704_OBJF8 *this, HuVecF pos, HuVecF vel);
void fn_1_12420(M704_OBJF8 *this);
void fn_1_125B8(M704_OBJF8 *this);
void fn_1_12750(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M704_OBJ68 *fn_1_12B30(M704_OBJ68 *this);
M704_OBJ68 *fn_1_12B94(M704_OBJ68 *this, s16 del);
void fn_1_12C94(M704_OBJ68 *this);
void fn_1_13070(M704_OBJ68 *this);
void fn_1_130B8(M704_OBJ68 *this, s32 lap);
s32 fn_1_1336C(M704_OBJ68 *this, s32 lane);
void fn_1_133E8(M704_OBJ68 *this);
void fn_1_1354C(M704_OBJ68 *this, s32 lane, s32 slot, s32 kind, M704_PART *part);
void fn_1_135A4(M704_OBJ68 *this, s32 lane, s32 slot);
M704_LIFT *fn_1_13600(M704_OBJ68 *this, s32 lane, u16 colMesh);
void fn_1_136A0(M704_OBJ68 *this, s32 lane, float speed);
void fn_1_137B0(M704_OBJ68 *this);
void fn_1_137F8(M704_OBJ68 *this);
void fn_1_141A0(M704_OBJ68 *this);
void fn_1_1435C(M704_OBJ68 *this);
M704_GAP *fn_1_14360(M704_GAP *this, s32 lane, s32 slot, s32 mdl, HuVecF pos);
M704_GAPDATA *fn_1_14460(M704_GAPDATA *this, s16 del);
M704_GAP *fn_1_144B8(M704_GAP *this, s16 del);
void fn_1_14604(M704_GAP *this);
int fn_1_14830(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_148F8(M704_GAP *this);
void fn_1_14ACC(M704_GAP *this);
void fn_1_14AD0(M704_GAP *this);
void fn_1_14B74(M704_GAP *this, float d);
void fn_1_14CBC(M704_GAP *this);
void fn_1_14EB4(M704_GAP *this);
void fn_1_1509C(M704_GAP *this);
void fn_1_151D4(M704_GAP *this);
M704_BARRIER *fn_1_151D8(M704_BARRIER *this, s32 lane, s32 slot, s32 mdl, s32 flag, HuVecF pos);
M704_BARRIERDATA *fn_1_152E4(M704_BARRIERDATA *this, s16 del);
M704_BARRIER *fn_1_1533C(M704_BARRIER *this, s16 del);
void fn_1_15488(M704_BARRIER *this);
int fn_1_156F4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_157BC(M704_BARRIER *this);
void fn_1_158E0(M704_BARRIER *this);
void fn_1_15918(M704_BARRIER *this);
void fn_1_159B0(M704_BARRIER *this, float d);
void fn_1_15AEC(M704_BARRIER *this);
void fn_1_15CD8(M704_BARRIER *this);
void fn_1_15F70(M704_BARRIER *this);
void fn_1_160A8(M704_BARRIER *this);
M704_LIFT *fn_1_16214(M704_LIFT *this, s32 lane, s32 slot, s32 mdl, s32 no, HuVecF pos);
M704_LIFT *fn_1_16328(M704_LIFT *this, s16 del);
void fn_1_16474(M704_LIFT *this);
void fn_1_16610(M704_LIFT *this);
s32 fn_1_166B4(M704_LIFT *this);
void fn_1_16704(M704_LIFT *this);
void fn_1_16770(M704_LIFT *this, float d);
void fn_1_16820(M704_LIFT *this);
void fn_1_169F4(M704_LIFT *this);
void fn_1_16BE4(M704_LIFT *this);
void fn_1_16D1C(M704_LIFT *this);
M704_BLOCKS *fn_1_16D20(M704_BLOCKS *this, s32 lane, s32 slot, s32 *mdlA, s32 *mdlB, s32 *colNo, s32 type, float d);
M704_BLOCKS *fn_1_16E7C(M704_BLOCKS *this, s16 del);
void fn_1_16FF8(M704_BLOCKS *this);
void fn_1_172F4(M704_BLOCKS *this);
void fn_1_17398(M704_BLOCKS *this);
void fn_1_174DC(M704_BLOCKS *this, float d);
void fn_1_17664(M704_BLOCKS *this);
void fn_1_17D48(M704_BLOCKS *this);
void fn_1_18014(M704_BLOCKS *this);
void fn_1_180F0(M704_BLOCKS *this);
void fn_1_18258(M704_BLOCKS *this);
M704_PARTIF *fn_1_1825C(M704_PARTIF *this, s16 del);
void fn_1_182B4(M704_PARTIF *this);
void fn_1_182C0(M704_PARTIF *this, float d);
void fn_1_182D0(M704_PARTIF *iface, float d);
void fn_1_182D8(M704_PARTIF *iface, float d);
void fn_1_182E0(M704_PARTIF *iface, float d);
void fn_1_182E8(M704_PARTIF *iface, float d);
M704_OBJ100 *fn_1_196AC(M704_OBJ100 *this, s16 no);
M704_OBJ100 *fn_1_19758(M704_OBJ100 *this, s16 del);
void fn_1_197C4(M704_OBJ100 *this);
void fn_1_19894(M704_OBJ100 *this, HuVecF pos);
void fn_1_198F0(M704_OBJ100 *this);
void fn_1_1999C(M704_OBJ100 *this);
void fn_1_19A94(M704_OBJ100 *this);
void fn_1_19F9C(M704_OBJ100 *this);
void fn_1_1A028(M704_OBJ100 *this);
s32 fn_1_1A02C(void *ptmf);
s32 fn_1_1A05C(void *a, void *b);
#endif
