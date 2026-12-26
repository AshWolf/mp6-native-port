#include "REL/m708DLL.h"
#include "REL/m708DLL_vec.h"

/* sub2.cpp: 2D sprites drawn in one sprite-group function, sorted by priority, with a global fade. */

M708_EASE lbl_1_bss_AC0;
M708_DTORLINK lbl_1_bss_AD4;
M708_VECTOR lbl_1_bss_AE0; /* vector<M708_SPR2D *> */
M708_SPRMAN *lbl_1_bss_AEC;
s32 lbl_1_bss_AF0;
s8 lbl_1_bss_AF4;

const GXColor lbl_1_rodata_C94 = { 0xFF, 0xFF, 0xFF, 0xFF };
const GXVtxDescList lbl_1_rodata_CA8[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_CC0[3] = {
    { GX_VA_POS, GX_POS_XY, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
const GXColor lbl_1_rodata_CF0 = { 0, 0, 0, 0 };

M708_PTMF lbl_1_data_14E8 = { 0, -1, fn_1_249B8 };
M708_PTMF lbl_1_data_14F4 = { 0, -1, fn_1_24B34 };
void *lbl_1_data_1500[4] = { NULL, NULL, fn_1_23E04, fn_1_23EA4 };

#define M708_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)

#define M708_SWAP(a, b)   \
    do {                  \
        void *t_ = *(a);  \
        *(a) = *(b);      \
        *(b) = t_;        \
    } while (0)

static inline M708_SPR2D **M708_SprBegin(void)
{
    return (M708_SPR2D **)lbl_1_bss_AE0.data;
}

static inline M708_SPR2D **M708_SprEnd(void)
{
    return (M708_SPR2D **)lbl_1_bss_AE0.data + lbl_1_bss_AE0.size;
}

static inline void M708_SprManInit(M708_SPRMAN *man)
{
    lbl_1_bss_AEC = man;
    fn_1_1619C(&man->listener, 0x3EB);
    man->listener.vtbl = lbl_1_data_1500;
    man->grp = HuSprGrpCreate(1);
    HuSprGrpMemberSet(man->grp, 0, HuSprFuncCreate((HUSPR_FUNC)fn_1_23FBC, 99));
    fn_1_ACD0();
    lbl_1_bss_AE0.size = 0;
    fn_1_248F4(0.0f, 0.0f);
}

M708_SPRMAN *fn_1_23D58(M708_SPRMAN *man)
{
    M708_SprManInit(man);
    return man;
}

M708_SPRMAN *fn_1_23E04(M708_SPRMAN *man, s16 del)
{
    if (man) {
        M708_VECTOR *vec;
        man->listener.vtbl = lbl_1_data_1500;
        vec = &lbl_1_bss_AE0;
        fn_1_24F74(vec);
        HuSprGrpKill(man->grp);
        fn_1_AD50();
        fn_1_16278(&man->listener, 0);
        if (man) {
            lbl_1_bss_AEC = NULL;
        }
        if (del > 0) {
            fn_1_C444(man);
        }
    }
    return man;
}

/* Fades: the global one and each sprite's. */
void fn_1_23EA4(M708_SPRMAN *man)
{
    M708_SPR2D **it;
    M708_SPR2D **end;
    M708_PTMF func;

    fn_1_DBC(&lbl_1_bss_AC0);
    func = lbl_1_data_14E8;
    end = M708_SprEnd();
    for (it = M708_SprBegin(); it != end; it++) {
        M708_CALLPTMF1(func, *it);
    }
}

/* The sprite group's function: sorts the sprites by priority and draws them. */
void fn_1_23FBC(HUSPRITE *sp)
{
    float cur = lbl_1_bss_AC0.cur;
    float *pc = &cur;

    if (*pc > 0.0f && lbl_1_bss_AE0.size != 0) {
        M708_SPR2D **it;
        M708_SPR2D **end;
        M708_PTMF func;
        fn_1_251F0(M708_SprBegin(), M708_SprEnd(), fn_1_249E4);
        fn_1_24A04();
        func = lbl_1_data_14F4;
        end = M708_SprEnd();
        for (it = M708_SprBegin(); it != end; it++) {
            M708_CALLPTMF1(func, *it);
        }
    }
}

/* A sprite of the image dataNum, at priority prio. */
M708_SPR2D *fn_1_24168(M708_SPR2D *spr, u32 dataNum, s32 prio)
{
    spr->prio = prio;
    spr->sx = 1.0f;
    spr->sy = 1.0f;
    spr->color = lbl_1_rodata_C94;
    fn_1_D44(&spr->fade, 1.0f, 0);
    fn_1_24428(spr);
    fn_1_246A8(spr, dataNum, 1);
    return spr;
}

/* A plain w by h rectangle of color. */
M708_SPR2D *fn_1_2421C(M708_SPR2D *spr, GXColor *color, float w, float h, s32 prio)
{
    spr->dataNum = -1;
    spr->prio = prio;
    spr->bmpNum = 0;
    spr->bmpNo = 0;
    spr->u0 = 0.0f;
    spr->u1 = 1.0f;
    spr->v0 = 0.0f;
    spr->v1 = 1.0f;
    spr->w = w;
    spr->h = h;
    spr->sx = 1.0f;
    spr->sy = 1.0f;
    spr->color.r = color->r;
    spr->color.g = color->g;
    spr->color.b = color->b;
    spr->color.a = color->a;
    fn_1_D44(&spr->fade, 1.0f, 0);
    fn_1_24428(spr);
    return spr;
}

/* Copy constructor. */
M708_SPR2D *fn_1_24330(M708_SPR2D *spr, M708_SPR2D *src)
{
    spr->dataNum = src->dataNum;
    spr->prio = src->prio;
    spr->bmpNum = src->bmpNum;
    spr->bmpNo = src->bmpNo;
    spr->u0 = src->u0;
    spr->u1 = src->u1;
    spr->v0 = src->v0;
    spr->v1 = src->v1;
    spr->w = src->w;
    spr->h = src->h;
    spr->x = src->x;
    spr->y = src->y;
    spr->sx = src->sx;
    spr->sy = src->sy;
    spr->color.r = src->color.r;
    spr->color.g = src->color.g;
    spr->color.b = src->color.b;
    spr->color.a = src->color.a;
    spr->fade.max = src->fade.max;
    spr->fade.count = src->fade.count;
    spr->fade.cur = src->fade.cur;
    spr->fade.from = src->fade.from;
    spr->fade.to = src->fade.to;
    fn_1_24428(spr);
    return spr;
}

/* Adds the sprite to the manager's list, making the manager on first use. */
void fn_1_24428(M708_SPR2D *spr)
{
    if (lbl_1_bss_AEC == NULL) {
        M708_SPRMAN *man = fn_1_C344(sizeof(M708_SPRMAN));
        if (man) {
            M708_SprManInit(man);
        }
    }
    M708_VectorInsert(&lbl_1_bss_AE0, (void **)M708_SprEnd(), 1, &spr, sizeof(void *), 0x1FFFFFFF);
}

M708_SPR2D *fn_1_24544(M708_SPR2D *spr, s16 del)
{
    if (spr) {
        M708_SPR2D **end = M708_SprEnd();
        M708_SPR2D **last = M708_SprEnd();
        M708_SPR2D **it = M708_SprBegin();
        M708_SPR2D **newEnd;
        while (it != last && *it != spr) {
            it++;
        }
        if (it == last) {
            newEnd = it;
        }
        else {
            newEnd = fn_1_25178(it + 1, last, it, &spr);
        }
        fn_1_259C4(&lbl_1_bss_AE0, newEnd, end);
        if (del > 0) {
            fn_1_C444(spr);
        }
    }
    return spr;
}

float fn_1_24678(M708_SPR2D *spr)
{
    return spr->w * spr->sx;
}

float fn_1_24688(M708_SPR2D *spr)
{
    return spr->h * spr->sy;
}

float fn_1_24698(M708_SPR2D *spr)
{
    return spr->fade.cur;
}

s32 fn_1_246A0(M708_SPR2D *spr)
{
    return spr->bmpNum;
}

/* Sets the image; with setSize the sprite takes the first bitmap's size. */
void fn_1_246A8(M708_SPR2D *spr, u32 dataNum, u8 setSize)
{
    spr->dataNum = dataNum;
    spr->bmpNum = fn_1_AEDC(dataNum)->bmpNum;
    spr->bmpNo = 0;
    spr->u0 = 0.0f;
    spr->u1 = 1.0f;
    spr->v0 = 0.0f;
    spr->v1 = 1.0f;
    if (setSize) {
        spr->w = fn_1_AEDC(dataNum)->bmp->sizeX;
        spr->h = fn_1_AEDC(dataNum)->bmp->sizeY;
    }
}

void fn_1_247B8(M708_SPR2D *spr, s32 bmpNo)
{
    spr->bmpNo = bmpNo;
}

void fn_1_247C0(M708_SPR2D *spr, float u0, float u1, float v0, float v1)
{
    spr->u0 = u0;
    spr->u1 = u1;
    spr->v0 = v0;
    spr->v1 = v1;
}

void fn_1_247D4(M708_SPR2D *spr, GXColor *color)
{
    spr->color.r = color->r;
    spr->color.g = color->g;
    spr->color.b = color->b;
    spr->color.a = color->a;
}

void fn_1_247F8(M708_SPR2D *spr, u8 r, u8 g, u8 b, u8 a)
{
    spr->color.r = r;
    spr->color.g = g;
    spr->color.b = b;
    spr->color.a = a;
}

void fn_1_2480C(M708_SPR2D *spr, float x, float y)
{
    spr->x = x;
    spr->y = y;
}

void fn_1_24818(M708_SPR2D *spr, float w, float h)
{
    spr->w = w;
    spr->h = h;
}

void fn_1_24824(M708_SPR2D *spr, float scale)
{
    spr->sx = scale;
    spr->sy = scale;
}

void fn_1_24830(M708_SPR2D *spr, float sx, float sy)
{
    spr->sx = sx;
    spr->sy = sy;
}

static inline float M708_Clamp01(float v)
{
    float c;
    if (v < 0.0f) {
        c = 0.0f;
    }
    else if (v > 1.0f) {
        c = 1.0f;
    }
    else {
        c = v;
    }
    return c;
}

/* Fades the sprite to alpha (0 to 1) over sec seconds. */
void fn_1_2483C(M708_SPR2D *spr, float alpha, float sec)
{
    float a;
    if (alpha < 0.0f) {
        a = 0.0f;
    }
    else if (alpha > 1.0f) {
        a = 1.0f;
    }
    else {
        a = alpha;
    }
    fn_1_D44(&spr->fade, a, fn_1_ECC(sec));
}

/* Fades every sprite to alpha over sec seconds. */
void fn_1_248F4(float alpha, float sec)
{
    float a;
    if (alpha < 0.0f) {
        a = 0.0f;
    }
    else if (alpha > 1.0f) {
        a = 1.0f;
    }
    else {
        a = alpha;
    }
    fn_1_D44(&lbl_1_bss_AC0, a, fn_1_ECC(sec));
}

float fn_1_249A8(void)
{
    return lbl_1_bss_AC0.cur;
}

void fn_1_249B8(M708_SPR2D *spr)
{
    fn_1_DBC(&spr->fade);
}

BOOL fn_1_249E4(M708_SPR2D *a, M708_SPR2D *b)
{
    return a->prio > b->prio;
}

/* The GX state for the sprites: screen space, texture times color. */
void fn_1_24A04(void)
{
    Mtx m;
    MtxPtr pm;

    PSMTXIdentity(m);
    pm = m;
    GXLoadPosMtxImm(pm, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_CA8);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_CC0);
}

void fn_1_24B34(M708_SPR2D *spr)
{
    GXColor color;
    float gfade;
    float fade;
    float hw;
    float hh;
    float x0;
    float x1;
    float y0;
    float y1;

    if (spr->sx == 0.0f || spr->sy == 0.0f) {
        return;
    }
    {
        float cur = spr->fade.cur;
        if (cur <= 0.0 || spr->color.a == 0) {
            return;
        }
    }
    color = lbl_1_rodata_CF0;
    color.r = spr->color.r;
    color.g = spr->color.g;
    color.b = spr->color.b;
    gfade = lbl_1_bss_AC0.cur;
    fade = spr->fade.cur;
    color.a = spr->color.a * fade * gfade;
    GXSetTevColor(GX_TEVREG0, color);
    if (spr->bmpNum > 0) {
        fn_1_AFB8(spr->dataNum, spr->bmpNo, 0, 0, 0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    }
    else {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    }
    hw = 0.5 * (spr->w * spr->sx);
    hh = 0.5 * (spr->h * spr->sy);
    x0 = spr->x - hw;
    x1 = spr->x + hw;
    y0 = spr->y - hh;
    y1 = spr->y + hh;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(x0, y0);
    GXTexCoord2f32(spr->u0, spr->v0);
    GXPosition2f32(x1, y0);
    GXTexCoord2f32(spr->u1, spr->v0);
    GXPosition2f32(x1, y1);
    GXTexCoord2f32(spr->u1, spr->v1);
    GXPosition2f32(x0, y1);
    GXTexCoord2f32(spr->u0, spr->v1);
}

void *fn_1_24F18(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_AEC = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

/* Deletes every sprite in vec. */
void fn_1_24F74(M708_VECTOR *vec)
{
    M708_SPR2D **it = (M708_SPR2D **)vec->data;
    M708_SPR2D **stop = (M708_SPR2D **)vec->data + vec->size;

    while (it != stop) {
        M708_SPR2D *spr = *it++;
        if (spr) {
            M708_SPR2D **end = M708_SprEnd();
            M708_SPR2D **last = M708_SprEnd();
            M708_SPR2D **f = M708_SprBegin();
            M708_SPR2D **newEnd;
            while (f != last && *f != spr) {
                f++;
            }
            if (f == last) {
                newEnd = f;
            }
            else {
                newEnd = fn_1_25178(f + 1, last, f, &spr);
            }
            if (newEnd != end) {
                M708_SPR2D **realEnd = M708_SprEnd();
                if (realEnd - end) {
                    fn_1_251AC(end, realEnd, newEnd);
                }
                lbl_1_bss_AE0.size -= end - newEnd;
            }
            fn_1_C444(spr);
        }
    }
    vec->size = 0;
}

/* remove_copy(first, last, out, *value) */
M708_SPR2D **fn_1_25178(M708_SPR2D **first, M708_SPR2D **last, M708_SPR2D **out, M708_SPR2D **value)
{
    for (; first != last; first++) {
        if (*first != *value) {
            *out++ = *first;
        }
    }
    return out;
}

/* copy(first, last, out) */
M708_SPR2D **fn_1_251AC(M708_SPR2D **first, M708_SPR2D **last, M708_SPR2D **out)
{
    while (first < last) {
        *out++ = *first++;
    }
    return out;
}

/* std::sort: quicksort with a jittered median of three, selection sort below 21. */
void fn_1_251F0(M708_SPR2D **first, M708_SPR2D **last, M708_SPRLESS less)
{
    M708_SPR2D **a;
    M708_SPR2D **b;
    M708_SPR2D **pivot;
    M708_SPR2D **i;
    M708_SPR2D **j;
    s32 n;

    while (TRUE) {
        n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_256F0(first, last, less);
            return;
        }
        if (!lbl_1_bss_AF4) {
            lbl_1_bss_AF0 = -4;
            lbl_1_bss_AF4 = 1;
        }
        a = first + (n / 4 + lbl_1_bss_AF0 % 5);
        if (++lbl_1_bss_AF0 >= 5) {
            lbl_1_bss_AF0 = -4;
        }
        b = first + ((n * 3) / 4 + lbl_1_bss_AF0 % 5);
        if (++lbl_1_bss_AF0 >= 5) {
            lbl_1_bss_AF0 = -4;
        }
        pivot = last - 1;
        fn_1_255D0(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(*i, *pivot)) {
            i++;
        }
        while (--j != i && !less(*j, *pivot)) { }
        if (i < j) {
            M708_SWAP(i, j);
            i++;
            while (TRUE) {
                while (less(*i, *pivot)) {
                    i++;
                }
                do {
                    j--;
                } while (!less(*j, *pivot));
                if (i >= j) {
                    break;
                }
                M708_SWAP(i, j);
                i++;
            }
        }
        if (i == first) {
            M708_SWAP(i, pivot);
            i++;
            j = last;
            if (!less(*first, *--j)) {
                while (i != last && !less(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    M708_SWAP(i, j);
                }
            }
            if (i < j) {
                while (TRUE) {
                    while (!less(*first, *i)) {
                        i++;
                    }
                    do {
                        j--;
                    } while (less(*first, *j));
                    if (i >= j) {
                        break;
                    }
                    M708_SWAP(i, j);
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_251F0(first, i, less);
            first = i;
        }
        else {
            fn_1_251F0(i, last, less);
            last = i;
        }
    }
}

void fn_1_255D0(M708_SPR2D **a, M708_SPR2D **b, M708_SPR2D **c, M708_SPRLESS less)
{
    BOOL ca = !less(*c, *a);
    BOOL bc = !less(*b, *c);

    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        M708_SWAP(a, b);
        return;
    }
    if (less(*b, *a)) {
        M708_SWAP(a, b);
    }
    if (ca) {
        M708_SWAP(b, c);
    }
    else {
        M708_SWAP(a, c);
    }
}

void fn_1_256F0(M708_SPR2D **first, M708_SPR2D **last, M708_SPRLESS less)
{
    M708_SPR2D **it;
    M708_SPR2D **min;

    if (first == last) {
        return;
    }
    for (; first < last - 1; first++) {
        it = first;
        min = it;
        if (it != last) {
            for (it++; it != last; it++) {
                if (less(*it, *min)) {
                    min = it;
                }
            }
        }
        if (min != first) {
            M708_SWAP(min, first);
        }
    }
}

void fn_1_257AC(void)
{
    float unused = lbl_1_bss_AC0.cur;
    M708_VECTOR *vec;

    lbl_1_bss_AC0.max = 0;
    lbl_1_bss_AC0.count = 0;
    lbl_1_bss_AC0.cur = 0.0f;
    lbl_1_bss_AC0.from = 0.0f;
    lbl_1_bss_AC0.to = 0.0f;
    vec = &lbl_1_bss_AE0;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_C174(&lbl_1_bss_AE0, (void (*)(void *, s32))fn_1_258A4, &lbl_1_bss_AD4);
}

static inline void *M708_VecData2(M708_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

M708_VECTOR *fn_1_258A4(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M708_VecData2(vec)) {
            fn_1_C444(M708_VecData2(vec));
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_25938(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M708_VecData2(vec)) {
            fn_1_C444(M708_VecData2(vec));
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* erase(first, last) */
M708_SPR2D **fn_1_259C4(M708_VECTOR *vec, M708_SPR2D **first, M708_SPR2D **last)
{
    M708_SPR2D **end;
    M708_SPR2D **dst;
    M708_SPR2D **src;

    if (first == last) {
        return first;
    }
    end = (M708_SPR2D **)vec->data + vec->size;
    if (end - last) {
        dst = first;
        src = last;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size -= last - first;
    return first;
}

