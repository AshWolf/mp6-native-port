#include "REL/m711DLL.h"
#include "REL/m711DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M711_PANINFO lbl_1_data_578[16] = { { 48, 80, 1.2f } };
M711_VOLINFO lbl_1_data_638 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M711_CameraGet(u16 mask)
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

static inline M711_PANINFO *M711_PanInfoGet(u16 mask)
{
    s32 i;
    M711_PANINFO *info = lbl_1_data_578;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_578;
}

static inline s32 M711_VolumeCalc(float dist)
{
    M711_VOLINFO *vol = &lbl_1_data_638;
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

static inline void M711_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M711_PANINFO *info = lbl_1_data_578;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M711_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M711_PANINFO *info)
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

static inline s16 M711_PanCalc(HuVecF *screen, M711_PANINFO *info)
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

static inline float M711_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M711_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M711_PanGet(u16 mask, HuVecF *pos)
{
    M711_PANINFO *info = M711_PanInfoGet(mask);
    HU3D_CAMERA *cam = M711_CameraGet(mask);
    HuVecF screen;
    M711_Project(pos, &screen, cam, info);
    return M711_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_E750(u16 mask)
{
    return M711_CameraGet(mask);
}

M711_PANINFO *fn_1_E7B4(u16 mask)
{
    return M711_PanInfoGet(mask);
}

float fn_1_E818(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M711_PANINFO *info)
{
    return M711_Project(pos, out, cam, info);
}

s32 fn_1_E96C(float dist)
{
    return M711_VolumeCalc(dist);
}

s16 fn_1_EA60(HuVecF *screen, M711_PANINFO *info)
{
    return M711_PanCalc(screen, info);
}

s32 fn_1_EB50(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_EB78(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_EBA0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M711_VOLINFO *vol = &lbl_1_data_638;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_EBCC(void) { }

void fn_1_EBD0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M711_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_EC30(s32 layout)
{
    switch (layout) {
        case 0:
            M711_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M711_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M711_PanSet(1, 48, 64, 0.6f);
            M711_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M711_PanSet(5, 48, 64, 1.2f);
            M711_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M711_PanSet(1, 48, 56, 0.3f);
            M711_PanSet(2, 56, 64, 0.3f);
            M711_PanSet(4, 64, 72, 0.3f);
            M711_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_F058(u16 camMask, HuVecF *pos)
{
    return M711_VolumeCalc(M711_CameraDist(camMask, pos));
}

s16 fn_1_F1DC(u16 mask, HuVecF *pos)
{
    return M711_PanGet(mask, pos);
}

void fn_1_F474(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M711_PANINFO *info = M711_PanInfoGet(mask);
    HU3D_CAMERA *cam = M711_CameraGet(mask);
    HuVecF screen;
    float dist = M711_Project(pos, &screen, cam, info);
    *vol = (s16)M711_VolumeCalc(dist);
    *pan = M711_PanCalc(&screen, info);
}

s32 fn_1_F854(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M711_PanGet(mask, pos));
}

void fn_1_FB14(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M711_PanGet(mask, pos), delay);
}

s32 fn_1_FDDC(u16 mask, s32 seId, HuVecF *pos)
{
    M711_PANINFO *info = M711_PanInfoGet(mask);
    HU3D_CAMERA *cam = M711_CameraGet(mask);
    HuVecF screen;
    float dist = M711_Project(pos, &screen, cam, info);
    s32 vol = M711_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M711_PanCalc(&screen, info));
}

void fn_1_101D4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M711_PANINFO *info = M711_PanInfoGet(mask);
    HU3D_CAMERA *cam = M711_CameraGet(mask);
    HuVecF screen;
    float dist = M711_Project(pos, &screen, cam, info);
    s32 vol = M711_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M711_PanCalc(&screen, info), delay);
}

s16 fn_1_105D4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M711_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_108A4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M711_PanGet(mask, pos));
}

BOOL fn_1_10B64(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M711_VolumeCalc(M711_CameraDist(mask, pos))) == 0;
}

void fn_1_10D04(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M711_VolumeCalc(M711_CameraDist(mask, pos)));
}

void fn_1_10E9C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M711_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M711_VolumeCalc(M711_CameraDist(mask, pos)));
}

BOOL fn_1_112E8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M711_TREE *lbl_1_bss_380;

#define M711_TREE_PARENT(node) ((M711_TREENODE *)((node)->parentColor & ~1))
#define M711_TREE_RED(node) ((node)->parentColor & 1)
#define M711_TREE_END(tree) ((M711_TREENODE *)&(tree)->root)

static inline M711_TREE *M711_AnimCacheCreate(void)
{
    M711_TREE *tree = lbl_1_bss_380;
    if (tree == NULL) {
        tree = fn_1_12BF4(sizeof(M711_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_380 = tree;
            fn_1_120CC(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M711_TreeClear(M711_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_11C60(tree, tree->root);
    }
}

static inline ANIMDATA *M711_AnimCacheGet(u32 dataNum)
{
    M711_TREE *tree = lbl_1_bss_380;
    M711_TREENODE *it;
    ANIMDATA *anim;
    fn_1_11B54(&it, tree, &dataNum);
    if (it != M711_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_11A2C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;

M711_TREE *fn_1_11320(void)
{
    return M711_AnimCacheCreate();
}

M711_TREE *fn_1_113A0(M711_TREE *tree, s16 del)
{
    if (tree) {
        M711_TreeClear(tree);
        if (del > 0) {
            fn_1_12CF4(tree);
        }
    }
    return tree;
}

void fn_1_11424(void)
{
    M711_TREE *tree = lbl_1_bss_380;
    if (tree) {
        M711_TreeClear(tree);
        if (tree) {
            lbl_1_bss_380 = NULL;
        }
        fn_1_12CF4(tree);
    }
}

ANIMDATA *fn_1_114C0(u32 dataNum)
{
    return M711_AnimCacheGet(dataNum);
}

M711_TREE *fn_1_11580(void)
{
    return M711_AnimCacheCreate();
}

void fn_1_11600(void)
{
    M711_TREE *tree = lbl_1_bss_380;
    if (tree) {
        M711_TreeClear(tree);
        if (tree) {
            lbl_1_bss_380 = NULL;
        }
        fn_1_12CF4(tree);
    }
}

void fn_1_1169C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M711_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1178C(u32 dataNum)
{
    return M711_AnimCacheGet(dataNum);
}

void fn_1_11868(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M711_AnimCacheGet(dataNum);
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

M711_TREE *fn_1_119B0(M711_TREE *tree, s16 del)
{
    if (tree) {
        M711_TreeClear(tree);
        if (del > 0) {
            fn_1_12CF4(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M711_TREEPAIR *fn_1_11A2C(M711_TREE *tree, u32 *key)
{
    M711_TREENODE *found = NULL;
    M711_TREENODE *parent = M711_TREE_END(tree);
    M711_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M711_TREEPAIR pair;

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
        return (M711_TREEPAIR *)&fn_1_1210C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M711_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_11B54(M711_TREENODE **result, M711_TREE *tree, u32 *key)
{
    M711_TREENODE *node = tree->root;
    M711_TREENODE *lower = M711_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M711_TREE_END(tree) || *key < lower->key) {
        *result = M711_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_128A4(M711_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_11C60(M711_TREE *tree, M711_TREENODE *node)
{
    if (node->left) {
        fn_1_11C60(tree, node->left);
    }
    if (node->right) {
        fn_1_11C60(tree, node->right);
    }
    fn_1_128D0(fn_1_120C8(tree), &node->key);
    fn_1_128A8(fn_1_120C0(tree), node, 1);
}

void *fn_1_120C0(M711_TREE *tree)
{
    return &tree->root;
}

void *fn_1_120C8(M711_TREE *tree)
{
    return tree;
}

M711_TREE *fn_1_120CC(M711_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M711_TREE_END(tree);
    return tree;
}

M711_TREENODE *fn_1_1210C(M711_TREE *tree, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair)
{
    M711_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M711_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12BF4(sizeof(M711_TREENODE));
    if (node == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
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
    fn_1_12274(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_12274(M711_TREENODE *x, M711_TREENODE *root)
{
    M711_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M711_TREE_RED(M711_TREE_PARENT(x))) {
        M711_TREENODE *parent = M711_TREE_PARENT(x);
        M711_TREENODE *grand = M711_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M711_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_1277C(x, &root);
                }
                M711_TREE_PARENT(x)->parentColor &= ~1;
                M711_TREE_PARENT(M711_TREE_PARENT(x))->parentColor |= 1;
                fn_1_126B4(M711_TREE_PARENT(M711_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M711_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_126B4(x, &root);
                }
                M711_TREE_PARENT(x)->parentColor &= ~1;
                M711_TREE_PARENT(M711_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1277C(M711_TREE_PARENT(M711_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_126B4(M711_TREENODE *x, M711_TREENODE **root)
{
    M711_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M711_TREE_PARENT(x)->left) {
        M711_TREE_PARENT(x)->left = y;
    }
    else {
        M711_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_1277C(M711_TREENODE *x, M711_TREENODE **root)
{
    M711_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M711_TREE_PARENT(x)->left) {
        M711_TREE_PARENT(x)->left = y;
    }
    else {
        M711_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M711_TREE *fn_1_12844(M711_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_380 = NULL;
        if (del > 0) {
            fn_1_12CF4(tree);
        }
    }
    return tree;
}

void fn_1_128A0(void *alloc) { }

void fn_1_128A4(M711_TREE *tree) { }

void fn_1_128A8(void *alloc, M711_TREENODE *node, s32 num)
{
    fn_1_12CF4(node);
}

void fn_1_128D0(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_98; /* heap size (game rodata) */
const s32 lbl_1_rodata_8B0 = 1; /* heap kind */

M711_MEMMAN *lbl_1_bss_388;

static inline void *M711_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_8B0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_128D4(s32 size)
{
    return M711_HeapAlloc(size);
}

void fn_1_12958(void)
{
    if (lbl_1_bss_388 == NULL) {
        s32 size = lbl_1_rodata_98;
        lbl_1_bss_388 = fn_1_12E50(M711_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M711_DTORLINK *lbl_1_bss_390;

void fn_1_12A24(void *obj, void (*dtor)(void *, s32), M711_DTORLINK *link)
{
    link->next = lbl_1_bss_390;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_390 = link;
}

/* __destroy_global_chain */
void fn_1_12A4C(void)
{
    M711_DTORLINK *link;
    while ((link = lbl_1_bss_390) != NULL) {
        lbl_1_bss_390 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_12AAC(void *ptmf)
{
    M711_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_12ADC(void *a, void *b)
{
    M711_PTMF *p = a;
    M711_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_12BF4(u32 size)
{
    void *ptr;
    if (lbl_1_bss_388 == NULL) {
        fn_1_12958();
    }
    ptr = fn_1_13040(lbl_1_bss_388, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_12C74(u32 size)
{
    void *ptr;
    if (lbl_1_bss_388 == NULL) {
        fn_1_12958();
    }
    ptr = fn_1_13040(lbl_1_bss_388, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_12CF4(void *ptr)
{
    if (!lbl_1_bss_388) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_12EA0(lbl_1_bss_388, ptr);
}

void fn_1_12D58(void *ptr)
{
    if (!lbl_1_bss_388) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_12EA0(lbl_1_bss_388, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_12DBC(M711_MEMMAN *man, M711_MEMBLOCK *block, s32 size)
{
    M711_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M711_MEMBLOCK *)((u8 *)block + size);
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

M711_MEMMAN *fn_1_12E50(void *buf, s32 size)
{
    M711_MEMMAN *man = buf;
    fn_1_12FC8(man, man + 1, size - sizeof(M711_MEMMAN));
    return man;
}

void fn_1_12EA0(M711_MEMMAN *man, void *ptr)
{
    M711_MEMBLOCK *block;
    M711_MEMBLOCK *next;
    M711_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M711_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_12F84(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_12F84(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_12F84(M711_MEMMAN *man, M711_MEMBLOCK *block)
{
    M711_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_12FC8(M711_MEMMAN *man, void *start, s32 size)
{
    M711_MEMBLOCK *first = (M711_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_13040(M711_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M711_MEMBLOCK);
    return fn_1_12DBC(man, fn_1_130A8(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M711_MEMBLOCK *fn_1_130A8(M711_MEMMAN *man, u32 size)
{
    M711_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M711_MEMBLOCK *block = *link;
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
void fn_1_13100(M711_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_134E4(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_131C4(M711_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_134E4(cam, &right, &up, &back);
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
void fn_1_1341C(M711_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_13488(M711_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_134E4(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_134E4(M711_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1358C(M711_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_135E0(M711_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_13648(cam, &world);
}

void fn_1_13648(M711_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_1369C(M711_CAMERA *cam)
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
void fn_1_13730(M711_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_1379C(M711_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_13854(M711_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_13894(M711_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_138D4(M711_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M711_CamFitInit(M711_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M711_CamFitKill(M711_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_12CF4(fit->rad.data);
    }
    fn_1_15538(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_1390C(M711_CAMERA *cam, M711_FITVIEW *view, M711_VECTOR *targets)
{
    M711_CAMFIT fit;
    float dist;
    M711_CamFitInit(&fit);
    fn_1_13D00(&fit, cam, view, targets);
    dist = fit.dist;
    M711_CamFitKill(&fit);
    return dist;
}

M711_CAMFIT *fn_1_139D8(M711_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_12CF4(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_15538(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_12CF4(fit);
        }
    }
    return fit;
}

M711_VECTOR *fn_1_13AA4(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

M711_VECTOR *fn_1_13B38(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

/* As fn_1_1390C for one target. */
float fn_1_13BC4(M711_CAMERA *cam, M711_FITVIEW *view, M711_FITTARGET *target)
{
    M711_VECTOR targets;
    M711_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_14A98(&targets, 1, &target);
    M711_CamFitInit(&fit);
    fn_1_13D00(&fit, cam, view, &targets);
    dist = fit.dist;
    M711_CamFitKill(&fit);
    if (targets.data) {
        fn_1_12CF4(targets.data);
    }
    return dist;
}

void fn_1_13D00(M711_CAMFIT *fit, M711_CAMERA *cam, M711_FITVIEW *view, M711_VECTOR *targets)
{
    if (fn_1_13D90(fit, cam, targets) > 0) {
        fn_1_13F58(fit, view);
        fn_1_140F8(fit);
        fn_1_143D0(fit);
        fn_1_144A4(fit, view);
        fn_1_147B4(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_13D90(M711_CAMFIT *fit, M711_CAMERA *cam, M711_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_154DC(&fit->pts);
    fit->rad.size = 0;
    fn_1_152B8(&fit->pts, num);
    fn_1_14B90(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M711_FITTARGET *target = ((M711_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_14CC4(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_40EC(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_13F58(M711_CAMFIT *fit, M711_FITVIEW *view)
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
void fn_1_140F8(M711_CAMFIT *fit)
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

void fn_1_143D0(M711_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_144A4(M711_CAMFIT *fit, M711_FITVIEW *view)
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

void fn_1_147B4(M711_CAMFIT *fit, M711_CAMERA *cam)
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

void fn_1_1487C(M711_FITVIEW *view)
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
void fn_1_14910(M711_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_14988(M711_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M711_VECTOR *fn_1_149E0(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_15538(vec, 0);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

M711_VECTOR *fn_1_14A40(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_15538(vec, 0);
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

void fn_1_14A98(M711_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M711_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12BF4(2 * (num * 4));
        if (data == NULL) {
            fprintf(M711_STDERR, "Memory allocation failure");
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


void fn_1_14B90(M711_VECTOR *vec, u32 num)
{
    M711_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_14CC4(M711_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_152B8(M711_VECTOR *vec, u32 num)
{
    M711_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_154DC(M711_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_15538(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M711_CamFromQuat(M711_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_155DC(M711_CAMERA *cam, M711_CAMQUAT *src)
{
    M711_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_1567C(M711_CAMERA *cam, M711_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1358C(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_156E0(M711_CAMERA *cam, M711_CAMQUAT *a, M711_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M711_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_157F0(M711_CAMERA *cam, M711_CAMERA *a, M711_CAMERA *b, float t)
{
    Mtx m;
    M711_CAMQUAT qa;
    M711_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1358C(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1358C(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M711_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */

/* ---- tagged points (M711_TAGPT) ---- */
M711_TAGPT *lbl_1_bss_398;

M711_TAGPT *fn_1_15960(M711_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_15DC8(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M711_TAGPT *fn_1_159D8(M711_TAGPT *pt, M711_TAGPT *src)
{
    fn_1_15B4C(pt, src);
    fn_1_15DC8(pt);
    return pt;
}

M711_TAGPT *fn_1_15A1C(M711_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_15DC8(pt);
    return pt;
}

M711_TAGPT *fn_1_15AB0(M711_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_15DC8(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_15B4C(M711_TAGPT *pt, M711_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_15BB4(M711_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_15BD8(M711_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M711_TAGPT *fn_1_15BF4(M711_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_15DE8(pt);
        if (del > 0) {
            fn_1_12CF4(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_15C48(M711_VECTOR *out, s32 id)
{
    M711_TAGPT *pt;
    for (pt = lbl_1_bss_398; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M711_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_15D08(M711_VECTOR *out, s32 id)
{
    M711_TAGPT *pt;
    for (pt = lbl_1_bss_398; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M711_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_15DC8(M711_TAGPT *pt)
{
    pt->next = lbl_1_bss_398;
    lbl_1_bss_398 = pt;
}

void fn_1_15DE8(M711_TAGPT *pt)
{
    M711_TAGPT **link = &lbl_1_bss_398;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_15E24(M711_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_15E34(M711_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_15E48(M711_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_15E5C(M711_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_15E70(M711_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_750[8] = { NULL, NULL, NULL, NULL, fn_1_161FC, fn_1_161F4, fn_1_15F1C, fn_1_16194 };

M711_CAMMOTION *fn_1_15E84(M711_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1B9A0(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_750;
    cam->listener.vtbl = &lbl_1_data_750[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_15FAC(cam, camBit);
    fn_1_1FD2C(&cam->model, 0x40000002);
    return cam;
}

M711_CAMMOTION *fn_1_15F1C(M711_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_750;
        cam->listener.vtbl = &lbl_1_data_750[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1BA7C(&cam->listener, 0);
        if (cam) {
            fn_1_1FCE4(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_12CF4(cam);
        }
    }
    return cam;
}

void fn_1_15FAC(M711_CAMMOTION *cam, u16 camBit)
{
    fn_1_1FCE4(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_200C0(&cam->model, 0);
    fn_1_20E88(&cam->model, 1.0f, 1);
}

void fn_1_16038(M711_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_160E8(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_16094(M711_CAMMOTION *cam)
{
    if (fn_1_160E8(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_160E8(M711_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_1611C(M711_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_20DEC(&cam->model);
    return fn_1_20D00(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_16194(M711_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_21030(&cam->model)) {
        fn_1_1FCE4(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_161F4(M711_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16194
}
#else
void fn_1_161F4(M711_LISTENER *listener)
{
    fn_1_16194((M711_CAMMOTION *)((u8 *)listener - offsetof(M711_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M711_CAMMOTION *fn_1_161FC(M711_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_15F1C
}
#else
M711_CAMMOTION *fn_1_161FC(M711_LISTENER *listener, s16 del)
{
    return fn_1_15F1C((M711_CAMMOTION *)((u8 *)listener - offsetof(M711_CAMMOTION, listener)), del);
}
#endif

M711_MODEL *fn_1_16204(M711_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1FCE4(model, -1);
        if (del > 0) {
            fn_1_12CF4(model);
        }
    }
    return model;
}

/* Motion id for a data number, loading it the first time it is asked for. */

/* ---- debug.cpp ---- */

void fn_1_1625C(void) { }

void fn_1_16260(void) { }

M711_DEBUGCAM *fn_1_16264(M711_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_1369C(&dbg->cam);
    return dbg;
}

void fn_1_162C8(M711_DEBUGCAM *dbg, s32 a, s32 b) { }

M711_CAMERA *fn_1_162CC(M711_CAMERA *dst, M711_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M711_BROADCASTER *lbl_1_bss_3A0;
void *lbl_1_bss_3A4;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_7A8[4] = { NULL, NULL, fn_1_17100, NULL };
void *lbl_1_data_7B8[4] = { NULL, NULL, fn_1_1A6BC, NULL };

#define M711_SET_END(set) ((M711_TREENODE *)&(set)->root)
#define M711_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M711_TREENODE *M711_TreeMin(M711_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M711_TREENODE *M711_TreeNext(M711_TREENODE *node)
{
    M711_TREENODE *parent;
    if (node->right) {
        return M711_TreeMin(node->right);
    }
    while (node != (parent = M711_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M711_TreeLink(u32 *size, M711_TREENODE **rootp, M711_TREENODE **leftmostp, M711_TREENODE *parent, u8 left,
    u8 leftmost, M711_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M711_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_12274(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M711_BroadcasterInit(M711_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M711_VECTOR empty;
    fn_1_18448(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1B3B8(&bc->queue, &qcomp, &empty);
    fn_1_1A934(&empty, 0);
    lbl_1_bss_3A0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M711_BROADCASTER *fn_1_1632C(M711_BROADCASTER *bc)
{
    M711_BroadcasterInit(bc);
    return bc;
}

M711_EVQUEUE *fn_1_163E4(M711_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1A934(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12CF4(queue);
        }
    }
    return queue;
}

M711_EVQUEUE *fn_1_1644C(M711_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1A934(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12CF4(queue);
        }
    }
    return queue;
}

M711_VECTOR *fn_1_164AC(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A934(vec, 0);
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

M711_TREE *fn_1_16504(M711_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_17B14(map, (M711_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

static inline void M711_BroadcasterKill(M711_BROADCASTER *bc)
{
    lbl_1_bss_3A0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1A934(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_17B14(&bc->channels, (M711_CHNODE *)bc->channels.root);
    }
}

M711_BROADCASTER *fn_1_16588(M711_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M711_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_12CF4(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_16654(M711_TREE *map, s32 ch, void *value)
{
    M711_INSRESULT result;
    M711_CHNODE *it;
    fn_1_17950(&it, map, &ch);
    if (it == (M711_CHNODE *)M711_TREE_END(map)) {
        M711_SET set;
        M711_CHPAIR pair;
        M711_CHPAIR copy;
        M711_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_18B28(&set, &comp, &alloc);
        fn_1_1A584(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_18A24(&copy.set, &pair.set);
        fn_1_182F4(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_18488(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_18488(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_18488(&set, set.root);
        }
    }
    fn_1_188E8(&result, &it->set, &value);
}

M711_CHPAIR *fn_1_16800(M711_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_18488(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12CF4(pair);
        }
    }
    return pair;
}

M711_CHPAIR *fn_1_16894(M711_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_18488(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12CF4(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_16928(M711_TREE *map, void *value)
{
    M711_TREENODE *it = map->leftmost;
    M711_TREENODE *end = M711_TREE_END(map);
    while (it != end) {
        fn_1_178B4(&((M711_CHNODE *)it)->set, &value);
        fn_1_17A5C(&it);
    }
}

void *fn_1_169B8(void *owner)
{
    M711_BROADCASTER *bc;
    lbl_1_bss_3A4 = owner;
    bc = fn_1_12BF4(sizeof(M711_BROADCASTER));
    if (bc) {
        M711_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_16A8C(void *owner, s16 del)
{
    if (owner) {
        M711_BROADCASTER *bc = lbl_1_bss_3A0;
        if (bc) {
            M711_BroadcasterKill(bc);
            fn_1_12CF4(bc);
        }
        if (owner) {
            lbl_1_bss_3A4 = NULL;
        }
        if (del > 0) {
            fn_1_12CF4(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_16B90(void)
{
    M711_BROADCASTER *bc = lbl_1_bss_3A0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1A714(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M711_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_16C60(bc, (M711_EVMSG *)event);
            fn_1_1B2A0(&bc->queue);
        }
    }
}

static inline void M711_Dispatch(M711_BROADCASTER *bc, M711_EVMSG *msg)
{
    M711_CHNODE *it;
    fn_1_17950(&it, &bc->channels, &msg->ch);
    if (it != (M711_CHNODE *)M711_TREE_END(&bc->channels) && it->set.size) {
        M711_EVFUNC func;
        M711_TREENODE *node;
        M711_TREENODE *end = M711_SET_END(&it->set);
        func.func = fn_1_16E28;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_17A5C(&node)) {
            func.func((M711_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_16C60(M711_BROADCASTER *bc, M711_EVMSG *msg)
{
    M711_Dispatch(bc, msg);
}

u8 fn_1_16E28(M711_EVRECV *recv, M711_EVMSG *msg)
{
    ((void (*)(M711_EVRECV *, M711_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M711_Send(M711_EVMSG *msg, float delay)
{
    M711_BROADCASTER *bc = lbl_1_bss_3A0;
    if (bc) {
        if (delay > 0.0f) {
            M711_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1B324(&bc->queue, &event);
        }
        else {
            M711_Dispatch(bc, msg);
        }
    }
}

void fn_1_16E68(M711_EVMSG *msg, float delay)
{
    M711_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M711_EVRECV *fn_1_170E4(M711_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_7B8;
    recv->vtbl = lbl_1_data_7A8;
    return recv;
}

M711_EVRECV *fn_1_17100(M711_EVRECV *recv, s16 del)
{
    if (recv) {
        M711_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_7A8;
        bc = lbl_1_bss_3A0;
        if (bc) {
            fn_1_16928(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_7B8;
        }
        if (del > 0) {
            fn_1_12CF4(recv);
        }
    }
    return recv;
}

void fn_1_171EC(M711_EVRECV *recv, s32 ch)
{
    fn_1_16654(&lbl_1_bss_3A0->channels, ch, recv);
}

void fn_1_17240(s32 ch, s32 p1, s32 p2, float delay)
{
    M711_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M711_Send(&msg, delay);
}

void fn_1_17504(s32 ch, s32 p1, float delay)
{
    M711_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M711_Send(&msg, delay);
}

M711_TREE *fn_1_177BC(M711_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_17B14(map, (M711_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

M711_SET *fn_1_17838(M711_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_18488(set, set->root);
        }
        if (del > 0) {
            fn_1_12CF4(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_178B4(M711_SET *set, void **value)
{
    M711_TREENODE *it;
    fn_1_18B68(&it, set, value);
    if (it == M711_SET_END(set)) {
        return 0;
    }
    fn_1_19668(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_17950(M711_CHNODE **result, M711_TREE *map, s32 *ch)
{
    M711_CHNODE *node = (M711_CHNODE *)map->root;
    M711_CHNODE *lower = (M711_CHNODE *)M711_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M711_CHNODE *)M711_TREE_END(map) || *ch < lower->ch) {
        *result = (M711_CHNODE *)M711_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_17A5C(M711_TREENODE **it)
{
    *it = M711_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_17B14(M711_TREE *map, M711_CHNODE *node)
{
    if (node->left) {
        fn_1_17B14(map, node->left);
    }
    if (node->right) {
        fn_1_17B14(map, node->right);
    }
    fn_1_16800((M711_CHPAIR *)&node->ch, -1);
    fn_1_12CF4(node);
}

void *fn_1_182DC(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_182E4(void *tree)
{
    return tree;
}

void *fn_1_182E8(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_182F0(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_182F4(M711_INSRESULT *result, M711_TREE *map, void *pair)
{
    M711_CHPAIR *value = pair;
    M711_CHNODE *found = NULL;
    M711_CHNODE *parent = (M711_CHNODE *)M711_TREE_END(map);
    M711_CHNODE *node = (M711_CHNODE *)map->root;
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
        result->node = fn_1_18C50(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_18448(M711_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M711_TREE_END(map);
    return map;
}

void fn_1_18488(M711_SET *set, M711_TREENODE *node)
{
    if (node->left) {
        fn_1_18488(set, node->left);
    }
    if (node->right) {
        fn_1_18488(set, node->right);
    }
    fn_1_12CF4(node);
}

/* set::insert(value) */
void fn_1_188E8(M711_INSRESULT *result, M711_SET *set, void **value)
{
    M711_TREENODE *found = NULL;
    M711_TREENODE *parent = M711_SET_END(set);
    M711_TREENODE *node = set->root;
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
        result->node = fn_1_18D90(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M711_SET *fn_1_18A24(M711_SET *dst, M711_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_18EDC(dst, src->root);
        M711_SET_PARENT(dst->root, M711_SET_END(dst));
        dst->leftmost = M711_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M711_SET_END(dst);
    }
    return dst;
}

void *fn_1_18B28(M711_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M711_SET_END(set);
    return set;
}

/* set::find */
void fn_1_18B68(M711_TREENODE **result, M711_SET *set, void **value)
{
    M711_TREENODE *node = set->root;
    M711_TREENODE *lower = M711_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M711_SET_END(set) || (u32)*value < lower->key) {
        *result = M711_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M711_CHNODE *fn_1_18C50(M711_TREE *map, M711_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M711_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M711_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12BF4(sizeof(M711_CHNODE));
    if (node == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1A7C0(&map->root, (M711_CHPAIR *)&node->ch, pair);
    M711_TreeLink(&map->size, &map->root, &map->leftmost, (M711_TREENODE *)parent, left, leftmost, (M711_TREENODE *)node);
    return node;
}

M711_TREENODE *fn_1_18D90(M711_SET *set, M711_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M711_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M711_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12BF4(sizeof(M711_TREENODE));
    if (node == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M711_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M711_TREENODE *fn_1_18EDC(M711_SET *set, M711_TREENODE *src)
{
    M711_TREENODE *node = fn_1_12BF4(sizeof(M711_TREENODE));
    if (node == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_18EDC(set, src->left);
        M711_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_18EDC(set, src->right);
        M711_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_195CC(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_195F8(M711_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_19624(M711_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_19654(u32 *parentColor, M711_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_19668(M711_SET *set, M711_TREENODE **it)
{
    M711_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M711_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_197A4(node, set->root);
    fn_1_12CF4(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_197A4(M711_TREENODE *z, M711_TREENODE *root)
{
    M711_TREENODE *y = z;
    M711_TREENODE *x;
    M711_TREENODE *xParent;
    M711_TREENODE *w;
    M711_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M711_TreeMin(y->right);
        x = y->right;
    }
    zParent = M711_TREE_PARENT(z);
    if (y != z) {
        M711_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M711_TREE_PARENT(y);
            if (x) {
                M711_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M711_SET_PARENT(z->right, y);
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
            M711_SET_PARENT(x, xParent);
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
    if (M711_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M711_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M711_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1277C(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M711_TREE_RED(w->left)) && (w->right == NULL || !M711_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M711_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M711_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_126B4(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_1277C(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M711_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_126B4(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M711_TREE_RED(w->right)) && (w->left == NULL || !M711_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M711_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M711_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1277C(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_126B4(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1A584(void *pair, s32 ch, M711_SET *set)
{
    M711_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_18A24(&p->set, set);
    return p;
}

M711_SET *fn_1_1A5DC(M711_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_18488(set, set->root);
        }
        if (del > 0) {
            fn_1_12CF4(set);
        }
    }
    return set;
}

void *fn_1_1A660(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_3A4 = NULL;
        if (del > 0) {
            fn_1_12CF4(owner);
        }
    }
    return owner;
}

M711_EVRECV *fn_1_1A6BC(M711_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_7B8;
        if (del > 0) {
            fn_1_12CF4(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1A714(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1A72C(void *alloc) { }
void fn_1_1A730(void *alloc) { }
void fn_1_1A734(void *alloc) { }
void fn_1_1A738(void *alloc) { }
void fn_1_1A73C(void *alloc) { }

void fn_1_1A740(void *alloc, void *ptr)
{
    fn_1_12CF4(ptr);
}

void fn_1_1A768(void *alloc) { }

void fn_1_1A76C(void *alloc, void *ptr)
{
    fn_1_12CF4(ptr);
}

void fn_1_1A794(void *alloc, void *pair)
{
    fn_1_16800(pair, -1);
}

void fn_1_1A7C0(void *alloc, M711_CHPAIR *dst, M711_CHPAIR *src)
{
    if (dst) {
        fn_1_1A814(dst, src);
    }
}

void *fn_1_1A814(M711_CHPAIR *dst, M711_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1A860(&dst->set, &src->set);
    return dst;
}

M711_SET *fn_1_1A860(M711_SET *dst, M711_SET *src)
{
    fn_1_18A24(dst, src);
    return dst;
}

void fn_1_1A89C(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1A8D0(void *alloc, u32 num)
{
    void *ptr = fn_1_12BF4(num * sizeof(M711_TREENODE));
    if (ptr == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1A934(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A9C0(vec);
        if (vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

void fn_1_1A9C0(M711_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1AA1C(M711_VECTOR *vec, M711_EVENT *first, M711_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M711_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M711_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12BF4(num * sizeof(M711_EVENT));
        if (data == NULL) {
            fprintf(M711_STDERR, "Memory allocation failure");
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

void fn_1_1AB9C(M711_VECTOR *vec, M711_EVENT *pos, s32 num, M711_EVENT *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(M711_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1B2A0(M711_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M711_EVENT *data = queue->events.data;
    fn_1_1B5C4(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1B324(M711_EVQUEUE *queue, M711_EVENT *event)
{
    u8 comp;
    M711_EVENT *data;
    fn_1_1AB9C(&queue->events, (M711_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1B49C(data, data + queue->events.size, &comp);
}

M711_EVQUEUE *fn_1_1B3B8(M711_EVQUEUE *queue, u8 *comp, M711_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M711_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1AA1C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1B6E8(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1B49C(M711_EVENT *first, M711_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M711_EVENT value;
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
void fn_1_1B5C4(M711_EVENT *first, M711_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M711_EVENT value;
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
        fn_1_1B870(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1B6E8(M711_EVENT *first, M711_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M711_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1B870(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1B870(M711_EVENT *first, s32 len, s32 hole, M711_EVENT *value, u8 *comp)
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

M711_GOBJMAN *lbl_1_bss_28;

void *lbl_1_data_838[4] = { NULL, NULL, fn_1_1BA7C, NULL };

void *fn_1_1B95C(void *a, void *b)
{
    return b;
}

void fn_1_1B964(char *msg)
{
    fprintf(M711_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M711_LISTENER *fn_1_1B9A0(M711_LISTENER *obj, s32 eventId)
{
    fn_1_1DF34(&obj->node);
    obj->vtbl = lbl_1_data_838;
    obj->eventId = eventId;
    fn_1_1BE24(lbl_1_bss_28, obj);
    return obj;
}

M711_LISTENER *fn_1_1BA24(M711_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1DF40(&obj->node, 0);
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}

M711_LISTENER *fn_1_1BA7C(M711_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_838;
        if (obj) {
            fn_1_1DF40(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}

M711_GOBJMAN *fn_1_1BAE8(M711_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_28 = man;
    fn_1_1D2DC(&man->lists, &comp[4], &comp[5]);
    fn_1_1D8DC(&man->pre, &comp[2], &comp[3]);
    fn_1_1D8DC(&man->post, &comp[0], &comp[1]);
    return man;
}

M711_TREE *fn_1_1BB74(M711_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D31C(map, map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M711_GOBJMAN *fn_1_1BBF8(M711_GOBJMAN *man, s16 del)
{
    if (man) {
        M711_TREENODE *it = man->lists.leftmost;
        M711_TREENODE *end = M711_TREE_END(&man->lists);
        while (it != end) {
            M711_LINKNODE *head = it->value;
            M711_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M711_LISTENER *obj = (M711_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M711_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1DF40(head2, 0);
                fn_1_12CF4(head2);
            }
            fn_1_17A5C(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1D31C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1D31C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1CD1C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_12CF4(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1BE24(M711_GOBJMAN *man, M711_LISTENER *obj)
{
    M711_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1C898(&it, &man->lists, &id);
    if (it == M711_TREE_END(&man->lists)) {
        M711_LINKNODE *head = fn_1_12BF4(sizeof(M711_LINKNODE));
        M711_TREEPAIR pair;
        M711_INSRESULT result;
        if (head) {
            fn_1_1DF34(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1D188(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1DFF8(&obj->node, it->value);
}

void fn_1_1BF0C(M711_LINKNODE *node)
{
    M711_LISTENER *obj = (M711_LISTENER *)node;
    ((void (*)(M711_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1BF40(M711_GOBJMAN *man, M711_TREEPAIR *pair)
{
    s32 id = pair->key;
    M711_TREENODE *it;
    if (fn_1_1C4F8(id)) {
        fn_1_1CC10(&it, &man->pre, &id);
        if (it != M711_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1C9A4(&man->pre, &id)->value)();
        }
        fn_1_1DD84(pair->value, fn_1_1BF0C);
        fn_1_1CC10(&it, &man->post, &id);
        if (it != M711_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1C9A4(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1C0AC(void)
{
    M711_GOBJMAN *man = lbl_1_bss_28;
    M711_TREENODE *it = man->lists.leftmost;
    M711_TREENODE *end = M711_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1BF40(man, (M711_TREEPAIR *)&it->key);
        fn_1_17A5C(&it);
    }
}

static inline void M711_HookSet(M711_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1CACC(map, &id);
    }
    else {
        M711_TREENODE *it;
        fn_1_1CC10(&it, map, &id);
        if (it == M711_TREE_END(map)) {
            M711_TREEPAIR pair;
            M711_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1D788(&result, map, &pair);
        }
        else {
            fn_1_1C9A4(map, &id)->value = func;
        }
    }
}

void fn_1_1C25C(s32 id, void (*func)(void))
{
    M711_HookSet(&lbl_1_bss_28->pre, id, func);
}

void fn_1_1C364(s32 id, void (*func)(void))
{
    M711_HookSet(&lbl_1_bss_28->post, id, func);
}

static inline M711_LINKNODE *M711_ListGet(s32 id)
{
    M711_GOBJMAN *man = lbl_1_bss_28;
    M711_TREENODE *it;
    fn_1_1C898(&it, &man->lists, &id);
    if (it == M711_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M711_LINKNODE *fn_1_1C46C(s32 id)
{
    return M711_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1C4F8(s32 id)
{
    M711_LINKNODE *head = M711_ListGet(id);
    M711_LINKNODE *node;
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
void fn_1_1C5EC(s32 id, M711_VECTOR *out)
{
    M711_LINKNODE *head;
    M711_LINKNODE *node;
    out->size = 0;
    head = M711_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M711_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M711_TREE *fn_1_1C71C(M711_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D31C(map, map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

M711_TREE *fn_1_1C798(M711_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1CD1C(map, map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

M711_TREE *fn_1_1C81C(M711_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1CD1C(map, map->root);
        }
        if (del > 0) {
            fn_1_12CF4(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M711_MapFindS32(M711_TREENODE **result, M711_TREE *map, s32 *key)
{
    M711_TREENODE *node = map->root;
    M711_TREENODE *lower = M711_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M711_TREE_END(map) || *key < (s32)lower->key) {
        *result = M711_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M711_TREENODE *M711_MapInsertPosS32(M711_TREE *map, s32 key, M711_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M711_TREENODE *found = NULL;
    M711_TREENODE *parent = M711_TREE_END(map);
    M711_TREENODE *node = map->root;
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

void fn_1_1C898(M711_TREENODE **result, M711_TREE *map, s32 *key)
{
    M711_MapFindS32(result, map, key);
}

/* operator[] */
M711_TREEPAIR *fn_1_1C9A4(M711_TREE *map, s32 *key)
{
    M711_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M711_TREENODE *found = M711_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M711_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M711_TREEPAIR *)&fn_1_1DA84(map, parent, left, leftmost, &pair)->key;
    }
    return (M711_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1CACC(M711_TREE *map, s32 *key)
{
    M711_TREENODE *it;
    M711_MapFindS32(&it, map, key);
    if (it == M711_TREE_END(map)) {
        return 0;
    }
    fn_1_1DBEC(map, &it);
    return 1;
}

void fn_1_1CC10(M711_TREENODE **result, M711_TREE *map, s32 *key)
{
    M711_MapFindS32(result, map, key);
}

void fn_1_1CD1C(M711_TREE *map, M711_TREENODE *node)
{
    if (node->left) {
        fn_1_1CD1C(map, node->left);
    }
    if (node->right) {
        fn_1_1CD1C(map, node->right);
    }
    fn_1_12CF4(node);
}

void *fn_1_1D17C(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1D184(void *tree)
{
    return tree;
}

void fn_1_1D188(M711_INSRESULT *result, M711_TREE *map, M711_TREEPAIR *pair)
{
    M711_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M711_TREENODE *found = M711_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D91C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D2DC(M711_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M711_TREE_END(map);
}

void fn_1_1D31C(M711_TREE *map, M711_TREENODE *node)
{
    if (node->left) {
        fn_1_1D31C(map, node->left);
    }
    if (node->right) {
        fn_1_1D31C(map, node->right);
    }
    fn_1_12CF4(node);
}

void *fn_1_1D77C(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1D784(void *tree)
{
    return tree;
}

void fn_1_1D788(M711_INSRESULT *result, M711_TREE *map, M711_TREEPAIR *pair)
{
    M711_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M711_TREENODE *found = M711_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1DA84(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D8DC(M711_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M711_TREE_END(map);
}

static inline M711_TREENODE *M711_MapNodeNew(M711_TREE *map, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair)
{
    M711_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M711_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12BF4(sizeof(M711_TREENODE));
    if (node == NULL) {
        fprintf(M711_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M711_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M711_TREENODE *fn_1_1D91C(M711_TREE *map, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair)
{
    return M711_MapNodeNew(map, parent, left, leftmost, pair);
}

M711_TREENODE *fn_1_1DA84(M711_TREE *map, M711_TREENODE *parent, u8 left, u8 leftmost, M711_TREEPAIR *pair)
{
    return M711_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1DBEC(M711_TREE *map, M711_TREENODE **it)
{
    M711_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M711_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_197A4(node, map->root);
    fn_1_12CF4(node);
    map->size--;
}

void *fn_1_1DD28(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1DD84(M711_LINKNODE *list, void (*func)(M711_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M711_LINKNODE tmp;
        fn_1_1DF34(&tmp);
        fn_1_1E028(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M711_LINKNODE *node = tmp.next;
            fn_1_1DFA4(node);
            fn_1_1DFF8(node, list);
            func(node);
        }
        fn_1_1DF40(&tmp, 0);
    }
}

M711_LINKNODE *fn_1_1DE74(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

void fn_1_1DECC(void *alloc) { }
void fn_1_1DED0(void *alloc) { }
void fn_1_1DED4(void *alloc) { }
void fn_1_1DED8(void *alloc) { }

void fn_1_1DEDC(void *alloc, void *ptr)
{
    fn_1_12CF4(ptr);
}

void fn_1_1DF04(void *alloc) { }

void fn_1_1DF08(void *alloc, void *ptr)
{
    fn_1_12CF4(ptr);
}

void fn_1_1DF30(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */

/* ---- texture helpers ---- */

void fn_1_1DF34(M711_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M711_LINKNODE *fn_1_1DF40(M711_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}

void fn_1_1DFA4(M711_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1DFC8(M711_LINKNODE *node, M711_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1DFF8(M711_LINKNODE *node, M711_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1E028(M711_LINKNODE *src, M711_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M711_LINKNODE *first = src->next;
        M711_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_1E0B0(M711_LINKNODE *list, u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M711_LINKNODE *node;
        M711_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1E168(comp, list->next);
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
M711_LINKNODE *fn_1_1E168(u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *), M711_LINKNODE *list)
{
    M711_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1E810(&list);
    list = fn_1_1E168(comp, list);
    second = fn_1_1E168(comp, second);
    return fn_1_1E864(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M711_LINKNODE *fn_1_1E810(M711_LINKNODE **list)
{
    M711_LINKNODE *fast = *list;
    M711_LINKNODE *second;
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

M711_LINKNODE *fn_1_1E864(u8 (*comp)(M711_LINKNODE *, M711_LINKNODE *), M711_LINKNODE *a, M711_LINKNODE *b)
{
    M711_LINKNODE head;
    M711_LINKNODE *tail = &head;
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

M711_DTORLINK lbl_1_bss_3A8;
M711_LINKNODE lbl_1_bss_3B4;
s32 lbl_1_bss_3BC;
static inline M711_LISTENER *M711_ListFirst(void)
{
    M711_LINKNODE *node = lbl_1_bss_3B4.prev;
    M711_LINKNODE *n = node;
    return (M711_LISTENER *)n;
}
void fn_1_1E910(s32 ch)
{
    M711_LISTENER *it = M711_ListFirst();
    M711_LINKNODE *end = &lbl_1_bss_3B4;

    lbl_1_bss_3BC = ch;
    while ((M711_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M711_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M711_LINKNODE *next = it->node.prev;
            it = (M711_LISTENER *)next;
        }
    }
}
BOOL fn_1_1E9A8(void)
{
    M711_LISTENER *it = M711_ListFirst();
    M711_LINKNODE *end = &lbl_1_bss_3B4;

    while ((M711_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_3BC;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M711_LINKNODE *next = it->node.prev;
            it = (M711_LISTENER *)next;
        }
    }
    return TRUE;
}
void fn_1_1EA34(void)
{
    M711_LISTENER *it = M711_ListFirst();
    M711_LINKNODE *end = &lbl_1_bss_3B4;

    while ((M711_LINKNODE *)it != end) {
        ((void (*)(M711_LISTENER *))it->vtbl[4])(it);
        {
            M711_LINKNODE *next = it->node.prev;
            it = (M711_LISTENER *)next;
        }
    }
}
void fn_1_1EAA4(void)
{
    while (!(lbl_1_bss_3B4.prev == &lbl_1_bss_3B4 && lbl_1_bss_3B4.prev == lbl_1_bss_3B4.next)) {
        M711_LINKNODE *node = lbl_1_bss_3B4.next;
        M711_LISTENER *last = (M711_LISTENER *)node;
        if (last) {
            last = ((M711_LISTENER * (*)(M711_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}
s32 fn_1_1EB6C(void)
{
    return lbl_1_bss_3BC;
}
void fn_1_1EB7C(void)
{
    M711_LINKNODE *head = &lbl_1_bss_3B4;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_1EBD4, &lbl_1_bss_3A8);
}
M711_LINKNODE *fn_1_1EBD4(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}


/* ---- minigame_core.cpp ---- */

M711_MGCORE *lbl_1_bss_2C;
u8 lbl_1_bss_3CC;
u8 lbl_1_bss_3CD;
s32 lbl_1_bss_3C4;

void *lbl_1_data_8B0[6] = { NULL, NULL, fn_1_1ECB0, NULL, fn_1_1F764, NULL };

#define M711_GW_MGNO (GwSystem.mgNo)

M711_MGCORE *fn_1_1EC2C(M711_MGCORE *core)
{
    s32 i;
    lbl_1_bss_2C = core;
    core->vtbl = lbl_1_data_8B0;
    core->timer = 0;
    core->retVal = 1;
    fn_1_25088();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M711_MGCORE *fn_1_1ECB0(M711_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_8B0;
        if (MgDataTbl[M711_GW_MGNO].type != 3) {
            M711_MGCORE *cur = lbl_1_bss_2C;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_12CF4(core);
        }
    }
    return core;
}

void fn_1_1EDB8(M711_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M711_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1EEB8);
}

void fn_1_1EE3C(M711_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M711_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1EEB8);
}

/* Leave the music playing on exit. */
void fn_1_1EEA4(void)
{
    lbl_1_bss_3CD = 1;
}

void fn_1_1EEB8(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1F574();
        if (!lbl_1_bss_3CD) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1EFC8;
    }
    else {
        fn_1_1EF5C(lbl_1_bss_2C);
    }
}

static inline u8 M711_CoreUpdate(M711_MGCORE *core)
{
    u8 done;
    ((void (*)(M711_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1EF5C(M711_MGCORE *core)
{
    return M711_CoreUpdate(core);
}

void fn_1_1EFC8(OMOBJ *obj)
{
    M711_MGCORE *core = lbl_1_bss_2C;
    if (WipeCheckEnd()) {
        M711_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M711_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M711_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_3CC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1F0C4(s32 player)
{
    s32 *players = lbl_1_bss_2C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1F138(s32 player)
{
    s32 *players = lbl_1_bss_2C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1F1AC(void)
{
    M711_MGCORE *core = lbl_1_bss_2C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1F20C(void)
{
    M711_MGCORE *core = lbl_1_bss_2C;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1F26C(void)
{
    M711_MGCORE *core = lbl_1_bss_2C;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1F2E8(void)
{
    M711_MGCORE *core = lbl_1_bss_2C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_3C4;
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

void fn_1_1F4C8(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M711_MGCORE *core = lbl_1_bss_2C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1F548(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1F574(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1F5A0(void)
{
    lbl_1_bss_3CC = 1;
    omSysExitReq = 1;
}

void fn_1_1F5C4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1F5C8(M711_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2525C(thread, 0);
    }
}

void fn_1_1F628(M711_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2525C(thread, 0);
    }
}

void *fn_1_1F688(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_3C0;
s32 lbl_1_bss_3C8;

void fn_1_1F6E4(void)
{
    lbl_1_bss_3C0 = fn_1_5F0(2);
    lbl_1_bss_3C4 = fn_1_5DC(3.5);
    lbl_1_bss_3C8 = fn_1_5DC(3.5);
}

void fn_1_1F764(M711_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */

/* ANIM_BMP_* format to GXTexFmt, -1 for the palette formats. */

/* Copies every bitmap of anim into buf as the levels of one mipmapped texture. */

/* vector<u8>::insert(pos, first, last) */

/* vector<u8>::reserve(num) */

u8 lbl_1_bss_3D0;
u8 lbl_1_bss_3D1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M711_ModelAttrInit(M711_MODEL *model)
{
    if (lbl_1_bss_3D0) {
        fn_1_1FD2C(model, 0x4000);
    }
    if (lbl_1_bss_3D1) {
        fn_1_1FD2C(model, 0x40000040);
        fn_1_1FD2C(model, 0x40000001);
    }
}

void fn_1_1F768(M711_MODEL *model)
{
    M711_ModelAttrInit(model);
}

M711_MODEL *fn_1_1F7E4(M711_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M711_ModelAttrInit(model);
    return model;
}

M711_MODEL *fn_1_1F880(M711_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1F8C4(model, dataNum);
    return model;
}

void fn_1_1F8C4(M711_MODEL *model, u32 dataNum)
{
    fn_1_1FCE4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M711_ModelAttrInit(model);
}

M711_MODEL *fn_1_1F964(M711_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M711_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1FA00(s32 type)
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

M711_MODEL *fn_1_1FA6C(M711_MODEL *model, s32 charNo, s32 type)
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
    M711_ModelAttrInit(model);
    return model;
}

M711_MODEL *fn_1_1FB80(M711_MODEL *model, M711_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M711_ModelAttrInit(model);
    return model;
}

M711_MODEL *fn_1_1FC30(M711_MODEL *model, M711_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M711_ModelAttrInit(model);
    return model;
}

void fn_1_1FCE4(M711_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1FD2C(M711_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1FD64(M711_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1FD9C(M711_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1FDD0(M711_MODEL *model, M711_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1FE4C(M711_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1FE94(M711_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1FEDC(M711_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1FF24(M711_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1FF6C(M711_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1FFBC(M711_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1FFF8(M711_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_20040(M711_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_20088(M711_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_200C0(M711_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_200F8(M711_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_20130(M711_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_2017C(M711_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_201E4(M711_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_20228(M711_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_2026C(M711_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_2028C(M711_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_202AC(M711_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_20314(M711_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_20358(M711_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M711_ModelObjNames(M711_MODEL *model, M711_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_40EC(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_203A4(M711_MODEL *model, M711_VECTOR *out)
{
    M711_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_20450(M711_MODEL *model, M711_VECTOR *out, char *exclude)
{
    M711_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_14A98(&names, 1, &exclude);
    fn_1_20608(model, out, &names);
    if (names.data) {
        fn_1_12CF4(names.data);
    }
}

M711_VECTOR *fn_1_204E8(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

M711_VECTOR *fn_1_2057C(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12CF4(vec->data);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_20608(M711_MODEL *model, M711_VECTOR *out, M711_VECTOR *exclude)
{
    u32 i;
    M711_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_21390(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_20784(M711_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M711_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_207B4(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_20818(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_2087C(M711_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_208AC(M711_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_208DC(M711_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_20914(M711_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_20944(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_209A8(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_20A08(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_20A68(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M711_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_20AFC(M711_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M711_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_20B90(M711_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_20BE0(M711_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_20C18(M711_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_20C50(M711_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_20C88(M711_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_20D00(M711_MODEL *model)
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

float fn_1_20D84(M711_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_20DB8(M711_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_20DEC(M711_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_20E20(M711_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_20E54(M711_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_20E88(M711_MODEL *model, float speed, u8 perSecond)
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

void fn_1_20F90(M711_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_21030(M711_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_21098(M711_MODEL *model)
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

u8 fn_1_211C0(M711_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_21204(M711_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_21234(M711_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_21264(M711_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_212A4(M711_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_212E4(M711_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_21314(M711_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_21368(void)
{
    lbl_1_bss_3D0 = 1;
}

void fn_1_2137C(void)
{
    lbl_1_bss_3D1 = 1;
}

char **fn_1_21390(M711_VECTOR *vec, char **pos)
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


/* ---- a model with its own loaded motions (M711_MOTMODEL) ---- */

/* Loads a joint motion for the model and remembers it. */

/* Plays the motion (loading it first if needed) unless it is already playing. */

/* Blends into the motion unless it is already playing or being blended to. */

/* find_if predicate: the entry for this data number. */

/* The motion id for a data number, loading the motion the first time. */

/* vector<M711_MOTENT>::insert(pos, num, value) */

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C30[2] = { 0, 0x9908B0DF };

void fn_1_21420(M711_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_21494(M711_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M711_MTNext(M711_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_C30[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_C30[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_C30[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_21658(M711_MT *mt)
{
    return M711_MTNext(mt);
}

s32 fn_1_217E4(M711_MT *mt)
{
    return M711_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2197C(M711_MT *mt)
{
    return 2.3283064e-10f * (float)M711_MTNext(mt);
}

/* [0, 1) */
float fn_1_21B40(M711_MT *mt)
{
    return 2.3283064e-10f * (float)M711_MTNext(mt);
}

/* (0, 1) */
float fn_1_21D04(M711_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M711_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_21ED8(M711_MT *mt)
{
    u32 a = M711_MTNext(mt) >> 5;
    u32 b = M711_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_22250(M711_MT *mt)
{
    return 1.1920929e-07f * (float)(M711_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */

static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */

/* vector<u16>(num, value) */

/* ---- random.cpp ---- */

M711_MT lbl_1_bss_3D8;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

void fn_1_22420(u32 seed)
{
    fn_1_21420(&lbl_1_bss_3D8, seed);
}

s32 fn_1_22450(void)
{
    return fn_1_217E4(&lbl_1_bss_3D8);
}

/* [0, max) */
s32 fn_1_22478(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_217E4(&lbl_1_bss_3D8) % max;
    }
    return value;
}

float fn_1_224D4(void)
{
    return fn_1_22250(&lbl_1_bss_3D8);
}

float fn_1_224FC(float max)
{
    return max * fn_1_21ED8(&lbl_1_bss_3D8);
}

float fn_1_22534(float min, float max)
{
    return min + (max - min) * fn_1_2197C(&lbl_1_bss_3D8);
}

void fn_1_22584(void)
{
    fn_1_21420(&lbl_1_bss_3D8, 5489);
}
