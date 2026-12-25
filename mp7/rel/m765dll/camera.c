#include "REL/nomath.h"
#include "REL/m765dll.h"

HuVecF lbl_1_data_800 = { 0.0f, 200.0f, 2000.0f };
HuVecF lbl_1_data_80C = { 0.0f, 100.0f, 0.0f };
float lbl_1_data_818 = 45.0f;

void fn_1_7294(M765_CAMERA *camera, M765_WORK *work)
{
    memset(camera, 0, sizeof(M765_CAMERA));
    camera->work = work;
    camera->cameraBit = HU3D_CAM0;
    fn_1_73E8(camera, camera->cameraBit);
    camera->unk6C = (HuVecF) { 0.0f, 1.0f, 0.0f };
    camera->unkC = camera->unk24 = lbl_1_data_800;
    camera->unk18 = camera->unk30 = lbl_1_data_80C;
    camera->unk78 = 0.4f;
    camera->unk8 = 0;
    camera->unk7C = 0.0f;
    camera->unk80 = 0.0f;
    camera->unk84 = 0;
    camera->unk88 = 0;
}

void fn_1_73E8(M765_CAMERA *camera, s32 cameraBit)
{
    Hu3DCameraCreate(cameraBit);
    Hu3DCameraPerspectiveSet(cameraBit, 30.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(cameraBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(cameraBit, 0, 0, 640, 480);
}

void fn_1_74B8(M765_CAMERA *camera)
{
    memset(camera, 0, sizeof(M765_CAMERA));
}

void fn_1_74E8(M765_CAMERA *camera)
{
    M765_WORK *work = camera->work;
    M765_EFFECT *effect = &work->effect;
    HuVecF dir;
    HuVecF d1;
    HuVecF d2;
    HuVecF pos;
    HuVecF target;
    float mag;
    fn_1_77F4(camera);
    switch (camera->unk8) {
        case 0:
            VECSubtract(&camera->unkC, &camera->unk24, &d1);
            VECSubtract(&camera->unk18, &camera->unk30, &d2);
            VECScale(&d1, &d1, camera->unk78);
            VECScale(&d2, &d2, camera->unk78);
            VECAdd(&camera->unk24, &d1, &camera->unk24);
            VECAdd(&camera->unk30, &d2, &camera->unk30);
            VECAdd(&camera->unk24, &camera->unk54, &pos);
            VECAdd(&camera->unk30, &camera->unk60, &target);
            Hu3DCameraPosSetV(camera->cameraBit, &pos, &camera->unk6C, &target);
            break;
        case 1:
            VECSubtract(&camera->unkC, &camera->unk24, &dir);
            mag = VECMag(&dir);
            if (mag > 1.0f && camera->unk88 == 0) {
                camera->unk80 = mag / camera->unk78;
            }
            if (mag <= camera->unk80) {
                camera->unk24 = camera->unkC;
                camera->unk88 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, camera->unk80);
                VECAdd(&camera->unk24, &dir, &camera->unk24);
                camera->unk88 = 1;
            }
            VECSubtract(&camera->unk18, &camera->unk30, &dir);
            mag = VECMag(&dir);
            if (mag > 1.0f && camera->unk84 == 0) {
                camera->unk7C = mag / camera->unk78;
            }
            if (mag <= camera->unk7C) {
                camera->unk30 = camera->unk18;
                camera->unk84 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, camera->unk7C);
                VECAdd(&camera->unk30, &dir, &camera->unk30);
                camera->unk84 = 1;
            }
            VECSubtract(&camera->unk24, &camera->unk3C, &d1);
            VECSubtract(&camera->unk30, &camera->unk48, &d2);
            VECScale(&d1, &d1, 0.2f);
            VECScale(&d2, &d2, 0.2f);
            VECAdd(&camera->unk3C, &d1, &camera->unk3C);
            VECAdd(&camera->unk48, &d2, &camera->unk48);
            VECAdd(&camera->unk3C, &camera->unk54, &pos);
            VECAdd(&camera->unk48, &camera->unk60, &target);
            Hu3DCameraPosSetV(camera->cameraBit, &pos, &camera->unk6C, &target);
            break;
    }
}

void fn_1_77F4(M765_CAMERA *camera)
{
    float s;
    if (camera->unk90 != 0) {
        s = camera->unk94 * sin(M_PI * camera->unkA0 / 180.0);
        camera->unkA0 += camera->unk9C;
        camera->unk94 *= camera->unk98;
        if (camera->unk8C == 0 || camera->unk8C == 3) {
            camera->unk54.x = s;
            camera->unk60.x = s;
        }
        else if (camera->unk8C == 1 || camera->unk8C == 3) {
            camera->unk54.y = s;
            camera->unk60.y = s;
        }
        else if (camera->unk8C == 2 || camera->unk8C == 3) {
            camera->unk54.z = s;
            camera->unk60.z = s;
        }
        if (--camera->unk90 <= 0) {
            camera->unk54 = camera->unk60 = (HuVecF) { 0.0f, 0.0f, 0.0f };
            camera->unk94 = camera->unk98 = camera->unk9C = camera->unkA0 = camera->unk90 = 0;
        }
    }
}

void fn_1_79A0(M765_CAMERA *camera, s32 time, float a, float b, float c)
{
    camera->unk8C = 1;
    camera->unk90 = time;
    camera->unk94 = a;
    camera->unk98 = b;
    camera->unk9C = c;
    camera->unkA0 = 90.0f;
}

void fn_1_79CC(M765_CAMERA *camera)
{
    M765_WORK *work = camera->work;
    float dist;
    Mtx rotY;
    Mtx rotX;
    HuVecF dir;
    HuVecF pos = camera->unk30;
    HuVecF eye;
    HuVecF center;
    float x;
    float y;
    float z;
    float scale;
    VECSubtract(&camera->unk24, &camera->unk30, &dir);
    dist = VECMag(&dir);
    if ((HuPadBtn[0] & 0x4000) && !(HuPadBtn[0] & 0x2000)) {
        x = HuPadSubStkX[0] / 44.0f;
        y = HuPadSubStkY[0] / 44.0f;
        z = HuPadStkY[0] / 56.0f;
        x *= 50.0f;
        y *= 50.0f;
        z *= -50.0f;
        camera->unkC.x += x;
        camera->unkC.y += y;
        camera->unkC.z += z;
        camera->unk18.x += x;
        camera->unk18.y += y;
        camera->unk18.z += z;
        camera->unk24 = camera->unkC;
        camera->unk30 = camera->unk18;
    }
    else if (!(HuPadBtn[0] & 0x4000) && (HuPadBtn[0] & 0x2000)) {
        y = -(HuPadSubStkY[0] / 44.0f);
        scale = 1.0f + 0.02f * y;
        VECScale(&dir, &dir, scale);
        VECAdd(&dir, &pos, &pos);
        camera->unkC = pos;
        camera->unk24 = camera->unkC;
        camera->unk30 = camera->unk18;
    }
    else if ((HuPadBtn[0] & 0x4000) && (HuPadBtn[0] & 0x2000)) {
        x = HuPadSubStkX[0] / 44.0f;
        y = -(HuPadSubStkY[0] / 44.0f);
        x = (((x >= 0.0f) ? x : -x) < 0.1f) ? 0.0f : x;
        y = (((y >= 0.0f) ? y : -y) < 0.1f) ? 0.0f : y;
        MTXRotRad(rotY, 'Y', 0.05f * x);
        MTXRotRad(rotX, 'X', 0.05f * y);
        MTXMultVec(rotY, &dir, &dir);
        MTXMultVec(rotX, &dir, &dir);
        VECAdd(&dir, &pos, &pos);
        camera->unkC = pos;
        camera->unk24 = camera->unkC;
        camera->unk30 = camera->unk18;
        if (HuPadBtn[0] & 0x800) {
            lbl_1_data_818 = (0.2f + lbl_1_data_818 > 90.0f) ? 90.0f : ((0.2f + lbl_1_data_818 < 0.0f) ? 0.0f : 0.2f + lbl_1_data_818);
            Hu3DCameraPerspectiveSet(camera->cameraBit, lbl_1_data_818, 20.0f, 50000.0f, 1.2f);
        }
        else if (HuPadBtn[0] & 0x400) {
            lbl_1_data_818 = (lbl_1_data_818 - 0.2f > 90.0f) ? 90.0f : ((lbl_1_data_818 - 0.2f < 0.0f) ? 0.0f : lbl_1_data_818 - 0.2f);
            Hu3DCameraPerspectiveSet(camera->cameraBit, lbl_1_data_818, 20.0f, 50000.0f, 1.2f);
        }
    }
    eye = camera->unk24;
    center = camera->unk30;
    pos = *work->player[0].pos;
    VECAdd(&eye, &pos, &eye);
    VECAdd(&center, &pos, &center);
    fontcolor = 0;
    print8(443, 336, 1.5f, "PX:%f", eye.x);
    print8(443, 348, 1.5f, "PY:%f", eye.y);
    print8(443, 360, 1.5f, "PZ:%f", eye.z);
    print8(443, 372, 1.5f, "IX:%f", center.x);
    print8(443, 384, 1.5f, "IY:%f", center.y);
    print8(443, 396, 1.5f, "IZ:%f", center.z);
    print8(443, 408, 1.5f, "FOVY:%f", lbl_1_data_818);
    fontcolor = 0;
    print8(437, 336, 1.5f, "PX:%f", eye.x);
    print8(437, 348, 1.5f, "PY:%f", eye.y);
    print8(437, 360, 1.5f, "PZ:%f", eye.z);
    print8(437, 372, 1.5f, "IX:%f", center.x);
    print8(437, 384, 1.5f, "IY:%f", center.y);
    print8(437, 396, 1.5f, "IZ:%f", center.z);
    print8(437, 408, 1.5f, "FOVY:%f", lbl_1_data_818);
    fontcolor = 0;
    print8(440, 338, 1.5f, "PX:%f", eye.x);
    print8(440, 350, 1.5f, "PY:%f", eye.y);
    print8(440, 362, 1.5f, "PZ:%f", eye.z);
    print8(440, 374, 1.5f, "IX:%f", center.x);
    print8(440, 386, 1.5f, "IY:%f", center.y);
    print8(440, 398, 1.5f, "IZ:%f", center.z);
    print8(440, 410, 1.5f, "FOVY:%f", lbl_1_data_818);
    fontcolor = 0;
    print8(440, 334, 1.5f, "PX:%f", eye.x);
    print8(440, 346, 1.5f, "PY:%f", eye.y);
    print8(440, 358, 1.5f, "PZ:%f", eye.z);
    print8(440, 370, 1.5f, "IX:%f", center.x);
    print8(440, 382, 1.5f, "IY:%f", center.y);
    print8(440, 394, 1.5f, "IZ:%f", center.z);
    print8(440, 406, 1.5f, "FOVY:%f", lbl_1_data_818);
    fontcolor = 7;
    print8(440, 336, 1.5f, "PX:%f", eye.x);
    print8(440, 348, 1.5f, "PY:%f", eye.y);
    print8(440, 360, 1.5f, "PZ:%f", eye.z);
    print8(440, 372, 1.5f, "IX:%f", center.x);
    print8(440, 384, 1.5f, "IY:%f", center.y);
    print8(440, 396, 1.5f, "IZ:%f", center.z);
    print8(440, 408, 1.5f, "FOVY:%f", lbl_1_data_818);
}
