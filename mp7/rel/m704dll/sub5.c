#include "REL/m704dll.h"

/* The track: for each lane it reads the race table as the drum turns and puts the next
   pieces on it (gaps, blocks, lifts and walls), and it owns every piece in play. */

extern const M704_LANEPART lbl_1_rodata_1068[5];
extern const M704_LANEPART lbl_1_rodata_10F4[6];
extern const M704_LANEPART lbl_1_rodata_119C[6];
extern const M704_LANEPART lbl_1_rodata_1244[6];
extern const M704_LANEPART lbl_1_rodata_12EC[6];
extern const M704_LANEPART lbl_1_rodata_1394[3];
extern const M704_LANEPART lbl_1_rodata_13E8[3];
extern const M704_LANEPART lbl_1_rodata_143C[3];

extern void *lbl_1_data_5A8[4];

/* Sounds and flags of the lifts, one per player. */
const s32 lbl_1_rodata_1490[4] = { 0x502, 0x503, 0x502, 0x503 };
const s32 lbl_1_rodata_14A0[4] = { 0x504, 0x505, 0x504, 0x505 };
const s32 lbl_1_rodata_14B0[4] = { 0, 1, 0, 1 };

/* Each stretch of the race and its pieces. */
M704_LANETBL lbl_1_data_3F8[15] = {
    { lbl_1_rodata_1068, 5 },
    { lbl_1_rodata_10F4, 6 },
    { lbl_1_rodata_119C, 6 },
    { lbl_1_rodata_1244, 6 },
    { lbl_1_rodata_12EC, 6 },
    { lbl_1_rodata_1394, 3 },
    { lbl_1_rodata_13E8, 3 },
    { lbl_1_rodata_143C, 3 },
};
/* Whether each lift sound has played this frame. */
u8 lbl_1_data_470[2] = { 0, 0 };
u8 lbl_1_data_472[2] = { 0, 0 };
M704_PTMF lbl_1_data_474 = { 0, -1, fn_1_137F8 };

static inline void M704_TrackStateSet(M704_OBJ68 *this, M704_PTMF state)
{
    this->state = state;
}

static inline s16 M704_GameObjMdl(M704_GAME *game, s32 i)
{
    s16 mdl = game->base.obj->mdlId[i];
    return mdl;
}

/* The next free slot of a lane. */
static inline s16 M704_TrackSlotGet(M704_OBJ68 *this, s32 lane)
{
    s16 i = this->lane[lane].slotNext;

    while (this->lane[lane].part[i].part) {
        i++;
        i %= 16;
    }
    this->lane[lane].slotNext = i;
    return i;
}

static inline void M704_TrackSlotSet(M704_OBJ68 *this, s32 lane, s32 slot, s32 kind, M704_PART *part)
{
    if (lane >= 0 && lane < 4) {
    }
    else {
        return;
    }
    if (slot >= 0 && slot < 16) {
    }
    else {
        return;
    }
    this->lane[lane].part[slot].part = part;
    this->lane[lane].part[slot].kind = kind;
}

static inline void M704_TrackSlotClear(M704_OBJ68 *this, s32 lane, s32 slot)
{
    if (!(lane >= 0 && lane < 4)) {
        return;
    }
    if (!(slot >= 0 && slot < 16)) {
        return;
    }
    this->lane[lane].part[slot].part = NULL;
    this->lane[lane].part[slot].kind = 0;
}

M704_OBJ68 *fn_1_12B30(M704_OBJ68 *this)
{
    fn_1_4F8(&this->base, 0x6A, 0, 0);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_5A8;
    memset(this->part, 0, 0x1E30);
    fn_1_12C94(this);
    return this;
}

M704_OBJ68 *fn_1_12B94(M704_OBJ68 *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_5A8;
        fn_1_133E8(this);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 6; j++) {
                Hu3DLLightKill(this->lane[i].mdl[j], this->lane[i].lightId[j]);
                Hu3DModelKill(this->lane[i].mdl[j]);
                Hu3DModelKill(this->lane[i].liftMdl[j]);
            }
        }
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

/* Makes each lane's gap and lift models and numbers its blocks, then reads the whole race
   table. Every gap model shares the one light of the first. */
void fn_1_12C94(M704_OBJ68 *this)
{
    s16 mdl;
    HU3D_MODEL *model;
    s32 i;
    s32 k;
    s32 o;
    s32 j;
    s32 i2;
    s32 j2;
    s32 i3;
    s32 l;
    s16 lightId;
    s16 srcMdl;
    M704_GAME *game;
    M704_GAME *game2;
    s16 lightNo;
    s32 num[3] = { 4, 2, 6 };

    game = lbl_1_bss_0.game;
    srcMdl = M704_GameObjMdl(game, 20);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            mdl = Hu3DModelLink(srcMdl);
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelLayerSet(mdl, 3);
            Hu3DModelCameraSet(mdl, 1 << i);
            model = &Hu3DData[mdl];
            if (i == 0 && j == 0) {
                lightId = Hu3DLLightCreate(mdl, 2000.0f, 500.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0xC0, 0xC0, 0xC0);
                Hu3DLLightInfinitytSet(mdl, lightId);
                Hu3DLLightStaticSet(mdl, lightId, 1);
                this->lane[i].lightId[j] = lightId;
                lightNo = model->LLightId[lightId];
            }
            else {
                for (o = 0; o < 8; o++) {
                    if (model->LLightId[o] == -1) {
                        break;
                    }
                }
                if (o < 8) {
                    model->LLightId[o] = lightNo;
                    model->attr |= 0x1000;
                    this->lane[i].lightId[j] = o;
                }
            }
            this->lane[i].mdl[j] = mdl;
        }
    }
    game2 = lbl_1_bss_0.game;
    srcMdl = M704_GameObjMdl(game2, 21);
    for (i2 = 0; i2 < 4; i2++) {
        for (j2 = 0; j2 < 4; j2++) {
            mdl = Hu3DModelLink(srcMdl);
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelLayerSet(mdl, 3);
            Hu3DModelCameraSet(mdl, 1 << i2);
            this->lane[i2].liftNo[j2] = j2 + i2 * 4;
            this->lane[i2].liftMdl[j2] = mdl;
        }
    }
    for (i3 = 0; i3 < 4; i3++) {
        for (k = 0; k < 3; k++) {
            this->lane[i3].blockNum[k] = num[k];
            for (l = 0; l < num[k]; l++) {
                this->lane[i3].blockNo[k][l] = l + i3 * num[k];
            }
        }
    }
    fn_1_13070(this);
    M704_TrackStateSet(this, lbl_1_data_474);
}

void fn_1_13070(M704_OBJ68 *this)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        fn_1_130B8(this, i);
    }
}

/* Copies one stretch of the race table onto the end of the track. */
void fn_1_130B8(M704_OBJ68 *this, s32 lap)
{
    M704_LANEPART *dst;
    const M704_LANEPART *src;
    M704_LANETBL *tbl;
    s32 i;
    s32 j;
    s32 step;

    if (this->partNum >= 225) {
        return;
    }
    tbl = &lbl_1_data_3F8[lap];
    dst = &this->part[this->partNum];
    if (!tbl->part || tbl->num <= 0) {
        return;
    }
    for (i = 0; i < tbl->num; i++) {
        src = &tbl->part[i];
        dst->lap = lap;
        dst->kind = src->kind;
        dst->rot = src->rot;
        dst->flag = src->flag;
        dst->ofs.x = dst->ofs.y = dst->ofs.z = 0.0f;
        switch (src->kind) {
            case 0:
                break;
            case 1:
                dst->kind = 2;
                dst->ofs.x = 0.0f;
                dst->ofs.y = 0.0f;
                dst->ofs.z = 1040.0f;
                break;
            case 2:
                dst->ofs.x = 0.0f;
                dst->ofs.y = 0.0f;
                dst->ofs.z = -(800.0f + 480.0f * frandf());
                break;
            case 3:
                dst->ofs.x = 0.0f;
                dst->ofs.y = 0.0f;
                dst->ofs.z = -(800.0f + 480.0f * frandf());
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                step = fabs((s32)src->rot / 90);
                for (j = 0; j < 4; j++) {
                    fn_1_10050(lbl_1_bss_0.obj38[j], lap, step, 5, 1);
                }
                break;
        }
        this->partNum++;
        dst++;
    }
}

M704_PTMF lbl_1_data_49C = { 0, -1, fn_1_141A0 };
M704_PTMF lbl_1_data_4A8 = { 0, -1, fn_1_1435C };
M704_PTMF lbl_1_data_4B4 = { 0, -1, fn_1_14EB4 };
M704_PTMF lbl_1_data_4C0 = { 0, -1, fn_1_15CD8 };
M704_PTMF lbl_1_data_4CC = { 0, -1, fn_1_160A8 };
M704_PTMF lbl_1_data_4D8 = { 0, -1, fn_1_169F4 };
M704_PTMF lbl_1_data_4E4 = { 0, -1, fn_1_18014 };

s32 fn_1_1336C(M704_OBJ68 *this, s32 lane)
{
    s16 i = this->lane[lane].slotNext;

    while (this->lane[lane].part[i].part) {
        i++;
        i %= 16;
    }
    this->lane[lane].slotNext = i;
    return i;
}

/* Deletes every piece on the track. */
void fn_1_133E8(M704_OBJ68 *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            if (!this->lane[i].part[j].part) {
                continue;
            }
            switch (this->lane[i].part[j].kind) {
                case 2:
                    fn_1_144B8((M704_GAP *)this->lane[i].part[j].part, 1);
                    break;
                case 3:
                    fn_1_1533C((M704_BARRIER *)this->lane[i].part[j].part, 1);
                    break;
                case 4:
                    fn_1_16328((M704_LIFT *)this->lane[i].part[j].part, 1);
                    break;
                case 5:
                case 6:
                    fn_1_16E7C((M704_BLOCKS *)this->lane[i].part[j].part, 1);
                    break;
            }
            this->lane[i].part[j].part = NULL;
            this->lane[i].part[j].kind = 0;
        }
    }
}

void fn_1_1354C(M704_OBJ68 *this, s32 lane, s32 slot, s32 kind, M704_PART *part)
{
    M704_TrackSlotSet(this, lane, slot, kind, part);
}

void fn_1_135A4(M704_OBJ68 *this, s32 lane, s32 slot)
{
    M704_TrackSlotClear(this, lane, slot);
}

static inline s16 M704_LiftColNo(M704_LIFT *lift)
{
    s16 colNo = lift->colNo;
    return colNo;
}

/* The lift of a lane whose collision model is colMesh, if any. */
M704_LIFT *fn_1_13600(M704_OBJ68 *this, s32 lane, u16 colMesh)
{
    M704_PARTREF *ref;
    M704_LIFT *result;
    M704_LIFT *lift;
    s32 i;

    ref = this->lane[lane].part;
    result = NULL;
    for (i = 0; i < 16; i++, ref++) {
        if (ref->part && ref->kind == 4) {
            lift = (M704_LIFT *)ref->part;
            if (colMesh == M704_LiftColNo(lift)) {
                result = (M704_LIFT *)this->lane[lane].part[i].part;
                break;
            }
        }
    }
    return result;
}

/* Turns every piece of a lane by speed. */
void fn_1_136A0(M704_OBJ68 *this, s32 lane, float speed)
{
    M704_PARTREF *ref;
    s32 i;

    ref = this->lane[lane].part;
    for (i = 0; i < 16; i++, ref++) {
        if (!ref->part) {
            continue;
        }
        switch (ref->kind) {
            case 2:
                ((void (*)(M704_PART *, float))ref->part->base.vtbl->func[7])(ref->part, speed);
                break;
            case 3:
                ((void (*)(M704_PART *, float))ref->part->base.vtbl->func[7])(ref->part, speed);
                break;
            case 4:
                ((void (*)(M704_PART *, float))ref->part->base.vtbl->func[7])(ref->part, speed);
                break;
            case 5:
            case 6:
                ((void (*)(M704_PART *, float))ref->part->base.vtbl->func[7])(ref->part, speed);
                break;
        }
    }
}

void fn_1_137B0(M704_OBJ68 *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_OBJ68 *))this->state.func)(this);
    }
}

static inline s32 M704_Obj38Lane(M704_OBJ38 *obj)
{
    return obj->lane;
}

static inline float M704_Obj38Rot(M704_OBJ38 *obj)
{
    float rot = obj->rot;
    return rot;
}

static inline float M704_Fabs(float x)
{
    return fabs(x);
}

/* Each frame, puts on each lane the pieces of the race table that its drum has reached. */
void fn_1_137F8(M704_OBJ68 *this)
{
    s32 i;
    M704_LANEPART *tp;
    float rot;
    u8 doneF;
    M704_OBJ38 *obj38;
    s32 lap;
    s16 slot;
    s32 n;
    s16 mdl;
    M704_PART *part;
    s16 liftNo;
    s32 type;
    s32 k;
    s32 m;
    s32 cnt;
    s32 total;
    s32 pos;
    s32 id;
    float d;
    s32 mdlA[6];
    s32 mdlB[6];
    s32 colNo[6];

    for (i = 0; i < 4; i++) {
        if (this->lane[i].readPos >= this->partNum) {
            continue;
        }
        obj38 = lbl_1_bss_0.obj38[i];
        tp = &this->part[this->lane[i].readPos];
        lap = M704_Obj38Lane(obj38);
        rot = M704_Obj38Rot(obj38);
        doneF = FALSE;
        while (lap == tp->lap && rot <= tp->rot && this->lane[i].readPos < this->partNum) {
            if (M704_Fabs(tp->rot - rot) > 30.0f) {
                break;
            }
            if (doneF) {
                tp++;
                this->lane[i].readPos++;
                continue;
            }
            switch (tp->kind) {
                case 2:
                    slot = M704_TrackSlotGet(this, i);
                    n = this->lane[i].mdlNext;
                    mdl = this->lane[i].mdl[n];
                    n++;
                    n %= 6;
                    this->lane[i].mdlNext = n;
                    part = fn_1_476C(sizeof(M704_GAP));
                    if (part) {
                        part = (M704_PART *)fn_1_14360((M704_GAP *)part, i, slot, mdl, tp->ofs);
                    }
                    M704_TrackSlotSet(this, i, slot, 2, part);
                    break;
                case 3:
                    slot = M704_TrackSlotGet(this, i);
                    n = this->lane[i].mdlNext;
                    mdl = this->lane[i].mdl[n];
                    n++;
                    n %= 6;
                    this->lane[i].mdlNext = n;
                    part = fn_1_476C(sizeof(M704_BARRIER));
                    if (part) {
                        part = (M704_PART *)fn_1_151D8((M704_BARRIER *)part, i, slot, mdl, tp->flag, tp->ofs);
                    }
                    M704_TrackSlotSet(this, i, slot, 3, part);
                    break;
                case 4: {
                    HuVecF ofs = { 0.0f, 10.0f, 0.0f };

                    slot = M704_TrackSlotGet(this, i);
                    n = this->lane[i].liftNext;
                    mdl = this->lane[i].liftMdl[n];
                    liftNo = this->lane[i].liftNo[n];
                    n++;
                    n %= 4;
                    this->lane[i].liftNext = n;
                    part = fn_1_476C(sizeof(M704_LIFT));
                    if (part) {
                        part = (M704_PART *)fn_1_16214((M704_LIFT *)part, i, slot, mdl, liftNo, ofs);
                    }
                    M704_TrackSlotSet(this, i, slot, 4, part);
                    break;
                }
                case 5:
                case 6: {
                    s32 numTbl[2][3] = { { 2, 1, 0 }, { 2, 1, 3 } };
                    s32 colBase[3] = { 0x30, 0x40, 0x48 };

                    slot = M704_TrackSlotGet(this, i);
                    type = tp->kind - 5;
                    cnt = 0;
                    for (k = 0; k < 3; k++) {
                        total = this->lane[i].blockNum[k];
                        pos = this->lane[i].blockNext[k];
                        for (m = 0; m < numTbl[type][k]; m++) {
                            id = this->lane[i].blockNo[k][pos];
                            mdlA[cnt] = fn_1_2094(lbl_1_bss_0.game, k, id);
                            mdlB[cnt] = fn_1_2100(lbl_1_bss_0.game, k, id);
                            colNo[cnt] = id + colBase[k];
                            cnt++;
                            pos++;
                            pos %= total;
                        }
                        this->lane[i].blockNext[k] = pos;
                    }
                    d = rot - tp->rot;
                    part = fn_1_476C(sizeof(M704_BLOCKS));
                    if (part) {
                        part = (M704_PART *)fn_1_16D20((M704_BLOCKS *)part, i, slot, mdlA, mdlB, colNo, type, d);
                    }
                    M704_TrackSlotSet(this, i, slot, tp->kind, part);
                    break;
                }
            }
            tp++;
            this->lane[i].readPos++;
            doneF = TRUE;
        }
    }
    if (MgSeqModeGet() == 6) {
        M704_TrackStateSet(this, lbl_1_data_49C);
    }
}

/* At the end of the race, deletes every piece. */
void fn_1_141A0(M704_OBJ68 *this)
{
    M704_GAME *game = lbl_1_bss_0.game;
    s32 i;
    s32 j;

    if (!game->endF) {
        return;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            if (!this->lane[i].part[j].part) {
                continue;
            }
            switch (this->lane[i].part[j].kind) {
                case 2:
                    fn_1_144B8((M704_GAP *)this->lane[i].part[j].part, 1);
                    break;
                case 3:
                    fn_1_1533C((M704_BARRIER *)this->lane[i].part[j].part, 1);
                    break;
                case 4:
                    fn_1_16328((M704_LIFT *)this->lane[i].part[j].part, 1);
                    break;
                case 5:
                case 6:
                    fn_1_16E7C((M704_BLOCKS *)this->lane[i].part[j].part, 1);
                    break;
            }
            this->lane[i].part[j].part = NULL;
            this->lane[i].part[j].kind = 0;
        }
    }
    M704_TrackStateSet(this, lbl_1_data_4A8);
}

void fn_1_1435C(M704_OBJ68 *this)
{
}

extern void *lbl_1_data_568[10];
extern void *lbl_1_data_590[6];

static inline void M704_PartIfCtor(M704_PARTIF *iface)
{
    iface->vtbl = (M704_VTBL *)lbl_1_data_590;
    memset(&iface->t, 0, 0xC);
}

static inline void M704_PartIfDtor(M704_PARTIF *iface)
{
    if (iface) {
        iface->vtbl = (M704_VTBL *)lbl_1_data_590;
    }
}

static inline void M704_ColCtor(M704_COLOBJ *col)
{
    memset(col, 0, 4);
}

static inline void M704_ColDtor(M704_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_47CC(col);
        }
    }
}

static inline void M704_GapDataDtor(M704_GAPDATA *data, s16 del)
{
    if (data) {
        M704_ColDtor(&data->col, 0);
        if (del > 0) {
            fn_1_47CC(data);
        }
    }
}

static inline void M704_GapStateSet(M704_GAP *this, M704_PTMF state)
{
    this->state = state;
}

static inline float M704_PlayerSpeedGet(M704_PLAYER *player)
{
    float speed = player->speed;
    return speed;
}

static inline float M704_Clamp01(float x)
{
    return (x > 1.0f) ? 1.0f : ((x < 0.0f) ? 0.0f : x);
}

M704_GAP *fn_1_14360(M704_GAP *this, s32 lane, s32 slot, s32 mdl, HuVecF pos)
{
    fn_1_4F8(&this->base, 0x66, 0, 0);
    M704_PartIfCtor(&this->iface);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_568;
    this->iface.vtbl = (M704_VTBL *)&lbl_1_data_568[3];
    M704_ColCtor(&this->data.col);
    memset(&this->data, 0, 0x7C);
    this->data.lane = (s16)lane;
    this->data.slot = (s16)slot;
    this->data.mdl = (s16)mdl;
    this->data.pos = pos;
    fn_1_14604(this);
    return this;
}

M704_GAPDATA *fn_1_14460(M704_GAPDATA *this, s16 del)
{
    if (this) {
        M704_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

static inline void M704_GapDtor(M704_GAP *this, s16 del)
{
    s32 slot;
    s32 lane;
    M704_OBJ68 *track;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_568;
        this->iface.vtbl = (M704_VTBL *)&lbl_1_data_568[3];
        MgPlayerColDisable(this->data.actor);
        Hu3DModelAttrSet(this->data.mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->data.mdl, 0x40000002);
        Hu3DModelShadowReset(this->data.mdl);
        slot = this->data.slot;
        lane = this->data.lane;
        track = lbl_1_bss_0.obj68;
        M704_TrackSlotClear(track, lane, slot);
        M704_GapDataDtor(&this->data, 0);
        M704_PartIfDtor(&this->iface);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
}

M704_GAP *fn_1_144B8(M704_GAP *this, s16 del)
{
    M704_GapDtor(this, del);
    return this;
}

/* Shows the gap model and makes the body the players fall through. */
void fn_1_14604(M704_GAP *this)
{
    MGACTOR_PARAM param;

    Hu3DModelAttrReset(this->data.mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(this->data.mdl, 0x40000002);
    Hu3DModelAttrSet(this->data.mdl, 0x40000001);
    Hu3DModelScaleSet(this->data.mdl, 1.0f, 1.0f, 1.0f);
    Hu3DMotionTimeSet(this->data.mdl, 0.0f);
    Hu3DModelShadowSet(this->data.mdl);
    param.height = 80.0f;
    param.radius = 50.0f;
    param.param = this->data.lane * 16 + this->data.slot + 4;
    param.type = 5;
    param.narrowHook = fn_1_14830;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    param.attr = 0;
    this->data.actor = MgActorCreate(&param, this->data.mdl);
    MgActorColMaskSet(this->data.actor, 1 << this->data.lane);
    MgActorPosSet(this->data.actor, &this->data.pos);
    MgActorColAttrSet(this->data.actor, 0x20);
    MgActorColAttrSet(this->data.actor, 0x100);
    MgActorColAttrSet(this->data.actor, 2);
    MgActorGravitySet(this->data.actor, 0.0f);
    this->data.col.end.x = 50.0f;
    this->data.col.pos = this->data.pos;
    this->iface.size = M704_Fabs(this->data.pos.z);
    this->data.fade = 1.0f;
    M704_GapStateSet(this, lbl_1_data_4B4);
}

static inline M704_PART *M704_TrackPartGet(M704_OBJ68 *track, s32 lane, s32 slot)
{
    M704_PART *part = track->lane[lane].part[slot].part;
    return part;
}

/* A player touched the gap: note where. */
int fn_1_14830(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 id;
    s32 lane;
    s32 slot;
    M704_OBJ68 *track;
    M704_GAP *gap;
    HuVecF point;

    id = a->paramB - 4;
    lane = id / 16;
    slot = id % 16;
    if (b->type == 0) {
        track = lbl_1_bss_0.obj68;
        gap = (M704_GAP *)M704_TrackPartGet(track, lane, slot);
        gap->data.hitF |= 1;
        point = b->point;
        gap->data.hitPos.x = point.x;
        gap->data.hitPos.y = point.y;
        gap->data.hitPos.z = point.z;
    }
    return TRUE;
}

/* Turns the gap with its player's drum and fades it in as it comes round. */
void fn_1_148F8(M704_GAP *this)
{
    float a;
    float fade;
    M704_PLAYER *player;

    player = lbl_1_bss_0.player[this->data.lane];
    this->iface.t += M704_PlayerSpeedGet(player);
    a = -this->iface.t - 90.0f;
    this->data.pos.x = this->iface.size * cos(M_PI * a / 180.0);
    this->data.pos.z = this->iface.size * sin(M_PI * a / 180.0);
    if (a > 0.0f) {
        this->data.fade = (30.0f - a) / 30.0f;
        this->data.fade = M704_Clamp01(this->data.fade);
    }
}

void fn_1_14ACC(M704_GAP *this)
{
}

static inline void M704_GapPlace(M704_GAP *this)
{
    HuVecF pos;

    MgActorPosGet(this->data.actor, &pos);
    pos.x = this->data.pos.x;
    pos.z = this->data.pos.z;
    MgActorPosSetRaw(this->data.actor, &pos);
    Hu3DModelPosSetV(this->data.mdl, &pos);
    this->data.actor->rotY = this->iface.t;
    Hu3DModelRotSet(this->data.mdl, 0.0f, this->iface.t, 0.0f);
    this->data.col.pos.x = this->data.pos.x;
    this->data.col.pos.y = this->data.pos.y;
    this->data.col.pos.z = this->data.pos.z;
}

void fn_1_14AD0(M704_GAP *this)
{
    M704_GapPlace(this);
}

/* Turns the gap back by d. */
void fn_1_14B74(M704_GAP *this, float d)
{
    float a;

    this->iface.t -= d;
    a = -this->iface.t - 90.0f;
    this->data.pos.x = this->iface.size * cos(M_PI * a / 180.0);
    this->data.pos.z = this->iface.size * sin(M_PI * a / 180.0);
    M704_GapPlace(this);
}

void fn_1_14CBC(M704_GAP *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_GAP *))this->state.func)(this);
    }
    this->data.hitF = 0;
    M704_GapPlace(this);
    if (this->iface.t <= -135.0f) {
        M704_GapDtor(this, 1);
    }
}

/* Saves the angle, then turns with the drum. */
void fn_1_14EB4(M704_GAP *this)
{
    float a;
    M704_PLAYER *player;

    ((void (*)(M704_PARTIF *))this->iface.vtbl->func[2])(&this->iface);
    player = lbl_1_bss_0.player[this->data.lane];
    this->iface.t += M704_PlayerSpeedGet(player);
    a = -this->iface.t - 90.0f;
    this->data.pos.x = this->iface.size * cos(M_PI * a / 180.0);
    this->data.pos.z = this->iface.size * sin(M_PI * a / 180.0);
    if (a > 0.0f) {
        this->data.fade = (30.0f - a) / 30.0f;
        this->data.fade = M704_Clamp01(this->data.fade);
    }
}

void fn_1_1509C(M704_GAP *this)
{
    M704_GapDtor(this, 1);
}

void fn_1_151D4(M704_GAP *this)
{
}

extern void *lbl_1_data_540[10];

static inline void M704_BarrierDataDtor(M704_BARRIERDATA *data, s16 del)
{
    if (data) {
        M704_ColDtor(&data->col, 0);
        if (del > 0) {
            fn_1_47CC(data);
        }
    }
}

static inline void M704_BarrierStateSet(M704_BARRIER *this, M704_PTMF state)
{
    this->state = state;
}

M704_BARRIER *fn_1_151D8(M704_BARRIER *this, s32 lane, s32 slot, s32 mdl, s32 flag, HuVecF pos)
{
    fn_1_4F8(&this->base, 0x66, 0, 0);
    M704_PartIfCtor(&this->iface);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_540;
    this->iface.vtbl = (M704_VTBL *)&lbl_1_data_540[3];
    M704_ColCtor(&this->data.col);
    memset(&this->data, 0, 0x90);
    this->data.lane = (s16)lane;
    this->data.slot = (s16)slot;
    this->data.mdl = (s16)mdl;
    this->data.flag = flag;
    this->data.pos = pos;
    fn_1_15488(this);
    return this;
}

M704_BARRIERDATA *fn_1_152E4(M704_BARRIERDATA *this, s16 del)
{
    if (this) {
        M704_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

static inline void M704_BarrierDtor(M704_BARRIER *this, s16 del)
{
    s32 slot;
    s32 lane;
    M704_OBJ68 *track;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_540;
        this->iface.vtbl = (M704_VTBL *)&lbl_1_data_540[3];
        MgPlayerColDisable(this->data.actor);
        Hu3DModelAttrSet(this->data.mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->data.mdl, 0x40000002);
        Hu3DModelShadowReset(this->data.mdl);
        slot = this->data.slot;
        lane = this->data.lane;
        track = lbl_1_bss_0.obj68;
        M704_TrackSlotClear(track, lane, slot);
        M704_BarrierDataDtor(&this->data, 0);
        M704_PartIfDtor(&this->iface);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
}

M704_BARRIER *fn_1_1533C(M704_BARRIER *this, s16 del)
{
    M704_BarrierDtor(this, del);
    return this;
}

/* Shows the barrier and makes its body; it starts on a random side. */
void fn_1_15488(M704_BARRIER *this)
{
    MGACTOR_PARAM param;
    float speed;

    Hu3DModelAttrReset(this->data.mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(this->data.mdl, 0x40000002);
    Hu3DModelAttrSet(this->data.mdl, 0x40000001);
    Hu3DMotionTimeSet(this->data.mdl, 0.0f);
    Hu3DModelShadowSet(this->data.mdl);
    param.height = 80.0f;
    param.radius = 50.0f;
    param.param = this->data.lane * 16 + this->data.slot + 5;
    param.type = 6;
    param.narrowHook = fn_1_156F4;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    param.attr = 0;
    this->data.actor = MgActorCreate(&param, this->data.mdl);
    MgActorColMaskSet(this->data.actor, 1 << this->data.lane);
    MgActorPosSet(this->data.actor, &this->data.pos);
    MgActorColAttrSet(this->data.actor, 0x20);
    MgActorColAttrSet(this->data.actor, 0x100);
    MgActorColAttrSet(this->data.actor, 2);
    MgActorGravitySet(this->data.actor, 0.0f);
    this->data.col.end.x = 50.0f;
    this->data.col.pos.x = this->data.pos.x;
    this->data.col.pos.y = this->data.pos.y;
    this->data.col.pos.z = this->data.pos.z;
    this->iface.size = M704_Fabs(this->data.pos.z);
    this->data.side = frand() & 1;
    speed = 1.0f + this->data.flag;
    this->data.speed = 8.0f * speed;
    this->data.f58 = 1.0f;
    M704_BarrierStateSet(this, lbl_1_data_4C0);
}

/* A player ran into the barrier: note where. */
int fn_1_156F4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 id;
    s32 lane;
    s32 slot;
    M704_OBJ68 *track;
    M704_BARRIER *barrier;
    HuVecF point;

    id = a->paramB - 5;
    lane = id / 16;
    slot = id % 16;
    if (b->type == 0) {
        track = lbl_1_bss_0.obj68;
        barrier = (M704_BARRIER *)M704_TrackPartGet(track, lane, slot);
        barrier->data.hitF |= 1;
        point = b->point;
        barrier->data.hitPos.x = point.x;
        barrier->data.hitPos.y = point.y;
        barrier->data.hitPos.z = point.z;
    }
    return FALSE;
}

static inline void M704_BarrierTurn(M704_BARRIER *this)
{
    float a;
    M704_PLAYER *player;

    player = lbl_1_bss_0.player[this->data.lane];
    this->iface.t += M704_PlayerSpeedGet(player);
    a = -this->iface.t - 90.0f;
    this->data.pos.x = this->iface.size * cos(M_PI * a / 180.0);
    this->data.pos.z = this->iface.size * sin(M_PI * a / 180.0);
    a = this->iface.t;
}

void fn_1_157BC(M704_BARRIER *this)
{
    M704_BarrierTurn(this);
}

static inline void M704_BarrierHitCheck(M704_BARRIER *this)
{
    if (this->data.hitF & 1) {
        if (this->iface.size < this->data.hitPos.x) {
            this->data.side = 0;
        }
        else {
            this->data.side = 1;
        }
    }
}

void fn_1_158E0(M704_BARRIER *this)
{
    M704_BarrierHitCheck(this);
}

static inline void M704_BarrierPlace(M704_BARRIER *this)
{
    HuVecF pos;

    pos.x = this->data.pos.x;
    pos.y = 0.0f;
    pos.z = this->data.pos.z;
    MgActorPosSetRaw(this->data.actor, &pos);
    Hu3DModelPosSetV(this->data.mdl, &pos);
    this->data.actor->rotY = this->data.rot;
    this->data.actor->velY = 0.0f;
    this->data.col.pos.x = this->data.pos.x;
    this->data.col.pos.y = this->data.pos.y;
    this->data.col.pos.z = this->data.pos.z;
}

void fn_1_15918(M704_BARRIER *this)
{
    M704_BarrierPlace(this);
}

/* Turns the barrier back by d. */
void fn_1_159B0(M704_BARRIER *this, float d)
{
    float a;

    this->iface.t -= d;
    a = -this->iface.t - 90.0f;
    this->data.pos.x = this->iface.size * cos(M_PI * a / 180.0);
    this->data.pos.z = this->iface.size * sin(M_PI * a / 180.0);
    M704_BarrierPlace(this);
}

void fn_1_15AEC(M704_BARRIER *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_BARRIER *))this->state.func)(this);
    }
    this->data.hitF = 0;
    M704_BarrierPlace(this);
    if (this->iface.t <= -135.0f) {
        M704_BarrierDtor(this, 1);
    }
}

static inline void M704_BarrierSpin(M704_BARRIER *this)
{
    float rot = this->data.rot;

    rot += 12.000001f;
    fn_1_367C(&rot);
    this->data.rot = rot;
}

/* Slides between 800 and 1280 from the axis, turning back at each end or when hit, and
   spins; stops sliding when the race is decided. */
void fn_1_15CD8(M704_BARRIER *this)
{
    float dir[2] = { -1.0f, 1.0f };

    M704_BarrierHitCheck(this);
    this->iface.size += this->data.speed * dir[this->data.side];
    if (this->iface.size <= 800.0f) {
        this->iface.size = 800.0f;
        this->data.side ^= 1;
    }
    else if (this->iface.size >= 1280.0f) {
        this->iface.size = 1280.0f;
        this->data.side ^= 1;
    }
    M704_BarrierSpin(this);
    ((void (*)(M704_PARTIF *))this->iface.vtbl->func[2])(&this->iface);
    M704_BarrierTurn(this);
    if (MgSeqModeGet() != 5) {
        M704_BarrierStateSet(this, lbl_1_data_4CC);
    }
}

void fn_1_15F70(M704_BARRIER *this)
{
    M704_BarrierDtor(this, 1);
}

void fn_1_160A8(M704_BARRIER *this)
{
    M704_BarrierHitCheck(this);
    ((void (*)(M704_PARTIF *))this->iface.vtbl->func[2])(&this->iface);
    M704_BarrierTurn(this);
}

extern void *lbl_1_data_518[10];

static inline void M704_LiftStateSet(M704_LIFT *this, M704_PTMF state)
{
    this->state = state;
}

static inline s16 M704_GameColMdl(M704_GAME *game, s32 no)
{
    s16 mdl = game->mdl258[no];
    return mdl;
}

M704_LIFT *fn_1_16214(M704_LIFT *this, s32 lane, s32 slot, s32 mdl, s32 no, HuVecF pos)
{
    M704_GAME *game;

    fn_1_4F8(&this->base, 0x66, 0, 0);
    M704_PartIfCtor(&this->iface);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_518;
    this->iface.vtbl = (M704_VTBL *)&lbl_1_data_518[3];
    memset(&this->lane, 0, 0x30);
    this->lane = (s16)lane;
    this->slot = (s16)slot;
    this->mdl = (s16)mdl;
    game = lbl_1_bss_0.game;
    this->colMdl = M704_GameColMdl(game, no);
    this->colNo = no + 0x20;
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
    fn_1_16474(this);
    return this;
}

static inline void M704_LiftDtor(M704_LIFT *this, s16 del)
{
    s32 slot;
    s32 lane;
    M704_OBJ68 *track;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_518;
        this->iface.vtbl = (M704_VTBL *)&lbl_1_data_518[3];
        Hu3DModelAttrSet(this->mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->mdl, 0x40000002);
        Hu3DModelAttrSet(this->colMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->colMdl, 0x40000002);
        MgActorColMapMaskSet(this->colNo, 0);
        slot = this->slot;
        lane = this->lane;
        track = lbl_1_bss_0.obj68;
        M704_TrackSlotClear(track, lane, slot);
        M704_PartIfDtor(&this->iface);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
}

M704_LIFT *fn_1_16328(M704_LIFT *this, s16 del)
{
    M704_LiftDtor(this, del);
    return this;
}

/* Shows the lift and its collision model, still, facing along the lane. */
void fn_1_16474(M704_LIFT *this)
{
    Hu3DModelAttrReset(this->mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->mdl, 0x40000002);
    Hu3DModelAttrReset(this->mdl, 0x40000001);
    Hu3DMotionTimeSet(this->mdl, 0.0f);
    Hu3DModelPosSetV(this->mdl, &this->pos);
    Hu3DModelRotSet(this->mdl, 0.0f, 90.0f, 0.0f);
    Hu3DModelAttrReset(this->colMdl, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(this->colMdl, 1 << this->lane);
    Hu3DModelAttrSet(this->colMdl, 0x40000002);
    Hu3DModelAttrReset(this->colMdl, 0x40000001);
    Hu3DMotionTimeSet(this->colMdl, 0.0f);
    Hu3DModelPosSetV(this->colMdl, &this->pos);
    Hu3DModelRotSet(this->colMdl, 0.0f, 90.0f, 0.0f);
    MgActorColMapMaskSet(this->colNo, 1 << this->lane);
    this->rot.y = 90.0f;
    this->tpLvl = 1.0f;
    M704_LiftStateSet(this, lbl_1_data_4D8);
}

static inline void M704_LiftTurn(M704_LIFT *this)
{
    float a;
    M704_PLAYER *player;

    player = lbl_1_bss_0.player[this->lane];
    this->iface.t += M704_PlayerSpeedGet(player);
    a = -this->iface.t - 90.0f;
    this->rot.y = -a;
}

void fn_1_16610(M704_LIFT *this)
{
    M704_LiftTurn(this);
}

s32 fn_1_166B4(M704_LIFT *this)
{
    s32 result;

    if (Hu3DMotionEndCheck(this->mdl)) {
        result = FALSE;
    }
    else {
        result = TRUE;
    }
    return result;
}

static inline void M704_LiftPlace(M704_LIFT *this)
{
    Hu3DModelPosSetV(this->mdl, &this->pos);
    Hu3DModelRotSetV(this->mdl, &this->rot);
    Hu3DModelPosSetV(this->colMdl, &this->pos);
    Hu3DModelRotSetV(this->colMdl, &this->rot);
    Hu3DModelTPLvlSet(this->colMdl, 0.0f);
}

void fn_1_16704(M704_LIFT *this)
{
    M704_LiftPlace(this);
}

/* Turns the lift back by d. */
void fn_1_16770(M704_LIFT *this, float d)
{
    float a;

    this->iface.t -= d;
    a = -this->iface.t - 90.0f;
    this->rot.y = -a;
    M704_LiftPlace(this);
}

void fn_1_16820(M704_LIFT *this)
{
    lbl_1_data_470[0] = lbl_1_data_470[1] = 0;
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_LIFT *))this->state.func)(this);
    }
    M704_LiftPlace(this);
    if (this->iface.t <= -135.0f) {
        M704_LiftDtor(this, 1);
    }
}

/* Turns with the drum; once near the top it waits a moment, then rises with its sound. */
void fn_1_169F4(M704_LIFT *this)
{
    ((void (*)(M704_PARTIF *))this->iface.vtbl->func[2])(&this->iface);
    M704_LiftTurn(this);
    switch (this->mode) {
        case 0:
            if (this->iface.t <= -70.0f) {
                this->mode++;
            }
            break;
        case 1:
            if ((this->timer += 0.016666668f) >= 0.1f) {
                Hu3DModelAttrReset(this->mdl, 0x40000002);
                Hu3DModelAttrReset(this->colMdl, 0x40000002);
                if (!lbl_1_data_470[lbl_1_rodata_14B0[this->lane]]) {
                    HuAudFXPlay(lbl_1_rodata_14A0[this->lane]);
                    lbl_1_data_470[lbl_1_rodata_14B0[this->lane]] = TRUE;
                }
                this->mode++;
            }
            break;
    }
}

void fn_1_16BE4(M704_LIFT *this)
{
    M704_LiftDtor(this, 1);
}

void fn_1_16D1C(M704_LIFT *this)
{
}

extern void *lbl_1_data_4F0[10];

static inline void M704_BlocksStateSet(M704_BLOCKS *this, M704_PTMF state)
{
    this->state = state;
}

M704_BLOCKS *fn_1_16D20(M704_BLOCKS *this, s32 lane, s32 slot, s32 *mdlA, s32 *mdlB, s32 *colNo, s32 type, float d)
{
    s32 i;
    s32 num[2] = { 3, 6 };

    fn_1_4F8(&this->base, 0x66, 0, 0);
    M704_PartIfCtor(&this->iface);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_4F0;
    this->iface.vtbl = (M704_VTBL *)&lbl_1_data_4F0[3];
    memset(&this->lane, 0, 0x44);
    this->lane = (s16)lane;
    this->slot = (s16)slot;
    for (i = 0; i < 6; i++) {
        this->mdlA[i] = (s16)mdlA[i];
        this->mdlB[i] = (s16)mdlB[i];
        this->colNo[i] = (s16)colNo[i];
    }
    this->type = type;
    this->num = num[type];
    this->iface.t = d;
    fn_1_16FF8(this);
    return this;
}

static inline void M704_BlocksDtor(M704_BLOCKS *this, s16 del)
{
    s32 i;
    s16 mdl;
    s32 slot;
    s32 lane;
    M704_OBJ68 *track;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_4F0;
        this->iface.vtbl = (M704_VTBL *)&lbl_1_data_4F0[3];
        for (i = 0; i < this->num; i++) {
            mdl = this->mdlA[i];
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelShadowMapReset(mdl);
            mdl = this->mdlB[i];
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(mdl, 0x40000002);
            MgActorColMapMaskSet(this->colNo[i], 0);
        }
        slot = this->slot;
        lane = this->lane;
        track = lbl_1_bss_0.obj68;
        M704_TrackSlotClear(track, lane, slot);
        M704_PartIfDtor(&this->iface);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
}

M704_BLOCKS *fn_1_16E7C(M704_BLOCKS *this, s16 del)
{
    M704_BlocksDtor(this, del);
    return this;
}

/* Shows the blocks of the row, each turned by its place in the pattern. */
void fn_1_16FF8(M704_BLOCKS *this)
{
    float ofs[2][6] = { { 0.0f, 60.0f, 30.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 60.0f, 45.0f, 0.0f, 30.0f, 60.0f } };
    s16 mdl;
    s32 i;
    float a;

    for (i = 0; i < this->num; i++) {
        mdl = this->mdlA[i];
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelShadowMapSet(mdl);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 90.0f + ofs[this->type][i], 0.0f);
        Hu3DModelCameraSet(mdl, 1 << this->lane);
        mdl = this->mdlB[i];
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 90.0f + ofs[this->type][i], 0.0f);
        Hu3DModelCameraSet(mdl, 1 << this->lane);
        MgActorColMapMaskSet(this->colNo[i], 1 << this->lane);
    }
    a = -this->iface.t - 90.0f;
    this->rot.y = -a;
    fn_1_17398(this);
    M704_BlocksStateSet(this, lbl_1_data_4E4);
}

static inline void M704_BlocksTurn(M704_BLOCKS *this)
{
    float a;
    M704_PLAYER *player;

    player = lbl_1_bss_0.player[this->lane];
    this->iface.t += M704_PlayerSpeedGet(player);
    a = -this->iface.t - 90.0f;
    this->rot.y = -a;
}

void fn_1_172F4(M704_BLOCKS *this)
{
    M704_BlocksTurn(this);
}

static inline void M704_BlocksPlace(M704_BLOCKS *this)
{
    float ofs[2][6] = { { 0.0f, 60.0f, 30.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 60.0f, 45.0f, 0.0f, 30.0f, 60.0f } };
    s32 i;
    s32 type;

    type = this->type;
    for (i = 0; i < this->num; i++) {
        Hu3DModelRotSet(this->mdlA[i], 0.0f, this->rot.y + ofs[type][i], 0.0f);
        Hu3DModelRotSet(this->mdlB[i], 0.0f, this->rot.y + ofs[type][i], 0.0f);
    }
}

void fn_1_17398(M704_BLOCKS *this)
{
    M704_BlocksPlace(this);
}

/* Turns the row back by d. */
void fn_1_174DC(M704_BLOCKS *this, float d)
{
    float a;

    this->iface.t -= d;
    a = -this->iface.t - 90.0f;
    this->rot.y = -a;
    M704_BlocksPlace(this);
}

static inline s32 M704_PlayerMgMode(M704_PLAYER *player)
{
    s32 mode = player->mgPlayer->mode;
    return mode;
}

static inline HuVecF M704_PlayerPos(M704_PLAYER *player)
{
    return player->pos;
}

/* Pops up each block when its player comes within reach, with a sound once per frame and
   side, and takes its body away once it is up. Only on the ground, not mid-jump. */
static inline void M704_BlockPop(M704_BLOCKS *this, s32 blk)
{
    Hu3DModelAttrReset(this->mdlA[blk], 0x40000002);
    if (Hu3DModelMotionAttrGet(this->mdlB[blk]) == 0x40000002) {
        Hu3DModelAttrReset(this->mdlB[blk], 0x40000002);
        if (!lbl_1_data_472[lbl_1_rodata_14B0[this->lane]]) {
            HuAudFXPlay(lbl_1_rodata_1490[this->lane]);
            lbl_1_data_472[lbl_1_rodata_14B0[this->lane]] = TRUE;
        }
    }
}

void fn_1_17664(M704_BLOCKS *this)
{
    s32 blk;
    s32 i;
    s32 blk2;
    s32 mode;
    M704_PLAYER *player;
    M704_PLAYER *player2;
    float t;
    float d;
    float d2;
    HuVecF pos;
    float x[3] = { 860.0f, 1020.0f, 1240.0f };

    if (this->iface.t > 90.0f) {
        return;
    }
    player = lbl_1_bss_0.player[this->lane];
    mode = M704_PlayerMgMode(player);
    if (mode == 1 || mode == 2) {
        return;
    }
    player2 = lbl_1_bss_0.player[this->lane];
    pos = M704_PlayerPos(player2);
    t = this->iface.t;
    d = 1000.0f;
    d2 = 1000.0f;
    switch (this->type) {
        case 0:
            if (t <= -92.0f && t >= -103.0f) {
                d = M704_Fabs(x[0] - pos.x);
                blk = 0;
            }
            else if (t <= -122.0f && t >= -133.0f) {
                d = M704_Fabs(x[1] - pos.x);
                blk = 2;
            }
            else if (t <= -152.0f && t >= -163.0f) {
                d = M704_Fabs(x[0] - pos.x);
                blk = 2;
            }
            break;
        case 1:
            if (t <= -92.0f && t >= -103.0f) {
                d = M704_Fabs(x[0] - pos.x);
                blk = 0;
                d2 = M704_Fabs(x[2] - pos.x);
                blk2 = 3;
            }
            else if (t <= -122.0f && t >= -133.0f) {
                d = M704_Fabs(x[2] - pos.x);
                blk = 4;
            }
            else if (t <= -137.0f && t >= -148.0f) {
                d = M704_Fabs(x[1] - pos.x);
                blk = 2;
            }
            else if (t <= -152.0f && t >= -163.0f) {
                d = M704_Fabs(x[0] - pos.x);
                blk = 1;
                d2 = M704_Fabs(x[2] - pos.x);
                blk2 = 5;
            }
            break;
    }
    if (d <= 85.0f) {
        M704_BlockPop(this, blk);
    }
    if (d2 <= 85.0f) {
        M704_BlockPop(this, blk2);
    }
    for (i = 0; i < 6; i++) {
        if (Hu3DMotionTimeGet(this->mdlB[i]) >= 3.0f) {
            MgActorColMapMaskSet(this->colNo[i], 0);
        }
    }
}

void fn_1_17D48(M704_BLOCKS *this)
{
    lbl_1_data_472[0] = lbl_1_data_472[1] = 0;
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_BLOCKS *))this->state.func)(this);
    }
    M704_BlocksPlace(this);
    if (this->iface.t <= -225.0f) {
        M704_BlocksDtor(this, 1);
    }
}

void fn_1_18014(M704_BLOCKS *this)
{
    ((void (*)(M704_PARTIF *))this->iface.vtbl->func[2])(&this->iface);
    M704_BlocksTurn(this);
    fn_1_17664(this);
}

void fn_1_180F0(M704_BLOCKS *this)
{
    M704_BlocksDtor(this, 1);
}

void fn_1_18258(M704_BLOCKS *this)
{
}

/* The interface's own deleting destructor. */
M704_PARTIF *fn_1_1825C(M704_PARTIF *this, s16 del)
{
    if (this) {
        this->vtbl = (M704_VTBL *)lbl_1_data_590;
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

void fn_1_182B4(M704_PARTIF *this)
{
    this->prevT = this->t;
}

void fn_1_182C0(M704_PARTIF *this, float d)
{
    this->t -= d;
}

/* The interface's turn function of each piece: step back from the interface to the piece. */
#ifdef __MWERKS__
asm void fn_1_182D0(M704_PARTIF *iface, float d)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_14B74
}

asm void fn_1_182D8(M704_PARTIF *iface, float d)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_159B0
}

asm void fn_1_182E0(M704_PARTIF *iface, float d)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_16770
}

asm void fn_1_182E8(M704_PARTIF *iface, float d)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_174DC
}
#else
void fn_1_182D0(M704_PARTIF *iface, float d)
{
    fn_1_14B74((M704_GAP *)((u8 *)iface - 0x10), d);
}

void fn_1_182D8(M704_PARTIF *iface, float d)
{
    fn_1_159B0((M704_BARRIER *)((u8 *)iface - 0x10), d);
}

void fn_1_182E0(M704_PARTIF *iface, float d)
{
    fn_1_16770((M704_LIFT *)((u8 *)iface - 0x10), d);
}

void fn_1_182E8(M704_PARTIF *iface, float d)
{
    fn_1_174DC((M704_BLOCKS *)((u8 *)iface - 0x10), d);
}
#endif

void *lbl_1_data_4F0[10] = { NULL, NULL, (void *)fn_1_17D48, NULL, NULL, (void *)fn_1_EA60, (void *)fn_1_182E8, (void *)fn_1_182B4, (void *)fn_1_EA68, (void *)fn_1_174DC };
void *lbl_1_data_518[10] = { NULL, NULL, (void *)fn_1_16820, NULL, NULL, (void *)fn_1_EA60, (void *)fn_1_182E0, (void *)fn_1_182B4, (void *)fn_1_EA68, (void *)fn_1_16770 };
void *lbl_1_data_540[10] = { NULL, NULL, (void *)fn_1_15AEC, NULL, NULL, (void *)fn_1_EA60, (void *)fn_1_182D8, (void *)fn_1_182B4, (void *)fn_1_EA68, (void *)fn_1_159B0 };
void *lbl_1_data_568[10] = { NULL, NULL, (void *)fn_1_14CBC, NULL, NULL, (void *)fn_1_EA60, (void *)fn_1_182D0, (void *)fn_1_182B4, (void *)fn_1_EA68, (void *)fn_1_14B74 };
void *lbl_1_data_590[6] = { NULL, NULL, (void *)fn_1_EA60, (void *)fn_1_182C0, (void *)fn_1_182B4, (void *)fn_1_EA68 };
void *lbl_1_data_5A8[4] = { NULL, NULL, (void *)fn_1_137B0, NULL };
