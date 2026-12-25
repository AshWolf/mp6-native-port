#ifndef M713DLL_H
#define M713DLL_H

/*
 * m713 was written in C++. This port keeps it in C so that each function keeps its
 * fn_1_XXXX name: every method takes its object as an explicit first argument, vtables
 * and member-function pointers are plain data, `new T(...)` is fn_1_A4EC(sizeof) followed
 * by the constructor, and `delete p` is the deleting destructor called as dtor(p, 1).
 * Unlike m712 the base class has no virtuals: the vtable pointer sits at the end of each
 * derived object, and every object registers itself in lbl_1_bss_0.list.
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
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* GwPlayer[i] + 0x34 holds a 32-bit time in Mario Party 7. */
#define M713_GW_TIME(i) (*(s32 *)&GwPlayer[i].capsuleUseNum)

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M713_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8, slot 0 is init or update
} M713_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M713_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M713_PTMF;

/* Base class: the OMOBJ (or nothing) and a registration in lbl_1_bss_0.list. */
typedef struct M713_BASE_s {
    OMOBJ *obj; // 0x0
} M713_BASE;

/* One camera path step (size 0x50, lbl_1_rodata_10). */
typedef struct M713_CAMSTEP_s {
    float time; // 0x0
    s32 type; // 0x4, 0 to 3: which interpolation
    HuVecF pos0; // 0x8
    HuVecF pos1; // 0x14
    HuVecF rot0; // 0x20
    HuVecF rot1; // 0x2C
    HuVecF posMid; // 0x38
    HuVecF rotMid; // 0x44
} M713_CAMSTEP;

/* The game object (size 0x68). */
typedef struct M713_GAME_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    ANIMDATA * anim[2]; // 0x8
    s16 bgmNo; // 0x10
    u8 pad12[2];
    s32 seNo; // 0x14
    u8 coopF; // 0x18, each player has their own timer
    u8 doneF[4]; // 0x19
    u8 pad1D;
    s16 order[4]; // 0x1E, players still in, in finishing order
    s16 orderNum; // 0x26
    s32 state; // 0x28
    s32 camTime; // 0x2C
    s32 camStep; // 0x30
    s32 unk34; // 0x34
    float cloudSpeed[10]; // 0x38
    u8 camF; // 0x60
    u8 pad61[3];
    M713_VTBL *vtbl; // 0x64
} M713_GAME; // size 0x68

/* A collision body (size 0x50); classes that collide derive from it. */
typedef struct M713_COLOBJ_s {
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
} M713_COLOBJ; // size 0x50

/* The part of a collision body after its flags (copied as one block). */
typedef struct M713_COLSHAPE_s {
    HuVecF pos; // 0x0
    HuVecF end; // 0xC
    u8 pad18[0x2C];
} M713_COLSHAPE; // size 0x44

/* A player's computer brain (size 0xA4), part of M713_PLAYER at 0xBC. */
typedef struct M713_COM_s {
    u8 comF; // 0x0
    u8 pad1;
    s16 comDif; // 0x2
    s16 mood; // 0x4, 0 to 2: picks a row of lbl_1_data_EC
    u8 pad6[2];
    float stkX; // 0x8
    float stkY; // 0xC
    u8 btnA; // 0x10, jump this frame
    u8 btnB; // 0x11
    u8 btnA2; // 0x12, jump (held)
    u8 btnB2; // 0x13
    s32 modeAttr; // 0x14
    float angle; // 0x18
    HuVecF target; // 0x1C
    s16 targetIdx; // 0x28
    u8 pad2A[2];
    s32 wait; // 0x2C
    u8 edgeF; // 0x30, pushed back from the edge this frame
    u8 arriveF; // 0x31, needs a new target
    u8 dirF; // 0x32, circles clockwise
    u8 lockF; // 0x33
    s16 dirTime; // 0x34
    u8 pad36[2];
    s32 chaseTime; // 0x38
    s32 jumpTime; // 0x3C
    s32 jumpMax; // 0x40
    s16 chaseNo; // 0x44
    u8 pad46[2];
    float dist; // 0x48
    float angleOfs; // 0x4C
    u16 seenMask; // 0x50
    u16 avoidMask; // 0x52
    M713_COLOBJ col; // 0x54, the area the brain looks at
} M713_COM; // size 0xA4

/* One per player (size 0x160), made by fn_1_29B4. */
typedef struct M713_PLAYER_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    M713_COLOBJ col; // 0x8
    M713_PTMF state; // 0x58
    MGPLAYER *mgPlayer; // 0x64
    s32 no; // 0x68
    s32 grpIdx; // 0x6C
    s32 charNo; // 0x70
    u8 outF; // 0x74, 1 once the player has fallen off
    u8 pad75;
    s16 mdlId; // 0x76
    s16 lightId; // 0x78
    u8 pad7A[2];
    HuVecF pos; // 0x7C
    HuVecF prevPos; // 0x88
    HuVecF vel; // 0x94
    s32 time; // 0xA0
    s16 rank; // 0xA4
    u8 doneF; // 0xA6, at the winner spot
    u8 padA7;
    s16 hitNo; // 0xA8, the player last bumped, -1 none
    u8 padAA[2];
    s32 motId[2]; // 0xAC
    s32 curMot; // 0xB4
    M713_VTBL *vtbl; // 0xB8
    M713_COM com; // 0xBC
} M713_PLAYER; // size 0x160

/* The bar of a smoke ring that players have to jump over (size 0xEC), sub6.c. */
typedef struct M713_PUFF_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    M713_COLOBJ col; // 0x8, a box: col.pos and col.end are the bar's two ends
    M713_VTBL *vtbl; // 0x58
    M713_PTMF state; // 0x5C
    u8 active; // 0x68
    u8 pad69[3];
    float scale; // 0x6C
    float len; // 0x70
    float tpLvl; // 0x74
    HuVecF rot; // 0x78
    u8 pad84[0x60];
    s16 no; // 0xE4
    s16 srcMdl; // 0xE6
    s16 mdlId[2]; // 0xE8
} M713_PUFF; // size 0xEC

/* A smoke ring (size 0x488), sub6.c: drawn as five line strips. */
typedef struct M713_SMOKE_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    u8 colActive; // 0x8
    u8 pad9[0xB];
    HuVecF pos; // 0x14
    Mtx mtx; // 0x20
    u8 pad50[8];
    u8 startF; // 0x58
    u8 drawF; // 0x59
    u8 pad5A[2];
    HuVecF pts[5][16]; // 0x5C
    HuVecF basePos; // 0x41C
    HuVecF rot; // 0x428
    float rotSpeed; // 0x434
    u32 time; // 0x438
    s32 timer; // 0x43C
    s32 dur; // 0x440
    u8 pad444[4];
    float scale; // 0x448
    float ofs; // 0x44C
    float unk450; // 0x450
    s32 unk454; // 0x454
    float tpLvl; // 0x458
    GXColor color; // 0x45C
    u8 pad460[4];
    u8 unk464; // 0x464
    u8 pad465[3];
    M713_PTMF state; // 0x468
    s16 no; // 0x474
    s16 mdlId; // 0x476
    s16 lightId; // 0x478
    u8 pad47A[2];
    HU3D_MODEL *model; // 0x47C
    M713_PUFF *puff; // 0x480
    M713_VTBL *vtbl; // 0x484
} M713_SMOKE; // size 0x488

/* A burst of smoke particles (size 0x14), sub6.c. */
typedef struct M713_RING_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    ANIMDATA *anim; // 0x8
    HU3D_PARTICLE *particle; // 0xC
    s16 mdlId; // 0x10
    u8 pad12[2];
} M713_RING; // size 0x14

/* A shadow or glow sprite that follows an object (size 0x38), sub6.c. */
typedef struct M713_SHADOW_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    ANIMDATA *anim; // 0x8
    HU3D_MODEL *model; // 0xC
    s16 mdlId; // 0x10
    s16 mode; // 0x12, 0 hidden, 1 shadow, 2 glow
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    float scale; // 0x2C
    float tpLvl; // 0x30
    float size; // 0x34
} M713_SHADOW; // size 0x38

/* One of the five chimney objects (size 0x74), made by fn_1_6258. */
typedef struct M713_CHIMNEY_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    M713_PTMF state; // 0x8
    s16 srcMdl[3]; // 0x14, chimney, lid, lid open
    s16 mdlId[3]; // 0x1A
    s16 mtnId[3]; // 0x20
    s16 no; // 0x26
    HuVecF pos; // 0x28
    HuVecF rot; // 0x34
    HuVecF vel; // 0x40
    s16 lightId; // 0x4C
    u8 pad4E[2];
    float tpLvl; // 0x50
    float time; // 0x54
    float smokeSpeed; // 0x58, seconds between puffs
    ANIMDATA *anim[2]; // 0x5C
    M713_SHADOW *shadow; // 0x64
    u8 pad68[4];
    M713_SMOKE *smoke; // 0x6C
    M713_VTBL *vtbl; // 0x70
} M713_CHIMNEY; // size 0x74

/* The ball that rolls around the roof (size 0xA4), lbl_1_bss_0.sub2Obj. */
typedef struct M713_SUB2OBJ_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    M713_COLOBJ col; // 0x8
    M713_PTMF state; // 0x58
    HuVecF pos; // 0x64
    HuVecF rot; // 0x70
    HuVecF move; // 0x7C, y is the heading in degrees
    float speed; // 0x88
    s16 side; // 0x8C, which quarter of the edge it last bounced off
    s16 srcMdl; // 0x8E
    s16 mdlId; // 0x90
    s16 mtnId[2]; // 0x92
    s16 unk96; // 0x96
    ANIMDATA *anim; // 0x98
    M713_SHADOW *shadow; // 0x9C
    M713_VTBL *vtbl; // 0xA0
} M713_SUB2OBJ; // size 0xA4

/* The collision manager (size 0xCC), sub4.c. */
typedef struct M713_COLMAN_s {
    M713_COLOBJ *col[50]; // 0x0
    s32 num; // 0xC8
} M713_COLMAN; // size 0xCC

typedef struct M713_WORK_s {
    M713_BASE *list[50]; // 0x0, every object made, deleted backwards by fn_1_42C
    s32 listNum; // 0xC8
    OMOBJMAN *objman; // 0xCC
    MGTIMER *timer; // 0xD0
    MGTIMER *playerTimer[4]; // 0xD4
    s16 scoreBox[4]; // 0xE4
    M713_GAME *game; // 0xEC
    M713_PLAYER *player[4]; // 0xF0
    M713_CHIMNEY *chimney[5]; // 0x100
    M713_SUB2OBJ *sub2Obj; // 0x114
    M713_COLMAN *colman; // 0x118
    u8 pad11C[4];
} M713_WORK; // size 0x120

extern M713_WORK lbl_1_bss_0;

/* main.c */
void ObjectSetup(void);
void fn_1_100(void);
void fn_1_144(s16 mode, s16 time);
void fn_1_164(s16 mode, s16 time);
void fn_1_168(s16 mode, s16 time);
void fn_1_16C(s16 mode, s16 time);
void fn_1_170(s16 mode, s16 time);
void fn_1_174(s16 mode, s16 time);
void fn_1_178(s16 mode, s16 time);
void fn_1_17C(s16 mode, s16 time);
void fn_1_180(s16 mode, s16 time);
void fn_1_31C(s16 mode, s16 time);
void fn_1_3EC(M713_BASE *obj);
void fn_1_42C(void);
s32 fn_1_49C(s32 no);
M713_BASE *fn_1_4F4(M713_BASE *this);
M713_BASE *fn_1_53C(M713_BASE *this, s16 del);
M713_GAME *fn_1_588(M713_GAME *this);
M713_GAME *fn_1_628(M713_GAME *this, s16 del);
void fn_1_6F4(M713_GAME *this);
void fn_1_1AC4(OMOBJ *obj);
void fn_1_1B00(M713_GAME *this);
void fn_1_2114(M713_GAME *this);
void fn_1_2754(M713_GAME *this);
void fn_1_2808(M713_GAME *this);

/* sub1.c */
extern float lbl_1_bss_120;

/* sub2.c */
extern float lbl_1_bss_128;

/* sub3.c */

/* sub4.c */

/* sub5.c */

M713_PLAYER *fn_1_29B4(M713_PLAYER *this, s32 no, s32 grpIdx, s16 comDif);
M713_COM *fn_1_2A84(M713_COM *this, s16 del);
M713_PLAYER *fn_1_2ADC(M713_PLAYER *this, s16 del);
void fn_1_2B70(M713_PLAYER *this);
void fn_1_3190(M713_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift);
void fn_1_3248(OMOBJ *obj);
void fn_1_3284(M713_PLAYER *this);
void fn_1_32CC(M713_PLAYER *this);
void fn_1_3448(M713_PLAYER *this);
void fn_1_372C(M713_PLAYER *this);
void fn_1_38E8(M713_PLAYER *this);
void fn_1_38EC(M713_PLAYER *this);
void fn_1_3DEC(M713_PLAYER *this);
s32 fn_1_4134(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_41D8(M713_PLAYER *this);
void fn_1_4248(M713_PLAYER *this);
void fn_1_42A8(M713_PLAYER *this);
void fn_1_437C(M713_PLAYER *this);
u8 fn_1_43C4(M713_PLAYER *this);
u8 fn_1_47FC(M713_PLAYER *this);
void fn_1_4CD4(M713_PLAYER *this);
void fn_1_4E58(M713_PLAYER *this);
void fn_1_515C(M713_PLAYER *this);
void fn_1_55B4(M713_PLAYER *this);
void fn_1_56F8(M713_PLAYER *this);
void fn_1_5AEC(M713_PLAYER *this);
void fn_1_5B54(M713_PLAYER *this);
void fn_1_5DAC(M713_PLAYER *this);
void fn_1_5FD8(M713_PLAYER *this);
void fn_1_60F8(M713_PLAYER *this);
void fn_1_61D0(void);
/* sub6.c */

/* sub3.c */

/* sub7.c */

M713_BASE *fn_1_620C(M713_BASE *this, s16 del);
M713_CHIMNEY *fn_1_6258(M713_CHIMNEY *this, s16 no, s16 *mdl, s16 *mtnId, ANIMDATA **anim, HuVecF *pos);
M713_CHIMNEY *fn_1_63F0(M713_CHIMNEY *this, s16 del);
void fn_1_6490(M713_CHIMNEY *this);
void fn_1_6958(OMOBJ *obj);
void fn_1_6994(M713_CHIMNEY *this);
void fn_1_6A6C(M713_CHIMNEY *this);
void fn_1_6B48(M713_CHIMNEY *this);
void fn_1_6C34(M713_CHIMNEY *this);
void fn_1_6CD8(M713_CHIMNEY *this);
void fn_1_6E2C(M713_CHIMNEY *this);
void fn_1_6F84(M713_CHIMNEY *this);
void fn_1_72E0(M713_CHIMNEY *this);
void fn_1_7494(M713_CHIMNEY *this);
M713_SUB2OBJ *fn_1_7498(M713_SUB2OBJ *this, s16 mdl, ANIMDATA *anim);
M713_SUB2OBJ *fn_1_7534(M713_SUB2OBJ *this, s16 del);
void fn_1_75B8(M713_SUB2OBJ *this);
void fn_1_7870(M713_SUB2OBJ *this, s16 no);
void fn_1_78B4(OMOBJ *obj);
void fn_1_78F0(M713_SUB2OBJ *this);
void fn_1_7A4C(M713_SUB2OBJ *this);
void fn_1_7B20(M713_SUB2OBJ *this);
void fn_1_7B24(M713_SUB2OBJ *this);
void fn_1_7CF0(M713_SUB2OBJ *this);
void fn_1_7EF0(M713_SUB2OBJ *this);
void fn_1_7EF4(M713_SUB2OBJ *this);
void fn_1_8C60(void);
float fn_1_8C9C(float start, float end, s32 time, s32 maxTime);
float fn_1_8D00(float start, float end, s32 time, s32 maxTime);
float fn_1_8D7C(float start, float end, s32 time, s32 maxTime);
float fn_1_8E00(float start, float mid, float end, float t);
HuVecF fn_1_8E64(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_9080(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_92E4(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_9560(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_97D4(HuVecF *in, HuVecF *out);
void fn_1_9984(float *angle);
float fn_1_9A24(float x, float z);
void fn_1_9B58(float *x, float *z, float max);
void fn_1_9D00(s32 *x, s32 *z, float max);
void fn_1_9F50(s32 seId, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_A224(s32 seNo, HuVecF pos, float panMin, float panMax, s32 cameraBit);
void *fn_1_A4EC(u32 size);
void *fn_1_A51C(u32 size);
void fn_1_A54C(void *p);
void fn_1_A574(void *p);
u8 fn_1_A59C(M713_COLOBJ *a, M713_COLOBJ *b);
u8 fn_1_A658(M713_COLOBJ *a, M713_COLOBJ *b);
u8 fn_1_A6F0(HuVecF *pos, M713_COLOBJ *c);
void fn_1_A76C(HuVecF *in, HuVecF *out);
u8 fn_1_A8B0(M713_COLOBJ *a, M713_COLOBJ *b);
void fn_1_ADBC(M713_COLMAN *this);
void fn_1_B118(void);
void fn_1_B3C4(void);
void fn_1_B44C(s32 dataNum);
void fn_1_B53C(s16 no);
void fn_1_B5E8(s16 no);
void fn_1_B694(void);
u8 fn_1_B6F8(void);
void fn_1_B764(s32 time, float power);
void fn_1_B8B0(void);
void fn_1_BAF8(void);
void fn_1_BBC0(void);
void fn_1_BDC8(HuVecF pos, HuVecF target);
void fn_1_BE60(void);
void fn_1_BDC8(HuVecF pos, HuVecF target);
HuVecF fn_1_C230(HuVecF pos, HuVecF target);
void fn_1_C2EC(OMOBJ *obj);
M713_SHADOW *fn_1_D0C0(M713_SHADOW *this, ANIMDATA *anim, HuVecF *pos);
M713_SHADOW *fn_1_D18C(M713_SHADOW *this, s16 del);
void fn_1_D1EC(M713_SHADOW *this);
void fn_1_D1F0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_D234(M713_SHADOW *this, Mtx *mtx);
void fn_1_D328(M713_SHADOW *this);
void fn_1_D774(M713_SHADOW *this);
M713_RING *fn_1_DBC4(M713_RING *this, ANIMDATA *anim, HuVecF pos);
M713_RING *fn_1_DCD0(M713_RING *this, s16 del);
void fn_1_DD50(OMOBJ *obj);
void fn_1_DD8C(M713_RING *this);
void fn_1_DE08(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M713_SMOKE *fn_1_E034(M713_SMOKE *this, s16 no, s16 mdlId);
M713_SMOKE *fn_1_E0E8(M713_SMOKE *this, s16 del);
void fn_1_E178(M713_SMOKE *this);
void fn_1_E4DC(M713_SMOKE *this);
void fn_1_E620(OMOBJ *obj);
void fn_1_E65C(M713_SMOKE *this);
void fn_1_E77C(M713_SMOKE *this);
void fn_1_E7CC(M713_SMOKE *this);
void fn_1_E918(M713_SMOKE *this);
void fn_1_EB3C(M713_SMOKE *this);
void fn_1_EB40(M713_SMOKE *this);
void fn_1_EBD4(M713_SMOKE *this, HuVecF *pos);
void fn_1_EBF0(M713_SMOKE *this, float speed);
void fn_1_EBF8(M713_SMOKE *this, HuVecF *rot);
void fn_1_EC5C(M713_SMOKE *this, GXColor *color);
void fn_1_EC80(HU3D_MODEL *model, Mtx *mtx);
void fn_1_ECC4(M713_SMOKE *this, Mtx *mtx);
M713_PUFF *fn_1_F284(M713_PUFF *this, s16 no, s16 mdlId);
M713_PUFF *fn_1_F338(M713_PUFF *this, s16 del);
void fn_1_F3D4(M713_PUFF *this);
void fn_1_F5C8(M713_PUFF *this, HuVecF *rot);
void fn_1_F5E4(M713_PUFF *this);
void fn_1_FB64(OMOBJ *obj);
void fn_1_FBA0(M713_PUFF *this);
void fn_1_FC18(M713_PUFF *this);
void fn_1_FCAC(M713_PUFF *this);
s32 fn_1_FD40(void *ptmf);
s32 fn_1_FD70(void *a, void *b);
#endif
