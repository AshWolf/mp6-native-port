/* Starlit MP4 layer PRIVATE SHADOW of build/patched_include/game/object.h with MP4 field-name aliases (porting/gen_mp4compat.py). Used only by porting/smoke_compile_mp4.py. */
/* MP6 native port: build-generated shadow copy of this header with a content fix applied (see tools/build.py's HEADER_CONTENT_PATCHES for why): omPadErrChk: expose the cross-TU controller-status helper with its exact host ABI. Regenerated from the real external_refs/repos/marioparty6/include/game/object.h on every build -- do not hand-edit. */
#ifndef _GAME_OBJECT_H
#define _GAME_OBJECT_H

#include "dolphin.h"
#include "game/process.h"
#include "game/hu3d.h"
#include "game/omovl.h"

#define OM_STAT_DELETED (1 << 0)
#define OM_STAT_DISABLED (1 << 1)
#define OM_STAT_ACTIVE (1 << 2)
#define OM_STAT_PAUSED (1 << 4)
#define OM_STAT_NOPAUSE (1 << 5)
#define OM_STAT_40 (1 << 6)

#define OM_STAT_SPRPAUSE (1 << 7)
#define OM_STAT_MODELPAUSE (1 << 8)

#define OM_GRP_NONE -1

typedef HUPROCESS OMOBJMAN;
typedef struct omObj_s OMOBJ;
typedef void (*OMOBJ_FUNC)(OMOBJ *obj);

#define OM_GRP_MAX 10
#define OM_OBJ_NONE -1

typedef struct omObjGrp_s {
    u16 memberNo;
    u16 objMax;
    u16 objNum;
    u16 *memberNext;
    OMOBJ **memberList;
} OMOBJGRP;

typedef struct omObjWork_s {
    s16 objMax;
    s16 objIdx;
    s16 objNext;
    s16 objLast;
    s16 objFirst;
    OMOBJ *objData;
    OMOBJGRP *grpData;
} OMOBJWORK;

struct omObj_s {
    u16 stat;
    union { s16 objNext; s16 next_idx_alloc; }; /* MP4 alias */
    s16 prio;
    s16 prev;
    s16 next;
    union { s16 nextNo; s16 next_idx; }; /* MP4 alias */
    union { s16 grpNo; s16 group; }; /* MP4 alias */
    union { u16 memberNo; u16 group_idx; }; /* MP4 alias */
    union { u32 mode; u32 unk10; }; /* MP4 alias */
    union { OMOBJ_FUNC objFunc; OMOBJ_FUNC func; }; /* MP4 alias */
    Vec trans;
    Vec rot;
    Vec scale;
    u16 mdlcnt;
    union { HU3D_MODELID *mdlId; HU3D_MODELID *model; }; /* MP4 alias */
    u16 mtncnt;
    union { HU3D_MOTIONID *mtnId; HU3D_MOTIONID *motion; }; /* MP4 alias */
    u32 work[4];
    void *data;
};

typedef struct omOvlHis_s {
    OMOVL ovl;
    s32 evtno;
    s32 stat;
} OMOVLHIS;

typedef struct ovlTbl_s {
    char *name;
    s32 entryNum;
} OVLTBL;

typedef struct omCameraView_s {
    HuVecF center;
    HuVecF rot;
    float zoom;
} OM_CAMERA_VIEW;

#define OM_OUTVIEW_PRIO 32730

#define omOvlCall(ovl, evtno, stat) omOvlCallEx(ovl, TRUE, evtno, stat)
#define omOvlGoto(ovl, evtno, stat) omOvlGotoEx(ovl, TRUE, evtno, stat)
#define omOvlReturn(hisOfs) omOvlReturnEx(hisOfs, TRUE)
#define omAddObj(objman, prio, mdlcnt, mtncnt, objFunc) omAddObjEx(objman, prio, mdlcnt, mtncnt, OM_GRP_NONE, objFunc)
#define omAddOutViewObj(objman) omAddObj(objman, OM_OUTVIEW_PRIO, 0, 0, omOutView)
#define omDelObj omDelObjEx
#define omMakeGroup omMakeGroupEx
#define omGetGroupMemberList omGetGroupMemberListEx

#define omObjGetWork(obj, type) ((type *)(&((obj)->work[0])))
#define omObjGetDataAs(obj, type) ((type *)((obj)->data))

#define OM_CAMERA_SINGLE 0x10000

#define OM_CAMERAMOVE_SIMPLE 0
#define OM_CAMERAMOVE_COS 1
#define OM_CAMERAMOVE_LINEAR 2
#define OM_CAMERAMOVE_COSSIN 2

void omOvlCallEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat);
void omOvlGotoEx(OMOVL ovl, s16 unlinkF, s32 evtno, s32 stat);
void omOvlReturnEx(s16 hisOfs, s16 unlinkF);
void omOvlKill(s16 unlinkF);
void omOvlHisChg(s32 hisOfs, OMOVL ovl, s32 evtno, s32 stat);
OMOVLHIS *omOvlHisGet(s32 hisOfs);
OMOBJMAN *omInitObjMan(s16 objMax, s32 objManPrio);
OMOBJ *omAddObjEx(OMOBJMAN *objMan, s16 prio, u16 mdlcnt, u16 mtncnt, s16 grpNo, OMOBJ_FUNC objFunc);
void omAddMember(OMOBJMAN *objMan, u16 grpNo, OMOBJ *obj);
void omDelObjEx(OMOBJMAN *objMan, OMOBJ *obj);
void omDelMember(OMOBJMAN *objMan, OMOBJ *obj);
void omMakeGroupEx(OMOBJMAN *objMan, u16 grpNo, u16 objMax);
OMOBJ **omGetGroupMemberListEx(OMOBJMAN *objMan, s16 grpNo);
void omSetStatBit(OMOBJ *obj, u16 bit);
void omResetStatBit(OMOBJ *obj, u16 bit);

void omSetTra(OMOBJ *obj, float x, float y, float z);
void omSetRot(OMOBJ *obj, float x, float y, float z);
void omSetSca(OMOBJ *obj, float x, float y, float z);

void omAllPause(BOOL pauseF);
char omPauseChk(void);
OMOVL omCurrentOvlGet(void);

void omOutView(OMOBJ *obj);
void omOutViewMulti(OMOBJ *obj);
void omDBGSystemKeyCheckSetup(OMOBJMAN *objman);
void omSystemKeyCheckSetup(OMOBJMAN *objman);
void omSystemKeyCheck(OMOBJ *obj);
void omSysPauseEnable(u8 flag);
void omSysPauseCtrl(s16 flag);
void omCameraViewInit(void);
void omCameraViewSetMulti(s16 cameraBit, OM_CAMERA_VIEW *cameraView);
void omCameraViewSet(OM_CAMERA_VIEW *cameraView);
s16 omCameraViewMoveMulti(u32 camera, OM_CAMERA_VIEW *cameraView, s32 time, s16 moveType);
s16 omCameraViewMove(OM_CAMERA_VIEW *cameraView, s32 time, s16 moveType);
s16 omCameraViewMoveSimpleMulti(u32 camera, OM_CAMERA_VIEW *cameraView, s32 time);
s16 omCameraViewMoveSimple(OM_CAMERA_VIEW *cameraView, s32 time);
BOOL omCameraViewCheck(u32 cameraBit);
s16 omPadErrChk(s16 padNo);

void omObjManPause(BOOL pauseF);

void omGameSysInit(OMOBJMAN *objman);
void omVibrate(s16 playerNo, s16 duration, s16 off, s16 on);

extern s16 omSysExitReq;
extern OMOBJ *omDBGSysKeyObj;
extern u8 omSysPauseEnableFlag;
extern OMOVL omprevovl;
extern OMOVL omcurovl;
extern s32 omcurdll;
extern s32 omovlhisidx;
extern s32 omovlevtno;
extern s32 omovlstat;
extern u8 omUPauseFlag;
extern s16 omdispinfo;
extern float CZoomM[HU3D_CAM_MAX];
extern HuVecF CenterM[HU3D_CAM_MAX];
extern HuVecF CRotM[HU3D_CAM_MAX];
extern float CZoom;
extern HuVecF Center;
extern HuVecF CRot;

void omMasterInit(s32 watchPrio, OVLTBL *ovlTbl, OMOVL ovlMax, OMOVL ovlInit);

#endif
