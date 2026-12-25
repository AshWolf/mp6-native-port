#include "REL/m704dll.h"

float lbl_1_data_1A0[2] = { 980.665f, 0.0f };
float lbl_1_bss_70[2];

/* Math and sound helpers shared by the m717 classes. */

float fn_1_2940(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

float fn_1_29A4(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_2A20(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_2AA4(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

float fn_1_2B08(float pos, float *speed)
{
    float old = *speed;

    *speed = *speed - lbl_1_bss_70[0];
    old = 0.5f * (old + *speed);
    return pos + old;
}

static inline float M724_Lerp(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

HuVecF fn_1_2B5C(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_Lerp(start.x, end.x, time, maxTime);
    out.y = M724_Lerp(start.y, end.y, time, maxTime);
    out.z = M724_Lerp(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_LerpIn(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_2D78(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_LerpIn(start.x, end.x, time, maxTime);
    out.y = M724_LerpIn(start.y, end.y, time, maxTime);
    out.z = M724_LerpIn(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_LerpOut(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_2FDC(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_LerpOut(start.x, end.x, time, maxTime);
    out.y = M724_LerpOut(start.y, end.y, time, maxTime);
    out.z = M724_LerpOut(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_Bezier(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

HuVecF fn_1_3258(HuVecF start, HuVecF mid, HuVecF end, float t)
{
    HuVecF out;

    out.x = M724_Bezier(start.x, mid.x, end.x, t);
    out.y = M724_Bezier(start.y, mid.y, end.y, t);
    out.z = M724_Bezier(start.z, mid.z, end.z, t);
    return out;
}

void fn_1_34CC(HuVecF *in, HuVecF *out)
{
    float len = sqrtf(in->x * in->x + in->z * in->z);
    float scale;

    if (0.0f == len) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        out->x = in->x * scale;
        out->y = 0.0f;
        out->z = in->z * scale;
    }
}

void fn_1_367C(float *angle)
{
    do {
        if (*angle < 0.0f) {
            *angle += 360.0f;
        }
        else if (*angle >= 360.0f) {
            *angle -= 360.0f;
        }
    } while (*angle < 0.0f || *angle >= 360.0f);
}

void fn_1_371C(HuVecF *angle)
{
    do {
        if (angle->x < 0.0f) {
            angle->x += 360.0f;
        }
        else if (angle->x >= 360.0f) {
            angle->x -= 360.0f;
        }
    } while (angle->x < 0.0f || angle->x >= 360.0f);
    do {
        if (angle->y < 0.0f) {
            angle->y += 360.0f;
        }
        else if (angle->y >= 360.0f) {
            angle->y -= 360.0f;
        }
    } while (angle->y < 0.0f || angle->y >= 360.0f);
    do {
        if (angle->z < 0.0f) {
            angle->z += 360.0f;
        }
        else if (angle->z >= 360.0f) {
            angle->z -= 360.0f;
        }
    } while (angle->z < 0.0f || angle->z >= 360.0f);
}

float fn_1_38F4(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static inline float M724_Len2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

void fn_1_3A28(float *x, float *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3BD0(s32 *x, s32 *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3E20(float *x, float *z, float max, float speed)
{
    float fx;
    float fz;
    float len;
    float clamp;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);
    clamp = len;
    if (0.0f != clamp) {
        if (clamp > max) {
            clamp = max;
        }
        speed *= clamp / max;
        *x = speed * (*x / len);
        *z = speed * (*z / len);
    }
}

/* Moves pos sideways to where it shows on screen for the camera (cameraBit). */
/* Moves pos sideways to where it shows on screen for the camera (cameraBit). */
void fn_1_3FFC(HuVecF *pos, s32 cameraBit)
{
    Mtx mtx;
    HuVecF out = { 0.0f, 0.0f, 0.0f };
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float scale;
    float len;
    float mag;

    out.x = pos->x;
    out.z = pos->z;
    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&camTarget, &camPos, &dir);
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    mag = PSVECMag(&dir);
    camTarget.x = camPos.x - mag * side.x;
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &out, &out);
    pos->x = out.x;
    pos->y = out.y;
    pos->z = out.z;
}

void fn_1_4294(s16 mdl, float r, float g, float b)
{
    HU3D_MODEL *model = &Hu3DData[mdl];
    HSF_DATA *hsf = model->hsf;
    HSF_MATERIAL *mat = hsf->material;
    s16 i;

    for (i = 0; i < hsf->materialNum; i++, mat++) {
        mat->color[0] = 255.0f * r;
        mat->color[1] = 255.0f * g;
        mat->color[2] = 255.0f * b;
    }
}

/* Sets the material color of the named object of a model. */
void fn_1_4360(s16 mdl, char *objName, float r, float g, float b)
{
    HU3D_MODEL *model = &Hu3DData[mdl];
    HSF_DATA *hsf = model->hsf;
    HSF_MATERIAL *mat;
    HSF_OBJECT *cur;
    s16 i;
    HSF_OBJECT *obj;
    HSF_FACE *face;
    char name[256];

    strcpy(name, MakeObjectName((s8 *)objName));
    obj = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
        cur = obj;
        if (strcmp(name, cur->name) == 0) {
            face = cur->mesh.face->data;
            mat = &cur->mesh.material[face->mat & 0xFFF];
            mat->color[0] = 255.0f * r;
            mat->color[1] = 255.0f * g;
            mat->color[2] = 255.0f * b;
            break;
        }
    }
}

/* Plays a sound at a set volume, panned like fn_1_303C. */
void fn_1_4498(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Sets the colour of every material of a model (r, g, b from 0 to 1). */

/* operator new */
void *fn_1_476C(u32 size)
{
    void *p = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

/* operator new[] */
void *fn_1_479C(u32 size)
{
    void *p = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

/* operator delete */
void fn_1_47CC(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_47F4(void *p)
{
    HuMemDirectFree(p);
}

/* Static initializer: gravity per frame squared. */
void fn_1_481C(void)
{
    lbl_1_bss_70[0] = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_1A0[0]);
}

