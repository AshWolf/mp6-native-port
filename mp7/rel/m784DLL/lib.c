#include "REL/m784DLL.h"
#include "REL/m784DLL_vec.h"

extern float lbl_1_data_728;
extern float lbl_1_data_72C[16];

static inline void M784_CameraFovSave(u16 mask)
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
                lbl_1_data_72C[i] = fov;
            }
        }
        bit <<= 1;
    }
}

static inline void M784_CameraAspectSet(u16 mask, float aspect)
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
                fov = lbl_1_data_72C[i];
            }
            Hu3DCameraPerspectiveSet(bit, fov, near, far, aspect);
        }
        bit <<= 1;
    }
}

static inline void M784_CameraOff(u16 mask)
{
    M784_CameraFovSave(mask);
    Hu3DCameraViewportSet(mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, 0, 0, 0, 0);
    Hu3DCameraKill(mask);
}

static inline float M784_FitAspect(float *x0, float *x1, float y0, float y1)
{
    float h = y1 - y0;
    float w = *x1 - *x0;

    if (480.0f * h > 640.0f * w) {
        w = 480.0f * h / 640.0f - w;
        *x0 -= w * 0.5f;
        *x1 += w * 0.5f;
        return lbl_1_data_728;
    }
    return fn_1_F610(h, w);
}

static inline void M784_Clamp(float *a, float *b, float max, float min)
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

static inline s16 M784_CharMotAdd(M784_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M784_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_14FF8(&chr->motions, (M784_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M784_PANINFO lbl_1_data_650[16] = { { 48, 80, 1.2f } };
M784_VOLINFO lbl_1_data_710 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M784_CameraGet(u16 mask)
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

static inline M784_PANINFO *M784_PanInfoGet(u16 mask)
{
    s32 i;
    M784_PANINFO *info = lbl_1_data_650;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_650;
}

static inline s32 M784_VolumeCalc(float dist)
{
    M784_VOLINFO *vol = &lbl_1_data_710;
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

static inline void M784_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M784_PANINFO *info = lbl_1_data_650;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M784_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M784_PANINFO *info)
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

static inline s16 M784_PanCalc(HuVecF *screen, M784_PANINFO *info)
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

static inline float M784_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M784_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M784_PanGet(u16 mask, HuVecF *pos)
{
    M784_PANINFO *info = M784_PanInfoGet(mask);
    HU3D_CAMERA *cam = M784_CameraGet(mask);
    HuVecF screen;
    M784_Project(pos, &screen, cam, info);
    return M784_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_BC50(u16 mask)
{
    return M784_CameraGet(mask);
}

M784_PANINFO *fn_1_BCB4(u16 mask)
{
    return M784_PanInfoGet(mask);
}

float fn_1_BD18(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M784_PANINFO *info)
{
    return M784_Project(pos, out, cam, info);
}

s32 fn_1_BE6C(float dist)
{
    return M784_VolumeCalc(dist);
}

s16 fn_1_BF60(HuVecF *screen, M784_PANINFO *info)
{
    return M784_PanCalc(screen, info);
}

s32 fn_1_C050(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_C078(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_C0A0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M784_VOLINFO *vol = &lbl_1_data_710;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_C0CC(void) { }

void fn_1_C0D0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M784_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_C130(s32 layout)
{
    switch (layout) {
        case 0:
            M784_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M784_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M784_PanSet(1, 48, 64, 0.6f);
            M784_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M784_PanSet(5, 48, 64, 1.2f);
            M784_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M784_PanSet(1, 48, 56, 0.3f);
            M784_PanSet(2, 56, 64, 0.3f);
            M784_PanSet(4, 64, 72, 0.3f);
            M784_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_C558(u16 camMask, HuVecF *pos)
{
    return M784_VolumeCalc(M784_CameraDist(camMask, pos));
}

s16 fn_1_C6DC(u16 mask, HuVecF *pos)
{
    return M784_PanGet(mask, pos);
}

void fn_1_C974(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M784_PANINFO *info = M784_PanInfoGet(mask);
    HU3D_CAMERA *cam = M784_CameraGet(mask);
    HuVecF screen;
    float dist = M784_Project(pos, &screen, cam, info);
    *vol = (s16)M784_VolumeCalc(dist);
    *pan = M784_PanCalc(&screen, info);
}

s32 fn_1_CD54(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M784_PanGet(mask, pos));
}

void fn_1_D014(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M784_PanGet(mask, pos), delay);
}

s32 fn_1_D2DC(u16 mask, s32 seId, HuVecF *pos)
{
    M784_PANINFO *info = M784_PanInfoGet(mask);
    HU3D_CAMERA *cam = M784_CameraGet(mask);
    HuVecF screen;
    float dist = M784_Project(pos, &screen, cam, info);
    s32 vol = M784_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M784_PanCalc(&screen, info));
}

void fn_1_D6D4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M784_PANINFO *info = M784_PanInfoGet(mask);
    HU3D_CAMERA *cam = M784_CameraGet(mask);
    HuVecF screen;
    float dist = M784_Project(pos, &screen, cam, info);
    s32 vol = M784_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M784_PanCalc(&screen, info), delay);
}

s16 fn_1_DAD4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M784_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_DDA4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M784_PanGet(mask, pos));
}

BOOL fn_1_E064(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M784_VolumeCalc(M784_CameraDist(mask, pos))) == 0;
}

void fn_1_E204(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M784_VolumeCalc(M784_CameraDist(mask, pos)));
}

void fn_1_E39C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M784_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M784_VolumeCalc(M784_CameraDist(mask, pos)));
}

BOOL fn_1_E7E8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M784_TREE *lbl_1_bss_D8;


#define M784_TREE_PARENT(node) ((M784_TREENODE *)((node)->parentColor & ~1))
#define M784_TREE_RED(node) ((node)->parentColor & 1)
#define M784_TREE_END(tree) ((M784_TREENODE *)&(tree)->root)

static inline M784_TREE *M784_AnimCacheCreate(void)
{
    M784_TREE *tree = lbl_1_bss_D8;
    if (tree == NULL) {
        tree = fn_1_1129C(sizeof(M784_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_D8 = tree;
            fn_1_107FC(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M784_TreeClear(M784_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_10390(tree, tree->root);
    }
}

static inline ANIMDATA *M784_AnimCacheGet(u32 dataNum)
{
    M784_TREE *tree = lbl_1_bss_D8;
    M784_TREENODE *it;
    ANIMDATA *anim;
    fn_1_10284(&it, tree, &dataNum);
    if (it != M784_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1015C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;

u16 lbl_1_bss_D0; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_720 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_724 = 2; /* overlap between viewports in pixels */
float lbl_1_data_728 = 1.2f; /* aspect ratio */
float lbl_1_data_72C[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */

void fn_1_E820(u16 mask)
{
    M784_CameraOff(mask);
}

void fn_1_E944(u16 mask, float aspect)
{
    M784_CameraAspectSet(mask, aspect);
}

float fn_1_EA10(float *x0, float *x1, float y0, float y1)
{
    return M784_FitAspect(x0, x1, y0, y1);
}

void fn_1_EB24(float *a, float *b, float max, float min)
{
    M784_Clamp(a, b, max, min);
}

void fn_1_ECC0(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M784_CameraOff(mask);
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
    aspect = lbl_1_data_728;
    if (lbl_1_data_720 & mask) {
        M784_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M784_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_D0 & mask) {
        aspect = M784_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M784_CameraAspectSet(mask, aspect);
}

void fn_1_F444(s32 layout)
{
    fn_1_F714(2);
    switch (layout) {
        case 0:
            fn_1_F544(TRUE);
            fn_1_F600(2.057143f);
            fn_1_F5BC(1);
            fn_1_F5DC(2);
            break;
        case 1:
            fn_1_F544(TRUE);
            fn_1_F600(0.6333333f);
            fn_1_F5BC(1);
            fn_1_F5DC(2);
            break;
        case 2:
            fn_1_F544(TRUE);
            fn_1_F600(1.0857143f);
            fn_1_F5BC(1);
            fn_1_F5DC(14);
            break;
        case 3:
            fn_1_F544(FALSE);
            fn_1_F600(0.3f);
            fn_1_F5BC(1);
            fn_1_F5DC(14);
            break;
    }
}

void fn_1_F544(BOOL on)
{
    lbl_1_data_720 = on ? 0xFFFF : 0;
}

void fn_1_F580(BOOL on)
{
    lbl_1_bss_D0 = on ? 0xFFFF : 0;
}

void fn_1_F5BC(u16 mask)
{
    lbl_1_bss_D0 |= mask;
}

void fn_1_F5DC(u16 mask)
{
    lbl_1_bss_D0 &= ~mask;
}

void fn_1_F600(float aspect)
{
    lbl_1_data_728 = aspect;
}

float fn_1_F610(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}

void fn_1_F638(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_ECC0(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_F714(s32 overlap)
{
    lbl_1_data_724 = overlap;
}

s32 fn_1_F724(void)
{
    return lbl_1_data_724;
}

void fn_1_F734(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_F884(&x, &y, 1, 0);
}

void fn_1_F778(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_F884(&x, &y, 0, 1);
}

void fn_1_F7BC(s32 x, s32 y)
{
    fn_1_F884(&x, &y, 1, 1);
}

void fn_1_F7F4(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_F884(xs, &y, nx, 0);
}

void fn_1_F83C(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_F884(&x, ys, 0, ny);
}

void fn_1_F884(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_724 / 2;
    s32 hi = lbl_1_data_724 - lo;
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
            fn_1_ECC0(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

M784_TREE *fn_1_FA50(void)
{
    return M784_AnimCacheCreate();
}

M784_TREE *fn_1_FAD0(M784_TREE *tree, s16 del)
{
    if (tree) {
        M784_TreeClear(tree);
        if (del > 0) {
            fn_1_1139C(tree);
        }
    }
    return tree;
}

void fn_1_FB54(void)
{
    M784_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M784_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_1139C(tree);
    }
}

ANIMDATA *fn_1_FBF0(u32 dataNum)
{
    return M784_AnimCacheGet(dataNum);
}

M784_TREE *fn_1_FCB0(void)
{
    return M784_AnimCacheCreate();
}

void fn_1_FD30(void)
{
    M784_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M784_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_1139C(tree);
    }
}

void fn_1_FDCC(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M784_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_FEBC(u32 dataNum)
{
    return M784_AnimCacheGet(dataNum);
}

void fn_1_FF98(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M784_AnimCacheGet(dataNum);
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

M784_TREE *fn_1_100E0(M784_TREE *tree, s16 del)
{
    if (tree) {
        M784_TreeClear(tree);
        if (del > 0) {
            fn_1_1139C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M784_TREEPAIR *fn_1_1015C(M784_TREE *tree, u32 *key)
{
    M784_TREENODE *found = NULL;
    M784_TREENODE *parent = M784_TREE_END(tree);
    M784_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M784_TREEPAIR pair;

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
        return (M784_TREEPAIR *)&fn_1_1083C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M784_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_10284(M784_TREENODE **result, M784_TREE *tree, u32 *key)
{
    M784_TREENODE *node = tree->root;
    M784_TREENODE *lower = M784_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M784_TREE_END(tree) || *key < lower->key) {
        *result = M784_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_10FD4(M784_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_10390(M784_TREE *tree, M784_TREENODE *node)
{
    if (node->left) {
        fn_1_10390(tree, node->left);
    }
    if (node->right) {
        fn_1_10390(tree, node->right);
    }
    fn_1_11000(fn_1_107F8(tree), &node->key);
    fn_1_10FD8(fn_1_107F0(tree), node, 1);
}

void *fn_1_107F0(M784_TREE *tree)
{
    return &tree->root;
}

void *fn_1_107F8(M784_TREE *tree)
{
    return tree;
}

M784_TREE *fn_1_107FC(M784_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M784_TREE_END(tree);
    return tree;
}

M784_TREENODE *fn_1_1083C(M784_TREE *tree, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair)
{
    M784_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M784_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1129C(sizeof(M784_TREENODE));
    if (node == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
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
    fn_1_109A4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_109A4(M784_TREENODE *x, M784_TREENODE *root)
{
    M784_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M784_TREE_RED(M784_TREE_PARENT(x))) {
        M784_TREENODE *parent = M784_TREE_PARENT(x);
        M784_TREENODE *grand = M784_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M784_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_10EAC(x, &root);
                }
                M784_TREE_PARENT(x)->parentColor &= ~1;
                M784_TREE_PARENT(M784_TREE_PARENT(x))->parentColor |= 1;
                fn_1_10DE4(M784_TREE_PARENT(M784_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M784_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_10DE4(x, &root);
                }
                M784_TREE_PARENT(x)->parentColor &= ~1;
                M784_TREE_PARENT(M784_TREE_PARENT(x))->parentColor |= 1;
                fn_1_10EAC(M784_TREE_PARENT(M784_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_10DE4(M784_TREENODE *x, M784_TREENODE **root)
{
    M784_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M784_TREE_PARENT(x)->left) {
        M784_TREE_PARENT(x)->left = y;
    }
    else {
        M784_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_10EAC(M784_TREENODE *x, M784_TREENODE **root)
{
    M784_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M784_TREE_PARENT(x)->left) {
        M784_TREE_PARENT(x)->left = y;
    }
    else {
        M784_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M784_TREE *fn_1_10F74(M784_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_D8 = NULL;
        if (del > 0) {
            fn_1_1139C(tree);
        }
    }
    return tree;
}

void fn_1_10FD0(void *alloc) { }

void fn_1_10FD4(M784_TREE *tree) { }

void fn_1_10FD8(void *alloc, M784_TREENODE *node, s32 num)
{
    fn_1_1139C(node);
}

void fn_1_11000(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

static const s32 lbl_1_rodata_248 = 0x80000; /* heap size */
static const s32 lbl_1_rodata_24C = 0; /* heap kind */

M784_MEMMAN *lbl_1_bss_E0;


static inline void *M784_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_24C) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_11004(s32 size)
{
    return M784_HeapAlloc(size);
}

void fn_1_11088(void)
{
    if (lbl_1_bss_E0 == NULL) {
        s32 size = lbl_1_rodata_248;
        lbl_1_bss_E0 = fn_1_114F8(M784_HeapAlloc(size), size);
    }
}

/* __register_global_object */

/* __destroy_global_chain */

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_11154(void *ptmf)
{
    M784_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_11184(void *a, void *b)
{
    M784_PTMF *p = a;
    M784_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_1129C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_11088();
    }
    ptr = fn_1_116E8(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1131C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_11088();
    }
    ptr = fn_1_116E8(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1139C(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11548(lbl_1_bss_E0, ptr);
}

void fn_1_11400(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11548(lbl_1_bss_E0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_11464(M784_MEMMAN *man, M784_MEMBLOCK *block, s32 size)
{
    M784_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M784_MEMBLOCK *)((u8 *)block + size);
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

M784_MEMMAN *fn_1_114F8(void *buf, s32 size)
{
    M784_MEMMAN *man = buf;
    fn_1_11670(man, man + 1, size - sizeof(M784_MEMMAN));
    return man;
}

void fn_1_11548(M784_MEMMAN *man, void *ptr)
{
    M784_MEMBLOCK *block;
    M784_MEMBLOCK *next;
    M784_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M784_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_1162C(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_1162C(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_1162C(M784_MEMMAN *man, M784_MEMBLOCK *block)
{
    M784_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_11670(M784_MEMMAN *man, void *start, s32 size)
{
    M784_MEMBLOCK *first = (M784_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_116E8(M784_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M784_MEMBLOCK);
    return fn_1_11464(man, fn_1_11750(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M784_MEMBLOCK *fn_1_11750(M784_MEMMAN *man, u32 size)
{
    M784_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M784_MEMBLOCK *block = *link;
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

static inline float M784_AngleWrap(M784_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}









/* Turns the stick toward dir (seen from the pad's camera) at the given rate (0.1 to 1). */

static inline float M784_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

/* Hands the stick and buttons to the minigame player, then lets the stick settle. */








/* The shortest signed step from one angle to another. */

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_117A8(M784_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_11B8C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1186C(M784_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_11B8C(cam, &right, &up, &back);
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
void fn_1_11AC4(M784_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_11B30(M784_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_11B8C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_11B8C(M784_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_11C34(M784_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_11C88(M784_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_11CF0(cam, &world);
}

void fn_1_11CF0(M784_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_11D44(M784_CAMERA *cam)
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
void fn_1_11DD8(M784_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_11E44(M784_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_11EFC(M784_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_11F3C(M784_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_11F7C(M784_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M784_CamFitInit(M784_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M784_CamFitKill(M784_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1139C(fit->rad.data);
    }
    fn_1_13D00(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_11FB4(M784_CAMERA *cam, M784_FITVIEW *view, M784_VECTOR *targets)
{
    M784_CAMFIT fit;
    float dist;
    M784_CamFitInit(&fit);
    fn_1_124C8(&fit, cam, view, targets);
    dist = fit.dist;
    M784_CamFitKill(&fit);
    return dist;
}

M784_CAMFIT *fn_1_12080(M784_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1139C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_13D00(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1139C(fit);
        }
    }
    return fit;
}

M784_VECTOR *fn_1_1214C(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_121E0(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

/* As fn_1_11FB4 for one target. */
float fn_1_1226C(M784_CAMERA *cam, M784_FITVIEW *view, M784_FITTARGET *target)
{
    M784_VECTOR targets;
    M784_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_13260(&targets, 1, &target);
    M784_CamFitInit(&fit);
    fn_1_124C8(&fit, cam, view, &targets);
    dist = fit.dist;
    M784_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1139C(targets.data);
    }
    return dist;
}

M784_VECTOR *fn_1_123A8(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_1243C(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}


void fn_1_124C8(M784_CAMFIT *fit, M784_CAMERA *cam, M784_FITVIEW *view, M784_VECTOR *targets)
{
    if (fn_1_12558(fit, cam, targets) > 0) {
        fn_1_12720(fit, view);
        fn_1_128C0(fit);
        fn_1_12B98(fit);
        fn_1_12C6C(fit, view);
        fn_1_12F7C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_12558(M784_CAMFIT *fit, M784_CAMERA *cam, M784_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_13CA4(&fit->pts);
    fit->rad.size = 0;
    fn_1_13A80(&fit->pts, num);
    fn_1_13358(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M784_FITTARGET *target = ((M784_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_1348C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_4B94(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_12720(M784_CAMFIT *fit, M784_FITVIEW *view)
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
void fn_1_128C0(M784_CAMFIT *fit)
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

void fn_1_12B98(M784_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_12C6C(M784_CAMFIT *fit, M784_FITVIEW *view)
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

void fn_1_12F7C(M784_CAMFIT *fit, M784_CAMERA *cam)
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

void fn_1_13044(M784_FITVIEW *view)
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
void fn_1_130D8(M784_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_13150(M784_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M784_VECTOR *fn_1_131A8(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_13D00(vec, 0);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_13208(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_13D00(vec, 0);
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_13260(M784_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M784_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1129C(2 * (num * 4));
        if (data == NULL) {
            fprintf(M784_STDERR, "Memory allocation failure");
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

void fn_1_13358(M784_VECTOR *vec, u32 num)
{
    M784_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1348C(M784_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M784_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_13A80(M784_VECTOR *vec, u32 num)
{
    M784_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_13CA4(M784_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_13D00(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M784_CamFromQuat(M784_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_13DA4(M784_CAMERA *cam, M784_CAMQUAT *src)
{
    M784_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_13E44(M784_CAMERA *cam, M784_CAMQUAT *dst)
{
    Mtx m;
    fn_1_11C34(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_13EA8(M784_CAMERA *cam, M784_CAMQUAT *a, M784_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M784_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_13FB8(M784_CAMERA *cam, M784_CAMERA *a, M784_CAMERA *b, float t)
{
    Mtx m;
    M784_CAMQUAT qa;
    M784_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_11C34(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_11C34(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M784_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


void *lbl_1_data_840[8] = { NULL, NULL, NULL, NULL, fn_1_144A0, fn_1_14498, fn_1_141C0, fn_1_14438 };

M784_CAMMOTION *fn_1_14128(M784_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1AE5C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_840;
    cam->listener.vtbl = &lbl_1_data_840[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_14250(cam, camBit);
    fn_1_1EFD8(&cam->model, 0x40000002);
    return cam;
}

M784_CAMMOTION *fn_1_141C0(M784_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_840;
        cam->listener.vtbl = &lbl_1_data_840[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1AF38(&cam->listener, 0);
        if (cam) {
            fn_1_1EF90(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1139C(cam);
        }
    }
    return cam;
}

void fn_1_14250(M784_CAMMOTION *cam, u16 camBit)
{
    fn_1_1EF90(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1F36C(&cam->model, 0);
    fn_1_20134(&cam->model, 1.0f, 1);
}

void fn_1_142DC(M784_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1438C(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_14338(M784_CAMMOTION *cam)
{
    if (fn_1_1438C(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_1438C(M784_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_143C0(M784_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_20098(&cam->model);
    return fn_1_1FFAC(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_14438(M784_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_202DC(&cam->model)) {
        fn_1_1EF90(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_14498(M784_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_14438
}
#else
void fn_1_14498(M784_LISTENER *listener)
{
    fn_1_14438((M784_CAMMOTION *)((u8 *)listener - offsetof(M784_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M784_CAMMOTION *fn_1_144A0(M784_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_141C0
}
#else
M784_CAMMOTION *fn_1_144A0(M784_LISTENER *listener, s16 del)
{
    return fn_1_141C0((M784_CAMMOTION *)((u8 *)listener - offsetof(M784_CAMMOTION, listener)), del);
}
#endif

M784_MODEL *fn_1_144A8(M784_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1EF90(model, -1);
        if (del > 0) {
            fn_1_1139C(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_10CC[196] = {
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

M784_CHARMODEL *fn_1_14500(M784_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1ED18(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M784_VECTOR *fn_1_1458C(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_15630(vec, 0);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_145EC(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_15630(vec, 0);
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_MODEL *fn_1_14644(M784_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1EF90(model, -1);
        }
        if (del > 0) {
            fn_1_1139C(model);
        }
    }
    return model;
}

M784_CHARMODEL *fn_1_146A4(M784_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M784_CHARMODEL *fn_1_146FC(M784_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M784_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_14F80(chr->motions.data, (M784_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_15630(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1EF90(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_1139C(chr);
        }
    }
    return chr;
}

void fn_1_14810(M784_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1EF90(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_14854(M784_CHARMODEL *chr, u32 dataNum)
{
    M784_CharMotAdd(chr, dataNum);
}

void fn_1_148E4(M784_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M784_CharMotAdd(chr, *p);
    }
}

void fn_1_1499C(M784_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_14DEC(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1F010(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1EFD8(&chr->model, attr & 0x40000007);
    }
}

void fn_1_14A6C(M784_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_14DEC(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_14B5C(M784_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_14DEC(chr, dataNum), attr);
}

void fn_1_14B98(M784_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_14BD4(M784_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_14C40(M784_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_14C74(M784_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_14CB8(M784_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_14CF4(M784_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_14DEC(chr, dataNum));
}

void fn_1_14D48(M784_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_14D90(M784_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_14DD8(M784_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_14DEC(M784_CHARMODEL *chr, u32 dataNum)
{
    M784_CHARMOT *begin = chr->motions.data;
    M784_CHARMOT *end = begin + chr->motions.size;
    M784_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_14DD8(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_10CC[dataNum & 0xFFFF]);
        M784_CharMotAdd(chr, dataNum);
        return ((M784_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_14F80(M784_CHARMOT *begin, M784_CHARMOT *end, M784_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_14FF8(M784_VECTOR *vec, M784_CHARMOT *pos, s32 num, M784_CHARMOT *value)
{
    M784_VectorInsert(vec, pos, num, value, sizeof(M784_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_15630(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_156BC(vec);
        if (vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_156BC(M784_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_15718(void) { }

void fn_1_1571C(void) { }

M784_DEBUGCAM *fn_1_15720(M784_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_11D44(&dbg->cam);
    return dbg;
}

void fn_1_15784(M784_DEBUGCAM *dbg, s32 a, s32 b) { }

M784_CAMERA *fn_1_15788(M784_CAMERA *dst, M784_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M784_BROADCASTER *lbl_1_bss_E8;
void *lbl_1_bss_18;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1478[4] = { NULL, NULL, fn_1_165BC, NULL };
void *lbl_1_data_1488[4] = { NULL, NULL, fn_1_19B78, NULL };


#define M784_SET_END(set) ((M784_TREENODE *)&(set)->root)
#define M784_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M784_TREENODE *M784_TreeMin(M784_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M784_TREENODE *M784_TreeNext(M784_TREENODE *node)
{
    M784_TREENODE *parent;
    if (node->right) {
        return M784_TreeMin(node->right);
    }
    while (node != (parent = M784_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M784_TreeLink(u32 *size, M784_TREENODE **rootp, M784_TREENODE **leftmostp, M784_TREENODE *parent, u8 left,
    u8 leftmost, M784_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M784_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_109A4(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M784_BroadcasterInit(M784_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M784_VECTOR empty;
    fn_1_17904(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1A874(&bc->queue, &qcomp, &empty);
    fn_1_19DF0(&empty, 0);
    lbl_1_bss_E8 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M784_BROADCASTER *fn_1_157E8(M784_BROADCASTER *bc)
{
    M784_BroadcasterInit(bc);
    return bc;
}

M784_EVQUEUE *fn_1_158A0(M784_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_19DF0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1139C(queue);
        }
    }
    return queue;
}

M784_EVQUEUE *fn_1_15908(M784_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_19DF0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1139C(queue);
        }
    }
    return queue;
}

M784_VECTOR *fn_1_15968(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19DF0(vec, 0);
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_TREE *fn_1_159C0(M784_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_16FD0(map, (M784_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

static inline void M784_BroadcasterKill(M784_BROADCASTER *bc)
{
    lbl_1_bss_E8 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_19DF0(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_16FD0(&bc->channels, (M784_CHNODE *)bc->channels.root);
    }
}

M784_BROADCASTER *fn_1_15A44(M784_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M784_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1139C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_15B10(M784_TREE *map, s32 ch, void *value)
{
    M784_INSRESULT result;
    M784_CHNODE *it;
    fn_1_16E0C(&it, map, &ch);
    if (it == (M784_CHNODE *)M784_TREE_END(map)) {
        M784_SET set;
        M784_CHPAIR pair;
        M784_CHPAIR copy;
        M784_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_17FE4(&set, &comp, &alloc);
        fn_1_19A40(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_17EE0(&copy.set, &pair.set);
        fn_1_177B0(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_17944(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_17944(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_17944(&set, set.root);
        }
    }
    fn_1_17DA4(&result, &it->set, &value);
}

M784_CHPAIR *fn_1_15CBC(M784_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17944(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1139C(pair);
        }
    }
    return pair;
}

M784_CHPAIR *fn_1_15D50(M784_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17944(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1139C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_15DE4(M784_TREE *map, void *value)
{
    M784_TREENODE *it = map->leftmost;
    M784_TREENODE *end = M784_TREE_END(map);
    while (it != end) {
        fn_1_16D70(&((M784_CHNODE *)it)->set, &value);
        fn_1_16F18(&it);
    }
}

void *fn_1_15E74(void *owner)
{
    M784_BROADCASTER *bc;
    lbl_1_bss_18 = owner;
    bc = fn_1_1129C(sizeof(M784_BROADCASTER));
    if (bc) {
        M784_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_15F48(void *owner, s16 del)
{
    if (owner) {
        M784_BROADCASTER *bc = lbl_1_bss_E8;
        if (bc) {
            M784_BroadcasterKill(bc);
            fn_1_1139C(bc);
        }
        if (owner) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_1139C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1604C(void)
{
    M784_BROADCASTER *bc = lbl_1_bss_E8;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_19BD0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M784_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1611C(bc, (M784_EVMSG *)event);
            fn_1_1A75C(&bc->queue);
        }
    }
}

static inline void M784_Dispatch(M784_BROADCASTER *bc, M784_EVMSG *msg)
{
    M784_CHNODE *it;
    fn_1_16E0C(&it, &bc->channels, &msg->ch);
    if (it != (M784_CHNODE *)M784_TREE_END(&bc->channels) && it->set.size) {
        M784_EVFUNC func;
        M784_TREENODE *node;
        M784_TREENODE *end = M784_SET_END(&it->set);
        func.func = fn_1_162E4;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_16F18(&node)) {
            func.func((M784_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1611C(M784_BROADCASTER *bc, M784_EVMSG *msg)
{
    M784_Dispatch(bc, msg);
}

u8 fn_1_162E4(M784_EVRECV *recv, M784_EVMSG *msg)
{
    ((void (*)(M784_EVRECV *, M784_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M784_Send(M784_EVMSG *msg, float delay)
{
    M784_BROADCASTER *bc = lbl_1_bss_E8;
    if (bc) {
        if (delay > 0.0f) {
            M784_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1A7E0(&bc->queue, &event);
        }
        else {
            M784_Dispatch(bc, msg);
        }
    }
}

void fn_1_16324(M784_EVMSG *msg, float delay)
{
    M784_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M784_EVRECV *fn_1_165A0(M784_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1488;
    recv->vtbl = lbl_1_data_1478;
    return recv;
}

M784_EVRECV *fn_1_165BC(M784_EVRECV *recv, s16 del)
{
    if (recv) {
        M784_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1478;
        bc = lbl_1_bss_E8;
        if (bc) {
            fn_1_15DE4(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1488;
        }
        if (del > 0) {
            fn_1_1139C(recv);
        }
    }
    return recv;
}

void fn_1_166A8(M784_EVRECV *recv, s32 ch)
{
    fn_1_15B10(&lbl_1_bss_E8->channels, ch, recv);
}

void fn_1_166FC(s32 ch, s32 p1, s32 p2, float delay)
{
    M784_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M784_Send(&msg, delay);
}

void fn_1_169C0(s32 ch, s32 p1, float delay)
{
    M784_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M784_Send(&msg, delay);
}

M784_TREE *fn_1_16C78(M784_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_16FD0(map, (M784_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

M784_SET *fn_1_16CF4(M784_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_17944(set, set->root);
        }
        if (del > 0) {
            fn_1_1139C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_16D70(M784_SET *set, void **value)
{
    M784_TREENODE *it;
    fn_1_18024(&it, set, value);
    if (it == M784_SET_END(set)) {
        return 0;
    }
    fn_1_18B24(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_16E0C(M784_CHNODE **result, M784_TREE *map, s32 *ch)
{
    M784_CHNODE *node = (M784_CHNODE *)map->root;
    M784_CHNODE *lower = (M784_CHNODE *)M784_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M784_CHNODE *)M784_TREE_END(map) || *ch < lower->ch) {
        *result = (M784_CHNODE *)M784_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_16F18(M784_TREENODE **it)
{
    *it = M784_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_16FD0(M784_TREE *map, M784_CHNODE *node)
{
    if (node->left) {
        fn_1_16FD0(map, node->left);
    }
    if (node->right) {
        fn_1_16FD0(map, node->right);
    }
    fn_1_15CBC((M784_CHPAIR *)&node->ch, -1);
    fn_1_1139C(node);
}

void *fn_1_17798(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_177A0(void *tree)
{
    return tree;
}

void *fn_1_177A4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_177AC(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_177B0(M784_INSRESULT *result, M784_TREE *map, void *pair)
{
    M784_CHPAIR *value = pair;
    M784_CHNODE *found = NULL;
    M784_CHNODE *parent = (M784_CHNODE *)M784_TREE_END(map);
    M784_CHNODE *node = (M784_CHNODE *)map->root;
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
        result->node = fn_1_1810C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_17904(M784_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M784_TREE_END(map);
    return map;
}

void fn_1_17944(M784_SET *set, M784_TREENODE *node)
{
    if (node->left) {
        fn_1_17944(set, node->left);
    }
    if (node->right) {
        fn_1_17944(set, node->right);
    }
    fn_1_1139C(node);
}

/* set::insert(value) */
void fn_1_17DA4(M784_INSRESULT *result, M784_SET *set, void **value)
{
    M784_TREENODE *found = NULL;
    M784_TREENODE *parent = M784_SET_END(set);
    M784_TREENODE *node = set->root;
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
        result->node = fn_1_1824C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M784_SET *fn_1_17EE0(M784_SET *dst, M784_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_18398(dst, src->root);
        M784_SET_PARENT(dst->root, M784_SET_END(dst));
        dst->leftmost = M784_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M784_SET_END(dst);
    }
    return dst;
}

void *fn_1_17FE4(M784_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M784_SET_END(set);
    return set;
}

/* set::find */
void fn_1_18024(M784_TREENODE **result, M784_SET *set, void **value)
{
    M784_TREENODE *node = set->root;
    M784_TREENODE *lower = M784_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M784_SET_END(set) || (u32)*value < lower->key) {
        *result = M784_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M784_CHNODE *fn_1_1810C(M784_TREE *map, M784_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M784_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M784_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1129C(sizeof(M784_CHNODE));
    if (node == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_19C7C(&map->root, (M784_CHPAIR *)&node->ch, pair);
    M784_TreeLink(&map->size, &map->root, &map->leftmost, (M784_TREENODE *)parent, left, leftmost, (M784_TREENODE *)node);
    return node;
}

M784_TREENODE *fn_1_1824C(M784_SET *set, M784_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M784_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M784_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1129C(sizeof(M784_TREENODE));
    if (node == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M784_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M784_TREENODE *fn_1_18398(M784_SET *set, M784_TREENODE *src)
{
    M784_TREENODE *node = fn_1_1129C(sizeof(M784_TREENODE));
    if (node == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_18398(set, src->left);
        M784_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_18398(set, src->right);
        M784_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_18A88(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_18AB4(M784_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_18AE0(M784_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_18B10(u32 *parentColor, M784_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_18B24(M784_SET *set, M784_TREENODE **it)
{
    M784_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M784_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_18C60(node, set->root);
    fn_1_1139C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_18C60(M784_TREENODE *z, M784_TREENODE *root)
{
    M784_TREENODE *y = z;
    M784_TREENODE *x;
    M784_TREENODE *xParent;
    M784_TREENODE *w;
    M784_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M784_TreeMin(y->right);
        x = y->right;
    }
    zParent = M784_TREE_PARENT(z);
    if (y != z) {
        M784_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M784_TREE_PARENT(y);
            if (x) {
                M784_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M784_SET_PARENT(z->right, y);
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
            M784_SET_PARENT(x, xParent);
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
    if (M784_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M784_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M784_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_10EAC(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M784_TREE_RED(w->left)) && (w->right == NULL || !M784_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M784_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M784_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_10DE4(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_10EAC(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M784_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_10DE4(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M784_TREE_RED(w->right)) && (w->left == NULL || !M784_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M784_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M784_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_10EAC(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_10DE4(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_19A40(void *pair, s32 ch, M784_SET *set)
{
    M784_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_17EE0(&p->set, set);
    return p;
}

M784_SET *fn_1_19A98(M784_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_17944(set, set->root);
        }
        if (del > 0) {
            fn_1_1139C(set);
        }
    }
    return set;
}

void *fn_1_19B1C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_1139C(owner);
        }
    }
    return owner;
}

M784_EVRECV *fn_1_19B78(M784_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1488;
        if (del > 0) {
            fn_1_1139C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_19BD0(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_19BE8(void *alloc) { }
void fn_1_19BEC(void *alloc) { }
void fn_1_19BF0(void *alloc) { }
void fn_1_19BF4(void *alloc) { }
void fn_1_19BF8(void *alloc) { }

void fn_1_19BFC(void *alloc, void *ptr)
{
    fn_1_1139C(ptr);
}

void fn_1_19C24(void *alloc) { }

void fn_1_19C28(void *alloc, void *ptr)
{
    fn_1_1139C(ptr);
}

void fn_1_19C50(void *alloc, void *pair)
{
    fn_1_15CBC(pair, -1);
}


void fn_1_19C7C(void *alloc, M784_CHPAIR *dst, M784_CHPAIR *src)
{
    if (dst) {
        fn_1_19CD0(dst, src);
    }
}


void *fn_1_19CD0(M784_CHPAIR *dst, M784_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_19D1C(&dst->set, &src->set);
    return dst;
}

M784_SET *fn_1_19D1C(M784_SET *dst, M784_SET *src)
{
    fn_1_17EE0(dst, src);
    return dst;
}

void fn_1_19D58(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_19D8C(void *alloc, u32 num)
{
    void *ptr = fn_1_1129C(num * sizeof(M784_TREENODE));
    if (ptr == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_19DF0(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19E7C(vec);
        if (vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_19E7C(M784_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_19ED8(M784_VECTOR *vec, M784_EVENT *first, M784_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M784_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M784_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1129C(num * sizeof(M784_EVENT));
        if (data == NULL) {
            fprintf(M784_STDERR, "Memory allocation failure");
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

void fn_1_1A058(M784_VECTOR *vec, M784_EVENT *pos, s32 num, M784_EVENT *value)
{
    M784_VectorInsert(vec, pos, num, value, sizeof(M784_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1A75C(M784_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M784_EVENT *data = queue->events.data;
    fn_1_1AA80(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1A7E0(M784_EVQUEUE *queue, M784_EVENT *event)
{
    u8 comp;
    M784_EVENT *data;
    fn_1_1A058(&queue->events, (M784_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1A958(data, data + queue->events.size, &comp);
}

M784_EVQUEUE *fn_1_1A874(M784_EVQUEUE *queue, u8 *comp, M784_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M784_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_19ED8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1ABA4(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1A958(M784_EVENT *first, M784_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M784_EVENT value;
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
void fn_1_1AA80(M784_EVENT *first, M784_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M784_EVENT value;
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
        fn_1_1AD2C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1ABA4(M784_EVENT *first, M784_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M784_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1AD2C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1AD2C(M784_EVENT *first, s32 len, s32 hole, M784_EVENT *value, u8 *comp)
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

M784_GOBJMAN *lbl_1_bss_14;


void *lbl_1_data_1508[4] = { NULL, NULL, fn_1_1AF38, NULL };
void *lbl_1_data_1580[4] = { NULL, NULL, fn_1_1D444, NULL };

void *fn_1_1AE18(void *a, void *b)
{
    return b;
}

void fn_1_1AE20(char *msg)
{
    fprintf(M784_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M784_LISTENER *fn_1_1AE5C(M784_LISTENER *obj, s32 eventId)
{
    fn_1_1D4FC(&obj->node);
    obj->vtbl = lbl_1_data_1508;
    obj->eventId = eventId;
    fn_1_1B2E0(lbl_1_bss_14, obj);
    return obj;
}

M784_LISTENER *fn_1_1AEE0(M784_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1D508(&obj->node, 0);
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

M784_LISTENER *fn_1_1AF38(M784_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1508;
        if (obj) {
            fn_1_1D508(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

M784_GOBJMAN *fn_1_1AFA4(M784_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_14 = man;
    fn_1_1C798(&man->lists, &comp[4], &comp[5]);
    fn_1_1CD98(&man->pre, &comp[2], &comp[3]);
    fn_1_1CD98(&man->post, &comp[0], &comp[1]);
    return man;
}

M784_TREE *fn_1_1B030(M784_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C7D8(map, map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M784_GOBJMAN *fn_1_1B0B4(M784_GOBJMAN *man, s16 del)
{
    if (man) {
        M784_TREENODE *it = man->lists.leftmost;
        M784_TREENODE *end = M784_TREE_END(&man->lists);
        while (it != end) {
            M784_LINKNODE *head = it->value;
            M784_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M784_LISTENER *obj = (M784_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M784_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1D508(head2, 0);
                fn_1_1139C(head2);
            }
            fn_1_16F18(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1C7D8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1C7D8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1C1D8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_1139C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1B2E0(M784_GOBJMAN *man, M784_LISTENER *obj)
{
    M784_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1BD54(&it, &man->lists, &id);
    if (it == M784_TREE_END(&man->lists)) {
        M784_LINKNODE *head = fn_1_1129C(sizeof(M784_LINKNODE));
        M784_TREEPAIR pair;
        M784_INSRESULT result;
        if (head) {
            fn_1_1D4FC(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1C644(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1D5C0(&obj->node, it->value);
}

void fn_1_1B3C8(M784_LINKNODE *node)
{
    M784_LISTENER *obj = (M784_LISTENER *)node;
    ((void (*)(M784_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1B3FC(M784_GOBJMAN *man, M784_TREEPAIR *pair)
{
    s32 id = pair->key;
    M784_TREENODE *it;
    if (fn_1_1B9B4(id)) {
        fn_1_1C0CC(&it, &man->pre, &id);
        if (it != M784_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1BE60(&man->pre, &id)->value)();
        }
        fn_1_1D240(pair->value, fn_1_1B3C8);
        fn_1_1C0CC(&it, &man->post, &id);
        if (it != M784_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1BE60(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1B568(void)
{
    M784_GOBJMAN *man = lbl_1_bss_14;
    M784_TREENODE *it = man->lists.leftmost;
    M784_TREENODE *end = M784_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1B3FC(man, (M784_TREEPAIR *)&it->key);
        fn_1_16F18(&it);
    }
}

static inline void M784_HookSet(M784_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1BF88(map, &id);
    }
    else {
        M784_TREENODE *it;
        fn_1_1C0CC(&it, map, &id);
        if (it == M784_TREE_END(map)) {
            M784_TREEPAIR pair;
            M784_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1CC44(&result, map, &pair);
        }
        else {
            fn_1_1BE60(map, &id)->value = func;
        }
    }
}

void fn_1_1B718(s32 id, void (*func)(void))
{
    M784_HookSet(&lbl_1_bss_14->pre, id, func);
}

void fn_1_1B820(s32 id, void (*func)(void))
{
    M784_HookSet(&lbl_1_bss_14->post, id, func);
}

static inline M784_LINKNODE *M784_ListGet(s32 id)
{
    M784_GOBJMAN *man = lbl_1_bss_14;
    M784_TREENODE *it;
    fn_1_1BD54(&it, &man->lists, &id);
    if (it == M784_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M784_LINKNODE *fn_1_1B928(s32 id)
{
    return M784_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1B9B4(s32 id)
{
    M784_LINKNODE *head = M784_ListGet(id);
    M784_LINKNODE *node;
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
void fn_1_1BAA8(s32 id, M784_VECTOR *out)
{
    M784_LINKNODE *head;
    M784_LINKNODE *node;
    out->size = 0;
    head = M784_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_4B94(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M784_TREE *fn_1_1BBD8(M784_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C7D8(map, map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

M784_TREE *fn_1_1BC54(M784_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C1D8(map, map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

M784_TREE *fn_1_1BCD8(M784_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C1D8(map, map->root);
        }
        if (del > 0) {
            fn_1_1139C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M784_MapFindS32(M784_TREENODE **result, M784_TREE *map, s32 *key)
{
    M784_TREENODE *node = map->root;
    M784_TREENODE *lower = M784_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M784_TREE_END(map) || *key < (s32)lower->key) {
        *result = M784_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M784_TREENODE *M784_MapInsertPosS32(M784_TREE *map, s32 key, M784_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M784_TREENODE *found = NULL;
    M784_TREENODE *parent = M784_TREE_END(map);
    M784_TREENODE *node = map->root;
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

void fn_1_1BD54(M784_TREENODE **result, M784_TREE *map, s32 *key)
{
    M784_MapFindS32(result, map, key);
}

/* operator[] */
M784_TREEPAIR *fn_1_1BE60(M784_TREE *map, s32 *key)
{
    M784_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M784_TREENODE *found = M784_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M784_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M784_TREEPAIR *)&fn_1_1CF40(map, parent, left, leftmost, &pair)->key;
    }
    return (M784_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1BF88(M784_TREE *map, s32 *key)
{
    M784_TREENODE *it;
    M784_MapFindS32(&it, map, key);
    if (it == M784_TREE_END(map)) {
        return 0;
    }
    fn_1_1D0A8(map, &it);
    return 1;
}

void fn_1_1C0CC(M784_TREENODE **result, M784_TREE *map, s32 *key)
{
    M784_MapFindS32(result, map, key);
}


void fn_1_1C1D8(M784_TREE *map, M784_TREENODE *node)
{
    if (node->left) {
        fn_1_1C1D8(map, node->left);
    }
    if (node->right) {
        fn_1_1C1D8(map, node->right);
    }
    fn_1_1139C(node);
}

void *fn_1_1C638(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1C640(void *tree)
{
    return tree;
}

void fn_1_1C644(M784_INSRESULT *result, M784_TREE *map, M784_TREEPAIR *pair)
{
    M784_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M784_TREENODE *found = M784_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CDD8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1C798(M784_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M784_TREE_END(map);
}

void fn_1_1C7D8(M784_TREE *map, M784_TREENODE *node)
{
    if (node->left) {
        fn_1_1C7D8(map, node->left);
    }
    if (node->right) {
        fn_1_1C7D8(map, node->right);
    }
    fn_1_1139C(node);
}

void *fn_1_1CC38(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1CC40(void *tree)
{
    return tree;
}

void fn_1_1CC44(M784_INSRESULT *result, M784_TREE *map, M784_TREEPAIR *pair)
{
    M784_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M784_TREENODE *found = M784_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CF40(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1CD98(M784_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M784_TREE_END(map);
}

static inline M784_TREENODE *M784_MapNodeNew(M784_TREE *map, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair)
{
    M784_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M784_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1129C(sizeof(M784_TREENODE));
    if (node == NULL) {
        fprintf(M784_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M784_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M784_TREENODE *fn_1_1CDD8(M784_TREE *map, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair)
{
    return M784_MapNodeNew(map, parent, left, leftmost, pair);
}

M784_TREENODE *fn_1_1CF40(M784_TREE *map, M784_TREENODE *parent, u8 left, u8 leftmost, M784_TREEPAIR *pair)
{
    return M784_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1D0A8(M784_TREE *map, M784_TREENODE **it)
{
    M784_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M784_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_18C60(node, map->root);
    fn_1_1139C(node);
    map->size--;
}

void *fn_1_1D1E4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1D240(M784_LINKNODE *list, void (*func)(M784_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M784_LINKNODE tmp;
        fn_1_1D4FC(&tmp);
        fn_1_1D5F0(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M784_LINKNODE *node = tmp.next;
            fn_1_1D56C(node);
            fn_1_1D5C0(node, list);
            func(node);
        }
        fn_1_1D508(&tmp, 0);
    }
}

M784_LINKNODE *fn_1_1D330(M784_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D508(node, 0);
        if (del > 0) {
            fn_1_1139C(node);
        }
    }
    return node;
}

void fn_1_1D388(void *alloc) { }
void fn_1_1D38C(void *alloc) { }
void fn_1_1D390(void *alloc) { }
void fn_1_1D394(void *alloc) { }

void fn_1_1D398(void *alloc, void *ptr)
{
    fn_1_1139C(ptr);
}

void fn_1_1D3C0(void *alloc) { }

void fn_1_1D3C4(void *alloc, void *ptr)
{
    fn_1_1139C(ptr);
}

void fn_1_1D3EC(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M784_HOOKOBJ *fn_1_1D3F0(M784_HOOKOBJ *obj)
{
    fn_1_1EC10(&obj->model, fn_1_1D4B8);
    obj->vtbl = lbl_1_data_1580;
    fn_1_1F518(&obj->model, obj);
    return obj;
}

M784_HOOKOBJ *fn_1_1D444(M784_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1580;
        if (obj && obj) {
            fn_1_1EF90(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

void fn_1_1D4B8(HU3D_MODEL *model, Mtx *mtx)
{
    M784_HOOKOBJ *obj = model->hookData;
    ((void (*)(M784_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_1D4FC(M784_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M784_LINKNODE *fn_1_1D508(M784_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1139C(node);
        }
    }
    return node;
}

void fn_1_1D56C(M784_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1D590(M784_LINKNODE *node, M784_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1D5C0(M784_LINKNODE *node, M784_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1D5F0(M784_LINKNODE *src, M784_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M784_LINKNODE *first = src->next;
        M784_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1D678(M784_LINKNODE *list, u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M784_LINKNODE *node;
        M784_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1D730(comp, list->next);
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
M784_LINKNODE *fn_1_1D730(u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *), M784_LINKNODE *list)
{
    M784_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1DDD8(&list);
    list = fn_1_1D730(comp, list);
    second = fn_1_1D730(comp, second);
    return fn_1_1DE2C(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M784_LINKNODE *fn_1_1DDD8(M784_LINKNODE **list)
{
    M784_LINKNODE *fast = *list;
    M784_LINKNODE *second;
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

M784_LINKNODE *fn_1_1DE2C(u8 (*comp)(M784_LINKNODE *, M784_LINKNODE *), M784_LINKNODE *a, M784_LINKNODE *b)
{
    M784_LINKNODE head;
    M784_LINKNODE *tail = &head;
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

M784_MGCORE *lbl_1_bss_74;
u8 lbl_1_bss_FC;
u8 lbl_1_bss_FD;
s32 lbl_1_bss_F4;

void *lbl_1_data_1590[6] = { NULL, NULL, fn_1_1DF5C, NULL, fn_1_1EA10, NULL };


#define M784_GW_MGNO (GwSystem.mgNo)

M784_MGCORE *fn_1_1DED8(M784_MGCORE *core)
{
    s32 i;
    lbl_1_bss_74 = core;
    core->vtbl = lbl_1_data_1590;
    core->timer = 0;
    core->retVal = 1;
    fn_1_23848();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M784_MGCORE *fn_1_1DF5C(M784_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1590;
        if (MgDataTbl[M784_GW_MGNO].type != 3) {
            M784_MGCORE *cur = lbl_1_bss_74;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_74 = NULL;
        }
        if (del > 0) {
            fn_1_1139C(core);
        }
    }
    return core;
}

void fn_1_1E064(M784_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M784_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E164);
}

void fn_1_1E0E8(M784_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M784_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E164);
}

/* Leave the music playing on exit. */
void fn_1_1E150(void)
{
    lbl_1_bss_FD = 1;
}

void fn_1_1E164(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1E820();
        if (!lbl_1_bss_FD) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1E274;
    }
    else {
        fn_1_1E208(lbl_1_bss_74);
    }
}

static inline u8 M784_CoreUpdate(M784_MGCORE *core)
{
    u8 done;
    ((void (*)(M784_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1E208(M784_MGCORE *core)
{
    return M784_CoreUpdate(core);
}

void fn_1_1E274(OMOBJ *obj)
{
    M784_MGCORE *core = lbl_1_bss_74;
    if (WipeCheckEnd()) {
        M784_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M784_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M784_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_FC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1E370(s32 player)
{
    s32 *players = lbl_1_bss_74->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1E3E4(s32 player)
{
    s32 *players = lbl_1_bss_74->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1E458(void)
{
    M784_MGCORE *core = lbl_1_bss_74;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1E4B8(void)
{
    M784_MGCORE *core = lbl_1_bss_74;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1E518(void)
{
    M784_MGCORE *core = lbl_1_bss_74;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1E594(void)
{
    M784_MGCORE *core = lbl_1_bss_74;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_F4;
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

void fn_1_1E774(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M784_MGCORE *core = lbl_1_bss_74;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1E7F4(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1E820(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1E84C(void)
{
    lbl_1_bss_FC = 1;
    omSysExitReq = 1;
}

void fn_1_1E870(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1E874(M784_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_23A1C(thread, 0);
    }
}

void fn_1_1E8D4(M784_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_23A1C(thread, 0);
    }
}

void *fn_1_1E934(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_74 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_F0;
s32 lbl_1_bss_F8;

void fn_1_1E990(void)
{
    lbl_1_bss_F0 = fn_1_6008(2);
    lbl_1_bss_F4 = fn_1_5FF4(3.5);
    lbl_1_bss_F8 = fn_1_5FF4(3.5);
}

void fn_1_1EA10(M784_MGCORE *core) { }

u8 lbl_1_bss_100;
u8 lbl_1_bss_101;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M784_ModelAttrInit(M784_MODEL *model)
{
    if (lbl_1_bss_100) {
        fn_1_1EFD8(model, 0x4000);
    }
    if (lbl_1_bss_101) {
        fn_1_1EFD8(model, 0x40000040);
        fn_1_1EFD8(model, 0x40000001);
    }
}

void fn_1_1EA14(M784_MODEL *model)
{
    M784_ModelAttrInit(model);
}

M784_MODEL *fn_1_1EA90(M784_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M784_ModelAttrInit(model);
    return model;
}


M784_MODEL *fn_1_1EB2C(M784_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1EB70(model, dataNum);
    return model;
}

void fn_1_1EB70(M784_MODEL *model, u32 dataNum)
{
    fn_1_1EF90(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M784_ModelAttrInit(model);
}

M784_MODEL *fn_1_1EC10(M784_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M784_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1ECAC(s32 type)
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

M784_MODEL *fn_1_1ED18(M784_MODEL *model, s32 charNo, s32 type)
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
    M784_ModelAttrInit(model);
    return model;
}

M784_MODEL *fn_1_1EE2C(M784_MODEL *model, M784_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M784_ModelAttrInit(model);
    return model;
}

M784_MODEL *fn_1_1EEDC(M784_MODEL *model, M784_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M784_ModelAttrInit(model);
    return model;
}

void fn_1_1EF90(M784_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1EFD8(M784_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F010(M784_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F048(M784_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F07C(M784_MODEL *model, M784_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F0F8(M784_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F140(M784_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1F188(M784_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1F1D0(M784_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1F218(M784_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1F268(M784_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1F2A4(M784_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1F2EC(M784_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1F334(M784_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1F36C(M784_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1F3A4(M784_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1F3DC(M784_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1F428(M784_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_1F490(M784_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1F4D4(M784_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1F518(M784_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1F538(M784_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1F558(M784_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1F5C0(M784_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1F604(M784_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M784_ModelObjNames(M784_MODEL *model, M784_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_4B94(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1F650(M784_MODEL *model, M784_VECTOR *out)
{
    M784_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1F6FC(M784_MODEL *model, M784_VECTOR *out, char *exclude)
{
    M784_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_13260(&names, 1, &exclude);
    fn_1_1F8B4(model, out, &names);
    if (names.data) {
        fn_1_1139C(names.data);
    }
}

M784_VECTOR *fn_1_1F794(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_1F828(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1F8B4(M784_MODEL *model, M784_VECTOR *out, M784_VECTOR *exclude)
{
    u32 i;
    M784_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2063C(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1FA30(M784_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M784_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_1FA60(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1FAC4(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1FB28(M784_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_1FB58(M784_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1FB88(M784_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1FBC0(M784_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1FBF0(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1FC54(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1FCB4(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1FD14(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M784_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_1FDA8(M784_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M784_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_1FE3C(M784_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_1FE8C(M784_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_1FEC4(M784_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_1FEFC(M784_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_1FF34(M784_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_1FFAC(M784_MODEL *model)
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

float fn_1_20030(M784_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_20064(M784_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_20098(M784_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_200CC(M784_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_20100(M784_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_20134(M784_MODEL *model, float speed, u8 perSecond)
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

void fn_1_2023C(M784_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_202DC(M784_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_20344(M784_MODEL *model)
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

u8 fn_1_2046C(M784_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_204B0(M784_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_204E0(M784_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_20510(M784_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_20550(M784_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_20590(M784_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_205C0(M784_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_20614(void)
{
    lbl_1_bss_100 = 1;
}

void fn_1_20628(void)
{
    lbl_1_bss_101 = 1;
}

/* vector<char *>::erase */
char **fn_1_2063C(M784_VECTOR *vec, char **pos)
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

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_206CC(M784_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_20740(M784_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M784_MTNext(M784_MT *mt)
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

u32 fn_1_20904(M784_MT *mt)
{
    return M784_MTNext(mt);
}

s32 fn_1_20A90(M784_MT *mt)
{
    return M784_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_20C28(M784_MT *mt)
{
    return 2.3283064e-10f * (float)M784_MTNext(mt);
}

/* [0, 1) */
float fn_1_20DEC(M784_MT *mt)
{
    return 2.3283064e-10f * (float)M784_MTNext(mt);
}

/* (0, 1) */
float fn_1_20FB0(M784_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M784_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_21184(M784_MT *mt)
{
    u32 a = M784_MTNext(mt) >> 5;
    u32 b = M784_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_214FC(M784_MT *mt)
{
    return 1.1920929e-07f * (float)(M784_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M784_PlayerPad(M784_PLAYER *player)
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

M784_MT lbl_1_bss_108;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_15FA = 0;

u8 lbl_1_data_15F8 = TRUE;

M784_PLAYER *fn_1_216CC(M784_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_2178C(player, playerNo);
    fn_1_14500(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M784_PLAYER *fn_1_21734(M784_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_146FC(&player->chr, 0);
        if (del > 0) {
            fn_1_1139C(player);
        }
    }
    return player;
}

void fn_1_2178C(M784_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_21794(M784_PLAYER *player)
{
    s32 pad;
    if (fn_1_21834(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_217FC(M784_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_21818(M784_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_21834(M784_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_21860(M784_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_2187C(M784_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_15F8) {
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

BOOL fn_1_2194C(void)
{
    M784_VECTOR pads;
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
    fn_1_22724(&pads, 4, (u16 *)&lbl_1_data_15FA);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_22820(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_1139C(pads.data);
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
        fn_1_1139C(pads.data);
    }
    return result;
}

M784_VECTOR *fn_1_21B04(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_21B98(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

u16 fn_1_21C24(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_21CD4(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_21D84(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_21E34(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_21EFC(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_21FC4(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_2208C(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_22154(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_2221C(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_222E4(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_22390(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_2243C(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_224E8(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_22594(M784_PLAYER *player)
{
    s32 pad = M784_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_22640(M784_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_22690(u8 on)
{
    lbl_1_data_15F8 = on;
}

M784_VECTOR *fn_1_226A0(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_1139C(vec->data);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_22724(M784_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M784_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1129C(2 * (num * 2));
        if (data == NULL) {
            fprintf(M784_STDERR, "Memory allocation failure");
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

void fn_1_22820(M784_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M784_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_22BD0(u32 seed)
{
    fn_1_206CC(&lbl_1_bss_108, seed);
}

s32 fn_1_22C00(void)
{
    return fn_1_20A90(&lbl_1_bss_108);
}

/* [0, max) */
s32 fn_1_22C28(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_20A90(&lbl_1_bss_108) % max;
    }
    return value;
}

float fn_1_22C84(void)
{
    return fn_1_214FC(&lbl_1_bss_108);
}

float fn_1_22CAC(float max)
{
    return max * fn_1_21184(&lbl_1_bss_108);
}

float fn_1_22CE4(float min, float max)
{
    return min + (max - min) * fn_1_20C28(&lbl_1_bss_108);
}

void fn_1_22D34(void)
{
    fn_1_206CC(&lbl_1_bss_108, 5489);
}
