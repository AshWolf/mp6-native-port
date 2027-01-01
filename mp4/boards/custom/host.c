/* The closing ceremony of a party on a board with somebody to wake (awaken.c): he looks in over the scenery, gives the
 * bonus Stars out in the hosts' place, and watches the winner. HostCeremony is such a board's
 * MBEXTINFO ceremony (include/mp6_board_ext.h). */
#include "dolphin.h"
#include "game/audio.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/data.h"
#include "game/process.h"
#include "game/frand.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "mp4_data.h"

#include "../../../src/mp4/god_face.h"
#include "../../../src/mp4/mod_board.h"
#include "mp6_board_ext.h"
#include "awaken.h"
#include "host.h"
#include "lines.h"

#define SCALE 0.15f
#define STAND_X -85.0f      /* both his eyes in the gap between the stage's clouds */
#define STAND_Y 172.0f
#define ALONE_Y 136.0f     /* the stage gone: lower, with room for all of his hat */
#define STAND_Z -1300.0f    /* his mask: behind the clouds */
#define DOWN 1500.0f       /* below that he is out of sight */
#define HOST_OUT 760.0f    /* the hosts make room: this far to the sides */
#define ARMS 4
#define ARM_FIRST 3        /* mask, hood, robe, then the arms; last his hat, which stays on here (village/awaken.py) */

extern BOOL shadowModelDrawF;

static HU3D_MODELID mdl = HU3D_MODELID_NONE, eyes = HU3D_MODELID_NONE;
static HUPROCESS *proc;
static HSF_OBJECT *arm[ARMS];
static int armNum;
static HU3D_MODELID hostMdl[2];
static BOOL hostF, cheerF;
static float up, upTo, aside, asideTo;     /* 0..1: risen; the hosts gone */
static float standX, standY;
static float lookTo, liftTo, smileTo, openTo;
static int mode;                           /* 0 looks ahead, 1 from one to the next, 2 at somebody, 3 follows the winner */
static float seconds;
static GODFACE face;

static float Near(float v, float to, float k)
{
    return v + (to - v) * k;
}

static void EyesHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    (void)modelP;
    if (!shadowModelDrawF && up > 0.0f) {
        GodEyesDraw(*mtx, &face);
    }
}

static void HostProc(void)
{
    int k, blink = 200;

    for (;;) {
        float y, open;

        HuPrcVSleep();
        seconds += 1.0f / 60.0f;
        up += up < upTo ? 1.0f / 110.0f : up > upTo ? -1.0f / 80.0f : 0.0f;
        up = up < 0.0f ? 0.0f : up > 1.0f ? 1.0f : up;
        aside += aside < asideTo ? 1.0f / 40.0f : aside > asideTo ? -1.0f / 40.0f : 0.0f;
        aside = aside < 0.0f ? 0.0f : aside > 1.0f ? 1.0f : aside;
        if (hostF && aside > 0.0f) {
            for (k = 0; k < 2; k++) {
                HuVecF pos;

                Hu3DModelPosGet(hostMdl[k], &pos);
                pos.x = (k ? 1.0f : -1.0f) * (325.0f + HOST_OUT * aside * aside);
                Hu3DModelPosSetV(hostMdl[k], &pos);
            }
        }
        y = standY - DOWN * (1.0f - up) * (1.0f - up) + 9.0f * sinf(0.9f * seconds);
        standX = Near(standX, mode == 3 || cheerF ? -GOD_FACE_X * SCALE : STAND_X, 0.02f); /* the stage gone: in the middle */
        standY = Near(standY, mode == 3 || cheerF ? ALONE_Y : STAND_Y, 0.02f);
        Hu3DModelPosSet(mdl, standX, y, STAND_Z - GOD_FACE_Z * SCALE);
        Hu3DModelPosSet(eyes, standX, y, STAND_Z - GOD_FACE_Z * SCALE);
        for (k = 0; k < armNum; k++) {
            arm[k]->mesh.base.pos.y = 55.0f * sinf(0.5f * seconds + 1.7f * (float)k);
        }
        switch (mode) {
            case 1: /* over the four of them, there and back */
                lookTo = 0.95f * sinf(2.6f * seconds);
                break;
            case 3:
                lookTo = 0.8f * sinf(1.1f * seconds);
                break;
        }
        open = openTo;
        if (--blink < 0) {
            blink = 150 + frandmod(220);
        }
        if (blink < 9 && smileTo < 0.5f) {
            open = 0.0f;
        }
        face.lookX = Near(face.lookX, lookTo, 0.12f);
        face.lookY = Near(face.lookY, liftTo, 0.10f);
        face.smile = Near(face.smile, smileTo, 0.09f);
        face.lid = Near(face.lid, open, 0.35f);
        face.glow = Near(face.glow, up > 0.55f ? 1.0f : 0.0f, 0.06f);
    }
}

/* Which of the board's models he is; -1: none. */
static int GodModel(const MODBOARDINFO *info)
{
    unsigned long long night = 0, after = 0;
    int i;

    for (i = 0; i < info->stageNum; i++) {
        if (info->stage[i].when == MOD_STAGE_LAST_NIGHT) {
            night = info->stage[i].show;
        } else if (info->stage[i].when == MOD_STAGE_AFTER) {
            after = info->stage[i].show;
        }
    }
    for (i = 63; i >= 0 && !(night & after & info->levelModels & (1ULL << i)); i--) {
    }
    return i;
}

/* Model `want` of w3n.bin, by board.c's count (ArchiveScan). */
static void *ModelRead(const MODBOARDINFO *info, int n, int want)
{
    int i, count = 0;

    if (HuDataDirRead(MOD_DATANUM(n, 0)) == NULL) { /* all of it: one file at a time comes in cut short */
        return NULL;
    }
    for (i = 0; i <= want + 4; i++) {
        void *data;

        if (i == info->shyGuyFile || (i >= info->presentFile && i < info->presentFile + info->presentFileNum)) {
            continue;
        }
        data = HuDataSelHeapReadNum(MOD_DATANUM(n, i), HU_MEMNUM_OVL, HEAP_MODEL);
        if (data == NULL) {
            continue;
        }
        if (memcmp(data, "HSFV", 4) == 0 && count++ == want) {
            return data;
        }
        HuDataClose(data);
    }
    return NULL;
}

static void CeremonyMoment(int moment, int players, int num);
static void CeremonyEnd(void);

void HostCeremony(int n, void *parent)
{
    const MODBOARDINFO *info = ModBoardInfoGet(n);
    MBEXTCEREMONY *ceremony = mbExtCeremony();
    HU3D_MODEL *m;
    void *data;
    int model = GodModel(info), k;

    mdl = eyes = HU3D_MODELID_NONE;
    proc = NULL;
    hostF = cheerF = FALSE;
    standX = STAND_X;
    standY = STAND_Y;
    if (model < 0) {
        return;
    }
    data = ModelRead(info, n, model);
    HuDataDirClose(MOD_DATANUM(n, 0));
    if (data == NULL) {
        OSReport("[HOST] w3%d: no model %d\n", n, model);
        return;
    }
    mdl = Hu3DModelCreate(data);
    Hu3DModelScaleSet(mdl, SCALE, SCALE, SCALE);
    Hu3DModelLayerSet(mdl, 0);
    eyes = Hu3DHookFuncCreate(EyesHook);
    Hu3DModelScaleSet(eyes, SCALE, SCALE, SCALE);
    Hu3DModelLayerSet(eyes, 0); /* made after him: drawn after him */
    m = &Hu3DData[mdl];
    armNum = 0;
    for (k = 0; k < m->hsf->objectNum; k++) {
        HSF_OBJECT *o = &m->hsf->object[k];

        if (o->type == HSF_OBJ_MESH && armNum < ARMS + ARM_FIRST) {
            if (armNum >= ARM_FIRST) {
                arm[armNum - ARM_FIRST] = o;
            }
            armNum++;
        }
    }
    armNum = armNum > ARM_FIRST ? armNum - ARM_FIRST : 0;
    memset(&face, 0, sizeof(face));
    face.warm = 1.0f; /* Christmas has come */
    up = upTo = aside = asideTo = seconds = 0.0f;
    lookTo = liftTo = smileTo = 0.0f;
    openTo = 1.0f;
    mode = 0;
    Hu3DModelPosSet(mdl, STAND_X, STAND_Y - DOWN, STAND_Z - GOD_FACE_Z * SCALE);
    Hu3DModelPosSet(eyes, STAND_X, STAND_Y - DOWN, STAND_Z - GOD_FACE_Z * SCALE);
    /* Not drawn before he comes. */
    Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(eyes, HU3D_ATTR_DISPOFF);
    proc = HuPrcChildCreate(HostProc, 200, 0x3000, 0, (HUPROCESS *)parent);
    OSReport("[HOST] closing ceremony: he is there (%d arms)\n", armNum);
    ceremony->plainWindowF = TRUE; /* he gives the Stars */
    ceremony->moment = CeremonyMoment;
    ceremony->end = CeremonyEnd;
    LinesCeremony(n);
}

/* Before the bonus Stars: the hosts make room, he rises and looks at everyone. */
static void Rise(void)
{
    hostMdl[0] = mdresultHostModelGet(0);
    hostMdl[1] = mdresultHostModelGet(1);
    hostF = TRUE;
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(eyes, HU3D_ATTR_DISPOFF);
    asideTo = 1.0f;
    upTo = 1.0f;
    HuPrcSleep(170);
    smileTo = 1.0f;
    HuPrcSleep(50);
    smileTo = 0.0f;
    HuPrcSleep(20);
}

/* A bonus Star is about to go to someone (mask 0), or went: mask has the players' bits, num is how many can win. */
static void Star(int goneF, int mask, int num)
{
    int i, n = 0;

    lookTo = liftTo = smileTo = 0.0f;
    mode = goneF ? 2 : 1;
    liftTo = goneF ? 0.0f : -0.35f;
    for (i = 0; goneF && i < num; i++) {
        if (mask & (1 << i)) {
            lookTo += ((float)i - 0.5f * (float)(num - 1)) / (0.5f * (float)num);
            n++;
        }
    }
    if (n > 0) {
        lookTo /= (float)n;
        smileTo = n < num ? 1.0f : 0.0f;
    }
}

static void Rest(void)
{
    mode = 0;
    lookTo = liftTo = smileTo = 0.0f;
}

static void CeremonyMoment(int moment, int players, int num)
{
    switch (moment) {
        case MBEXT_CEREMONY_BONUS:
            Rise();
            break;
        case MBEXT_CEREMONY_STAR_ASK:
        case MBEXT_CEREMONY_STAR_GIVE:
            Star(moment == MBEXT_CEREMONY_STAR_GIVE, players, num);
            break;
        case MBEXT_CEREMONY_STAR_DONE:
            Rest();
            break;
        case MBEXT_CEREMONY_SPIN: /* before him */
            hostF = FALSE;
            mode = 3;
            smileTo = 0.0f;
            break;
        case MBEXT_CEREMONY_WINNER:
            Rest();
            cheerF = TRUE;
            smileTo = 1.0f;
            break;
    }
}

static void CeremonyEnd(void)
{
    HuPrcKill(proc);
    Hu3DModelKill(eyes);
    Hu3DModelKill(mdl);
}
