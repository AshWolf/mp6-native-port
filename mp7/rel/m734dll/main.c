#include "REL/m734dll.h"

s32 lbl_1_bss_334[4];
u8 lbl_1_bss_330[0x8] __attribute__((aligned(8)));
s32 lbl_1_bss_328[2];
s32 lbl_1_bss_40[186];
u8 lbl_1_bss_3C[0x8] __attribute__((aligned(8)));
u8 lbl_1_bss_34[0x10] __attribute__((aligned(8)));
u8 lbl_1_bss_24[0x20] __attribute__((aligned(8)));
s32 lbl_1_bss_20[1];
s32 lbl_1_bss_1C[1];
s16 lbl_1_bss_18;
s32 lbl_1_bss_14[1];
s32 lbl_1_bss_10[1];
u8 lbl_1_bss_C[0x8] __attribute__((aligned(8)));
u8 lbl_1_bss_8[0x8] __attribute__((aligned(8)));
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void fn_1_2CC(void);

void ObjectSetup(void)
{
    HU3D_LIGHTID lightId;

    lbl_1_bss_4 = MgActorObjectSetup();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, -1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { 200.0f, 8000.0f, -500.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.5f, 3);
    }
    HuPrcChildCreate(fn_1_2CC, 100, 0x3000, 0, lbl_1_bss_4);
}

const u8 lbl_1_rodata_50[12] = { 0xFF, 0x0F, 0x14, 0x10, 0x97, 0xFF, 0x00, 0xF6, 0x0C, 0xFC, 0xE4, 0x05 };

const s32 lbl_1_rodata_5C[15] = {
    DATA_MAKE_NUM(0x70, 0x9), DATA_MAKE_NUM(0x70, 0xA), DATA_MAKE_NUM(0x70, 0xB),
    DATA_MAKE_NUM(0x70, 0xC), DATA_MAKE_NUM(0x70, 0xE), DATA_MAKE_NUM(0x70, 0x0),
    DATA_MAKE_NUM(0x70, 0x1), DATA_MAKE_NUM(0x70, 0x2), DATA_MAKE_NUM(0x70, 0x3),
    DATA_MAKE_NUM(0x70, 0x5), DATA_MAKE_NUM(0x70, 0x6), DATA_MAKE_NUM(0x70, 0x8),
    DATA_MAKE_NUM(0x70, 0x7), DATA_MAKE_NUM(0x70, 0x4), DATA_MAKE_NUM(0x70, 0xF)
};

const s32 lbl_1_rodata_98[2] = { DATA_MAKE_NUM(0x70, 0xD), DATA_MAKE_NUM(0x70, 0xD) };

const s32 lbl_1_rodata_A0[2] = { DATA_MAKE_NUM(0x70, 0x11), DATA_MAKE_NUM(0x70, 0x12) };

void fn_1_2F0(void);
void fn_1_368(void);
void fn_1_36C(void);
void fn_1_3E0(void);
void fn_1_3E4(void);
void fn_1_438(void);
void fn_1_43C(void);
void fn_1_440(void);
void fn_1_444(void);
MGSEQ_PARAM lbl_1_data_0 = { 0, 1, (MGSEQ_FUNC)fn_1_2F0, (MGSEQ_FUNC)fn_1_368, (MGSEQ_FUNC)fn_1_36C, (MGSEQ_FUNC)fn_1_3E0, (MGSEQ_FUNC)fn_1_3E4,
    (MGSEQ_FUNC)fn_1_438, (MGSEQ_FUNC)fn_1_43C, (MGSEQ_FUNC)fn_1_440, (MGSEQ_FUNC)fn_1_444 };
s32 lbl_1_data_28 = -1;

void fn_1_2CC(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_2F0(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_4A4);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x44, HU_MEMNUM_OVL);
    memset(obj->data, 0, 0x44);
    MgSeqModeNext();
}

void fn_1_368(void)
{
}

void fn_1_36C(void)
{
    if (lbl_1_data_28 == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28 = HuAudSStreamPlay(0x37);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_3E0(void)
{
}

void fn_1_3E4(void)
{
    if (lbl_1_data_28 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28, 1000);
        lbl_1_data_28 = -1;
    }
}

void fn_1_438(void)
{
}

void fn_1_43C(void)
{
}

void fn_1_440(void)
{
}

void fn_1_444(void)
{
}

void fn_1_448(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_470(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}
