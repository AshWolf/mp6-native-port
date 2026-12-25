#ifndef M712DLL_H
#define M712DLL_H

/*
 * m712 was written in C++. This port keeps it in C so that each function keeps its
 * fn_1_XXXX name: every method takes its object as an explicit first argument, vtables
 * and member-function pointers are plain data, `new T(...)` is fn_1_390C(sizeof) followed
 * by the constructor, and `delete p` is the deleting destructor called as dtor(p, 1).
 */

#include "REL/nomath.h"
#include "string.h"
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
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* GwPlayer[i] + 0x34 holds a 32-bit time in Mario Party 7 (the MP6 layout has an s16 there). */
#define M712_GW_TIME(i) (*(s32 *)&GwPlayer[i].capsuleUseNum)

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M712_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8, slot 0 is the per-frame update
} M712_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M712_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M712_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M712_BASE_s {
    OMOBJ *obj; // 0x0
    M712_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M712_BASE; // size 0x10

/* The game object (size 0x54). */
typedef struct M712_GAME_s {
    M712_BASE base; // 0x0
    s16 bgmNo; // 0x10
    u8 pad12[2];
    s32 seNo; // 0x14
    u8 coopF; // 0x18, 1 when each player has their own timer
    u8 doneF[4]; // 0x19
    u8 pad1D;
    s16 winner; // 0x1E
    s32 record; // 0x20
    u8 recordF; // 0x24
    u8 timeUpF; // 0x25
    u8 pad26[2];
    s32 state; // 0x28
    u8 pad2C[0xC];
    u8 activeF; // 0x38
    u8 readyF; // 0x39, set by another object
    u8 pad3A[2];
    float scrollSpeed[2]; // 0x3C
    float seTimer; // 0x44
    u8 pad48[0xC];
} M712_GAME; // size 0x54

/* One per player (size 0x74), made by fn_1_6234. */
typedef struct M712_PLAYER_s {
    M712_BASE base; // 0x0
    M712_PTMF state; // 0x10, current state method (6BCC intro, 6FF0 play, 751C end)
    s16 no; // 0x1C
    s16 grpNo; // 0x1E
    s16 padNo; // 0x20
    s16 charNo; // 0x22
    s16 mdlId; // 0x24
    s16 hookMdlId; // 0x26, item held on the "f-itemhook-r" hook
    s16 motId[9]; // 0x28
    s16 curMot; // 0x3A
    s16 lightId; // 0x3C
    u16 btn; // 0x3E, buttons pressed this frame
    s16 hitCnt; // 0x40
    u8 pad42[2];
    HuVecF pos; // 0x44
    u8 pad50[4];
    s16 introState; // 0x54
    s16 doneState; // 0x56
    s16 timer; // 0x58
    s16 motState; // 0x5A
    u8 comF; // 0x5C
    u8 pad5D;
    s16 comDif; // 0x5E
    u8 comPressF; // 0x60
    u8 pad61[3];
    float comWait; // 0x64
    s16 comPressCnt; // 0x68
    u8 pad6A[2];
    float comTimer; // 0x6C
    u8 pad70[4];
} M712_PLAYER; // size 0x74

/* One per player (size 0x3BC), made by fn_1_7DF8. */
typedef struct M712_BLOCK_s {
    s16 state; // 0x0, 0 resting, 1 falling, 2 knocked off, 3 gone
    u8 pad2[2];
    HuVecF pos; // 0x4
    float swayX; // 0x10
    float targetY; // 0x14
    HuVecF vel; // 0x18
    HuVecF rot; // 0x24
    float time; // 0x30
    M712_PTMF func; // 0x34, called with (actor, block index)
} M712_BLOCK; // size 0x40

typedef struct M712_ACTOR_s {
    M712_BASE base; // 0x0
    M712_PTMF state; // 0x10
    s16 srcMdl[6]; // 0x1C
    s16 blockMdl[13]; // 0x28
    s16 effMdl[3]; // 0x42
    s16 hitMdl[8]; // 0x48
    s16 no; // 0x58
    u8 pad5A[2];
    HuVecF pos; // 0x5C
    float ofsY; // 0x68
    s16 hp; // 0x6C, blocks left
    s16 timer; // 0x6E
    u8 swayF; // 0x70
    u8 pad71[3];
    float swayAngle; // 0x74
    M712_BLOCK block[13]; // 0x78
    s16 hitMdlNo; // 0x3B8
    u8 pad3BA[2];
} M712_ACTOR; // size 0x3BC

/* Hit points of a block stack; an inlined getter in the original. */
static inline s16 M712_ActorHp(M712_ACTOR *actor)
{
    return actor->hp;
}

typedef struct M712_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4, time limit (solo mode)
    MGTIMER *recTimer; // 0x8, record timer (solo mode)
    MGTIMER *playerTimer[4]; // 0xC (each-player mode)
    HUSPR_GROUPID scoreBox[4]; // 0x1C
    M712_GAME *game; // 0x24
    M712_PLAYER *player[4]; // 0x28
    M712_ACTOR *actor[4]; // 0x38
} M712_WORK; // size 0x48

typedef struct M712_CAMPATH_s {
    HuVecF posStart; // 0x0
    HuVecF targetStart; // 0xC
    HuVecF posEnd; // 0x18
    HuVecF targetEnd; // 0x24
} M712_CAMPATH; // size 0x30

extern M712_WORK lbl_1_bss_0;
extern M712_VTBL lbl_1_data_98;
extern M712_VTBL lbl_1_data_A4;

/* main.c */
void ObjectSetup(void);
void fn_1_1A0(void);
void fn_1_1E4(s16 mode, s16 time);
void fn_1_204(s16 mode, s16 time);
void fn_1_208(s16 mode, s16 time);
void fn_1_20C(s16 mode, s16 time);
void fn_1_210(s16 mode, s16 time);
void fn_1_214(s16 mode, s16 time);
void fn_1_218(s16 mode, s16 time);
void fn_1_21C(s16 mode, s16 time);
void fn_1_220(s16 mode, s16 time);
void fn_1_38C(s16 mode, s16 time);
s32 fn_1_44C(s32 no);
M712_BASE *fn_1_4A4(M712_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M712_BASE *fn_1_55C(M712_BASE *this, s16 del);
void fn_1_608(OMOBJ *obj);
M712_GAME *fn_1_650(M712_GAME *this);
M712_GAME *fn_1_734(M712_GAME *this, s16 del);
void fn_1_7F4(M712_GAME *this);
void fn_1_1214(M712_GAME *this);
void fn_1_16D8(M712_GAME *this);
void fn_1_1AC4(M712_GAME *this);
void fn_1_1CC8(M712_GAME *this);

/* sub1.c */
extern float lbl_1_bss_48[2];
extern float lbl_1_data_B0[2];
float fn_1_1E90(float start, float end, s32 time, s32 maxTime);
float fn_1_1EF4(float start, float end, s32 time, s32 maxTime);
float fn_1_1F70(float start, float end, s32 time, s32 maxTime);
float fn_1_1FF4(float start, float mid, float end, float t);
float fn_1_2058(float pos, float *speed);
HuVecF fn_1_20AC(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_22C8(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_252C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_27A8(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_2A1C(HuVecF *in, HuVecF *out);
void fn_1_2BCC(float *angle);
void fn_1_2C6C(HuVecF *angle);
float fn_1_2E44(float x, float z);
void fn_1_2F78(float *x, float *z, float max);
void fn_1_3120(s32 *x, s32 *z, float max);
void fn_1_3370(s32 seId, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_3644(s32 seNo, HuVecF pos, float panMin, float panMax, s32 cameraBit);
void *fn_1_390C(u32 size);
void *fn_1_393C(u32 size);
void fn_1_396C(void *p);
void fn_1_3994(void *p);
void fn_1_39BC(void);

/* sub2.c */
void fn_1_39F8(void);
void fn_1_3D58(void);
void fn_1_3DE0(s32 dataNum);
void fn_1_3ED0(s16 no);
void fn_1_3F7C(s16 no);
void fn_1_4028(void);
u8 fn_1_408C(void);
void fn_1_40F8(s32 time, float power);
void fn_1_4244(void);
void fn_1_448C(void);
void fn_1_4554(void);
void fn_1_475C(HuVecF *pos, HuVecF *target);
void fn_1_47F4(void);
HuVecF fn_1_4B14(HuVecF pos, HuVecF target);
void fn_1_4BD0(HuVecF pos, HuVecF target);
void fn_1_5008(OMOBJ *obj);

/* sub3.c */
M712_PLAYER *fn_1_6234(M712_PLAYER *this, s16 no, s16 grpNo);
M712_PLAYER *fn_1_62F0(M712_PLAYER *this, s16 del);
void fn_1_6564(M712_PLAYER *this, s16 comDif);
void fn_1_6370(M712_PLAYER *this);
void fn_1_6630(M712_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift);
void fn_1_66E4(M712_PLAYER *this);
void fn_1_67C4(M712_PLAYER *this);
void fn_1_69C4(M712_PLAYER *this);
void fn_1_6B84(M712_PLAYER *this);
void fn_1_6BCC(M712_PLAYER *this);
void fn_1_6FF0(M712_PLAYER *this);
void fn_1_7518(void);
void fn_1_751C(M712_PLAYER *this);
void fn_1_7B6C(M712_PLAYER *this);
void fn_1_7D68(M712_PLAYER *this);
void fn_1_7D7C(M712_PLAYER *this);
void fn_1_7DB8(void);
void fn_1_7DBC(void);

/* sub5.c (C++ runtime helpers) */

/* sub4.c */
M712_ACTOR *fn_1_7DF8(M712_ACTOR *this, s16 no, s16 *mdlId, HuVecF *pos);
M712_ACTOR *fn_1_7EC8(M712_ACTOR *this, s16 del);
void fn_1_7FB0(M712_ACTOR *this);
void fn_1_8314(M712_ACTOR *this);
void fn_1_8754(M712_ACTOR *this);
void fn_1_8894(M712_ACTOR *this, s32 no);
void fn_1_8B14(M712_ACTOR *this, s32 no);
void fn_1_8C68(M712_ACTOR *this, s32 no);
void fn_1_8C6C(M712_ACTOR *this);
void fn_1_8CE4(M712_ACTOR *this);
void fn_1_8FA4(M712_ACTOR *this);
void fn_1_921C(M712_ACTOR *this);
void fn_1_9290(M712_ACTOR *this);
void fn_1_9438(M712_ACTOR *this);
void fn_1_943C(void);

s32 fn_1_9478(void *ptmf);
s32 fn_1_94A8(void *a, void *b);
#endif
