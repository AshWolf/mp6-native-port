#include "REL/nomath.h"
#include "REL/m789Dll.h"

OM_CAMERA_VIEW lbl_1_data_838[5] = {
    { { 0.0f, 150.0f, 150.0f }, { -30.0f, 0.0f, 0.0f }, 1100.0f },
    { { 0.0f, 150.0f, 150.0f }, { -30.0f, 0.0f, 0.0f }, 1100.0f },
    { { 0.0f, 150.0f, 150.0f }, { -30.0f, 0.0f, 0.0f }, 1100.0f },
    { { 0.0f, 150.0f, 150.0f }, { -30.0f, 0.0f, 0.0f }, 1100.0f },
    { { 0.0f, 150.0f, 150.0f }, { -30.0f, 0.0f, 0.0f }, 1100.0f },
};

M789_CAMERA_POS lbl_1_data_8C4[5] = {
    { { 0.0f, 200.0f, 1050.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 150.0f, 150.0f } },
    { { 0.0f, 600.0f, 1000.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 420.0f, 690.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 50.0f, 0.0f } },
    { { 0.0f, 250.0f, 600.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 100.0f, 0.0f } },
    { { 0.0f, 200.0f, 630.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 120.0f, 0.0f } },
};

void fn_1_446C(s32 no)
{
    HuVecF dir;
    float mag;
    s32 i;
    M789_CAMERA_WORK *work;

    work = lbl_1_bss_258->data;
    for (i = 0; i < 1; i++) {
        PSVECSubtract(&lbl_1_data_8C4[no].target, &lbl_1_data_8C4[no].pos, &dir);
        mag = PSVECMag(&dir);
        lbl_1_data_838[no].zoom = mag;
        lbl_1_data_838[no].center = lbl_1_data_8C4[no].target;
        lbl_1_data_838[no].rot.y = lbl_1_data_838[no].rot.z = 0.0f;
        lbl_1_data_838[no].rot.x = acos(dir.z / mag) * 57.29578f - 180.0;
        work->cam[i].zoom = CZoomM[i] = lbl_1_data_838[no].zoom;
        work->cam[i].center = CenterM[i] = lbl_1_data_838[no].center;
        work->cam[i].rot = CRotM[i] = lbl_1_data_838[no].rot;
    }
}

void fn_1_46CC(s32 no, s16 moveType, s16 time)
{
    HuVecF dir;
    float mag;

    PSVECSubtract(&lbl_1_data_8C4[no].target, &lbl_1_data_8C4[no].pos, &dir);
    mag = PSVECMag(&dir);
    lbl_1_data_838[no].zoom = mag;
    lbl_1_data_838[no].center = lbl_1_data_8C4[no].target;
    lbl_1_data_838[no].rot.y = lbl_1_data_838[no].rot.z = 0.0f;
    lbl_1_data_838[no].rot.x = acos(dir.z / mag) * 57.29578f - 180.0;
    omCameraViewMoveMulti(HU3D_CAM0, &lbl_1_data_838[no], time, moveType);
}

void fn_1_4828(void)
{
    M789_CAMERA *cam;
    M789_CAMERA_WORK *work;
    s32 i;

    lbl_1_bss_258 = omAddObjEx(lbl_1_bss_54, OM_OUTVIEW_PRIO, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_258->work[0] = 1;
    lbl_1_bss_258->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M789_CAMERA_WORK), HU_MEMNUM_OVL);
    work = lbl_1_bss_258->data;
    work->cam = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M789_CAMERA), HU_MEMNUM_OVL);
    work->unk4 = work->unk6 = 0;
    work->cam[0].bit = HU3D_CAM0;
    for (i = 0; i < 1; i++) {
        cam = &work->cam[i];
        cam->fov = 40.0f;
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
}
