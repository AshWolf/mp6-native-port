#include "REL/m707Dll.h"

M707_CAMERA_TBL lbl_1_data_50[1] = { { { 0.0f, 120.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f } };

void fn_1_1014(s32 no)
{
    M707_CAMERA_WORK *work;
    s32 i;

    work = lbl_1_bss_1B8->data;
    for (i = 0; i < 4; i++) {
        work->cam[i].zoom = CZoomM[i] = lbl_1_data_50[no].zoom;
        work->cam[i].center = CenterM[i] = lbl_1_data_50[no].center;
        work->cam[i].rot = CRotM[i] = lbl_1_data_50[no].rot;
    }
}

void fn_1_114C(void)
{
    M707_CAMERA *cam;
    M707_CAMERA_WORK *work;
    s32 i;

    lbl_1_bss_1B8 = omAddObjEx(lbl_1_bss_170, OM_OUTVIEW_PRIO, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_1B8->work[0] = 4;
    lbl_1_bss_1B8->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_CAMERA_WORK), HU_MEMNUM_OVL);
    work = lbl_1_bss_1B8->data;
    work->cam = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M707_CAMERA) * 4, HU_MEMNUM_OVL);
    work->unk4 = work->unk6 = 0;
    work->cam[0].bit = HU3D_CAM0;
    work->cam[1].bit = HU3D_CAM1;
    work->cam[2].bit = HU3D_CAM2;
    work->cam[3].bit = HU3D_CAM3;
    for (i = 0; i < 4; i++) {
        cam = &work->cam[i];
        cam->fov = 45.0f;
        cam->near = 20.0f;
        cam->far = 25000.0f;
        cam->aspect = 1.2f;
        cam->center = CenterM[i];
        cam->rot = CRotM[i];
        cam->zoom = CZoomM[i];
        cam->vpNear = 0.0f;
        cam->vpFar = 1.0f;
        if (i == 0) {
            cam->vpX = 0.0f;
            cam->vpY = 0.0f;
            cam->vpW = 640.0f;
            cam->vpH = 480.0f;
        }
        else {
            cam->vpX = 0.0f;
            cam->vpY = 0.0f;
            cam->vpW = 0.0f;
            cam->vpH = 0.0f;
        }
        Hu3DCameraCreate(cam->bit);
        Hu3DCameraPerspectiveSet(cam->bit, cam->fov, cam->near, cam->far, cam->aspect);
        Hu3DCameraViewportSet(cam->bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, cam->vpNear, cam->vpFar);
        Hu3DCameraScissorSet(cam->bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH);
    }
    lbl_1_bss_1B4 = 0;
}

void fn_1_1448(void)
{
    M707_CAMERA *cam;
    s32 i;
    M707_CAMERA_WORK *work;
    u32 sx;
    u32 sy;
    u32 ex;
    u32 ey;
    float t;
    float sw;
    float sh;
    float rw;
    float rh;
    float aw;
    float ah;

    work = lbl_1_bss_1B8->data;
    if (lbl_1_bss_1B0 > 60) {
        lbl_1_bss_1B4 = 1;
        lbl_1_bss_1B0 = 0;
        HuPrcEnd();
        return;
    }
    t = lbl_1_bss_1B0 / 60.0f;
    sw = 336.0f * t;
    sh = 280.0f * t;
    rw = 640.0f - sw;
    rh = 480.0f - sh;
    aw = sw + (1.0f - t) * rw;
    ah = sh + (1.0f - t) * rh;
    for (i = 0; i < 4; i++) {
        cam = &work->cam[i];
        cam->vpX = (i % 2 == 0) ? 0.0f : rw;
        cam->vpY = (i < 2) ? 0.0f : rh;
        cam->vpW = (i % 2 == 0) ? 640.0f * (1.0f - t) + sw : sw;
        cam->vpH = (i < 2) ? 480.0f * (1.0f - t) + sh : sh;
        Hu3DCameraPerspectiveSet(cam->bit, cam->fov, cam->near, cam->far, 1.2f * 0.75 * aw / ah);
        Hu3DCameraViewportSet(cam->bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, cam->vpNear, cam->vpFar);
        sx = 640.0f * t / 2;
        sy = 480.0f * t / 2;
        ex = 640 - sx;
        ey = 480 - sy;
        Hu3DCameraScissorSet(cam->bit, (i % 2 == 0) ? 1 : ex + 1, (i < 2) ? 1 : ey + 1, (i % 2 == 0) ? ex - 2 : sx - 2, (i < 2) ? ey - 2 : sy - 2);
    }
    lbl_1_bss_1B4 = 0;
    lbl_1_bss_1B0++;
    HuPrcVSleep();
}

void fn_1_186C(void)
{
    HuPrcChildCreate(fn_1_1448, 15, 0x2000, 0, lbl_1_bss_170);
}

s32 fn_1_18AC(void)
{
    return lbl_1_bss_1B4;
}
