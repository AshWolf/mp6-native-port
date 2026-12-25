#include "REL/m712dll.h"
#include "game/charman.h"
#include "game/pad.h"

/* Player class (M712_PLAYER): the character that presses A to make its actor work. */

extern u32 lbl_1_data_B8[10];
extern float lbl_1_data_E0;
extern M712_PTMF lbl_1_data_E4;
extern M712_PTMF lbl_1_data_F0;
extern char lbl_1_data_FC[];
extern M712_PTMF lbl_1_data_10C;
extern void *lbl_1_data_118[4];
extern float lbl_1_bss_E0[2];

/* Computer press timing per difficulty: {press wait, pause after 5 presses, jitter min, jitter max} in seconds. */
const float lbl_1_rodata_2B0[16] = {
    0.147058815f, 0.600000024f, -0.0357142873f, 0.0357142873f,
    0.111111112f, 0.460000008f, -0.0333333351f, 0.0333333351f,
    0.0625f, 0.379999995f, -0.0294117648f, 0.0294117648f,
    0.055555556f, 0.25f, -0.027777778f, 0.027777778f,
};

const float lbl_1_rodata_330[2] = { 1.0f / 60.0f, 0.0f };

/* Motion change. Inlined everywhere except fn_1_6370, so the inlined copies use this macro. */
#define M712_PLAYER_MOTION(p, motNo, forceF, noLoopF, shift) fn_1_6630((p), (motNo), (forceF), (noLoopF), (shift))

/* The next three bodies are also inlined into fn_1_6FF0 and fn_1_751C, so they are macros used in both places. */

/* A press: hit motion and a hit on this player's actor (a strong hit every fifth press). */
#define M712_PLAYER_PRESS(p)                                    \
    if ((p)->btn & PAD_BUTTON_A) {                              \
        CharMotionSet((p)->charNo, (p)->motId[4]);              \
        CharModelAttrReset((p)->charNo, HU3D_MOTATTR_LOOP);     \
        (p)->motState = 5;                                      \
        if (++(p)->hitCnt >= 5) {                               \
            fn_1_8314(lbl_1_bss_0.actor[(p)->no]);              \
            omVibrate((p)->no, 20, 20, 0);                      \
            (p)->hitCnt = 0;                                    \
        }                                                       \
        else {                                                  \
            fn_1_8754(lbl_1_bss_0.actor[(p)->no]);              \
            omVibrate((p)->no, 4, 4, 4);                        \
        }                                                       \
    }

/* Motion state after a press. */
#define M712_PLAYER_MOTSTATE(p)                                                         \
    switch ((p)->motState) {                                                            \
        case 0:                                                                         \
            break;                                                                      \
        case 1:                                                                         \
            if ((p)->curMot == (p)->motId[4]) {                                         \
                float time;                                                             \
                if ((p)->timer == 20) {                                                 \
                    fn_1_8314(lbl_1_bss_0.actor[(p)->no]);                              \
                    (p)->timer++;                                                       \
                    omVibrate((p)->no, 20, 20, 0);                                      \
                }                                                                       \
                else if ((p)->timer < 20) {                                             \
                    (p)->timer++;                                                       \
                }                                                                       \
                time = CharMotionTimeGet((p)->charNo);                                  \
                if (time >= CharMotionMaxTimeGet((p)->charNo)) {                        \
                    M712_PLAYER_MOTION((p), (p)->motId[1], TRUE, FALSE, 4.0f);                   \
                    CharMotionSpeedSet((p)->charNo, 1.0f);                              \
                    Hu3DMotionShiftSpeedSet((p)->mdlId, 1.0f);                          \
                    (p)->motState = 0;                                                  \
                }                                                                       \
                CharModelAttrReset((p)->charNo, HU3D_MOTATTR_PAUSE);                    \
            }                                                                           \
            break;                                                                      \
        case 5:                                                                         \
            if (CharMotionEndCheck((p)->charNo)) {                                      \
                CharModelAttrReset((p)->charNo, HU3D_MOTATTR_REV);                      \
                CharModelAttrSet((p)->charNo, HU3D_MOTATTR_LOOP);                       \
                CharMotionSet((p)->charNo, (p)->motId[1]);                              \
                CharMotionSpeedSet((p)->charNo, 1.0f);                                  \
                Hu3DMotionShiftSpeedSet((p)->mdlId, 1.0f);                              \
                (p)->motState = 0;                                                      \
            }                                                                           \
            break;                                                                      \
    }

/* Team mode: the done animation (turn round over 60 frames). */
#define M712_PLAYER_DONE(p, game, rot)                                          \
    game = lbl_1_bss_0.game;                                                    \
    if (game->coopF) {                                                          \
        switch ((p)->doneState) {                                               \
            case 0:                                                             \
                if ((p)->curMot == (p)->motId[1]) {                             \
                    M712_PLAYER_MOTION((p), (p)->motId[8], TRUE, FALSE, 4.0f);           \
                    (p)->doneState++;                                           \
                }                                                               \
                break;                                                          \
            case 1:                                                             \
                rot = fn_1_1E90(90.0f, 0.0f, ++(p)->timer, 60);                 \
                Hu3DModelRotSet((p)->mdlId, 0.0f, rot, 0.0f);                   \
                if ((p)->timer >= 60) {                                         \
                    M712_PLAYER_MOTION((p), (p)->motId[7], TRUE, FALSE, 4.0f);           \
                    (p)->doneState++;                                           \
                }                                                               \
                break;                                                          \
        }                                                                       \
    }

M712_PLAYER *fn_1_6234(M712_PLAYER *this, s16 no, s16 grpNo)
{
    fn_1_4A4(&this->base, 0x66, 0, 0);
    this->base.vtbl = (M712_VTBL *)lbl_1_data_118;
    memset(&this->no, 0, 0x40);
    memset(&this->comF, 0, 0x18);
    this->no = (s16)no;
    this->grpNo = (s16)grpNo;
    this->padNo = GwPlayerConf[no].padNo;
    this->curMot = 9;
    fn_1_6370(this);
    return this;
}

M712_PLAYER *fn_1_62F0(M712_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = (M712_VTBL *)lbl_1_data_118;
        Hu3DLLightKill(this->mdlId, this->lightId);
        Hu3DModelKill(this->mdlId);
        Hu3DModelKill(this->hookMdlId);
        fn_1_55C(&this->base, 0);
        if (del > 0) {
            fn_1_396C(this);
        }
    }
    return this;
}

void fn_1_6370(M712_PLAYER *this)
{
    this->charNo = GwPlayerConf[this->no].charNo;
    this->mdlId = CharModelMotListCreate(this->charNo, 4, (unsigned int *)lbl_1_data_B8, this->motId);
    {
        float posX[4] = { -400.0f, -100.0f, 100.0f, 500.0f };
        this->pos.x = posX[this->no];
    }
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    Hu3DModelPosSetV(this->mdlId, &this->pos);
    fn_1_6630(this, this->motId[0], TRUE, FALSE, 4.0f);
    Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->mdlId, 0);
    Hu3DModelShadowSet(this->mdlId);
    Hu3DModelAmbSet(this->mdlId, 0.5f, 0.5f, 0.5f);
    this->lightId = Hu3DLLightCreate(this->mdlId, 0.0f, 1000.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
    Hu3DLLightInfinitytSet(this->mdlId, this->lightId);
    Hu3DLLightStaticSet(this->mdlId, this->lightId, TRUE);
    CharEffectLayerSet(2);
    {
        M712_PTMF state;

        state = lbl_1_data_E4;
        this->state = state;
    }
}

/* Sets the computer's difficulty and its first press wait. */
void fn_1_6564(M712_PLAYER *this, s16 comDif)
{
    this->comDif = comDif;
    this->comWait = lbl_1_rodata_2B0[comDif * 4]
        + (lbl_1_rodata_2B0[comDif * 4 + 2] + frandf() * (lbl_1_rodata_2B0[comDif * 4 + 3] - lbl_1_rodata_2B0[comDif * 4 + 2]));
}

inline void fn_1_6630(M712_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->curMot != motNo || forceF) {
        CharModelAttrSet(this->charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->charNo, motNo, 0.0f, shift, !noLoopF ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->curMot = motNo;
    }
}

void fn_1_66E4(M712_PLAYER *this)
{
    M712_PLAYER_PRESS(this);
}

void fn_1_67C4(M712_PLAYER *this)
{
    M712_PLAYER_MOTSTATE(this);
}

void fn_1_69C4(M712_PLAYER *this)
{
    M712_GAME *game;
    float rot;

    M712_PLAYER_DONE(this, game, rot);
}

/* Inlined copies of fn_1_66E4, fn_1_67C4 and fn_1_69C4 for fn_1_6FF0 and fn_1_751C (the target emits the
   originals out of line and inlines them there; MWCC only does both when the call precedes the definition). */
static inline void M712_PlayerPress(M712_PLAYER *this)
{
    M712_PLAYER_PRESS(this);
}

static inline void M712_PlayerMotState(M712_PLAYER *this)
{
    M712_PLAYER_MOTSTATE(this);
}

static inline void M712_PlayerDoneBody(M712_PLAYER *this)
{
    M712_GAME *game;
    float rot;

    M712_PLAYER_DONE(this, game, rot);
}

static inline void M712_PlayerDone(M712_PLAYER *this)
{
    M712_PlayerDoneBody(this);
}

/* Virtual update: calls the current state method. */
void fn_1_6B84(M712_PLAYER *this)
{

    if (fn_1_9478(&this->state)) {
        /* __ptmf_scall: every state pointer here is non-virtual (vtblOfs -1, thisOfs 0). */
        ((void (*)(void *))this->state.func)((u8 *)this + this->state.thisOfs);
    }
}

/* State: intro (MGSEQ_MODE_FADEIN), until the game starts. */
static inline void M712_GameReadySet(M712_GAME *game)
{
    game->readyF = TRUE;
}

void fn_1_6BCC(M712_PLAYER *this)
{
    HuVecF pos;
    float time;
    float rot;
    M712_PTMF state;

    switch (MgSeqModeGet()) {
        case MGSEQ_MODE_FADEIN:
            switch (this->introState) {
                case 0: {
                    s32 frame = MgSeqFrameNoGet();

                    if (frame == 245) {
                        M712_PLAYER_MOTION(this, this->motId[2], TRUE, FALSE, 4.0f);
                    }
                    else if (frame == 310) {
                        M712_PLAYER_MOTION(this, this->motId[3], TRUE, TRUE, 4.0f);
                        omVibrate(this->no, 20, 20, 0);
                        this->introState++;
                    }
                    break;
                }
                case 1:
                    time = CharMotionTimeGet(this->charNo);
                    rot = (90.0f * time) / CharMotionMaxTimeGet(this->charNo);
                    Hu3DModelRotSet(this->mdlId, 0.0f, rot, 0.0f);
                    if (CharMotionEndCheck(this->charNo) == TRUE) {
                        M712_PLAYER_MOTION(this, this->motId[0], TRUE, FALSE, 4.0f);
                        this->introState++;
                    }
                    break;
                case 2: {
                    s32 frame = MgSeqFrameNoGet();

                    if (frame >= 390) {
                        M712_PLAYER_MOTION(this, this->motId[1], TRUE, FALSE, 4.0f);
                        Hu3DModelObjPosGet(this->mdlId, lbl_1_data_FC, &pos);
                        pos.z += 120.0f;
                        pos.y += 60.0f;
                        CharEffectSmokeCreateScale(1, &pos, 1.0f);
                        this->timer = 0;
                        omVibrate(this->no, 20, 7, 3);
                        if (this->no == 0) {
                            HuAudFXPlay(0x55B);
                        }
                        this->introState++;
                    }
                    break;
                }
                case 3:
                    if (++this->timer >= 5) {
                        this->hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0x5B0006), HU_MEMNUM_OVL, HEAP_MODEL));
                        Hu3DModelHookSet(this->mdlId, lbl_1_data_FC, this->hookMdlId);
                        Hu3DModelShadowSet(this->hookMdlId);
                        this->timer = 0;
                        this->introState++;
                    }
                    break;
                case 4:
                    if (++this->timer >= 90) {
                        M712_GameReadySet(lbl_1_bss_0.game);
                        this->introState++;
                    }
                    break;
            }
            break;
        case MGSEQ_MODE_MAIN:
            this->timer = 0;
            state = lbl_1_data_F0;
            this->state = state;
            break;
    }
}

/* State: play (MGSEQ_MODE_MAIN). */
void fn_1_6FF0(M712_PLAYER *this)
{
    M712_PTMF state;

    if (this->comF == TRUE) {
        fn_1_7B6C(this);
    }
    else {
        this->btn = HuPadBtnDown[this->padNo];
    }
    if (M712_ActorHp(lbl_1_bss_0.actor[this->no]) > 0) {
        M712_PlayerPress(this);
        M712_PlayerMotState(this);
    }
    else {
        M712_PlayerDone(this);
    }
    if (MgSeqModeGet() != MGSEQ_MODE_MAIN) {
        this->introState = 0;
        if (M712_ActorHp(lbl_1_bss_0.actor[this->no]) > 0) {
            omVibrate(this->no, 20, 7, 3);
        }
        state = lbl_1_data_10C;
        this->state = state;
    }
}

void fn_1_7518(void)
{
}

/* State: end (finish, results and winner). */
static inline s16 M712_GameWinner(M712_GAME *game)
{
    s16 winner = game->winner;

    return winner;
}

void fn_1_751C(M712_PLAYER *this)
{
    s32 frame;
    M712_GAME *game;
    M712_GAME *game2;
    HuVecF pos;
    float rot;

    game = lbl_1_bss_0.game;
    if (game->coopF) {
        M712_PlayerDone(this);
        return;
    }
    switch (MgSeqModeGet()) {
        case MGSEQ_MODE_FINISH:
            if (MgSeqFrameNoGet() == 60) {
                omVibrate(this->no, 20, 7, 3);
                Hu3DModelHookReset(this->mdlId);
                Hu3DModelAttrSet(this->hookMdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelShadowReset(this->hookMdlId);
                Hu3DModelObjPosGet(this->mdlId, lbl_1_data_FC, &pos);
                pos.z += 120.0f;
                pos.y += 60.0f;
                CharEffectSmokeCreateScale(1, &pos, 1.0f);
                if (this->introState == 2) {
                    M712_PLAYER_MOTION(this, this->motId[0], TRUE, FALSE, 4.0f);
                }
                else {
                    M712_PLAYER_MOTION(this, this->motId[8], TRUE, FALSE, 4.0f);
                    this->introState = 11;
                }
                if (this->no == 0) {
                    HuAudFXPlay(0x55B);
                }
            }
            /* fallthrough */
        case MGSEQ_MODE_PREWIN:
            switch (this->introState) {
                case 0:
                    M712_PLAYER_MOTION(this, this->motId[8], TRUE, FALSE, 4.0f);
                    this->introState++;
                    break;
                case 1:
                case 11:
                    frame = MgSeqFrameNoGet();
                    rot = (90.0f * frame) / 40.0f;
                    if (frame >= 40) {
                        if (this->introState == 1) {
                            M712_PLAYER_MOTION(this, this->motId[7], TRUE, FALSE, 4.0f);
                        }
                        else {
                            M712_PLAYER_MOTION(this, this->motId[0], TRUE, FALSE, 4.0f);
                        }
                        Hu3DModelRotSet(this->mdlId, 0.0f, 0.0f, 0.0f);
                        this->introState++;
                    }
                    else {
                        Hu3DModelRotSet(this->mdlId, 0.0f, 90.0f - rot, 0.0f);
                    }
                    break;
            }
            break;
        case MGSEQ_MODE_WINNER:
            if (MgSeqFrameNoGet() == 0) {
                game2 = lbl_1_bss_0.game;
                if (this->no == M712_GameWinner(game2)) {
                    M712_PLAYER_MOTION(this, this->motId[6], TRUE, TRUE, 4.0f);
                }
                else {
                    M712_PLAYER_MOTION(this, this->motId[5], TRUE, TRUE, 4.0f);
                }
            }
            break;
    }
}

/* Computer input: presses A five times, then pauses. */
void fn_1_7B6C(M712_PLAYER *this)
{
    fn_1_7D68(this);
    this->comTimer += lbl_1_rodata_330[0];
    if (this->comPressCnt < 5) {
        if (this->comTimer >= this->comWait) {
            this->comTimer = 0.0f;
            this->comPressF = TRUE;
            if (++this->comPressCnt >= 5) {
                this->comWait = lbl_1_rodata_2B0[this->comDif * 4 + 1]
                    + (lbl_1_rodata_2B0[this->comDif * 4 + 2]
                        + frandf() * (lbl_1_rodata_2B0[this->comDif * 4 + 3] - lbl_1_rodata_2B0[this->comDif * 4 + 2]));
            }
        }
    }
    else if (this->comTimer >= this->comWait) {
        this->comTimer = 0.0f;
        this->comPressCnt = 0;
        this->comWait = lbl_1_rodata_2B0[this->comDif * 4]
            + (lbl_1_rodata_2B0[this->comDif * 4 + 2]
                + frandf() * (lbl_1_rodata_2B0[this->comDif * 4 + 3] - lbl_1_rodata_2B0[this->comDif * 4 + 2]));
    }
    fn_1_7D7C(this);
}

void fn_1_7D68(M712_PLAYER *this)
{
    this->btn = 0;
    this->comPressF = FALSE;
}

void fn_1_7D7C(M712_PLAYER *this)
{
    s32 press;
    u16 btn;

    if (this->comPressF) {
        press = PAD_BUTTON_A;
    }
    else {
        press = 0;
    }
    btn = press;
    this->btn = btn;
}

void fn_1_7DB8(void)
{
}

void fn_1_7DBC(void)
{
    lbl_1_bss_E0[0] = lbl_1_rodata_330[0] * (lbl_1_rodata_330[0] * lbl_1_data_E0);
}

