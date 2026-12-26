#include "REL/m708DLL.h"
#include "REL/m708DLL_vec.h"


/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M708_PANINFO lbl_1_data_390[16] = { { 48, 80, 1.2f } };
M708_VOLINFO lbl_1_data_450 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M708_CameraGet(u16 mask)
{
    s32 i;
    HU3D_CAMERA *cam = Hu3DCamera;
    for (i = 0; i < 16; i++, cam++) {
        if (mask & (1 << i)) {
            return cam;
        }
    }
    return Hu3DCamera;
}

static inline M708_PANINFO *M708_PanInfoGet(u16 mask)
{
    s32 i;
    M708_PANINFO *info = lbl_1_data_390;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_390;
}

static inline s32 M708_VolumeCalc(float dist)
{
    M708_VOLINFO *vol = &lbl_1_data_450;
    float t;
    if (dist < vol->distNear) {
        dist = vol->distNear;
    }
    if (dist > vol->distFar) {
        dist = vol->distFar;
    }
    t = 1.0 - (dist - vol->distNear) / (vol->distFar - vol->distNear);
    t *= t;
    return vol->volMin + t * (vol->volMax - vol->volMin);
}

static inline void M708_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M708_PANINFO *info = lbl_1_data_390;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M708_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M708_PANINFO *info)
{
    Mtx lookAt;
    HuVecF local;
    float t;
    float z;

    C_MTXLookAt(lookAt, &cam->pos, &cam->up, &cam->target);
    PSMTXMultVec(lookAt, pos, &local);
    t = tan(0.017453292f * (cam->fov * 0.5f));
    z = local.z;
    t = t * fabs(z);
    out->x = local.x / (t * info->aspect);
    out->y = local.y / t;
    out->z = -local.z;
    PSVECSubtract(pos, &cam->pos, &local);
    return PSVECMag(&local);
}

static inline s16 M708_PanCalc(HuVecF *screen, M708_PANINFO *info)
{
    s32 mid = (info->panMax + info->panMin) / 2;
    s32 half = (info->panMax - info->panMin) / 2;
    s32 pan = mid + half * screen->x;
    if (pan < info->panMin) {
        pan = info->panMin;
    }
    else if (pan > info->panMax) {
        pan = info->panMax;
    }
    return pan;
}

static inline float M708_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M708_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M708_PanGet(u16 mask, HuVecF *pos)
{
    M708_PANINFO *info = M708_PanInfoGet(mask);
    HU3D_CAMERA *cam = M708_CameraGet(mask);
    HuVecF screen;
    M708_Project(pos, &screen, cam, info);
    return M708_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_6C70(u16 mask)
{
    return M708_CameraGet(mask);
}

M708_PANINFO *fn_1_6CD4(u16 mask)
{
    return M708_PanInfoGet(mask);
}

float fn_1_6D38(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M708_PANINFO *info)
{
    return M708_Project(pos, out, cam, info);
}

s32 fn_1_6E8C(float dist)
{
    return M708_VolumeCalc(dist);
}

s16 fn_1_6F80(HuVecF *screen, M708_PANINFO *info)
{
    return M708_PanCalc(screen, info);
}

s32 fn_1_7070(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_7098(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_70C0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M708_VOLINFO *vol = &lbl_1_data_450;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_70EC(void) { }

void fn_1_70F0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M708_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_7150(s32 layout)
{
    switch (layout) {
        case 0:
            M708_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M708_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M708_PanSet(1, 48, 64, 0.6f);
            M708_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M708_PanSet(5, 48, 64, 1.2f);
            M708_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M708_PanSet(1, 48, 56, 0.3f);
            M708_PanSet(2, 56, 64, 0.3f);
            M708_PanSet(4, 64, 72, 0.3f);
            M708_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_7578(u16 camMask, HuVecF *pos)
{
    return M708_VolumeCalc(M708_CameraDist(camMask, pos));
}

s16 fn_1_76FC(u16 mask, HuVecF *pos)
{
    return M708_PanGet(mask, pos);
}

void fn_1_7994(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M708_PANINFO *info = M708_PanInfoGet(mask);
    HU3D_CAMERA *cam = M708_CameraGet(mask);
    HuVecF screen;
    float dist = M708_Project(pos, &screen, cam, info);
    *vol = (s16)M708_VolumeCalc(dist);
    *pan = M708_PanCalc(&screen, info);
}

s32 fn_1_7D74(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M708_PanGet(mask, pos));
}

void fn_1_8034(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M708_PanGet(mask, pos), delay);
}

s32 fn_1_82FC(u16 mask, s32 seId, HuVecF *pos)
{
    M708_PANINFO *info = M708_PanInfoGet(mask);
    HU3D_CAMERA *cam = M708_CameraGet(mask);
    HuVecF screen;
    float dist = M708_Project(pos, &screen, cam, info);
    s32 vol = M708_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M708_PanCalc(&screen, info));
}

void fn_1_86F4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M708_PANINFO *info = M708_PanInfoGet(mask);
    HU3D_CAMERA *cam = M708_CameraGet(mask);
    HuVecF screen;
    float dist = M708_Project(pos, &screen, cam, info);
    s32 vol = M708_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M708_PanCalc(&screen, info), delay);
}

s16 fn_1_8AF4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M708_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_8DC4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M708_PanGet(mask, pos));
}

BOOL fn_1_9084(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M708_VolumeCalc(M708_CameraDist(mask, pos))) == 0;
}

void fn_1_9224(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M708_VolumeCalc(M708_CameraDist(mask, pos)));
}

void fn_1_93BC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M708_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M708_VolumeCalc(M708_CameraDist(mask, pos)));
}

BOOL fn_1_9808(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M708_TREE *lbl_1_bss_A8;


#define M708_TREE_PARENT(node) ((M708_TREENODE *)((node)->parentColor & ~1))
#define M708_TREE_RED(node) ((node)->parentColor & 1)
#define M708_TREE_END(tree) ((M708_TREENODE *)&(tree)->root)

static inline M708_TREE *M708_AnimCacheCreate(void)
{
    M708_TREE *tree = lbl_1_bss_A8;
    if (tree == NULL) {
        tree = fn_1_C344(sizeof(M708_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_A8 = tree;
            fn_1_B81C(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M708_TreeClear(M708_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_B3B0(tree, tree->root);
    }
}

static inline ANIMDATA *M708_AnimCacheGet(u32 dataNum)
{
    M708_TREE *tree = lbl_1_bss_A8;
    M708_TREENODE *it;
    ANIMDATA *anim;
    fn_1_B2A4(&it, tree, &dataNum);
    if (it != M708_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_B17C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

u16 lbl_1_bss_A0; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_460 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_464 = 2; /* overlap between viewports in pixels */
float lbl_1_data_468 = 1.2f; /* aspect ratio */
float lbl_1_data_46C[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */


static const s32 lbl_1_rodata_380 = 0;
static const s32 lbl_1_rodata_384 = 0;
static const s32 lbl_1_rodata_388 = 0;
static const s32 lbl_1_rodata_38C = 0;

static inline void M708_CameraFovSave(u16 mask)
{
    float fov;
    float near;
    float far;
    u16 bit = 1;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (mask & bit) {
            Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
            if (fov > 0.0f) {
                lbl_1_data_46C[i] = fov;
            }
        }
        bit <<= 1;
    }
}

static inline void M708_CameraAspectSet(u16 mask, float aspect)
{
    float fov;
    float near;
    float far;
    u16 bit = 1;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (mask & bit) {
            Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
            if (fov <= 0.0f) {
                fov = lbl_1_data_46C[i];
            }
            Hu3DCameraPerspectiveSet(bit, fov, near, far, aspect);
        }
        bit <<= 1;
    }
}

static inline void M708_CameraOff(u16 mask)
{
    M708_CameraFovSave(mask);
    Hu3DCameraViewportSet(mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, 0, 0, 0, 0);
    Hu3DCameraKill(mask);
}

static inline float M708_FitAspect(float *x0, float *x1, float y0, float y1)
{
    float h = y1 - y0;
    float w = *x1 - *x0;

    if (480.0f * h > 640.0f * w) {
        w = 480.0f * h / 640.0f - w;
        *x0 -= w * 0.5f;
        *x1 += w * 0.5f;
        return lbl_1_data_468;
    }
    return fn_1_A630(h, w);
}

static inline void M708_Clamp(float *a, float *b, float max, float min)
{
    float lo = *a;
    float hi = *b;
    float minv = min;
    float maxv = max - min;
    float under = lo < minv ? minv - lo : 0.0f;
    float over = hi > maxv ? hi - maxv : 0.0f;
    float shift = under > over ? under : over;
    float c;

    lo = (lo < minv ? minv : (lo > maxv ? maxv : lo)) - shift;
    c = hi < minv ? minv : (hi > maxv ? maxv : hi);
    hi = shift + c;
    *a = lo;
    *b = hi;
}


void fn_1_9840(u16 mask)
{
    M708_CameraOff(mask);
}


void fn_1_9964(u16 mask, float aspect)
{
    M708_CameraAspectSet(mask, aspect);
}


float fn_1_9A30(float *x0, float *x1, float y0, float y1)
{
    return M708_FitAspect(x0, x1, y0, y1);
}


void fn_1_9B44(float *a, float *b, float max, float min)
{
    M708_Clamp(a, b, max, min);
}


void fn_1_9CE0(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M708_CameraOff(mask);
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 > 640) {
        x1 = 640;
    }
    if (y1 > 480) {
        y1 = 480;
    }
    w = x1 - x0;
    h = y1 - y0;
    fx0 = x0;
    fx1 = x1;
    fy0 = y0;
    fy1 = y1;
    aspect = lbl_1_data_468;
    if (lbl_1_data_460 & mask) {
        M708_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M708_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_A0 & mask) {
        aspect = M708_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M708_CameraAspectSet(mask, aspect);
}


void fn_1_A464(s32 layout)
{
    fn_1_A734(2);
    switch (layout) {
        case 0:
            fn_1_A564(TRUE);
            fn_1_A620(2.057143f);
            fn_1_A5DC(1);
            fn_1_A5FC(2);
            break;
        case 1:
            fn_1_A564(TRUE);
            fn_1_A620(0.6333333f);
            fn_1_A5DC(1);
            fn_1_A5FC(2);
            break;
        case 2:
            fn_1_A564(TRUE);
            fn_1_A620(1.0857143f);
            fn_1_A5DC(1);
            fn_1_A5FC(14);
            break;
        case 3:
            fn_1_A564(FALSE);
            fn_1_A620(0.3f);
            fn_1_A5DC(1);
            fn_1_A5FC(14);
            break;
    }
}


void fn_1_A564(BOOL on)
{
    lbl_1_data_460 = on ? 0xFFFF : 0;
}


void fn_1_A5A0(BOOL on)
{
    lbl_1_bss_A0 = on ? 0xFFFF : 0;
}


void fn_1_A5DC(u16 mask)
{
    lbl_1_bss_A0 |= mask;
}


void fn_1_A5FC(u16 mask)
{
    lbl_1_bss_A0 &= ~mask;
}


void fn_1_A620(float aspect)
{
    lbl_1_data_468 = aspect;
}


float fn_1_A630(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}


void fn_1_A658(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_9CE0(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}


void fn_1_A734(s32 overlap)
{
    lbl_1_data_464 = overlap;
}


s32 fn_1_A744(void)
{
    return lbl_1_data_464;
}


void fn_1_A754(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_A8A4(&x, &y, 1, 0);
}


void fn_1_A798(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_A8A4(&x, &y, 0, 1);
}


void fn_1_A7DC(s32 x, s32 y)
{
    fn_1_A8A4(&x, &y, 1, 1);
}


void fn_1_A814(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_A8A4(xs, &y, nx, 0);
}


void fn_1_A85C(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_A8A4(&x, ys, 0, ny);
}


void fn_1_A8A4(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_464 / 2;
    s32 hi = lbl_1_data_464 - lo;
    u16 bit;
    s32 num;
    s32 i;
    s32 j;

    *px++ = 0;
    for (i = 0; i < nx; i++) {
        *px++ = xs[i] - lo;
        *px++ = xs[i] + hi;
    }
    *px = 640;
    *py++ = 0;
    for (i = 0; i < ny; i++) {
        *py++ = ys[i] - lo;
        *py++ = ys[i] + hi;
    }
    *py = 480;
    bit = 1;
    num = 0;
    for (j = 0; j < ny + 1; j++) {
        for (i = 0; i < nx + 1; i++) {
            fn_1_9CE0(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}




























M708_TREE *fn_1_AA70(void)
{
    return M708_AnimCacheCreate();
}

M708_TREE *fn_1_AAF0(M708_TREE *tree, s16 del)
{
    if (tree) {
        M708_TreeClear(tree);
        if (del > 0) {
            fn_1_C444(tree);
        }
    }
    return tree;
}

void fn_1_AB74(void)
{
    M708_TREE *tree = lbl_1_bss_A8;
    if (tree) {
        M708_TreeClear(tree);
        if (tree) {
            lbl_1_bss_A8 = NULL;
        }
        fn_1_C444(tree);
    }
}

ANIMDATA *fn_1_AC10(u32 dataNum)
{
    return M708_AnimCacheGet(dataNum);
}

M708_TREE *fn_1_ACD0(void)
{
    return M708_AnimCacheCreate();
}

void fn_1_AD50(void)
{
    M708_TREE *tree = lbl_1_bss_A8;
    if (tree) {
        M708_TreeClear(tree);
        if (tree) {
            lbl_1_bss_A8 = NULL;
        }
        fn_1_C444(tree);
    }
}

void fn_1_ADEC(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M708_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_AEDC(u32 dataNum)
{
    return M708_AnimCacheGet(dataNum);
}

void fn_1_AFB8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M708_AnimCacheGet(dataNum);
    s32 no;
    if (bmpNo < 0) {
        no = 0;
    }
    else if (bmpNo >= anim->bmpNum) {
        no = anim->bmpNum - 1;
    }
    else {
        no = bmpNo;
    }
    HuSprTexLoad(anim, no, texMapId, wrapS, wrapT, 1);
}

M708_TREE *fn_1_B100(M708_TREE *tree, s16 del)
{
    if (tree) {
        M708_TreeClear(tree);
        if (del > 0) {
            fn_1_C444(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M708_TREEPAIR *fn_1_B17C(M708_TREE *tree, u32 *key)
{
    M708_TREENODE *found = NULL;
    M708_TREENODE *parent = M708_TREE_END(tree);
    M708_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M708_TREEPAIR pair;

    while (node) {
        parent = node;
        if (*key < node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->key < *key) {
        pair.key = *key;
        pair.value = NULL;
        return (M708_TREEPAIR *)&fn_1_B85C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M708_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_B2A4(M708_TREENODE **result, M708_TREE *tree, u32 *key)
{
    M708_TREENODE *node = tree->root;
    M708_TREENODE *lower = M708_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M708_TREE_END(tree) || *key < lower->key) {
        *result = M708_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_BFF4(M708_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_B3B0(M708_TREE *tree, M708_TREENODE *node)
{
    if (node->left) {
        fn_1_B3B0(tree, node->left);
    }
    if (node->right) {
        fn_1_B3B0(tree, node->right);
    }
    fn_1_C020(fn_1_B818(tree), &node->key);
    fn_1_BFF8(fn_1_B810(tree), node, 1);
}

void *fn_1_B810(M708_TREE *tree)
{
    return &tree->root;
}

void *fn_1_B818(M708_TREE *tree)
{
    return tree;
}

M708_TREE *fn_1_B81C(M708_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M708_TREE_END(tree);
    return tree;
}

M708_TREENODE *fn_1_B85C(M708_TREE *tree, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair)
{
    M708_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M708_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_C344(sizeof(M708_TREENODE));
    if (node == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_B9C4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_B9C4(M708_TREENODE *x, M708_TREENODE *root)
{
    M708_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M708_TREE_RED(M708_TREE_PARENT(x))) {
        M708_TREENODE *parent = M708_TREE_PARENT(x);
        M708_TREENODE *grand = M708_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M708_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_BECC(x, &root);
                }
                M708_TREE_PARENT(x)->parentColor &= ~1;
                M708_TREE_PARENT(M708_TREE_PARENT(x))->parentColor |= 1;
                fn_1_BE04(M708_TREE_PARENT(M708_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M708_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_BE04(x, &root);
                }
                M708_TREE_PARENT(x)->parentColor &= ~1;
                M708_TREE_PARENT(M708_TREE_PARENT(x))->parentColor |= 1;
                fn_1_BECC(M708_TREE_PARENT(M708_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_BE04(M708_TREENODE *x, M708_TREENODE **root)
{
    M708_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M708_TREE_PARENT(x)->left) {
        M708_TREE_PARENT(x)->left = y;
    }
    else {
        M708_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_BECC(M708_TREENODE *x, M708_TREENODE **root)
{
    M708_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M708_TREE_PARENT(x)->left) {
        M708_TREE_PARENT(x)->left = y;
    }
    else {
        M708_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M708_TREE *fn_1_BF94(M708_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_A8 = NULL;
        if (del > 0) {
            fn_1_C444(tree);
        }
    }
    return tree;
}

void fn_1_BFF0(void *alloc) { }

void fn_1_BFF4(M708_TREE *tree) { }

void fn_1_BFF8(void *alloc, M708_TREENODE *node, s32 num)
{
    fn_1_C444(node);
}

void fn_1_C020(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

const s32 lbl_1_rodata_190 = 2 * 0x10000; /* heap size (game rodata 0x190, 0x10000) */
const s32 lbl_1_rodata_3A0 = 1; /* heap kind */

M708_MEMMAN *lbl_1_bss_B0;


static inline void *M708_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_3A0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_C024(s32 size)
{
    return M708_HeapAlloc(size);
}

void fn_1_C0A8(void)
{
    if (lbl_1_bss_B0 == NULL) {
        s32 size = lbl_1_rodata_190;
        lbl_1_bss_B0 = fn_1_C5A0(M708_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M708_DTORLINK *lbl_1_bss_B8;

void fn_1_C174(void *obj, void (*dtor)(void *, s32), M708_DTORLINK *link)
{
    link->next = lbl_1_bss_B8;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_B8 = link;
}

/* __destroy_global_chain */
void fn_1_C19C(void)
{
    M708_DTORLINK *link;
    while ((link = lbl_1_bss_B8) != NULL) {
        lbl_1_bss_B8 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_C1FC(void *ptmf)
{
    M708_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_C22C(void *a, void *b)
{
    M708_PTMF *p = a;
    M708_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_C344(u32 size)
{
    void *ptr;
    if (lbl_1_bss_B0 == NULL) {
        fn_1_C0A8();
    }
    ptr = fn_1_C790(lbl_1_bss_B0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_C3C4(u32 size)
{
    void *ptr;
    if (lbl_1_bss_B0 == NULL) {
        fn_1_C0A8();
    }
    ptr = fn_1_C790(lbl_1_bss_B0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_C444(void *ptr)
{
    if (!lbl_1_bss_B0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_C5F0(lbl_1_bss_B0, ptr);
}

void fn_1_C4A8(void *ptr)
{
    if (!lbl_1_bss_B0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_C5F0(lbl_1_bss_B0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_C50C(M708_MEMMAN *man, M708_MEMBLOCK *block, s32 size)
{
    M708_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M708_MEMBLOCK *)((u8 *)block + size);
    rest->next = block->next;
    rest->prev = block;
    block->next->prev = rest;
    block->next = rest;
    block->size = -size;
    rest->size = restSize;
    rest->freeNext = man->freeList;
    man->freeList = rest;
    man->freeNum++;
    return block + 1;
}

M708_MEMMAN *fn_1_C5A0(void *buf, s32 size)
{
    M708_MEMMAN *man = buf;
    fn_1_C718(man, man + 1, size - sizeof(M708_MEMMAN));
    return man;
}

void fn_1_C5F0(M708_MEMMAN *man, void *ptr)
{
    M708_MEMBLOCK *block;
    M708_MEMBLOCK *next;
    M708_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M708_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_C6D4(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_C6D4(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_C6D4(M708_MEMMAN *man, M708_MEMBLOCK *block)
{
    M708_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_C718(M708_MEMMAN *man, void *start, s32 size)
{
    M708_MEMBLOCK *first = (M708_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_C790(M708_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M708_MEMBLOCK);
    return fn_1_C50C(man, fn_1_C7F8(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M708_MEMBLOCK *fn_1_C7F8(M708_MEMMAN *man, u32 size)
{
    M708_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M708_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- computer pad: a stick that turns toward a direction relative to the camera ---- */

const HuVecF lbl_1_rodata_984 = { 0.0f, 0.0f, 0.0f };

/* Turns the stick toward dir (seen from the pad's camera) at the given rate (0.1 to 1). */

/* Hands the stick and buttons to the minigame player, then lets the stick settle. */








/* The shortest signed step from one angle to another. */

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_C850(M708_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_CC34(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_C914(M708_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_CC34(cam, &right, &up, &back);
    pitch = 0.017453292f * pitch;
    xx = back.x * back.x;
    zz = back.z * back.z;
    len = sqrtf(xx + zz);
    pitch = pitch - atan2(-back.y, len);
    PSMTXRotAxisRad(rot, &right, pitch);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Rolls the camera about its view direction. */
void fn_1_CB6C(M708_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_CBD8(M708_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_CC34(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_CC34(M708_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
{
    Mtx lookAt;
    C_MTXLookAt(lookAt, &cam->pos, &cam->up, &cam->target);
    right->x = lookAt[0][0];
    right->y = lookAt[0][1];
    right->z = lookAt[0][2];
    up->x = lookAt[1][0];
    up->y = lookAt[1][1];
    up->z = lookAt[1][2];
    back->x = lookAt[2][0];
    back->y = lookAt[2][1];
    back->z = lookAt[2][2];
}

void fn_1_CCDC(M708_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_CD30(M708_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_CD98(cam, &world);
}

void fn_1_CD98(M708_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_CDEC(M708_CAMERA *cam)
{
    cam->up.x = 0.0f;
    cam->up.y = 1.0f;
    cam->up.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 5000.0f;
    cam->target.x = 0.0f;
    cam->target.y = 0.0f;
    cam->target.z = 0.0f;
}

/* Moves the camera to pos, keeping the view direction. */
void fn_1_CE80(M708_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_CEEC(M708_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
{
    HuVecF va;
    HuVecF pos;
    HuVecF ofs;
    PSVECScale(a, &va, 1.0f - t);
    PSVECScale(b, &pos, t);
    PSVECAdd(&va, &pos, &pos);
    PSVECSubtract(&pos, &cam->pos, &ofs);
    cam->pos.x = pos.x;
    cam->pos.y = pos.y;
    cam->pos.z = pos.z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

void fn_1_CFA4(M708_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_CFE4(M708_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_D024(M708_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M708_CamFitInit(M708_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M708_CamFitKill(M708_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_C444(fit->rad.data);
    }
    fn_1_EB7C(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_D05C(M708_CAMERA *cam, M708_FITVIEW *view, M708_VECTOR *targets)
{
    M708_CAMFIT fit;
    float dist;
    M708_CamFitInit(&fit);
    fn_1_D570(&fit, cam, view, targets);
    dist = fit.dist;
    M708_CamFitKill(&fit);
    return dist;
}

M708_CAMFIT *fn_1_D128(M708_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_C444(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_EB7C(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_C444(fit);
        }
    }
    return fit;
}

M708_VECTOR *fn_1_D1F4(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_D288(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* As fn_1_D05C for one target. */
float fn_1_D314(M708_CAMERA *cam, M708_FITVIEW *view, M708_FITTARGET *target)
{
    M708_VECTOR targets;
    M708_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_4AD4(&targets, 1, &target);
    M708_CamFitInit(&fit);
    fn_1_D570(&fit, cam, view, &targets);
    dist = fit.dist;
    M708_CamFitKill(&fit);
    if (targets.data) {
        fn_1_C444(targets.data);
    }
    return dist;
}

M708_VECTOR *fn_1_D450(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_VECTOR *fn_1_D4E4(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}








void fn_1_D570(M708_CAMFIT *fit, M708_CAMERA *cam, M708_FITVIEW *view, M708_VECTOR *targets)
{
    if (fn_1_D600(fit, cam, targets) > 0) {
        fn_1_D7C8(fit, view);
        fn_1_D968(fit);
        fn_1_DC40(fit);
        fn_1_DD14(fit, view);
        fn_1_E024(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_D600(M708_CAMFIT *fit, M708_CAMERA *cam, M708_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_EB20(&fit->pts);
    fit->rad.size = 0;
    fn_1_E8FC(&fit->pts, num);
    fn_1_6A48(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M708_FITTARGET *target = ((M708_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_E308(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_4C5C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
        }
    }
    num = fit->pts.size;
    if (num <= 0) {
        return 0;
    }
    if (num > 1) {
        PSMTXMultVecArraySR(fit->view, fit->pts.data, fit->pts.data, num);
    }
    else {
        PSMTXMultVecSR(fit->view, fit->pts.data, fit->pts.data);
    }
    return num;
}

void fn_1_D7C8(M708_CAMFIT *fit, M708_FITVIEW *view)
{
    s32 num = fit->pts.size;
    HuVecF *pts = fit->pts.data;
    float *rad = fit->rad.data;
    s32 i;
    fit->minDepth = pts[0].z - rad[0];
    for (i = 1; i < num; i++) {
        float depth = ((HuVecF *)fit->pts.data)[i].z - ((float *)fit->rad.data)[i];
        fit->minDepth = (fit->minDepth < depth) ? fit->minDepth : depth;
    }
    fit->aspect = view->w / view->h;
    fit->tanHalf = tan(view->fov * 0.5f);
    fit->scaleX = fit->aspect * (fit->tanHalf * ((view->w - (view->left + view->right)) / view->w));
    fit->scaleY = fit->tanHalf * ((view->h - (view->top + view->bottom)) / view->h);
}

/* Bounds of the spheres projected onto the nearest depth. */
void fn_1_D968(M708_CAMFIT *fit)
{
    s32 num = fit->pts.size;
    s32 i;
    fit->minX = ((HuVecF *)fit->pts.data)[0].x;
    fit->maxX = ((HuVecF *)fit->pts.data)[0].x;
    fit->maxY = ((HuVecF *)fit->pts.data)[0].y;
    fit->minY = ((HuVecF *)fit->pts.data)[0].y;
    for (i = 0; i < num; i++) {
        HuVecF *pt = &((HuVecF *)fit->pts.data)[i];
        float dz = pt->z - fit->minDepth;
        float hx, hy, v;
        if (dz < 0.0f) {
            continue;
        }
        hx = fit->scaleX * dz + ((float *)fit->rad.data)[i];
        hy = fit->scaleY * dz + ((float *)fit->rad.data)[i];
        v = pt->x - hx;
        fit->minX = (fit->minX < v) ? fit->minX : v;
        v = pt->x + hx;
        fit->maxX = (fit->maxX > v) ? fit->maxX : v;
        v = pt->y + hy;
        fit->maxY = (fit->maxY > v) ? fit->maxY : v;
        v = pt->y - hy;
        fit->minY = (fit->minY < v) ? fit->minY : v;
    }
}

void fn_1_DC40(M708_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_DD14(M708_CAMFIT *fit, M708_FITVIEW *view)
{
    float innerW = view->w - (view->left + view->right);
    float innerH = view->h - (view->top + view->bottom);
    float extra;
    float align;
    if (fit->halfW > fit->halfH) {
        fit->halfW = fit->maxX - fit->minX;
        fit->halfH = fit->halfW * (innerH / innerW);
        extra = fit->halfH - (fit->maxY - fit->minY);
        align = view->alignY;
        if (align < 0.0f) {
            align = 0.0f;
        }
        else if (align > 1.0f) {
            align = 1.0f;
        }
        fit->maxY = fit->maxY + (1.0 - align) * extra;
        fit->minY -= align * extra;
    }
    else if (fit->halfH > fit->halfW) {
        fit->halfH = fit->maxY - fit->minY;
        fit->halfW = fit->halfH * (innerW / innerH);
        extra = fit->halfW - (fit->maxX - fit->minX);
        align = view->alignX;
        if (align < 0.0f) {
            align = 0.0f;
        }
        else if (align > 1.0f) {
            align = 1.0f;
        }
        fit->minX -= align * extra;
        fit->maxX = fit->maxX + (1.0 - align) * extra;
    }
    fit->minX -= fit->halfW * (view->left / innerW);
    fit->maxX += fit->halfW * (view->right / innerW);
    fit->maxY += fit->halfH * (view->top / innerH);
    fit->minY -= fit->halfH * (view->bottom / innerH);
}

void fn_1_E024(M708_CAMFIT *fit, M708_CAMERA *cam)
{
    cam->target.x = (fit->minX + fit->maxX) * 0.5f;
    cam->target.y = (fit->maxY + fit->minY) * 0.5f;
    cam->target.z = fit->minDepth;
    cam->pos.x = cam->target.x;
    cam->pos.y = cam->target.y;
    cam->pos.z = cam->target.z + fit->dist;
    PSMTXTranspose(fit->view, fit->view);
    PSMTXMultVecSR(fit->view, &cam->target, &cam->target);
    PSMTXMultVecSR(fit->view, &cam->pos, &cam->pos);
}

void fn_1_E0EC(M708_FITVIEW *view)
{
    view->w = 576.0f;
    view->h = 480.0f;
    view->left = 16.0f;
    view->right = 16.0f;
    view->top = 40.0f;
    view->bottom = 40.0f;
    view->fov = 0.7853982f;
    view->alignX = 0.5f;
    view->alignY = 0.5f;
}

/* Applies the view's fov and aspect to a Hu3D camera. */
void fn_1_E180(M708_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_E1F8(M708_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M708_VECTOR *fn_1_E250(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_EB7C(vec, 0);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_E2B0(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_EB7C(vec, 0);
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}



void fn_1_E308(M708_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_E8FC(M708_VECTOR *vec, u32 num)
{
    M708_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_EB20(M708_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_EB7C(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M708_CamFromQuat(M708_CAMERA *cam, HuVecF *pos, Quaternion *rot)
{
    Mtx m;
    PSMTXQuat(m, rot);
    cam->up.x = m[0][1];
    cam->up.y = m[1][1];
    cam->up.z = m[2][1];
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    cam->target.x = pos->x - m[0][2];
    cam->target.y = pos->y - m[1][2];
    cam->target.z = pos->z - m[2][2];
}

void fn_1_EC20(M708_CAMERA *cam, M708_CAMQUAT *src)
{
    M708_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_ECC0(M708_CAMERA *cam, M708_CAMQUAT *dst)
{
    Mtx m;
    fn_1_CCDC(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_ED24(M708_CAMERA *cam, M708_CAMQUAT *a, M708_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M708_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_EE34(M708_CAMERA *cam, M708_CAMERA *a, M708_CAMERA *b, float t)
{
    Mtx m;
    M708_CAMQUAT qa;
    M708_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_CCDC(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_CCDC(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M708_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M708_TAGPT) ---- */
M708_TAGPT *lbl_1_bss_C0;

M708_TAGPT *fn_1_EFA4(M708_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_F40C(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M708_TAGPT *fn_1_F01C(M708_TAGPT *pt, M708_TAGPT *src)
{
    fn_1_F190(pt, src);
    fn_1_F40C(pt);
    return pt;
}

M708_TAGPT *fn_1_F060(M708_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_F40C(pt);
    return pt;
}

M708_TAGPT *fn_1_F0F4(M708_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_F40C(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_F190(M708_TAGPT *pt, M708_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_F1F8(M708_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_F21C(M708_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M708_TAGPT *fn_1_F238(M708_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_F42C(pt);
        if (del > 0) {
            fn_1_C444(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_F28C(M708_VECTOR *out, s32 id)
{
    M708_TAGPT *pt;
    for (pt = lbl_1_bss_C0; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M708_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_F34C(M708_VECTOR *out, s32 id)
{
    M708_TAGPT *pt;
    for (pt = lbl_1_bss_C0; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M708_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_F40C(M708_TAGPT *pt)
{
    pt->next = lbl_1_bss_C0;
    lbl_1_bss_C0 = pt;
}

void fn_1_F42C(M708_TAGPT *pt)
{
    M708_TAGPT **link = &lbl_1_bss_C0;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_F468(M708_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_F478(M708_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_F48C(M708_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_F4A0(M708_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_F4B4(M708_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_5B8[8] = { NULL, NULL, NULL, NULL, fn_1_F840, fn_1_F838, fn_1_F560, fn_1_F7D8 };

M708_CAMMOTION *fn_1_F4C8(M708_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1619C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_5B8;
    cam->listener.vtbl = &lbl_1_data_5B8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_F5F0(cam, camBit);
    fn_1_1A20C(&cam->model, 0x40000002);
    return cam;
}

M708_CAMMOTION *fn_1_F560(M708_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_5B8;
        cam->listener.vtbl = &lbl_1_data_5B8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_16278(&cam->listener, 0);
        if (cam) {
            fn_1_1A1C4(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_C444(cam);
        }
    }
    return cam;
}

void fn_1_F5F0(M708_CAMMOTION *cam, u16 camBit)
{
    fn_1_1A1C4(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1A5A0(&cam->model, 0);
    fn_1_1B368(&cam->model, 1.0f, 1);
}

void fn_1_F67C(M708_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_F72C(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_F6D8(M708_CAMMOTION *cam)
{
    if (fn_1_F72C(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_F72C(M708_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_F760(M708_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_1B2CC(&cam->model);
    return fn_1_1B1E0(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_F7D8(M708_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_1B510(&cam->model)) {
        fn_1_1A1C4(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_F838(M708_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_F7D8
}
#else
void fn_1_F838(M708_LISTENER *listener)
{
    fn_1_F7D8((M708_CAMMOTION *)((u8 *)listener - offsetof(M708_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M708_CAMMOTION *fn_1_F840(M708_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_F560
}
#else
M708_CAMMOTION *fn_1_F840(M708_LISTENER *listener, s16 del)
{
    return fn_1_F560((M708_CAMMOTION *)((u8 *)listener - offsetof(M708_CAMMOTION, listener)), del);
}
#endif

M708_MODEL *fn_1_F848(M708_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1A1C4(model, -1);
        if (del > 0) {
            fn_1_C444(model);
        }
    }
    return model;
}

static inline s16 M708_CharMotAdd(M708_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M708_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_10338(&chr->motions, (M708_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

char *lbl_1_data_E44[196] = {
    "c000m1_300", "c000m1_301", "c000m1_302", "c000m1_303", "c000m1_304", "c000m1_305",
    "c000m1_306", "c000m1_307", "c000m1_308", "c000m1_309", "c000m1_310", "c000m1_311",
    "c000m1_312", "c000m1_315", "c000m1_316", "c000m1_317", "c000m1_318", "c000m1_319",
    "c000m1_320", "c000m1_321", "c000m1_322", "c000m1_323", "c000m1_324", "c000m1_325",
    "c000m1_326", "c000m1_327", "c000m1_328", "c000m1_332", "c000m1_333", "c000m1_336",
    "c000m1_339", "c000m1_340", "c000m1_341", "c000m1_346", "c000m1_347", "c000m1_349",
    "c000m1_350", "c000m1_351", "c000m1_354", "c000m1_355", "c000m1_356", "c000m1_357",
    "c000m1_358", "c000m1_359", "c000m1_360", "c000m1_361", "c000m1_367", "c000m1_368",
    "c000m1_376", "c000m1_381", "c000m1_382", "c000m1_385", "c000m1_398", "c000m1_399",
    "c000m1_404", "c000m1_405", "c000m1_406", "c000m1_422", "c000m1_423", "c000m1_424",
    "c000m1_425", "c000m1_426", "c000m1_427", "c000m1_435", "c000m1_436", "c000m1_437",
    "c000m1_438", "c000m1_439", "c000m1_440", "c000m1_441", "c000m1_442", "c000m1_443",
    "c000m1_444", "c000m1_453", "c000m1_454", "c000m1_458", "c000m1_461", "c000m1_462",
    "c000m1_464", "c000m1_468", "c000m1_480", "c000m1_483", "c000m1_484", "c000m1_485",
    "c000m1_489", "c000m1_492", "c000m1_493", "c000m1_505", "c000m1_600", "c000m1_601",
    "c000m1_603", "c000m1_604", "c000m1_605", "c000m1_608", "c000m1_609", "c000m1_610",
    "c000m1_611", "c000m1_612", "c000m1_613", "c000m1_614", "c000m1_623", "c000m1_624",
    "c000m1_648", "c000m1_650", "c000m1_668", "c000m1_671", "c000m1_678", "c000m1_700",
    "c000m1_701", "c000m1_702", "c000m1_703", "c000m1_704", "c000m1_705", "c000m1_706",
    "c000m1_707", "c000m1_708", "c000m1_709", "c000m1_710", "c000m1_711", "c000m1_712",
    "c000m1_713", "c000m1_714", "c000m1_715", "c000m1_716", "c000m1_717", "c000m1_719",
    "c000m1_720", "c000m1_721", "c000m1_722", "c000m1_723", "c000m1_724", "c000m1_725",
    "c000m1_726", "c000m1_727", "c000m1_728", "c000m1_729", "c000m1_730", "c000m1_731",
    "c000m1_732", "c000m1_733", "c000m1_734", "c000m1_735", "c000m1_736", "c000m1_737",
    "c000m1_738", "c000m1_739", "c000m1_740", "c000m1_741", "c000m1_742", "c000m1_743",
    "c000m1_744", "c000m1_745", "c000m1_746", "c000m1_749", "c000m1_750", "c000m1_751",
    "c000m1_752", "c000m1_753", "c000m1_754", "c000m1_755", "c000m1_756", "c000m1_757",
    "c000m1_758", "c000m1_759", "c000m1_760", "c000m1_761", "c000m1_762", "c000m1_763",
    "c000m1_764", "c000m1_765", "c000m1_766", "c000m1_767", "c000m1_768", "c000m1_769",
    "c000m1_770", "c000m1_771", "c000m1_772", "c000m1_773", "c000m1_774", "c000m1_775",
    "c000m1_776", "c000m1_777", "c000m1_778", "c000m1_779", "c000m1_780", "c000m1_781",
    "c000m1_782", "c000m1_783", "c000m1_784", "c000m1_785", "c000m1_786", "c000m1_787",
    "c000m1_788", "c000m1_789", "c000m1_790", "c000m1_eye",
};

M708_CHARMODEL *fn_1_F8A0(M708_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_19F4C(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}


M708_VECTOR *fn_1_F92C(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_10970(vec, 0);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_VECTOR *fn_1_F98C(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_10970(vec, 0);
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_CHARMODEL *fn_1_F9E4(M708_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}


M708_CHARMODEL *fn_1_FA3C(M708_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M708_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_102C0(chr->motions.data, (M708_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_10970(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1A1C4(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_C444(chr);
        }
    }
    return chr;
}


void fn_1_FB50(M708_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1A1C4(&chr->model, id);
    chr->charNo = charNo;
}


void fn_1_FB94(M708_CHARMODEL *chr, u32 dataNum)
{
    M708_CharMotAdd(chr, dataNum);
}


void fn_1_FC24(M708_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M708_CharMotAdd(chr, *p);
    }
}


void fn_1_FCDC(M708_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_1012C(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1A244(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1A20C(&chr->model, attr & 0x40000007);
    }
}


void fn_1_FDAC(M708_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
{
    s16 cur;
    s16 shiftId;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    shiftId = CharMotionShiftIDGet(chr->charNo);
    if (shiftId >= 0) {
        cur = shiftId;
    }
    motId = fn_1_1012C(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}


void fn_1_FE9C(M708_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1012C(chr, dataNum), attr);
}


void fn_1_FED8(M708_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}


float fn_1_FF14(M708_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}


float fn_1_FF80(M708_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}


u8 fn_1_FFB4(M708_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}


u32 fn_1_FFF8(M708_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}


void fn_1_10034(M708_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_1012C(chr, dataNum));
}


void fn_1_10088(M708_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}


void fn_1_100D0(M708_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}


u8 fn_1_10118(M708_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}


s16 fn_1_1012C(M708_CHARMODEL *chr, u32 dataNum)
{
    M708_CHARMOT *begin = chr->motions.data;
    M708_CHARMOT *end = begin + chr->motions.size;
    M708_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_10118(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_E44[dataNum & 0xFFFF]);
        M708_CharMotAdd(chr, dataNum);
        return ((M708_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}


void fn_1_102C0(M708_CHARMOT *begin, M708_CHARMOT *end, M708_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}


void fn_1_10338(M708_VECTOR *vec, M708_CHARMOT *pos, s32 num, M708_CHARMOT *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(M708_CHARMOT), 0x1FFFFFFF);
}


void *fn_1_10970(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_109FC(vec);
        if (vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


void fn_1_109FC(M708_VECTOR *vec)
{
    vec->size = 0;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */




void fn_1_10A58(void) { }

void fn_1_10A5C(void) { }

M708_DEBUGCAM *fn_1_10A60(M708_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_CDEC(&dbg->cam);
    return dbg;
}

void fn_1_10AC4(M708_DEBUGCAM *dbg, s32 a, s32 b) { }

M708_CAMERA *fn_1_10AC8(M708_CAMERA *dst, M708_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M708_BROADCASTER *lbl_1_bss_C8;
void *lbl_1_bss_10;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_11F0[4] = { NULL, NULL, fn_1_118FC, NULL };
void *lbl_1_data_1200[4] = { NULL, NULL, fn_1_14EB8, NULL };


#define M708_SET_END(set) ((M708_TREENODE *)&(set)->root)
#define M708_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M708_TREENODE *M708_TreeMin(M708_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M708_TREENODE *M708_TreeNext(M708_TREENODE *node)
{
    M708_TREENODE *parent;
    if (node->right) {
        return M708_TreeMin(node->right);
    }
    while (node != (parent = M708_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M708_TreeLink(u32 *size, M708_TREENODE **rootp, M708_TREENODE **leftmostp, M708_TREENODE *parent, u8 left,
    u8 leftmost, M708_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M708_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_B9C4(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M708_BroadcasterInit(M708_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M708_VECTOR empty;
    fn_1_12C44(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_15BB4(&bc->queue, &qcomp, &empty);
    fn_1_15130(&empty, 0);
    lbl_1_bss_C8 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M708_BROADCASTER *fn_1_10B28(M708_BROADCASTER *bc)
{
    M708_BroadcasterInit(bc);
    return bc;
}

M708_EVQUEUE *fn_1_10BE0(M708_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_15130(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_C444(queue);
        }
    }
    return queue;
}

M708_EVQUEUE *fn_1_10C48(M708_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_15130(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_C444(queue);
        }
    }
    return queue;
}

M708_VECTOR *fn_1_10CA8(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_15130(vec, 0);
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_TREE *fn_1_10D00(M708_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_12310(map, (M708_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

static inline void M708_BroadcasterKill(M708_BROADCASTER *bc)
{
    lbl_1_bss_C8 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_15130(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_12310(&bc->channels, (M708_CHNODE *)bc->channels.root);
    }
}

M708_BROADCASTER *fn_1_10D84(M708_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M708_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_C444(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_10E50(M708_TREE *map, s32 ch, void *value)
{
    M708_INSRESULT result;
    M708_CHNODE *it;
    fn_1_1214C(&it, map, &ch);
    if (it == (M708_CHNODE *)M708_TREE_END(map)) {
        M708_SET set;
        M708_CHPAIR pair;
        M708_CHPAIR copy;
        M708_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_13324(&set, &comp, &alloc);
        fn_1_14D80(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_13220(&copy.set, &pair.set);
        fn_1_12AF0(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_12C84(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_12C84(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_12C84(&set, set.root);
        }
    }
    fn_1_130E4(&result, &it->set, &value);
}

M708_CHPAIR *fn_1_10FFC(M708_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_12C84(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_C444(pair);
        }
    }
    return pair;
}

M708_CHPAIR *fn_1_11090(M708_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_12C84(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_C444(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_11124(M708_TREE *map, void *value)
{
    M708_TREENODE *it = map->leftmost;
    M708_TREENODE *end = M708_TREE_END(map);
    while (it != end) {
        fn_1_120B0(&((M708_CHNODE *)it)->set, &value);
        fn_1_12258(&it);
    }
}

void *fn_1_111B4(void *owner)
{
    M708_BROADCASTER *bc;
    lbl_1_bss_10 = owner;
    bc = fn_1_C344(sizeof(M708_BROADCASTER));
    if (bc) {
        M708_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_11288(void *owner, s16 del)
{
    if (owner) {
        M708_BROADCASTER *bc = lbl_1_bss_C8;
        if (bc) {
            M708_BroadcasterKill(bc);
            fn_1_C444(bc);
        }
        if (owner) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_C444(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1138C(void)
{
    M708_BROADCASTER *bc = lbl_1_bss_C8;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_14F10(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M708_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1145C(bc, (M708_EVMSG *)event);
            fn_1_15A9C(&bc->queue);
        }
    }
}

static inline void M708_Dispatch(M708_BROADCASTER *bc, M708_EVMSG *msg)
{
    M708_CHNODE *it;
    fn_1_1214C(&it, &bc->channels, &msg->ch);
    if (it != (M708_CHNODE *)M708_TREE_END(&bc->channels) && it->set.size) {
        M708_EVFUNC func;
        M708_TREENODE *node;
        M708_TREENODE *end = M708_SET_END(&it->set);
        func.func = fn_1_11624;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_12258(&node)) {
            func.func((M708_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1145C(M708_BROADCASTER *bc, M708_EVMSG *msg)
{
    M708_Dispatch(bc, msg);
}

u8 fn_1_11624(M708_EVRECV *recv, M708_EVMSG *msg)
{
    ((void (*)(M708_EVRECV *, M708_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M708_Send(M708_EVMSG *msg, float delay)
{
    M708_BROADCASTER *bc = lbl_1_bss_C8;
    if (bc) {
        if (delay > 0.0f) {
            M708_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_15B20(&bc->queue, &event);
        }
        else {
            M708_Dispatch(bc, msg);
        }
    }
}

void fn_1_11664(M708_EVMSG *msg, float delay)
{
    M708_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M708_EVRECV *fn_1_118E0(M708_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1200;
    recv->vtbl = lbl_1_data_11F0;
    return recv;
}

M708_EVRECV *fn_1_118FC(M708_EVRECV *recv, s16 del)
{
    if (recv) {
        M708_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_11F0;
        bc = lbl_1_bss_C8;
        if (bc) {
            fn_1_11124(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1200;
        }
        if (del > 0) {
            fn_1_C444(recv);
        }
    }
    return recv;
}

void fn_1_119E8(M708_EVRECV *recv, s32 ch)
{
    fn_1_10E50(&lbl_1_bss_C8->channels, ch, recv);
}

void fn_1_11A3C(s32 ch, s32 p1, s32 p2, float delay)
{
    M708_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M708_Send(&msg, delay);
}

void fn_1_11D00(s32 ch, s32 p1, float delay)
{
    M708_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M708_Send(&msg, delay);
}

M708_TREE *fn_1_11FB8(M708_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_12310(map, (M708_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

M708_SET *fn_1_12034(M708_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_12C84(set, set->root);
        }
        if (del > 0) {
            fn_1_C444(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_120B0(M708_SET *set, void **value)
{
    M708_TREENODE *it;
    fn_1_13364(&it, set, value);
    if (it == M708_SET_END(set)) {
        return 0;
    }
    fn_1_13E64(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1214C(M708_CHNODE **result, M708_TREE *map, s32 *ch)
{
    M708_CHNODE *node = (M708_CHNODE *)map->root;
    M708_CHNODE *lower = (M708_CHNODE *)M708_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M708_CHNODE *)M708_TREE_END(map) || *ch < lower->ch) {
        *result = (M708_CHNODE *)M708_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_12258(M708_TREENODE **it)
{
    *it = M708_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_12310(M708_TREE *map, M708_CHNODE *node)
{
    if (node->left) {
        fn_1_12310(map, node->left);
    }
    if (node->right) {
        fn_1_12310(map, node->right);
    }
    fn_1_10FFC((M708_CHPAIR *)&node->ch, -1);
    fn_1_C444(node);
}

void *fn_1_12AD8(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_12AE0(void *tree)
{
    return tree;
}

void *fn_1_12AE4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_12AEC(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_12AF0(M708_INSRESULT *result, M708_TREE *map, void *pair)
{
    M708_CHPAIR *value = pair;
    M708_CHNODE *found = NULL;
    M708_CHNODE *parent = (M708_CHNODE *)M708_TREE_END(map);
    M708_CHNODE *node = (M708_CHNODE *)map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (value->ch < node->ch) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->ch < value->ch) {
        result->node = fn_1_1344C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_12C44(M708_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M708_TREE_END(map);
    return map;
}

void fn_1_12C84(M708_SET *set, M708_TREENODE *node)
{
    if (node->left) {
        fn_1_12C84(set, node->left);
    }
    if (node->right) {
        fn_1_12C84(set, node->right);
    }
    fn_1_C444(node);
}

/* set::insert(value) */
void fn_1_130E4(M708_INSRESULT *result, M708_SET *set, void **value)
{
    M708_TREENODE *found = NULL;
    M708_TREENODE *parent = M708_SET_END(set);
    M708_TREENODE *node = set->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if ((u32)*value < node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->key < (u32)*value) {
        result->node = fn_1_1358C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M708_SET *fn_1_13220(M708_SET *dst, M708_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_136D8(dst, src->root);
        M708_SET_PARENT(dst->root, M708_SET_END(dst));
        dst->leftmost = M708_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M708_SET_END(dst);
    }
    return dst;
}

void *fn_1_13324(M708_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M708_SET_END(set);
    return set;
}

/* set::find */
void fn_1_13364(M708_TREENODE **result, M708_SET *set, void **value)
{
    M708_TREENODE *node = set->root;
    M708_TREENODE *lower = M708_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M708_SET_END(set) || (u32)*value < lower->key) {
        *result = M708_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M708_CHNODE *fn_1_1344C(M708_TREE *map, M708_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M708_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M708_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_C344(sizeof(M708_CHNODE));
    if (node == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_14FBC(&map->root, (M708_CHPAIR *)&node->ch, pair);
    M708_TreeLink(&map->size, &map->root, &map->leftmost, (M708_TREENODE *)parent, left, leftmost, (M708_TREENODE *)node);
    return node;
}

M708_TREENODE *fn_1_1358C(M708_SET *set, M708_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M708_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M708_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_C344(sizeof(M708_TREENODE));
    if (node == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M708_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M708_TREENODE *fn_1_136D8(M708_SET *set, M708_TREENODE *src)
{
    M708_TREENODE *node = fn_1_C344(sizeof(M708_TREENODE));
    if (node == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_136D8(set, src->left);
        M708_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_136D8(set, src->right);
        M708_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_13DC8(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_13DF4(M708_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_13E20(M708_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_13E50(u32 *parentColor, M708_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_13E64(M708_SET *set, M708_TREENODE **it)
{
    M708_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M708_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_13FA0(node, set->root);
    fn_1_C444(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_13FA0(M708_TREENODE *z, M708_TREENODE *root)
{
    M708_TREENODE *y = z;
    M708_TREENODE *x;
    M708_TREENODE *xParent;
    M708_TREENODE *w;
    M708_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M708_TreeMin(y->right);
        x = y->right;
    }
    zParent = M708_TREE_PARENT(z);
    if (y != z) {
        M708_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M708_TREE_PARENT(y);
            if (x) {
                M708_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M708_SET_PARENT(z->right, y);
        }
        else {
            xParent = y;
        }
        if (zParent->left == z) {
            zParent->left = y;
        }
        else {
            zParent->right = y;
        }
        if (root == z) {
            root = y;
        }
        color = y->parentColor & 1;
        y->parentColor = (u32)zParent | (z->parentColor & 1);
        z->parentColor = (z->parentColor & ~1) | color;
    }
    else {
        xParent = zParent;
        if (x) {
            M708_SET_PARENT(x, xParent);
        }
        if (zParent->left == z) {
            zParent->left = x;
        }
        else {
            zParent->right = x;
        }
        if (root == z) {
            root = x;
        }
    }
    if (M708_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M708_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M708_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_BECC(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M708_TREE_RED(w->left)) && (w->right == NULL || !M708_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M708_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M708_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_BE04(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_BECC(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M708_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_BE04(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M708_TREE_RED(w->right)) && (w->left == NULL || !M708_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M708_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M708_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_BECC(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_BE04(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_14D80(void *pair, s32 ch, M708_SET *set)
{
    M708_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_13220(&p->set, set);
    return p;
}

M708_SET *fn_1_14DD8(M708_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_12C84(set, set->root);
        }
        if (del > 0) {
            fn_1_C444(set);
        }
    }
    return set;
}

void *fn_1_14E5C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_C444(owner);
        }
    }
    return owner;
}

M708_EVRECV *fn_1_14EB8(M708_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1200;
        if (del > 0) {
            fn_1_C444(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_14F10(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_14F28(void *alloc) { }
void fn_1_14F2C(void *alloc) { }
void fn_1_14F30(void *alloc) { }
void fn_1_14F34(void *alloc) { }
void fn_1_14F38(void *alloc) { }

void fn_1_14F3C(void *alloc, void *ptr)
{
    fn_1_C444(ptr);
}

void fn_1_14F64(void *alloc) { }

void fn_1_14F68(void *alloc, void *ptr)
{
    fn_1_C444(ptr);
}

void fn_1_14F90(void *alloc, void *pair)
{
    fn_1_10FFC(pair, -1);
}


void fn_1_14FBC(void *alloc, M708_CHPAIR *dst, M708_CHPAIR *src)
{
    if (dst) {
        fn_1_15010(dst, src);
    }
}


void *fn_1_15010(M708_CHPAIR *dst, M708_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1505C(&dst->set, &src->set);
    return dst;
}

M708_SET *fn_1_1505C(M708_SET *dst, M708_SET *src)
{
    fn_1_13220(dst, src);
    return dst;
}

void fn_1_15098(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_150CC(void *alloc, u32 num)
{
    void *ptr = fn_1_C344(num * sizeof(M708_TREENODE));
    if (ptr == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_15130(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_151BC(vec);
        if (vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

void fn_1_151BC(M708_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_15218(M708_VECTOR *vec, M708_EVENT *first, M708_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M708_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M708_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_C344(num * sizeof(M708_EVENT));
        if (data == NULL) {
            fprintf(M708_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->cap = num;
        for (i = 0; i < num; i++) {
            data[i] = first[i];
        }
        vec->size = num;
    }
}

void fn_1_15398(M708_VECTOR *vec, M708_EVENT *pos, s32 num, M708_EVENT *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(M708_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_15A9C(M708_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M708_EVENT *data = queue->events.data;
    fn_1_15DC0(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_15B20(M708_EVQUEUE *queue, M708_EVENT *event)
{
    u8 comp;
    M708_EVENT *data;
    fn_1_15398(&queue->events, (M708_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_15C98(data, data + queue->events.size, &comp);
}

M708_EVQUEUE *fn_1_15BB4(M708_EVQUEUE *queue, u8 *comp, M708_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M708_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_15218(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_15EE4(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_15C98(M708_EVENT *first, M708_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M708_EVENT value;
    if (num < 2) {
        return;
    }
    hole = num - 1;
    parent = (hole - 1) / 2;
    if (first[parent].time > first[hole].time) {
        value = first[hole];
        do {
            first[hole] = first[parent];
            hole = parent;
            if (hole == 0) {
                break;
            }
            parent = (parent - 1) / 2;
        } while (first[parent].time > value.time);
        first[hole] = value;
    }
}

/* pop_heap */
void fn_1_15DC0(M708_EVENT *first, M708_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M708_EVENT value;
    if (num < 2) {
        return;
    }
    last--;
    if (num == 2) {
        value = *first;
        *first = *last;
        *last = value;
    }
    else {
        num--;
        value = *last;
        *last = *first;
        fn_1_1606C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_15EE4(M708_EVENT *first, M708_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M708_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1606C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1606C(M708_EVENT *first, s32 len, s32 hole, M708_EVENT *value, u8 *comp)
{
    s32 child = 2 * (hole + 1);
    while (child <= len) {
        if (child == len || first[child].time > first[child - 1].time) {
            child--;
        }
        if (!(value->time > first[child].time)) {
            break;
        }
        first[hole] = first[child];
        hole = child;
        child = 2 * (child + 1);
    }
    first[hole] = *value;
}

/* ---- game_object.cpp / game_object_man.cpp / linknode.cpp ---- */

M708_GOBJMAN *lbl_1_bss_40;


void *lbl_1_data_1280[4] = { NULL, NULL, fn_1_16278, NULL };

void *fn_1_16158(void *a, void *b)
{
    return b;
}

void fn_1_16160(char *msg)
{
    fprintf(M708_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M708_LISTENER *fn_1_1619C(M708_LISTENER *obj, s32 eventId)
{
    fn_1_18730(&obj->node);
    obj->vtbl = lbl_1_data_1280;
    obj->eventId = eventId;
    fn_1_16620(lbl_1_bss_40, obj);
    return obj;
}

M708_LISTENER *fn_1_16220(M708_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1873C(&obj->node, 0);
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

M708_LISTENER *fn_1_16278(M708_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1280;
        if (obj) {
            fn_1_1873C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

M708_GOBJMAN *fn_1_162E4(M708_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_40 = man;
    fn_1_17AD8(&man->lists, &comp[4], &comp[5]);
    fn_1_180D8(&man->pre, &comp[2], &comp[3]);
    fn_1_180D8(&man->post, &comp[0], &comp[1]);
    return man;
}

M708_TREE *fn_1_16370(M708_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_17B18(map, map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M708_GOBJMAN *fn_1_163F4(M708_GOBJMAN *man, s16 del)
{
    if (man) {
        M708_TREENODE *it = man->lists.leftmost;
        M708_TREENODE *end = M708_TREE_END(&man->lists);
        while (it != end) {
            M708_LINKNODE *head = it->value;
            M708_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M708_LISTENER *obj = (M708_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M708_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1873C(head2, 0);
                fn_1_C444(head2);
            }
            fn_1_12258(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_17B18(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_17B18(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_17518(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_C444(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_16620(M708_GOBJMAN *man, M708_LISTENER *obj)
{
    M708_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_17094(&it, &man->lists, &id);
    if (it == M708_TREE_END(&man->lists)) {
        M708_LINKNODE *head = fn_1_C344(sizeof(M708_LINKNODE));
        M708_TREEPAIR pair;
        M708_INSRESULT result;
        if (head) {
            fn_1_18730(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_17984(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_187F4(&obj->node, it->value);
}

void fn_1_16708(M708_LINKNODE *node)
{
    M708_LISTENER *obj = (M708_LISTENER *)node;
    ((void (*)(M708_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1673C(M708_GOBJMAN *man, M708_TREEPAIR *pair)
{
    s32 id = pair->key;
    M708_TREENODE *it;
    if (fn_1_16CF4(id)) {
        fn_1_1740C(&it, &man->pre, &id);
        if (it != M708_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_171A0(&man->pre, &id)->value)();
        }
        fn_1_18580(pair->value, fn_1_16708);
        fn_1_1740C(&it, &man->post, &id);
        if (it != M708_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_171A0(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_168A8(void)
{
    M708_GOBJMAN *man = lbl_1_bss_40;
    M708_TREENODE *it = man->lists.leftmost;
    M708_TREENODE *end = M708_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1673C(man, (M708_TREEPAIR *)&it->key);
        fn_1_12258(&it);
    }
}

static inline void M708_HookSet(M708_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_172C8(map, &id);
    }
    else {
        M708_TREENODE *it;
        fn_1_1740C(&it, map, &id);
        if (it == M708_TREE_END(map)) {
            M708_TREEPAIR pair;
            M708_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_17F84(&result, map, &pair);
        }
        else {
            fn_1_171A0(map, &id)->value = func;
        }
    }
}

void fn_1_16A58(s32 id, void (*func)(void))
{
    M708_HookSet(&lbl_1_bss_40->pre, id, func);
}

void fn_1_16B60(s32 id, void (*func)(void))
{
    M708_HookSet(&lbl_1_bss_40->post, id, func);
}

static inline M708_LINKNODE *M708_ListGet(s32 id)
{
    M708_GOBJMAN *man = lbl_1_bss_40;
    M708_TREENODE *it;
    fn_1_17094(&it, &man->lists, &id);
    if (it == M708_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M708_LINKNODE *fn_1_16C68(s32 id)
{
    return M708_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_16CF4(s32 id)
{
    M708_LINKNODE *head = M708_ListGet(id);
    M708_LINKNODE *node;
    s32 num;
    if (head == NULL) {
        return 0;
    }
    num = 0;
    for (node = head->next; node != head; node = node->next) {
        num++;
    }
    return num;
}

/* Collects the objects with the event id into out. */
void fn_1_16DE8(s32 id, M708_VECTOR *out)
{
    M708_LINKNODE *head;
    M708_LINKNODE *node;
    out->size = 0;
    head = M708_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M708_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M708_TREE *fn_1_16F18(M708_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_17B18(map, map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

M708_TREE *fn_1_16F94(M708_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_17518(map, map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

M708_TREE *fn_1_17018(M708_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_17518(map, map->root);
        }
        if (del > 0) {
            fn_1_C444(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M708_MapFindS32(M708_TREENODE **result, M708_TREE *map, s32 *key)
{
    M708_TREENODE *node = map->root;
    M708_TREENODE *lower = M708_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M708_TREE_END(map) || *key < (s32)lower->key) {
        *result = M708_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M708_TREENODE *M708_MapInsertPosS32(M708_TREE *map, s32 key, M708_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M708_TREENODE *found = NULL;
    M708_TREENODE *parent = M708_TREE_END(map);
    M708_TREENODE *node = map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (key < (s32)node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    *parentp = parent;
    *leftp = left;
    *leftmostp = leftmost;
    if (found == NULL || (s32)found->key < key) {
        return NULL;
    }
    return found;
}

void fn_1_17094(M708_TREENODE **result, M708_TREE *map, s32 *key)
{
    M708_MapFindS32(result, map, key);
}

/* operator[] */
M708_TREEPAIR *fn_1_171A0(M708_TREE *map, s32 *key)
{
    M708_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M708_TREENODE *found = M708_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M708_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M708_TREEPAIR *)&fn_1_18280(map, parent, left, leftmost, &pair)->key;
    }
    return (M708_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_172C8(M708_TREE *map, s32 *key)
{
    M708_TREENODE *it;
    M708_MapFindS32(&it, map, key);
    if (it == M708_TREE_END(map)) {
        return 0;
    }
    fn_1_183E8(map, &it);
    return 1;
}

void fn_1_1740C(M708_TREENODE **result, M708_TREE *map, s32 *key)
{
    M708_MapFindS32(result, map, key);
}


void fn_1_17518(M708_TREE *map, M708_TREENODE *node)
{
    if (node->left) {
        fn_1_17518(map, node->left);
    }
    if (node->right) {
        fn_1_17518(map, node->right);
    }
    fn_1_C444(node);
}

void *fn_1_17978(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_17980(void *tree)
{
    return tree;
}

void fn_1_17984(M708_INSRESULT *result, M708_TREE *map, M708_TREEPAIR *pair)
{
    M708_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M708_TREENODE *found = M708_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_18118(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_17AD8(M708_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M708_TREE_END(map);
}

void fn_1_17B18(M708_TREE *map, M708_TREENODE *node)
{
    if (node->left) {
        fn_1_17B18(map, node->left);
    }
    if (node->right) {
        fn_1_17B18(map, node->right);
    }
    fn_1_C444(node);
}

void *fn_1_17F78(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_17F80(void *tree)
{
    return tree;
}

void fn_1_17F84(M708_INSRESULT *result, M708_TREE *map, M708_TREEPAIR *pair)
{
    M708_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M708_TREENODE *found = M708_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_18280(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_180D8(M708_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M708_TREE_END(map);
}

static inline M708_TREENODE *M708_MapNodeNew(M708_TREE *map, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair)
{
    M708_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M708_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_C344(sizeof(M708_TREENODE));
    if (node == NULL) {
        fprintf(M708_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M708_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M708_TREENODE *fn_1_18118(M708_TREE *map, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair)
{
    return M708_MapNodeNew(map, parent, left, leftmost, pair);
}

M708_TREENODE *fn_1_18280(M708_TREE *map, M708_TREENODE *parent, u8 left, u8 leftmost, M708_TREEPAIR *pair)
{
    return M708_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_183E8(M708_TREE *map, M708_TREENODE **it)
{
    M708_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M708_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_13FA0(node, map->root);
    fn_1_C444(node);
    map->size--;
}

void *fn_1_18524(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_18580(M708_LINKNODE *list, void (*func)(M708_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M708_LINKNODE tmp;
        fn_1_18730(&tmp);
        fn_1_18824(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M708_LINKNODE *node = tmp.next;
            fn_1_187A0(node);
            fn_1_187F4(node, list);
            func(node);
        }
        fn_1_1873C(&tmp, 0);
    }
}

M708_LINKNODE *fn_1_18670(M708_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1873C(node, 0);
        if (del > 0) {
            fn_1_C444(node);
        }
    }
    return node;
}

void fn_1_186C8(void *alloc) { }
void fn_1_186CC(void *alloc) { }
void fn_1_186D0(void *alloc) { }
void fn_1_186D4(void *alloc) { }

void fn_1_186D8(void *alloc, void *ptr)
{
    fn_1_C444(ptr);
}

void fn_1_18700(void *alloc) { }

void fn_1_18704(void *alloc, void *ptr)
{
    fn_1_C444(ptr);
}





void fn_1_1872C(void *alloc) { }

void fn_1_18730(M708_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M708_LINKNODE *fn_1_1873C(M708_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_C444(node);
        }
    }
    return node;
}

void fn_1_187A0(M708_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_187C4(M708_LINKNODE *node, M708_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_187F4(M708_LINKNODE *node, M708_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_18824(M708_LINKNODE *src, M708_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M708_LINKNODE *first = src->next;
        M708_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_188AC(M708_LINKNODE *list, u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M708_LINKNODE *node;
        M708_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_18964(comp, list->next);
        list->next = node;
        prev = list;
        while (node) {
            node->prev = prev;
            prev = node;
            node = node->next;
        }
        list->prev = prev;
        prev->next = list;
    }
}


/* Merge sort of a NULL-terminated chain. */
M708_LINKNODE *fn_1_18964(u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *), M708_LINKNODE *list)
{
    M708_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1900C(&list);
    list = fn_1_18964(comp, list);
    second = fn_1_18964(comp, second);
    return fn_1_19060(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M708_LINKNODE *fn_1_1900C(M708_LINKNODE **list)
{
    M708_LINKNODE *fast = *list;
    M708_LINKNODE *second;
    if (fast) {
        fast = fast->next;
    }
    while (fast) {
        list = &(*list)->next;
        fast = fast->next;
        if (fast) {
            fast = fast->next;
        }
    }
    second = *list;
    *list = NULL;
    return second;
}

M708_LINKNODE *fn_1_19060(u8 (*comp)(M708_LINKNODE *, M708_LINKNODE *), M708_LINKNODE *a, M708_LINKNODE *b)
{
    M708_LINKNODE head;
    M708_LINKNODE *tail = &head;
    while (a && b) {
        if (comp(a, b)) {
            tail->next = a;
            tail = a;
            a = a->next;
        }
        else {
            tail->next = b;
            tail = b;
            b = b->next;
        }
    }
    if (a == NULL) {
        tail->next = b;
    }
    else {
        tail->next = a;
    }
    return head.next;
}


/* ---- minigame_core.cpp ---- */

extern M708_MGCORE *lbl_1_bss_44; /* game.c */
u8 lbl_1_bss_DC;
u8 lbl_1_bss_DD;
s32 lbl_1_bss_D4;

void *lbl_1_data_12F8[6] = { NULL, NULL, fn_1_19190, NULL, fn_1_19C44, NULL };


#define M708_GW_MGNO (GwSystem.mgNo)

M708_MGCORE *fn_1_1910C(M708_MGCORE *core)
{
    s32 i;
    lbl_1_bss_44 = core;
    core->vtbl = lbl_1_data_12F8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_23AC8();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M708_MGCORE *fn_1_19190(M708_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_12F8;
        if (MgDataTbl[M708_GW_MGNO].type != 3) {
            M708_MGCORE *cur = lbl_1_bss_44;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_44 = NULL;
        }
        if (del > 0) {
            fn_1_C444(core);
        }
    }
    return core;
}

void fn_1_19298(M708_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M708_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_19398);
}

void fn_1_1931C(M708_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M708_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_19398);
}

/* Leave the music playing on exit. */
void fn_1_19384(void)
{
    lbl_1_bss_DD = 1;
}

void fn_1_19398(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_19A54();
        if (!lbl_1_bss_DD) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_194A8;
    }
    else {
        fn_1_1943C(lbl_1_bss_44);
    }
}

static inline u8 M708_CoreUpdate(M708_MGCORE *core)
{
    u8 done;
    ((void (*)(M708_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1943C(M708_MGCORE *core)
{
    return M708_CoreUpdate(core);
}

void fn_1_194A8(OMOBJ *obj)
{
    M708_MGCORE *core = lbl_1_bss_44;
    if (WipeCheckEnd()) {
        M708_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M708_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M708_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_DC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_195A4(s32 player)
{
    s32 *players = lbl_1_bss_44->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_19618(s32 player)
{
    s32 *players = lbl_1_bss_44->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1968C(void)
{
    M708_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_196EC(void)
{
    M708_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_1974C(void)
{
    M708_MGCORE *core = lbl_1_bss_44;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_197C8(void)
{
    M708_MGCORE *core = lbl_1_bss_44;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_D4;
    players = core->players;
    for (num = 0; num < 8; num++) {
        if (players[num] < 0) {
            break;
        }
        players[num] = players[num] | (GwPlayerConf[players[num]].grpNo << 16);
    }
    if (num == 0) {
        GMesCreate(2, 2);
        return;
    }
    for (i = 1; i < num; i++) {
        for (j = i; j >= 1 && players[j - 1] > players[j]; j--) {
            s32 tmp = players[j - 1];
            players[j - 1] = players[j];
            players[j] = tmp;
        }
    }
    for (i = 0; i < num; i++) {
        players[i] &= 0xFFFF;
    }
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            charNo[i] = -1;
        }
        else {
            charNo[i] = GwPlayerConf[players[i]].charNo;
        }
    }
    GMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3], charNo[4], charNo[5], charNo[6], charNo[7]);
}

void fn_1_199A8(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M708_MGCORE *core = lbl_1_bss_44;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_19A28(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_19A54(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_19A80(void)
{
    lbl_1_bss_DC = 1;
    omSysExitReq = 1;
}

void fn_1_19AA4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_19AA8(M708_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_23C9C(thread, 0);
    }
}

void fn_1_19B08(M708_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_23C9C(thread, 0);
    }
}

void *fn_1_19B68(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_C444(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_D0;
s32 lbl_1_bss_D8;

void fn_1_19BC4(void)
{
    lbl_1_bss_D0 = fn_1_43C(2);
    lbl_1_bss_D4 = fn_1_368(3.5);
    lbl_1_bss_D8 = fn_1_368(3.5);
}

void fn_1_19C44(M708_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */

u8 lbl_1_bss_E0;
u8 lbl_1_bss_E1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M708_ModelAttrInit(M708_MODEL *model)
{
    if (lbl_1_bss_E0) {
        fn_1_1A20C(model, 0x4000);
    }
    if (lbl_1_bss_E1) {
        fn_1_1A20C(model, 0x40000040);
        fn_1_1A20C(model, 0x40000001);
    }
}

void fn_1_19C48(M708_MODEL *model)
{
    M708_ModelAttrInit(model);
}

M708_MODEL *fn_1_19CC4(M708_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M708_ModelAttrInit(model);
    return model;
}


M708_MODEL *fn_1_19D60(M708_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_19DA4(model, dataNum);
    return model;
}

void fn_1_19DA4(M708_MODEL *model, u32 dataNum)
{
    fn_1_1A1C4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M708_ModelAttrInit(model);
}

M708_MODEL *fn_1_19E44(M708_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M708_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_19EE0(s32 type)
{
    s32 flag = 0;
    switch (type) {
        case 0:
            flag = 1;
            break;
        case 1:
            flag = 2;
            break;
        case 2:
            flag = 4;
            break;
        case 3:
            flag = 8;
            break;
        case 4:
            flag = 16;
            break;
    }
    return flag;
}

M708_MODEL *fn_1_19F4C(M708_MODEL *model, s32 charNo, s32 type)
{
    s32 flag = 0;
    switch (type) {
        case 0:
            flag = 1;
            break;
        case 1:
            flag = 2;
            break;
        case 2:
            flag = 4;
            break;
        case 3:
            flag = 8;
            break;
        case 4:
            flag = 16;
            break;
    }
    model->id = CharModelCreate(charNo, flag);
    M708_ModelAttrInit(model);
    return model;
}

M708_MODEL *fn_1_1A060(M708_MODEL *model, M708_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M708_ModelAttrInit(model);
    return model;
}

M708_MODEL *fn_1_1A110(M708_MODEL *model, M708_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M708_ModelAttrInit(model);
    return model;
}

void fn_1_1A1C4(M708_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1A20C(M708_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1A244(M708_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1A27C(M708_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1A2B0(M708_MODEL *model, M708_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1A32C(M708_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1A374(M708_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1A3BC(M708_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1A404(M708_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1A44C(M708_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1A49C(M708_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1A4D8(M708_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1A520(M708_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1A568(M708_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1A5A0(M708_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1A5D8(M708_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1A610(M708_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1A65C(M708_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1A6C4(M708_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1A708(M708_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1A74C(M708_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1A76C(M708_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1A78C(M708_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1A7F4(M708_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1A838(M708_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M708_ModelObjNames(M708_MODEL *model, M708_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_4C5C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1A884(M708_MODEL *model, M708_VECTOR *out)
{
    M708_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1A930(M708_MODEL *model, M708_VECTOR *out, char *exclude)
{
    M708_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_4AD4(&names, 1, &exclude);
    fn_1_1AAE8(model, out, &names);
    if (names.data) {
        fn_1_C444(names.data);
    }
}

M708_VECTOR *fn_1_1A9C8(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_1AA5C(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1AAE8(M708_MODEL *model, M708_VECTOR *out, M708_VECTOR *exclude)
{
    u32 i;
    M708_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_4BCC(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1AC64(M708_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M708_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_1AC94(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1ACF8(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1AD5C(M708_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_1AD8C(M708_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1ADBC(M708_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1ADF4(M708_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1AE24(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1AE88(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1AEE8(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1AF48(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M708_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_1AFDC(M708_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M708_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_1B070(M708_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_1B0C0(M708_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_1B0F8(M708_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_1B130(M708_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_1B168(M708_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_1B1E0(M708_MODEL *model)
{
    float time;
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        time = Hu3DMotionTimeGet(model->id);
    }
    else {
        time = Hu3DMotionShiftTimeGet(model->id) - 1.0f;
    }
    return time;
}

float fn_1_1B264(M708_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_1B298(M708_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_1B2CC(M708_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_1B300(M708_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_1B334(M708_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_1B368(M708_MODEL *model, float speed, u8 perSecond)
{
    float s;
    s32 i;
    if (perSecond) {
        s = 0.016666666666666666 * (60.0f * speed);
    }
    else {
        s = speed;
    }
    Hu3DMotionSpeedSet(model->id, s);
    Hu3DMotionShiftSpeedSet(model->id, s);
    for (i = 0; i < 4; i++) {
        if (Hu3DData[model->id].motIdCluster[i] >= 0) {
            Hu3DMotionClusterSpeedSet(model->id, i, s);
        }
    }
}

void fn_1_1B470(M708_MODEL *model, float speed, u8 perSecond)
{
    float s;
    if (perSecond) {
        s = 0.016666666666666666 * (60.0f * speed);
    }
    else {
        s = speed;
    }
    Hu3DMotionShapeSpeedSet(model->id, s);
}

BOOL fn_1_1B510(M708_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_1B578(M708_MODEL *model)
{
    u32 attr;
    float time;
    if (Hu3DMotionShapeIDGet(model->id) < 0) {
        return TRUE;
    }
    attr = Hu3DModelMotionAttrGet(model->id) & ~0x40000000;
    if (attr & 0x40000040) {
        return FALSE;
    }
    time = Hu3DMotionShapeTimeGet(model->id);
    if (attr & 0x40000100) {
        return time <= 0.0f;
    }
    return time >= Hu3DMotionShapeMaxTimeGet(model->id);
}

u8 fn_1_1B6A0(M708_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_1B6E4(M708_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_1B714(M708_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_1B744(M708_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_1B784(M708_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_1B7C4(M708_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_1B7F4(M708_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_1B848(void)
{
    lbl_1_bss_E0 = 1;
}

void fn_1_1B85C(void)
{
    lbl_1_bss_E1 = 1;
}


/* ---- a model with its own loaded motions (M708_MOTMODEL) ---- */
M708_MOTMODEL *fn_1_1B870(M708_MOTMODEL *mm, u32 dataNum)
{
    fn_1_19D60(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}


M708_VECTOR *fn_1_1B8DC(M708_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_1C784(vec, 0);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_VECTOR *fn_1_1B93C(M708_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1C784(vec, 0);
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_MOTMODEL *fn_1_1B994(M708_MOTMODEL *mm, M708_MODEL *src)
{
    fn_1_1A110(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}


M708_MOTMODEL *fn_1_1BA00(M708_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_1C784(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_1A1C4(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_C444(mm);
        }
    }
    return mm;
}


/* Loads a joint motion for the model and remembers it. */
void fn_1_1BA8C(M708_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M708_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_1C14C(&mm->mots, (M708_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}


void fn_1_1BB28(M708_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M708_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_1C14C(&mm->mots, (M708_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}


/* Plays the motion (loading it first if needed) unless it is already playing. */
void fn_1_1BBEC(M708_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_1BFD0(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_1A244(&mm->model, reset);
        fn_1_1A20C(&mm->model, set);
    }
}


/* Blends into the motion unless it is already playing or being blended to. */
void fn_1_1BCE0(M708_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_1BFD0(mm, dataNum);
    if (motId != target) {
        fn_1_1A20C(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}


void fn_1_1BDF4(M708_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_1BFD0(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}


void fn_1_1BE6C(M708_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_1BFD0(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_1A244(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_1A20C(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_1B130(&mm->model, fn_1_1B334(&mm->model));
    }
}


void fn_1_1BF3C(M708_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1BFD0(mm, dataNum), attr);
}


u8 fn_1_1BF78(M708_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}


/* find_if predicate: the entry for this data number. */
u8 fn_1_1BFBC(M708_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}


/* The motion id for a data number, loading the motion the first time. */
s16 fn_1_1BFD0(M708_MOTMODEL *mm, u32 dataNum)
{
    M708_MOTENT *ent = mm->mots.data;
    M708_MOTENT *end = (M708_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M708_MOTENT *, u32) = fn_1_1BFBC;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M708_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_1C14C(&mm->mots, (M708_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M708_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}


/* vector<M708_MOTENT>::insert(pos, num, value) */
void fn_1_1C14C(M708_VECTOR *vec, M708_MOTENT *pos, u32 num, M708_MOTENT *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(M708_MOTENT), 0x1FFFFFFF);
}


M708_VECTOR *fn_1_1C784(M708_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1C810(vec);
        if (vec->data != NULL) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


void fn_1_1C810(M708_VECTOR *vec)
{
    vec->size = 0;
}


/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_1C86C(M708_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_1C8E0(M708_MT *mt, u32 *key, u32 keyLen)
{
    u32 i;
    u32 j;
    u32 k;
    i = 1;
    j = 0;
    k = (keyLen < 624) ? 624 : keyLen;
    for (; k; k--) {
        mt->mt[i] = (mt->mt[i] ^ ((mt->mt[i - 1] ^ (mt->mt[i - 1] >> 30)) * 1664525)) + key[j] + j;
        i++;
        j++;
        if (i >= 624) {
            mt->mt[0] = mt->mt[623];
            i = 1;
        }
        if (j >= keyLen) {
            j = 0;
        }
    }
    for (k = 623; k; k--) {
        mt->mt[i] = (mt->mt[i] ^ ((mt->mt[i - 1] ^ (mt->mt[i - 1] >> 30)) * 1566083941)) - i;
        i++;
        if (i >= 624) {
            mt->mt[0] = mt->mt[623];
            i = 1;
        }
    }
    mt->mt[0] = 0x80000000;
}

static inline u32 M708_MTNext(M708_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_1CAA4(M708_MT *mt)
{
    return M708_MTNext(mt);
}

s32 fn_1_1CC30(M708_MT *mt)
{
    return M708_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_1CDC8(M708_MT *mt)
{
    return 2.3283064e-10f * (float)M708_MTNext(mt);
}

/* [0, 1) */
float fn_1_1CF8C(M708_MT *mt)
{
    return 2.3283064e-10f * (float)M708_MTNext(mt);
}

/* (0, 1) */
float fn_1_1D150(M708_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M708_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_1D324(M708_MT *mt)
{
    u32 a = M708_MTNext(mt) >> 5;
    u32 b = M708_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_1D69C(M708_MT *mt)
{
    return 1.1920929e-07f * (float)(M708_MTNext(mt) >> 9);
}


/* Pad number, or -1 for a computer player. */
static inline s32 M708_PlayerPad(M708_PLAYER *player)
{
    s32 pad;
    if (GwPlayerConf[player->playerNo].type != 0) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}
s16 lbl_1_data_139A = 0;

u8 lbl_1_data_1398 = TRUE;

M708_PLAYER *fn_1_1D86C(M708_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_1D92C(player, playerNo);
    fn_1_F8A0(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}


M708_PLAYER *fn_1_1D8D4(M708_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_FA3C(&player->chr, 0);
        if (del > 0) {
            fn_1_C444(player);
        }
    }
    return player;
}


void fn_1_1D92C(M708_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}


s32 fn_1_1D934(M708_PLAYER *player)
{
    s32 pad;
    if (fn_1_1D9D4(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}


s16 fn_1_1D99C(M708_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}


s16 fn_1_1D9B8(M708_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}


u8 fn_1_1D9D4(M708_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}


s16 fn_1_1DA00(M708_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}


void fn_1_1DA1C(M708_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_1398) {
        s32 no = player->playerNo;
        if (no >= 0) {
            switch (kind) {
                case 0:
                    omVibrate(no, time, 4, 4);
                    break;
                case 1:
                    omVibrate(no, time, 7, 3);
                    break;
                case 2:
                    omVibrate(no, time, 20, 0);
                    break;
            }
        }
    }
}


static const u32 lbl_1_rodata_790[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

BOOL fn_1_1DAEC(void)
{
    M708_VECTOR pads;
    s32 i;
    s32 num;
    s32 count;
    BOOL result;
    if (!GwCommon.vibrateF) {
        return FALSE;
    }
    pads.cap = 0;
    pads.size = 0;
    pads.data = NULL;
    fn_1_1E8C4(&pads, 4, (u16 *)&lbl_1_data_139A);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_1E9C0(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_C444(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_790[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_C444(pads.data);
    }
    return result;
}


M708_VECTOR *fn_1_1DCA4(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


M708_VECTOR *fn_1_1DD38(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


u16 fn_1_1DDC4(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}


u16 fn_1_1DE74(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}


u16 fn_1_1DF24(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}


float fn_1_1DFD4(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}


float fn_1_1E09C(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}


float fn_1_1E164(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}


float fn_1_1E22C(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}


float fn_1_1E2F4(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}


float fn_1_1E3BC(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}


u8 fn_1_1E484(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}


u8 fn_1_1E530(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}


u8 fn_1_1E5DC(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}


u16 fn_1_1E688(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}


u16 fn_1_1E734(M708_PLAYER *player)
{
    s32 pad = M708_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}


float fn_1_1E7E0(M708_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}


void fn_1_1E830(u8 on)
{
    lbl_1_data_1398 = on;
}


M708_VECTOR *fn_1_1E840(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_C444(vec->data);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}


void fn_1_1E8C4(M708_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M708_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_C344(2 * (num * 2));
        if (data == NULL) {
            fprintf(M708_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        while (num--) {
            *data++ = *value;
        }
    }
}


void fn_1_1E9C0(M708_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M708_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */


static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M708_MT lbl_1_bss_E8;




void fn_1_1ED70(u32 seed)
{
    fn_1_1C86C(&lbl_1_bss_E8, seed);
}

s32 fn_1_1EDA0(void)
{
    return fn_1_1CC30(&lbl_1_bss_E8);
}

/* [0, max) */
s32 fn_1_1EDC8(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_1CC30(&lbl_1_bss_E8) % max;
    }
    return value;
}

float fn_1_1EE24(void)
{
    return fn_1_1D69C(&lbl_1_bss_E8);
}

float fn_1_1EE4C(float max)
{
    return max * fn_1_1D324(&lbl_1_bss_E8);
}

float fn_1_1EE84(float min, float max)
{
    return min + (max - min) * fn_1_1CDC8(&lbl_1_bss_E8);
}

void fn_1_1EED4(void)
{
    fn_1_1C86C(&lbl_1_bss_E8, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */

