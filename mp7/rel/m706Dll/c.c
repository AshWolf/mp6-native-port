#include "REL/nomath.h"
#include "REL/m706Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "game/frand.h"
#include "humath.h"

typedef struct M706MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M706_MOTTBL;

/* main.c */
s32 fn_1_1AF0(s32 no);
u32 fn_1_1B5C(s32 no);
u32 fn_1_1DA0(u32 bits, HuVecF *pos, HuVecF *size, float a, float b, float c);
void fn_1_1FA4(s32 no, HuVecF *pos);
s32 fn_1_2080(s32 playerNo);
s32 fn_1_2098(s32 no);
void fn_1_2154(s32 playerNo, s32 no, s32 charNo);
void fn_1_2184(s32 playerNo);
s32 fn_1_21A4(void);

/* e.c */
s32 fn_1_4E84(HuVecF *pos);
void fn_1_5FBC(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
s32 fn_1_615C(s32 dataNum);
float fn_1_6374(float a, float b, float t);
float fn_1_6490(float a, float b);
void fn_1_6848(HuVecF *a, HuVecF *b, float t, HuVecF *out);

/* d.c */
void fn_1_D41C(float z, float dist, HuVecF *out);

/* g.c */
void fn_1_F4AC(HuVecF *pos, HuVecF *vel);
void fn_1_F920(s32 no, HuVecF *pos, float angle, float alpha);
s32 fn_1_11C64(M706_COL *col);

void fn_1_7F40(OMOBJMAN *objman);
void fn_1_803C(void);
void fn_1_8060(OMOBJ *obj);
void fn_1_80B0(OMOBJ *obj);
void fn_1_8144(M706_PLAYER *player);
void fn_1_8148(M706_PLAYER *player);
void fn_1_8234(OMOBJ *obj);
void fn_1_87F8(OMOBJ *obj);
s32 fn_1_89B4(M706_PLAYER *player);
s32 fn_1_8A6C(M706_PLAYER *player);
s32 fn_1_8E8C(M706_PLAYER *player);
s32 fn_1_9074(M706_PLAYER *player);
void fn_1_918C(OMOBJ *obj);
void fn_1_93D4(OMOBJ *obj, s32 seNo);
void fn_1_9448(OMOBJ *obj);
void fn_1_95E8(M706_PLAYER *player);
void fn_1_9604(M706_PLAYER *player, s32 motNo, float speed);
void fn_1_9610(M706_PLAYER *player, s32 motNo, float speed);
void fn_1_965C(OMOBJ *obj);
void fn_1_96C4(OMOBJ *obj, s32 motNo);
s32 fn_1_9868(OMOBJ *obj);
void fn_1_98F4(M706_PLAYER *player);
void fn_1_9E10(M706_PLAYER *player);
s32 fn_1_9FC4(M706_COL *col, M706_COL *other);
void fn_1_A0CC(M706_PLAYER *player);
void fn_1_A118(M706_PLAYER *player);
void fn_1_A618(M706_PLAYER *player);
void fn_1_A64C(M706_PLAYER *player, s32 mdlId);
void fn_1_A7BC(M706_PLAYER *player);
M706_PLAYER *fn_1_ABA4(s32 no, M706_PLAYER *self, HuVecF *pos, float dir, float range, float maxDist, s32 nearest);
s32 fn_1_AEFC(u32 no);

extern OMOBJ *lbl_1_bss_3C4;
extern OMOBJ *lbl_1_bss_3B4[4];
extern M706_PLAYER *lbl_1_bss_364[20];
extern s32 lbl_1_bss_360;

u32 lbl_1_data_1A0[9] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xAA005E), MP7_DATANUM(0xAA005F), MP7_DATANUM(0xAA0060), MP7_DATANUM(0xAA0061), MP7_DATANUM(0xAA0084), MP7_DATANUM(0xAA0085), MP7_DATANUM(0xB00006), MP7_DATANUM(0xB00007) };
M706_MOTTBL lbl_1_data_1C4[9] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0x40000001 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0 },
    { 8, 0.2f, 0 },
};
HuVecF lbl_1_data_230[4] = {
    { -1050.0f, 400.0f, 3100.0f },
    { -350.0f, 400.0f, 3100.0f },
    { 350.0f, 400.0f, 3100.0f },
    { 1050.0f, 400.0f, 3100.0f },
};
float lbl_1_data_260[4] = { 180.0f, 180.0f, 180.0f, 180.0f };
HuVecF lbl_1_data_270[4] = {
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
};
float lbl_1_data_2A0[7] = { 0.0f };
M706_PLAYERPARAM lbl_1_data_2BC = { 50.0f, 200.0f, 25.0f, 33.333332f, 16.666666f, -1.3333334f, 25.0f, 60.0f, 0, { 7, 8, 1, 2, 3, 4, 5, 6, 6 }, 0 };
M706_CHARPARAM lbl_1_data_308[1] = { { -1, 0 } };
s32 lbl_1_data_310[4] = { MP7_DATANUM(0x550014), MP7_DATANUM(0x550015), MP7_DATANUM(0x550016), MP7_DATANUM(0x550017) };
s32 lbl_1_data_320[4] = { 0x50E, 0x50F, 0x510, 0x511 };
s32 lbl_1_data_330[4] = { 0x50A, 0x50B, 0x50C, 0x50D };
float lbl_1_data_340[4][3] = {
    { 0.3f, 0.1f, 0.1f },
    { 0.5f, 0.3f, 0.3f },
    { 0.7f, 0.6f, 0.6f },
    { 1.0f, 0.95f, 1.0f },
};
M706_MOTDATA lbl_1_data_370[8] = {
    { -1, 0.2f, 0x40000001 },
    { MP7_DATANUM(0x55001E), 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};

void fn_1_7F40(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_3C4 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_80B0);
    fn_1_8060(lbl_1_bss_3C4);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_3B4[i] = omAddObjEx(objman, 10, 1, 9, 0, fn_1_8234);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_2154(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_803C(void)
{
    CharModelKill(-1);
}

void fn_1_8060(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_364[i] = NULL;
    }
    lbl_1_bss_360 = 0;
}

void fn_1_80B0(OMOBJ *obj)
{
    s32 i;
    M706_PLAYER *player;
    if (lbl_1_bss_360 == 0) {
        lbl_1_bss_360 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_364[i];
        if (player != NULL) {
            fn_1_8144(player);
            fn_1_A0CC(player);
        }
    }
}

void fn_1_8144(M706_PLAYER *player) { }

void fn_1_8148(M706_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_364[i] == NULL) {
            lbl_1_bss_364[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_230[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_260[idx];
            break;
        }
    }
}

static inline void M706PlayerPosInit(M706_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_364[i] == NULL) {
            lbl_1_bss_364[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_230[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_260[idx];
            break;
        }
    }
}

void fn_1_8234(OMOBJ *obj)
{
    M706_PLAYER *player;
    M706_COL *col;
    M706_PLAYERWORK *work;
    M706_PLAYERPARAM *param;
    M706_CHARPARAM *entry;
    s32 playerNo;
    u32 charNo;
    s32 i;
    s32 mdlId;
    char *hook;
    u32 idx;
    u32 no;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M706_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M706_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->side = idx & 1;
    player->fc = 1;
    player->camBit = 0xFFFF;
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 0x10);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    CharEffectLayerSet(4);
    for (i = 0; i < 9; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_1A0[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->subMdlId = fn_1_615C(lbl_1_data_310[playerNo]);
    Hu3DModelCameraSet(player->subMdlId, player->camBit);
    Hu3DModelLayerSet(player->subMdlId, 3);
    hook = CharModelItemHookGet(charNo, 0x10, 2);
    Hu3DModelHookSet(mdlId, hook, player->subMdlId);
    player->mdlId2 = fn_1_615C(MP7_DATANUM(0x550013));
    Hu3DModelCameraSet(player->mdlId2, 1);
    Hu3DModelLayerSet(player->mdlId2, 3);
    Hu3DModelAttrSet(player->mdlId2, 1);
    player->motNo = -1;
    fn_1_96C4(obj, 1);
    param = &player->param;
    *param = lbl_1_data_2BC;
    entry = lbl_1_data_308;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->charParam = entry->value;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = fn_1_1B5C(no) | 0x10 | 0x40 | 0x400;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_9448;
    col->u.actor.hook = (M706_COLHOOK)fn_1_9FC4;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 80.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 1.0f;
    fn_1_11C64(col);
    col = &player->subCol[0].col;
    col->flags = 1;
    col->mask = player->col.mask;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->owner = obj;
    col->u.actor.hook = (M706_COLHOOK)fn_1_9FC4;
    col->u.actor.pos = &player->subPos[0];
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = 75.0f;
    col->u.actor.weight = 1.0f;
    fn_1_11C64(col);
    col = &player->subCol[1].col;
    col->flags = 1;
    col->mask = player->col.mask;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->owner = obj;
    col->u.actor.hook = (M706_COLHOOK)fn_1_9FC4;
    col->u.actor.pos = &player->subPos[1];
    col->u.actor.vel = NULL;
    col->u.actor.radius = 75.0f;
    col->u.actor.weight = 1.0f;
    fn_1_11C64(col);
    M706PlayerPosInit(player);
    player->col.u.actor.oldPos = player->pos;
    player->subPos[0] = player->pos;
    player->subCol[0].col.u.actor.oldPos = player->pos;
    player->subPos[1] = player->pos;
    player->subCol[1].col.u.actor.oldPos = player->pos;
    work->mode = 0;
    work->unk3FC = 1;
    obj->objFunc = fn_1_87F8;
}

void fn_1_87F8(OMOBJ *obj)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    M706_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    player->col.u.actor.weight = 1.0f;
    fn_1_A618(player);
    fn_1_95E8(player);
    if (player->col.flags & 1) {
        fn_1_6848(&player->subPos[0], &player->subPos[1], 0.5f, &player->pos);
    }
    switch (work->mode) {
        case 0:
            if (fn_1_89B4(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_8A6C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_8E8C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_9074(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_965C(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    if (player->pos.y <= -400.0 + player->col.u.actor.radius) {
        player->pos.y = -400.0 + player->col.u.actor.radius;
    }
    fn_1_918C(obj);
}

s32 fn_1_89B4(M706_PLAYER *player)
{
    M706_PLAYERPARAM *param;
    s32 ret;
    param = &player->param;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->startPos = player->pos;
            fn_1_1FA4(player->no, &player->pos);
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_8A6C(M706_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M706_PLAYERWORK *work;
    M706_PLAYERPARAM *param;
    float stkX;
    float stkY;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                player->mode++;
                player->time = 0;
                break;
            }
            if (player->com) {
                fn_1_A118(player);
            }
            else if (player->fc) {
                work = (M706_PLAYERWORK *)player;
                if (fn_1_2080(work->playerNo) < 0) {
                    padNo = GwPlayerConf[work->playerNo].padNo;
                    stkX = HuPadStkX[padNo];
                    stkY = -HuPadStkY[padNo];
                    player->btn = HuPadBtn[padNo];
                    player->btnDown = HuPadBtnDown[padNo];
                    player->stickAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                    player->stickMag = 0.017857144f * sqrtf(stkX * stkX + stkY * stkY);
                    if (player->stickMag > 1.0f) {
                        player->stickMag = 1.0f;
                    }
                    player->stickAngle = fmodf(player->stickAngle + CRotM[0].y, 360.0);
                }
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 3:
            if (++player->time < 10) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_98F4(player);
    fn_1_9E10(player);
    return done;
}

s32 fn_1_8E8C(M706_PLAYER *player)
{
    M706_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M706_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            fn_1_98F4(player);
            fn_1_9E10(player);
            if (!fn_1_1AF0(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->motWait = 0;
            idx = player->idx;
            player->pos = lbl_1_data_270[idx];
            player->pos.y += player->col.u.actor.radius;
            if (fn_1_2080(player->no) >= 0) {
                player->pos.y += 150.0;
            }
            else {
                player->pos.y += 50.0;
            }
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_2A0[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->col.flags = 0;
            fn_1_9604(player, param->motIdle, 1.0f);
            if (player->fc) {
                work = (M706_PLAYERWORK *)player;
                fn_1_2184(work->playerNo);
            }
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_21A4()) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

s32 fn_1_9074(M706_PLAYER *player)
{
    M706_PLAYERPARAM *param;
    M706_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_2098(player->no) > 0) {
                fn_1_9604(player, param->mot[0], 1.0f);
            }
            else {
                fn_1_9604(player, param->mot[1], 1.0f);
            }
            if (player->fc) {
                work = (M706_PLAYERWORK *)player;
                work->unk3FC = 0;
                CharModelVoiceVolSet(work->charNo, 127);
            }
            player->mode++;
            player->time = 0;
            break;
        case 1:
            if (++player->time < 90) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

void fn_1_918C(OMOBJ *obj)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    s32 mdlId;
    float angle;
    float dist;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk3F8++;
    if ((player->motAttr & 0x40000001) && CharMotionShiftIDGet(work->charNo) < 0) {
        CharModelAttrSet(work->charNo, 0x40000001);
        player->motAttr = 0;
    }
    if (player->motWait && fn_1_9868(obj)) {
        player->motWait = 0;
    }
    fn_1_A7BC(player);
    CharModelVoicePanSet(work->charNo, fn_1_4E84(&player->pos));
    angle = player->rot.y;
    dist = 80.0f;
    player->subCol[0].col.flags = player->col.flags;
    player->subCol[0].col.u.actor.oldPos = player->pos;
    player->subPos[0].x = player->pos.x + dist * sin((M_PI * angle) / 180.0);
    player->subPos[0].y = player->pos.y;
    player->subPos[0].z = player->pos.z + dist * cos((M_PI * angle) / 180.0);
    player->subCol[1].col.flags = player->col.flags;
    player->subCol[1].col.u.actor.oldPos = player->pos;
    player->subPos[1].x = player->pos.x - dist * sin((M_PI * angle) / 180.0);
    player->subPos[1].y = player->pos.y;
    player->subPos[1].z = player->pos.z - dist * cos((M_PI * angle) / 180.0);
}

void fn_1_93D4(OMOBJ *obj, s32 seNo)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_4E84(&player->pos));
    fn_1_5FBC(seNo, id, &player->pos, 1, 0);
}

void fn_1_9448(OMOBJ *obj)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    s32 mdlId;
    u32 camBit;
    HuVecF pos;
    float minZ;
    float y;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_A64C(player, mdlId);
    camBit = fn_1_1DA0(player->camBit, &player->pos, NULL, 250.0f, 150.0f, 300.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    pos = player->pos;
    pos.x = lbl_1_data_230[player->idx].x;
    minZ = -40010.0f;
    if (pos.z < minZ) {
        pos.z = minZ;
    }
    fn_1_1FA4(player->no, &pos);
    fn_1_F920(player->no, &player->pos, 180.0f, 1.0f);
    if (fn_1_1AF0(3)) {
        Hu3DModelShadowSet(mdlId);
        if (fn_1_2080(player->no) >= 0) {
            y = player->pos.y - player->col.u.actor.radius - 150.0;
            Hu3DModelPosSet(player->mdlId2, player->pos.x, y, player->pos.z);
            Hu3DModelAttrReset(player->mdlId2, 1);
        }
    }
}

void fn_1_95E8(M706_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_9604(M706_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_9610(M706_PLAYER *player, s32 motNo, float speed)
{
    if (speed < 0.8) {
        speed = 0.8f;
    }
    if (speed > 2.0) {
        speed = 2.0f;
    }
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_965C(OMOBJ *obj)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_96C4(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_96C4(OMOBJ *obj, s32 motNo)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    s32 motId;
    s32 mdlId;
    float shift;
    u32 attr;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 9) {
        if (player->motNo < 0 || fn_1_1AF0(4)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_1C4[motNo].shift;
            CharModelAttrSet(work->charNo, 0x40000002);
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_1C4[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
            return;
        }
        attr = lbl_1_data_1C4[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_9868(OMOBJ *obj)
{
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motNo == -1) {
        return 1;
    }
    if (CharMotionEndCheck(work->charNo) && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

static inline void M706MotionReq(M706_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

static inline float M706Absf0(float x)
{
    return (float)fabs(x);
}

static inline double M706Absd(double x)
{
    return fabs(x);
}

void fn_1_98F4(M706_PLAYER *player)
{
    M706_PLAYERPARAM *param;
    float speed;
    float tz;
    float rotMax;
    float tiltMax;
    float mag;
    s32 wait;
    float oldRotY;
    float s;
    float f;
    M706_PLAYERWORK *work;
    param = &player->param;
    rotMax = 30.0f;
    tiltMax = 20.0f;
    mag = player->stickMag;
    speed = param->unkC;
    if (player->pos.z < -50000.0) {
        speed = 0.0f;
    }
    wait = player->motWait;
    oldRotY = player->rot.y;
    s = mag * sin((M_PI * player->stickAngle) / 180.0);
    player->rot.z = fn_1_6374(player->rot.z, s * -tiltMax, 0.15f);
    player->rot.y = fn_1_6374(player->rot.y, 180.0 + s * -rotMax, 0.15f);
    if (M706Absf0(fn_1_6490(oldRotY, player->rot.y)) >= 2.5) {
        if (++player->unk388 > 2) {
            if (player->fc) {
                work = (M706_PLAYERWORK *)player;
                HuAudFXPlay(lbl_1_data_320[work->playerNo]);
            }
            player->unk388 = -2;
        }
    }
    else {
        player->unk388 = 0;
    }
    f = 1.35 * speed;
    s = f * sin((M_PI * player->rot.y) / 180.0);
    f = 0.05f;
    player->vel.x += f * (s - player->vel.x);
    f = 0.98f;
    player->vel.x *= f;
    tz = -speed;
    tz *= 1.0 - 1.2 * M706Absd(sin((M_PI * player->rot.y) / 180.0));
    player->vel.z += 0.05 * (tz - player->vel.z);
    if (player->unk390 > 0) {
        player->vel.x *= 0.9;
        player->vel.z *= 0.9;
        if (player->unk360) {
            player->motWait = 1;
            M706MotionReq(player, param->mot[8], 1.0f);
        }
    }
    else if (player->unk38C > 0) {
        player->vel.x *= 0.96;
        player->vel.z *= 0.96;
        if (player->unk35C) {
            player->motWait = 1;
            M706MotionReq(player, param->mot[7], 1.0f);
        }
    }
    else if (!wait) {
        if (!(player->motAttr & 0x40000001)) {
            f = VECMag(&player->vel);
            if (f < 3.3333333333333335) {
                M706MotionReq(player, param->mot[2], 1.0f);
            }
            else if (f < 26.666666666666668) {
                M706MotionReq(player, param->mot[3], 1.0f);
            }
            else {
                M706MotionReq(player, param->mot[6], 1.0f);
            }
        }
        player->motWait = 0;
    }
    player->unk360 = 0;
    player->unk35C = 0;
}

static inline void M706Vibrate(M706_PLAYER *player, s32 time)
{
    M706_PLAYERWORK *work;
    if (player->fc) {
        work = (M706_PLAYERWORK *)player;
        omVibrate(work->playerNo, time, 4, 4);
    }
}

void fn_1_9E10(M706_PLAYER *player)
{
    M706_PLAYERPARAM *param;
    param = &player->param;
    if (player->unk358) {
        if (player->motNo == param->mot[5]) {
            if (!player->motWait) {
                player->unk358 = 0;
            }
        }
        else {
            player->unk358 = 0;
        }
    }
    if (!player->unk354) {
        if (player->col.flags & 1) {
            if (player->col.u.actor.ground == NULL) {
                if (player->col.u.actor.oldGround != NULL) {
                    player->unk354 = 1;
                    player->vel.y = param->unk10;
                    player->motWait = 1;
                    M706MotionReq(player, param->mot[4], 1.0f);
                    M706Vibrate(player, 12);
                }
            }
            else {
                player->vel.y = -1.0896277f;
            }
        }
    }
    else if (player->col.u.actor.ground == NULL) {
        player->vel.y -= 1.0896277777777779;
    }
    else {
        player->unk354 = 0;
        player->vel.y = -1.0896277f;
        player->unk358 = 1;
        player->motWait = 1;
        M706MotionReq(player, param->mot[5], 1.0f);
        M706Vibrate(player, 20);
    }
}

s32 fn_1_9FC4(M706_COL *col, M706_COL *other)
{
    OMOBJ *obj;
    M706_PLAYERWORK *work;
    M706_PLAYER *player;
    s32 hit;
    s32 unused;
    HuVecF *pos;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    hit = 0;
    unused = 0;
    if (player->unk394 == 0) {
        if (other->type == 11 && other->id == 4) {
            pos = &other->u.actor.oldVel;
            hit = 1;
        }
        if (other->type == 10) {
            pos = (HuVecF *)&other->u;
            hit = 1;
        }
        if (hit) {
            if (player->fc) {
                omVibrate(work->playerNo, 12, 4, 4);
                HuAudFXPlay(lbl_1_data_330[work->playerNo]);
            }
            player->unk394 = 30;
            player->unk38C = 12;
            player->unk35C = 1;
            if (player->unk394 < 5) {
                player->unk394++;
            }
        }
    }
    return 1;
}

void fn_1_A0CC(M706_PLAYER *player)
{
    if (player->unk394 > 0) {
        player->unk394--;
    }
    if (player->unk38C > 0) {
        player->unk38C--;
    }
    if (player->unk390 > 0) {
        player->unk390--;
    }
}

void fn_1_A118(M706_PLAYER *player)
{
    float *comTbl;
    float *tblP;
    s32 i;
    s32 num;
    float ang;
    float dx;
    float z;
    float x0;
    float zofs;
    float dz1;
    float dz2;
    HuVecF a;
    HuVecF b;
    float tbl[8][3] = {
        { -10500.0f, -12000.0f, 100.0f },
        { -20500.0f, -20700.0f, -10.0f },
        { -21000.0f, -21200.0f, 100.0f },
        { -23400.0f, -24000.0f, -50.0f },
        { -31000.0f, -32000.0f, -120.0f },
        { -34800.0f, -35300.0f, 170.0f },
        { -37400.0f, -37600.0f, -200.0f },
        { -38200.0f, -38400.0f, 200.0f },
    };
    comTbl = lbl_1_data_340[player->comDif];
    x0 = lbl_1_data_230[player->idx].x;
    zofs = 300.0 - 100.0 * (-player->vel.z / 12.5);
    fn_1_D41C(player->pos.z + zofs, 200.0 + 1000.0 * comTbl[0], &a);
    fn_1_D41C(a.z - 100.0, 1000.0 + 200.0 * (1.0 - comTbl[2]), &b);
    if (player->comDif >= 3 && player->unk390 == 0 && player->unk38C == 0) {
        tblP = tbl[0];
        num = 8;
        z = player->pos.z;
        for (i = 0; i < num; i++, tblP += 3) {
            if (z < tblP[0] && z > tblP[1]) {
                a.x = b.x = tblP[2];
                a.z = z - 700.0;
                b.z = z - 1400.0;
                break;
            }
        }
    }
    dx = -a.x + x0 - player->pos.x;
    dz1 = a.z - player->pos.z;
    dz2 = b.z - player->pos.z;
    player->comAngle = fmodf(player->comAngle + 20.0 * ((1.0 / 65536.0) * (float)(s32)(frand() & 0xFFFF)), 360.0);
    if (player->comDif < 3 || player->pos.z > -30000.0f) {
        dx += 30.0 * (1.0 - comTbl[1]) * sin((M_PI * player->comAngle) / 180.0);
    }
    if (fabs(dz1) < 500.0 + 1000.0 * comTbl[0]) {
        ang = 50.0 * (fabs(dx) / 100.0);
        if (fabs(dz2) < 1000.0) {
            ang *= 1.5;
        }
        if (ang < 3.0) {
            ang = 3.0f;
        }
        if (ang > 90.0) {
            ang = 90.0f;
        }
        if (dx > 0.0) {
            player->stickAngle = 180.0 - ang;
        }
        else {
            player->stickAngle = 180.0 + ang;
        }
        player->stickMag = 1.0f;
    }
}

void fn_1_A618(M706_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_A64C(M706_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    if (!fn_1_1AF0(3)) {
        if (player->pos.y < -400.0) {
            player->pos.y = -400.0f;
        }
        y = 30.0 + (player->pos.y - player->col.u.actor.radius);
    }
    else {
        Hu3DModelAttrSet(player->subMdlId, 1);
        y = player->pos.y - player->col.u.actor.radius;
    }
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    player->motTime++;
}

void fn_1_A7BC(M706_PLAYER *player)
{
    float vx;
    float vz;
    float dist;
    float step;
    float angle;
    float r;
    float spd;
    HuVecF pos;
    HuVecF vel;
    vx = player->vel.x;
    vz = player->vel.z;
    dist = sqrtf(vx * vx + vz * vz);
    step = 200.0f;
    if ((player->unk398 += dist) >= step) {
        angle = player->rot.y;
        r = 50.0f;
        spd = 8.333333f;
        if ((player->unk398 -= dist) >= step) {
            player->unk398 = step;
        }
        pos.x = player->pos.x - r * sin((M_PI * angle) / 180.0);
        pos.y = 10.0 + (player->pos.y - player->col.u.actor.radius);
        pos.z = player->pos.z - r * cos((M_PI * angle) / 180.0);
        angle += 80.0 * ((1.0 / 32768.0) * (float)(s32)((frand() & 0xFFFF) - 0x8000));
        vel.x = spd * -sin((M_PI * angle) / 180.0);
        vel.y = 3.3333333333333335 + 3.3333333333333335 * ((1.0 / 65536.0) * (float)(s32)(frand() & 0xFFFF));
        vel.z = spd * -cos((M_PI * angle) / 180.0);
        fn_1_F4AC(&pos, &vel);
    }
}

M706_PLAYER *fn_1_ABA4(s32 no, M706_PLAYER *self, HuVecF *pos, float dir, float range, float maxDist, s32 nearest)
{
    M706_PLAYER *nearPlayer;
    M706_PLAYER *farPlayer;
    float nearDist;
    float farDist;
    s32 i;
    M706_PLAYER *player;
    float dx;
    float dz;
    float dist;
    nearPlayer = NULL;
    farPlayer = NULL;
    nearDist = 100000.0f;
    farDist = 0.0f;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_364[i];
        if (player == NULL || player == self) {
            continue;
        }
        if (no != -1 && player->no != no) {
            continue;
        }
        dx = player->pos.x - pos->x;
        dz = player->pos.z - pos->z;
        if (range < 180.0) {
            dist = 180.0 * (atan2(dx, dz) / M_PI);
            dist = fmodf(dist - dir, 360.0);
            if (dist < 0.0f) {
                dist += 360.0f;
            }
            if (dist > range && dist < 360.0f - range) {
                continue;
            }
        }
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > maxDist) {
            continue;
        }
        if (dist < nearDist) {
            nearDist = dist;
            nearPlayer = player;
        }
        if (dist > farDist) {
            farDist = dist;
            farPlayer = player;
        }
    }
    if (nearest) {
        return nearPlayer;
    }
    else {
        return farPlayer;
    }
}

s32 fn_1_AEFC(u32 no)
{
    M706_PLAYER *player;
    s32 i;
    OMOBJ *obj;
    M706_PLAYERWORK *work;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_3B4[i];
        work = obj->data;
        player = &work->player;
        if (player->no == no && !player->com) {
            return 1;
        }
    }
    return 0;
}
