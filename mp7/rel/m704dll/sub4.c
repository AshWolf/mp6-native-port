#include "REL/m704dll.h"

/* The drums the players run on, the lifts and walls on them, and the dust effects. Each drum
   turns under its player; new pieces come round from behind as the lap goes on. */

extern const s32 lbl_1_rodata_E00[4];
extern const s32 lbl_1_rodata_E10[4];
extern const s32 lbl_1_rodata_E20[4];
extern const s32 lbl_1_rodata_E30[4];
extern const s32 lbl_1_rodata_E40[4];
extern const s32 lbl_1_rodata_E50[4];
extern const s32 lbl_1_rodata_E60[4];

/* The track pattern of each stretch of the race. */
const M704_PATTERN lbl_1_rodata_E70[15] = {
    { lbl_1_rodata_E00, 0, -1 },
    { lbl_1_rodata_E50, 0, -1 },
    { lbl_1_rodata_E10, 0, -1 },
    { lbl_1_rodata_E60, 0, -1 },
    { lbl_1_rodata_E20, 0, -1 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E40, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
    { lbl_1_rodata_E30, 0, 2 },
};
const GXColor lbl_1_rodata_F24 = { 0xFF, 0xFF, 0xFF, 0xFF };

M704_PTMF lbl_1_data_340 = { 0, -1, fn_1_100C4 };
M704_PTMF lbl_1_data_34C = { 0, -1, fn_1_102E0 };
M704_PTMF lbl_1_data_358 = { 0, -1, fn_1_10EEC };
M704_PTMF lbl_1_data_364 = { 0, -1, fn_1_10FE0 };
M704_PTMF lbl_1_data_370 = { 0, -1, fn_1_11094 };
M704_PTMF lbl_1_data_37C = { 0, -1, fn_1_116C4 };
M704_PTMF lbl_1_data_388 = { 0, -1, fn_1_114C8 };
M704_PTMF lbl_1_data_394 = { 0, -1, fn_1_115FC };
M704_PTMF lbl_1_data_3A0 = { 0, -1, fn_1_116C4 };
M704_PTMF lbl_1_data_3AC = { 0, -1, fn_1_115FC };

static inline s16 M704_LaneMdl(M704_GAME *game, s32 sub, s16 no)
{
    s16 mdl = game->laneMdl[sub][no];
    return mdl;
}

/* Takes a piece off the drum. */
static inline void M704_DrumSlotClear(M704_OBJ38 *this, s32 i)
{
    if (this->slot[i].mdl != -1) {
        Hu3DModelAttrSet(this->slot[i].mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->slot[i].mdl, 0x40000002);
        Hu3DMotionTimeSet(this->slot[i].mdl, 0.0f);
        MgActorColMapMaskSet(this->slot[i].colNo, 0);
        if (this->slot[i].mdl2 != -1) {
            Hu3DModelAttrSet(this->slot[i].mdl2, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->slot[i].mdl2, 0x40000002);
            Hu3DMotionTimeSet(this->slot[i].mdl2, 0.0f);
        }
        this->slot[i].mdl = -1;
        this->slot[i].mdl2 = -1;
        this->slot[i].colMdl = -1;
        this->slot[i].colNo = -1;
        this->slot[i].rot = 0.0f;
    }
}


static inline void M704_DrumClear(M704_OBJ38 *this)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        M704_DrumSlotClear(this, i);
    }
}

static inline void M704_Obj38StateSet(M704_OBJ38 *this, M704_PTMF state)
{
    this->state = state;
}

/* The deleting destructor of a part's interface. */
void *fn_1_EA14(void *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

float fn_1_EA60(float *this)
{
    return this[1];
}

float fn_1_EA68(float *this)
{
    return this[3];
}

extern void *lbl_1_data_3D0[4];

M704_OBJ38 *fn_1_EA70(M704_OBJ38 *this, s32 no, s16 *mdl)
{
    s32 i;
    s32 j;

    fn_1_4F8(&this->base, 0x68, 0, 0);
    this->base.vtbl = (M704_VTBL *)lbl_1_data_3D0;
    memset(&this->no, 0, 0x250);
    this->no = no;
    for (i = 0; i < 9; i++) {
        this->srcMdl[i] = (s16)mdl[i];
    }
    for (j = 0; j < 4; j++) {
        this->colNo[j] = j + no * 4;
    }
    fn_1_EC14(this);
    return this;
}

M704_OBJ38 *fn_1_EB44(M704_OBJ38 *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = (M704_VTBL *)lbl_1_data_3D0;
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 4; j++) {
                Hu3DLLightKill(this->mdl[i][j], this->lightId);
                Hu3DModelKill(this->mdl[i][j]);
            }
        }
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

/* Makes the drum's models, the light, the lap pattern and the first three pieces. */
void fn_1_EC14(M704_OBJ38 *this)
{
    s32 i;
    s32 j;
    HU3D_MODEL *model;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 kind;
    s32 sub;
    float rot;
    s16 colMdl;
    s16 colNo;
    s32 o;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 4; j++) {
            if (i >= 6 && j > 0) {
                continue;
            }
            this->mdl[i][j] = Hu3DModelLink(this->srcMdl[i]);
            Hu3DModelAttrSet(this->mdl[i][j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->mdl[i][j], 0x40000002);
            Hu3DModelAttrSet(this->mdl[i][j], 0x40000001);
            Hu3DModelPosSet(this->mdl[i][j], 0.0f, 10.0f, 0.0f);
            Hu3DMotionTimeSet(this->mdl[i][j], 0.0f);
            Hu3DModelAmbSet(this->mdl[i][j], 1.0f, 1.0f, 1.0f);
            Hu3DModelLayerSet(this->mdl[i][j], 0);
            Hu3DModelCameraSet(this->mdl[i][j], 1 << this->no);
            model = &Hu3DData[this->mdl[i][j]];
            if (i == 0 && j == 0) {
                this->lightId = Hu3DLLightCreate(this->mdl[i][j], 2000.0f, 500.0f, 0.0f, -1.0f, 1.0f, 0.0f, lbl_1_rodata_F24.r,
                    lbl_1_rodata_F24.g, lbl_1_rodata_F24.b);
                Hu3DLLightPointSet(this->mdl[i][j], this->lightId, 1500.0f, 0.99f, 2);
                Hu3DLLightStaticSet(this->mdl[i][j], this->lightId, 1);
                this->lightRange = 1500.0f;
                this->lightBright = 0.99f;
                this->lightNo = model->LLightId[this->lightId];
                this->light = &Hu3DLocalLight[this->lightNo];
            }
            else {
                for (o = 0; o < 8; o++) {
                    if (model->LLightId[o] == -1) {
                        break;
                    }
                }
                if (o != 8) {
                    model->LLightId[o] = this->lightNo;
                    model->attr |= 0x1000;
                }
            }
        }
    }
    for (k = 0; k < 11; k++) {
        for (l = 0; l < 4; l++) {
            this->step[k][l].kind = lbl_1_rodata_E70[k].kind[l];
            this->step[k][l].sub = lbl_1_rodata_E70[k].sub;
        }
    }
    for (m = 0; m < 4; m++) {
        this->slot[m].mdl = -1;
        this->slot[m].mdl2 = -1;
        this->slot[m].colMdl = -1;
        this->slot[m].colNo = -1;
        this->slot[m].rot = 0.0f;
    }
    for (n = 0; n < 3; n++) {
        rot = -90.0f + 90.0f * n;
        kind = this->step[0][n].kind;
        sub = this->step[0][n].sub;
        Hu3DModelAttrReset(this->mdl[kind][n], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->mdl[kind][n], 0x40000002);
        Hu3DModelRotSet(this->mdl[kind][n], 0.0f, rot, 0.0f);
        this->slot[n].mdl = this->mdl[kind][n];
        this->slot[n].mdl2 = -1;
        {
            M704_GAME *game = lbl_1_bss_0.game;

            colMdl = M704_LaneMdl(game, sub, this->colNo[n]);
            colNo = this->colNo[n] + sub * 16;
            Hu3DModelRotSet(colMdl, 0.0f, rot, 0.0f);
            MgActorColMapMaskSet(colNo, 1 << this->no);
            this->slot[n].colMdl = colMdl;
            this->slot[n].colNo = colNo;
            this->slot[n].rot = rot;
        }
        this->nextCopy[kind]++;
        this->nextCopy[kind] %= 4;
        this->nextCol[sub]++;
        this->nextCol[sub] %= 4;
    }
    this->slotNext = 3;
    this->lightF = TRUE;
    M704_Obj38StateSet(this, lbl_1_data_340);
}

void fn_1_F318(M704_OBJ38 *this)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_F360(this, i);
    }
}

void fn_1_F360(M704_OBJ38 *this, s32 i)
{
    M704_DrumSlotClear(this, i);
}

/* Turns the drum by d degrees: pieces that pass behind are taken off, the next piece of the
   pattern comes on at the back, and the light and colours follow the drum round. */
void fn_1_F4B8(M704_OBJ38 *this, float d)
{
    s32 i;
    float rot;
    s32 lap;
    s16 mdl;
    s32 kind;
    s32 sub;
    s32 slotNo;
    float newRot;
    s32 colNo;
    s32 colNo2;
    M704_GAME *game;
    s32 j;
    s32 k;
    float c;
    float s;
    float t;
    float amb;
    float bright;
    s32 time;
    s32 maxTime;
    s32 r;
    s32 g;
    s32 b;
    HuVecF pos;
    HuVecF dir;
    HuVecF ambNow;
    HuVecF colNow;

    if (this->goalF == TRUE) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (this->slot[i].mdl == -1) {
            continue;
        }
        rot = this->slot[i].rot + d;
        if (rot <= -135.0f) {
            M704_DrumSlotClear(this, i);
        }
        else {
            Hu3DModelRotSet(this->slot[i].mdl, 0.0f, rot, 0.0f);
            Hu3DModelRotSet(this->slot[i].colMdl, 0.0f, rot, 0.0f);
            if (this->slot[i].mdl2 != -1) {
                Hu3DModelRotSet(this->slot[i].mdl2, 0.0f, rot, 0.0f);
            }
            this->slot[i].rot = rot;
        }
    }
    this->rot += d;
    this->laneT += d;
    if (this->laneT <= -90.0f) {
        this->laneT += 90.0f;
        if (++this->lap >= 4) {
            this->lane++;
            this->lap = 0;
            this->rot = this->laneT;
        }
        if (this->lane >= 8 && this->lap >= 3) {
            this->goalF = TRUE;
            return;
        }
        lap = this->lap;
        kind = this->step[this->lane][lap].kind;
        if (kind != -1) {
            mdl = this->mdl[kind][this->nextCopy[kind]];
            sub = this->step[this->lane][lap].sub;
            colNo = this->colNo[this->nextCol[sub]];
            colNo2 = colNo + sub * 16;
            slotNo = this->slotNext;
            newRot = 90.0f + this->laneT;
            Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelRotSet(mdl, 0.0f, newRot, 0.0f);
            this->slot[slotNo].mdl = mdl;
            this->slot[slotNo].rot = newRot;
            game = lbl_1_bss_0.game;
            mdl = M704_LaneMdl(game, sub, colNo);
            Hu3DModelRotSet(mdl, 0.0f, newRot, 0.0f);
            MgActorColMapMaskSet(colNo2, 1 << this->no);
            this->slot[slotNo].colMdl = mdl;
            this->slot[slotNo].colNo = colNo2;
            if (kind == 7) {
                mdl = this->mdl[8][0];
                Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(mdl, 0x40000002);
                Hu3DModelRotSet(mdl, 0.0f, newRot, 0.0f);
                this->slot[slotNo].mdl2 = mdl;
            }
            this->slotNext++;
            this->slotNext %= 4;
            this->nextCopy[kind]++;
            this->nextCopy[kind] %= 4;
            this->nextCol[sub]++;
            this->nextCol[sub] %= 4;
        }
    }
    c = cos(M_PI * -this->rot / 180.0);
    s = sin(M_PI * -this->rot / 180.0);
    t = 0.25f * (1.0f + c);
    if (this->lightF == TRUE) {
        pos.x = 2000.0f * c;
        pos.y = 500.0f * c;
        pos.z = 2000.0f * s;
        dir.x = c;
        dir.y = 0.0f;
        dir.z = -s;
        Hu3DLLightPosSetV(this->mdl[0][0], this->lightId, &pos, &dir);
        if (this->rot < -90.0f && this->rot > -270.0f) {
            bright = 0.01f;
        }
        else {
            bright = 0.01f + 0.98f * c;
        }
        this->light->brightness = bright;
        Hu3DLLightPointSet(this->mdl[0][0], this->lightId, this->lightRange, bright, 3);
    }
    if (this->lightF == TRUE) {
        amb = 0.5f + 2.0f * (0.75f * t);
        for (j = 0; j < 4; j++) {
            if (this->slot[j].mdl != -1) {
                Hu3DModelAmbSet(this->slot[j].mdl, amb, amb, amb);
            }
        }
        this->amb = amb;
    }
    switch (lbl_1_rodata_E70[this->lane].light) {
        case 0:
            if (this->lightF && t <= 0.01f) {
                this->lightF = FALSE;
            }
            break;
        case 1:
            if (!this->lightF && t <= 0.01f) {
                this->lightF = TRUE;
            }
            break;
        case 2:
            if (this->lightF && t >= 0.45f) {
                this->ambFrom.x = this->amb;
                this->ambFrom.y = this->amb;
                this->ambFrom.z = this->amb;
                this->lightF = FALSE;
            }
            if (!this->lightF) {
                HuVecF ambTo = { 0.35f, 0.4f, 0.5f };
                HuVecF colFrom = { 1.0f, 1.0f, 1.0f };
                HuVecF colTo = { 0.85f, 0.9f, 0.9f };

                time = (this->lane - 5) * 360 - (s32)this->rot;
                maxTime = 1440;
                r = fn_1_2940(255.0f, 51.0f, time, maxTime);
                g = fn_1_2940(255.0f, 76.5f, time, maxTime);
                b = fn_1_2940(255.0f, 127.5f, time, maxTime);
                Hu3DLLightColorSet(this->mdl[0][0], this->lightId, r, g, b, 0xFF);
                ambNow = fn_1_2B5C(this->ambFrom, ambTo, time, maxTime);
                colNow = fn_1_2B5C(colFrom, colTo, time, maxTime);
                for (k = 0; k < 4; k++) {
                    if (this->slot[k].mdl != -1) {
                        Hu3DModelAmbSet(this->slot[k].mdl, ambNow.x, ambNow.y, ambNow.z);
                        fn_1_4294(this->slot[k].mdl, colNow.x, colNow.y, colNow.z);
                    }
                }
            }
            break;
        default:
            this->lightF = TRUE;
            break;
    }
}

void fn_1_1001C(M704_OBJ38 *this, float d)
{
    fn_1_F4B8(this, -d);
}

void fn_1_10050(M704_OBJ38 *this, s32 i, s32 j, s32 kind, s32 sub)
{
    this->step[i][j].kind = kind;
    this->step[i][j].sub = sub;
}

void fn_1_1007C(M704_OBJ38 *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_OBJ38 *))this->state.func)(this);
    }
}

static inline float M704_PlayerSpeedGet(M704_PLAYER *player)
{
    float speed;

    speed = player->speed;
    return speed;
}

/* The drum turns at its player's speed and is cleared when the race ends. */
void fn_1_100C4(M704_OBJ38 *this)
{
    M704_PLAYER *player;
    M704_GAME *game;

    player = lbl_1_bss_0.player[this->no];
    fn_1_F4B8(this, M704_PlayerSpeedGet(player));
    game = lbl_1_bss_0.game;
    if (game->endF) {
        M704_DrumClear(this);
        M704_Obj38StateSet(this, lbl_1_data_34C);
    }
}

void fn_1_102E0(M704_OBJ38 *this)
{
}

extern M704_VTBL lbl_1_data_3C4;

static inline u8 M704_Obj38GoalF(M704_OBJ38 *obj)
{
    u8 goalF = obj->goalF;
    return goalF;
}

static inline void M704_Obj58StateSet(M704_OBJ58 *this, M704_PTMF state)
{
    this->state = state;
}

M704_OBJ58 *fn_1_102E4(M704_OBJ58 *this, s16 no, s16 *mdl)
{
    s32 i;

    fn_1_4F8(&this->base, 0x68, 0, 0);
    this->base.vtbl = &lbl_1_data_3C4;
    memset(&this->no, 0, 0x54);
    this->no = (s16)no;
    for (i = 0; i < 8; i++) {
        this->srcMdl[i] = (s16)mdl[i];
    }
    fn_1_10494(this);
    return this;
}

M704_OBJ58 *fn_1_10398(M704_OBJ58 *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = &lbl_1_data_3C4;
        for (i = 0; i < 1; i++) {
            Hu3DModelKill(this->skyMdl[i]);
        }
        Hu3DModelKill(this->farMdl);
        for (j = 0; j < 2; j++) {
            Hu3DModelKill(this->wallMdl[j]);
            Hu3DModelKill(this->wall2Mdl[j]);
            Hu3DModelKill(this->hillMdl[j]);
            Hu3DModelKill(this->hill2Mdl[j]);
        }
        Hu3DModelKill(this->goalMdl);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

/* Makes the background models; the walls and hills come in pairs laid end to end. */
void fn_1_10494(M704_OBJ58 *this)
{
    s16 mdl;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;

    for (i = 0; i < 1; i++) {
        mdl = Hu3DModelLink(this->srcMdl[i]);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1 << this->no);
        this->skyMdl[i] = mdl;
    }
    mdl = Hu3DModelLink(this->srcMdl[1]);
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelCameraSet(mdl, 1 << this->no);
    this->farMdl = mdl;
    for (j = 0; j < 2; j++) {
        mdl = Hu3DModelLink(this->srcMdl[2]);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, -16000.0f * j, 0.0f, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1 << this->no);
        this->wallMdl[j] = mdl;
    }
    for (k = 0; k < 2; k++) {
        mdl = Hu3DModelLink(this->srcMdl[3]);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, -16000.0f * k, 0.0f, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1 << this->no);
        this->wall2Mdl[k] = mdl;
    }
    for (l = 0; l < 2; l++) {
        mdl = Hu3DModelLink(this->srcMdl[4]);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, -16000.0f * l, 0.0f, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1 << this->no);
        this->hillMdl[l] = mdl;
    }
    for (m = 0; m < 2; m++) {
        mdl = Hu3DModelLink(this->srcMdl[5]);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, -16000.0f * m, 0.0f, 0.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelCameraSet(mdl, 1 << this->no);
        this->hill2Mdl[m] = mdl;
    }
    mdl = Hu3DModelLink(this->srcMdl[6]);
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelCameraSet(mdl, 1 << this->no);
    this->goalMdl = mdl;
    mdl = Hu3DModelLink(this->srcMdl[7]);
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelCameraSet(mdl, 1 << this->no);
    this->goal2Mdl = mdl;
    M704_Obj58StateSet(this, lbl_1_data_358);
}

/* Moves the background by the player's speed d: the sky climbs and turns, and the walls and
   hills scroll and wrap round, until near the goal, where the goal scenery takes over. */
void fn_1_10A30(M704_OBJ58 *this, float d)
{
    float rise;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    float move;
    HuVecF pos;

    rise = (500.0f * d) / 360.0f;
    this->pos.y += rise;
    this->skyRot -= d;
    fn_1_367C(&this->skyRot);
    this->cloudRot -= 0.2f * d;
    fn_1_367C(&this->cloudRot);
    for (i = 0; i < 1; i++) {
        Hu3DModelPosSetV(this->skyMdl[i], &this->pos);
    }
    if (this->pos.y < -2233.0f) {
        Hu3DModelPosSetV(this->farMdl, &this->pos);
        Hu3DModelAttrReset(this->farMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->goal2Mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(this->goalMdl, &this->pos);
        Hu3DModelAttrReset(this->goalMdl, HU3D_ATTR_DISPOFF);
        for (j = 0; j < 2; j++) {
            Hu3DModelAttrSet(this->wallMdl[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->wall2Mdl[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->hillMdl[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(this->hill2Mdl[j], HU3D_ATTR_DISPOFF);
        }
        return;
    }
    for (k = 0; k < 2; k++) {
        Hu3DModelAttrReset(this->wallMdl[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->wall2Mdl[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->hillMdl[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->hill2Mdl[k], HU3D_ATTR_DISPOFF);
    }
    pos = this->pos;
    move = (8000.0f * d) / 360.0f;
    this->wallX -= move;
    if (this->wallX >= 16000.0f) {
        this->wallX -= 16000.0f;
    }
    pos.x = this->wallX;
    for (l = 0; l < 2; l++) {
        Hu3DModelPosSetV(this->wallMdl[l], &pos);
        Hu3DModelPosSetV(this->wall2Mdl[l], &pos);
        pos.x -= 16000.0f;
    }
    move = (8000.0f * d) / 360.0f;
    this->hillX -= move;
    if (this->hillX >= 16000.0f) {
        this->hillX -= 16000.0f;
    }
    pos.x = this->hillX;
    for (m = 0; m < 2; m++) {
        Hu3DModelPosSetV(this->hillMdl[m], &pos);
        Hu3DModelPosSetV(this->hill2Mdl[m], &pos);
        pos.x -= 16000.0f;
    }
    move = (8000.0f * d) / 360.0f;
    this->goalX -= move;
    if (this->goalX >= 16000.0f) {
        this->goalX -= 16000.0f;
    }
    pos.x = this->goalX;
    pos.x = this->goalX;
    Hu3DModelPosSetV(this->goal2Mdl, &pos);
    Hu3DModelAttrReset(this->goal2Mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->farMdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->goalMdl, HU3D_ATTR_DISPOFF);
}

void fn_1_10E70(M704_OBJ58 *this, float d)
{
    fn_1_10A30(this, -d);
}

void fn_1_10EA4(M704_OBJ58 *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_OBJ58 *))this->state.func)(this);
    }
}

/* Scrolls with the player until their drum reaches the goal. */
void fn_1_10EEC(M704_OBJ58 *this)
{
    M704_PLAYER *player;
    M704_OBJ38 *obj38;

    player = lbl_1_bss_0.player[this->no];
    fn_1_10A30(this, M704_PlayerSpeedGet(player));
    obj38 = lbl_1_bss_0.obj38[this->no];
    if (M704_Obj38GoalF(obj38) == TRUE) {
        M704_Obj58StateSet(this, lbl_1_data_364);
    }
}

void fn_1_10FE0(M704_OBJ58 *this)
{
    M704_GAME *game = lbl_1_bss_0.game;

    if (game->endF) {
        Hu3DModelPosSet(this->goalMdl, this->pos.x - 200.0f, 1400.0f + this->pos.y, this->pos.z);
        M704_Obj58StateSet(this, lbl_1_data_370);
    }
}

void fn_1_11094(M704_OBJ58 *this)
{
}

extern M704_VTBL lbl_1_data_3B8;

static inline void M704_Obj48StateSet(M704_OBJ48 *this, M704_PTMF state)
{
    this->state = state;
}

M704_OBJ48 *fn_1_11098(M704_OBJ48 *this, s16 no, s16 *mdl)
{
    s32 i;

    fn_1_4F8(&this->base, 0x69, 0, 0);
    this->base.vtbl = &lbl_1_data_3B8;
    memset(&this->no, 0, 0xC);
    this->no = (s16)no;
    for (i = 0; i < 1; i++) {
        this->srcMdl[i] = (s16)mdl[i];
    }
    fn_1_111DC(this);
    return this;
}

M704_OBJ48 *fn_1_1114C(M704_OBJ48 *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_3B8;
        for (i = 0; i < 1; i++) {
            Hu3DModelKill(this->mdl[i]);
        }
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

void fn_1_111DC(M704_OBJ48 *this)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        this->mdl[i] = Hu3DModelLink(this->srcMdl[i]);
        Hu3DModelAttrSet(this->mdl[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->mdl[i], 0x40000002);
        Hu3DModelAttrSet(this->mdl[i], 0x40000001);
        Hu3DModelPosSet(this->mdl[i], 0.0f, 0.0f, 0.0f);
        Hu3DMotionTimeSet(this->mdl[i], 0.0f);
        Hu3DModelLayerSet(this->mdl[i], 0);
        Hu3DModelCameraSet(this->mdl[i], 1 << this->no);
    }
    M704_Obj48StateSet(this, lbl_1_data_37C);
}

void fn_1_1133C(M704_OBJ48 *this, float d)
{
    this->rot += d;
    fn_1_367C(&this->rot);
}

void fn_1_11380(M704_OBJ48 *this, float d)
{
    this->rot += -d;
    fn_1_367C(&this->rot);
}

/* Shows the wheel at the given angle and starts it turning. */
void fn_1_113C8(M704_OBJ48 *this, float rot)
{
    Hu3DModelAttrReset(this->mdl[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(this->mdl[0], 0x40000002);
    Hu3DModelRotSet(this->mdl[0], 0.0f, rot, 0.0f);
    this->rot = rot;
    M704_Obj48StateSet(this, lbl_1_data_388);
}

void fn_1_11480(M704_OBJ48 *this)
{
    if (fn_1_1A02C(&this->state)) {
        ((void (*)(M704_OBJ48 *))this->state.func)(this);
    }
}

/* The wheel turns at the player's speed until their drum reaches the goal. */
void fn_1_114C8(M704_OBJ48 *this)
{
    M704_PLAYER *player;
    float rot;
    M704_OBJ38 *obj38;

    player = lbl_1_bss_0.player[this->no];
    this->rot += M704_PlayerSpeedGet(player);
    fn_1_367C(&this->rot);
    rot = this->rot;
    Hu3DModelRotSet(this->mdl[0], 0.0f, rot, 0.0f);
    obj38 = lbl_1_bss_0.obj38[this->no];
    if (obj38->goalF) {
        M704_Obj48StateSet(this, lbl_1_data_394);
    }
}

void fn_1_115FC(M704_OBJ48 *this)
{
    M704_GAME *game = lbl_1_bss_0.game;

    if (game->endF) {
        Hu3DModelAttrReset(this->mdl[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->mdl[0], 0x40000002);
        Hu3DModelRotSet(this->mdl[0], 0.0f, 0.0f, 0.0f);
        M704_Obj48StateSet(this, lbl_1_data_3A0);
    }
}

void fn_1_116C4(M704_OBJ48 *this)
{
    M704_OBJ38 *obj38 = lbl_1_bss_0.obj38[this->no];

    if (obj38->goalF) {
        M704_Obj48StateSet(this, lbl_1_data_3AC);
    }
}

M704_VTBL lbl_1_data_3B8 = { NULL, NULL, { fn_1_11480 } };
M704_VTBL lbl_1_data_3C4 = { NULL, NULL, { fn_1_10EA4 } };
void *lbl_1_data_3D0[4] = { NULL, NULL, (void *)fn_1_1007C, NULL };
