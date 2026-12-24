#include "REL/m779DLL.h"
#include "REL/m779DLL_vec.h"


/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M779_PANINFO lbl_1_data_4F0[16] = { { 48, 80, 1.2f } };
M779_VOLINFO lbl_1_data_5B0 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M779_CameraGet(u16 mask)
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

static inline M779_PANINFO *M779_PanInfoGet(u16 mask)
{
    s32 i;
    M779_PANINFO *info = lbl_1_data_4F0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_4F0;
}

static inline s32 M779_VolumeCalc(float dist)
{
    M779_VOLINFO *vol = &lbl_1_data_5B0;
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

static inline void M779_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M779_PANINFO *info = lbl_1_data_4F0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M779_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M779_PANINFO *info)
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

static inline s16 M779_PanCalc(HuVecF *screen, M779_PANINFO *info)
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

static inline float M779_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M779_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M779_PanGet(u16 mask, HuVecF *pos)
{
    M779_PANINFO *info = M779_PanInfoGet(mask);
    HU3D_CAMERA *cam = M779_CameraGet(mask);
    HuVecF screen;
    M779_Project(pos, &screen, cam, info);
    return M779_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_F4C8(u16 mask)
{
    return M779_CameraGet(mask);
}

M779_PANINFO *fn_1_F52C(u16 mask)
{
    return M779_PanInfoGet(mask);
}

float fn_1_F590(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M779_PANINFO *info)
{
    return M779_Project(pos, out, cam, info);
}

s32 fn_1_F6E4(float dist)
{
    return M779_VolumeCalc(dist);
}

s16 fn_1_F7D8(HuVecF *screen, M779_PANINFO *info)
{
    return M779_PanCalc(screen, info);
}

s32 fn_1_F8C8(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_F8F0(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_F918(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M779_VOLINFO *vol = &lbl_1_data_5B0;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_F944(void) { }

void fn_1_F948(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M779_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_F9A8(s32 layout)
{
    switch (layout) {
        case 0:
            M779_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M779_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M779_PanSet(1, 48, 64, 0.6f);
            M779_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M779_PanSet(5, 48, 64, 1.2f);
            M779_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M779_PanSet(1, 48, 56, 0.3f);
            M779_PanSet(2, 56, 64, 0.3f);
            M779_PanSet(4, 64, 72, 0.3f);
            M779_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_FDD0(u16 camMask, HuVecF *pos)
{
    return M779_VolumeCalc(M779_CameraDist(camMask, pos));
}

s16 fn_1_FF54(u16 mask, HuVecF *pos)
{
    return M779_PanGet(mask, pos);
}

void fn_1_101EC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M779_PANINFO *info = M779_PanInfoGet(mask);
    HU3D_CAMERA *cam = M779_CameraGet(mask);
    HuVecF screen;
    float dist = M779_Project(pos, &screen, cam, info);
    *vol = (s16)M779_VolumeCalc(dist);
    *pan = M779_PanCalc(&screen, info);
}

s32 fn_1_105CC(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M779_PanGet(mask, pos));
}

void fn_1_1088C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M779_PanGet(mask, pos), delay);
}

s32 fn_1_10B54(u16 mask, s32 seId, HuVecF *pos)
{
    M779_PANINFO *info = M779_PanInfoGet(mask);
    HU3D_CAMERA *cam = M779_CameraGet(mask);
    HuVecF screen;
    float dist = M779_Project(pos, &screen, cam, info);
    s32 vol = M779_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M779_PanCalc(&screen, info));
}

void fn_1_10F4C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M779_PANINFO *info = M779_PanInfoGet(mask);
    HU3D_CAMERA *cam = M779_CameraGet(mask);
    HuVecF screen;
    float dist = M779_Project(pos, &screen, cam, info);
    s32 vol = M779_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M779_PanCalc(&screen, info), delay);
}

s16 fn_1_1134C(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M779_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_1161C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M779_PanGet(mask, pos));
}

BOOL fn_1_118DC(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M779_VolumeCalc(M779_CameraDist(mask, pos))) == 0;
}

void fn_1_11A7C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M779_VolumeCalc(M779_CameraDist(mask, pos)));
}

void fn_1_11C14(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M779_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M779_VolumeCalc(M779_CameraDist(mask, pos)));
}

BOOL fn_1_12060(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M779_TREE *lbl_1_bss_4A8;


#define M779_TREE_PARENT(node) ((M779_TREENODE *)((node)->parentColor & ~1))
#define M779_TREE_RED(node) ((node)->parentColor & 1)
#define M779_TREE_END(tree) ((M779_TREENODE *)&(tree)->root)

static inline M779_TREE *M779_AnimCacheCreate(void)
{
    M779_TREE *tree = lbl_1_bss_4A8;
    if (tree == NULL) {
        tree = fn_1_1396C(sizeof(M779_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_4A8 = tree;
            fn_1_12E44(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M779_TreeClear(M779_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_129D8(tree, tree->root);
    }
}

static inline ANIMDATA *M779_AnimCacheGet(u32 dataNum)
{
    M779_TREE *tree = lbl_1_bss_4A8;
    M779_TREENODE *it;
    ANIMDATA *anim;
    fn_1_128CC(&it, tree, &dataNum);
    if (it != M779_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_127A4(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























M779_TREE *fn_1_12098(void)
{
    return M779_AnimCacheCreate();
}

M779_TREE *fn_1_12118(M779_TREE *tree, s16 del)
{
    if (tree) {
        M779_TreeClear(tree);
        if (del > 0) {
            fn_1_13A6C(tree);
        }
    }
    return tree;
}

void fn_1_1219C(void)
{
    M779_TREE *tree = lbl_1_bss_4A8;
    if (tree) {
        M779_TreeClear(tree);
        if (tree) {
            lbl_1_bss_4A8 = NULL;
        }
        fn_1_13A6C(tree);
    }
}

ANIMDATA *fn_1_12238(u32 dataNum)
{
    return M779_AnimCacheGet(dataNum);
}

M779_TREE *fn_1_122F8(void)
{
    return M779_AnimCacheCreate();
}

void fn_1_12378(void)
{
    M779_TREE *tree = lbl_1_bss_4A8;
    if (tree) {
        M779_TreeClear(tree);
        if (tree) {
            lbl_1_bss_4A8 = NULL;
        }
        fn_1_13A6C(tree);
    }
}

void fn_1_12414(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M779_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_12504(u32 dataNum)
{
    return M779_AnimCacheGet(dataNum);
}

void fn_1_125E0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M779_AnimCacheGet(dataNum);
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

M779_TREE *fn_1_12728(M779_TREE *tree, s16 del)
{
    if (tree) {
        M779_TreeClear(tree);
        if (del > 0) {
            fn_1_13A6C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M779_TREEPAIR *fn_1_127A4(M779_TREE *tree, u32 *key)
{
    M779_TREENODE *found = NULL;
    M779_TREENODE *parent = M779_TREE_END(tree);
    M779_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M779_TREEPAIR pair;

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
        return (M779_TREEPAIR *)&fn_1_12E84(tree, parent, left, leftmost, &pair)->key;
    }
    return (M779_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_128CC(M779_TREENODE **result, M779_TREE *tree, u32 *key)
{
    M779_TREENODE *node = tree->root;
    M779_TREENODE *lower = M779_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M779_TREE_END(tree) || *key < lower->key) {
        *result = M779_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1361C(M779_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_129D8(M779_TREE *tree, M779_TREENODE *node)
{
    if (node->left) {
        fn_1_129D8(tree, node->left);
    }
    if (node->right) {
        fn_1_129D8(tree, node->right);
    }
    fn_1_13648(fn_1_12E40(tree), &node->key);
    fn_1_13620(fn_1_12E38(tree), node, 1);
}

void *fn_1_12E38(M779_TREE *tree)
{
    return &tree->root;
}

void *fn_1_12E40(M779_TREE *tree)
{
    return tree;
}

M779_TREE *fn_1_12E44(M779_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M779_TREE_END(tree);
    return tree;
}

M779_TREENODE *fn_1_12E84(M779_TREE *tree, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair)
{
    M779_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M779_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1396C(sizeof(M779_TREENODE));
    if (node == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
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
    fn_1_12FEC(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_12FEC(M779_TREENODE *x, M779_TREENODE *root)
{
    M779_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M779_TREE_RED(M779_TREE_PARENT(x))) {
        M779_TREENODE *parent = M779_TREE_PARENT(x);
        M779_TREENODE *grand = M779_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M779_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_134F4(x, &root);
                }
                M779_TREE_PARENT(x)->parentColor &= ~1;
                M779_TREE_PARENT(M779_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1342C(M779_TREE_PARENT(M779_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M779_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1342C(x, &root);
                }
                M779_TREE_PARENT(x)->parentColor &= ~1;
                M779_TREE_PARENT(M779_TREE_PARENT(x))->parentColor |= 1;
                fn_1_134F4(M779_TREE_PARENT(M779_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_1342C(M779_TREENODE *x, M779_TREENODE **root)
{
    M779_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M779_TREE_PARENT(x)->left) {
        M779_TREE_PARENT(x)->left = y;
    }
    else {
        M779_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_134F4(M779_TREENODE *x, M779_TREENODE **root)
{
    M779_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M779_TREE_PARENT(x)->left) {
        M779_TREE_PARENT(x)->left = y;
    }
    else {
        M779_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M779_TREE *fn_1_135BC(M779_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_4A8 = NULL;
        if (del > 0) {
            fn_1_13A6C(tree);
        }
    }
    return tree;
}

void fn_1_13618(void *alloc) { }

void fn_1_1361C(M779_TREE *tree) { }

void fn_1_13620(void *alloc, M779_TREENODE *node, s32 num)
{
    fn_1_13A6C(node);
}

void fn_1_13648(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

const s32 lbl_1_rodata_748 = 2 * 0xC0000; /* heap size */
const s32 lbl_1_rodata_750 = 1; /* heap kind */

M779_MEMMAN *lbl_1_bss_4B0;


static inline void *M779_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_750) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1364C(s32 size)
{
    return M779_HeapAlloc(size);
}

void fn_1_136D0(void)
{
    if (lbl_1_bss_4B0 == NULL) {
        s32 size = lbl_1_rodata_748;
        lbl_1_bss_4B0 = fn_1_13BC8(M779_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M779_DTORLINK *lbl_1_bss_4B8;

void fn_1_1379C(void *obj, void (*dtor)(void *, s32), M779_DTORLINK *link)
{
    link->next = lbl_1_bss_4B8;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_4B8 = link;
}

/* __destroy_global_chain */
void fn_1_137C4(void)
{
    M779_DTORLINK *link;
    while ((link = lbl_1_bss_4B8) != NULL) {
        lbl_1_bss_4B8 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_13824(void *ptmf)
{
    M779_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_13854(void *a, void *b)
{
    M779_PTMF *p = a;
    M779_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_1396C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_4B0 == NULL) {
        fn_1_136D0();
    }
    ptr = fn_1_13DB8(lbl_1_bss_4B0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_139EC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_4B0 == NULL) {
        fn_1_136D0();
    }
    ptr = fn_1_13DB8(lbl_1_bss_4B0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_13A6C(void *ptr)
{
    if (!lbl_1_bss_4B0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13C18(lbl_1_bss_4B0, ptr);
}

void fn_1_13AD0(void *ptr)
{
    if (!lbl_1_bss_4B0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13C18(lbl_1_bss_4B0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_13B34(M779_MEMMAN *man, M779_MEMBLOCK *block, s32 size)
{
    M779_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M779_MEMBLOCK *)((u8 *)block + size);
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

M779_MEMMAN *fn_1_13BC8(void *buf, s32 size)
{
    M779_MEMMAN *man = buf;
    fn_1_13D40(man, man + 1, size - sizeof(M779_MEMMAN));
    return man;
}

void fn_1_13C18(M779_MEMMAN *man, void *ptr)
{
    M779_MEMBLOCK *block;
    M779_MEMBLOCK *next;
    M779_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M779_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_13CFC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_13CFC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_13CFC(M779_MEMMAN *man, M779_MEMBLOCK *block)
{
    M779_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_13D40(M779_MEMMAN *man, void *start, s32 size)
{
    M779_MEMBLOCK *first = (M779_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_13DB8(M779_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M779_MEMBLOCK);
    return fn_1_13B34(man, fn_1_13E20(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M779_MEMBLOCK *fn_1_13E20(M779_MEMMAN *man, u32 size)
{
    M779_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M779_MEMBLOCK *block = *link;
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
void fn_1_13E78(M779_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1425C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_13F3C(M779_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1425C(cam, &right, &up, &back);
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
void fn_1_14194(M779_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_14200(M779_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1425C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1425C(M779_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_14304(M779_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_14358(M779_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_143C0(cam, &world);
}

void fn_1_143C0(M779_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_14414(M779_CAMERA *cam)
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
void fn_1_144A8(M779_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_14514(M779_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_145CC(M779_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1460C(M779_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1464C(M779_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M779_CamFitInit(M779_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M779_CamFitKill(M779_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_13A6C(fit->rad.data);
    }
    fn_1_162B0(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_14684(M779_CAMERA *cam, M779_FITVIEW *view, M779_VECTOR *targets)
{
    M779_CAMFIT fit;
    float dist;
    M779_CamFitInit(&fit);
    fn_1_14A78(&fit, cam, view, targets);
    dist = fit.dist;
    M779_CamFitKill(&fit);
    return dist;
}

M779_CAMFIT *fn_1_14750(M779_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_13A6C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_162B0(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_13A6C(fit);
        }
    }
    return fit;
}

M779_VECTOR *fn_1_1481C(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_148B0(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

/* As fn_1_14684 for one target. */
float fn_1_1493C(M779_CAMERA *cam, M779_FITVIEW *view, M779_FITTARGET *target)
{
    M779_VECTOR targets;
    M779_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    M779_VectorInsert(&targets, targets.data, 1, &target, sizeof(void *), 0x1FFFFFFF);
    M779_CamFitInit(&fit);
    fn_1_14A78(&fit, cam, view, &targets);
    dist = fit.dist;
    M779_CamFitKill(&fit);
    if (targets.data) {
        fn_1_13A6C(targets.data);
    }
    return dist;
}




void fn_1_14A78(M779_CAMFIT *fit, M779_CAMERA *cam, M779_FITVIEW *view, M779_VECTOR *targets)
{
    if (fn_1_14B08(fit, cam, targets) > 0) {
        fn_1_14CD0(fit, view);
        fn_1_14E70(fit);
        fn_1_15148(fit);
        fn_1_1521C(fit, view);
        fn_1_1552C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_14B08(M779_CAMFIT *fit, M779_CAMERA *cam, M779_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_16254(&fit->pts);
    fit->rad.size = 0;
    fn_1_16030(&fit->pts, num);
    fn_1_15908(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M779_FITTARGET *target = ((M779_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_15A3C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_7EE4(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_14CD0(M779_CAMFIT *fit, M779_FITVIEW *view)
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
void fn_1_14E70(M779_CAMFIT *fit)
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

void fn_1_15148(M779_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1521C(M779_CAMFIT *fit, M779_FITVIEW *view)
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

void fn_1_1552C(M779_CAMFIT *fit, M779_CAMERA *cam)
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

void fn_1_155F4(M779_FITVIEW *view)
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
void fn_1_15688(M779_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_15700(M779_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M779_VECTOR *fn_1_15758(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_162B0(vec, 0);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_157B8(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_162B0(vec, 0);
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

void fn_1_15810(M779_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M779_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1396C(2 * (num * 4));
        if (data == NULL) {
            fprintf(M779_STDERR, "Memory allocation failure");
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


void fn_1_15908(M779_VECTOR *vec, u32 num)
{
    M779_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_15A3C(M779_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M779_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_16030(M779_VECTOR *vec, u32 num)
{
    M779_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_16254(M779_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_162B0(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M779_CamFromQuat(M779_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_16354(M779_CAMERA *cam, M779_CAMQUAT *src)
{
    M779_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_163F4(M779_CAMERA *cam, M779_CAMQUAT *dst)
{
    Mtx m;
    fn_1_14304(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_16458(M779_CAMERA *cam, M779_CAMQUAT *a, M779_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M779_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_16568(M779_CAMERA *cam, M779_CAMERA *a, M779_CAMERA *b, float t)
{
    Mtx m;
    M779_CAMQUAT qa;
    M779_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_14304(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_14304(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M779_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M779_TAGPT) ---- */
M779_TAGPT *lbl_1_bss_4C0;

M779_TAGPT *fn_1_166D8(M779_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_16B40(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M779_TAGPT *fn_1_16750(M779_TAGPT *pt, M779_TAGPT *src)
{
    fn_1_168C4(pt, src);
    fn_1_16B40(pt);
    return pt;
}

M779_TAGPT *fn_1_16794(M779_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_16B40(pt);
    return pt;
}

M779_TAGPT *fn_1_16828(M779_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_16B40(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_168C4(M779_TAGPT *pt, M779_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_1692C(M779_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_16950(M779_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M779_TAGPT *fn_1_1696C(M779_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_16B60(pt);
        if (del > 0) {
            fn_1_13A6C(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_169C0(M779_VECTOR *out, s32 id)
{
    M779_TAGPT *pt;
    for (pt = lbl_1_bss_4C0; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M779_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_16A80(M779_VECTOR *out, s32 id)
{
    M779_TAGPT *pt;
    for (pt = lbl_1_bss_4C0; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M779_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_16B40(M779_TAGPT *pt)
{
    pt->next = lbl_1_bss_4C0;
    lbl_1_bss_4C0 = pt;
}

void fn_1_16B60(M779_TAGPT *pt)
{
    M779_TAGPT **link = &lbl_1_bss_4C0;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_16B9C(M779_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_16BAC(M779_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_16BC0(M779_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_16BD4(M779_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_16BE8(M779_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_6C8[8] = { NULL, NULL, NULL, NULL, fn_1_16F74, fn_1_16F6C, fn_1_16C94, fn_1_16F0C };

M779_CAMMOTION *fn_1_16BFC(M779_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1C718(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_6C8;
    cam->listener.vtbl = &lbl_1_data_6C8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_16D24(cam, camBit);
    fn_1_20BB0(&cam->model, 0x40000002);
    return cam;
}

M779_CAMMOTION *fn_1_16C94(M779_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_6C8;
        cam->listener.vtbl = &lbl_1_data_6C8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1C7F4(&cam->listener, 0);
        if (cam) {
            fn_1_20B68(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_13A6C(cam);
        }
    }
    return cam;
}

void fn_1_16D24(M779_CAMMOTION *cam, u16 camBit)
{
    fn_1_20B68(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_20F44(&cam->model, 0);
    fn_1_21D0C(&cam->model, 1.0f, 1);
}

void fn_1_16DB0(M779_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_16E60(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_16E0C(M779_CAMMOTION *cam)
{
    if (fn_1_16E60(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_16E60(M779_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_16E94(M779_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_21C70(&cam->model);
    return fn_1_21B84(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_16F0C(M779_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_21EB4(&cam->model)) {
        fn_1_20B68(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_16F6C(M779_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16F0C
}
#else
void fn_1_16F6C(M779_LISTENER *listener)
{
    fn_1_16F0C((M779_CAMMOTION *)((u8 *)listener - offsetof(M779_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M779_CAMMOTION *fn_1_16F74(M779_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16C94
}
#else
M779_CAMMOTION *fn_1_16F74(M779_LISTENER *listener, s16 del)
{
    return fn_1_16C94((M779_CAMMOTION *)((u8 *)listener - offsetof(M779_CAMMOTION, listener)), del);
}
#endif

M779_MODEL *fn_1_16F7C(M779_MODEL *model, s16 del)
{
    if (model) {
        fn_1_20B68(model, -1);
        if (del > 0) {
            fn_1_13A6C(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */




void fn_1_16FD4(void) { }

void fn_1_16FD8(void) { }

M779_DEBUGCAM *fn_1_16FDC(M779_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_14414(&dbg->cam);
    return dbg;
}

void fn_1_17040(M779_DEBUGCAM *dbg, s32 a, s32 b) { }

M779_CAMERA *fn_1_17044(M779_CAMERA *dst, M779_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M779_BROADCASTER *lbl_1_bss_4C8;
void *lbl_1_bss_4CC;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_720[4] = { NULL, NULL, fn_1_17E78, NULL };
void *lbl_1_data_730[4] = { NULL, NULL, fn_1_1B434, NULL };


#define M779_SET_END(set) ((M779_TREENODE *)&(set)->root)
#define M779_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M779_TREENODE *M779_TreeMin(M779_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M779_TREENODE *M779_TreeNext(M779_TREENODE *node)
{
    M779_TREENODE *parent;
    if (node->right) {
        return M779_TreeMin(node->right);
    }
    while (node != (parent = M779_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M779_TreeLink(u32 *size, M779_TREENODE **rootp, M779_TREENODE **leftmostp, M779_TREENODE *parent, u8 left,
    u8 leftmost, M779_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M779_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_12FEC(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M779_BroadcasterInit(M779_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M779_VECTOR empty;
    fn_1_191C0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1C130(&bc->queue, &qcomp, &empty);
    fn_1_1B6AC(&empty, 0);
    lbl_1_bss_4C8 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M779_BROADCASTER *fn_1_170A4(M779_BROADCASTER *bc)
{
    M779_BroadcasterInit(bc);
    return bc;
}

M779_EVQUEUE *fn_1_1715C(M779_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1B6AC(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_13A6C(queue);
        }
    }
    return queue;
}

M779_EVQUEUE *fn_1_171C4(M779_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1B6AC(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_13A6C(queue);
        }
    }
    return queue;
}

M779_VECTOR *fn_1_17224(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B6AC(vec, 0);
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_TREE *fn_1_1727C(M779_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1888C(map, (M779_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

static inline void M779_BroadcasterKill(M779_BROADCASTER *bc)
{
    lbl_1_bss_4C8 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1B6AC(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1888C(&bc->channels, (M779_CHNODE *)bc->channels.root);
    }
}

M779_BROADCASTER *fn_1_17300(M779_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M779_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_13A6C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_173CC(M779_TREE *map, s32 ch, void *value)
{
    M779_INSRESULT result;
    M779_CHNODE *it;
    fn_1_186C8(&it, map, &ch);
    if (it == (M779_CHNODE *)M779_TREE_END(map)) {
        M779_SET set;
        M779_CHPAIR pair;
        M779_CHPAIR copy;
        M779_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_198A0(&set, &comp, &alloc);
        fn_1_1B2FC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1979C(&copy.set, &pair.set);
        fn_1_1906C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_19200(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_19200(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_19200(&set, set.root);
        }
    }
    fn_1_19660(&result, &it->set, &value);
}

M779_CHPAIR *fn_1_17578(M779_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19200(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_13A6C(pair);
        }
    }
    return pair;
}

M779_CHPAIR *fn_1_1760C(M779_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19200(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_13A6C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_176A0(M779_TREE *map, void *value)
{
    M779_TREENODE *it = map->leftmost;
    M779_TREENODE *end = M779_TREE_END(map);
    while (it != end) {
        fn_1_1862C(&((M779_CHNODE *)it)->set, &value);
        fn_1_187D4(&it);
    }
}

void *fn_1_17730(void *owner)
{
    M779_BROADCASTER *bc;
    lbl_1_bss_4CC = owner;
    bc = fn_1_1396C(sizeof(M779_BROADCASTER));
    if (bc) {
        M779_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_17804(void *owner, s16 del)
{
    if (owner) {
        M779_BROADCASTER *bc = lbl_1_bss_4C8;
        if (bc) {
            M779_BroadcasterKill(bc);
            fn_1_13A6C(bc);
        }
        if (owner) {
            lbl_1_bss_4CC = NULL;
        }
        if (del > 0) {
            fn_1_13A6C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_17908(void)
{
    M779_BROADCASTER *bc = lbl_1_bss_4C8;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1B48C(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M779_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_179D8(bc, (M779_EVMSG *)event);
            fn_1_1C018(&bc->queue);
        }
    }
}

static inline void M779_Dispatch(M779_BROADCASTER *bc, M779_EVMSG *msg)
{
    M779_CHNODE *it;
    fn_1_186C8(&it, &bc->channels, &msg->ch);
    if (it != (M779_CHNODE *)M779_TREE_END(&bc->channels) && it->set.size) {
        M779_EVFUNC func;
        M779_TREENODE *node;
        M779_TREENODE *end = M779_SET_END(&it->set);
        func.func = fn_1_17BA0;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_187D4(&node)) {
            func.func((M779_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_179D8(M779_BROADCASTER *bc, M779_EVMSG *msg)
{
    M779_Dispatch(bc, msg);
}

u8 fn_1_17BA0(M779_EVRECV *recv, M779_EVMSG *msg)
{
    ((void (*)(M779_EVRECV *, M779_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M779_Send(M779_EVMSG *msg, float delay)
{
    M779_BROADCASTER *bc = lbl_1_bss_4C8;
    if (bc) {
        if (delay > 0.0f) {
            M779_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1C09C(&bc->queue, &event);
        }
        else {
            M779_Dispatch(bc, msg);
        }
    }
}

void fn_1_17BE0(M779_EVMSG *msg, float delay)
{
    M779_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M779_EVRECV *fn_1_17E5C(M779_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_730;
    recv->vtbl = lbl_1_data_720;
    return recv;
}

M779_EVRECV *fn_1_17E78(M779_EVRECV *recv, s16 del)
{
    if (recv) {
        M779_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_720;
        bc = lbl_1_bss_4C8;
        if (bc) {
            fn_1_176A0(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_730;
        }
        if (del > 0) {
            fn_1_13A6C(recv);
        }
    }
    return recv;
}

void fn_1_17F64(M779_EVRECV *recv, s32 ch)
{
    fn_1_173CC(&lbl_1_bss_4C8->channels, ch, recv);
}

void fn_1_17FB8(s32 ch, s32 p1, s32 p2, float delay)
{
    M779_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M779_Send(&msg, delay);
}

void fn_1_1827C(s32 ch, s32 p1, float delay)
{
    M779_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M779_Send(&msg, delay);
}

M779_TREE *fn_1_18534(M779_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1888C(map, (M779_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

M779_SET *fn_1_185B0(M779_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_19200(set, set->root);
        }
        if (del > 0) {
            fn_1_13A6C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1862C(M779_SET *set, void **value)
{
    M779_TREENODE *it;
    fn_1_198E0(&it, set, value);
    if (it == M779_SET_END(set)) {
        return 0;
    }
    fn_1_1A3E0(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_186C8(M779_CHNODE **result, M779_TREE *map, s32 *ch)
{
    M779_CHNODE *node = (M779_CHNODE *)map->root;
    M779_CHNODE *lower = (M779_CHNODE *)M779_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M779_CHNODE *)M779_TREE_END(map) || *ch < lower->ch) {
        *result = (M779_CHNODE *)M779_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_187D4(M779_TREENODE **it)
{
    *it = M779_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1888C(M779_TREE *map, M779_CHNODE *node)
{
    if (node->left) {
        fn_1_1888C(map, node->left);
    }
    if (node->right) {
        fn_1_1888C(map, node->right);
    }
    fn_1_17578((M779_CHPAIR *)&node->ch, -1);
    fn_1_13A6C(node);
}

void *fn_1_19054(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1905C(void *tree)
{
    return tree;
}

void *fn_1_19060(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_19068(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1906C(M779_INSRESULT *result, M779_TREE *map, void *pair)
{
    M779_CHPAIR *value = pair;
    M779_CHNODE *found = NULL;
    M779_CHNODE *parent = (M779_CHNODE *)M779_TREE_END(map);
    M779_CHNODE *node = (M779_CHNODE *)map->root;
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
        result->node = fn_1_199C8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_191C0(M779_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M779_TREE_END(map);
    return map;
}

void fn_1_19200(M779_SET *set, M779_TREENODE *node)
{
    if (node->left) {
        fn_1_19200(set, node->left);
    }
    if (node->right) {
        fn_1_19200(set, node->right);
    }
    fn_1_13A6C(node);
}

/* set::insert(value) */
void fn_1_19660(M779_INSRESULT *result, M779_SET *set, void **value)
{
    M779_TREENODE *found = NULL;
    M779_TREENODE *parent = M779_SET_END(set);
    M779_TREENODE *node = set->root;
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
        result->node = fn_1_19B08(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M779_SET *fn_1_1979C(M779_SET *dst, M779_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_19C54(dst, src->root);
        M779_SET_PARENT(dst->root, M779_SET_END(dst));
        dst->leftmost = M779_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M779_SET_END(dst);
    }
    return dst;
}

void *fn_1_198A0(M779_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M779_SET_END(set);
    return set;
}

/* set::find */
void fn_1_198E0(M779_TREENODE **result, M779_SET *set, void **value)
{
    M779_TREENODE *node = set->root;
    M779_TREENODE *lower = M779_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M779_SET_END(set) || (u32)*value < lower->key) {
        *result = M779_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M779_CHNODE *fn_1_199C8(M779_TREE *map, M779_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M779_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M779_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1396C(sizeof(M779_CHNODE));
    if (node == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1B538(&map->root, (M779_CHPAIR *)&node->ch, pair);
    M779_TreeLink(&map->size, &map->root, &map->leftmost, (M779_TREENODE *)parent, left, leftmost, (M779_TREENODE *)node);
    return node;
}

M779_TREENODE *fn_1_19B08(M779_SET *set, M779_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M779_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M779_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1396C(sizeof(M779_TREENODE));
    if (node == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M779_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M779_TREENODE *fn_1_19C54(M779_SET *set, M779_TREENODE *src)
{
    M779_TREENODE *node = fn_1_1396C(sizeof(M779_TREENODE));
    if (node == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_19C54(set, src->left);
        M779_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_19C54(set, src->right);
        M779_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1A344(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1A370(M779_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1A39C(M779_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1A3CC(u32 *parentColor, M779_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1A3E0(M779_SET *set, M779_TREENODE **it)
{
    M779_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M779_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1A51C(node, set->root);
    fn_1_13A6C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1A51C(M779_TREENODE *z, M779_TREENODE *root)
{
    M779_TREENODE *y = z;
    M779_TREENODE *x;
    M779_TREENODE *xParent;
    M779_TREENODE *w;
    M779_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M779_TreeMin(y->right);
        x = y->right;
    }
    zParent = M779_TREE_PARENT(z);
    if (y != z) {
        M779_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M779_TREE_PARENT(y);
            if (x) {
                M779_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M779_SET_PARENT(z->right, y);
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
            M779_SET_PARENT(x, xParent);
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
    if (M779_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M779_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M779_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_134F4(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M779_TREE_RED(w->left)) && (w->right == NULL || !M779_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M779_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M779_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1342C(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_134F4(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M779_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1342C(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M779_TREE_RED(w->right)) && (w->left == NULL || !M779_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M779_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M779_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_134F4(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_1342C(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1B2FC(void *pair, s32 ch, M779_SET *set)
{
    M779_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1979C(&p->set, set);
    return p;
}

M779_SET *fn_1_1B354(M779_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_19200(set, set->root);
        }
        if (del > 0) {
            fn_1_13A6C(set);
        }
    }
    return set;
}

void *fn_1_1B3D8(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_4CC = NULL;
        if (del > 0) {
            fn_1_13A6C(owner);
        }
    }
    return owner;
}

M779_EVRECV *fn_1_1B434(M779_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_730;
        if (del > 0) {
            fn_1_13A6C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1B48C(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1B4A4(void *alloc) { }
void fn_1_1B4A8(void *alloc) { }
void fn_1_1B4AC(void *alloc) { }
void fn_1_1B4B0(void *alloc) { }
void fn_1_1B4B4(void *alloc) { }

void fn_1_1B4B8(void *alloc, void *ptr)
{
    fn_1_13A6C(ptr);
}

void fn_1_1B4E0(void *alloc) { }

void fn_1_1B4E4(void *alloc, void *ptr)
{
    fn_1_13A6C(ptr);
}

void fn_1_1B50C(void *alloc, void *pair)
{
    fn_1_17578(pair, -1);
}


void fn_1_1B538(void *alloc, M779_CHPAIR *dst, M779_CHPAIR *src)
{
    if (dst) {
        fn_1_1B58C(dst, src);
    }
}


void *fn_1_1B58C(M779_CHPAIR *dst, M779_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1B5D8(&dst->set, &src->set);
    return dst;
}

M779_SET *fn_1_1B5D8(M779_SET *dst, M779_SET *src)
{
    fn_1_1979C(dst, src);
    return dst;
}

void fn_1_1B614(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1B648(void *alloc, u32 num)
{
    void *ptr = fn_1_1396C(num * sizeof(M779_TREENODE));
    if (ptr == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_1B6AC(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B738(vec);
        if (vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

void fn_1_1B738(M779_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1B794(M779_VECTOR *vec, M779_EVENT *first, M779_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M779_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M779_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1396C(num * sizeof(M779_EVENT));
        if (data == NULL) {
            fprintf(M779_STDERR, "Memory allocation failure");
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

void fn_1_1B914(M779_VECTOR *vec, M779_EVENT *pos, s32 num, M779_EVENT *value)
{
    M779_VectorInsert(vec, pos, num, value, sizeof(M779_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1C018(M779_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M779_EVENT *data = queue->events.data;
    fn_1_1C33C(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1C09C(M779_EVQUEUE *queue, M779_EVENT *event)
{
    u8 comp;
    M779_EVENT *data;
    fn_1_1B914(&queue->events, (M779_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1C214(data, data + queue->events.size, &comp);
}

M779_EVQUEUE *fn_1_1C130(M779_EVQUEUE *queue, u8 *comp, M779_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M779_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1B794(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1C460(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1C214(M779_EVENT *first, M779_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M779_EVENT value;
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
void fn_1_1C33C(M779_EVENT *first, M779_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M779_EVENT value;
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
        fn_1_1C5E8(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1C460(M779_EVENT *first, M779_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M779_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1C5E8(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1C5E8(M779_EVENT *first, s32 len, s32 hole, M779_EVENT *value, u8 *comp)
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

M779_GOBJMAN *lbl_1_bss_40;


void *lbl_1_data_7B0[4] = { NULL, NULL, fn_1_1C7F4, NULL };
void *lbl_1_data_828[4] = { NULL, NULL, fn_1_1ED00, NULL };

void *fn_1_1C6D4(void *a, void *b)
{
    return b;
}

void fn_1_1C6DC(char *msg)
{
    fprintf(M779_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M779_LISTENER *fn_1_1C718(M779_LISTENER *obj, s32 eventId)
{
    fn_1_1EDB8(&obj->node);
    obj->vtbl = lbl_1_data_7B0;
    obj->eventId = eventId;
    fn_1_1CB9C(lbl_1_bss_40, obj);
    return obj;
}

M779_LISTENER *fn_1_1C79C(M779_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1EDC4(&obj->node, 0);
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

M779_LISTENER *fn_1_1C7F4(M779_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_7B0;
        if (obj) {
            fn_1_1EDC4(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

M779_GOBJMAN *fn_1_1C860(M779_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_40 = man;
    fn_1_1E054(&man->lists, &comp[4], &comp[5]);
    fn_1_1E654(&man->pre, &comp[2], &comp[3]);
    fn_1_1E654(&man->post, &comp[0], &comp[1]);
    return man;
}

M779_TREE *fn_1_1C8EC(M779_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1E094(map, map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M779_GOBJMAN *fn_1_1C970(M779_GOBJMAN *man, s16 del)
{
    if (man) {
        M779_TREENODE *it = man->lists.leftmost;
        M779_TREENODE *end = M779_TREE_END(&man->lists);
        while (it != end) {
            M779_LINKNODE *head = it->value;
            M779_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M779_LISTENER *obj = (M779_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M779_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1EDC4(head2, 0);
                fn_1_13A6C(head2);
            }
            fn_1_187D4(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1E094(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1E094(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1DA94(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_13A6C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1CB9C(M779_GOBJMAN *man, M779_LISTENER *obj)
{
    M779_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1D610(&it, &man->lists, &id);
    if (it == M779_TREE_END(&man->lists)) {
        M779_LINKNODE *head = fn_1_1396C(sizeof(M779_LINKNODE));
        M779_TREEPAIR pair;
        M779_INSRESULT result;
        if (head) {
            fn_1_1EDB8(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1DF00(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1EE7C(&obj->node, it->value);
}

void fn_1_1CC84(M779_LINKNODE *node)
{
    M779_LISTENER *obj = (M779_LISTENER *)node;
    ((void (*)(M779_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1CCB8(M779_GOBJMAN *man, M779_TREEPAIR *pair)
{
    s32 id = pair->key;
    M779_TREENODE *it;
    if (fn_1_1D270(id)) {
        fn_1_1D988(&it, &man->pre, &id);
        if (it != M779_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1D71C(&man->pre, &id)->value)();
        }
        fn_1_1EAFC(pair->value, fn_1_1CC84);
        fn_1_1D988(&it, &man->post, &id);
        if (it != M779_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1D71C(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1CE24(void)
{
    M779_GOBJMAN *man = lbl_1_bss_40;
    M779_TREENODE *it = man->lists.leftmost;
    M779_TREENODE *end = M779_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1CCB8(man, (M779_TREEPAIR *)&it->key);
        fn_1_187D4(&it);
    }
}

static inline void M779_HookSet(M779_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1D844(map, &id);
    }
    else {
        M779_TREENODE *it;
        fn_1_1D988(&it, map, &id);
        if (it == M779_TREE_END(map)) {
            M779_TREEPAIR pair;
            M779_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1E500(&result, map, &pair);
        }
        else {
            fn_1_1D71C(map, &id)->value = func;
        }
    }
}

void fn_1_1CFD4(s32 id, void (*func)(void))
{
    M779_HookSet(&lbl_1_bss_40->pre, id, func);
}

void fn_1_1D0DC(s32 id, void (*func)(void))
{
    M779_HookSet(&lbl_1_bss_40->post, id, func);
}

static inline M779_LINKNODE *M779_ListGet(s32 id)
{
    M779_GOBJMAN *man = lbl_1_bss_40;
    M779_TREENODE *it;
    fn_1_1D610(&it, &man->lists, &id);
    if (it == M779_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M779_LINKNODE *fn_1_1D1E4(s32 id)
{
    return M779_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1D270(s32 id)
{
    M779_LINKNODE *head = M779_ListGet(id);
    M779_LINKNODE *node;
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
void fn_1_1D364(s32 id, M779_VECTOR *out)
{
    M779_LINKNODE *head;
    M779_LINKNODE *node;
    out->size = 0;
    head = M779_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M779_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M779_TREE *fn_1_1D494(M779_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1E094(map, map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

M779_TREE *fn_1_1D510(M779_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1DA94(map, map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

M779_TREE *fn_1_1D594(M779_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1DA94(map, map->root);
        }
        if (del > 0) {
            fn_1_13A6C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M779_MapFindS32(M779_TREENODE **result, M779_TREE *map, s32 *key)
{
    M779_TREENODE *node = map->root;
    M779_TREENODE *lower = M779_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M779_TREE_END(map) || *key < (s32)lower->key) {
        *result = M779_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M779_TREENODE *M779_MapInsertPosS32(M779_TREE *map, s32 key, M779_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M779_TREENODE *found = NULL;
    M779_TREENODE *parent = M779_TREE_END(map);
    M779_TREENODE *node = map->root;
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

void fn_1_1D610(M779_TREENODE **result, M779_TREE *map, s32 *key)
{
    M779_MapFindS32(result, map, key);
}

/* operator[] */
M779_TREEPAIR *fn_1_1D71C(M779_TREE *map, s32 *key)
{
    M779_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M779_TREENODE *found = M779_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M779_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M779_TREEPAIR *)&fn_1_1E7FC(map, parent, left, leftmost, &pair)->key;
    }
    return (M779_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1D844(M779_TREE *map, s32 *key)
{
    M779_TREENODE *it;
    M779_MapFindS32(&it, map, key);
    if (it == M779_TREE_END(map)) {
        return 0;
    }
    fn_1_1E964(map, &it);
    return 1;
}

void fn_1_1D988(M779_TREENODE **result, M779_TREE *map, s32 *key)
{
    M779_MapFindS32(result, map, key);
}


void fn_1_1DA94(M779_TREE *map, M779_TREENODE *node)
{
    if (node->left) {
        fn_1_1DA94(map, node->left);
    }
    if (node->right) {
        fn_1_1DA94(map, node->right);
    }
    fn_1_13A6C(node);
}

void *fn_1_1DEF4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1DEFC(void *tree)
{
    return tree;
}

void fn_1_1DF00(M779_INSRESULT *result, M779_TREE *map, M779_TREEPAIR *pair)
{
    M779_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M779_TREENODE *found = M779_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1E694(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1E054(M779_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M779_TREE_END(map);
}

void fn_1_1E094(M779_TREE *map, M779_TREENODE *node)
{
    if (node->left) {
        fn_1_1E094(map, node->left);
    }
    if (node->right) {
        fn_1_1E094(map, node->right);
    }
    fn_1_13A6C(node);
}

void *fn_1_1E4F4(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1E4FC(void *tree)
{
    return tree;
}

void fn_1_1E500(M779_INSRESULT *result, M779_TREE *map, M779_TREEPAIR *pair)
{
    M779_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M779_TREENODE *found = M779_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1E7FC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1E654(M779_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M779_TREE_END(map);
}

static inline M779_TREENODE *M779_MapNodeNew(M779_TREE *map, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair)
{
    M779_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M779_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1396C(sizeof(M779_TREENODE));
    if (node == NULL) {
        fprintf(M779_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M779_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M779_TREENODE *fn_1_1E694(M779_TREE *map, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair)
{
    return M779_MapNodeNew(map, parent, left, leftmost, pair);
}

M779_TREENODE *fn_1_1E7FC(M779_TREE *map, M779_TREENODE *parent, u8 left, u8 leftmost, M779_TREEPAIR *pair)
{
    return M779_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1E964(M779_TREE *map, M779_TREENODE **it)
{
    M779_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M779_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1A51C(node, map->root);
    fn_1_13A6C(node);
    map->size--;
}

void *fn_1_1EAA0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1EAFC(M779_LINKNODE *list, void (*func)(M779_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M779_LINKNODE tmp;
        fn_1_1EDB8(&tmp);
        fn_1_1EEAC(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M779_LINKNODE *node = tmp.next;
            fn_1_1EE28(node);
            fn_1_1EE7C(node, list);
            func(node);
        }
        fn_1_1EDC4(&tmp, 0);
    }
}

M779_LINKNODE *fn_1_1EBEC(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

void fn_1_1EC44(void *alloc) { }
void fn_1_1EC48(void *alloc) { }
void fn_1_1EC4C(void *alloc) { }
void fn_1_1EC50(void *alloc) { }

void fn_1_1EC54(void *alloc, void *ptr)
{
    fn_1_13A6C(ptr);
}

void fn_1_1EC7C(void *alloc) { }

void fn_1_1EC80(void *alloc, void *ptr)
{
    fn_1_13A6C(ptr);
}

void fn_1_1ECA8(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M779_HOOKOBJ *fn_1_1ECAC(M779_HOOKOBJ *obj)
{
    fn_1_207E8(&obj->model, fn_1_1ED74);
    obj->vtbl = lbl_1_data_828;
    fn_1_210F0(&obj->model, obj);
    return obj;
}

M779_HOOKOBJ *fn_1_1ED00(M779_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_828;
        if (obj && obj) {
            fn_1_20B68(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

void fn_1_1ED74(HU3D_MODEL *model, Mtx *mtx)
{
    M779_HOOKOBJ *obj = model->hookData;
    ((void (*)(M779_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_1EDB8(M779_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M779_LINKNODE *fn_1_1EDC4(M779_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

void fn_1_1EE28(M779_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1EE4C(M779_LINKNODE *node, M779_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1EE7C(M779_LINKNODE *node, M779_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1EEAC(M779_LINKNODE *src, M779_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M779_LINKNODE *first = src->next;
        M779_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1EF34(M779_LINKNODE *list, u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M779_LINKNODE *node;
        M779_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1EFEC(comp, list->next);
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
M779_LINKNODE *fn_1_1EFEC(u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *), M779_LINKNODE *list)
{
    M779_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1F694(&list);
    list = fn_1_1EFEC(comp, list);
    second = fn_1_1EFEC(comp, second);
    return fn_1_1F6E8(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M779_LINKNODE *fn_1_1F694(M779_LINKNODE **list)
{
    M779_LINKNODE *fast = *list;
    M779_LINKNODE *second;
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

M779_LINKNODE *fn_1_1F6E8(u8 (*comp)(M779_LINKNODE *, M779_LINKNODE *), M779_LINKNODE *a, M779_LINKNODE *b)
{
    M779_LINKNODE head;
    M779_LINKNODE *tail = &head;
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

M779_DTORLINK lbl_1_bss_4D0;
M779_LINKNODE lbl_1_bss_4DC;
s32 lbl_1_bss_4E4;

static inline M779_LISTENER *M779_ListFirst(void)
{
    M779_LINKNODE *node = lbl_1_bss_4DC.prev;
    M779_LINKNODE *n = node;
    return (M779_LISTENER *)n;
}

/* Sends channel ch to every listener. */
void fn_1_1F794(s32 ch)
{
    M779_LISTENER *it = M779_ListFirst();
    M779_LINKNODE *end = &lbl_1_bss_4DC;

    lbl_1_bss_4E4 = ch;
    while ((M779_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M779_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M779_LINKNODE *next = it->node.prev;
            it = (M779_LISTENER *)next;
        }
    }
}

u8 fn_1_1F82C(void)
{
    M779_LISTENER *it = M779_ListFirst();
    M779_LINKNODE *end = &lbl_1_bss_4DC;

    while ((M779_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_4E4;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M779_LINKNODE *next = it->node.prev;
            it = (M779_LISTENER *)next;
        }
    }
    return TRUE;
}

void fn_1_1F8B8(void)
{
    M779_LISTENER *it = M779_ListFirst();
    M779_LINKNODE *end = &lbl_1_bss_4DC;

    while ((M779_LINKNODE *)it != end) {
        ((void (*)(M779_LISTENER *))it->vtbl[4])(it);
        {
            M779_LINKNODE *next = it->node.prev;
            it = (M779_LISTENER *)next;
        }
    }
}

void fn_1_1F928(void)
{
    u8 empty;

    do {
        M779_LINKNODE *node = lbl_1_bss_4DC.next;
        M779_LISTENER *last = (M779_LISTENER *)node;
        if (last) {
            last = ((M779_LISTENER * (*)(M779_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
        empty = 0;
        if (lbl_1_bss_4DC.prev == &lbl_1_bss_4DC && lbl_1_bss_4DC.prev == lbl_1_bss_4DC.next) {
            empty = 1;
        }
    } while (!empty);
}

s32 fn_1_1F9F0(void)
{
    return lbl_1_bss_4E4;
}

void fn_1_1FA00(void)
{
    M779_LINKNODE *head = &lbl_1_bss_4DC;
    fn_1_1EDB8(head);
    fn_1_1379C(head, (void (*)(void *, s32))fn_1_1FA58, &lbl_1_bss_4D0);
}

M779_LINKNODE *fn_1_1FA58(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

/* ---- minigame_core.cpp ---- */

M779_MGCORE *lbl_1_bss_44;
u8 lbl_1_bss_4F4;
u8 lbl_1_bss_4F5;
s32 lbl_1_bss_4EC;

void *lbl_1_data_838[6] = { NULL, NULL, fn_1_1FB34, NULL, fn_1_205E8, NULL };


#define M779_GW_MGNO (GwSystem.mgNo)

M779_MGCORE *fn_1_1FAB0(M779_MGCORE *core)
{
    s32 i;
    lbl_1_bss_44 = core;
    core->vtbl = lbl_1_data_838;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2811C();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M779_MGCORE *fn_1_1FB34(M779_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_838;
        if (MgDataTbl[M779_GW_MGNO].type != 3) {
            M779_MGCORE *cur = lbl_1_bss_44;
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
            fn_1_13A6C(core);
        }
    }
    return core;
}

void fn_1_1FC3C(M779_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M779_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1FD3C);
}

void fn_1_1FCC0(M779_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M779_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1FD3C);
}

/* Leave the music playing on exit. */
void fn_1_1FD28(void)
{
    lbl_1_bss_4F5 = 1;
}

void fn_1_1FD3C(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_203F8();
        if (!lbl_1_bss_4F5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1FE4C;
    }
    else {
        fn_1_1FDE0(lbl_1_bss_44);
    }
}

static inline u8 M779_CoreUpdate(M779_MGCORE *core)
{
    u8 done;
    ((void (*)(M779_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1FDE0(M779_MGCORE *core)
{
    return M779_CoreUpdate(core);
}

void fn_1_1FE4C(OMOBJ *obj)
{
    M779_MGCORE *core = lbl_1_bss_44;
    if (WipeCheckEnd()) {
        M779_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M779_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M779_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_4F4) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1FF48(s32 player)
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

BOOL fn_1_1FFBC(s32 player)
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

void fn_1_20030(void)
{
    M779_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_20090(void)
{
    M779_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_200F0(void)
{
    M779_MGCORE *core = lbl_1_bss_44;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_2016C(void)
{
    M779_MGCORE *core = lbl_1_bss_44;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_4EC;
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

void fn_1_2034C(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M779_MGCORE *core = lbl_1_bss_44;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_203CC(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_203F8(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_20424(void)
{
    lbl_1_bss_4F4 = 1;
    omSysExitReq = 1;
}

void fn_1_20448(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_2044C(M779_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_282F0(thread, 0);
    }
}

void fn_1_204AC(M779_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_282F0(thread, 0);
    }
}

void *fn_1_2050C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_4E8;
s32 lbl_1_bss_4F0;

void fn_1_20568(void)
{
    lbl_1_bss_4E8 = fn_1_22C0(2);
    lbl_1_bss_4EC = fn_1_11B8(3.5);
    lbl_1_bss_4F0 = fn_1_11B8(3.5);
}

void fn_1_205E8(M779_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */

u8 lbl_1_bss_4F8;
u8 lbl_1_bss_4F9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M779_ModelAttrInit(M779_MODEL *model)
{
    if (lbl_1_bss_4F8) {
        fn_1_20BB0(model, 0x4000);
    }
    if (lbl_1_bss_4F9) {
        fn_1_20BB0(model, 0x40000040);
        fn_1_20BB0(model, 0x40000001);
    }
}

void fn_1_205EC(M779_MODEL *model)
{
    M779_ModelAttrInit(model);
}

M779_MODEL *fn_1_20668(M779_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M779_ModelAttrInit(model);
    return model;
}


M779_MODEL *fn_1_20704(M779_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_20748(model, dataNum);
    return model;
}

void fn_1_20748(M779_MODEL *model, u32 dataNum)
{
    fn_1_20B68(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M779_ModelAttrInit(model);
}

M779_MODEL *fn_1_207E8(M779_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M779_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_20884(s32 type)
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

M779_MODEL *fn_1_208F0(M779_MODEL *model, s32 charNo, s32 type)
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
    M779_ModelAttrInit(model);
    return model;
}

M779_MODEL *fn_1_20A04(M779_MODEL *model, M779_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M779_ModelAttrInit(model);
    return model;
}

M779_MODEL *fn_1_20AB4(M779_MODEL *model, M779_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M779_ModelAttrInit(model);
    return model;
}

void fn_1_20B68(M779_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_20BB0(M779_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_20BE8(M779_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_20C20(M779_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_20C54(M779_MODEL *model, M779_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_20CD0(M779_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_20D18(M779_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_20D60(M779_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_20DA8(M779_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_20DF0(M779_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_20E40(M779_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_20E7C(M779_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_20EC4(M779_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_20F0C(M779_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_20F44(M779_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_20F7C(M779_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_20FB4(M779_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_21000(M779_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_21068(M779_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_210AC(M779_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_210F0(M779_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_21110(M779_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_21130(M779_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_21198(M779_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_211DC(M779_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M779_ModelObjNames(M779_MODEL *model, M779_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_7EE4(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_21228(M779_MODEL *model, M779_VECTOR *out)
{
    M779_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_212D4(M779_MODEL *model, M779_VECTOR *out, char *exclude)
{
    M779_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_15810(&names, 1, &exclude);
    fn_1_2148C(model, out, &names);
    if (names.data) {
        fn_1_13A6C(names.data);
    }
}

M779_VECTOR *fn_1_2136C(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_21400(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_13A6C(vec->data);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_2148C(M779_MODEL *model, M779_VECTOR *out, M779_VECTOR *exclude)
{
    u32 i;
    M779_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_22214(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_21608(M779_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M779_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_21638(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2169C(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_21700(M779_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_21730(M779_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_21760(M779_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_21798(M779_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_217C8(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_2182C(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_2188C(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_218EC(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M779_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_21980(M779_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M779_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_21A14(M779_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_21A64(M779_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_21A9C(M779_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_21AD4(M779_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_21B0C(M779_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_21B84(M779_MODEL *model)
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

float fn_1_21C08(M779_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_21C3C(M779_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_21C70(M779_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_21CA4(M779_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_21CD8(M779_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_21D0C(M779_MODEL *model, float speed, u8 perSecond)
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

void fn_1_21E14(M779_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_21EB4(M779_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_21F1C(M779_MODEL *model)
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

u8 fn_1_22044(M779_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_22088(M779_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_220B8(M779_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_220E8(M779_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_22128(M779_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_22168(M779_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_22198(M779_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_221EC(void)
{
    lbl_1_bss_4F8 = 1;
}

void fn_1_22200(void)
{
    lbl_1_bss_4F9 = 1;
}

char **fn_1_22214(M779_VECTOR *vec, char **pos)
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


/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_222A4(M779_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_22318(M779_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M779_MTNext(M779_MT *mt)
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

u32 fn_1_224DC(M779_MT *mt)
{
    return M779_MTNext(mt);
}

s32 fn_1_22668(M779_MT *mt)
{
    return M779_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_22800(M779_MT *mt)
{
    return 2.3283064e-10f * (float)M779_MTNext(mt);
}

/* [0, 1) */
float fn_1_229C4(M779_MT *mt)
{
    return 2.3283064e-10f * (float)M779_MTNext(mt);
}

/* (0, 1) */
float fn_1_22B88(M779_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M779_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_22D5C(M779_MT *mt)
{
    u32 a = M779_MTNext(mt) >> 5;
    u32 b = M779_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_230D4(M779_MT *mt)
{
    return 1.1920929e-07f * (float)(M779_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M779_PlayerPad(M779_PLAYER *player)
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

M779_MT lbl_1_bss_500;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };



void fn_1_232A4(u32 seed)
{
    fn_1_222A4(&lbl_1_bss_500, seed);
}

s32 fn_1_232D4(void)
{
    return fn_1_22668(&lbl_1_bss_500);
}

/* [0, max) */
s32 fn_1_232FC(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_22668(&lbl_1_bss_500) % max;
    }
    return value;
}

float fn_1_23358(void)
{
    return fn_1_230D4(&lbl_1_bss_500);
}

float fn_1_23380(float max)
{
    return max * fn_1_22D5C(&lbl_1_bss_500);
}

float fn_1_233B8(float min, float max)
{
    return min + (max - min) * fn_1_22800(&lbl_1_bss_500);
}

void fn_1_23408(void)
{
    fn_1_222A4(&lbl_1_bss_500, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
