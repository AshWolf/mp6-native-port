#include "REL/m783DLL.h"

/* ---- sphere.cpp ---- */

/* Do two spheres overlap? */
BOOL fn_1_26360(M783_SPHERE *a, M783_SPHERE *b)
{
    HuVecF d;
    float r;
    PSVECSubtract(&a->pos, &b->pos, &d);
    r = a->radius + b->radius;
    return PSVECMag(&d) < r;
}

/* Pushes two overlapping spheres apart: a moves by ratio of the overlap times push, b by the rest. */
BOOL fn_1_26408(M783_SPHERE *a, M783_SPHERE *b, float ratio, float push)
{
    float r = a->radius + b->radius;
    HuVecF d;
    HuVecF ofs;
    float dist;
    float wa;
    float wb;
    PSVECSubtract(&b->pos, &a->pos, &d);
    dist = PSVECMag(&d);
    if (dist >= r) {
        return FALSE;
    }
    wa = ratio;
    wb = 1.0f - ratio;
    if (dist < 0.0000001f) {
        d.x = 1.0f;
        d.y = 0.0f;
        d.z = 0.0f;
        dist = 1.0f;
    }
    PSVECScale(&d, &d, push * (r - dist) / dist);
    PSVECScale(&d, &ofs, -wa);
    PSVECAdd(&ofs, &a->pos, &a->pos);
    PSVECScale(&d, &ofs, wb);
    PSVECAdd(&ofs, &b->pos, &b->pos);
    return TRUE;
}

/* Time t (0 at a0/b0, 1 at a1/b1) at which two moving spheres first touch. */
BOOL fn_1_265D8(float *t, HuVecF *a0, M783_SPHERE *a1, HuVecF *b0, M783_SPHERE *b1)
{
    HuVecF va;
    HuVecF vb;
    HuVecF dv;
    HuVecF d;
    float aa;
    float bb;
    float rr;
    float cc;
    float disc;
    float s;
    float r;
    PSVECSubtract(&a1->pos, a0, &va);
    PSVECSubtract(&b1->pos, b0, &vb);
    PSVECSubtract(&va, &vb, &dv);
    aa = PSVECDotProduct(&dv, &dv);
    if (aa > -0.000001f && aa < 0.000001f) {
        return FALSE;
    }
    PSVECSubtract(a0, b0, &d);
    bb = PSVECDotProduct(&d, &dv);
    r = b1->radius + a1->radius;
    rr = r * r;
    cc = PSVECDotProduct(&d, &d);
    disc = bb * bb - aa * (cc - rr);
    if (disc > 0.0f) {
        s = sqrtf(disc);
    }
    else {
        s = disc;
    }
    *t = (-bb - s) / aa;
    return TRUE;
}
