/* mods branch -- MP4's sound manager on MusyX. See mp4msm.h.
 *
 * Ported from the MP4 decomp's src/msm/msmsys.c, msmmus.c and msmse.c
 * (Party Board tree); function and field names follow those files so the two
 * can be read side by side. The bank is parsed from big-endian bytes into the
 * host structs below; everything else keeps MP4's logic, including its group
 * stack bookkeeping, which has to match MusyX's LIFO sndPushGroup/sndPopGroup
 * stack exactly.
 *
 * Compiled in the "musyx" flavor; every static here lands in the savestate
 * carve-out (mp6_host_section.h is force-included), like MusyX's own state. */

#include <musyx/musyx.h>
#include <musyx/synthdata.h> /* dataGetFX / dataGetMacro: SePlayFailNote */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp4mx.h"
#include "mp4msm.h"

#define GRP_STACK_A_MAX 4
#define GRP_STACK_B_MAX 10
#define BASE_GRP_MAX 15
#define MUS_PLAYERS (MP4MSM_MUS_CHAN_HOST + MP4MSM_MUS_HOST_CHANS)
#define SE_PLAYERS_MAX 64

/* ---- the bank, in host form ---- */

typedef struct {
    u32 infoOfs, infoSize, auxParamOfs, auxParamSize, grpInfoOfs, grpInfoSize;
    u32 musOfs, musSize, seOfs, seSize, grpDataOfs, grpDataSize, sampOfs, sampSize;
    u32 dummyMusOfs, dummyMusSize, grpSetOfs, grpSetSize;
} MsmHeader;

typedef struct {
    s8 voices, music, sfx, grpMax;
    s16 musMax, seMax;
    s8 musChanMax, stackDepthA, stackDepthB, surroundF;
    s8 auxParamA, auxParamB;
    s32 minMem, aramSize, grpBufSizeA, grpBufSizeB, dummyMusSize;
    s8 baseGrpNum;
    s8 baseGrp[23];
} MsmInfo;

typedef struct {
    u16 gid;
    s8 stackNo, subGrpId;
    u32 dataOfs, dataSize, sampOfs, sampSize;
} MsmGrpInfo;

typedef struct {
    u16 gid, fxId;
    s8 vol, pan;
    s16 pitchBend;
    u8 span, reverb, chorus;
    s8 emitterF, emiComp;
} MsmSe;

typedef struct {
    u16 sgid, sid;
    u32 songOfs, songSize;
    s8 songGrp, vol;
} MsmMus;

/* A loaded group's data: MP4's MSM_GRP_HEAD blob, plus which of its song
 * arrangements have been converted to host order (MusyX's PC build needs
 * sndSwapSongData once per arrangement; reloading the blob resets it). */
typedef struct {
    u8 *buf;
    u32 bufSize;
    u8 *swapped; /* [musMax] */
} MsmGrpBuf;

typedef struct {
    s8 grpId;
    s8 baseGrpF;
    u32 num;
    MsmGrpBuf data;
} MsmGrpStack;

static struct {
    int tried, ok;
    Mp4MsmReadFn read;
    MsmHeader header;
    MsmInfo info;
    s8 grpMax;
    s32 grpNum;
    MsmGrpInfo *grpInfo;
    s8 numGrpSet, grpSetW;
    s8 *grpSetData;
    s8 baseGrpNum;
    MsmGrpBuf grpData[BASE_GRP_MAX];
    s8 grpStackAMax;
    u8 grpStackADepth;
    s8 grpStackAOfs;
    MsmGrpStack grpStackA[GRP_STACK_A_MAX];
    s8 grpStackBMax;
    u8 grpStackBDepth;
    s8 grpStackBOfs;
    MsmGrpStack grpStackB[GRP_STACK_B_MAX];
} sys;

static u32 Be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static u16 Be16(const u8 *p) { return (u16)((p[0] << 8) | p[1]); }

static int ReadRange(u32 ofs, u32 len, void *dst)
{
    if (len == 0) {
        return 1;
    }
    return sys.read != NULL && sys.read(ofs, len, dst);
}

static int GrpBufAlloc(MsmGrpBuf *b, u32 size)
{
    b->buf = (u8 *)malloc(size ? size : 16);
    b->swapped = (u8 *)calloc(sys.info.musMax > 0 ? sys.info.musMax : 1, 1);
    b->bufSize = size;
    return b->buf != NULL && b->swapped != NULL;
}

static int GrpIdValid(s32 grpId) { return grpId >= 0 && grpId < sys.grpMax; }

/* ======================================================================
 * msmsys.c
 * ====================================================================== */

/* Reads group grpId into buf and pushes it to MusyX. The samples go through a
 * scratch buffer: MusyX copies them into (emulated) ARAM during the push. */
static s32 PushGroupData(s32 grpId, MsmGrpBuf *buf)
{
    MsmGrpInfo *gi = &sys.grpInfo[grpId];
    u8 *samp;
    u32 poolOfs, projOfs, sdirOfs;
    int ok;

    if (gi->dataSize < 16 || gi->dataSize > buf->bufSize) {
        printf("[MP4MSM] group %d (%u bytes) doesn't fit its buffer (%u)\n", (int)grpId,
               (unsigned)gi->dataSize, (unsigned)buf->bufSize);
        return MP4MSM_ERR_OUTOFMEM;
    }
    if (!ReadRange(sys.header.grpDataOfs + gi->dataOfs, gi->dataSize, buf->buf)) {
        return MP4MSM_ERR_READFAIL;
    }
    memset(buf->swapped, 0, sys.info.musMax > 0 ? sys.info.musMax : 1);
    samp = (u8 *)malloc(gi->sampSize ? gi->sampSize : 32);
    if (samp == NULL) {
        return MP4MSM_ERR_OUTOFMEM;
    }
    if (!ReadRange(sys.header.sampOfs + gi->sampOfs, gi->sampSize, samp)) {
        free(samp);
        return MP4MSM_ERR_READFAIL;
    }
    poolOfs = Be32(buf->buf);
    projOfs = Be32(buf->buf + 4);
    sdirOfs = Be32(buf->buf + 8);
    ok = poolOfs < gi->dataSize && projOfs < gi->dataSize && sdirOfs < gi->dataSize
         && mp4mx_push_group(buf->buf + projOfs, gi->gid, samp, buf->buf + sdirOfs, buf->buf + poolOfs);
    free(samp);
    if (!ok) {
        printf("[MP4MSM] couldn't push group %d (gid %#x)\n", (int)grpId, gi->gid);
        return MP4MSM_ERR_GRP_FAILPUSH;
    }
    return 0;
}

static s32 msmSysLoadBaseGroup(void)
{
    s32 i, r;

    for (i = 0; i < sys.baseGrpNum; i++) {
        r = PushGroupData(sys.info.baseGrp[i], &sys.grpData[i]);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

static s32 msmSysSearchGroupStack(s32 grpId, s32 no)
{
    MsmGrpStack *stack;
    u32 stackNo;
    s32 i, stackNoB = -1, stackNoA = -1, stackMax;
    u32 maxNo = 0;

    if (sys.grpInfo[grpId].stackNo == 0) {
        stack = sys.grpStackA;
        stackMax = sys.grpStackAMax;
    } else {
        stack = sys.grpStackB;
        stackMax = sys.grpStackBMax;
    }
    for (i = 0; i < stackMax; stack++, i++) {
        if (i == no) {
            continue;
        }
        if ((stackNo = stack->num) != 0) {
            if (stack->baseGrpF == 0 && stackNo > maxNo) {
                maxNo = stackNo;
                stackNoB = -(i + 1);
            }
        } else {
            stackNoA = i;
        }
    }
    return (stackNoA < 0) ? stackNoB : stackNoA;
}

static int msmSysCheckBaseGroupNo(s32 grpId)
{
    s32 i;
    for (i = 0; i < sys.baseGrpNum + sys.grpStackAOfs + sys.grpStackBOfs; i++) {
        if (sys.info.baseGrp[i] == grpId) {
            return 1;
        }
    }
    return 0;
}

static int msmSysCheckBaseGroup(s32 gid)
{
    s32 i;
    for (i = 0; i < sys.baseGrpNum + sys.grpStackAOfs + sys.grpStackBOfs; i++) {
        if (sys.grpInfo[sys.info.baseGrp[i]].gid == gid) {
            return 1;
        }
    }
    return 0;
}

static MsmGrpBuf *msmSysGetGroupDataPtr(s32 grpId)
{
    s32 i;
    for (i = 0; i < sys.baseGrpNum; i++) {
        if (sys.info.baseGrp[i] == grpId) {
            return &sys.grpData[i];
        }
    }
    for (i = 0; i < sys.grpStackAMax; i++) {
        if (sys.grpStackA[i].num != 0 && sys.grpStackA[i].grpId == grpId) {
            return &sys.grpStackA[i].data;
        }
    }
    for (i = 0; i < sys.grpStackBMax; i++) {
        if (sys.grpStackB[i].num != 0 && sys.grpStackB[i].grpId == grpId) {
            return &sys.grpStackB[i].data;
        }
    }
    return NULL;
}

static int msmSysCheckLoadGroupID(s32 gid)
{
    s32 i;
    if (msmSysCheckBaseGroup(gid)) {
        return 1;
    }
    for (i = 0; i < sys.grpStackAMax; i++) {
        if (sys.grpStackA[i].num != 0 && sys.grpInfo[sys.grpStackA[i].grpId].gid == gid) {
            return 1;
        }
    }
    for (i = 0; i < sys.grpStackBMax; i++) {
        if (sys.grpStackB[i].num != 0 && sys.grpInfo[sys.grpStackB[i].grpId].gid == gid) {
            return 1;
        }
    }
    return 0;
}

static s32 msmSysPushGroup(MsmGrpStack *grp, s32 grpId)
{
    s32 r = PushGroupData(grpId, &grp->data);
    if (r != 0) {
        return r;
    }
    grp->grpId = (s8)grpId;
    grp->num = (u32)sys.grpNum++;
    return 0;
}

int mp4msm_del_group_all(void)
{
    MsmGrpStack *grp;
    s32 i;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    for (i = 0; i < sys.grpStackBMax; i++) {
        grp = &sys.grpStackB[i];
        if (grp->num != 0 && grp->baseGrpF == 0) {
            grp->num = 0;
            mp4mx_pop_group();
            sys.grpStackBDepth--;
        }
    }
    for (i = 0; i < sys.grpStackAMax; i++) {
        grp = &sys.grpStackA[i];
        if (grp->num != 0 && grp->baseGrpF == 0) {
            grp->num = 0;
            mp4mx_pop_group();
            sys.grpStackADepth--;
        }
    }
    return 0;
}

int mp4msm_del_group_base(int grpNum)
{
    MsmGrpStack *grp;
    s32 i, j;
    s8 level = 0, stackBF = 0;
    u32 grpMaxNum;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (sys.grpStackAOfs + sys.grpStackBOfs == 0) {
        return 0;
    }
    if (grpNum >= sys.grpStackAOfs + sys.grpStackBOfs) {
        grpNum = 0;
    }
    if (grpNum != 0) {
        mp4msm_del_group_all();
        for (i = 0; i < grpNum; i++) {
            grpMaxNum = 0;
            for (j = 0; j < sys.grpStackAMax; j++) {
                grp = &sys.grpStackA[j];
                if (grp->num > grpMaxNum) {
                    grpMaxNum = grp->num;
                    level = (s8)j;
                    stackBF = 0;
                }
            }
            for (j = 0; j < sys.grpStackBMax; j++) {
                grp = &sys.grpStackB[j];
                if (grp->num > grpMaxNum) {
                    grpMaxNum = grp->num;
                    level = (s8)j;
                    stackBF = 1;
                }
            }
            if (!stackBF) {
                grp = &sys.grpStackA[level];
                sys.grpStackADepth--;
                sys.grpStackAOfs--;
            } else {
                grp = &sys.grpStackB[level];
                sys.grpStackBDepth--;
                sys.grpStackBOfs--;
            }
            mp4mx_pop_group();
            grp->baseGrpF = 0;
            grp->num = 0;
        }
    } else {
        for (i = 0; i < sys.grpStackAMax; i++) {
            grp = &sys.grpStackA[i];
            if (grp->num != 0) {
                mp4mx_pop_group();
                grp->baseGrpF = 0;
                grp->num = 0;
            }
        }
        for (i = 0; i < sys.grpStackBMax; i++) {
            grp = &sys.grpStackB[i];
            if (grp->num != 0) {
                mp4mx_pop_group();
                grp->baseGrpF = 0;
                grp->num = 0;
            }
        }
        sys.grpStackBOfs = 0;
        sys.grpStackBDepth = 0;
        sys.grpStackAOfs = 0;
        sys.grpStackADepth = 0;
    }
    return 0;
}

int mp4msm_load_group_base(int grpId)
{
    s32 baseNum, level, stackNo, r;
    MsmGrpStack *grp;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (grpId < 1 || grpId >= sys.grpMax) {
        return MP4MSM_ERR_INVALIDID;
    }
    r = mp4msm_del_group_all();
    if (r != 0) {
        return r;
    }
    baseNum = sys.baseGrpNum + sys.grpStackAOfs + sys.grpStackBOfs;
    if (msmSysCheckBaseGroupNo(grpId)) {
        return 0;
    }
    if (baseNum >= BASE_GRP_MAX) {
        return MP4MSM_ERR_STACK_OVERFLOW;
    }
    level = msmSysSearchGroupStack(grpId, -1);
    if (level < 0) {
        return MP4MSM_ERR_STACK_OVERFLOW;
    }
    stackNo = sys.grpInfo[grpId].stackNo;
    grp = stackNo == 0 ? &sys.grpStackA[level] : &sys.grpStackB[level];
    r = msmSysPushGroup(grp, grpId);
    if (r != 0) {
        return r;
    }
    sys.info.baseGrp[baseNum] = (s8)grpId;
    grp->baseGrpF = 1;
    if (stackNo == 0) {
        sys.grpStackAOfs++;
        sys.grpStackADepth++;
    } else {
        sys.grpStackBOfs++;
        sys.grpStackBDepth++;
    }
    return 0;
}

int mp4msm_load_group_set(int grpSet)
{
    s8 grpId[16];
    s32 r, level, i, grpSetNum = 0;
    const s8 *p;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (sys.numGrpSet == 0 || grpSet < 0 || grpSet >= sys.numGrpSet) {
        return 0;
    }
    r = mp4msm_del_group_all();
    if (r != 0) {
        return r;
    }
    p = &sys.grpSetData[sys.grpSetW * grpSet];
    sys.grpStackADepth = (u8)sys.grpStackAOfs;
    for (i = 0; i < sys.grpSetW && p[i] != 0; i++) {
        s8 g = p[i];
        if (!GrpIdValid(g) || msmSysCheckBaseGroupNo(g)) {
            continue;
        }
        if (sys.grpInfo[g].stackNo == 1) {
            if (grpSetNum < (s32)sizeof(grpId)) {
                grpId[grpSetNum++] = g;
            }
        } else {
            level = msmSysSearchGroupStack(g, -1);
            if (level < 0) {
                return MP4MSM_ERR_STACK_OVERFLOW;
            }
            r = msmSysPushGroup(&sys.grpStackA[level], g);
            if (r != 0) {
                return r;
            }
            sys.grpStackADepth++;
        }
    }
    sys.grpStackBDepth = (u8)sys.grpStackBOfs;
    for (i = 0; i < grpSetNum; i++) {
        level = msmSysSearchGroupStack(grpId[i], -1);
        if (level < 0) {
            return MP4MSM_ERR_STACK_OVERFLOW;
        }
        r = msmSysPushGroup(&sys.grpStackB[level], grpId[i]);
        if (r != 0) {
            return r;
        }
        sys.grpStackBDepth++;
    }
    return 0;
}

static s32 msmSysLoadGroupSub(s32 grpId)
{
    s32 grpIdResult = 0, i, level, r;
    u8 *stackDepth;
    MsmGrpStack *grpStack;
    MsmGrpInfo *gi = &sys.grpInfo[grpId];

    if (gi->stackNo == 0) {
        grpStack = sys.grpStackA;
        stackDepth = &sys.grpStackADepth;
    } else {
        grpStack = sys.grpStackB;
        stackDepth = &sys.grpStackBDepth;
    }
    if (gi->subGrpId != 0 && GrpIdValid(gi->subGrpId)) {
        if (!msmSysCheckBaseGroup(sys.grpInfo[gi->subGrpId].gid)) {
            level = -1;
            for (i = 0; i < 2; i++) {
                level = msmSysSearchGroupStack(gi->subGrpId, level);
                if (level < 0) {
                    level = -(level + 1);
                    (*stackDepth)--;
                    mp4mx_pop_group();
                    grpIdResult = grpStack[level].grpId;
                    grpStack[level].num = 0;
                }
            }
            r = msmSysPushGroup(&grpStack[level], gi->subGrpId);
            if (r != 0) {
                return r;
            }
            (*stackDepth)++;
        }
    }
    level = msmSysSearchGroupStack(grpId, -1);
    if (level < 0) {
        level = -(level + 1);
        (*stackDepth)--;
        mp4mx_pop_group();
        grpIdResult = grpStack[level].grpId;
    }
    r = msmSysPushGroup(&grpStack[level], grpId);
    if (r == 0) {
        r = grpIdResult;
    }
    (*stackDepth)++;
    return r;
}

int mp4msm_load_group(int grpId)
{
    MsmGrpStack *grp;
    s32 i, r, pushResult;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (grpId == 0) {
        return msmSysLoadBaseGroup();
    }
    if (!GrpIdValid(grpId)) {
        return MP4MSM_ERR_INVALIDID;
    }
    if (msmSysCheckLoadGroupID(sys.grpInfo[grpId].gid)) {
        return 0;
    }
    if (sys.grpInfo[grpId].stackNo == 0) {
        /* MusyX's stack is LIFO: stack B's loose groups sit above stack A's, so
         * they come off first and go back on after (msmSysPopGroup). */
        for (i = 0; i < sys.grpStackBMax; i++) {
            grp = &sys.grpStackB[i];
            if (grp->num != 0 && grp->baseGrpF == 0) {
                mp4mx_pop_group();
            }
        }
        r = msmSysLoadGroupSub(grpId);
        for (i = 0; i < sys.grpStackBMax; i++) {
            grp = &sys.grpStackB[i];
            if (grp->num != 0 && grp->baseGrpF == 0) {
                pushResult = msmSysPushGroup(grp, grp->grpId);
                if (pushResult != 0) {
                    return pushResult;
                }
            }
        }
    } else {
        r = msmSysLoadGroupSub(grpId);
    }
    return r;
}

/* ---- aux effects (msmsys.c: msmSysSetAuxParam, msmSysSetAux) ----
 *
 * The bank carries a table of effect presets (0x28 bytes each: type, then the
 * effect's parameters); info.auxParamA/B pick the boot presets for aux bus A
 * and B (MSM_AUXNO_NULL = that bus has no effect, ever) and MP4's audio.c
 * switches presets per overlay. mpgcsnd.msm has 16: preset 0 is the
 * high-quality reverb (coloration 0.5, mix 0.8, time 1.5 s, damping 0.5,
 * pre-delay 10 ms), presets 1-15 are three-tap delays; A boots with 0 and B
 * with 1, and minigames only change B. The effects themselves are MusyX's
 * (extern/musyx/src/musyx/runtime/StdReverb, Delay, ...), run by the PC mixer
 * on the aux buses and mixed back into the output (hw_mixer_pc.c). */

#define MSM_AUXNO_NULL -2
#define MSM_AUXNO_UNSET -1
#define MSM_AUX_REVERBHI 0
#define MSM_AUX_REVERBSTD 1
#define MSM_AUX_CHORUS 2
#define MSM_AUX_DELAY 3
#define MSM_ERR_INVALID_AUXPARAM -31 /* MP4's game/msm.h */
#define MSM_AUXPARAM_SIZE 0x28

typedef struct {
    s8 type;
    union {
        struct { u32 tempDisableFX; f32 coloration, mix, time, damping, preDelay, crosstalk; } rev;
        struct { u32 baseDelay, variation, period; } chorus;
        struct { u32 delay[3], feedback[3], output[3]; } delay;
    };
} MsmAuxParam;

typedef union {
    SND_AUX_REVERBHI revHi;
    SND_AUX_REVERBSTD revStd;
    SND_AUX_CHORUS chorus;
    SND_AUX_DELAY delay;
} MsmAux;

static struct {
    MsmAuxParam *param;
    s32 paramNum;
    s8 paramNo[2];
    MsmAux aux[2]; /* 0: bus A, 1: bus B */
} auxSys;

static f32 BeF32(const u8 *p)
{
    u32 v = Be32(p);
    f32 f;
    memcpy(&f, &v, sizeof(f));
    return f;
}

/* msmSysInit's aux part: reads the preset table. */
static int msmSysAuxParamLoad(void)
{
    u8 *tab;
    s32 i, j;

    auxSys.paramNo[0] = sys.info.auxParamA == MSM_AUXNO_NULL ? MSM_AUXNO_NULL : MSM_AUXNO_UNSET;
    auxSys.paramNo[1] = sys.info.auxParamB == MSM_AUXNO_NULL ? MSM_AUXNO_NULL : MSM_AUXNO_UNSET;
    auxSys.paramNum = (s32)(sys.header.auxParamSize / MSM_AUXPARAM_SIZE);
    if (auxSys.paramNum <= 0) {
        auxSys.paramNum = 0;
        return 1;
    }
    tab = (u8 *)malloc(sys.header.auxParamSize);
    auxSys.param = (MsmAuxParam *)calloc((size_t)auxSys.paramNum, sizeof(MsmAuxParam));
    if (tab == NULL || auxSys.param == NULL
        || !ReadRange(sys.header.auxParamOfs, sys.header.auxParamSize, tab)) {
        free(tab);
        free(auxSys.param);
        auxSys.param = NULL;
        auxSys.paramNum = 0;
        return 0;
    }
    for (i = 0; i < auxSys.paramNum; i++) {
        const u8 *p = tab + i * MSM_AUXPARAM_SIZE;
        MsmAuxParam *a = &auxSys.param[i];
        a->type = (s8)p[0];
        switch (a->type) {
        case MSM_AUX_REVERBHI:
        case MSM_AUX_REVERBSTD:
            a->rev.tempDisableFX = Be32(p + 4);
            a->rev.coloration = BeF32(p + 8);
            a->rev.mix = BeF32(p + 12);
            a->rev.time = BeF32(p + 16);
            a->rev.damping = BeF32(p + 20);
            a->rev.preDelay = BeF32(p + 24);
            a->rev.crosstalk = BeF32(p + 28);
            break;
        case MSM_AUX_CHORUS:
            a->chorus.baseDelay = Be32(p + 4);
            a->chorus.variation = Be32(p + 8);
            a->chorus.period = Be32(p + 12);
            break;
        case MSM_AUX_DELAY:
            for (j = 0; j < 3; j++) {
                a->delay.delay[j] = Be32(p + 4 + j * 4);
                a->delay.feedback[j] = Be32(p + 16 + j * 4);
                a->delay.output[j] = Be32(p + 28 + j * 4);
            }
            break;
        }
    }
    free(tab);
    return 1;
}

/* msmSysSetAuxParam: auxA/auxB >= 0 pick a preset for that bus, anything
 * else keeps the current one. Returns nonzero on failure. */
static s32 msmSysSetAuxParam(s32 auxA, s32 auxB)
{
    SND_AUX_CALLBACK auxcb[2];
    bool result = TRUE;
    s32 i;

    if (auxSys.paramNo[0] != MSM_AUXNO_NULL && auxA >= 0 && auxA < auxSys.paramNum) {
        auxSys.paramNo[0] = (s8)auxA;
    }
    if (auxSys.paramNo[1] != MSM_AUXNO_NULL && auxB >= 0 && auxB < auxSys.paramNum) {
        auxSys.paramNo[1] = (s8)auxB;
    }
    if (auxSys.paramNo[0] < 0 && auxSys.paramNo[1] < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        MsmAuxParam *auxParam;
        MsmAux *aux;

        auxcb[i] = NULL;
        if (auxSys.paramNo[i] < 0) {
            continue;
        }
        auxParam = &auxSys.param[auxSys.paramNo[i]];
        aux = &auxSys.aux[i];
        switch (auxParam->type) {
        case MSM_AUX_REVERBHI:
            auxcb[i] = sndAuxCallbackReverbHI;
            aux->revHi.tempDisableFX = (bool8)auxParam->rev.tempDisableFX;
            aux->revHi.coloration = auxParam->rev.coloration;
            aux->revHi.mix = auxParam->rev.mix;
            aux->revHi.time = auxParam->rev.time;
            aux->revHi.damping = auxParam->rev.damping;
            aux->revHi.preDelay = auxParam->rev.preDelay;
            aux->revHi.crosstalk = auxParam->rev.crosstalk;
            result = sndAuxCallbackPrepareReverbHI(&aux->revHi);
            break;
        case MSM_AUX_REVERBSTD:
            auxcb[i] = sndAuxCallbackReverbSTD;
            aux->revStd.tempDisableFX = (bool8)auxParam->rev.tempDisableFX;
            aux->revStd.coloration = auxParam->rev.coloration;
            aux->revStd.mix = auxParam->rev.mix;
            aux->revStd.time = auxParam->rev.time;
            aux->revStd.damping = auxParam->rev.damping;
            aux->revStd.preDelay = auxParam->rev.preDelay;
            result = sndAuxCallbackPrepareReverbSTD(&aux->revStd);
            break;
        case MSM_AUX_CHORUS:
            auxcb[i] = sndAuxCallbackChorus;
            aux->chorus.baseDelay = auxParam->chorus.baseDelay;
            aux->chorus.variation = auxParam->chorus.variation;
            aux->chorus.period = auxParam->chorus.period;
            result = sndAuxCallbackPrepareChorus(&aux->chorus);
            break;
        case MSM_AUX_DELAY:
            auxcb[i] = sndAuxCallbackDelay;
            memcpy(aux->delay.delay, auxParam->delay.delay, sizeof(aux->delay.delay));
            memcpy(aux->delay.feedback, auxParam->delay.feedback, sizeof(aux->delay.feedback));
            memcpy(aux->delay.output, auxParam->delay.output, sizeof(aux->delay.output));
            result = sndAuxCallbackPrepareDelay(&aux->delay);
            break;
        }
        if (!result) {
            return 1;
        }
    }
    sndSetAuxProcessingCallbacks(0, auxcb[0], &auxSys.aux[0], 0xFF, 0, auxcb[1], &auxSys.aux[1], 0xFF, 0);
    return 0;
}

/* msmSysSetAux: detach both effects (under MusyX's lock, so the audio thread
 * is done with them), free them, then set up the new pair. */
int mp4msm_set_aux(int auxA, int auxB)
{
    s32 i;

    if (!sys.ok) {
        return 0;
    }
    sndSetAuxProcessingCallbacks(0, NULL, NULL, 0, 0, NULL, NULL, 0, 0);
    for (i = 1; i >= 0; i--) {
        if (auxSys.paramNo[i] < 0) {
            continue;
        }
        switch (auxSys.param[auxSys.paramNo[i]].type) {
        case MSM_AUX_REVERBHI:
            sndAuxCallbackShutdownReverbHI(&auxSys.aux[i].revHi);
            break;
        case MSM_AUX_REVERBSTD:
            sndAuxCallbackShutdownReverbSTD(&auxSys.aux[i].revStd);
            break;
        case MSM_AUX_CHORUS:
            sndAuxCallbackShutdownChorus(&auxSys.aux[i].chorus);
            break;
        case MSM_AUX_DELAY:
            sndAuxCallbackShutdownDelay(&auxSys.aux[i].delay);
            break;
        }
    }
    if (msmSysSetAuxParam(auxA, auxB) != 0) {
        return MSM_ERR_INVALID_AUXPARAM;
    }
    return 0;
}

int mp4msm_song_count(void) { return sys.ok ? sys.info.musMax : 0; }

/* ======================================================================
 * msmmus.c
 * ====================================================================== */

typedef struct {
    s16 musId;
    s8 baseVol, vol, status, busyF;
    SND_SEQID seqId;
    u8 *songBuf;
    void *arrfile;
    s32 fadeMaxTime, fadeTime;
    s8 fadeVol;
    s32 pauseOnMaxTime, pauseOnTime;
    s8 pauseOnVol;
    s32 pauseOffMaxTime, pauseOffTime;
    s8 startVol, targetVol;
    SND_PLAYPARA playPara;
} MusPlayer;

static struct {
    s16 musMax;
    s8 musChanMax; /* players MP4 code may use (its bank's musChanMax) */
    s8 numPlay, baseGrpNumPlay;
    MsmMus *musData;
    u32 dummyMusOfs;
    MusPlayer player[MUS_PLAYERS];
} mus;

static int MusChanValid(int chan) { return chan >= 0 && chan < MUS_PLAYERS; }

static u8 MusVolume(const MusPlayer *p)
{
    return (u8)(p->baseVol * p->vol * p->fadeVol * p->pauseOnVol / (127 * 127 * 127));
}

static void msmMusPauseSub(MusPlayer *player, int pause, s32 speed)
{
    s32 time = speed / 15;

    if (pause) {
        if (player->status == MP4MSM_MUS_PLAY) {
            if (time != 0) {
                player->pauseOnTime = time;
                player->pauseOnMaxTime = time;
                player->pauseOnVol = 127;
            } else {
                sndSeqPause(player->seqId);
                player->pauseOnVol = 0;
            }
            player->status = MP4MSM_MUS_PAUSE;
        }
    } else if (player->status == MP4MSM_MUS_PAUSE) {
        if (time != 0) {
            if (player->pauseOnMaxTime != 0) {
                player->pauseOnMaxTime = -time;
            } else {
                sndSeqContinue(player->seqId);
                player->pauseOnMaxTime = -time;
                player->pauseOnTime = 0;
                player->pauseOnVol = 0;
            }
        } else {
            sndSeqContinue(player->seqId);
            player->pauseOnVol = 127;
            sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
        }
        player->status = MP4MSM_MUS_PLAY;
    }
}

static void msmMusPauseFade(MusPlayer *player)
{
    if (player->pauseOnMaxTime > 0) {
        if (--player->pauseOnTime == 0) {
            player->pauseOnMaxTime = 0;
            player->pauseOnVol = 0;
            sndSeqPause(player->seqId);
        } else {
            player->pauseOnVol = (s8)(player->pauseOnTime * 127 / player->pauseOnMaxTime);
            sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
        }
    } else if (player->pauseOnMaxTime < 0) {
        if (++player->pauseOnTime >= -player->pauseOnMaxTime) {
            player->pauseOnMaxTime = 0;
            player->pauseOnVol = 127;
        } else {
            player->pauseOnVol = (s8)(player->pauseOnTime * 127 / -player->pauseOnMaxTime);
        }
        sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
    }
}

static void msmMusFade(MusPlayer *player)
{
    if (player->status != MP4MSM_MUS_PLAY) {
        return;
    }
    if (player->fadeMaxTime > 0) {
        if (--player->fadeTime == 0) {
            player->fadeMaxTime = 0;
            sndSeqStop(player->seqId);
            player->status = MP4MSM_MUS_STOP;
        } else {
            player->fadeVol = (s8)(player->fadeTime * 127 / player->fadeMaxTime);
            sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
        }
    } else if (player->fadeMaxTime < 0) {
        if (++player->fadeTime >= -player->fadeMaxTime) {
            player->fadeMaxTime = 0;
            player->fadeVol = 127;
        } else {
            player->fadeVol = (s8)(player->fadeTime * 127 / -player->fadeMaxTime);
        }
        sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
    }
}

static void msmMusPeriodicProc(void)
{
    s32 i;
    MusPlayer *player;

    mus.numPlay = mus.baseGrpNumPlay = 0;
    for (i = 0; i < MUS_PLAYERS; i++) {
        player = &mus.player[i];
        if (player->busyF) {
            continue;
        }
        switch (player->status) {
        case MP4MSM_MUS_STOP:
        case MP4MSM_MUS_PLAY:
            if (!sndSeqGetValid(player->seqId)) {
                player->status = MP4MSM_MUS_DONE;
            }
            break;
        }
        if (player->status == MP4MSM_MUS_DONE) {
            continue;
        }
        /* (sic) MP4 counts base-group songs in numPlay and the rest in baseGrpNumPlay. */
        if (msmSysCheckBaseGroup(mus.musData[player->musId].sgid)) {
            mus.numPlay++;
        } else {
            mus.baseGrpNumPlay++;
        }
        msmMusPauseFade(player);
        if (player->status == MP4MSM_MUS_PLAY && player->pauseOffMaxTime != 0) {
            if (++player->pauseOffTime >= player->pauseOffMaxTime) {
                player->pauseOffMaxTime = 0;
                player->baseVol = player->targetVol;
            } else {
                player->baseVol = (s8)(player->startVol
                                       + player->pauseOffTime * (player->targetVol - player->startVol)
                                             / player->pauseOffMaxTime);
            }
            sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
        }
        msmMusFade(player);
    }
}

int mp4msm_mus_midi_ctrl(int chan, int channel, int ctrl)
{
    MusPlayer *player;

    if (!sys.ok) {
        return 0;
    }
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    player = &mus.player[chan];
    if (sndSeqGetValid(player->seqId)) {
        return sndSeqGetMidiCtrl(player->seqId, (u8)(channel & 0xF), (u8)ctrl);
    }
    return 0;
}

int mp4msm_mus_num_play(int baseGrp)
{
    if (!sys.ok) {
        return 0;
    }
    return baseGrp ? mus.baseGrpNumPlay : mus.baseGrpNumPlay + mus.numPlay;
}

int mp4msm_mus_status(int chan)
{
    if (!sys.ok) {
        return MP4MSM_MUS_DONE;
    }
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    return mus.player[chan].status;
}

void mp4msm_mus_master_volume(int vol)
{
    if (sys.ok) {
        sndMasterVolume((u8)(vol & 127), 0, 1, 0);
    }
}

int mp4msm_mus_set_vol(int chan, int vol, int fadeMs)
{
    MusPlayer *player;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    player = &mus.player[chan];
    player->pauseOffMaxTime = fadeMs / 15;
    if (player->pauseOffMaxTime != 0) {
        player->busyF = 1;
        player->pauseOffTime = 0;
        player->startVol = player->baseVol;
        player->targetVol = (s8)(vol & 127);
        player->busyF = 0;
    } else {
        player->baseVol = (s8)(vol & 127);
        sndSeqVolume(MusVolume(player), 0, player->seqId, 0);
    }
    return 0;
}

void mp4msm_mus_pause_all(int pause, int speedMs)
{
    s32 i;

    if (!sys.ok) {
        return;
    }
    for (i = 0; i < MUS_PLAYERS; i++) {
        MusPlayer *player = &mus.player[i];
        if (player->status != MP4MSM_MUS_DONE) {
            player->busyF = 1;
            msmMusPauseSub(player, pause, speedMs);
            player->busyF = 0;
        }
    }
}

int mp4msm_mus_pause(int chan, int pause, int speedMs)
{
    MusPlayer *player;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    player = &mus.player[chan];
    player->busyF = 1;
    msmMusPauseSub(player, pause, speedMs);
    player->busyF = 0;
    return 0;
}

static void MusStopSub(MusPlayer *player, s32 speed)
{
    player->fadeMaxTime = speed / 15;
    if (player->fadeMaxTime != 0) {
        player->fadeTime = player->fadeMaxTime;
        player->fadeVol = 127;
    } else {
        sndSeqStop(player->seqId);
        player->status = MP4MSM_MUS_STOP;
    }
}

void mp4msm_mus_stop_all(int checkGrp, int speedMs)
{
    s32 i;

    if (!sys.ok) {
        return;
    }
    for (i = 0; i < MUS_PLAYERS; i++) {
        MusPlayer *player = &mus.player[i];
        if (player->status == MP4MSM_MUS_DONE) {
            continue;
        }
        player->busyF = 1;
        if (!checkGrp || !msmSysCheckBaseGroup(mus.musData[player->musId].sgid)) {
            MusStopSub(player, speedMs);
        }
        player->busyF = 0;
    }
}

int mp4msm_mus_stop(int chan, int speedMs)
{
    MusPlayer *player;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    player = &mus.player[chan];
    player->busyF = 1;
    if (player->status != MP4MSM_MUS_DONE) {
        MusStopSub(player, speedMs);
    }
    player->busyF = 0;
    return 0;
}

int mp4msm_song_group(int musId)
{
    if (!sys.ok || musId < 0 || musId >= mus.musMax) {
        return -1;
    }
    return mus.musData[musId].sgid == 0xFFFF ? -1 : mus.musData[musId].songGrp;
}

int mp4msm_mus_play(int musId, const Mp4MsmMusParam *musParam)
{
    MsmMus *m;
    MusPlayer *player;
    s32 flag, chan, songBytes;
    SND_SEQID seqId;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (musId < 0 || musId >= mus.musMax) {
        return MP4MSM_ERR_INVALIDID;
    }
    m = &mus.musData[musId];
    if (m->sgid == 0xFFFF) {
        return MP4MSM_ERR_REMOVEDID;
    }
    if (!msmSysCheckLoadGroupID(m->sgid)) {
        return MP4MSM_ERR_GRP_NOTLOADED;
    }
    flag = musParam != NULL ? musParam->flag : 0;
    chan = (flag & MP4MSM_MUSPARAM_CHAN) ? musParam->chan : 0;
    if (!MusChanValid(chan)) {
        return MP4MSM_ERR_OUTOFMUS;
    }
    player = &mus.player[chan];
    if (player->status != MP4MSM_MUS_DONE) {
        sndSeqStop(player->seqId);
    }
    if (m->songGrp < 0) {
        /* A "dummy" song: streamed from its own region into the player's buffer. */
        songBytes = (s32)m->songSize;
        if (player->songBuf == NULL || songBytes <= 0 || songBytes > sys.info.dummyMusSize) {
            return MP4MSM_ERR_INVALIDFILE;
        }
        if (player->musId != musId || player->arrfile != player->songBuf) {
            if (!ReadRange(m->songOfs + mus.dummyMusOfs, (u32)songBytes, player->songBuf)
                || !mp4mx_swap_song(player->songBuf, (u32)songBytes)) {
                return MP4MSM_ERR_READFAIL;
            }
            player->arrfile = player->songBuf;
        }
    } else {
        MsmGrpBuf *g = msmSysGetGroupDataPtr(m->songGrp);
        u32 sngOfs;
        u8 *arr;
        if (g == NULL) {
            return MP4MSM_ERR_MUSGRP_NOTLOADED;
        }
        sngOfs = Be32(g->buf + 12); /* MSM_GRP_HEAD.sngOfs: MusyX leaves the head as it was */
        if ((u64)sngOfs + m->songOfs + m->songSize > g->bufSize) {
            return MP4MSM_ERR_INVALIDFILE;
        }
        arr = g->buf + sngOfs + m->songOfs;
        if (!g->swapped[musId]) {
            if (!mp4mx_swap_song(arr, m->songSize)) {
                printf("[MP4MSM] song %#x: arrangement didn't convert\n", musId);
                return MP4MSM_ERR_INVALIDFILE;
            }
            g->swapped[musId] = 1;
        }
        player->arrfile = arr;
    }
    player->busyF = 1;
    player->vol = m->vol;
    player->pauseOffMaxTime = 0;
    player->pauseOnMaxTime = 0;
    player->fadeMaxTime = 0;
    player->pauseOnVol = 127;
    player->fadeVol = 127;
    memset(&player->playPara, 0, sizeof(player->playPara));
    player->playPara.flags = SND_PLAYPARA_VOLUME;
    player->playPara.volume.time = 0;
    player->baseVol = (flag & MP4MSM_MUSPARAM_VOL) ? (s8)musParam->vol : 127;
    player->playPara.volume.target = (u8)(player->vol * player->fadeVol * player->baseVol / 16129);
    if (flag & MP4MSM_MUSPARAM_PAUSE) {
        player->playPara.flags |= SND_PLAYPARA_PAUSE;
    }
    if (flag & MP4MSM_MUSPARAM_SPEED) {
        player->playPara.flags |= SND_PLAYPARA_SPEED;
        player->playPara.speed = (u16)(musParam->speed * 256 / 100);
    }
    if (flag & MP4MSM_MUSPARAM_FADESPEED) {
        player->fadeMaxTime = -(musParam->fadeSpeed / 15);
        if (player->fadeMaxTime != 0) {
            player->fadeTime = 0;
            player->fadeVol = 0;
            player->playPara.volume.target = 0;
        }
    }
    seqId = sndSeqPlay(m->sgid, m->sid, player->arrfile, &player->playPara);
    if (seqId == SND_ID_ERROR) {
        player->busyF = 0;
        printf("[MP4MSM] song %#x: sndSeqPlay failed\n", musId);
        return MP4MSM_ERR_PLAYFAIL;
    }
    player->seqId = seqId;
    player->musId = (s16)musId;
    player->status = (player->playPara.flags & SND_PLAYPARA_PAUSE) ? MP4MSM_MUS_PAUSE : MP4MSM_MUS_PLAY;
    player->busyF = 0;
    return chan;
}

/* ======================================================================
 * msmse.c
 * ====================================================================== */

#define SE_PLAYER_EMIT (1 << 0)
/* MP4's own numbers: msmSePlay sets 2 (named MSM_SE_PAUSEIN in game/msm.h), a stop sets 1, a
 * pause 3 (MSM_SE_PAUSEOUT); the periodic pass checks the voice in states 1 and 2. */
#define SE_STATUS_DONE 0
#define SE_STATUS_STOP 1
#define SE_STATUS_PLAY 2
#define SE_STATUS_PAUSEIN 2
#define SE_STATUS_PAUSEOUT 3

typedef struct {
    SND_VOICEID vid;
    s32 no;
    s16 seId;
    s8 status, busyF, vol, pan;
    s16 pitch;
    s8 span, auxAVol, auxBVol;
    u8 flag;
    SND_PARAMETER_INFO paramInfo;
    SND_PARAMETER param[5];
    s8 baseVol, basePan;
    s16 basePitch;
    s32 fadeMaxTime, fadeTime;
    s8 fadeVol;
    s32 pauseMaxTime, pauseTime;
    s8 pauseVol;
    SND_EMITTER emitter;
    SND_FVECTOR emiPos, emiDir;
    s8 emitterF;
} SePlayer;

static struct {
    s32 seMax;
    s8 sfx;
    s8 baseGrpNumPlay, numPlay;
    s32 no;
    MsmSe *seData;
    SePlayer player[SE_PLAYERS_MAX];
    SND_LISTENER listener;
    SND_FVECTOR listenerPos, listenerDir, listenerHeading, listenerUp;
    float sndDist;
    u16 groupId;
    u16 listenerF;
} se;

static u8 SeVolume(const SePlayer *p)
{
    return (u8)(p->vol * p->baseVol * p->fadeVol * p->pauseVol / (127 * 127 * 127));
}

static int SeIsEmitter(const SePlayer *p) { return (p->flag & SE_PLAYER_EMIT) && p->emitterF == 1; }

static void SeApplyVolume(SePlayer *p)
{
    if (SeIsEmitter(p)) {
        p->emiDir.x = p->emiDir.y = p->emiDir.z = 0.0f;
        sndUpdateEmitter(&p->emitter, &p->emiPos, &p->emiDir, SeVolume(p), NULL);
    } else {
        sndFXVolume(p->vid, SeVolume(p));
    }
}

static void SeKill(SePlayer *p)
{
    if (SeIsEmitter(p)) {
        sndRemoveEmitter(&p->emitter);
    } else {
        sndFXKeyOff(p->vid);
    }
}

static void msmSeFade(SePlayer *player)
{
    if (player->status == SE_STATUS_PAUSEOUT) {
        return;
    }
    if (player->fadeMaxTime > 0) {
        if (--player->fadeTime == 0) {
            player->fadeMaxTime = 0;
            player->status = SE_STATUS_STOP;
            SeKill(player);
        } else {
            player->fadeVol = (s8)(player->fadeTime * 127 / player->fadeMaxTime);
            SeApplyVolume(player);
        }
    } else if (player->fadeMaxTime < 0) {
        if (++player->fadeTime >= -player->fadeMaxTime) {
            player->fadeMaxTime = 0;
            player->fadeVol = 127;
        } else {
            player->fadeVol = (s8)(player->fadeTime * 127 / -player->fadeMaxTime);
        }
        SeApplyVolume(player);
    }
}

static void msmSePauseSub(SePlayer *player, int pause, s32 speed)
{
    s32 time = speed / 15;

    if (pause) {
        if (player->status == SE_STATUS_PAUSEIN) {
            if (time != 0) {
                player->pauseMaxTime = player->pauseTime = time;
                player->pauseVol = 127;
            } else {
                player->pauseVol = 0;
                sndFXVolume(player->vid, SeVolume(player));
            }
            player->status = SE_STATUS_PAUSEOUT;
        }
    } else if (player->status == SE_STATUS_PAUSEOUT) {
        if (time != 0) {
            if (player->pauseMaxTime != 0) {
                player->pauseMaxTime = -time;
            } else {
                player->pauseMaxTime = -time;
                player->pauseTime = 0;
                player->pauseVol = 0;
            }
        } else {
            player->pauseVol = 127;
            sndFXVolume(player->vid, SeVolume(player));
        }
        player->status = SE_STATUS_PAUSEIN;
    }
}

static SePlayer *msmSeSearchEntry(s32 seNo)
{
    s32 i;
    for (i = 0; i < se.sfx; i++) {
        if (se.player[i].status != SE_STATUS_DONE && se.player[i].no == seNo) {
            return &se.player[i];
        }
    }
    return NULL;
}

static void msmSePeriodicProc(void)
{
    s32 i;
    SePlayer *player;

    se.baseGrpNumPlay = se.numPlay = 0;
    for (i = 0; i < se.sfx; i++) {
        player = &se.player[i];
        if (player->busyF) {
            continue;
        }
        switch (player->status) {
        case SE_STATUS_STOP: /* keyed off, still releasing */
        case SE_STATUS_PLAY:
            if (SeIsEmitter(player)) {
                if (!sndCheckEmitter(&player->emitter)) {
                    player->status = SE_STATUS_DONE;
                }
            } else if (sndFXCheck(player->vid) == SND_ID_ERROR) {
                player->status = SE_STATUS_DONE;
            }
            break;
        }
        if (player->status == SE_STATUS_DONE) {
            continue;
        }
        if (msmSysCheckBaseGroup(se.seData[player->seId].gid)) {
            se.baseGrpNumPlay++;
        } else {
            se.numPlay++;
        }
        if (player->pauseMaxTime > 0) {
            if (--player->pauseTime == 0) {
                player->pauseMaxTime = 0;
                player->pauseVol = 0;
            } else {
                player->pauseVol = (s8)(player->pauseTime * 127 / player->pauseMaxTime);
            }
        } else if (player->pauseMaxTime < 0) {
            if (++player->pauseTime >= -player->pauseMaxTime) {
                player->pauseMaxTime = 0;
                player->pauseVol = 127;
            } else {
                player->pauseVol = (s8)(player->pauseTime * 127 / -player->pauseMaxTime);
            }
        }
        if (player->status != SE_STATUS_STOP) {
            SeApplyVolume(player);
        }
        msmSeFade(player);
    }
}

void mp4msm_se_del_listener(void)
{
    if (sys.ok && se.listenerF) {
        sndRemoveListener(&se.listener);
        se.listenerF = 0;
    }
}

int mp4msm_se_update_listener(const float pos[3], const float heading[3])
{
    if (!sys.ok || !se.listenerF) {
        return -34; /* MSM_LISTENER_NO_UPDATA */
    }
    se.listenerDir.x = pos[0] - se.listenerPos.x;
    se.listenerDir.y = pos[1] - se.listenerPos.y;
    se.listenerDir.z = pos[2] - se.listenerPos.z;
    se.listenerPos.x = pos[0];
    se.listenerPos.y = pos[1];
    se.listenerPos.z = pos[2];
    se.listenerHeading.x = heading[0];
    se.listenerHeading.y = heading[1];
    se.listenerHeading.z = heading[2];
    if (!sndUpdateListener(&se.listener, &se.listenerPos, &se.listenerDir, &se.listenerHeading,
                           &se.listenerUp, 127, NULL)) {
        return -34;
    }
    return 0;
}

int mp4msm_se_set_listener(const float pos[3], const float heading[3], float sndDist, float sndSpeed,
                           const Mp4MsmListener *listener)
{
    s32 flag;
    float startDis, frontSurDis, backSurDis;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    mp4msm_se_del_listener(); /* MP4 would add a second listener; one is what the games mean */
    se.listenerPos.x = pos[0];
    se.listenerPos.y = pos[1];
    se.listenerPos.z = pos[2];
    se.listenerUp.x = se.listenerUp.z = 0.0f;
    se.listenerUp.y = 1.0f;
    se.listenerHeading.x = heading[0];
    se.listenerHeading.y = heading[1];
    se.listenerHeading.z = heading[2];
    se.listenerDir.x = se.listenerDir.y = se.listenerDir.z = 0.0f;
    se.sndDist = sndDist;
    flag = listener != NULL ? listener->flag : 0;
    startDis = (flag & MP4MSM_LISTENER_STARTDIS) ? listener->startDis : 0.0f;
    frontSurDis = (flag & MP4MSM_LISTENER_FRONTSURDIS) ? listener->frontSurDis : (startDis + sndDist * 0.25f);
    backSurDis = (flag & MP4MSM_LISTENER_BACKSURDIS) ? listener->backSurDis : (startDis + sndDist * 0.25f);
    if (!sndAddListenerEx(&se.listener, &se.listenerPos, &se.listenerDir, &se.listenerHeading,
                          &se.listenerUp, frontSurDis, backSurDis, sndSpeed, -startDis,
                          SND_EMITTER_CONTINOUS, 127, NULL)) {
        se.listenerF = 0;
        return -34;
    }
    se.listenerF = 1;
    return 0;
}

int mp4msm_se_entry_ids(int seId, int *seNo, int max)
{
    s32 i, num = 0;

    if (!sys.ok) {
        return 0;
    }
    for (i = 0; i < se.sfx; i++) {
        SePlayer *player = &se.player[i];
        if (player->status != SE_STATUS_DONE && player->seId == seId) {
            if (seNo != NULL && num < max) {
                seNo[num] = player->no;
            }
            num++;
        }
    }
    return num;
}

int mp4msm_se_num_play(int baseGrp)
{
    if (!sys.ok) {
        return 0;
    }
    return baseGrp ? se.numPlay : se.numPlay + se.baseGrpNumPlay;
}

int mp4msm_se_status(int seNo)
{
    SePlayer *p = sys.ok ? msmSeSearchEntry(seNo) : NULL;
    return p == NULL ? 0 : p->status;
}

void mp4msm_se_master_volume(int vol)
{
    if (sys.ok) {
        sndMasterVolume((u8)(vol & 127), 0, 0, 1);
    }
}

int mp4msm_se_set_param(int seNo, const Mp4MsmSeParam *param)
{
    SePlayer *player;
    int pan;
    s32 pitch;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    player = msmSeSearchEntry(seNo);
    if (player == NULL) {
        return MP4MSM_ERR_INVALIDSE;
    }
    if (param->flag & MP4MSM_SEPARAM_VOL) {
        player->busyF = 1;
        player->vol = (s8)param->vol;
        if (!SeIsEmitter(player)) {
            sndFXVolume(player->vid, SeVolume(player));
        }
        player->busyF = 0;
    }
    if (!(player->flag & SE_PLAYER_EMIT)) {
        if (param->flag & MP4MSM_SEPARAM_PAN) {
            player->pan = (s8)param->pan;
            pan = player->pan + player->basePan - 64;
            if (pan < 0) pan = 0;
            if (pan > 127) pan = 127;
            sndFXPanning(player->vid, (u8)pan);
        }
        if (param->flag & MP4MSM_SEPARAM_PITCH) {
            player->pitch = (s16)param->pitch;
            pitch = player->pitch + player->basePitch + 8192;
            if (pitch < 0) pitch = 0;
            if (pitch > 16383) pitch = 16383;
            sndFXPitchBend(player->vid, (u16)pitch);
        }
        if (param->flag & MP4MSM_SEPARAM_SPAN) {
            player->span = (s8)param->span;
            sndFXSurroundPanning(player->vid, (u8)player->span);
        }
    } else if (player->emitterF == 1) {
        player->vid = sndEmitterVoiceID(&player->emitter);
        if (param->flag & MP4MSM_SEPARAM_POS) {
            player->busyF = 1;
            player->emiDir.x = param->pos[0] - player->emiPos.x;
            player->emiDir.y = param->pos[1] - player->emiPos.y;
            player->emiDir.z = param->pos[2] - player->emiPos.z;
            player->emiPos.x = param->pos[0];
            player->emiPos.y = param->pos[1];
            player->emiPos.z = param->pos[2];
            sndUpdateEmitter(&player->emitter, &player->emiPos, &player->emiDir, SeVolume(player), NULL);
            player->busyF = 0;
        }
    }
    if (param->flag & MP4MSM_SEPARAM_AUXVOLA) {
        player->auxAVol = (s8)param->auxAVol;
        sndFXReverb(player->vid, (u8)player->auxAVol);
    }
    if (param->flag & MP4MSM_SEPARAM_AUXVOLB) {
        player->auxBVol = (s8)param->auxBVol;
        sndFXChorus(player->vid, (u8)player->auxBVol);
    }
    if (param->flag & MP4MSM_SEPARAM_PAD) {
        sndSendMessage(player->vid, param->pad);
    }
    return 0;
}

void mp4msm_se_pause_all(int pause, int speedMs)
{
    s32 i;

    if (!sys.ok) {
        return;
    }
    for (i = 0; i < se.sfx; i++) {
        se.player[i].busyF = 1;
        msmSePauseSub(&se.player[i], pause, speedMs);
        se.player[i].busyF = 0;
    }
}

static void SeStopSub(SePlayer *player, s32 speed)
{
    player->fadeMaxTime = speed / 15;
    if (player->fadeMaxTime != 0) {
        player->fadeTime = player->fadeMaxTime;
        player->fadeVol = 127;
    } else {
        player->status = SE_STATUS_STOP;
        SeKill(player);
    }
}

void mp4msm_se_stop_all(int checkGrp, int speedMs)
{
    s32 i;

    if (!sys.ok) {
        return;
    }
    for (i = 0; i < se.sfx; i++) {
        SePlayer *player = &se.player[i];
        if (player->status == SE_STATUS_DONE) {
            continue;
        }
        player->busyF = 1;
        if (!checkGrp || !msmSysCheckBaseGroup(se.seData[player->seId].gid)) {
            SeStopSub(player, speedMs);
        }
        player->busyF = 0;
    }
}

int mp4msm_se_stop(int seNo, int speedMs)
{
    SePlayer *player;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    player = msmSeSearchEntry(seNo);
    if (player == NULL) {
        return MP4MSM_ERR_INVALIDSE;
    }
    player->busyF = 1;
    SeStopSub(player, speedMs);
    player->busyF = 0;
    return 0;
}

/* Diagnostic: once per sound effect, say why MusyX refused to start it (not in a loaded effect
 * table, macro missing, or no voice free -- the last also happens on the GameCube). */
static void SePlayFailNote(int seId, u16 fxId)
{
    static u8 noted[(4096 + 7) / 8];
    FX_TAB *fx;
    const char *why;

    if (seId < 0 || seId >= 4096 || (noted[seId >> 3] & (1 << (seId & 7)))) {
        return;
    }
    noted[seId >> 3] |= (u8)(1 << (seId & 7));
    mp4mx_lock();
    fx = dataGetFX(fxId);
    why = fx == NULL ? "fx not in a loaded table"
          : dataGetMacro(fx->macro) == NULL ? "macro not loaded" : "no voice (priority/maxVoices)";
    printf("[MP4MSM] SE %d (fx %u%s%u) refused: %s\n", seId, (unsigned)fxId, fx ? ", maxVoices " : "",
           fx ? (unsigned)fx->maxVoices : 0u, why);
    mp4mx_unlock();
}

int mp4msm_se_play(int seId, const Mp4MsmSeParam *param)
{
    SePlayer *player = NULL;
    SND_EMITTER *emitter;
    MsmSe *seData;
    s32 pitch, pan, i;
    u32 emiFlag;
    int listenerF = 0;

    if (!sys.ok) {
        return MP4MSM_ERR_NOTREADY;
    }
    if (seId < 0 || seId >= se.seMax) {
        return MP4MSM_ERR_INVALIDID;
    }
    seData = &se.seData[seId];
    if (seData->gid == 0xFFFF) {
        return MP4MSM_ERR_REMOVEDID;
    }
    for (i = 0; i < se.sfx; i++) {
        if (se.player[i].status == SE_STATUS_DONE) {
            player = &se.player[i];
            break;
        }
    }
    if (player == NULL) {
        return MP4MSM_ERR_CHANLIMIT;
    }
    player->baseVol = seData->vol;
    player->basePan = seData->pan;
    player->basePitch = seData->pitchBend;
    player->vol = 127;
    player->pan = 64;
    player->span = (s8)seData->span;
    player->pitch = 0;
    player->auxAVol = (s8)seData->reverb;
    player->auxBVol = (s8)seData->chorus;
    player->pauseMaxTime = 0;
    player->fadeMaxTime = 0;
    player->pauseVol = 127;
    player->fadeVol = 127;
    player->emitterF = 0;
    if (param != NULL) {
        if (param->flag & MP4MSM_SEPARAM_VOL) player->vol = (s8)param->vol;
        if (param->flag & MP4MSM_SEPARAM_PAN) player->pan = (s8)param->pan;
        if (param->flag & MP4MSM_SEPARAM_PITCH) player->pitch = (s16)param->pitch;
        if (param->flag & MP4MSM_SEPARAM_SPAN) player->span = (s8)param->span;
        if (param->flag & MP4MSM_SEPARAM_AUXVOLA) player->auxAVol = (s8)param->auxAVol;
        if (param->flag & MP4MSM_SEPARAM_AUXVOLB) player->auxBVol = (s8)param->auxBVol;
        if ((param->flag & MP4MSM_SEPARAM_POS) && se.listenerF) listenerF = 1;
    }
    player->paramInfo.paraArray = player->param;
    if (listenerF) {
        player->emiPos.x = param->pos[0];
        player->emiPos.y = param->pos[1];
        player->emiPos.z = param->pos[2];
        player->param[0].ctrl = SND_MIDICTRL_REVERB;
        player->param[0].paraData.value7 = (u8)player->auxAVol;
        player->param[1].ctrl = SND_MIDICTRL_CHORUS;
        player->param[1].paraData.value7 = (u8)player->auxBVol;
        player->paramInfo.numPara = 2;
        player->emiDir.x = player->emiDir.y = player->emiDir.z = 0.0f;
        if (seData->emitterF == 1) {
            emitter = &player->emitter;
            emiFlag = SND_EMITTER_DOPPLERFX | SND_EMITTER_CONTINOUS;
        } else {
            emitter = NULL;
            emiFlag = SND_EMITTER_DOPPLERFX;
        }
        player->emitterF = seData->emitterF;
        player->vid = sndAddEmitterParaEx(emitter, &player->emiPos, &player->emiDir, se.sndDist,
                                          seData->emiComp / 127.0f, emiFlag, seData->fxId, se.groupId++,
                                          (u8)(player->vol * player->baseVol / 127), 0, NULL,
                                          &player->paramInfo);
        if (emitter != NULL) {
            if (!sndCheckEmitter(emitter)) {
                return MP4MSM_ERR_PLAYFAIL;
            }
        } else if (player->vid == SND_ID_ERROR) {
            SePlayFailNote(seId, seData->fxId);
            return MP4MSM_ERR_PLAYFAIL;
        }
        player->flag |= SE_PLAYER_EMIT;
    } else {
        player->param[0].ctrl = SND_MIDICTRL_VOLUME;
        player->param[0].paraData.value14 = (u16)((player->vol * player->baseVol / 127) * 129);
        pan = player->pan + player->basePan - 64;
        if (pan < 0) pan = 0;
        if (pan > 127) pan = 127;
        player->param[1].ctrl = SND_MIDICTRL_PANNING;
        player->param[1].paraData.value14 = (u16)(pan * 129);
        player->param[2].ctrl = SND_MIDICTRL_REVERB;
        player->param[2].paraData.value7 = (u8)player->auxAVol;
        player->param[3].ctrl = SND_MIDICTRL_CHORUS;
        player->param[3].paraData.value7 = (u8)player->auxBVol;
        pitch = player->pitch + player->basePitch + 8192;
        if (pitch > 16383) pitch = 16383;
        if (pitch < 0) pitch = 0;
        player->param[4].ctrl = SND_MIDICTRL_PITCHBEND;
        player->param[4].paraData.value14 = (u16)pitch;
        player->paramInfo.numPara = 5;
        player->vid = sndFXStartParaInfo(seData->fxId, 0xFF, 0xFF, 0, &player->paramInfo);
        if (player->vid == SND_ID_ERROR) {
            SePlayFailNote(seId, seData->fxId);
            return MP4MSM_ERR_PLAYFAIL;
        }
        sndFXSurroundPanning(player->vid, (u8)player->span);
        player->flag &= ~SE_PLAYER_EMIT;
    }
    player->busyF = 1;
    player->seId = (s16)seId;
    player->no = se.no++;
    player->status = SE_STATUS_PLAY;
    player->busyF = 0;
    return player->no;
}

/* ======================================================================
 * init, periodic, silence
 * ====================================================================== */

void mp4msm_silence(void)
{
    s32 i;

    if (!sys.ok) {
        return;
    }
    sndSilence();
    for (i = 0; i < MUS_PLAYERS; i++) {
        mus.player[i].status = MP4MSM_MUS_DONE;
    }
    for (i = 0; i < se.sfx; i++) {
        se.player[i].status = SE_STATUS_DONE;
    }
}

void mp4msm_periodic(void)
{
    if (!sys.ok) {
        return;
    }
    msmMusPeriodicProc();
    msmSePeriodicProc();
}

int mp4msm_ready(void) { return sys.ok; }

static int ParseBank(void)
{
    u8 h[0x60], inf[0x40];
    u8 *tab;
    s32 i, n;

    if (!ReadRange(0, sizeof(h), h) || Be32(h) != 0x47534E44 /* 'GSND' */ || Be32(h + 4) != 2) {
        printf("[MP4MSM] mpgcsnd.msm missing or not an MSM v2 bank\n");
        return 0;
    }
    {
        u32 *dst = &sys.header.infoOfs;
        for (i = 0; i < 18; i++) {
            dst[i] = Be32(h + 0x10 + i * 4); /* infoOfs .. grpSetSize, in header order */
        }
    }
    if (sys.header.infoSize < sizeof(inf) || !ReadRange(sys.header.infoOfs, sizeof(inf), inf)) {
        return 0;
    }
    sys.info.voices = (s8)inf[0];
    sys.info.music = (s8)inf[1];
    sys.info.sfx = (s8)inf[2];
    sys.info.grpMax = (s8)inf[3];
    sys.info.musMax = (s16)Be16(inf + 4);
    sys.info.seMax = (s16)Be16(inf + 6);
    sys.info.musChanMax = (s8)inf[8];
    sys.info.stackDepthA = (s8)inf[9];
    sys.info.stackDepthB = (s8)inf[10];
    sys.info.surroundF = (s8)inf[11];
    sys.info.auxParamA = (s8)inf[14];
    sys.info.auxParamB = (s8)inf[15];
    sys.info.minMem = (s32)Be32(inf + 0x10);
    sys.info.aramSize = (s32)Be32(inf + 0x14);
    sys.info.grpBufSizeA = (s32)Be32(inf + 0x18);
    sys.info.grpBufSizeB = (s32)Be32(inf + 0x1C);
    sys.info.dummyMusSize = (s32)Be32(inf + 0x20);
    sys.info.baseGrpNum = (s8)inf[0x28];
    for (i = 0; i < 23; i++) {
        sys.info.baseGrp[i] = (s8)inf[0x29 + i];
    }

    /* groups */
    n = (s32)(sys.header.grpInfoSize / 0x20);
    if (n > sys.info.grpMax) n = sys.info.grpMax;
    if (n <= 0) return 0;
    sys.grpMax = (s8)n;
    sys.grpInfo = (MsmGrpInfo *)calloc((size_t)n, sizeof(MsmGrpInfo));
    tab = (u8 *)malloc(sys.header.grpInfoSize);
    if (sys.grpInfo == NULL || tab == NULL || !ReadRange(sys.header.grpInfoOfs, sys.header.grpInfoSize, tab)) {
        free(tab);
        return 0;
    }
    for (i = 0; i < n; i++) {
        const u8 *p = tab + i * 0x20;
        sys.grpInfo[i].gid = Be16(p);
        sys.grpInfo[i].stackNo = (s8)p[2];
        sys.grpInfo[i].subGrpId = (s8)p[3];
        sys.grpInfo[i].dataOfs = Be32(p + 4);
        sys.grpInfo[i].dataSize = Be32(p + 8);
        sys.grpInfo[i].sampOfs = Be32(p + 12);
        sys.grpInfo[i].sampSize = Be32(p + 16);
    }
    free(tab);

    /* group sets */
    if (sys.header.grpSetSize >= 2) {
        u8 *gs = (u8 *)malloc(sys.header.grpSetSize);
        if (gs == NULL || !ReadRange(sys.header.grpSetOfs, sys.header.grpSetSize, gs)) {
            free(gs);
            return 0;
        }
        sys.numGrpSet = (s8)gs[0];
        sys.grpSetW = (s8)gs[1];
        if (sys.numGrpSet < 0 || sys.grpSetW <= 0
            || 2u + (u32)sys.numGrpSet * (u32)sys.grpSetW > sys.header.grpSetSize) {
            sys.numGrpSet = 0;
        }
        sys.grpSetData = (s8 *)(gs + 2);
    }

    /* songs */
    n = (s32)(sys.header.musSize / 0x10);
    if (n > sys.info.musMax) n = sys.info.musMax;
    mus.musMax = (s16)(n > 0 ? n : 0);
    mus.musChanMax = sys.info.musChanMax;
    mus.dummyMusOfs = sys.header.dummyMusOfs;
    if (n > 0) {
        mus.musData = (MsmMus *)calloc((size_t)n, sizeof(MsmMus));
        tab = (u8 *)malloc((size_t)n * 0x10);
        if (mus.musData == NULL || tab == NULL || !ReadRange(sys.header.musOfs, (u32)n * 0x10, tab)) {
            free(tab);
            return 0;
        }
        for (i = 0; i < n; i++) {
            const u8 *p = tab + i * 0x10;
            mus.musData[i].sgid = Be16(p);
            mus.musData[i].sid = Be16(p + 2);
            mus.musData[i].songOfs = Be32(p + 4);
            mus.musData[i].songSize = Be32(p + 8);
            mus.musData[i].songGrp = (s8)p[12];
            mus.musData[i].vol = (s8)p[13];
        }
        free(tab);
    }

    /* sound effects */
    n = (s32)(sys.header.seSize / 0x10);
    if (n > sys.info.seMax) n = sys.info.seMax;
    se.seMax = n > 0 ? n : 0;
    if (n > 0) {
        se.seData = (MsmSe *)calloc((size_t)n, sizeof(MsmSe));
        tab = (u8 *)malloc((size_t)n * 0x10);
        if (se.seData == NULL || tab == NULL || !ReadRange(sys.header.seOfs, (u32)n * 0x10, tab)) {
            free(tab);
            return 0;
        }
        for (i = 0; i < n; i++) {
            const u8 *p = tab + i * 0x10;
            se.seData[i].gid = Be16(p);
            se.seData[i].fxId = Be16(p + 2);
            se.seData[i].vol = (s8)p[4];
            se.seData[i].pan = (s8)p[5];
            se.seData[i].pitchBend = (s16)Be16(p + 6);
            se.seData[i].span = p[8];
            se.seData[i].reverb = p[9];
            se.seData[i].chorus = p[10];
            se.seData[i].emitterF = (s8)p[11];
            se.seData[i].emiComp = (s8)p[12];
        }
        free(tab);
    }
    return 1;
}

int mp4msm_init(Mp4MsmReadFn read)
{
    s32 i, r;

    if (sys.tried) {
        return sys.ok ? 0 : MP4MSM_ERR_INITFAIL;
    }
    sys.tried = 1;
    sys.read = read;
    if (!ParseBank()) {
        printf("[MP4MSM] the MP4 sound bank didn't parse; MP4 sound is off\n");
        return MP4MSM_ERR_INVALIDFILE;
    }
    sys.grpNum = 1;
    sys.baseGrpNum = sys.info.baseGrpNum;
    if (sys.baseGrpNum < 0 || sys.baseGrpNum > BASE_GRP_MAX) sys.baseGrpNum = 0;
    sys.grpStackAMax = sys.info.stackDepthA;
    if (sys.grpStackAMax < 0 || sys.grpStackAMax > GRP_STACK_A_MAX) sys.grpStackAMax = GRP_STACK_A_MAX;
    sys.grpStackBMax = sys.info.stackDepthB;
    if (sys.grpStackBMax < 0 || sys.grpStackBMax > GRP_STACK_B_MAX) sys.grpStackBMax = GRP_STACK_B_MAX;
    for (i = 0; i < sys.grpStackAMax; i++) {
        if (!GrpBufAlloc(&sys.grpStackA[i].data, (u32)sys.info.grpBufSizeA)) return MP4MSM_ERR_OUTOFMEM;
    }
    for (i = 0; i < sys.grpStackBMax; i++) {
        if (!GrpBufAlloc(&sys.grpStackB[i].data, (u32)sys.info.grpBufSizeB)) return MP4MSM_ERR_OUTOFMEM;
    }
    for (i = 0; i < sys.baseGrpNum; i++) {
        s32 g = sys.info.baseGrp[i];
        if (!GrpIdValid(g) || !GrpBufAlloc(&sys.grpData[i], sys.grpInfo[g].dataSize)) {
            return MP4MSM_ERR_OUTOFMEM;
        }
    }
    for (i = 0; i < MUS_PLAYERS; i++) {
        mus.player[i].musId = -1;
        mus.player[i].seqId = SND_ID_ERROR;
        if (sys.info.dummyMusSize > 0) {
            mus.player[i].songBuf = (u8 *)malloc((size_t)sys.info.dummyMusSize);
        }
    }
    se.sfx = sys.info.sfx;
    if (se.sfx > SE_PLAYERS_MAX) se.sfx = SE_PLAYERS_MAX;
    if (se.sfx < 0) se.sfx = 0;
    se.no = 1;

    if (mp4mx_init(sys.info.voices, sys.info.music, sys.info.sfx, (u32)sys.info.aramSize) != 0) {
        return MP4MSM_ERR_INITFAIL;
    }
    sys.ok = 1;
    r = msmSysLoadBaseGroup(); /* MP4's boot did msmSysLoadGroup(0, ...) */
    if (r != 0) {
        printf("[MP4MSM] base groups didn't load (%d)\n", (int)r);
        sys.ok = 0;
        return r;
    }
    /* MP4's msmSysInit set up the boot aux effects last; a failure here
     * leaves the audio dry instead of failing the whole init as MP4 did. */
    if (!msmSysAuxParamLoad() || msmSysSetAuxParam(sys.info.auxParamA, sys.info.auxParamB) != 0) {
        printf("[MP4MSM] aux effects didn't set up; MP4 audio stays dry\n");
    }
    printf("[MP4MSM] ready: %d songs, %d sound effects, %d groups, %d group sets, %d base groups\n",
           mus.musMax, (int)se.seMax, sys.grpMax, sys.numGrpSet, sys.baseGrpNum);
    return 0;
}
