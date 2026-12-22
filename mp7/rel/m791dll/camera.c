#include "REL/m791dll.h"

typedef struct M791_CAMPOS_s {
    HuVecF pos;
    HuVecF target;
} M791_CAMPOS;

M791_CAMPOS lbl_1_data_268[6] = {
    { { -346.82f, 670.835f, 20350.0f }, { -346.82f, 670.835f, -19457.0f } },
    { { -346.82f, 670.835f, 24350.0f }, { -346.82f, 670.835f, -19457.0f } },
    { { 346.82f, 670.835f, 24350.0f }, { 346.82f, 670.835f, -19457.0f } },
    { { -346.82f, 240.835f, 24350.0f }, { -346.82f, 240.835f, -19457.0f } },
    { { 346.82f, 240.835f, 24350.0f }, { 346.82f, 240.835f, -19457.0f } },
    { { 0.0f, 470.0f, 36179.6f }, { 0.0f, 470.0f, 7.52f } },
};

void fn_1_75B8(M791_CAMERA *work);
void fn_1_7A18(OMOBJ *obj);

void fn_1_73BC(void)
{
    M791_CAMERA *work;
    OMOBJ *obj;

    OSReport("CAMERAINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x105, 0, 0, 3, fn_1_7A18);
    lbl_1_bss_68 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M791_CAMERA), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M791_CAMERA));
    work->fov = 2.0f;
    work->pos.x = lbl_1_data_268[0].pos.x;
    work->pos.y = lbl_1_data_268[0].pos.y;
    work->pos.z = lbl_1_data_268[0].pos.z;
    work->up.x = 0.0f;
    work->up.y = 1.0f;
    work->up.z = 0.0f;
    work->target.x = lbl_1_data_268[0].target.x;
    work->target.y = lbl_1_data_268[0].target.y;
    work->target.z = lbl_1_data_268[0].target.z;
    work->func = fn_1_75B8;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, work->fov, 200.0f, 40000.0f, 1.2f);
    Hu3DCameraPosSetV(1, &work->pos, &work->up, &work->target);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.1f, 1.0f);
}

void fn_1_75B8(M791_CAMERA *work)
{
    if (WipeCheckEnd() == 0) {
        if (!work->time) {
            work->posSpeed.x = (lbl_1_data_268[5].pos.x - work->pos.x) / 60.0f;
            work->posSpeed.y = (lbl_1_data_268[5].pos.y - work->pos.y) / 60.0f;
            work->posSpeed.z = (lbl_1_data_268[5].pos.z - work->pos.z) / 60.0f;
            work->targetSpeed.x = (lbl_1_data_268[5].target.x - work->target.x) / 60.0f;
            work->targetSpeed.y = (lbl_1_data_268[5].target.y - work->target.y) / 60.0f;
            work->targetSpeed.z = (lbl_1_data_268[5].target.z - work->target.z) / 60.0f;
        }
        if (work->time > 300.0f && work->time <= 360.0f) {
            work->pos.x += work->posSpeed.x;
            work->pos.y += work->posSpeed.y;
            work->pos.z += work->posSpeed.z;
            work->target.x += work->targetSpeed.x;
            work->target.y += work->targetSpeed.y;
            work->target.z += work->targetSpeed.z;
        } else if (work->time > 360.0f) {
            work->func = NULL;
            work->time = 0.0f;
            MgSeqModeNext();
            return;
        }
        work->time += 1.0f;
    }
}

void fn_1_77E0(M791_CAMERA *work)
{
    if (!work->time) {
        work->posSpeed.x = (lbl_1_data_268[work->no].pos.x - work->pos.x) / 60.0f;
        work->posSpeed.y = (lbl_1_data_268[work->no].pos.y - work->pos.y) / 60.0f;
        work->posSpeed.z = (lbl_1_data_268[work->no].pos.z - work->pos.z) / 60.0f;
        work->targetSpeed.x = (lbl_1_data_268[work->no].target.x - work->target.x) / 60.0f;
        work->targetSpeed.y = (lbl_1_data_268[work->no].target.y - work->target.y) / 60.0f;
        work->targetSpeed.z = (lbl_1_data_268[work->no].target.z - work->target.z) / 60.0f;
    }
    if (work->time > 0.0f && work->time <= 60.0f) {
        work->pos.x += work->posSpeed.x;
        work->pos.y += work->posSpeed.y;
        work->pos.z += work->posSpeed.z;
        work->target.x += work->targetSpeed.x;
        work->target.y += work->targetSpeed.y;
        work->target.z += work->targetSpeed.z;
    } else if (work->time > 60.0f) {
        work->func = NULL;
        work->time = 0.0f;
        return;
    }
    work->time += 1.0f;
}

void fn_1_7A18(OMOBJ *obj)
{
    M791_CAMERA *work;
    M791_CAMERA_FUNC func;

    work = obj->data;
    if (work && work->func) {
        func = work->func;
        func(work);
    }
    Hu3DCameraPosSetV(1, &work->pos, &work->up, &work->target);
}

void fn_1_7A90(OMOBJ *obj)
{
    M791_CAMERA *work;

    work = obj->data;
    if (HuPadBtn[0] & PAD_BUTTON_UP) {
        work->pos.y += 10.0f;
        work->target.y += 10.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_DOWN) {
        work->pos.y -= 10.0f;
        work->target.y -= 10.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        work->pos.x += 10.0f;
        work->target.x += 10.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_LEFT) {
        work->pos.x -= 10.0f;
        work->target.x -= 10.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_X) {
        work->pos.z += 100.0f;
        work->target.z += 100.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_Y) {
        work->pos.z -= 100.0f;
        work->target.z -= 100.0f;
    }
    Hu3DCameraPosSetV(1, &work->pos, &work->up, &work->target);
}
