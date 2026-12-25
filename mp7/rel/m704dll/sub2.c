#include "REL/m704dll.h"

/* The camera module: four cameras, one per player's quarter of the split screen, each with
   motions, quake and sway. */

M704_CAMWORK lbl_1_bss_78;

/* Viewport of each camera: x, y, width, height. */
const float lbl_1_rodata_A18[16] = {
    0.0f, 0.0f, 640.0f, 480.0f,
    640.0f, 480.0f, 0.0f, 0.0f,
    640.0f, 480.0f, 0.0f, 0.0f,
    640.0f, 480.0f, 0.0f, 0.0f,
};
/* Starting eye and target of each camera. */
const float lbl_1_rodata_A58[24] = {
    998.0f, 323.0f, 941.0f, 1000.0f, 225.0f, 0.0f,
    998.0f, 323.0f, 941.0f, 1000.0f, 225.0f, 0.0f,
    998.0f, 323.0f, 941.0f, 1000.0f, 225.0f, 0.0f,
    998.0f, 323.0f, 941.0f, 1000.0f, 225.0f, 0.0f,
};

void fn_1_4858(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    s32 l;

    memset(&lbl_1_bss_78, 0, sizeof(M704_CAMWORK));
    for (i = 0; i < 16; i++) {
        lbl_1_bss_78.mot[i] = -1;
    }
    lbl_1_bss_78.motNum = 0;
    for (j = 0; j < 4; j++) {
        fn_1_4BB8(j);
    }
    Hu3DCameraCreate(15);
    Hu3DCameraPerspectiveSet(15, 45.0f, 100.0f, 70000.0f, 1.2f);
    for (k = 0, bit = 1; k < 4; k++, bit <<= 1) {
        Hu3DCameraViewportSet(bit, lbl_1_rodata_A18[k * 4], lbl_1_rodata_A18[k * 4 + 1], lbl_1_rodata_A18[k * 4 + 2], lbl_1_rodata_A18[k * 4 + 3], 0.0f,
            1.0f);
        Hu3DCameraScissorSet(bit, lbl_1_rodata_A18[k * 4], lbl_1_rodata_A18[k * 4 + 1], lbl_1_rodata_A18[k * 4 + 2], lbl_1_rodata_A18[k * 4 + 3]);
    }
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_6358);
    for (l = 0; l < 4; l++) {
        HuVecF pos;
        HuVecF target;

        pos.x = lbl_1_rodata_A58[l * 6];
        pos.y = lbl_1_rodata_A58[l * 6 + 1];
        pos.z = lbl_1_rodata_A58[l * 6 + 2];
        target.x = lbl_1_rodata_A58[l * 6 + 3];
        target.y = lbl_1_rodata_A58[l * 6 + 4];
        target.z = lbl_1_rodata_A58[l * 6 + 5];
        fn_1_5DD0(pos, target, l);
    }
}

void fn_1_4BB8(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    s32 i;

    for (i = 0; i < 16; i++) {
        cam->mdl[i] = -1;
    }
    cam->cur = -1;
    cam->mode = 0;
    cam->quakePower = 0.0f;
    cam->pos.x = cam->pos.y = cam->pos.z = 0.0f;
    cam->target.x = cam->target.y = cam->target.z = 0.0f;
    cam->swayAngle = 0.0f;
    cam->swayStopF = 0;
    CRotM[camNo].x = -20.0f;
    CRotM[camNo].y = 0.0f;
    CRotM[camNo].z = 0.0f;
    CenterM[camNo].x = 0.0f;
    CenterM[camNo].y = 150.0f;
    CenterM[camNo].z = 0.0f;
    CZoomM[camNo] = 8000.0f;
}

void fn_1_4D50(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        fn_1_4DF8(i);
    }
    for (j = 0; j < lbl_1_bss_78.motNum; j++) {
        Hu3DMotionKill(lbl_1_bss_78.mot[j]);
        lbl_1_bss_78.mot[j] = -1;
    }
    lbl_1_bss_78.motNum = 0;
}

void fn_1_4DF8(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    s32 i;

    for (i = 0; i < lbl_1_bss_78.motNum; i++) {
        Hu3DModelKill(cam->mdl[i]);
        cam->mdl[i] = -1;
    }
}

void fn_1_4E78(s32 dataNum)
{
    s32 i;

    if (lbl_1_bss_78.motNum < 16) {
        lbl_1_bss_78.mot[lbl_1_bss_78.motNum] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        for (i = 0; i < 4; i++) {
            M704_CAMERA *cam = &lbl_1_bss_78.cam[i];

            cam->mdl[lbl_1_bss_78.motNum] = Hu3DModelCameraCreate(lbl_1_bss_78.mot[lbl_1_bss_78.motNum], 1 << i);
            Hu3DCameraMotionOff(cam->mdl[lbl_1_bss_78.motNum]);
        }
        lbl_1_bss_78.motNum++;
    }
}

void fn_1_4F88(s16 no, s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionStart(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_5030(s16 no, s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionOn(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_50D8(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    if (cam->cur != -1) {
        Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        cam->cur = -1;
        cam->playF = 1;
    }
}

u8 fn_1_5144(s32 camNo)
{
    u8 ret = 0;
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    if (!cam->playF) {
        return ret;
    }
    if (cam->playF == 1) {
        ret = 1;
    }
    cam->playF = Hu3DMotionEndCheck(cam->mdl[cam->cur]) != 0;
    return ret;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_51DC(s32 time, float power, s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->cur == -1) {
        if (cam->mode == 0) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->basePos.x = pos.x;
            cam->basePos.y = pos.y;
            cam->basePos.z = pos.z;
            cam->baseTarget.x = target.x;
            cam->baseTarget.y = target.y;
            cam->baseTarget.z = target.z;
            cam->quakeScale = 0.0f;
        }
        cam->mode = 1;
        cam->quakeTime = time;
        cam->quakePower = power;
        cam->quakeSpeed = 1.0f / time;
    }
}

static inline HuVecF M704_UpGet(HuVecF pos, HuVecF target)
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

/* One frame of the camera quake. */
static inline void M704_CameraQuake(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        {
            HuVecF tmp;

            tmp = M704_UpGet(cam->basePos, cam->baseTarget);

            up.x = tmp.x;
            up.y = tmp.y;
            up.z = tmp.z;
        }
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
        return;
    }
    cam->quakeScale += cam->quakeSpeed;
    if (cam->quakeScale > 1.0f) {
        cam->quakeScale = 1.0f;
    }
    ofs.x = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
    ofs.y = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, cam->quakeScale);
    PSVECAdd(&cam->basePos, &ofs, &cam->pos);
    PSVECAdd(&cam->baseTarget, &ofs, &cam->target);
    PSVECSubtract(&cam->pos, &pos, &posDiff);
    PSVECSubtract(&cam->target, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    {
        HuVecF tmp;

        tmp = M704_UpGet(pos, target);

        up.x = tmp.x;
        up.y = tmp.y;
        up.z = tmp.z;
    }
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

void fn_1_52EC(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        {
            HuVecF tmp;

            tmp = fn_1_5D14(cam->basePos, cam->baseTarget);

            up.x = tmp.x;
            up.y = tmp.y;
            up.z = tmp.z;
        }
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
        return;
    }
    cam->quakeScale += cam->quakeSpeed;
    if (cam->quakeScale > 1.0f) {
        cam->quakeScale = 1.0f;
    }
    ofs.x = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
    ofs.y = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, cam->quakeScale);
    PSVECAdd(&cam->basePos, &ofs, &cam->pos);
    PSVECAdd(&cam->baseTarget, &ofs, &cam->target);
    PSVECSubtract(&cam->pos, &pos, &posDiff);
    PSVECSubtract(&cam->target, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    {
        HuVecF tmp;

        tmp = fn_1_5D14(pos, target);

        up.x = tmp.x;
        up.y = tmp.y;
        up.z = tmp.z;
    }
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_558C(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->cur == -1) {
        if (cam->mode == 0) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->basePos.x = pos.x;
            cam->basePos.y = pos.y;
            cam->basePos.z = pos.z;
            cam->baseTarget.x = target.x;
            cam->baseTarget.y = target.y;
            cam->baseTarget.z = target.z;
        }
        cam->mode = 2;
    }
}

/* One frame of the camera sway. */
void fn_1_5638(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = cam->basePos;
    target = cam->baseTarget;
    cam->swayAngle += 0.5f;
    fn_1_367C(&cam->swayAngle);
    s = HuSin(cam->swayAngle);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_5D14(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_58B0(camNo);
    if (cam->swayStopF == 1 && (0.0f == cam->swayAngle || 180.0f == cam->swayAngle)) {
        cam->swayStopF = 0;
        cam->mode = 0;
    }
}

void fn_1_581C(HuVecF pos, HuVecF target, s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    cam->basePos.x = pos.x;
    cam->basePos.y = pos.y;
    cam->basePos.z = pos.z;
    cam->baseTarget.x = target.x;
    cam->baseTarget.y = target.y;
    cam->baseTarget.z = target.z;
    fn_1_58B0(camNo);
}

/* Copies the camera's position into CRotM, CenterM and CZoomM. */
static inline void M704_CameraRotUpdate(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;

    Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
    CenterM[camNo].x = target.x;
    CenterM[camNo].y = target.y;
    CenterM[camNo].z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRotM[camNo].y = HuAtan(dir.x, dir.z);
    if (cam->cur != -1) {
        HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
        HuVecF upCopy = up;
        float dot;
        float angle;

        dot = PSVECDotProduct(&yAxis, &upCopy);
        angle = acos(dot);
        rotZ = 57.29578f * angle;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRotM[camNo].z = rotZ;
    }
    else {
        CRotM[camNo].z = 0.0f;
    }
    CZoomM[camNo] = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
}

void fn_1_58B0(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;

    Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
    CenterM[camNo].x = target.x;
    CenterM[camNo].y = target.y;
    CenterM[camNo].z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRotM[camNo].y = HuAtan(dir.x, dir.z);
    if (cam->cur != -1) {
        HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
        HuVecF upCopy = up;
        float dot;
        float angle;

        dot = PSVECDotProduct(&yAxis, &upCopy);
        angle = acos(dot);
        rotZ = 57.29578f * angle;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRotM[camNo].z = rotZ;
    }
    else {
        CRotM[camNo].z = 0.0f;
    }
    CZoomM[camNo] = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
}

/* Places the camera from CRotM, CenterM and CZoomM. */

/* Up vector for a camera at pos looking at target. */
HuVecF fn_1_5D14(HuVecF pos, HuVecF target)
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

/* Sets the camera's base eye and target and copies them into CRotM, CenterM and CZoomM. */

/* Points a camera from pos at target. */
void fn_1_5DD0(HuVecF pos, HuVecF target, s32 camNo)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M704_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    {
        M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

        cam->basePos.x = pos.x;
        cam->basePos.y = pos.y;
        cam->basePos.z = pos.z;
        cam->baseTarget.x = target.x;
        cam->baseTarget.y = target.y;
        cam->baseTarget.z = target.z;
        {
            M704_CAMERA *rotCam = &lbl_1_bss_78.cam[camNo];
            HuVecF camPos;
            HuVecF camTarget;
            HuVecF up;
            HuVecF dir;
            float rotZ;

            Hu3DCameraPosGet(1 << camNo, &camPos, &up, &camTarget);
            CenterM[camNo].x = camTarget.x;
            CenterM[camNo].y = camTarget.y;
            CenterM[camNo].z = camTarget.z;
            PSVECSubtract(&camPos, &camTarget, &dir);
            CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
            CRotM[camNo].y = HuAtan(dir.x, dir.z);
            if (rotCam->cur != -1) {
                HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
                HuVecF upCopy = up;
                float dot;
                float angle;

                dot = PSVECDotProduct(&yAxis, &upCopy);
                angle = acos(dot);
                rotZ = 57.29578f * angle;
                if (up.y < 0.0f) {
                    rotZ = 360.0f - rotZ;
                }
                CRotM[camNo].z = rotZ;
            }
            else {
                CRotM[camNo].z = 0.0f;
            }
            CZoomM[camNo] = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
        }
    }
}

void fn_1_6358(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_6398(i);
    }
}

/* One frame of a camera: follow its motion, or place it from CRotM, or quake or sway. */
void fn_1_6398(s32 camNo)
{
    M704_CAMERA *cam = &lbl_1_bss_78.cam[camNo];

    if (cam->cur != -1) {
        M704_CameraRotUpdate(camNo);
    }
    else if (cam->mode == 0) {
        HuVecF pos;
        HuVecF target;
        HuVecF rollUp;
        HuVecF up;
        HuVecF dir;
        float rotX;
        float rotY;
        float rotZ;

        rotX = CRotM[camNo].x;
        rotY = CRotM[camNo].y;
        rotZ = CRotM[camNo].z;
        pos.x = CenterM[camNo].x + CZoomM[camNo] * (HuSin(rotY) * HuCos(rotX));
        pos.y = CenterM[camNo].y + CZoomM[camNo] * -HuSin(rotX);
        pos.z = CenterM[camNo].z + CZoomM[camNo] * (HuCos(rotY) * HuCos(rotX));
        target.x = CenterM[camNo].x;
        target.y = CenterM[camNo].y;
        target.z = CenterM[camNo].z;
        up.x = HuSin(rotY) * HuSin(rotX);
        up.y = HuCos(rotX);
        up.z = HuCos(rotY) * HuSin(rotX);
        PSVECSubtract(&pos, &target, &dir);
        PSVECNormalize(&dir, &dir);
        /* Rotate up around the view direction by CRotM.z. */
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
        Hu3DCameraPosSetV(1 << camNo, &pos, &rollUp, &target);
    }
    if (cam->mode != 0 && cam->cur == -1) {
        switch (cam->mode) {
            case 1:
                M704_CameraQuake(camNo);
                break;
            case 2:
                fn_1_5638(camNo);
                break;
        }
    }
}
