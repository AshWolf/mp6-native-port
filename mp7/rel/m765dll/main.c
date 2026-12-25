#include "REL/m765dll.h"

void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_180(s16 mode, s16 frameNo);
void fn_1_1E0(s16 mode, s16 frameNo);
void fn_1_24C(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_370(s16 mode, s16 frameNo);
void fn_1_3CC(s16 mode, s16 frameNo);
void fn_1_49C(s16 mode, s16 frameNo);
void fn_1_4F0(s16 mode, s16 frameNo);
void fn_1_594(s16 mode, s16 frameNo);

s32 lbl_1_data_0 = 1;
MGSEQ_PARAM lbl_1_data_4 = { 0, 0, fn_1_E8, fn_1_1E0, fn_1_24C, fn_1_370, fn_1_3CC, fn_1_49C, fn_1_4F0, fn_1_594, fn_1_180 };

s16 lbl_1_bss_1B8;
s32 lbl_1_bss_1B0[2];
u8 lbl_1_bss_1A8[0x10] __attribute__((aligned(8)));
s32 lbl_1_bss_1A0[2];
s32 lbl_1_bss_190[4];
u8 lbl_1_bss_180[0x20] __attribute__((aligned(8)));
s32 lbl_1_bss_14[0x5B];
s16 lbl_1_bss_12;
s16 lbl_1_bss_10;
s16 lbl_1_bss_A[3]; // unreferenced padding
s16 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
M765_WORK *lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_2D0);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M765_WORK *work;
    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M765_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, sizeof(M765_WORK));
    fn_1_9B4(work, lbl_1_bss_4);
    work->mode = 0;
    work->unk10 = 0;
    work->unkC = work->unk14 = 0;
    fn_1_B928(work);
    MgSeqModeNext();
}

void fn_1_180(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    fn_1_D4C(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1E0(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (fn_1_BD0C(work)) {
        lbl_1_bss_8 = 0;
        MgSeqModeNext();
    }
    work->mode = 1;
    fn_1_DF4(work, 0);
}

void fn_1_24C(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOn();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo < 0) {
        work->bgmNo = fn_1_78C(0x43);
    }
    lbl_1_bss_8++;
    work->mode = 2;
    fn_1_DF4(work, 0);
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
    s32 i;
    M765_WORK *work = lbl_1_bss_0;
    M765_PLAYER *player;
    MgSeqModeChangeOn();
    work->mode = 3;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        fn_1_98FC(player, 1, -1);
        player->unk7C = 1;
    }
    fn_1_DF4(work, 0);
    lbl_1_data_0 = 1;
}

void fn_1_370(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    work->unk1864 = 1;
    work->mode = 4;
    MgSeqModeChangeOff();
    if (fn_1_DF4(work, 1)) {
        MgSeqModeNext();
    }
}

void fn_1_3CC(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    M765_EFFECT *effect = &work->effect;
    M765_STAGE *stage = &work->stage;
    s32 i;
    M765_PLAYER *player;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    if (lbl_1_data_0) {
        for (i = 0; i < 4; i++) {
            player = &work->player[i];
            player->unk7C = 0;
            player->unk90 = 0;
            MgPlayerVibrateKill(player->mgPlayer);
        }
        lbl_1_data_0 = 0;
    }
    work->unk1864 = 0;
    work->mode = 5;
    fn_1_DF4(work, 0);
}

void fn_1_49C(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    fn_1_C464(work);
    work->mode = 6;
    fn_1_DF4(work, 0);
}

void fn_1_4F0(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOff();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo >= 0 && (GMesStatGet(mesId) & 0x10)) {
        fn_1_73C(work->bgmNo, 1000);
        work->bgmNo = -1;
    }
    if (fn_1_C554(work)) {
        MgSeqModeNext();
    }
    work->mode = 7;
    fn_1_DF4(work, 0);
}

void fn_1_594(s16 mode, s16 frameNo)
{
    M765_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOn();
    work->mode = 8;
    fn_1_DF4(work, 0);
}

s32 fn_1_5DC(int seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_604(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_62C(int seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_65C(int seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_68C(int seNo, s16 vol)
{
    HuAudFXVolSet(seNo, vol);
}

void fn_1_6BC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_714(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_73C(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_76C(void)
{
    HuAudAllStop();
}

s32 fn_1_78C(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_7B4(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_7DC(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

void fn_1_80C(int seNo, HuVecF *pos, s32 vol, s32 pan)
{
    float x;
    float y;
    float vol2;
    if (pan) {
        x = 2.0f * (pos->x / 576.0f - 0.5f);
        x = 64.0f + 16.0f * x;
        HuAudFXPanning(seNo, x);
    }
    if (vol) {
        y = pos->y / 480.0f;
        y = (y > 1.0f) ? 1.0f : ((y < 0.0f) ? 0.0f : y);
        vol2 = 104.0f + 23.0f * y;
        HuAudFXVolSet(seNo, vol2);
    }
}
