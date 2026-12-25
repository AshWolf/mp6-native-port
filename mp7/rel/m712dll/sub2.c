#include "REL/m712dll.h"

/* Camera module: camera motions, quake and sway. */

extern s16 lbl_1_bss_50[16];
extern s16 lbl_1_bss_70[16];
extern s16 lbl_1_bss_90;
extern s16 lbl_1_bss_92;
extern s16 lbl_1_bss_94;
extern s32 lbl_1_bss_98;
extern float lbl_1_bss_9C;
extern float lbl_1_bss_A0;
extern float lbl_1_bss_A4;
extern HuVecF lbl_1_bss_A8;
extern HuVecF lbl_1_bss_B4;
extern float lbl_1_bss_C0;
extern u8 lbl_1_bss_C4;
extern HuVecF lbl_1_bss_C8;
extern HuVecF lbl_1_bss_D4;

void fn_1_39F8(void)
{
    s32 i;
    HuVecF pos;
    HuVecF target;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_50[i] = lbl_1_bss_70[i] = -1;
    }
    lbl_1_bss_90 = 0;
    lbl_1_bss_92 = -1;
    lbl_1_bss_94 = 0;
    lbl_1_bss_9C = 0.0f;
    lbl_1_bss_A8.x = lbl_1_bss_A8.y = lbl_1_bss_A8.z = 0.0f;
    lbl_1_bss_B4.x = lbl_1_bss_B4.y = lbl_1_bss_B4.z = 0.0f;
    lbl_1_bss_C0 = 0.0f;
    lbl_1_bss_C4 = 0;
    CRot.x = -20.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 150.0f;
    Center.z = 0.0f;
    CZoom = 8000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 60000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_5008);
    pos.x = 0.0f;
    pos.y = 360.0f;
    pos.z = 1520.0f;
    target.x = 125.0f;
    target.y = 350.0f;
    target.z = 0.0f;
    fn_1_4BD0(pos, target);
}

void fn_1_3D58(void)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_90; i++) {
        Hu3DModelKill(lbl_1_bss_70[i]);
        lbl_1_bss_50[i] = lbl_1_bss_70[i] = -1;
    }
}

void fn_1_3DE0(s32 dataNum)
{
    if (lbl_1_bss_90 < 16) {
        lbl_1_bss_50[lbl_1_bss_90] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_70[lbl_1_bss_90] = Hu3DModelCameraCreate(lbl_1_bss_50[lbl_1_bss_90], 1);
        Hu3DCameraMotionOff(lbl_1_bss_70[lbl_1_bss_90]);
        lbl_1_bss_90++;
    }
}

void fn_1_3ED0(s16 no)
{
    if (lbl_1_bss_70[no] != -1) {
        if (lbl_1_bss_92 != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_70[lbl_1_bss_92]);
        }
        Hu3DCameraMotionStart(lbl_1_bss_70[no], 1);
        lbl_1_bss_92 = no;
    }
}

void fn_1_3F7C(s16 no)
{
    if (lbl_1_bss_70[no] != -1) {
        if (lbl_1_bss_92 != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_70[lbl_1_bss_92]);
        }
        Hu3DCameraMotionOn(lbl_1_bss_70[no], 1);
        lbl_1_bss_92 = no;
    }
}

void fn_1_4028(void)
{
    if (lbl_1_bss_92 != -1) {
        Hu3DCameraMotionOff(lbl_1_bss_70[lbl_1_bss_92]);
        lbl_1_bss_92 = -1;
    }
}

u8 fn_1_408C(void)
{
    if (lbl_1_bss_92 == -1) {
        return 1;
    }
    return Hu3DMotionEndCheck(lbl_1_bss_70[lbl_1_bss_92]) != 0;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_40F8(s32 time, float power)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_92 == -1) {
        if (lbl_1_bss_94 == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_C8.x = pos.x;
            lbl_1_bss_C8.y = pos.y;
            lbl_1_bss_C8.z = pos.z;
            lbl_1_bss_D4.x = target.x;
            lbl_1_bss_D4.y = target.y;
            lbl_1_bss_D4.z = target.z;
            lbl_1_bss_A4 = 0.0f;
        }
        lbl_1_bss_94 = 1;
        lbl_1_bss_98 = time;
        lbl_1_bss_9C = power;
        lbl_1_bss_A0 = 1.0f / time;
    }
}

/* One frame of the camera quake. */
void fn_1_4244(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_98 < 0) {
        lbl_1_bss_94 = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_C8, &up, &lbl_1_bss_D4);
        return;
    }
    lbl_1_bss_A4 += lbl_1_bss_A0;
    if (lbl_1_bss_A4 > 1.0f) {
        lbl_1_bss_A4 = 1.0f;
    }
    ofs.x = -lbl_1_bss_9C + (lbl_1_bss_9C - -lbl_1_bss_9C) * frandf();
    ofs.y = -lbl_1_bss_9C + (lbl_1_bss_9C - -lbl_1_bss_9C) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_A4);
    PSVECAdd(&lbl_1_bss_C8, &ofs, &lbl_1_bss_A8);
    PSVECAdd(&lbl_1_bss_D4, &ofs, &lbl_1_bss_B4);
    PSVECSubtract(&lbl_1_bss_A8, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_B4, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_448C(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_92 == -1) {
        if (lbl_1_bss_94 == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_C8.x = pos.x;
            lbl_1_bss_C8.y = pos.y;
            lbl_1_bss_C8.z = pos.z;
            lbl_1_bss_D4.x = target.x;
            lbl_1_bss_D4.y = target.y;
            lbl_1_bss_D4.z = target.z;
        }
        lbl_1_bss_94 = 2;
    }
}

/* One frame of the camera sway. */
void fn_1_4554(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = lbl_1_bss_C8;
    target = lbl_1_bss_D4;
    lbl_1_bss_C0 += 0.5f;
    fn_1_2BCC(&lbl_1_bss_C0);
    s = HuSin(lbl_1_bss_C0);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_4B14(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    fn_1_47F4();
    if (lbl_1_bss_C4 == 1 && (0.0f == lbl_1_bss_C0 || 180.0f == lbl_1_bss_C0)) {
        lbl_1_bss_C4 = 0;
        lbl_1_bss_94 = 0;
    }
}

void fn_1_475C(HuVecF *pos, HuVecF *target)
{
    lbl_1_bss_C8.x = pos->x;
    lbl_1_bss_C8.y = pos->y;
    lbl_1_bss_C8.z = pos->z;
    lbl_1_bss_D4.x = target->x;
    lbl_1_bss_D4.y = target->y;
    lbl_1_bss_D4.z = target->z;
    fn_1_47F4();
}

/* Copies the camera's position into CRot, Center and CZoom. */
inline void fn_1_47F4(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center.x = target.x;
    Center.y = target.y;
    Center.z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRot.x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRot.y = HuAtan(dir.x, dir.z);
    CRot.z = 0.0f;
    CZoom = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
}

/* Up vector for a camera at pos looking at target. */
inline HuVecF fn_1_4B14(HuVecF pos, HuVecF target)
{
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF up;
    HuVecF dir;
    HuVecF side;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&yAxis, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &up);
    PSVECNormalize(&up, &up);
    return up;
}

/* fn_1_4B14 as inlined into fn_1_4BD0: the original kept an unused pointer to pos. */
static inline HuVecF M712_UpGet(HuVecF pos, HuVecF target)
{
    HuVecF *posP = &pos;
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF up;
    HuVecF dir;
    HuVecF side;

    (void)posP;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&yAxis, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &up);
    PSVECNormalize(&up, &up);
    return up;
}

void fn_1_4BD0(HuVecF pos, HuVecF target)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M712_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    fn_1_47F4();
}

/* One frame of the camera quake, inlined into fn_1_5008. */
static inline void M712_CameraQuake(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_98 < 0) {
        lbl_1_bss_94 = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_C8, &up, &lbl_1_bss_D4);
        return;
    }
    lbl_1_bss_A4 += lbl_1_bss_A0;
    if (lbl_1_bss_A4 > 1.0f) {
        lbl_1_bss_A4 = 1.0f;
    }
    ofs.x = -lbl_1_bss_9C + (lbl_1_bss_9C - -lbl_1_bss_9C) * frandf();
    ofs.y = -lbl_1_bss_9C + (lbl_1_bss_9C - -lbl_1_bss_9C) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_A4);
    PSVECAdd(&lbl_1_bss_C8, &ofs, &lbl_1_bss_A8);
    PSVECAdd(&lbl_1_bss_D4, &ofs, &lbl_1_bss_B4);
    PSVECSubtract(&lbl_1_bss_A8, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_B4, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* One frame of the camera sway, inlined into fn_1_5008. */
static inline void M712_CameraSway(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = lbl_1_bss_C8;
    target = lbl_1_bss_D4;
    lbl_1_bss_C0 += 0.5f;
    fn_1_2BCC(&lbl_1_bss_C0);
    s = HuSin(lbl_1_bss_C0);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_4B14(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Camera object: follows motions, CRot/Center/CZoom, quake and sway. */
void fn_1_5008(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF rollUp;
    HuVecF up;
    HuVecF dir;
    float rotX;
    float rotY;
    float rotZ;

    if (lbl_1_bss_92 != -1) {
        fn_1_47F4();
    }
    if (lbl_1_bss_94 == 0) {
        rotX = CRot.x;
        rotY = CRot.y;
        rotZ = CRot.z;
        pos.x = Center.x + CZoom * (HuSin(rotY) * HuCos(rotX));
        pos.y = Center.y + CZoom * -HuSin(rotX);
        pos.z = Center.z + CZoom * (HuCos(rotY) * HuCos(rotX));
        target.x = Center.x;
        target.y = Center.y;
        target.z = Center.z;
        up.x = HuSin(rotY) * HuSin(rotX);
        up.y = HuCos(rotX);
        up.z = HuCos(rotY) * HuSin(rotX);
        PSVECSubtract(&pos, &target, &dir);
        PSVECNormalize(&dir, &dir);
        /* Rotate up around the view direction by CRot.z. */
        rollUp.x = up.x * (dir.x * dir.x + (1.0f - dir.x * dir.x) * HuCos(rotZ))
            + up.y * (dir.x * dir.y * (1.0 - HuCos(rotZ)) - dir.z * HuSin(rotZ))
            + up.z * (dir.x * dir.z * (1.0 - HuCos(rotZ)) + dir.y * HuSin(rotZ));
        rollUp.y = up.x * (dir.x * dir.y * (1.0 - HuCos(rotZ)) + dir.z * HuSin(rotZ))
            + up.y * (dir.y * dir.y + (1.0f - dir.y * dir.y) * HuCos(rotZ))
            + up.z * (dir.y * dir.z * (1.0 - HuCos(rotZ)) - dir.x * HuSin(rotZ));
        rollUp.z = up.x * (dir.x * dir.z * (1.0 - HuCos(rotZ)) - dir.y * HuSin(rotZ))
            + up.y * (dir.y * dir.z * (1.0 - HuCos(rotZ)) + dir.x * HuSin(rotZ))
            + up.z * (dir.z * dir.z + (1.0f - dir.z * dir.z) * HuCos(rotZ));
        PSVECNormalize(&rollUp, &rollUp);
        Hu3DCameraPosSetV(1, &pos, &rollUp, &target);
    }
    else if (lbl_1_bss_94 != 0 && lbl_1_bss_92 == -1) {
        /* The quake and sway steps (fn_1_4244 and fn_1_4554) inlined. */
        switch (lbl_1_bss_94) {
            case 1:
                M712_CameraQuake();
                break;
            case 2:
                M712_CameraSway();
                fn_1_47F4();
                if (lbl_1_bss_C4 == 1 && (0.0f == lbl_1_bss_C0 || 180.0f == lbl_1_bss_C0)) {
                    lbl_1_bss_C4 = 0;
                    lbl_1_bss_94 = 0;
                }
                break;
        }
    }
}
