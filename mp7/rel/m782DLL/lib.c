#include "REL/m782DLL.h"
#include "REL/m782DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M782_PANINFO lbl_1_data_400[16] = { { 48, 80, 1.2f } };
M782_VOLINFO lbl_1_data_4C0 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M782_CameraGet(u16 mask)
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

static inline M782_PANINFO *M782_PanInfoGet(u16 mask)
{
    s32 i;
    M782_PANINFO *info = lbl_1_data_400;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_400;
}

static inline s32 M782_VolumeCalc(float dist)
{
    M782_VOLINFO *vol = &lbl_1_data_4C0;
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

static inline void M782_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M782_PANINFO *info = lbl_1_data_400;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M782_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M782_PANINFO *info)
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

static inline s16 M782_PanCalc(HuVecF *screen, M782_PANINFO *info)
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

static inline float M782_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M782_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M782_PanGet(u16 mask, HuVecF *pos)
{
    M782_PANINFO *info = M782_PanInfoGet(mask);
    HU3D_CAMERA *cam = M782_CameraGet(mask);
    HuVecF screen;
    M782_Project(pos, &screen, cam, info);
    return M782_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_9AC4(u16 mask)
{
    return M782_CameraGet(mask);
}

M782_PANINFO *fn_1_9B28(u16 mask)
{
    return M782_PanInfoGet(mask);
}

float fn_1_9B8C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M782_PANINFO *info)
{
    return M782_Project(pos, out, cam, info);
}

s32 fn_1_9CE0(float dist)
{
    return M782_VolumeCalc(dist);
}

s16 fn_1_9DD4(HuVecF *screen, M782_PANINFO *info)
{
    return M782_PanCalc(screen, info);
}

s32 fn_1_9EC4(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_9EEC(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_9F14(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M782_VOLINFO *vol = &lbl_1_data_4C0;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_9F40(void) { }

void fn_1_9F44(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M782_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_9FA4(s32 layout)
{
    switch (layout) {
        case 0:
            M782_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M782_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M782_PanSet(1, 48, 64, 0.6f);
            M782_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M782_PanSet(5, 48, 64, 1.2f);
            M782_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M782_PanSet(1, 48, 56, 0.3f);
            M782_PanSet(2, 56, 64, 0.3f);
            M782_PanSet(4, 64, 72, 0.3f);
            M782_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_A3CC(u16 camMask, HuVecF *pos)
{
    return M782_VolumeCalc(M782_CameraDist(camMask, pos));
}

s16 fn_1_A550(u16 mask, HuVecF *pos)
{
    return M782_PanGet(mask, pos);
}

void fn_1_A7E8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M782_PANINFO *info = M782_PanInfoGet(mask);
    HU3D_CAMERA *cam = M782_CameraGet(mask);
    HuVecF screen;
    float dist = M782_Project(pos, &screen, cam, info);
    *vol = (s16)M782_VolumeCalc(dist);
    *pan = M782_PanCalc(&screen, info);
}

s32 fn_1_ABC8(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M782_PanGet(mask, pos));
}

void fn_1_AE88(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M782_PanGet(mask, pos), delay);
}

s32 fn_1_B150(u16 mask, s32 seId, HuVecF *pos)
{
    M782_PANINFO *info = M782_PanInfoGet(mask);
    HU3D_CAMERA *cam = M782_CameraGet(mask);
    HuVecF screen;
    float dist = M782_Project(pos, &screen, cam, info);
    s32 vol = M782_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M782_PanCalc(&screen, info));
}

void fn_1_B548(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M782_PANINFO *info = M782_PanInfoGet(mask);
    HU3D_CAMERA *cam = M782_CameraGet(mask);
    HuVecF screen;
    float dist = M782_Project(pos, &screen, cam, info);
    s32 vol = M782_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M782_PanCalc(&screen, info), delay);
}

s16 fn_1_B948(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M782_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_BC18(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M782_PanGet(mask, pos));
}

BOOL fn_1_BED8(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M782_VolumeCalc(M782_CameraDist(mask, pos))) == 0;
}

void fn_1_C078(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M782_VolumeCalc(M782_CameraDist(mask, pos)));
}

void fn_1_C210(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M782_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M782_VolumeCalc(M782_CameraDist(mask, pos)));
}

BOOL fn_1_C65C(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M782_TREE *lbl_1_bss_70;


#define M782_TREE_PARENT(node) ((M782_TREENODE *)((node)->parentColor & ~1))
#define M782_TREE_RED(node) ((node)->parentColor & 1)
#define M782_TREE_END(tree) ((M782_TREENODE *)&(tree)->root)

static inline M782_TREE *M782_AnimCacheCreate(void)
{
    M782_TREE *tree = lbl_1_bss_70;
    if (tree == NULL) {
        tree = fn_1_F110(sizeof(M782_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_70 = tree;
            fn_1_E670(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M782_TreeClear(M782_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_E204(tree, tree->root);
    }
}

static inline ANIMDATA *M782_AnimCacheGet(u32 dataNum)
{
    M782_TREE *tree = lbl_1_bss_70;
    M782_TREENODE *it;
    ANIMDATA *anim;
    fn_1_E0F8(&it, tree, &dataNum);
    if (it != M782_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_DFD0(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

/* ---- Screen layout: split the screen into camera viewports (not in m702) ---- */

u16 lbl_1_bss_68; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_4D0 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_4D4 = 2; /* overlap between viewports in pixels */
float lbl_1_data_4D8 = 1.2f; /* aspect ratio */
float lbl_1_data_4DC[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */

static const s32 lbl_1_rodata_380 = 0;
static const s32 lbl_1_rodata_384 = 0;
static const s32 lbl_1_rodata_388 = 0;
static const s32 lbl_1_rodata_38C = 0;

/* Remembers the field of view of each camera in mask that has one. */
static inline void M782_CameraFovSave(u16 mask)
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
                lbl_1_data_4DC[i] = fov;
            }
        }
        bit <<= 1;
    }
}

/* Sets the perspective of each camera in mask, with its saved field of view if it has none. */
static inline void M782_CameraAspectSet(u16 mask, float aspect)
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
                fov = lbl_1_data_4DC[i];
            }
            Hu3DCameraPerspectiveSet(bit, fov, near, far, aspect);
        }
        bit <<= 1;
    }
}

static inline void M782_CameraOff(u16 mask)
{
    M782_CameraFovSave(mask);
    Hu3DCameraViewportSet(mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, 0, 0, 0, 0);
    Hu3DCameraKill(mask);
}

void fn_1_C694(u16 mask)
{
    M782_CameraOff(mask);
}

void fn_1_C7B8(u16 mask, float aspect)
{
    M782_CameraAspectSet(mask, aspect);
}

/* Widens [x0, x1] to the screen's shape for a viewport h high, or returns the aspect. */
static inline float M782_FitAspect(float *x0, float *x1, float y0, float y1)
{
    float h = y1 - y0;
    float w = *x1 - *x0;

    if (480.0f * h > 640.0f * w) {
        w = 480.0f * h / 640.0f - w;
        *x0 -= w * 0.5f;
        *x1 += w * 0.5f;
        return lbl_1_data_4D8;
    }
    return fn_1_D484(h, w);
}

float fn_1_C884(float *x0, float *x1, float y0, float y1)
{
    return M782_FitAspect(x0, x1, y0, y1);
}

/* Moves [*a, *b] inside [min, max] keeping its length where it can. */
static inline void M782_Clamp(float *a, float *b, float max, float min)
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

void fn_1_C998(float *a, float *b, float max, float min)
{
    M782_Clamp(a, b, max, min);
}

/* Gives the cameras in mask the viewport (x0, y0)-(x1, y1) in screen pixels. */
void fn_1_CB34(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M782_CameraOff(mask);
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
    aspect = lbl_1_data_4D8;
    if (lbl_1_data_4D0 & mask) {
        M782_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M782_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_68 & mask) {
        aspect = M782_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M782_CameraAspectSet(mask, aspect);
}

/* Sets the cameras for a screen layout. */
void fn_1_D2B8(s32 layout)
{
    fn_1_D588(2);
    switch (layout) {
        case 0:
            fn_1_D3B8(TRUE);
            fn_1_D474(2.057143f);
            fn_1_D430(1);
            fn_1_D450(2);
            break;
        case 1:
            fn_1_D3B8(TRUE);
            fn_1_D474(0.6333333f);
            fn_1_D430(1);
            fn_1_D450(2);
            break;
        case 2:
            fn_1_D3B8(TRUE);
            fn_1_D474(1.0857143f);
            fn_1_D430(1);
            fn_1_D450(14);
            break;
        case 3:
            fn_1_D3B8(FALSE);
            fn_1_D474(0.3f);
            fn_1_D430(1);
            fn_1_D450(14);
            break;
    }
}

void fn_1_D3B8(BOOL on)
{
    lbl_1_data_4D0 = on ? 0xFFFF : 0;
}

void fn_1_D3F4(BOOL on)
{
    lbl_1_bss_68 = on ? 0xFFFF : 0;
}

void fn_1_D430(u16 mask)
{
    lbl_1_bss_68 |= mask;
}

void fn_1_D450(u16 mask)
{
    lbl_1_bss_68 &= ~mask;
}

void fn_1_D474(float aspect)
{
    lbl_1_data_4D8 = aspect;
}

float fn_1_D484(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}

/* Splits the screen at the given x and y positions, one camera per cell. */
void fn_1_D4AC(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_CB34(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_D588(s32 overlap)
{
    lbl_1_data_4D4 = overlap;
}

s32 fn_1_D598(void)
{
    return lbl_1_data_4D4;
}

/* Two side by side at x. */
void fn_1_D5A8(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_D6F8(&x, &y, 1, 0);
}

/* Two stacked at y. */
void fn_1_D5EC(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_D6F8(&x, &y, 0, 1);
}

/* Four, split at x and y. */
void fn_1_D630(s32 x, s32 y)
{
    fn_1_D6F8(&x, &y, 1, 1);
}

void fn_1_D668(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_D6F8(xs, &y, nx, 0);
}

void fn_1_D6B0(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_D6F8(&x, ys, 0, ny);
}

/* Splits the screen at nx x positions and ny y positions, the viewports overlapping by lbl_1_data_4D4. */
void fn_1_D6F8(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_4D4 / 2;
    s32 hi = lbl_1_data_4D4 - lo;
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
            fn_1_CB34(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

M782_TREE *fn_1_D8C4(void)
{
    return M782_AnimCacheCreate();
}

M782_TREE *fn_1_D944(M782_TREE *tree, s16 del)
{
    if (tree) {
        M782_TreeClear(tree);
        if (del > 0) {
            fn_1_F210(tree);
        }
    }
    return tree;
}

void fn_1_D9C8(void)
{
    M782_TREE *tree = lbl_1_bss_70;
    if (tree) {
        M782_TreeClear(tree);
        if (tree) {
            lbl_1_bss_70 = NULL;
        }
        fn_1_F210(tree);
    }
}

ANIMDATA *fn_1_DA64(u32 dataNum)
{
    return M782_AnimCacheGet(dataNum);
}

M782_TREE *fn_1_DB24(void)
{
    return M782_AnimCacheCreate();
}

void fn_1_DBA4(void)
{
    M782_TREE *tree = lbl_1_bss_70;
    if (tree) {
        M782_TreeClear(tree);
        if (tree) {
            lbl_1_bss_70 = NULL;
        }
        fn_1_F210(tree);
    }
}

void fn_1_DC40(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M782_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_DD30(u32 dataNum)
{
    return M782_AnimCacheGet(dataNum);
}

void fn_1_DE0C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M782_AnimCacheGet(dataNum);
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

M782_TREE *fn_1_DF54(M782_TREE *tree, s16 del)
{
    if (tree) {
        M782_TreeClear(tree);
        if (del > 0) {
            fn_1_F210(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M782_TREEPAIR *fn_1_DFD0(M782_TREE *tree, u32 *key)
{
    M782_TREENODE *found = NULL;
    M782_TREENODE *parent = M782_TREE_END(tree);
    M782_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M782_TREEPAIR pair;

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
        return (M782_TREEPAIR *)&fn_1_E6B0(tree, parent, left, leftmost, &pair)->key;
    }
    return (M782_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_E0F8(M782_TREENODE **result, M782_TREE *tree, u32 *key)
{
    M782_TREENODE *node = tree->root;
    M782_TREENODE *lower = M782_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M782_TREE_END(tree) || *key < lower->key) {
        *result = M782_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_EE44(void *alloc);
void fn_1_EE48(M782_TREE *tree);
void fn_1_EE74(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_E204(M782_TREE *tree, M782_TREENODE *node)
{
    if (node->left) {
        fn_1_E204(tree, node->left);
    }
    if (node->right) {
        fn_1_E204(tree, node->right);
    }
    fn_1_EE74(fn_1_E66C(tree), &node->key);
    fn_1_EE4C(fn_1_E664(tree), node, 1);
}

void *fn_1_E664(M782_TREE *tree)
{
    return &tree->root;
}

void *fn_1_E66C(M782_TREE *tree)
{
    return tree;
}

M782_TREE *fn_1_E670(M782_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M782_TREE_END(tree);
    return tree;
}

M782_TREENODE *fn_1_E6B0(M782_TREE *tree, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair)
{
    M782_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M782_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F110(sizeof(M782_TREENODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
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
    fn_1_E818(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_E818(M782_TREENODE *x, M782_TREENODE *root)
{
    M782_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M782_TREE_RED(M782_TREE_PARENT(x))) {
        M782_TREENODE *parent = M782_TREE_PARENT(x);
        M782_TREENODE *grand = M782_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M782_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_ED20(x, &root);
                }
                M782_TREE_PARENT(x)->parentColor &= ~1;
                M782_TREE_PARENT(M782_TREE_PARENT(x))->parentColor |= 1;
                fn_1_EC58(M782_TREE_PARENT(M782_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M782_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_EC58(x, &root);
                }
                M782_TREE_PARENT(x)->parentColor &= ~1;
                M782_TREE_PARENT(M782_TREE_PARENT(x))->parentColor |= 1;
                fn_1_ED20(M782_TREE_PARENT(M782_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_EC58(M782_TREENODE *x, M782_TREENODE **root)
{
    M782_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M782_TREE_PARENT(x)->left) {
        M782_TREE_PARENT(x)->left = y;
    }
    else {
        M782_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_ED20(M782_TREENODE *x, M782_TREENODE **root)
{
    M782_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M782_TREE_PARENT(x)->left) {
        M782_TREE_PARENT(x)->left = y;
    }
    else {
        M782_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M782_TREE *fn_1_EDE8(M782_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_70 = NULL;
        if (del > 0) {
            fn_1_F210(tree);
        }
    }
    return tree;
}

void fn_1_EE44(void *alloc) { }

void fn_1_EE48(M782_TREE *tree) { }

void fn_1_EE4C(void *alloc, M782_TREENODE *node, s32 num)
{
    fn_1_F210(node);
}

void fn_1_EE74(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

static const s32 lbl_1_rodata_E0 = 2 * 0x20000; /* heap size */
static const s32 lbl_1_rodata_E4 = 0; /* heap kind */

M782_MEMMAN *lbl_1_bss_78;


static inline void *M782_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_E4) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_EE78(s32 size)
{
    return M782_HeapAlloc(size);
}

void fn_1_EEFC(void)
{
    if (lbl_1_bss_78 == NULL) {
        s32 size = lbl_1_rodata_E0;
        lbl_1_bss_78 = fn_1_F36C(M782_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_EFC8(void *ptmf)
{
    M782_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_EFF8(void *a, void *b)
{
    M782_PTMF *p = a;
    M782_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_F110(u32 size)
{
    void *ptr;
    if (lbl_1_bss_78 == NULL) {
        fn_1_EEFC();
    }
    ptr = fn_1_F55C(lbl_1_bss_78, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_F190(u32 size)
{
    void *ptr;
    if (lbl_1_bss_78 == NULL) {
        fn_1_EEFC();
    }
    ptr = fn_1_F55C(lbl_1_bss_78, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_F210(void *ptr)
{
    if (!lbl_1_bss_78) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_F3BC(lbl_1_bss_78, ptr);
}

void fn_1_F274(void *ptr)
{
    if (!lbl_1_bss_78) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_F3BC(lbl_1_bss_78, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_F2D8(M782_MEMMAN *man, M782_MEMBLOCK *block, s32 size)
{
    M782_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M782_MEMBLOCK *)((u8 *)block + size);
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

M782_MEMMAN *fn_1_F36C(void *buf, s32 size)
{
    M782_MEMMAN *man = buf;
    fn_1_F4E4(man, man + 1, size - sizeof(M782_MEMMAN));
    return man;
}

void fn_1_F3BC(M782_MEMMAN *man, void *ptr)
{
    M782_MEMBLOCK *block;
    M782_MEMBLOCK *next;
    M782_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M782_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_F4A0(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_F4A0(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_F4A0(M782_MEMMAN *man, M782_MEMBLOCK *block)
{
    M782_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_F4E4(M782_MEMMAN *man, void *start, s32 size)
{
    M782_MEMBLOCK *first = (M782_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_F55C(M782_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M782_MEMBLOCK);
    return fn_1_F2D8(man, fn_1_F5C4(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M782_MEMBLOCK *fn_1_F5C4(M782_MEMMAN *man, u32 size)
{
    M782_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M782_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_F61C(M782_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_FA00(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_F6E0(M782_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_FA00(cam, &right, &up, &back);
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
void fn_1_F938(M782_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_F9A4(M782_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_FA00(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_FA00(M782_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_FAA8(M782_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_FAFC(M782_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_FB64(cam, &world);
}

void fn_1_FB64(M782_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_FBB8(M782_CAMERA *cam)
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
void fn_1_FC4C(M782_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_FCB8(M782_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_FD70(M782_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_FDB0(M782_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_FDF0(M782_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M782_CamFitInit(M782_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M782_CamFitKill(M782_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_F210(fit->rad.data);
    }
    fn_1_11B74(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_FE28(M782_CAMERA *cam, M782_FITVIEW *view, M782_VECTOR *targets)
{
    M782_CAMFIT fit;
    float dist;
    M782_CamFitInit(&fit);
    fn_1_1033C(&fit, cam, view, targets);
    dist = fit.dist;
    M782_CamFitKill(&fit);
    return dist;
}

M782_CAMFIT *fn_1_FEF4(M782_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_F210(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_11B74(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_F210(fit);
        }
    }
    return fit;
}

M782_VECTOR *fn_1_FFC0(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_10054(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

/* As fn_1_FE28 for one target. */
float fn_1_100E0(M782_CAMERA *cam, M782_FITVIEW *view, M782_FITTARGET *target)
{
    M782_VECTOR targets;
    M782_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_110D4(&targets, 1, &target);
    M782_CamFitInit(&fit);
    fn_1_1033C(&fit, cam, view, &targets);
    dist = fit.dist;
    M782_CamFitKill(&fit);
    if (targets.data) {
        fn_1_F210(targets.data);
    }
    return dist;
}

M782_VECTOR *fn_1_1021C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_102B0(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}


void fn_1_1033C(M782_CAMFIT *fit, M782_CAMERA *cam, M782_FITVIEW *view, M782_VECTOR *targets)
{
    if (fn_1_103CC(fit, cam, targets) > 0) {
        fn_1_10594(fit, view);
        fn_1_10734(fit);
        fn_1_10A0C(fit);
        fn_1_10AE0(fit, view);
        fn_1_10DF0(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_103CC(M782_CAMFIT *fit, M782_CAMERA *cam, M782_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_11B18(&fit->pts);
    fit->rad.size = 0;
    fn_1_118F4(&fit->pts, num);
    fn_1_111CC(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M782_FITTARGET *target = ((M782_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_11300(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_2B6C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_10594(M782_CAMFIT *fit, M782_FITVIEW *view)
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
void fn_1_10734(M782_CAMFIT *fit)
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

void fn_1_10A0C(M782_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_10AE0(M782_CAMFIT *fit, M782_FITVIEW *view)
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

void fn_1_10DF0(M782_CAMFIT *fit, M782_CAMERA *cam)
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

void fn_1_10EB8(M782_FITVIEW *view)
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
void fn_1_10F4C(M782_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_10FC4(M782_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M782_VECTOR *fn_1_1101C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_11B74(vec, 0);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_1107C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_11B74(vec, 0);
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

void fn_1_110D4(M782_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M782_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_F110(2 * (num * 4));
        if (data == NULL) {
            fprintf(M782_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        for (n = num; n; n--) {
            *data++ = *(u32 *)value;
        }
    }
}

/* vector<T *>::reserve(num) */
void fn_1_111CC(M782_VECTOR *vec, u32 num)
{
    M782_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_11300(M782_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M782_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_118F4(M782_VECTOR *vec, u32 num)
{
    M782_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_11B18(M782_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_11B74(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M782_CamFromQuat(M782_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

/* ---- chara_motion.cpp ---- */


/* Motion names by the low 16 bits of their data number, for the warning in fn_1_124A4. */
char *lbl_1_data_E5C[196] = {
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




M782_CHARMODEL *fn_1_11C18(M782_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1CF3C(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M782_VECTOR *fn_1_11CA4(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_12CE8(vec, 0);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_11D04(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12CE8(vec, 0);
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_CHARMODEL *fn_1_11D5C(M782_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M782_CHARMODEL *fn_1_11DB4(M782_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M782_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_12638(chr->motions.data, (M782_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_12CE8(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1D1B4(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_F210(chr);
        }
    }
    return chr;
}

void fn_1_11EC8(M782_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1D1B4(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M782_CharMotAdd(M782_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M782_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_126B0(&chr->motions, (M782_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_11F0C(M782_CHARMODEL *chr, u32 dataNum)
{
    M782_CharMotAdd(chr, dataNum);
}

void fn_1_11F9C(M782_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M782_CharMotAdd(chr, *p);
    }
}

void fn_1_12054(M782_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_124A4(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1D234(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1D1FC(&chr->model, attr & 0x40000007);
    }
}

void fn_1_12124(M782_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_124A4(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_12214(M782_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_124A4(chr, dataNum), attr);
}

void fn_1_12250(M782_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_1228C(M782_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_122F8(M782_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_1232C(M782_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_12370(M782_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_123AC(M782_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_124A4(chr, dataNum));
}

void fn_1_12400(M782_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_12448(M782_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_12490(M782_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_124A4(M782_CHARMODEL *chr, u32 dataNum)
{
    M782_CHARMOT *begin = chr->motions.data;
    M782_CHARMOT *end = begin + chr->motions.size;
    M782_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_12490(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_E5C[dataNum & 0xFFFF]);
        M782_CharMotAdd(chr, dataNum);
        return ((M782_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_12638(M782_CHARMOT *begin, M782_CHARMOT *end, M782_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_126B0(M782_VECTOR *vec, M782_CHARMOT *pos, s32 num, M782_CHARMOT *value)
{
    M782_VectorInsert(vec, pos, num, value, sizeof(M782_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_12CE8(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12D74(vec);
        if (vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

void fn_1_12D74(M782_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_12DD0(void) { }

void fn_1_12DD4(void) { }

M782_DEBUGCAM *fn_1_12DD8(M782_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_FBB8(&dbg->cam);
    return dbg;
}

void fn_1_12E3C(M782_DEBUGCAM *dbg, s32 a, s32 b) { }

M782_CAMERA *fn_1_12E40(M782_CAMERA *dst, M782_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M782_BROADCASTER *lbl_1_bss_80;
void *lbl_1_bss_4;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1208[4] = { NULL, NULL, fn_1_13C74, NULL };
extern void *lbl_1_data_A0[];


#define M782_SET_END(set) ((M782_TREENODE *)&(set)->root)
#define M782_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M782_TREENODE *M782_TreeMin(M782_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M782_TREENODE *M782_TreeNext(M782_TREENODE *node)
{
    M782_TREENODE *parent;
    if (node->right) {
        return M782_TreeMin(node->right);
    }
    while (node != (parent = M782_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M782_TreeLink(u32 *size, M782_TREENODE **rootp, M782_TREENODE **leftmostp, M782_TREENODE *parent, u8 left,
    u8 leftmost, M782_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M782_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_E818(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M782_BroadcasterInit(M782_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M782_VECTOR empty;
    fn_1_14FBC(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_17ED4(&bc->queue, &qcomp, &empty);
    fn_1_17450(&empty, 0);
    lbl_1_bss_80 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M782_BROADCASTER *fn_1_12EA0(M782_BROADCASTER *bc)
{
    M782_BroadcasterInit(bc);
    return bc;
}

M782_EVQUEUE *fn_1_12F58(M782_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_17450(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_F210(queue);
        }
    }
    return queue;
}

M782_EVQUEUE *fn_1_12FC0(M782_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_17450(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_F210(queue);
        }
    }
    return queue;
}

M782_VECTOR *fn_1_13020(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_17450(vec, 0);
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_TREE *fn_1_13078(M782_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_14688(map, (M782_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

static inline void M782_BroadcasterKill(M782_BROADCASTER *bc)
{
    lbl_1_bss_80 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_17450(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_14688(&bc->channels, (M782_CHNODE *)bc->channels.root);
    }
}

M782_BROADCASTER *fn_1_130FC(M782_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M782_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_F210(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_131C8(M782_TREE *map, s32 ch, void *value)
{
    M782_INSRESULT result;
    M782_CHNODE *it;
    fn_1_144C4(&it, map, &ch);
    if (it == (M782_CHNODE *)M782_TREE_END(map)) {
        M782_SET set;
        M782_CHPAIR pair;
        M782_CHPAIR copy;
        M782_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1569C(&set, &comp, &alloc);
        fn_1_170F8(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_15598(&copy.set, &pair.set);
        fn_1_14E68(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_14FFC(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_14FFC(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_14FFC(&set, set.root);
        }
    }
    fn_1_1545C(&result, &it->set, &value);
}

M782_CHPAIR *fn_1_13374(M782_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_14FFC(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_F210(pair);
        }
    }
    return pair;
}

M782_CHPAIR *fn_1_13408(M782_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_14FFC(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_F210(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1349C(M782_TREE *map, void *value)
{
    M782_TREENODE *it = map->leftmost;
    M782_TREENODE *end = M782_TREE_END(map);
    while (it != end) {
        fn_1_14428(&((M782_CHNODE *)it)->set, &value);
        fn_1_145D0(&it);
    }
}

void *fn_1_1352C(void *owner)
{
    M782_BROADCASTER *bc;
    lbl_1_bss_4 = owner;
    bc = fn_1_F110(sizeof(M782_BROADCASTER));
    if (bc) {
        M782_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_13600(void *owner, s16 del)
{
    if (owner) {
        M782_BROADCASTER *bc = lbl_1_bss_80;
        if (bc) {
            M782_BroadcasterKill(bc);
            fn_1_F210(bc);
        }
        if (owner) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_F210(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_13704(void)
{
    M782_BROADCASTER *bc = lbl_1_bss_80;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_17230(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M782_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_137D4(bc, (M782_EVMSG *)event);
            fn_1_17DBC(&bc->queue);
        }
    }
}

static inline void M782_Dispatch(M782_BROADCASTER *bc, M782_EVMSG *msg)
{
    M782_CHNODE *it;
    fn_1_144C4(&it, &bc->channels, &msg->ch);
    if (it != (M782_CHNODE *)M782_TREE_END(&bc->channels) && it->set.size) {
        M782_EVFUNC func;
        M782_TREENODE *node;
        M782_TREENODE *end = M782_SET_END(&it->set);
        func.func = fn_1_1399C;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_145D0(&node)) {
            func.func((M782_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_137D4(M782_BROADCASTER *bc, M782_EVMSG *msg)
{
    M782_Dispatch(bc, msg);
}

u8 fn_1_1399C(M782_EVRECV *recv, M782_EVMSG *msg)
{
    ((void (*)(M782_EVRECV *, M782_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M782_Send(M782_EVMSG *msg, float delay)
{
    M782_BROADCASTER *bc = lbl_1_bss_80;
    if (bc) {
        if (delay > 0.0f) {
            M782_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_17E40(&bc->queue, &event);
        }
        else {
            M782_Dispatch(bc, msg);
        }
    }
}

void fn_1_139DC(M782_EVMSG *msg, float delay)
{
    M782_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M782_EVRECV *fn_1_13C58(M782_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_A0;
    recv->vtbl = lbl_1_data_1208;
    return recv;
}

M782_EVRECV *fn_1_13C74(M782_EVRECV *recv, s16 del)
{
    if (recv) {
        M782_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1208;
        bc = lbl_1_bss_80;
        if (bc) {
            fn_1_1349C(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(recv);
        }
    }
    return recv;
}

void fn_1_13D60(M782_EVRECV *recv, s32 ch)
{
    fn_1_131C8(&lbl_1_bss_80->channels, ch, recv);
}

void fn_1_13DB4(s32 ch, s32 p1, s32 p2, float delay)
{
    M782_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M782_Send(&msg, delay);
}

void fn_1_14078(s32 ch, s32 p1, float delay)
{
    M782_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M782_Send(&msg, delay);
}

M782_TREE *fn_1_14330(M782_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_14688(map, (M782_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

M782_SET *fn_1_143AC(M782_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_14FFC(set, set->root);
        }
        if (del > 0) {
            fn_1_F210(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_14428(M782_SET *set, void **value)
{
    M782_TREENODE *it;
    fn_1_156DC(&it, set, value);
    if (it == M782_SET_END(set)) {
        return 0;
    }
    fn_1_161DC(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_144C4(M782_CHNODE **result, M782_TREE *map, s32 *ch)
{
    M782_CHNODE *node = (M782_CHNODE *)map->root;
    M782_CHNODE *lower = (M782_CHNODE *)M782_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M782_CHNODE *)M782_TREE_END(map) || *ch < lower->ch) {
        *result = (M782_CHNODE *)M782_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_145D0(M782_TREENODE **it)
{
    *it = M782_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_14688(M782_TREE *map, M782_CHNODE *node)
{
    if (node->left) {
        fn_1_14688(map, node->left);
    }
    if (node->right) {
        fn_1_14688(map, node->right);
    }
    fn_1_13374((M782_CHPAIR *)&node->ch, -1);
    fn_1_F210(node);
}

void *fn_1_14E50(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_14E58(void *tree)
{
    return tree;
}

void *fn_1_14E5C(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_14E64(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_14E68(M782_INSRESULT *result, M782_TREE *map, void *pair)
{
    M782_CHPAIR *value = pair;
    M782_CHNODE *found = NULL;
    M782_CHNODE *parent = (M782_CHNODE *)M782_TREE_END(map);
    M782_CHNODE *node = (M782_CHNODE *)map->root;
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
        result->node = fn_1_157C4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_14FBC(M782_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M782_TREE_END(map);
    return map;
}

void fn_1_14FFC(M782_SET *set, M782_TREENODE *node)
{
    if (node->left) {
        fn_1_14FFC(set, node->left);
    }
    if (node->right) {
        fn_1_14FFC(set, node->right);
    }
    fn_1_F210(node);
}

/* set::insert(value) */
void fn_1_1545C(M782_INSRESULT *result, M782_SET *set, void **value)
{
    M782_TREENODE *found = NULL;
    M782_TREENODE *parent = M782_SET_END(set);
    M782_TREENODE *node = set->root;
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
        result->node = fn_1_15904(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M782_SET *fn_1_15598(M782_SET *dst, M782_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_15A50(dst, src->root);
        M782_SET_PARENT(dst->root, M782_SET_END(dst));
        dst->leftmost = M782_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M782_SET_END(dst);
    }
    return dst;
}

void *fn_1_1569C(M782_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M782_SET_END(set);
    return set;
}

/* set::find */
void fn_1_156DC(M782_TREENODE **result, M782_SET *set, void **value)
{
    M782_TREENODE *node = set->root;
    M782_TREENODE *lower = M782_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M782_SET_END(set) || (u32)*value < lower->key) {
        *result = M782_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M782_CHNODE *fn_1_157C4(M782_TREE *map, M782_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M782_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M782_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F110(sizeof(M782_CHNODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_172DC(&map->root, (M782_CHPAIR *)&node->ch, pair);
    M782_TreeLink(&map->size, &map->root, &map->leftmost, (M782_TREENODE *)parent, left, leftmost, (M782_TREENODE *)node);
    return node;
}

M782_TREENODE *fn_1_15904(M782_SET *set, M782_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M782_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M782_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F110(sizeof(M782_TREENODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M782_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M782_TREENODE *fn_1_15A50(M782_SET *set, M782_TREENODE *src)
{
    M782_TREENODE *node = fn_1_F110(sizeof(M782_TREENODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_15A50(set, src->left);
        M782_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_15A50(set, src->right);
        M782_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_16140(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1616C(M782_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_16198(M782_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_161C8(u32 *parentColor, M782_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_161DC(M782_SET *set, M782_TREENODE **it)
{
    M782_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M782_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_16318(node, set->root);
    fn_1_F210(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_16318(M782_TREENODE *z, M782_TREENODE *root)
{
    M782_TREENODE *y = z;
    M782_TREENODE *x;
    M782_TREENODE *xParent;
    M782_TREENODE *w;
    M782_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M782_TreeMin(y->right);
        x = y->right;
    }
    zParent = M782_TREE_PARENT(z);
    if (y != z) {
        M782_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M782_TREE_PARENT(y);
            if (x) {
                M782_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M782_SET_PARENT(z->right, y);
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
            M782_SET_PARENT(x, xParent);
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
    if (M782_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M782_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M782_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_ED20(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M782_TREE_RED(w->left)) && (w->right == NULL || !M782_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M782_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M782_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_EC58(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_ED20(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M782_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_EC58(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M782_TREE_RED(w->right)) && (w->left == NULL || !M782_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M782_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M782_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_ED20(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_EC58(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_170F8(void *pair, s32 ch, M782_SET *set)
{
    M782_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_15598(&p->set, set);
    return p;
}

M782_SET *fn_1_17150(M782_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_14FFC(set, set->root);
        }
        if (del > 0) {
            fn_1_F210(set);
        }
    }
    return set;
}

void *fn_1_171D4(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_F210(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_17230(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_17248(void *alloc) { }
void fn_1_1724C(void *alloc) { }
void fn_1_17250(void *alloc) { }
void fn_1_17254(void *alloc) { }
void fn_1_17258(void *alloc) { }

void fn_1_1725C(void *alloc, void *ptr)
{
    fn_1_F210(ptr);
}

void fn_1_17284(void *alloc) { }

void fn_1_17288(void *alloc, void *ptr)
{
    fn_1_F210(ptr);
}

void fn_1_172B0(void *alloc, void *pair)
{
    fn_1_13374(pair, -1);
}


void fn_1_172DC(void *alloc, M782_CHPAIR *dst, M782_CHPAIR *src)
{
    if (dst) {
        fn_1_17330(dst, src);
    }
}


void *fn_1_17330(M782_CHPAIR *dst, M782_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1737C(&dst->set, &src->set);
    return dst;
}

M782_SET *fn_1_1737C(M782_SET *dst, M782_SET *src)
{
    fn_1_15598(dst, src);
    return dst;
}

void fn_1_173B8(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_173EC(void *alloc, u32 num)
{
    void *ptr = fn_1_F110(num * sizeof(M782_TREENODE));
    if (ptr == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_17450(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_174DC(vec);
        if (vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

void fn_1_174DC(M782_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_17538(M782_VECTOR *vec, M782_EVENT *first, M782_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M782_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M782_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_F110(num * sizeof(M782_EVENT));
        if (data == NULL) {
            fprintf(M782_STDERR, "Memory allocation failure");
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

void fn_1_176B8(M782_VECTOR *vec, M782_EVENT *pos, s32 num, M782_EVENT *value)
{
    M782_VectorInsert(vec, pos, num, value, sizeof(M782_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_17DBC(M782_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M782_EVENT *data = queue->events.data;
    fn_1_180E0(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_17E40(M782_EVQUEUE *queue, M782_EVENT *event)
{
    u8 comp;
    M782_EVENT *data;
    fn_1_176B8(&queue->events, (M782_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_17FB8(data, data + queue->events.size, &comp);
}

M782_EVQUEUE *fn_1_17ED4(M782_EVQUEUE *queue, u8 *comp, M782_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M782_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_17538(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_18204(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_17FB8(M782_EVENT *first, M782_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M782_EVENT value;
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
void fn_1_180E0(M782_EVENT *first, M782_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M782_EVENT value;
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
        fn_1_1838C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_18204(M782_EVENT *first, M782_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M782_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1838C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1838C(M782_EVENT *first, s32 len, s32 hole, M782_EVENT *value, u8 *comp)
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

M782_GOBJMAN *lbl_1_bss_28;


void *lbl_1_data_12D0[4] = { NULL, NULL, fn_1_19268, NULL };

void *fn_1_18478(void *a, void *b)
{
    return b;
}

void fn_1_18480(char *msg)
{
    fprintf(M782_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */


void *lbl_1_data_1288[4] = { NULL, NULL, fn_1_18550, fn_1_186F8 };

M782_EVDISPATCH *fn_1_184BC(M782_EVDISPATCH *disp, s32 ch)
{
    M782_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_13C58(&disp->base);
    disp->base.vtbl = lbl_1_data_1288;
    tree = fn_1_F110(sizeof(M782_TREE));
    if (tree != NULL) {
        tree = fn_1_18FDC(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_13D60(&disp->base, ch);
    return disp;
}

static inline void M782_HandlersKill(M782_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_18A9C(tree, tree->root);
        }
        fn_1_F210(tree);
    }
}

M782_EVDISPATCH *fn_1_18550(M782_EVDISPATCH *disp, s16 del)
{
    M782_TREE *tree;
    M782_TREENODE *it;
    M782_TREENODE *end;
    M782_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_1288;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M782_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M782_EVHANDLER *(*)(M782_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_145D0(&it);
        }
        if (&disp->handlers != NULL) {
            M782_HandlersKill(disp->handlers);
        }
        fn_1_13C74(&disp->base, 0);
        if (del > 0) {
            fn_1_F210(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_18690(M782_EVDISPATCH *disp, M782_EVHANDLER *handler, s32 key)
{
    M782_TREEPAIR pair;
    M782_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_18F08(&result, disp->handlers, &pair);
}

void fn_1_186F8(M782_EVDISPATCH *disp, M782_EVMSG *msg)
{
    M782_TREE *tree = disp->handlers;
    M782_TREENODE *it;
    M782_TREENODE *last;
    M782_EVHANDLER *handler;

    fn_1_1896C(&it, tree, &msg->p1);
    fn_1_18A04(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M782_EVHANDLER *, M782_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_145D0(&it);
    }
}

M782_TREE **fn_1_187A0(M782_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M782_HandlersKill(*owner);
        if (del > 0) {
            fn_1_F210(owner);
        }
    }
    return owner;
}

M782_TREE *fn_1_18840(M782_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_18A9C(tree, tree->root);
        }
        if (del > 0) {
            fn_1_F210(tree);
        }
    }
    return tree;
}

void fn_1_188C4(void *alloc, M782_TREENODE *node)
{
    fn_1_F210(node);
}

void fn_1_188EC(void *alloc, M782_TREEPAIR *pair) { }

M782_TREE *fn_1_188F0(M782_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_18A9C(tree, tree->root);
        }
        if (del > 0) {
            fn_1_F210(tree);
        }
    }
    return tree;
}

/* lower_bound */
M782_TREENODE **fn_1_1896C(M782_TREENODE **result, M782_TREE *tree, s32 *key)
{
    M782_TREENODE *node = tree->root;
    M782_TREENODE *lower = M782_TREE_END(tree);

    while (node != NULL) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    *result = lower;
    return result;
}

/* upper_bound */
M782_TREENODE **fn_1_18A04(M782_TREENODE **result, M782_TREE *tree, s32 *key)
{
    M782_TREENODE *node = tree->root;
    M782_TREENODE *upper = M782_TREE_END(tree);

    while (node != NULL) {
        if (*key < (s32)node->key) {
            upper = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    *result = upper;
    return result;
}

/* Deletes node and everything below it. */
void fn_1_18A9C(M782_TREE *tree, M782_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_18A9C(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_18A9C(tree, node->right);
    }
    fn_1_188EC(fn_1_18F04(tree), (M782_TREEPAIR *)&node->key);
    fn_1_188C4(fn_1_18EFC(tree), node);
}

void *fn_1_18EFC(M782_TREE *tree)
{
    return &tree->root;
}

void *fn_1_18F04(M782_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M782_TREENODE **fn_1_18F08(M782_TREENODE **result, M782_TREE *tree, M782_TREEPAIR *pair)
{
    M782_TREENODE *parent = M782_TREE_END(tree);
    M782_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;

    while (node != NULL) {
        parent = node;
        if ((s32)pair->key < (s32)node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    *result = fn_1_1901C(tree, parent, left, leftmost, pair);
    return result;
}

M782_TREE *fn_1_18FDC(M782_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M782_TREE_END(tree);
    return tree;
}

M782_TREENODE *fn_1_1901C(M782_TREE *tree, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair)
{
    M782_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M782_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F110(sizeof(M782_TREENODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M782_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_19184(void *alloc) { }

void fn_1_19188(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M782_LISTENER *fn_1_1918C(M782_LISTENER *obj, s32 eventId)
{
    fn_1_1B720(&obj->node);
    obj->vtbl = lbl_1_data_12D0;
    obj->eventId = eventId;
    fn_1_19610(lbl_1_bss_28, obj);
    return obj;
}

M782_LISTENER *fn_1_19210(M782_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1B72C(&obj->node, 0);
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

M782_LISTENER *fn_1_19268(M782_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_12D0;
        if (obj) {
            fn_1_1B72C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

M782_GOBJMAN *fn_1_192D4(M782_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_28 = man;
    fn_1_1AAC8(&man->lists, &comp[4], &comp[5]);
    fn_1_1B0C8(&man->pre, &comp[2], &comp[3]);
    fn_1_1B0C8(&man->post, &comp[0], &comp[1]);
    return man;
}

M782_TREE *fn_1_19360(M782_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1AB08(map, map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M782_GOBJMAN *fn_1_193E4(M782_GOBJMAN *man, s16 del)
{
    if (man) {
        M782_TREENODE *it = man->lists.leftmost;
        M782_TREENODE *end = M782_TREE_END(&man->lists);
        while (it != end) {
            M782_LINKNODE *head = it->value;
            M782_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M782_LISTENER *obj = (M782_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M782_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1B72C(head2, 0);
                fn_1_F210(head2);
            }
            fn_1_145D0(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1AB08(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1AB08(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1A508(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_F210(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_19610(M782_GOBJMAN *man, M782_LISTENER *obj)
{
    M782_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1A084(&it, &man->lists, &id);
    if (it == M782_TREE_END(&man->lists)) {
        M782_LINKNODE *head = fn_1_F110(sizeof(M782_LINKNODE));
        M782_TREEPAIR pair;
        M782_INSRESULT result;
        if (head) {
            fn_1_1B720(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1A974(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1B7E4(&obj->node, it->value);
}

void fn_1_196F8(M782_LINKNODE *node)
{
    M782_LISTENER *obj = (M782_LISTENER *)node;
    ((void (*)(M782_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1972C(M782_GOBJMAN *man, M782_TREEPAIR *pair)
{
    s32 id = pair->key;
    M782_TREENODE *it;
    if (fn_1_19CE4(id)) {
        fn_1_1A3FC(&it, &man->pre, &id);
        if (it != M782_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1A190(&man->pre, &id)->value)();
        }
        fn_1_1B570(pair->value, fn_1_196F8);
        fn_1_1A3FC(&it, &man->post, &id);
        if (it != M782_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1A190(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_19898(void)
{
    M782_GOBJMAN *man = lbl_1_bss_28;
    M782_TREENODE *it = man->lists.leftmost;
    M782_TREENODE *end = M782_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1972C(man, (M782_TREEPAIR *)&it->key);
        fn_1_145D0(&it);
    }
}

static inline void M782_HookSet(M782_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1A2B8(map, &id);
    }
    else {
        M782_TREENODE *it;
        fn_1_1A3FC(&it, map, &id);
        if (it == M782_TREE_END(map)) {
            M782_TREEPAIR pair;
            M782_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1AF74(&result, map, &pair);
        }
        else {
            fn_1_1A190(map, &id)->value = func;
        }
    }
}

void fn_1_19A48(s32 id, void (*func)(void))
{
    M782_HookSet(&lbl_1_bss_28->pre, id, func);
}

void fn_1_19B50(s32 id, void (*func)(void))
{
    M782_HookSet(&lbl_1_bss_28->post, id, func);
}

static inline M782_LINKNODE *M782_ListGet(s32 id)
{
    M782_GOBJMAN *man = lbl_1_bss_28;
    M782_TREENODE *it;
    fn_1_1A084(&it, &man->lists, &id);
    if (it == M782_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M782_LINKNODE *fn_1_19C58(s32 id)
{
    return M782_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_19CE4(s32 id)
{
    M782_LINKNODE *head = M782_ListGet(id);
    M782_LINKNODE *node;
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
void fn_1_19DD8(s32 id, M782_VECTOR *out)
{
    M782_LINKNODE *head;
    M782_LINKNODE *node;
    out->size = 0;
    head = M782_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_2B6C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M782_TREE *fn_1_19F08(M782_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1AB08(map, map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

M782_TREE *fn_1_19F84(M782_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1A508(map, map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

M782_TREE *fn_1_1A008(M782_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1A508(map, map->root);
        }
        if (del > 0) {
            fn_1_F210(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M782_MapFindS32(M782_TREENODE **result, M782_TREE *map, s32 *key)
{
    M782_TREENODE *node = map->root;
    M782_TREENODE *lower = M782_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M782_TREE_END(map) || *key < (s32)lower->key) {
        *result = M782_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M782_TREENODE *M782_MapInsertPosS32(M782_TREE *map, s32 key, M782_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M782_TREENODE *found = NULL;
    M782_TREENODE *parent = M782_TREE_END(map);
    M782_TREENODE *node = map->root;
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

void fn_1_1A084(M782_TREENODE **result, M782_TREE *map, s32 *key)
{
    M782_MapFindS32(result, map, key);
}

/* operator[] */
M782_TREEPAIR *fn_1_1A190(M782_TREE *map, s32 *key)
{
    M782_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M782_TREENODE *found = M782_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M782_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M782_TREEPAIR *)&fn_1_1B270(map, parent, left, leftmost, &pair)->key;
    }
    return (M782_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1A2B8(M782_TREE *map, s32 *key)
{
    M782_TREENODE *it;
    M782_MapFindS32(&it, map, key);
    if (it == M782_TREE_END(map)) {
        return 0;
    }
    fn_1_1B3D8(map, &it);
    return 1;
}

void fn_1_1A3FC(M782_TREENODE **result, M782_TREE *map, s32 *key)
{
    M782_MapFindS32(result, map, key);
}


void fn_1_1A508(M782_TREE *map, M782_TREENODE *node)
{
    if (node->left) {
        fn_1_1A508(map, node->left);
    }
    if (node->right) {
        fn_1_1A508(map, node->right);
    }
    fn_1_F210(node);
}

void *fn_1_1A968(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1A970(void *tree)
{
    return tree;
}

void fn_1_1A974(M782_INSRESULT *result, M782_TREE *map, M782_TREEPAIR *pair)
{
    M782_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M782_TREENODE *found = M782_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1B108(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1AAC8(M782_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M782_TREE_END(map);
}

void fn_1_1AB08(M782_TREE *map, M782_TREENODE *node)
{
    if (node->left) {
        fn_1_1AB08(map, node->left);
    }
    if (node->right) {
        fn_1_1AB08(map, node->right);
    }
    fn_1_F210(node);
}

void *fn_1_1AF68(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1AF70(void *tree)
{
    return tree;
}

void fn_1_1AF74(M782_INSRESULT *result, M782_TREE *map, M782_TREEPAIR *pair)
{
    M782_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M782_TREENODE *found = M782_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1B270(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1B0C8(M782_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M782_TREE_END(map);
}

static inline M782_TREENODE *M782_MapNodeNew(M782_TREE *map, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair)
{
    M782_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M782_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F110(sizeof(M782_TREENODE));
    if (node == NULL) {
        fprintf(M782_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M782_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M782_TREENODE *fn_1_1B108(M782_TREE *map, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair)
{
    return M782_MapNodeNew(map, parent, left, leftmost, pair);
}

M782_TREENODE *fn_1_1B270(M782_TREE *map, M782_TREENODE *parent, u8 left, u8 leftmost, M782_TREEPAIR *pair)
{
    return M782_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1B3D8(M782_TREE *map, M782_TREENODE **it)
{
    M782_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M782_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_16318(node, map->root);
    fn_1_F210(node);
    map->size--;
}

void *fn_1_1B514(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1B570(M782_LINKNODE *list, void (*func)(M782_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M782_LINKNODE tmp;
        fn_1_1B720(&tmp);
        fn_1_1B814(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M782_LINKNODE *node = tmp.next;
            fn_1_1B790(node);
            fn_1_1B7E4(node, list);
            func(node);
        }
        fn_1_1B72C(&tmp, 0);
    }
}

M782_LINKNODE *fn_1_1B660(M782_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1B72C(node, 0);
        if (del > 0) {
            fn_1_F210(node);
        }
    }
    return node;
}

void fn_1_1B6B8(void *alloc) { }
void fn_1_1B6BC(void *alloc) { }
void fn_1_1B6C0(void *alloc) { }
void fn_1_1B6C4(void *alloc) { }

void fn_1_1B6C8(void *alloc, void *ptr)
{
    fn_1_F210(ptr);
}

void fn_1_1B6F0(void *alloc) { }

void fn_1_1B6F4(void *alloc, void *ptr)
{
    fn_1_F210(ptr);
}

void fn_1_1B71C(void *alloc) { }

void fn_1_1B720(M782_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M782_LINKNODE *fn_1_1B72C(M782_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_F210(node);
        }
    }
    return node;
}

void fn_1_1B790(M782_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1B7B4(M782_LINKNODE *node, M782_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1B7E4(M782_LINKNODE *node, M782_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1B814(M782_LINKNODE *src, M782_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M782_LINKNODE *first = src->next;
        M782_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1B89C(M782_LINKNODE *list, u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M782_LINKNODE *node;
        M782_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1B954(comp, list->next);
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
M782_LINKNODE *fn_1_1B954(u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *), M782_LINKNODE *list)
{
    M782_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1BFFC(&list);
    list = fn_1_1B954(comp, list);
    second = fn_1_1B954(comp, second);
    return fn_1_1C050(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M782_LINKNODE *fn_1_1BFFC(M782_LINKNODE **list)
{
    M782_LINKNODE *fast = *list;
    M782_LINKNODE *second;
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

M782_LINKNODE *fn_1_1C050(u8 (*comp)(M782_LINKNODE *, M782_LINKNODE *), M782_LINKNODE *a, M782_LINKNODE *b)
{
    M782_LINKNODE head;
    M782_LINKNODE *tail = &head;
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

M782_MGCORE *lbl_1_bss_30;
u8 lbl_1_bss_94;
u8 lbl_1_bss_95;
s32 lbl_1_bss_8C;

void *lbl_1_data_1348[6] = { NULL, NULL, fn_1_1C180, NULL, fn_1_1CC34, NULL };


#define M782_GW_MGNO (GwSystem.mgNo)

M782_MGCORE *fn_1_1C0FC(M782_MGCORE *core)
{
    s32 i;
    lbl_1_bss_30 = core;
    core->vtbl = lbl_1_data_1348;
    core->timer = 0;
    core->retVal = 1;
    fn_1_223C4();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M782_MGCORE *fn_1_1C180(M782_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1348;
        if (MgDataTbl[M782_GW_MGNO].type != 3) {
            M782_MGCORE *cur = lbl_1_bss_30;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_F210(core);
        }
    }
    return core;
}

void fn_1_1C288(M782_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M782_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1C388);
}

void fn_1_1C30C(M782_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M782_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1C388);
}

/* Leave the music playing on exit. */
void fn_1_1C374(void)
{
    lbl_1_bss_95 = 1;
}

void fn_1_1C388(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1CA44();
        if (!lbl_1_bss_95) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1C498;
    }
    else {
        fn_1_1C42C(lbl_1_bss_30);
    }
}

static inline u8 M782_CoreUpdate(M782_MGCORE *core)
{
    u8 done;
    ((void (*)(M782_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1C42C(M782_MGCORE *core)
{
    return M782_CoreUpdate(core);
}

void fn_1_1C498(OMOBJ *obj)
{
    M782_MGCORE *core = lbl_1_bss_30;
    if (WipeCheckEnd()) {
        M782_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M782_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M782_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_94) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1C594(s32 player)
{
    s32 *players = lbl_1_bss_30->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1C608(s32 player)
{
    s32 *players = lbl_1_bss_30->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1C67C(void)
{
    M782_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1C6DC(void)
{
    M782_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1C73C(void)
{
    M782_MGCORE *core = lbl_1_bss_30;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1C7B8(void)
{
    M782_MGCORE *core = lbl_1_bss_30;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_8C;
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

void fn_1_1C998(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M782_MGCORE *core = lbl_1_bss_30;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1CA18(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1CA44(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1CA70(void)
{
    lbl_1_bss_94 = 1;
    omSysExitReq = 1;
}

void fn_1_1CA94(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1CA98(M782_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_22598(thread, 0);
    }
}

void fn_1_1CAF8(M782_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_22598(thread, 0);
    }
}

void *fn_1_1CB58(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_88;
s32 lbl_1_bss_90;

void fn_1_1CBB4(void)
{
    lbl_1_bss_88 = fn_1_232C(2);
    lbl_1_bss_8C = fn_1_2318(3.5);
    lbl_1_bss_90 = fn_1_2318(3.5);
}

void fn_1_1CC34(M782_MGCORE *core) { }

u8 lbl_1_bss_98;
u8 lbl_1_bss_99;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M782_ModelAttrInit(M782_MODEL *model)
{
    if (lbl_1_bss_98) {
        fn_1_1D1FC(model, 0x4000);
    }
    if (lbl_1_bss_99) {
        fn_1_1D1FC(model, 0x40000040);
        fn_1_1D1FC(model, 0x40000001);
    }
}

void fn_1_1CC38(M782_MODEL *model)
{
    M782_ModelAttrInit(model);
}

M782_MODEL *fn_1_1CCB4(M782_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M782_ModelAttrInit(model);
    return model;
}


M782_MODEL *fn_1_1CD50(M782_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1CD94(model, dataNum);
    return model;
}

void fn_1_1CD94(M782_MODEL *model, u32 dataNum)
{
    fn_1_1D1B4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M782_ModelAttrInit(model);
}

M782_MODEL *fn_1_1CE34(M782_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M782_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1CED0(s32 type)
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

M782_MODEL *fn_1_1CF3C(M782_MODEL *model, s32 charNo, s32 type)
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
    M782_ModelAttrInit(model);
    return model;
}

M782_MODEL *fn_1_1D050(M782_MODEL *model, M782_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M782_ModelAttrInit(model);
    return model;
}

M782_MODEL *fn_1_1D100(M782_MODEL *model, M782_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M782_ModelAttrInit(model);
    return model;
}

void fn_1_1D1B4(M782_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1D1FC(M782_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1D234(M782_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1D26C(M782_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1D2A0(M782_MODEL *model, M782_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1D31C(M782_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1D364(M782_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1D3AC(M782_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1D3F4(M782_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1D43C(M782_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1D48C(M782_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1D4C8(M782_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1D510(M782_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1D558(M782_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1D590(M782_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1D5C8(M782_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1D600(M782_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1D64C(M782_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_1D6B4(M782_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1D6F8(M782_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1D73C(M782_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1D75C(M782_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1D77C(M782_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1D7E4(M782_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1D828(M782_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M782_ModelObjNames(M782_MODEL *model, M782_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_2B6C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1D874(M782_MODEL *model, M782_VECTOR *out)
{
    M782_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1D920(M782_MODEL *model, M782_VECTOR *out, char *exclude)
{
    M782_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_110D4(&names, 1, &exclude);
    fn_1_1DAD8(model, out, &names);
    if (names.data) {
        fn_1_F210(names.data);
    }
}

M782_VECTOR *fn_1_1D9B8(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_1DA4C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1DAD8(M782_MODEL *model, M782_VECTOR *out, M782_VECTOR *exclude)
{
    u32 i;
    M782_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_1E860(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1DC54(M782_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M782_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_1DC84(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1DCE8(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1DD4C(M782_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_1DD7C(M782_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1DDAC(M782_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1DDE4(M782_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1DE14(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1DE78(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1DED8(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1DF38(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M782_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_1DFCC(M782_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M782_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_1E060(M782_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_1E0B0(M782_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_1E0E8(M782_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_1E120(M782_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_1E158(M782_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_1E1D0(M782_MODEL *model)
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

float fn_1_1E254(M782_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_1E288(M782_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_1E2BC(M782_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_1E2F0(M782_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_1E324(M782_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_1E358(M782_MODEL *model, float speed, u8 perSecond)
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

void fn_1_1E460(M782_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_1E500(M782_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_1E568(M782_MODEL *model)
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

u8 fn_1_1E690(M782_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_1E6D4(M782_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_1E704(M782_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_1E734(M782_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_1E774(M782_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_1E7B4(M782_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_1E7E4(M782_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_1E838(void)
{
    lbl_1_bss_98 = 1;
}

void fn_1_1E84C(void)
{
    lbl_1_bss_99 = 1;
}

/* vector<char *>::erase */
char **fn_1_1E860(M782_VECTOR *vec, char **pos)
{
    char **end = (char **)vec->data + vec->size;
    if (end - pos - 1) {
        char **dst = pos;
        char **src = pos + 1;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size--;
    return pos;
}

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_770[2] = { 0, 0x9908B0DF };

void fn_1_1E8F0(M782_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_1E964(M782_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M782_MTNext(M782_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_770[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_770[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_770[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_1EB28(M782_MT *mt)
{
    return M782_MTNext(mt);
}

s32 fn_1_1ECB4(M782_MT *mt)
{
    return M782_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_1EE4C(M782_MT *mt)
{
    return 2.3283064e-10f * (float)M782_MTNext(mt);
}

/* [0, 1) */
float fn_1_1F010(M782_MT *mt)
{
    return 2.3283064e-10f * (float)M782_MTNext(mt);
}

/* (0, 1) */
float fn_1_1F1D4(M782_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M782_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_1F3A8(M782_MT *mt)
{
    u32 a = M782_MTNext(mt) >> 5;
    u32 b = M782_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_1F720(M782_MT *mt)
{
    return 1.1920929e-07f * (float)(M782_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


M782_PLAYER *fn_1_1F8F0(M782_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_1F9B0(player, playerNo);
    fn_1_11C18(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M782_PLAYER *fn_1_1F958(M782_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_11DB4(&player->chr, 0);
        if (del > 0) {
            fn_1_F210(player);
        }
    }
    return player;
}

void fn_1_1F9B0(M782_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}


/* Pad number, or -1 for a computer player. */
static inline s32 M782_PlayerPad(M782_PLAYER *player)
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

s32 fn_1_1F9B8(M782_PLAYER *player)
{
    s32 pad;
    if (fn_1_1FA58(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_1FA20(M782_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_1FA3C(M782_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_1FA58(M782_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_1FA84(M782_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

u8 lbl_1_data_13B0 = TRUE;
s16 lbl_1_data_13B2 = 0;

void fn_1_1FAA0(M782_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_13B0) {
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


static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */
BOOL fn_1_1FB70(void)
{
    M782_VECTOR pads;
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
    fn_1_20948(&pads, 4, (u16 *)&lbl_1_data_13B2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_20A44(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_F210(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_7A8[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_F210(pads.data);
    }
    return result;
}

M782_VECTOR *fn_1_1FD28(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_1FDBC(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

u16 fn_1_1FE48(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_1FEF8(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_1FFA8(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_20058(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_20120(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_201E8(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_202B0(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_20378(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_20440(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_20508(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_205B4(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_20660(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_2070C(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_207B8(M782_PLAYER *player)
{
    s32 pad = M782_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_20864(M782_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_208B4(u8 on)
{
    lbl_1_data_13B0 = on;
}

M782_VECTOR *fn_1_208C4(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_F210(vec->data);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

/* vector<u16>(num, value) */
void fn_1_20948(M782_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M782_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_F110(2 * (num * 2));
        if (data == NULL) {
            fprintf(M782_STDERR, "Memory allocation failure");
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

void fn_1_20A44(M782_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M782_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* ---- random.cpp ---- */

M782_MT lbl_1_bss_A0;

void fn_1_20DF4(u32 seed)
{
    fn_1_1E8F0(&lbl_1_bss_A0, seed);
}

s32 fn_1_20E24(void)
{
    return fn_1_1ECB4(&lbl_1_bss_A0);
}

/* [0, max) */
s32 fn_1_20E4C(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_1ECB4(&lbl_1_bss_A0) % max;
    }
    return value;
}

float fn_1_20EA8(void)
{
    return fn_1_1F720(&lbl_1_bss_A0);
}

float fn_1_20ED0(float max)
{
    return max * fn_1_1F3A8(&lbl_1_bss_A0);
}

float fn_1_20F08(float min, float max)
{
    return min + (max - min) * fn_1_1EE4C(&lbl_1_bss_A0);
}

void fn_1_20F58(void)
{
    fn_1_1E8F0(&lbl_1_bss_A0, 5489);
}
