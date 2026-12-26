#include "REL/m783DLL.h"
#include "REL/m783DLL_vec.h"

extern float lbl_1_data_698;
extern float lbl_1_data_69C[16];

static inline void M783_CameraFovSave(u16 mask)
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
                lbl_1_data_69C[i] = fov;
            }
        }
        bit <<= 1;
    }
}

static inline void M783_CameraAspectSet(u16 mask, float aspect)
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
                fov = lbl_1_data_69C[i];
            }
            Hu3DCameraPerspectiveSet(bit, fov, near, far, aspect);
        }
        bit <<= 1;
    }
}

static inline void M783_CameraOff(u16 mask)
{
    M783_CameraFovSave(mask);
    Hu3DCameraViewportSet(mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, 0, 0, 0, 0);
    Hu3DCameraKill(mask);
}

static inline float M783_FitAspect(float *x0, float *x1, float y0, float y1)
{
    float h = y1 - y0;
    float w = *x1 - *x0;

    if (480.0f * h > 640.0f * w) {
        w = 480.0f * h / 640.0f - w;
        *x0 -= w * 0.5f;
        *x1 += w * 0.5f;
        return lbl_1_data_698;
    }
    return fn_1_12D78(h, w);
}

static inline void M783_Clamp(float *a, float *b, float max, float min)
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


static inline s16 M783_CharMotAdd(M783_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M783_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_181B4(&chr->motions, (M783_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M783_PANINFO lbl_1_data_5C0[16] = { { 48, 80, 1.2f } };
M783_VOLINFO lbl_1_data_680 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M783_CameraGet(u16 mask)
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

static inline M783_PANINFO *M783_PanInfoGet(u16 mask)
{
    s32 i;
    M783_PANINFO *info = lbl_1_data_5C0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_5C0;
}

static inline s32 M783_VolumeCalc(float dist)
{
    M783_VOLINFO *vol = &lbl_1_data_680;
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

static inline void M783_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M783_PANINFO *info = lbl_1_data_5C0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M783_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M783_PANINFO *info)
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

static inline s16 M783_PanCalc(HuVecF *screen, M783_PANINFO *info)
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

static inline float M783_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M783_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M783_PanGet(u16 mask, HuVecF *pos)
{
    M783_PANINFO *info = M783_PanInfoGet(mask);
    HU3D_CAMERA *cam = M783_CameraGet(mask);
    HuVecF screen;
    M783_Project(pos, &screen, cam, info);
    return M783_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_F3B8(u16 mask)
{
    return M783_CameraGet(mask);
}

M783_PANINFO *fn_1_F41C(u16 mask)
{
    return M783_PanInfoGet(mask);
}

float fn_1_F480(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M783_PANINFO *info)
{
    return M783_Project(pos, out, cam, info);
}

s32 fn_1_F5D4(float dist)
{
    return M783_VolumeCalc(dist);
}

s16 fn_1_F6C8(HuVecF *screen, M783_PANINFO *info)
{
    return M783_PanCalc(screen, info);
}

s32 fn_1_F7B8(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_F7E0(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_F808(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M783_VOLINFO *vol = &lbl_1_data_680;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_F834(void) { }

void fn_1_F838(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M783_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_F898(s32 layout)
{
    switch (layout) {
        case 0:
            M783_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M783_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M783_PanSet(1, 48, 64, 0.6f);
            M783_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M783_PanSet(5, 48, 64, 1.2f);
            M783_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M783_PanSet(1, 48, 56, 0.3f);
            M783_PanSet(2, 56, 64, 0.3f);
            M783_PanSet(4, 64, 72, 0.3f);
            M783_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_FCC0(u16 camMask, HuVecF *pos)
{
    return M783_VolumeCalc(M783_CameraDist(camMask, pos));
}

s16 fn_1_FE44(u16 mask, HuVecF *pos)
{
    return M783_PanGet(mask, pos);
}

void fn_1_100DC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M783_PANINFO *info = M783_PanInfoGet(mask);
    HU3D_CAMERA *cam = M783_CameraGet(mask);
    HuVecF screen;
    float dist = M783_Project(pos, &screen, cam, info);
    *vol = (s16)M783_VolumeCalc(dist);
    *pan = M783_PanCalc(&screen, info);
}

s32 fn_1_104BC(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M783_PanGet(mask, pos));
}

void fn_1_1077C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M783_PanGet(mask, pos), delay);
}

s32 fn_1_10A44(u16 mask, s32 seId, HuVecF *pos)
{
    M783_PANINFO *info = M783_PanInfoGet(mask);
    HU3D_CAMERA *cam = M783_CameraGet(mask);
    HuVecF screen;
    float dist = M783_Project(pos, &screen, cam, info);
    s32 vol = M783_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M783_PanCalc(&screen, info));
}

void fn_1_10E3C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M783_PANINFO *info = M783_PanInfoGet(mask);
    HU3D_CAMERA *cam = M783_CameraGet(mask);
    HuVecF screen;
    float dist = M783_Project(pos, &screen, cam, info);
    s32 vol = M783_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M783_PanCalc(&screen, info), delay);
}

s16 fn_1_1123C(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M783_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_1150C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M783_PanGet(mask, pos));
}

BOOL fn_1_117CC(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M783_VolumeCalc(M783_CameraDist(mask, pos))) == 0;
}

void fn_1_1196C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M783_VolumeCalc(M783_CameraDist(mask, pos)));
}

void fn_1_11B04(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M783_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M783_VolumeCalc(M783_CameraDist(mask, pos)));
}

BOOL fn_1_11F50(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M783_TREE *lbl_1_bss_160;


#define M783_TREE_PARENT(node) ((M783_TREENODE *)((node)->parentColor & ~1))
#define M783_TREE_RED(node) ((node)->parentColor & 1)
#define M783_TREE_END(tree) ((M783_TREENODE *)&(tree)->root)

static inline M783_TREE *M783_AnimCacheCreate(void)
{
    M783_TREE *tree = lbl_1_bss_160;
    if (tree == NULL) {
        tree = fn_1_14A8C(sizeof(M783_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_160 = tree;
            fn_1_13F64(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M783_TreeClear(M783_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_13AF8(tree, tree->root);
    }
}

static inline ANIMDATA *M783_AnimCacheGet(u32 dataNum)
{
    M783_TREE *tree = lbl_1_bss_160;
    M783_TREENODE *it;
    ANIMDATA *anim;
    fn_1_139EC(&it, tree, &dataNum);
    if (it != M783_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_138C4(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























u16 lbl_1_bss_158; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_690 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_694 = 2; /* overlap between viewports in pixels */
float lbl_1_data_698 = 1.2f; /* aspect ratio */
float lbl_1_data_69C[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */

void fn_1_11F88(u16 mask)
{
    M783_CameraOff(mask);
}

void fn_1_120AC(u16 mask, float aspect)
{
    M783_CameraAspectSet(mask, aspect);
}

float fn_1_12178(float *x0, float *x1, float y0, float y1)
{
    return M783_FitAspect(x0, x1, y0, y1);
}

void fn_1_1228C(float *a, float *b, float max, float min)
{
    M783_Clamp(a, b, max, min);
}

void fn_1_12428(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M783_CameraOff(mask);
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
    aspect = lbl_1_data_698;
    if (lbl_1_data_690 & mask) {
        M783_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M783_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_158 & mask) {
        aspect = M783_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M783_CameraAspectSet(mask, aspect);
}

void fn_1_12BAC(s32 layout)
{
    fn_1_12E7C(2);
    switch (layout) {
        case 0:
            fn_1_12CAC(TRUE);
            fn_1_12D68(2.057143f);
            fn_1_12D24(1);
            fn_1_12D44(2);
            break;
        case 1:
            fn_1_12CAC(TRUE);
            fn_1_12D68(0.6333333f);
            fn_1_12D24(1);
            fn_1_12D44(2);
            break;
        case 2:
            fn_1_12CAC(TRUE);
            fn_1_12D68(1.0857143f);
            fn_1_12D24(1);
            fn_1_12D44(14);
            break;
        case 3:
            fn_1_12CAC(FALSE);
            fn_1_12D68(0.3f);
            fn_1_12D24(1);
            fn_1_12D44(14);
            break;
    }
}

void fn_1_12CAC(BOOL on)
{
    lbl_1_data_690 = on ? 0xFFFF : 0;
}

void fn_1_12CE8(BOOL on)
{
    lbl_1_bss_158 = on ? 0xFFFF : 0;
}

void fn_1_12D24(u16 mask)
{
    lbl_1_bss_158 |= mask;
}

void fn_1_12D44(u16 mask)
{
    lbl_1_bss_158 &= ~mask;
}

void fn_1_12D68(float aspect)
{
    lbl_1_data_698 = aspect;
}

float fn_1_12D78(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}

void fn_1_12DA0(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_12428(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_12E7C(s32 overlap)
{
    lbl_1_data_694 = overlap;
}

s32 fn_1_12E8C(void)
{
    return lbl_1_data_694;
}

void fn_1_12E9C(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_12FEC(&x, &y, 1, 0);
}

void fn_1_12EE0(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_12FEC(&x, &y, 0, 1);
}

void fn_1_12F24(s32 x, s32 y)
{
    fn_1_12FEC(&x, &y, 1, 1);
}

void fn_1_12F5C(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_12FEC(xs, &y, nx, 0);
}

void fn_1_12FA4(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_12FEC(&x, ys, 0, ny);
}

void fn_1_12FEC(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_694 / 2;
    s32 hi = lbl_1_data_694 - lo;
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
            fn_1_12428(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

M783_TREE *fn_1_131B8(void)
{
    return M783_AnimCacheCreate();
}

M783_TREE *fn_1_13238(M783_TREE *tree, s16 del)
{
    if (tree) {
        M783_TreeClear(tree);
        if (del > 0) {
            fn_1_14B8C(tree);
        }
    }
    return tree;
}

void fn_1_132BC(void)
{
    M783_TREE *tree = lbl_1_bss_160;
    if (tree) {
        M783_TreeClear(tree);
        if (tree) {
            lbl_1_bss_160 = NULL;
        }
        fn_1_14B8C(tree);
    }
}

ANIMDATA *fn_1_13358(u32 dataNum)
{
    return M783_AnimCacheGet(dataNum);
}

M783_TREE *fn_1_13418(void)
{
    return M783_AnimCacheCreate();
}

void fn_1_13498(void)
{
    M783_TREE *tree = lbl_1_bss_160;
    if (tree) {
        M783_TreeClear(tree);
        if (tree) {
            lbl_1_bss_160 = NULL;
        }
        fn_1_14B8C(tree);
    }
}

void fn_1_13534(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M783_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_13624(u32 dataNum)
{
    return M783_AnimCacheGet(dataNum);
}

void fn_1_13700(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M783_AnimCacheGet(dataNum);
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

M783_TREE *fn_1_13848(M783_TREE *tree, s16 del)
{
    if (tree) {
        M783_TreeClear(tree);
        if (del > 0) {
            fn_1_14B8C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M783_TREEPAIR *fn_1_138C4(M783_TREE *tree, u32 *key)
{
    M783_TREENODE *found = NULL;
    M783_TREENODE *parent = M783_TREE_END(tree);
    M783_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M783_TREEPAIR pair;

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
        return (M783_TREEPAIR *)&fn_1_13FA4(tree, parent, left, leftmost, &pair)->key;
    }
    return (M783_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_139EC(M783_TREENODE **result, M783_TREE *tree, u32 *key)
{
    M783_TREENODE *node = tree->root;
    M783_TREENODE *lower = M783_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M783_TREE_END(tree) || *key < lower->key) {
        *result = M783_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1473C(M783_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_13AF8(M783_TREE *tree, M783_TREENODE *node)
{
    if (node->left) {
        fn_1_13AF8(tree, node->left);
    }
    if (node->right) {
        fn_1_13AF8(tree, node->right);
    }
    fn_1_14768(fn_1_13F60(tree), &node->key);
    fn_1_14740(fn_1_13F58(tree), node, 1);
}

void *fn_1_13F58(M783_TREE *tree)
{
    return &tree->root;
}

void *fn_1_13F60(M783_TREE *tree)
{
    return tree;
}

M783_TREE *fn_1_13F64(M783_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M783_TREE_END(tree);
    return tree;
}

M783_TREENODE *fn_1_13FA4(M783_TREE *tree, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair)
{
    M783_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M783_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14A8C(sizeof(M783_TREENODE));
    if (node == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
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
    fn_1_1410C(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}




void fn_1_1410C(M783_TREENODE *x, M783_TREENODE *root)
{
    M783_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M783_TREE_RED(M783_TREE_PARENT(x))) {
        M783_TREENODE *parent = M783_TREE_PARENT(x);
        M783_TREENODE *grand = M783_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M783_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_14614(x, &root);
                }
                M783_TREE_PARENT(x)->parentColor &= ~1;
                M783_TREE_PARENT(M783_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1454C(M783_TREE_PARENT(M783_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M783_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1454C(x, &root);
                }
                M783_TREE_PARENT(x)->parentColor &= ~1;
                M783_TREE_PARENT(M783_TREE_PARENT(x))->parentColor |= 1;
                fn_1_14614(M783_TREE_PARENT(M783_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

void fn_1_1454C(M783_TREENODE *x, M783_TREENODE **root)
{
    M783_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M783_TREE_PARENT(x)->left) {
        M783_TREE_PARENT(x)->left = y;
    }
    else {
        M783_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

void fn_1_14614(M783_TREENODE *x, M783_TREENODE **root)
{
    M783_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M783_TREE_PARENT(x)->left) {
        M783_TREE_PARENT(x)->left = y;
    }
    else {
        M783_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M783_TREE *fn_1_146DC(M783_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_160 = NULL;
        if (del > 0) {
            fn_1_14B8C(tree);
        }
    }
    return tree;
}

void fn_1_14738(void *alloc) { }

void fn_1_1473C(M783_TREE *tree) { }

void fn_1_14740(void *alloc, M783_TREENODE *node, s32 num)
{
    fn_1_14B8C(node);
}

void fn_1_14768(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_1B0; /* heap size (game rodata) */
const s32 lbl_1_rodata_710 = 1; /* heap kind */

M783_MEMMAN *lbl_1_bss_168;


static inline void *M783_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_710) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1476C(s32 size)
{
    return M783_HeapAlloc(size);
}

void fn_1_147F0(void)
{
    if (lbl_1_bss_168 == NULL) {
        s32 size = lbl_1_rodata_1B0;
        lbl_1_bss_168 = fn_1_14CE8(M783_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M783_DTORLINK *lbl_1_bss_170;

void fn_1_148BC(void *obj, void (*dtor)(void *, s32), M783_DTORLINK *link)
{
    link->next = lbl_1_bss_170;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_170 = link;
}

/* __destroy_global_chain */
void fn_1_148E4(void)
{
    M783_DTORLINK *link;
    while ((link = lbl_1_bss_170) != NULL) {
        lbl_1_bss_170 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_14944(void *ptmf)
{
    M783_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_14974(void *a, void *b)
{
    M783_PTMF *p = a;
    M783_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_14A8C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_168 == NULL) {
        fn_1_147F0();
    }
    ptr = fn_1_14ED8(lbl_1_bss_168, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_14B0C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_168 == NULL) {
        fn_1_147F0();
    }
    ptr = fn_1_14ED8(lbl_1_bss_168, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_14B8C(void *ptr)
{
    if (!lbl_1_bss_168) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_14D38(lbl_1_bss_168, ptr);
}

void fn_1_14BF0(void *ptr)
{
    if (!lbl_1_bss_168) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_14D38(lbl_1_bss_168, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_14C54(M783_MEMMAN *man, M783_MEMBLOCK *block, s32 size)
{
    M783_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M783_MEMBLOCK *)((u8 *)block + size);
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

M783_MEMMAN *fn_1_14CE8(void *buf, s32 size)
{
    M783_MEMMAN *man = buf;
    fn_1_14E60(man, man + 1, size - sizeof(M783_MEMMAN));
    return man;
}

void fn_1_14D38(M783_MEMMAN *man, void *ptr)
{
    M783_MEMBLOCK *block;
    M783_MEMBLOCK *next;
    M783_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M783_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_14E1C(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_14E1C(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_14E1C(M783_MEMMAN *man, M783_MEMBLOCK *block)
{
    M783_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_14E60(M783_MEMMAN *man, void *start, s32 size)
{
    M783_MEMBLOCK *first = (M783_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_14ED8(M783_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M783_MEMBLOCK);
    return fn_1_14C54(man, fn_1_14F40(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M783_MEMBLOCK *fn_1_14F40(M783_MEMMAN *man, u32 size)
{
    M783_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M783_MEMBLOCK *block = *link;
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
void fn_1_14F98(M783_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1537C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1505C(M783_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1537C(cam, &right, &up, &back);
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
void fn_1_152B4(M783_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_15320(M783_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1537C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1537C(M783_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_15424(M783_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_15478(M783_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_154E0(cam, &world);
}

void fn_1_154E0(M783_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_15534(M783_CAMERA *cam)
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
void fn_1_155C8(M783_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_15634(M783_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_156EC(M783_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1572C(M783_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1576C(M783_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M783_CamFitInit(M783_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M783_CamFitKill(M783_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_14B8C(fit->rad.data);
    }
    fn_1_4A20(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_157A4(M783_CAMERA *cam, M783_FITVIEW *view, M783_VECTOR *targets)
{
    M783_CAMFIT fit;
    float dist;
    M783_CamFitInit(&fit);
    fn_1_15B98(&fit, cam, view, targets);
    dist = fit.dist;
    M783_CamFitKill(&fit);
    return dist;
}

M783_CAMFIT *fn_1_15870(M783_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_14B8C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_4A20(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_14B8C(fit);
        }
    }
    return fit;
}

M783_VECTOR *fn_1_1593C(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_159D0(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

/* As fn_1_157A4 for one target. */
float fn_1_15A5C(M783_CAMERA *cam, M783_FITVIEW *view, M783_FITTARGET *target)
{
    M783_VECTOR targets;
    M783_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_9370(&targets, 1, &target);
    M783_CamFitInit(&fit);
    fn_1_15B98(&fit, cam, view, &targets);
    dist = fit.dist;
    M783_CamFitKill(&fit);
    if (targets.data) {
        fn_1_14B8C(targets.data);
    }
    return dist;
}




void fn_1_15B98(M783_CAMFIT *fit, M783_CAMERA *cam, M783_FITVIEW *view, M783_VECTOR *targets)
{
    if (fn_1_15C28(fit, cam, targets) > 0) {
        fn_1_15DF0(fit, view);
        fn_1_15F90(fit);
        fn_1_16268(fit);
        fn_1_1633C(fit, view);
        fn_1_1664C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_15C28(M783_CAMFIT *fit, M783_CAMERA *cam, M783_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_4AAC(&fit->pts);
    fit->rad.size = 0;
    fn_1_16878(&fit->pts, num);
    fn_1_3E90(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M783_FITTARGET *target = ((M783_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_4470(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_1538(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_15DF0(M783_CAMFIT *fit, M783_FITVIEW *view)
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
void fn_1_15F90(M783_CAMFIT *fit)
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

void fn_1_16268(M783_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1633C(M783_CAMFIT *fit, M783_FITVIEW *view)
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

void fn_1_1664C(M783_CAMFIT *fit, M783_CAMERA *cam)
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

void fn_1_16714(M783_FITVIEW *view)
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
void fn_1_167A8(M783_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_16820(M783_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}


void fn_1_16878(M783_VECTOR *vec, u32 num)
{
    M783_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

/* ---- camera_ut1.cpp ---- */

static inline void M783_CamFromQuat(M783_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_16A9C(M783_CAMERA *cam, M783_CAMQUAT *src)
{
    M783_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_16B3C(M783_CAMERA *cam, M783_CAMQUAT *dst)
{
    Mtx m;
    fn_1_15424(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_16BA0(M783_CAMERA *cam, M783_CAMQUAT *a, M783_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M783_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_16CB0(M783_CAMERA *cam, M783_CAMERA *a, M783_CAMERA *b, float t)
{
    Mtx m;
    M783_CAMQUAT qa;
    M783_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_15424(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_15424(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M783_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M783_TAGPT) ---- */
M783_TAGPT *lbl_1_bss_178;

M783_TAGPT *fn_1_16E20(M783_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_17288(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M783_TAGPT *fn_1_16E98(M783_TAGPT *pt, M783_TAGPT *src)
{
    fn_1_1700C(pt, src);
    fn_1_17288(pt);
    return pt;
}

M783_TAGPT *fn_1_16EDC(M783_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_17288(pt);
    return pt;
}

M783_TAGPT *fn_1_16F70(M783_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_17288(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_1700C(M783_TAGPT *pt, M783_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_17074(M783_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_17098(M783_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M783_TAGPT *fn_1_170B4(M783_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_172A8(pt);
        if (del > 0) {
            fn_1_14B8C(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_17108(M783_VECTOR *out, s32 id)
{
    M783_TAGPT *pt;
    for (pt = lbl_1_bss_178; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M783_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_171C8(M783_VECTOR *out, s32 id)
{
    M783_TAGPT *pt;
    for (pt = lbl_1_bss_178; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M783_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_17288(M783_TAGPT *pt)
{
    pt->next = lbl_1_bss_178;
    lbl_1_bss_178 = pt;
}

void fn_1_172A8(M783_TAGPT *pt)
{
    M783_TAGPT **link = &lbl_1_bss_178;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_172E4(M783_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_172F4(M783_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_17308(M783_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_1731C(M783_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_17330(M783_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_7E8[8] = { NULL, NULL, NULL, NULL, fn_1_176BC, fn_1_176B4, fn_1_173DC, fn_1_17654 };

M783_CAMMOTION *fn_1_17344(M783_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1E018(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_7E8;
    cam->listener.vtbl = &lbl_1_data_7E8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1746C(cam, camBit);
    fn_1_22194(&cam->model, 0x40000002);
    return cam;
}

M783_CAMMOTION *fn_1_173DC(M783_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_7E8;
        cam->listener.vtbl = &lbl_1_data_7E8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1E0F4(&cam->listener, 0);
        if (cam) {
            fn_1_2214C(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_14B8C(cam);
        }
    }
    return cam;
}

void fn_1_1746C(M783_CAMMOTION *cam, u16 camBit)
{
    fn_1_2214C(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_22528(&cam->model, 0);
    fn_1_232F0(&cam->model, 1.0f, 1);
}

void fn_1_174F8(M783_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_175A8(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_17554(M783_CAMMOTION *cam)
{
    if (fn_1_175A8(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_175A8(M783_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_175DC(M783_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_23254(&cam->model);
    return fn_1_23168(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_17654(M783_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_23498(&cam->model)) {
        fn_1_2214C(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_176B4(M783_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_17654
}
#else
void fn_1_176B4(M783_LISTENER *listener)
{
    fn_1_17654((M783_CAMMOTION *)((u8 *)listener - offsetof(M783_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M783_CAMMOTION *fn_1_176BC(M783_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_173DC
}
#else
M783_CAMMOTION *fn_1_176BC(M783_LISTENER *listener, s16 del)
{
    return fn_1_173DC((M783_CAMMOTION *)((u8 *)listener - offsetof(M783_CAMMOTION, listener)), del);
}
#endif

M783_MODEL *fn_1_176C4(M783_MODEL *model, s16 del)
{
    if (model) {
        fn_1_2214C(model, -1);
        if (del > 0) {
            fn_1_14B8C(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_1074[196] = {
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

M783_CHARMODEL *fn_1_1771C(M783_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_21ED4(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M783_VECTOR *fn_1_177A8(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_187EC(vec, 0);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_17808(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_187EC(vec, 0);
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}


M783_CHARMODEL *fn_1_17860(M783_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M783_CHARMODEL *fn_1_178B8(M783_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M783_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1813C(chr->motions.data, (M783_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_187EC(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_2214C(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_14B8C(chr);
        }
    }
    return chr;
}

void fn_1_179CC(M783_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_2214C(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_17A10(M783_CHARMODEL *chr, u32 dataNum)
{
    M783_CharMotAdd(chr, dataNum);
}

void fn_1_17AA0(M783_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M783_CharMotAdd(chr, *p);
    }
}

void fn_1_17B58(M783_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_17FA8(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_221CC(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_22194(&chr->model, attr & 0x40000007);
    }
}

void fn_1_17C28(M783_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_17FA8(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_17D18(M783_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_17FA8(chr, dataNum), attr);
}

void fn_1_17D54(M783_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_17D90(M783_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_17DFC(M783_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_17E30(M783_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_17E74(M783_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_17EB0(M783_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_17FA8(chr, dataNum));
}

void fn_1_17F04(M783_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_17F4C(M783_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_17F94(M783_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_17FA8(M783_CHARMODEL *chr, u32 dataNum)
{
    M783_CHARMOT *begin = chr->motions.data;
    M783_CHARMOT *end = begin + chr->motions.size;
    M783_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_17F94(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_1074[dataNum & 0xFFFF]);
        M783_CharMotAdd(chr, dataNum);
        return ((M783_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_1813C(M783_CHARMOT *begin, M783_CHARMOT *end, M783_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_181B4(M783_VECTOR *vec, M783_CHARMOT *pos, s32 num, M783_CHARMOT *value)
{
    M783_VectorInsert(vec, pos, num, value, sizeof(M783_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_187EC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_18878(vec);
        if (vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

void fn_1_18878(M783_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_188D4(void) { }

void fn_1_188D8(void) { }

M783_DEBUGCAM *fn_1_188DC(M783_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_15534(&dbg->cam);
    return dbg;
}

void fn_1_18940(M783_DEBUGCAM *dbg, s32 a, s32 b) { }

M783_CAMERA *fn_1_18944(M783_CAMERA *dst, M783_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M783_BROADCASTER *lbl_1_bss_180;
void *lbl_1_bss_34;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1420[4] = { NULL, NULL, fn_1_19778, NULL };
void *lbl_1_data_1430[4] = { NULL, NULL, fn_1_1CD34, NULL };


#define M783_SET_END(set) ((M783_TREENODE *)&(set)->root)
#define M783_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M783_TREENODE *M783_TreeMin(M783_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M783_TREENODE *M783_TreeNext(M783_TREENODE *node)
{
    M783_TREENODE *parent;
    if (node->right) {
        return M783_TreeMin(node->right);
    }
    while (node != (parent = M783_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M783_TreeLink(u32 *size, M783_TREENODE **rootp, M783_TREENODE **leftmostp, M783_TREENODE *parent, u8 left,
    u8 leftmost, M783_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M783_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_1410C(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M783_BroadcasterInit(M783_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M783_VECTOR empty;
    fn_1_1AAC0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1DA30(&bc->queue, &qcomp, &empty);
    fn_1_1CFAC(&empty, 0);
    lbl_1_bss_180 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M783_BROADCASTER *fn_1_189A4(M783_BROADCASTER *bc)
{
    M783_BroadcasterInit(bc);
    return bc;
}

M783_EVQUEUE *fn_1_18A5C(M783_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1CFAC(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_14B8C(queue);
        }
    }
    return queue;
}

M783_EVQUEUE *fn_1_18AC4(M783_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1CFAC(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_14B8C(queue);
        }
    }
    return queue;
}

M783_VECTOR *fn_1_18B24(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1CFAC(vec, 0);
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_TREE *fn_1_18B7C(M783_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1A18C(map, (M783_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

static inline void M783_BroadcasterKill(M783_BROADCASTER *bc)
{
    lbl_1_bss_180 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1CFAC(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1A18C(&bc->channels, (M783_CHNODE *)bc->channels.root);
    }
}

M783_BROADCASTER *fn_1_18C00(M783_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M783_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_14B8C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_18CCC(M783_TREE *map, s32 ch, void *value)
{
    M783_INSRESULT result;
    M783_CHNODE *it;
    fn_1_19FC8(&it, map, &ch);
    if (it == (M783_CHNODE *)M783_TREE_END(map)) {
        M783_SET set;
        M783_CHPAIR pair;
        M783_CHPAIR copy;
        M783_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1B1A0(&set, &comp, &alloc);
        fn_1_1CBFC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1B09C(&copy.set, &pair.set);
        fn_1_1A96C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1AB00(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1AB00(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1AB00(&set, set.root);
        }
    }
    fn_1_1AF60(&result, &it->set, &value);
}

M783_CHPAIR *fn_1_18E78(M783_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1AB00(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_14B8C(pair);
        }
    }
    return pair;
}

M783_CHPAIR *fn_1_18F0C(M783_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1AB00(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_14B8C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_18FA0(M783_TREE *map, void *value)
{
    M783_TREENODE *it = map->leftmost;
    M783_TREENODE *end = M783_TREE_END(map);
    while (it != end) {
        fn_1_19F2C(&((M783_CHNODE *)it)->set, &value);
        fn_1_1A0D4(&it);
    }
}

void *fn_1_19030(void *owner)
{
    M783_BROADCASTER *bc;
    lbl_1_bss_34 = owner;
    bc = fn_1_14A8C(sizeof(M783_BROADCASTER));
    if (bc) {
        M783_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_19104(void *owner, s16 del)
{
    if (owner) {
        M783_BROADCASTER *bc = lbl_1_bss_180;
        if (bc) {
            M783_BroadcasterKill(bc);
            fn_1_14B8C(bc);
        }
        if (owner) {
            lbl_1_bss_34 = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_19208(void)
{
    M783_BROADCASTER *bc = lbl_1_bss_180;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1CD8C(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M783_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_192D8(bc, (M783_EVMSG *)event);
            fn_1_1D918(&bc->queue);
        }
    }
}

static inline void M783_Dispatch(M783_BROADCASTER *bc, M783_EVMSG *msg)
{
    M783_CHNODE *it;
    fn_1_19FC8(&it, &bc->channels, &msg->ch);
    if (it != (M783_CHNODE *)M783_TREE_END(&bc->channels) && it->set.size) {
        M783_EVFUNC func;
        M783_TREENODE *node;
        M783_TREENODE *end = M783_SET_END(&it->set);
        func.func = fn_1_194A0;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1A0D4(&node)) {
            func.func((M783_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_192D8(M783_BROADCASTER *bc, M783_EVMSG *msg)
{
    M783_Dispatch(bc, msg);
}

u8 fn_1_194A0(M783_EVRECV *recv, M783_EVMSG *msg)
{
    ((void (*)(M783_EVRECV *, M783_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M783_Send(M783_EVMSG *msg, float delay)
{
    M783_BROADCASTER *bc = lbl_1_bss_180;
    if (bc) {
        if (delay > 0.0f) {
            M783_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1D99C(&bc->queue, &event);
        }
        else {
            M783_Dispatch(bc, msg);
        }
    }
}

void fn_1_194E0(M783_EVMSG *msg, float delay)
{
    M783_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M783_EVRECV *fn_1_1975C(M783_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1430;
    recv->vtbl = lbl_1_data_1420;
    return recv;
}

M783_EVRECV *fn_1_19778(M783_EVRECV *recv, s16 del)
{
    if (recv) {
        M783_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1420;
        bc = lbl_1_bss_180;
        if (bc) {
            fn_1_18FA0(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1430;
        }
        if (del > 0) {
            fn_1_14B8C(recv);
        }
    }
    return recv;
}

void fn_1_19864(M783_EVRECV *recv, s32 ch)
{
    fn_1_18CCC(&lbl_1_bss_180->channels, ch, recv);
}

void fn_1_198B8(s32 ch, s32 p1, s32 p2, float delay)
{
    M783_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M783_Send(&msg, delay);
}

void fn_1_19B7C(s32 ch, s32 p1, float delay)
{
    M783_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M783_Send(&msg, delay);
}

M783_TREE *fn_1_19E34(M783_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1A18C(map, (M783_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

M783_SET *fn_1_19EB0(M783_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1AB00(set, set->root);
        }
        if (del > 0) {
            fn_1_14B8C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_19F2C(M783_SET *set, void **value)
{
    M783_TREENODE *it;
    fn_1_1B1E0(&it, set, value);
    if (it == M783_SET_END(set)) {
        return 0;
    }
    fn_1_1BCE0(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_19FC8(M783_CHNODE **result, M783_TREE *map, s32 *ch)
{
    M783_CHNODE *node = (M783_CHNODE *)map->root;
    M783_CHNODE *lower = (M783_CHNODE *)M783_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M783_CHNODE *)M783_TREE_END(map) || *ch < lower->ch) {
        *result = (M783_CHNODE *)M783_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1A0D4(M783_TREENODE **it)
{
    *it = M783_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1A18C(M783_TREE *map, M783_CHNODE *node)
{
    if (node->left) {
        fn_1_1A18C(map, node->left);
    }
    if (node->right) {
        fn_1_1A18C(map, node->right);
    }
    fn_1_18E78((M783_CHPAIR *)&node->ch, -1);
    fn_1_14B8C(node);
}

void *fn_1_1A954(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1A95C(void *tree)
{
    return tree;
}

void *fn_1_1A960(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1A968(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1A96C(M783_INSRESULT *result, M783_TREE *map, void *pair)
{
    M783_CHPAIR *value = pair;
    M783_CHNODE *found = NULL;
    M783_CHNODE *parent = (M783_CHNODE *)M783_TREE_END(map);
    M783_CHNODE *node = (M783_CHNODE *)map->root;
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
        result->node = fn_1_1B2C8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1AAC0(M783_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M783_TREE_END(map);
    return map;
}

void fn_1_1AB00(M783_SET *set, M783_TREENODE *node)
{
    if (node->left) {
        fn_1_1AB00(set, node->left);
    }
    if (node->right) {
        fn_1_1AB00(set, node->right);
    }
    fn_1_14B8C(node);
}

/* set::insert(value) */
void fn_1_1AF60(M783_INSRESULT *result, M783_SET *set, void **value)
{
    M783_TREENODE *found = NULL;
    M783_TREENODE *parent = M783_SET_END(set);
    M783_TREENODE *node = set->root;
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
        result->node = fn_1_1B408(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M783_SET *fn_1_1B09C(M783_SET *dst, M783_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1B554(dst, src->root);
        M783_SET_PARENT(dst->root, M783_SET_END(dst));
        dst->leftmost = M783_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M783_SET_END(dst);
    }
    return dst;
}

void *fn_1_1B1A0(M783_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M783_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1B1E0(M783_TREENODE **result, M783_SET *set, void **value)
{
    M783_TREENODE *node = set->root;
    M783_TREENODE *lower = M783_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M783_SET_END(set) || (u32)*value < lower->key) {
        *result = M783_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M783_CHNODE *fn_1_1B2C8(M783_TREE *map, M783_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M783_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M783_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14A8C(sizeof(M783_CHNODE));
    if (node == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1CE38(&map->root, (M783_CHPAIR *)&node->ch, pair);
    M783_TreeLink(&map->size, &map->root, &map->leftmost, (M783_TREENODE *)parent, left, leftmost, (M783_TREENODE *)node);
    return node;
}

M783_TREENODE *fn_1_1B408(M783_SET *set, M783_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M783_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M783_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14A8C(sizeof(M783_TREENODE));
    if (node == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M783_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M783_TREENODE *fn_1_1B554(M783_SET *set, M783_TREENODE *src)
{
    M783_TREENODE *node = fn_1_14A8C(sizeof(M783_TREENODE));
    if (node == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1B554(set, src->left);
        M783_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1B554(set, src->right);
        M783_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1BC44(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1BC70(M783_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1BC9C(M783_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1BCCC(u32 *parentColor, M783_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1BCE0(M783_SET *set, M783_TREENODE **it)
{
    M783_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M783_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1BE1C(node, set->root);
    fn_1_14B8C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
/* Rotations as the erase inlines them (out of line in game.c: fn_1_6D34, fn_1_6DFC). */
static inline void M783_TreeRotR(M783_TREENODE *x, M783_TREENODE **root)
{
    M783_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M783_TREE_PARENT(x)->left) {
        M783_TREE_PARENT(x)->left = y;
    }
    else {
        M783_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

static inline void M783_TreeRotL(M783_TREENODE *x, M783_TREENODE **root)
{
    M783_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M783_TREE_PARENT(x)->left) {
        M783_TREE_PARENT(x)->left = y;
    }
    else {
        M783_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

void fn_1_1BE1C(M783_TREENODE *z, M783_TREENODE *root)
{
    M783_TREENODE *y = z;
    M783_TREENODE *x;
    M783_TREENODE *xParent;
    M783_TREENODE *w;
    M783_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M783_TreeMin(y->right);
        x = y->right;
    }
    zParent = M783_TREE_PARENT(z);
    if (y != z) {
        M783_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M783_TREE_PARENT(y);
            if (x) {
                M783_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M783_SET_PARENT(z->right, y);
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
            M783_SET_PARENT(x, xParent);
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
    if (M783_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M783_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M783_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M783_TreeRotL(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M783_TREE_RED(w->left)) && (w->right == NULL || !M783_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M783_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M783_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M783_TreeRotR(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                M783_TreeRotL(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M783_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M783_TreeRotR(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M783_TREE_RED(w->right)) && (w->left == NULL || !M783_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M783_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M783_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M783_TreeRotL(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                M783_TreeRotR(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1CBFC(void *pair, s32 ch, M783_SET *set)
{
    M783_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1B09C(&p->set, set);
    return p;
}

M783_SET *fn_1_1CC54(M783_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1AB00(set, set->root);
        }
        if (del > 0) {
            fn_1_14B8C(set);
        }
    }
    return set;
}

void *fn_1_1CCD8(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_14B8C(owner);
        }
    }
    return owner;
}

M783_EVRECV *fn_1_1CD34(M783_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1430;
        if (del > 0) {
            fn_1_14B8C(recv);
        }
    }
    return recv;
}


float fn_1_1CD8C(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1CDA4(void *alloc) { }
void fn_1_1CDA8(void *alloc) { }
void fn_1_1CDAC(void *alloc) { }
void fn_1_1CDB0(void *alloc) { }
void fn_1_1CDB4(void *alloc) { }

void fn_1_1CDB8(void *alloc, void *ptr)
{
    fn_1_14B8C(ptr);
}

void fn_1_1CDE0(void *alloc) { }

void fn_1_1CDE4(void *alloc, void *ptr)
{
    fn_1_14B8C(ptr);
}

void fn_1_1CE0C(void *alloc, void *pair)
{
    fn_1_18E78(pair, -1);
}


void fn_1_1CE38(void *alloc, M783_CHPAIR *dst, M783_CHPAIR *src)
{
    if (dst) {
        fn_1_1CE8C(dst, src);
    }
}


void *fn_1_1CE8C(M783_CHPAIR *dst, M783_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1CED8(&dst->set, &src->set);
    return dst;
}

M783_SET *fn_1_1CED8(M783_SET *dst, M783_SET *src)
{
    fn_1_1B09C(dst, src);
    return dst;
}

void fn_1_1CF14(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1CF48(void *alloc, u32 num)
{
    void *ptr = fn_1_14A8C(num * sizeof(M783_TREENODE));
    if (ptr == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_1CFAC(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1D038(vec);
        if (vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

void fn_1_1D038(M783_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1D094(M783_VECTOR *vec, M783_EVENT *first, M783_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M783_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M783_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14A8C(num * sizeof(M783_EVENT));
        if (data == NULL) {
            fprintf(M783_STDERR, "Memory allocation failure");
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

void fn_1_1D214(M783_VECTOR *vec, M783_EVENT *pos, s32 num, M783_EVENT *value)
{
    M783_VectorInsert(vec, pos, num, value, sizeof(M783_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1D918(M783_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M783_EVENT *data = queue->events.data;
    fn_1_1DC3C(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1D99C(M783_EVQUEUE *queue, M783_EVENT *event)
{
    u8 comp;
    M783_EVENT *data;
    fn_1_1D214(&queue->events, (M783_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1DB14(data, data + queue->events.size, &comp);
}

M783_EVQUEUE *fn_1_1DA30(M783_EVQUEUE *queue, u8 *comp, M783_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M783_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1D094(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1DD60(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1DB14(M783_EVENT *first, M783_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M783_EVENT value;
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
void fn_1_1DC3C(M783_EVENT *first, M783_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M783_EVENT value;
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
        fn_1_1DEE8(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1DD60(M783_EVENT *first, M783_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M783_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1DEE8(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1DEE8(M783_EVENT *first, s32 len, s32 hole, M783_EVENT *value, u8 *comp)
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

M783_GOBJMAN *lbl_1_bss_2C;


void *lbl_1_data_14B0[4] = { NULL, NULL, fn_1_1E0F4, NULL };

void *fn_1_1DFD4(void *a, void *b)
{
    return b;
}

void fn_1_1DFDC(char *msg)
{
    fprintf(M783_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M783_LISTENER *fn_1_1E018(M783_LISTENER *obj, s32 eventId)
{
    fn_1_206B8(&obj->node);
    obj->vtbl = lbl_1_data_14B0;
    obj->eventId = eventId;
    fn_1_1E49C(lbl_1_bss_2C, obj);
    return obj;
}

M783_LISTENER *fn_1_1E09C(M783_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_206C4(&obj->node, 0);
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

M783_LISTENER *fn_1_1E0F4(M783_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_14B0;
        if (obj) {
            fn_1_206C4(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

M783_GOBJMAN *fn_1_1E160(M783_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_2C = man;
    fn_1_1F954(&man->lists, &comp[4], &comp[5]);
    fn_1_1FF54(&man->pre, &comp[2], &comp[3]);
    fn_1_1FF54(&man->post, &comp[0], &comp[1]);
    return man;
}

M783_TREE *fn_1_1E1EC(M783_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1F994(map, map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M783_GOBJMAN *fn_1_1E270(M783_GOBJMAN *man, s16 del)
{
    if (man) {
        M783_TREENODE *it = man->lists.leftmost;
        M783_TREENODE *end = M783_TREE_END(&man->lists);
        while (it != end) {
            M783_LINKNODE *head = it->value;
            M783_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M783_LISTENER *obj = (M783_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M783_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_206C4(head2, 0);
                fn_1_14B8C(head2);
            }
            fn_1_1A0D4(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1F994(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1F994(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1F394(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1E49C(M783_GOBJMAN *man, M783_LISTENER *obj)
{
    M783_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1EF10(&it, &man->lists, &id);
    if (it == M783_TREE_END(&man->lists)) {
        M783_LINKNODE *head = fn_1_14A8C(sizeof(M783_LINKNODE));
        M783_TREEPAIR pair;
        M783_INSRESULT result;
        if (head) {
            fn_1_206B8(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1F800(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_2077C(&obj->node, it->value);
}

void fn_1_1E584(M783_LINKNODE *node)
{
    M783_LISTENER *obj = (M783_LISTENER *)node;
    ((void (*)(M783_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1E5B8(M783_GOBJMAN *man, M783_TREEPAIR *pair)
{
    s32 id = pair->key;
    M783_TREENODE *it;
    if (fn_1_1EB70(id)) {
        fn_1_1F288(&it, &man->pre, &id);
        if (it != M783_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1F01C(&man->pre, &id)->value)();
        }
        fn_1_203FC(pair->value, fn_1_1E584);
        fn_1_1F288(&it, &man->post, &id);
        if (it != M783_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1F01C(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1E724(void)
{
    M783_GOBJMAN *man = lbl_1_bss_2C;
    M783_TREENODE *it = man->lists.leftmost;
    M783_TREENODE *end = M783_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1E5B8(man, (M783_TREEPAIR *)&it->key);
        fn_1_1A0D4(&it);
    }
}

static inline void M783_HookSet(M783_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1F144(map, &id);
    }
    else {
        M783_TREENODE *it;
        fn_1_1F288(&it, map, &id);
        if (it == M783_TREE_END(map)) {
            M783_TREEPAIR pair;
            M783_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1FE00(&result, map, &pair);
        }
        else {
            fn_1_1F01C(map, &id)->value = func;
        }
    }
}

void fn_1_1E8D4(s32 id, void (*func)(void))
{
    M783_HookSet(&lbl_1_bss_2C->pre, id, func);
}

void fn_1_1E9DC(s32 id, void (*func)(void))
{
    M783_HookSet(&lbl_1_bss_2C->post, id, func);
}

static inline M783_LINKNODE *M783_ListGet(s32 id)
{
    M783_GOBJMAN *man = lbl_1_bss_2C;
    M783_TREENODE *it;
    fn_1_1EF10(&it, &man->lists, &id);
    if (it == M783_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M783_LINKNODE *fn_1_1EAE4(s32 id)
{
    return M783_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1EB70(s32 id)
{
    M783_LINKNODE *head = M783_ListGet(id);
    M783_LINKNODE *node;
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
void fn_1_1EC64(s32 id, M783_VECTOR *out)
{
    M783_LINKNODE *head;
    M783_LINKNODE *node;
    out->size = 0;
    head = M783_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M783_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M783_TREE *fn_1_1ED94(M783_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1F994(map, map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

M783_TREE *fn_1_1EE10(M783_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1F394(map, map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

M783_TREE *fn_1_1EE94(M783_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1F394(map, map->root);
        }
        if (del > 0) {
            fn_1_14B8C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M783_MapFindS32(M783_TREENODE **result, M783_TREE *map, s32 *key)
{
    M783_TREENODE *node = map->root;
    M783_TREENODE *lower = M783_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M783_TREE_END(map) || *key < (s32)lower->key) {
        *result = M783_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M783_TREENODE *M783_MapInsertPosS32(M783_TREE *map, s32 key, M783_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M783_TREENODE *found = NULL;
    M783_TREENODE *parent = M783_TREE_END(map);
    M783_TREENODE *node = map->root;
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

void fn_1_1EF10(M783_TREENODE **result, M783_TREE *map, s32 *key)
{
    M783_MapFindS32(result, map, key);
}

/* operator[] */
M783_TREEPAIR *fn_1_1F01C(M783_TREE *map, s32 *key)
{
    M783_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M783_TREENODE *found = M783_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M783_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M783_TREEPAIR *)&fn_1_200FC(map, parent, left, leftmost, &pair)->key;
    }
    return (M783_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1F144(M783_TREE *map, s32 *key)
{
    M783_TREENODE *it;
    M783_MapFindS32(&it, map, key);
    if (it == M783_TREE_END(map)) {
        return 0;
    }
    fn_1_20264(map, &it);
    return 1;
}

void fn_1_1F288(M783_TREENODE **result, M783_TREE *map, s32 *key)
{
    M783_MapFindS32(result, map, key);
}


void fn_1_1F394(M783_TREE *map, M783_TREENODE *node)
{
    if (node->left) {
        fn_1_1F394(map, node->left);
    }
    if (node->right) {
        fn_1_1F394(map, node->right);
    }
    fn_1_14B8C(node);
}

void *fn_1_1F7F4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1F7FC(void *tree)
{
    return tree;
}

void fn_1_1F800(M783_INSRESULT *result, M783_TREE *map, M783_TREEPAIR *pair)
{
    M783_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M783_TREENODE *found = M783_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1FF94(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1F954(M783_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M783_TREE_END(map);
}

void fn_1_1F994(M783_TREE *map, M783_TREENODE *node)
{
    if (node->left) {
        fn_1_1F994(map, node->left);
    }
    if (node->right) {
        fn_1_1F994(map, node->right);
    }
    fn_1_14B8C(node);
}

void *fn_1_1FDF4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1FDFC(void *tree)
{
    return tree;
}

void fn_1_1FE00(M783_INSRESULT *result, M783_TREE *map, M783_TREEPAIR *pair)
{
    M783_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M783_TREENODE *found = M783_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_200FC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1FF54(M783_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M783_TREE_END(map);
}

static inline M783_TREENODE *M783_MapNodeNew(M783_TREE *map, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair)
{
    M783_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M783_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14A8C(sizeof(M783_TREENODE));
    if (node == NULL) {
        fprintf(M783_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M783_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M783_TREENODE *fn_1_1FF94(M783_TREE *map, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair)
{
    return M783_MapNodeNew(map, parent, left, leftmost, pair);
}

M783_TREENODE *fn_1_200FC(M783_TREE *map, M783_TREENODE *parent, u8 left, u8 leftmost, M783_TREEPAIR *pair)
{
    return M783_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_20264(M783_TREE *map, M783_TREENODE **it)
{
    M783_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M783_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1BE1C(node, map->root);
    fn_1_14B8C(node);
    map->size--;
}

void *fn_1_203A0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_203FC(M783_LINKNODE *list, void (*func)(M783_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M783_LINKNODE tmp;
        fn_1_206B8(&tmp);
        fn_1_207AC(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M783_LINKNODE *node = tmp.next;
            fn_1_20728(node);
            fn_1_2077C(node, list);
            func(node);
        }
        fn_1_206C4(&tmp, 0);
    }
}

M783_LINKNODE *fn_1_204EC(M783_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_206C4(node, 0);
        if (del > 0) {
            fn_1_14B8C(node);
        }
    }
    return node;
}

void fn_1_20544(void *alloc) { }
void fn_1_20548(void *alloc) { }
void fn_1_2054C(void *alloc) { }
void fn_1_20550(void *alloc) { }

void fn_1_20554(void *alloc, void *ptr)
{
    fn_1_14B8C(ptr);
}

void fn_1_2057C(void *alloc) { }

void fn_1_20580(void *alloc, void *ptr)
{
    fn_1_14B8C(ptr);
}

void fn_1_205A8(void *alloc) { }









void *lbl_1_data_1528[4] = { NULL, NULL, fn_1_20600, NULL };

M783_HOOKOBJ *fn_1_205AC(M783_HOOKOBJ *obj)
{
    fn_1_21DCC(&obj->model, fn_1_20674);
    obj->vtbl = lbl_1_data_1528;
    fn_1_226D4(&obj->model, obj);
    return obj;
}

M783_HOOKOBJ *fn_1_20600(M783_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1528;
        if (obj && obj) {
            fn_1_2214C(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}

void fn_1_20674(HU3D_MODEL *model, Mtx *mtx)
{
    M783_HOOKOBJ *obj = model->hookData;
    ((void (*)(M783_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_206B8(M783_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M783_LINKNODE *fn_1_206C4(M783_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_14B8C(node);
        }
    }
    return node;
}

void fn_1_20728(M783_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_2074C(M783_LINKNODE *node, M783_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_2077C(M783_LINKNODE *node, M783_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_207AC(M783_LINKNODE *src, M783_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M783_LINKNODE *first = src->next;
        M783_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_20834(M783_LINKNODE *list, u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M783_LINKNODE *node;
        M783_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_208EC(comp, list->next);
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
M783_LINKNODE *fn_1_208EC(u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *), M783_LINKNODE *list)
{
    M783_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_20F94(&list);
    list = fn_1_208EC(comp, list);
    second = fn_1_208EC(comp, second);
    return fn_1_20FE8(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M783_LINKNODE *fn_1_20F94(M783_LINKNODE **list)
{
    M783_LINKNODE *fast = *list;
    M783_LINKNODE *second;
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

M783_LINKNODE *fn_1_20FE8(u8 (*comp)(M783_LINKNODE *, M783_LINKNODE *), M783_LINKNODE *a, M783_LINKNODE *b)
{
    M783_LINKNODE head;
    M783_LINKNODE *tail = &head;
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

M783_MGCORE *lbl_1_bss_64;
u8 lbl_1_bss_194;
u8 lbl_1_bss_195;
s32 lbl_1_bss_18C;

void *lbl_1_data_1538[6] = { NULL, NULL, fn_1_21118, NULL, fn_1_21BCC, NULL };


#define M783_GW_MGNO (GwSystem.mgNo)

M783_MGCORE *fn_1_21094(M783_MGCORE *core)
{
    s32 i;
    lbl_1_bss_64 = core;
    core->vtbl = lbl_1_data_1538;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2692C();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M783_MGCORE *fn_1_21118(M783_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1538;
        if (MgDataTbl[M783_GW_MGNO].type != 3) {
            M783_MGCORE *cur = lbl_1_bss_64;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_64 = NULL;
        }
        if (del > 0) {
            fn_1_14B8C(core);
        }
    }
    return core;
}

void fn_1_21220(M783_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M783_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_21320);
}

void fn_1_212A4(M783_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M783_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_21320);
}

/* Leave the music playing on exit. */
void fn_1_2130C(void)
{
    lbl_1_bss_195 = 1;
}

void fn_1_21320(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_219DC();
        if (!lbl_1_bss_195) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_21430;
    }
    else {
        fn_1_213C4(lbl_1_bss_64);
    }
}

static inline u8 M783_CoreUpdate(M783_MGCORE *core)
{
    u8 done;
    ((void (*)(M783_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_213C4(M783_MGCORE *core)
{
    return M783_CoreUpdate(core);
}

void fn_1_21430(OMOBJ *obj)
{
    M783_MGCORE *core = lbl_1_bss_64;
    if (WipeCheckEnd()) {
        M783_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M783_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M783_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_194) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_2152C(s32 player)
{
    s32 *players = lbl_1_bss_64->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_215A0(s32 player)
{
    s32 *players = lbl_1_bss_64->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_21614(void)
{
    M783_MGCORE *core = lbl_1_bss_64;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_21674(void)
{
    M783_MGCORE *core = lbl_1_bss_64;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_216D4(void)
{
    M783_MGCORE *core = lbl_1_bss_64;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_21750(void)
{
    M783_MGCORE *core = lbl_1_bss_64;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_18C;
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

void fn_1_21930(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M783_MGCORE *core = lbl_1_bss_64;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_219B0(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_219DC(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_21A08(void)
{
    lbl_1_bss_194 = 1;
    omSysExitReq = 1;
}

void fn_1_21A2C(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_21A30(M783_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_26B00(thread, 0);
    }
}

void fn_1_21A90(M783_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_26B00(thread, 0);
    }
}

void *fn_1_21AF0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_64 = NULL;
        if (del > 0) {
            fn_1_14B8C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_188;
s32 lbl_1_bss_190;

void fn_1_21B4C(void)
{
    lbl_1_bss_188 = fn_1_1B44(2);
    lbl_1_bss_18C = fn_1_2F70(3.5);
    lbl_1_bss_190 = fn_1_2F70(3.5);
}

void fn_1_21BCC(M783_MGCORE *core) { }






/* math.h's sqrt (four Newton steps), written out so the argument is re-evaluated each time
 * as the target does. */
extern int __float_nan[];
extern int __float_huge[];

/* The rotation (quaternion x, y, z, w) taking direction from onto direction to:
 * w = s / 2 and xyz = (from x to) / s with s = sqrt(2 + 2 (from . to)). */

u8 lbl_1_bss_198;
u8 lbl_1_bss_199;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M783_ModelAttrInit(M783_MODEL *model)
{
    if (lbl_1_bss_198) {
        fn_1_22194(model, 0x4000);
    }
    if (lbl_1_bss_199) {
        fn_1_22194(model, 0x40000040);
        fn_1_22194(model, 0x40000001);
    }
}

void fn_1_21BD0(M783_MODEL *model)
{
    M783_ModelAttrInit(model);
}

M783_MODEL *fn_1_21C4C(M783_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M783_ModelAttrInit(model);
    return model;
}


M783_MODEL *fn_1_21CE8(M783_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_21D2C(model, dataNum);
    return model;
}

void fn_1_21D2C(M783_MODEL *model, u32 dataNum)
{
    fn_1_2214C(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M783_ModelAttrInit(model);
}

M783_MODEL *fn_1_21DCC(M783_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M783_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_21E68(s32 type)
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

M783_MODEL *fn_1_21ED4(M783_MODEL *model, s32 charNo, s32 type)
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
    M783_ModelAttrInit(model);
    return model;
}

M783_MODEL *fn_1_21FE8(M783_MODEL *model, M783_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M783_ModelAttrInit(model);
    return model;
}

M783_MODEL *fn_1_22098(M783_MODEL *model, M783_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M783_ModelAttrInit(model);
    return model;
}

void fn_1_2214C(M783_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_22194(M783_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_221CC(M783_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_22204(M783_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_22238(M783_MODEL *model, M783_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_222B4(M783_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_222FC(M783_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_22344(M783_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_2238C(M783_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_223D4(M783_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_22424(M783_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_22460(M783_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_224A8(M783_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_224F0(M783_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_22528(M783_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_22560(M783_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_22598(M783_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_225E4(M783_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_2264C(M783_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_22690(M783_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_226D4(M783_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_226F4(M783_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_22714(M783_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_2277C(M783_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_227C0(M783_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M783_ModelObjNames(M783_MODEL *model, M783_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_1538(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_2280C(M783_MODEL *model, M783_VECTOR *out)
{
    M783_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_228B8(M783_MODEL *model, M783_VECTOR *out, char *exclude)
{
    M783_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_9370(&names, 1, &exclude);
    fn_1_22A70(model, out, &names);
    if (names.data) {
        fn_1_14B8C(names.data);
    }
}

M783_VECTOR *fn_1_22950(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}

M783_VECTOR *fn_1_229E4(M783_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_14B8C(vec->data);
        }
        if (del > 0) {
            fn_1_14B8C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_22A70(M783_MODEL *model, M783_VECTOR *out, M783_VECTOR *exclude)
{
    u32 i;
    M783_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_CD14(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_22BEC(M783_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M783_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_22C1C(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_22C80(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_22CE4(M783_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_22D14(M783_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_22D44(M783_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_22D7C(M783_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_22DAC(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_22E10(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_22E70(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_22ED0(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M783_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_22F64(M783_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M783_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_22FF8(M783_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_23048(M783_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_23080(M783_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_230B8(M783_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_230F0(M783_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_23168(M783_MODEL *model)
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

float fn_1_231EC(M783_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_23220(M783_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_23254(M783_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_23288(M783_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_232BC(M783_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_232F0(M783_MODEL *model, float speed, u8 perSecond)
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

void fn_1_233F8(M783_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_23498(M783_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_23500(M783_MODEL *model)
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

u8 fn_1_23628(M783_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_2366C(M783_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_2369C(M783_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_236CC(M783_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_2370C(M783_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_2374C(M783_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_2377C(M783_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_237D0(void)
{
    lbl_1_bss_198 = 1;
}

void fn_1_237E4(void)
{
    lbl_1_bss_199 = 1;
}




















/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_237F8(M783_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_2386C(M783_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M783_MTNext(M783_MT *mt)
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

u32 fn_1_23A30(M783_MT *mt)
{
    return M783_MTNext(mt);
}

s32 fn_1_23BBC(M783_MT *mt)
{
    return M783_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_23D54(M783_MT *mt)
{
    return 2.3283064e-10f * (float)M783_MTNext(mt);
}

/* [0, 1) */
float fn_1_23F18(M783_MT *mt)
{
    return 2.3283064e-10f * (float)M783_MTNext(mt);
}

/* (0, 1) */
float fn_1_240DC(M783_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M783_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_242B0(M783_MT *mt)
{
    u32 a = M783_MTNext(mt) >> 5;
    u32 b = M783_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_24628(M783_MT *mt)
{
    return 1.1920929e-07f * (float)(M783_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M783_PlayerPad(M783_PLAYER *player)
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


static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M783_MT lbl_1_bss_1A0;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_15A2 = 0;

u8 lbl_1_data_15A0 = TRUE;

/* The plane through three points: normal (a - b) x (b - c), then fn_1_2487C. */
void fn_1_247F8(M783_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c)
{
    HuVecF ab;
    HuVecF bc;
    PSVECSubtract(a, b, &ab);
    PSVECSubtract(b, c, &bc);
    PSVECCrossProduct(&ab, &bc, &plane->n);
    fn_1_2487C(plane, &plane->n, a);
}

/* The plane with the given normal through point: n = normalize(normal), d = -(n . point). */
void fn_1_2487C(M783_PLANE *plane, HuVecF *normal, HuVecF *point)
{
    float d;
    PSVECNormalize(normal, &plane->n);
    d = PSVECDotProduct(&plane->n, point);
    plane->d = -d;
}

M783_PLAYER *fn_1_248D8(M783_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_24998(player, playerNo);
    fn_1_1771C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M783_PLAYER *fn_1_24940(M783_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_178B8(&player->chr, 0);
        if (del > 0) {
            fn_1_14B8C(player);
        }
    }
    return player;
}

void fn_1_24998(M783_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_249A0(M783_PLAYER *player)
{
    s32 pad;
    if (fn_1_24A40(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_24A08(M783_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_24A24(M783_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_24A40(M783_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_24A6C(M783_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_24A88(M783_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_15A0) {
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

BOOL fn_1_24B58(void)
{
    M783_VECTOR pads;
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
    fn_1_3FC4(&pads, 4, (u16 *)&lbl_1_data_15A2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_40C0(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_14B8C(pads.data);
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
        fn_1_14B8C(pads.data);
    }
    return result;
}

u16 fn_1_24D10(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_24DC0(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_24E70(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_24F20(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_24FE8(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_250B0(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_25178(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_25240(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_25308(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_253D0(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_2547C(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_25528(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_255D4(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_25680(M783_PLAYER *player)
{
    s32 pad = M783_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_2572C(M783_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_2577C(u8 on)
{
    lbl_1_data_15A0 = on;
}

void fn_1_2578C(u32 seed)
{
    fn_1_237F8(&lbl_1_bss_1A0, seed);
}

s32 fn_1_257BC(void)
{
    return fn_1_23BBC(&lbl_1_bss_1A0);
}

/* [0, max) */
s32 fn_1_257E4(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_23BBC(&lbl_1_bss_1A0) % max;
    }
    return value;
}

float fn_1_25840(void)
{
    return fn_1_24628(&lbl_1_bss_1A0);
}

float fn_1_25868(float max)
{
    return max * fn_1_242B0(&lbl_1_bss_1A0);
}

float fn_1_258A0(float min, float max)
{
    return min + (max - min) * fn_1_23D54(&lbl_1_bss_1A0);
}

void fn_1_258F0(void)
{
    fn_1_237F8(&lbl_1_bss_1A0, 5489);
}
