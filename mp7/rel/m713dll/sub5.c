#include "REL/m713dll.h"

/* Camera module: camera motions, quake and sway. */

s16 lbl_1_bss_130[16];
s16 lbl_1_bss_150[16];
s16 lbl_1_bss_170;
s16 lbl_1_bss_172;
s16 lbl_1_bss_174;
s32 lbl_1_bss_178;
float lbl_1_bss_17C;
float lbl_1_bss_180;
float lbl_1_bss_184;
HuVecF lbl_1_bss_188;
HuVecF lbl_1_bss_194;
float lbl_1_bss_1A0;
u8 lbl_1_bss_1A4;
HuVecF lbl_1_bss_1A8;
HuVecF lbl_1_bss_1B4;

void fn_1_B118(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_130[i] = lbl_1_bss_150[i] = -1;
    }
    lbl_1_bss_170 = 0;
    lbl_1_bss_172 = -1;
    lbl_1_bss_174 = 0;
    lbl_1_bss_17C = 0.0f;
    lbl_1_bss_188.x = lbl_1_bss_188.y = lbl_1_bss_188.z = 0.0f;
    lbl_1_bss_194.x = lbl_1_bss_194.y = lbl_1_bss_194.z = 0.0f;
    lbl_1_bss_1A0 = 0.0f;
    lbl_1_bss_1A4 = 0;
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
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_C2EC);
}

void fn_1_B3C4(void)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_170; i++) {
        Hu3DModelKill(lbl_1_bss_150[i]);
        lbl_1_bss_130[i] = lbl_1_bss_150[i] = -1;
    }
}

void fn_1_B44C(s32 dataNum)
{
    if (lbl_1_bss_170 < 16) {
        lbl_1_bss_130[lbl_1_bss_170] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_150[lbl_1_bss_170] = Hu3DModelCameraCreate(lbl_1_bss_130[lbl_1_bss_170], 1);
        Hu3DCameraMotionOff(lbl_1_bss_150[lbl_1_bss_170]);
        lbl_1_bss_170++;
    }
}

void fn_1_B53C(s16 no)
{
    if (lbl_1_bss_150[no] != -1) {
        if (lbl_1_bss_172 != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_150[lbl_1_bss_172]);
        }
        Hu3DCameraMotionStart(lbl_1_bss_150[no], 1);
        lbl_1_bss_172 = no;
    }
}

void fn_1_B5E8(s16 no)
{
    if (lbl_1_bss_150[no] != -1) {
        if (lbl_1_bss_172 != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_150[lbl_1_bss_172]);
        }
        Hu3DCameraMotionOn(lbl_1_bss_150[no], 1);
        lbl_1_bss_172 = no;
    }
}

void fn_1_B694(void)
{
    if (lbl_1_bss_172 != -1) {
        Hu3DCameraMotionOff(lbl_1_bss_150[lbl_1_bss_172]);
        lbl_1_bss_172 = -1;
    }
}

u8 fn_1_B6F8(void)
{
    if (lbl_1_bss_172 == -1) {
        return 1;
    }
    return Hu3DMotionEndCheck(lbl_1_bss_150[lbl_1_bss_172]) != 0;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_B764(s32 time, float power)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_172 == -1) {
        if (lbl_1_bss_174 == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_1A8.x = pos.x;
            lbl_1_bss_1A8.y = pos.y;
            lbl_1_bss_1A8.z = pos.z;
            lbl_1_bss_1B4.x = target.x;
            lbl_1_bss_1B4.y = target.y;
            lbl_1_bss_1B4.z = target.z;
            lbl_1_bss_184 = 0.0f;
        }
        lbl_1_bss_174 = 1;
        lbl_1_bss_178 = time;
        lbl_1_bss_17C = power;
        lbl_1_bss_180 = 1.0f / time;
    }
}

/* One frame of the camera quake. */
void fn_1_B8B0(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_178 < 0) {
        lbl_1_bss_174 = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_1A8, &up, &lbl_1_bss_1B4);
        return;
    }
    lbl_1_bss_184 += lbl_1_bss_180;
    if (lbl_1_bss_184 > 1.0f) {
        lbl_1_bss_184 = 1.0f;
    }
    ofs.x = -lbl_1_bss_17C + (lbl_1_bss_17C - -lbl_1_bss_17C) * frandf();
    ofs.y = -lbl_1_bss_17C + (lbl_1_bss_17C - -lbl_1_bss_17C) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_184);
    PSVECAdd(&lbl_1_bss_1A8, &ofs, &lbl_1_bss_188);
    PSVECAdd(&lbl_1_bss_1B4, &ofs, &lbl_1_bss_194);
    PSVECSubtract(&lbl_1_bss_188, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_194, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_BAF8(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_172 == -1) {
        if (lbl_1_bss_174 == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_1A8.x = pos.x;
            lbl_1_bss_1A8.y = pos.y;
            lbl_1_bss_1A8.z = pos.z;
            lbl_1_bss_1B4.x = target.x;
            lbl_1_bss_1B4.y = target.y;
            lbl_1_bss_1B4.z = target.z;
        }
        lbl_1_bss_174 = 2;
    }
}

/* One frame of the camera sway. */
void fn_1_BBC0(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = lbl_1_bss_1A8;
    target = lbl_1_bss_1B4;
    lbl_1_bss_1A0 += 0.5f;
    fn_1_9984(&lbl_1_bss_1A0);
    s = HuSin(lbl_1_bss_1A0);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_C230(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    fn_1_BE60();
    if (lbl_1_bss_1A4 == 1 && (0.0f == lbl_1_bss_1A0 || 180.0f == lbl_1_bss_1A0)) {
        lbl_1_bss_1A4 = 0;
        lbl_1_bss_174 = 0;
    }
}

void fn_1_BDC8(HuVecF pos, HuVecF target)
{
    lbl_1_bss_1A8.x = pos.x;
    lbl_1_bss_1A8.y = pos.y;
    lbl_1_bss_1A8.z = pos.z;
    lbl_1_bss_1B4.x = target.x;
    lbl_1_bss_1B4.y = target.y;
    lbl_1_bss_1B4.z = target.z;
    fn_1_BE60();
}

/* Copies the camera's position into CRot, Center and CZoom. */
void fn_1_BE60(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;
    float dot;
    float rad;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center.x = target.x;
    Center.y = target.y;
    Center.z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRot.x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRot.y = HuAtan(dir.x, dir.z);
    {
        HuVecF a = { 0.0f, 1.0f, 0.0f };
        HuVecF b = up;

        dot = PSVECDotProduct(&a, &b);
        rad = acos(dot);
        rotZ = 57.29578f * rad;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRot.z = rotZ;
    }
    CZoom = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
}

static inline void M713_CameraRotGet(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;
    float dot;
    float rad;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center.x = target.x;
    Center.y = target.y;
    Center.z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRot.x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRot.y = HuAtan(dir.x, dir.z);
    {
        HuVecF a = { 0.0f, 1.0f, 0.0f };
        HuVecF b = up;

        dot = PSVECDotProduct(&a, &b);
        rad = acos(dot);
        rotZ = 57.29578f * rad;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRot.z = rotZ;
    }
    CZoom = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
}

/* Up vector for a camera at pos looking at target. */
HuVecF fn_1_C230(HuVecF pos, HuVecF target)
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

/* One frame of the camera quake, inlined into fn_1_5008. */
static inline void M713_CameraQuake(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_178 < 0) {
        lbl_1_bss_174 = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_1A8, &up, &lbl_1_bss_1B4);
        return;
    }
    lbl_1_bss_184 += lbl_1_bss_180;
    if (lbl_1_bss_184 > 1.0f) {
        lbl_1_bss_184 = 1.0f;
    }
    ofs.x = -lbl_1_bss_17C + (lbl_1_bss_17C - -lbl_1_bss_17C) * frandf();
    ofs.y = -lbl_1_bss_17C + (lbl_1_bss_17C - -lbl_1_bss_17C) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_184);
    PSVECAdd(&lbl_1_bss_1A8, &ofs, &lbl_1_bss_188);
    PSVECAdd(&lbl_1_bss_1B4, &ofs, &lbl_1_bss_194);
    PSVECSubtract(&lbl_1_bss_188, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_194, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Camera object: follows motions, CRot/Center/CZoom, quake and sway. */
void fn_1_C2EC(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF rollUp;
    HuVecF up;
    HuVecF dir;
    float rotX;
    float rotY;
    float rotZ;

    if (lbl_1_bss_172 != -1) {
        M713_CameraRotGet();
    }
    if (lbl_1_bss_174 == 0) {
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
    else if (lbl_1_bss_174 != 0 && lbl_1_bss_172 == -1) {
        /* The quake step (fn_1_B8B0) inlined. */
        switch (lbl_1_bss_174) {
            case 1:
                M713_CameraQuake();
                break;
            case 2:
                fn_1_BBC0();
                break;
        }
    }
}
