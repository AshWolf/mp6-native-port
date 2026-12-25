#ifndef M763DLL_H
#define M763DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M763_PLAYER_s M763_PLAYER;
typedef struct M763_WORK_s M763_WORK;
typedef struct M763_EFFECT_s M763_EFFECT;
typedef struct M763_STAGE_s M763_STAGE;
typedef struct M763_CAMERA_s M763_CAMERA;

typedef struct M763_EFFWORK_s {
    u32 flag; // 0x0
    GXColor color; // 0x4
    GXColor colorEnd; // 0x8
    HuVecF vel; // 0xC
    HuVecF decay; // 0x18
    float gravity; // 0x24
    float unk28; // 0x28
    float scaleSpeed; // 0x2C
    float alphaSpeed; // 0x30
    float colorSpeed; // 0x34
} M763_EFFWORK; // size 0x38

typedef struct M763_PAD_s {
    M763_PLAYER *player; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    s16 mode; // 0xA
    s16 subMode; // 0xC
    u8 unkE[0x2];
    s32 time; // 0x10
    s32 subTime; // 0x14
    float rate; // 0x18
    float ratePrev; // 0x1C
    float probStart; // 0x20
    float prob; // 0x24
    HuVecF target; // 0x28
    s16 wait; // 0x34
    u8 unk36[0x2];
    float stkXF; // 0x38
    float stkYF; // 0x3C
    s32 stkX; // 0x40
    s32 stkY; // 0x44
    s32 btn; // 0x48
    s32 btnDown; // 0x4C
} M763_PAD; // size 0x50

struct M763_PLAYER_s {
    M763_WORK *work; // 0x0
    s16 mode; // 0x4
    s16 subMode; // 0x6
    s32 modeTime; // 0x8
    s32 time; // 0xC
    struct MgPlayer_s *mgPlayer; // 0x10
    s16 no; // 0x14
    u8 unk16[0x2];
    s32 charNo; // 0x18
    s16 mdlId; // 0x1C
    s16 motId[12]; // 0x1E
    u8 unk36[0x2];
    HuVecF *pos; // 0x38
    HuVecF *rot; // 0x3C
    float unk40; // 0x40
    s16 motNoNext; // 0x44
    s16 motNo; // 0x46
    s32 motLoop; // 0x48
    float velY; // 0x4C
    s32 unk50; // 0x50
    HuVecF *unk54; // 0x54
    float *unk58; // 0x58
    M763_PLAYER *nearest; // 0x5C
    float nearDist; // 0x60
    s32 unk64; // 0x64
    s32 unk68; // 0x68
    s32 unk6C; // 0x6C
    u8 unk70[0x8];
    s16 gridX; // 0x78
    s16 gridZ; // 0x7A
    s16 mdlId7C; // 0x7C
    u8 unk7E[0x2];
    M763_PAD pad; // 0x80
}; // M763_PLAYER size 0xD0

typedef struct M763_EFFOBJA_s {
    M763_EFFECT *effect; // 0x0
    s16 type; // 0x4
    s16 mode; // 0x6
    s32 time; // 0x8
    s16 wait; // 0xC
    s16 mdlIdE; // 0xE
    s16 motId[3]; // 0x10
    s16 mdlId16; // 0x16
    HuVecF pos; // 0x18
} M763_EFFOBJA; // size 0x24

typedef struct M763_EFFOBJB_s {
    M763_EFFECT *effect; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s16 mdlIdC; // 0xC
    s16 mdlIdE; // 0xE
    HuVecF pos; // 0x10
    s32 unk1C; // 0x1C
    float unk20; // 0x20
    s32 seNo; // 0x24
} M763_EFFOBJB; // size 0x28

typedef struct M763_EFFSUB_s M763_EFFSUB;

typedef struct M763_EFFSUBA_s {
    M763_EFFSUB *sub; // 0x0
    s32 time; // 0x4
    s32 wait; // 0x8
    s32 dur; // 0xC
    s32 unk10; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s16 mdlId; // 0x20
    u8 unk22[0x2];
    HuVecF pos; // 0x24
    float unk30; // 0x30
    s16 cnt[20]; // 0x34
    float ang[20]; // 0x5C
    s32 seNo; // 0xAC
} M763_EFFSUBA; // size 0xB0

typedef struct M763_EFFSUBB_s {
    M763_EFFSUB *sub; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s32 active; // 0xC
    s16 mdlId10; // 0x10
    s16 mdlId12; // 0x12
    s16 idx; // 0x14
    u8 unk16[0x2];
    HuVecF pos; // 0x18
    HuVecF rot; // 0x24
} M763_EFFSUBB; // size 0x30

struct M763_EFFSUB_s {
    M763_EFFECT *effect; // 0x0
    u8 unk4[0x4];
    s32 time; // 0x8
    s16 mdlIdC; // 0xC
    u8 unkE[0x2];
    s16 mdlId10; // 0x10
    s16 mdlId12; // 0x12
    s16 mdlId14; // 0x14
    u8 unk16[0x2];
    float unk18; // 0x18
    float unk1C; // 0x1C
    float unk20; // 0x20
    HuVecF pos; // 0x24
    float vel; // 0x30
    float ofs; // 0x34
    s32 unk38; // 0x38
    s32 unk3C; // 0x3C
    ANIMDATA *anim; // 0x40
    M763_EFFSUBA a[3]; // 0x44
    M763_EFFSUBB b[9]; // 0x254
    s32 timer; // 0x404
    s16 count; // 0x408
    s16 count2; // 0x40A
    s16 lightId; // 0x40C
    u8 unk40E[0x2];
    float unk410; // 0x410
    s32 unk414; // 0x414
    s32 seNo; // 0x418
}; // M763_EFFSUB size 0x41C

struct M763_EFFECT_s {
    M763_WORK *work; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
    s32 unk8; // 0x8
    s16 unkC; // 0xC
    u8 unkE[0x2];
    float unk10; // 0x10
    s16 unk14; // 0x14
    u8 unk16[0x2];
    float unk18; // 0x18
    s16 mdlId1C[16]; // 0x1C
    s16 mdlIdA[16]; // 0x3C
    M763_EFFOBJA objA[6]; // 0x5C
    M763_EFFOBJB objB[5]; // 0x134
    M763_EFFSUB sub; // 0x1FC
    s32 seNo[3]; // 0x618
}; // M763_EFFECT size 0x624

struct M763_STAGE_s {
    M763_WORK *work; // 0x0
    s16 mdlId4; // 0x4
    s16 mdlId6[16]; // 0x6
    s16 mdlId26[8]; // 0x26
    s16 mdlId36; // 0x36
    s16 motId[7]; // 0x38
    s16 mdlId46[3]; // 0x46
    s16 mdlId4C; // 0x4C
    s16 mdlId4E; // 0x4E
    float unk50; // 0x50
    float unk54; // 0x54
}; // M763_STAGE size 0x58

struct M763_CAMERA_s {
    M763_WORK *work; // 0x0
    s32 cameraBit; // 0x4
    s16 unk8; // 0x8
    u8 unkA[0x2];
    HuVecF unkC; // 0xC
    HuVecF unk18; // 0x18
    HuVecF unk24; // 0x24
    HuVecF unk30; // 0x30
    HuVecF unk3C; // 0x3C
    HuVecF unk48; // 0x48
    HuVecF unk54; // 0x54
    HuVecF unk60; // 0x60
    HuVecF unk6C; // 0x6C
    float unk78; // 0x78
    float unk7C; // 0x7C
    float unk80; // 0x80
    s32 unk84; // 0x84
    s32 unk88; // 0x88
    u16 unk8C; // 0x8C
    u8 unk8E[0x2];
    s32 unk90; // 0x90
    float unk94; // 0x94
    float unk98; // 0x98
    float unk9C; // 0x9C
    float unkA0; // 0xA0
}; // M763_CAMERA size 0xA4

struct M763_WORK_s {
    OMOBJMAN *objman; // 0x0
    u8 unk4[0x4];
    s16 mode; // 0x8
    u8 unkA[0x2];
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    s32 mesId; // 0x18
    s32 bgmNo; // 0x1C
    s32 seNo; // 0x20
    s16 lightId; // 0x24
    u8 unk26[0x2];
    M763_PLAYER player[4]; // 0x28
    M763_EFFECT effect; // 0x368
    M763_STAGE stage; // 0x98C
    M763_CAMERA camera; // 0x9E4
    s32 unkA88; // 0xA88
    s16 colList[0x1D]; // 0xA8C
    s16 colNum; // 0xAC6
    s32 unkAC8; // 0xAC8
    ANIMDATA *sprAnim; // 0xACC
    s16 sprGrpId; // 0xAD0
    u8 unkAD2[0x2];
}; // M763_WORK size 0xAD4

void fn_1_F6A4(M763_WORK *work);
s32 fn_1_FB8C(M763_WORK *work);
void fn_1_10734(M763_WORK *work);
s32 fn_1_10830(M763_WORK *work);

void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_180(s16 mode, s16 frameNo);
void fn_1_1E0(s16 mode, s16 frameNo);
void fn_1_24C(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_390(s16 mode, s16 frameNo);
void fn_1_3EC(s16 mode, s16 frameNo);
void fn_1_4AC(s16 mode, s16 frameNo);
void fn_1_500(s16 mode, s16 frameNo);
void fn_1_5A4(s16 mode, s16 frameNo);
s32 fn_1_5EC(int seNo);
void fn_1_614(int seNo);
void fn_1_63C(int seNo, s32 speed);
void fn_1_66C(int seNo, s16 pan);
void fn_1_69C(int seNo, s16 vol);
void fn_1_6CC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_724(s16 streamId);
void fn_1_74C(s32 streamNo, s32 speed);
void fn_1_77C(void);
s32 fn_1_79C(s16 streamId);
s32 fn_1_7C4(s16 streamId);
s32 fn_1_7EC(s16 streamId, s16 chanNo);
void fn_1_81C(int seNo, HuVecF *pos, s32 vol, s32 pan);
void fn_1_1BF8(M763_EFFECT *effect, M763_WORK *work);
void fn_1_2250(M763_EFFECT *effect);
s32 fn_1_2314(M763_EFFECT *effect);
void fn_1_B630(M763_EFFSUB *sub, M763_EFFECT *effect);
void fn_1_BA5C(M763_EFFSUB *sub);
void fn_1_BB0C(M763_EFFSUB *sub);
void fn_1_AC40(M763_STAGE *stage, M763_WORK *work);
void fn_1_B458(M763_STAGE *stage);
void fn_1_B53C(M763_STAGE *stage);
void fn_1_10CA8(M763_WORK *work);

void fn_1_9C4(M763_WORK *work, OMOBJMAN *objman);
void fn_1_DA8(M763_WORK *work);
s32 fn_1_E58(M763_WORK *work, s32 arg1);
void fn_1_11CC(M763_WORK *work, s16 mdlId, float range);
void fn_1_1270(M763_WORK *work);
void fn_1_15D4(M763_WORK *work, s32 flag);
Quaternion fn_1_1888(Vec *a, Vec *b);
void fn_1_97A8(M763_CAMERA *camera, M763_WORK *work);
void fn_1_98FC(M763_CAMERA *camera, s32 cameraBit);
void fn_1_99CC(M763_CAMERA *camera);
void fn_1_99FC(M763_CAMERA *camera);
void fn_1_9D3C(M763_CAMERA *camera);
void fn_1_9EC8(M763_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_9EF4(M763_CAMERA *camera);
s32 fn_1_10880(M763_WORK *work);
s32 fn_1_10A94(M763_WORK *work);
void fn_1_11548(void);
void fn_1_11598(void);
void fn_1_1162C(s16 cameraBit, HuVecF *pos, s32 type);
s16 fn_1_11CC4(s16 cameraBit, float x, float y, float z, float scale, M763_EFFWORK *param);
void fn_1_11F6C(void);
void fn_1_121D8(void);
void fn_1_12400(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_4C54(M763_PAD *pad);
void fn_1_2B74(M763_PLAYER *player, s32 no, M763_WORK *work);
void fn_1_2F14(M763_PLAYER *player);
s32 fn_1_2F5C(M763_PLAYER *player);
s32 fn_1_3AB0(M763_PLAYER *player);
s32 fn_1_3D24(M763_PLAYER *player);
s32 fn_1_4510(M763_PLAYER *player);
s32 fn_1_4644(M763_PLAYER *player);
void fn_1_48E0(M763_PLAYER *player, s32 spawn, s16 motNo);
void fn_1_49FC(M763_PLAYER *player, float angle, s32 knockback);
void fn_1_4A6C(MGACTOR *actor, int param);
void fn_1_4B34(M763_PAD *pad, M763_PLAYER *player);
void fn_1_4C24(M763_PAD *pad);
void fn_1_E3AC(M763_EFFOBJB *obj, M763_EFFECT *effect);
void fn_1_E5C0(M763_EFFOBJB *obj);
void fn_1_E608(M763_EFFOBJB *obj);
M763_EFFOBJB *fn_1_E9CC(HuVecF *pos);
M763_EFFSUBB *fn_1_E250(HuVecF *pos);
void fn_1_EAB8(M763_EFFOBJA *obj, s16 type, M763_EFFECT *effect);
void fn_1_ED68(M763_EFFOBJA *obj);
void fn_1_EDDC(M763_EFFOBJA *obj);
void fn_1_F284(M763_EFFOBJA *obj, M763_PLAYER *player);
M763_EFFOBJA *fn_1_F3FC(HuVecF *pos, HuVecF *out);
#endif
