#include "REL/m777DLL.h"
#include "REL/m777DLL_vec.h"


static inline s16 M777_CharMotAdd(M777_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M777_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_126E8(&chr->motions, (M777_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M777_PANINFO lbl_1_data_328[16] = { { 48, 80, 1.2f } };
M777_VOLINFO lbl_1_data_3E8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M777_CameraGet(u16 mask)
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

static inline M777_PANINFO *M777_PanInfoGet(u16 mask)
{
    s32 i;
    M777_PANINFO *info = lbl_1_data_328;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_328;
}

static inline s32 M777_VolumeCalc(float dist)
{
    M777_VOLINFO *vol = &lbl_1_data_3E8;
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

static inline void M777_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M777_PANINFO *info = lbl_1_data_328;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M777_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M777_PANINFO *info)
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

static inline s16 M777_PanCalc(HuVecF *screen, M777_PANINFO *info)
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

static inline float M777_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M777_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M777_PanGet(u16 mask, HuVecF *pos)
{
    M777_PANINFO *info = M777_PanInfoGet(mask);
    HU3D_CAMERA *cam = M777_CameraGet(mask);
    HuVecF screen;
    M777_Project(pos, &screen, cam, info);
    return M777_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_A23C(u16 mask)
{
    return M777_CameraGet(mask);
}

M777_PANINFO *fn_1_A2A0(u16 mask)
{
    return M777_PanInfoGet(mask);
}

float fn_1_A304(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M777_PANINFO *info)
{
    return M777_Project(pos, out, cam, info);
}

s32 fn_1_A458(float dist)
{
    return M777_VolumeCalc(dist);
}

s16 fn_1_A54C(HuVecF *screen, M777_PANINFO *info)
{
    return M777_PanCalc(screen, info);
}

s32 fn_1_A63C(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_A664(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_A68C(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M777_VOLINFO *vol = &lbl_1_data_3E8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_A6B8(void) { }

void fn_1_A6BC(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M777_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_A71C(s32 layout)
{
    switch (layout) {
        case 0:
            M777_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M777_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M777_PanSet(1, 48, 64, 0.6f);
            M777_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M777_PanSet(5, 48, 64, 1.2f);
            M777_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M777_PanSet(1, 48, 56, 0.3f);
            M777_PanSet(2, 56, 64, 0.3f);
            M777_PanSet(4, 64, 72, 0.3f);
            M777_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_AB44(u16 camMask, HuVecF *pos)
{
    return M777_VolumeCalc(M777_CameraDist(camMask, pos));
}

s16 fn_1_ACC8(u16 mask, HuVecF *pos)
{
    return M777_PanGet(mask, pos);
}

void fn_1_AF60(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M777_PANINFO *info = M777_PanInfoGet(mask);
    HU3D_CAMERA *cam = M777_CameraGet(mask);
    HuVecF screen;
    float dist = M777_Project(pos, &screen, cam, info);
    *vol = (s16)M777_VolumeCalc(dist);
    *pan = M777_PanCalc(&screen, info);
}

s32 fn_1_B340(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M777_PanGet(mask, pos));
}

void fn_1_B600(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M777_PanGet(mask, pos), delay);
}

s32 fn_1_B8C8(u16 mask, s32 seId, HuVecF *pos)
{
    M777_PANINFO *info = M777_PanInfoGet(mask);
    HU3D_CAMERA *cam = M777_CameraGet(mask);
    HuVecF screen;
    float dist = M777_Project(pos, &screen, cam, info);
    s32 vol = M777_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M777_PanCalc(&screen, info));
}

void fn_1_BCC0(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M777_PANINFO *info = M777_PanInfoGet(mask);
    HU3D_CAMERA *cam = M777_CameraGet(mask);
    HuVecF screen;
    float dist = M777_Project(pos, &screen, cam, info);
    s32 vol = M777_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M777_PanCalc(&screen, info), delay);
}

s16 fn_1_C0C0(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M777_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_C390(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M777_PanGet(mask, pos));
}

BOOL fn_1_C650(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M777_VolumeCalc(M777_CameraDist(mask, pos))) == 0;
}

void fn_1_C7F0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M777_VolumeCalc(M777_CameraDist(mask, pos)));
}

void fn_1_C988(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M777_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M777_VolumeCalc(M777_CameraDist(mask, pos)));
}

BOOL fn_1_CDD4(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M777_TREE *lbl_1_bss_160;


#define M777_TREE_PARENT(node) ((M777_TREENODE *)((node)->parentColor & ~1))
#define M777_TREE_RED(node) ((node)->parentColor & 1)
#define M777_TREE_END(tree) ((M777_TREENODE *)&(tree)->root)

static inline M777_TREE *M777_AnimCacheCreate(void)
{
    M777_TREE *tree = lbl_1_bss_160;
    if (tree == NULL) {
        tree = fn_1_E6E0(sizeof(M777_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_160 = tree;
            fn_1_DBB8(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M777_TreeClear(M777_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_D74C(tree, tree->root);
    }
}

static inline ANIMDATA *M777_AnimCacheGet(u32 dataNum)
{
    M777_TREE *tree = lbl_1_bss_160;
    M777_TREENODE *it;
    ANIMDATA *anim;
    fn_1_D640(&it, tree, &dataNum);
    if (it != M777_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_D518(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























M777_TREE *fn_1_CE0C(void)
{
    return M777_AnimCacheCreate();
}

M777_TREE *fn_1_CE8C(M777_TREE *tree, s16 del)
{
    if (tree) {
        M777_TreeClear(tree);
        if (del > 0) {
            fn_1_E7E0(tree);
        }
    }
    return tree;
}

void fn_1_CF10(void)
{
    M777_TREE *tree = lbl_1_bss_160;
    if (tree) {
        M777_TreeClear(tree);
        if (tree) {
            lbl_1_bss_160 = NULL;
        }
        fn_1_E7E0(tree);
    }
}

ANIMDATA *fn_1_CFAC(u32 dataNum)
{
    return M777_AnimCacheGet(dataNum);
}

M777_TREE *fn_1_D06C(void)
{
    return M777_AnimCacheCreate();
}

void fn_1_D0EC(void)
{
    M777_TREE *tree = lbl_1_bss_160;
    if (tree) {
        M777_TreeClear(tree);
        if (tree) {
            lbl_1_bss_160 = NULL;
        }
        fn_1_E7E0(tree);
    }
}

void fn_1_D188(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M777_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_D278(u32 dataNum)
{
    return M777_AnimCacheGet(dataNum);
}

void fn_1_D354(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M777_AnimCacheGet(dataNum);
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

M777_TREE *fn_1_D49C(M777_TREE *tree, s16 del)
{
    if (tree) {
        M777_TreeClear(tree);
        if (del > 0) {
            fn_1_E7E0(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M777_TREEPAIR *fn_1_D518(M777_TREE *tree, u32 *key)
{
    M777_TREENODE *found = NULL;
    M777_TREENODE *parent = M777_TREE_END(tree);
    M777_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M777_TREEPAIR pair;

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
        return (M777_TREEPAIR *)&fn_1_DBF8(tree, parent, left, leftmost, &pair)->key;
    }
    return (M777_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_D640(M777_TREENODE **result, M777_TREE *tree, u32 *key)
{
    M777_TREENODE *node = tree->root;
    M777_TREENODE *lower = M777_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M777_TREE_END(tree) || *key < lower->key) {
        *result = M777_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_E390(M777_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_D74C(M777_TREE *tree, M777_TREENODE *node)
{
    if (node->left) {
        fn_1_D74C(tree, node->left);
    }
    if (node->right) {
        fn_1_D74C(tree, node->right);
    }
    fn_1_E3BC(fn_1_DBB4(tree), &node->key);
    fn_1_E394(fn_1_DBAC(tree), node, 1);
}

void *fn_1_DBAC(M777_TREE *tree)
{
    return &tree->root;
}

void *fn_1_DBB4(M777_TREE *tree)
{
    return tree;
}

M777_TREE *fn_1_DBB8(M777_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M777_TREE_END(tree);
    return tree;
}

M777_TREENODE *fn_1_DBF8(M777_TREE *tree, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair)
{
    M777_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M777_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E6E0(sizeof(M777_TREENODE));
    if (node == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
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
    fn_1_DD60(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_DD60(M777_TREENODE *x, M777_TREENODE *root)
{
    M777_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M777_TREE_RED(M777_TREE_PARENT(x))) {
        M777_TREENODE *parent = M777_TREE_PARENT(x);
        M777_TREENODE *grand = M777_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M777_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_E268(x, &root);
                }
                M777_TREE_PARENT(x)->parentColor &= ~1;
                M777_TREE_PARENT(M777_TREE_PARENT(x))->parentColor |= 1;
                fn_1_E1A0(M777_TREE_PARENT(M777_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M777_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_E1A0(x, &root);
                }
                M777_TREE_PARENT(x)->parentColor &= ~1;
                M777_TREE_PARENT(M777_TREE_PARENT(x))->parentColor |= 1;
                fn_1_E268(M777_TREE_PARENT(M777_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_E1A0(M777_TREENODE *x, M777_TREENODE **root)
{
    M777_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M777_TREE_PARENT(x)->left) {
        M777_TREE_PARENT(x)->left = y;
    }
    else {
        M777_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_E268(M777_TREENODE *x, M777_TREENODE **root)
{
    M777_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M777_TREE_PARENT(x)->left) {
        M777_TREE_PARENT(x)->left = y;
    }
    else {
        M777_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M777_TREE *fn_1_E330(M777_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_160 = NULL;
        if (del > 0) {
            fn_1_E7E0(tree);
        }
    }
    return tree;
}

void fn_1_E38C(void *alloc) { }

void fn_1_E390(M777_TREE *tree) { }

void fn_1_E394(void *alloc, M777_TREENODE *node, s32 num)
{
    fn_1_E7E0(node);
}

void fn_1_E3BC(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_290; /* heap size (game.c) */
const s32 lbl_1_rodata_7D0 = 1; /* heap kind */

M777_MEMMAN *lbl_1_bss_168;


static inline void *M777_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_7D0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_E3C0(s32 size)
{
    return M777_HeapAlloc(size);
}

void fn_1_E444(void)
{
    if (lbl_1_bss_168 == NULL) {
        s32 size = lbl_1_rodata_290;
        lbl_1_bss_168 = fn_1_E93C(M777_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M777_DTORLINK *lbl_1_bss_170;

void fn_1_E510(void *obj, void (*dtor)(void *, s32), M777_DTORLINK *link)
{
    link->next = lbl_1_bss_170;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_170 = link;
}

/* __destroy_global_chain */
void fn_1_E538(void)
{
    M777_DTORLINK *link;
    while ((link = lbl_1_bss_170) != NULL) {
        lbl_1_bss_170 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_E598(void *ptmf)
{
    M777_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_E5C8(void *a, void *b)
{
    M777_PTMF *p = a;
    M777_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_E6E0(u32 size)
{
    void *ptr;
    if (lbl_1_bss_168 == NULL) {
        fn_1_E444();
    }
    ptr = fn_1_EB2C(lbl_1_bss_168, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_E760(u32 size)
{
    void *ptr;
    if (lbl_1_bss_168 == NULL) {
        fn_1_E444();
    }
    ptr = fn_1_EB2C(lbl_1_bss_168, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_E7E0(void *ptr)
{
    if (!lbl_1_bss_168) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_E98C(lbl_1_bss_168, ptr);
}

void fn_1_E844(void *ptr)
{
    if (!lbl_1_bss_168) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_E98C(lbl_1_bss_168, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_E8A8(M777_MEMMAN *man, M777_MEMBLOCK *block, s32 size)
{
    M777_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M777_MEMBLOCK *)((u8 *)block + size);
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

M777_MEMMAN *fn_1_E93C(void *buf, s32 size)
{
    M777_MEMMAN *man = buf;
    fn_1_EAB4(man, man + 1, size - sizeof(M777_MEMMAN));
    return man;
}

void fn_1_E98C(M777_MEMMAN *man, void *ptr)
{
    M777_MEMBLOCK *block;
    M777_MEMBLOCK *next;
    M777_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M777_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_EA70(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_EA70(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_EA70(M777_MEMMAN *man, M777_MEMBLOCK *block)
{
    M777_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_EAB4(M777_MEMMAN *man, void *start, s32 size)
{
    M777_MEMBLOCK *first = (M777_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_EB2C(M777_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M777_MEMBLOCK);
    return fn_1_E8A8(man, fn_1_EB94(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M777_MEMBLOCK *fn_1_EB94(M777_MEMMAN *man, u32 size)
{
    M777_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M777_MEMBLOCK *block = *link;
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
void fn_1_EBEC(M777_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_EFD0(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_ECB0(M777_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_EFD0(cam, &right, &up, &back);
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
void fn_1_EF08(M777_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_EF74(M777_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_EFD0(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_EFD0(M777_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_F078(M777_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_F0CC(M777_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_F134(cam, &world);
}

void fn_1_F134(M777_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_F188(M777_CAMERA *cam)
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
void fn_1_F21C(M777_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_F288(M777_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_F340(M777_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_F380(M777_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_F3C0(M777_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M777_CamFitInit(M777_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M777_CamFitKill(M777_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_E7E0(fit->rad.data);
    }
    fn_1_10F2C(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_F3F8(M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets)
{
    M777_CAMFIT fit;
    float dist;
    M777_CamFitInit(&fit);
    fn_1_F7EC(&fit, cam, view, targets);
    dist = fit.dist;
    M777_CamFitKill(&fit);
    return dist;
}

M777_CAMFIT *fn_1_F4C4(M777_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_E7E0(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_10F2C(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_E7E0(fit);
        }
    }
    return fit;
}

M777_VECTOR *fn_1_F590(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_F624(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* As fn_1_F3F8 for one target. */
float fn_1_F6B0(M777_CAMERA *cam, M777_FITVIEW *view, M777_FITTARGET *target)
{
    M777_VECTOR targets;
    M777_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_709C(&targets, 1, &target);
    M777_CamFitInit(&fit);
    fn_1_F7EC(&fit, cam, view, &targets);
    dist = fit.dist;
    M777_CamFitKill(&fit);
    if (targets.data) {
        fn_1_E7E0(targets.data);
    }
    return dist;
}




void fn_1_F7EC(M777_CAMFIT *fit, M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets)
{
    if (fn_1_F87C(fit, cam, targets) > 0) {
        fn_1_FA44(fit, view);
        fn_1_FBE4(fit);
        fn_1_FEBC(fit);
        fn_1_FF90(fit, view);
        fn_1_102A0(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_F87C(M777_CAMFIT *fit, M777_CAMERA *cam, M777_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_10ED0(&fit->pts);
    fit->rad.size = 0;
    fn_1_10CAC(&fit->pts, num);
    fn_1_10584(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M777_FITTARGET *target = ((M777_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_106B8(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_2D58(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_FA44(M777_CAMFIT *fit, M777_FITVIEW *view)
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
void fn_1_FBE4(M777_CAMFIT *fit)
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

void fn_1_FEBC(M777_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_FF90(M777_CAMFIT *fit, M777_FITVIEW *view)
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

void fn_1_102A0(M777_CAMFIT *fit, M777_CAMERA *cam)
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

void fn_1_10368(M777_FITVIEW *view)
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
void fn_1_103FC(M777_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_10474(M777_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M777_VECTOR *fn_1_104CC(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_10F2C(vec, 0);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_1052C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_10F2C(vec, 0);
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}


void fn_1_10584(M777_VECTOR *vec, u32 num)
{
    M777_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_106B8(M777_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_10CAC(M777_VECTOR *vec, u32 num)
{
    M777_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_10ED0(M777_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_10F2C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M777_CamFromQuat(M777_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_10FD0(M777_CAMERA *cam, M777_CAMQUAT *src)
{
    M777_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_11070(M777_CAMERA *cam, M777_CAMQUAT *dst)
{
    Mtx m;
    fn_1_F078(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_110D4(M777_CAMERA *cam, M777_CAMQUAT *a, M777_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M777_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_111E4(M777_CAMERA *cam, M777_CAMERA *a, M777_CAMERA *b, float t)
{
    Mtx m;
    M777_CAMQUAT qa;
    M777_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_F078(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_F078(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M777_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M777_TAGPT) ---- */
M777_TAGPT *lbl_1_bss_178;

M777_TAGPT *fn_1_11354(M777_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_117BC(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M777_TAGPT *fn_1_113CC(M777_TAGPT *pt, M777_TAGPT *src)
{
    fn_1_11540(pt, src);
    fn_1_117BC(pt);
    return pt;
}

M777_TAGPT *fn_1_11410(M777_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_117BC(pt);
    return pt;
}

M777_TAGPT *fn_1_114A4(M777_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_117BC(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_11540(M777_TAGPT *pt, M777_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_115A8(M777_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_115CC(M777_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M777_TAGPT *fn_1_115E8(M777_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_117DC(pt);
        if (del > 0) {
            fn_1_E7E0(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_1163C(M777_VECTOR *out, s32 id)
{
    M777_TAGPT *pt;
    for (pt = lbl_1_bss_178; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M777_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_116FC(M777_VECTOR *out, s32 id)
{
    M777_TAGPT *pt;
    for (pt = lbl_1_bss_178; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M777_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_117BC(M777_TAGPT *pt)
{
    pt->next = lbl_1_bss_178;
    lbl_1_bss_178 = pt;
}

void fn_1_117DC(M777_TAGPT *pt)
{
    M777_TAGPT **link = &lbl_1_bss_178;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_11818(M777_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_11828(M777_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_1183C(M777_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_11850(M777_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_11864(M777_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_500[8] = { NULL, NULL, NULL, NULL, fn_1_11BF0, fn_1_11BE8, fn_1_11910, fn_1_11B88 };

M777_CAMMOTION *fn_1_11878(M777_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1854C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_500;
    cam->listener.vtbl = &lbl_1_data_500[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_119A0(cam, camBit);
    fn_1_1D0F4(&cam->model, 0x40000002);
    return cam;
}

M777_CAMMOTION *fn_1_11910(M777_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_500;
        cam->listener.vtbl = &lbl_1_data_500[2];
        Hu3DMotionKill(cam->motion);
        fn_1_18628(&cam->listener, 0);
        if (cam) {
            fn_1_1D0AC(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(cam);
        }
    }
    return cam;
}

void fn_1_119A0(M777_CAMMOTION *cam, u16 camBit)
{
    fn_1_1D0AC(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1D488(&cam->model, 0);
    fn_1_1E250(&cam->model, 1.0f, 1);
}

void fn_1_11A2C(M777_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_11ADC(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_11A88(M777_CAMMOTION *cam)
{
    if (fn_1_11ADC(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_11ADC(M777_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_11B10(M777_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_1E1B4(&cam->model);
    return fn_1_1E0C8(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_11B88(M777_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_1E3F8(&cam->model)) {
        fn_1_1D0AC(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_11BE8(M777_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_11B88
}
#else
void fn_1_11BE8(M777_LISTENER *listener)
{
    fn_1_11B88((M777_CAMMOTION *)((u8 *)listener - offsetof(M777_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M777_CAMMOTION *fn_1_11BF0(M777_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_11910
}
#else
M777_CAMMOTION *fn_1_11BF0(M777_LISTENER *listener, s16 del)
{
    return fn_1_11910((M777_CAMMOTION *)((u8 *)listener - offsetof(M777_CAMMOTION, listener)), del);
}
#endif

M777_MODEL *fn_1_11BF8(M777_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1D0AC(model, -1);
        if (del > 0) {
            fn_1_E7E0(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_D8C[196] = {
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

M777_CHARMODEL *fn_1_11C50(M777_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1CE34(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M777_VECTOR *fn_1_11CDC(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_12D20(vec, 0);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_11D3C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12D20(vec, 0);
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}


M777_CHARMODEL *fn_1_11D94(M777_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M777_CHARMODEL *fn_1_11DEC(M777_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M777_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_12670(chr->motions.data, (M777_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_12D20(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1D0AC(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(chr);
        }
    }
    return chr;
}

void fn_1_11F00(M777_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1D0AC(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_11F44(M777_CHARMODEL *chr, u32 dataNum)
{
    M777_CharMotAdd(chr, dataNum);
}

void fn_1_11FD4(M777_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M777_CharMotAdd(chr, *p);
    }
}

void fn_1_1208C(M777_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_124DC(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1D12C(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1D0F4(&chr->model, attr & 0x40000007);
    }
}

void fn_1_1215C(M777_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_124DC(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_1224C(M777_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_124DC(chr, dataNum), attr);
}

void fn_1_12288(M777_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_122C4(M777_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_12330(M777_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_12364(M777_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_123A8(M777_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_123E4(M777_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_124DC(chr, dataNum));
}

void fn_1_12438(M777_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_12480(M777_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_124C8(M777_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_124DC(M777_CHARMODEL *chr, u32 dataNum)
{
    M777_CHARMOT *begin = chr->motions.data;
    M777_CHARMOT *end = begin + chr->motions.size;
    M777_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_124C8(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_D8C[dataNum & 0xFFFF]);
        M777_CharMotAdd(chr, dataNum);
        return ((M777_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_12670(M777_CHARMOT *begin, M777_CHARMOT *end, M777_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_126E8(M777_VECTOR *vec, M777_CHARMOT *pos, s32 num, M777_CHARMOT *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(M777_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_12D20(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12DAC(vec);
        if (vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

void fn_1_12DAC(M777_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_12E08(void) { }

void fn_1_12E0C(void) { }

M777_DEBUGCAM *fn_1_12E10(M777_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_F188(&dbg->cam);
    return dbg;
}

void fn_1_12E74(M777_DEBUGCAM *dbg, s32 a, s32 b) { }

M777_CAMERA *fn_1_12E78(M777_CAMERA *dst, M777_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M777_BROADCASTER *lbl_1_bss_180;
void *lbl_1_bss_24;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1138[4] = { NULL, NULL, fn_1_13CAC, NULL };
void *lbl_1_data_1148[4] = { NULL, NULL, fn_1_17268, NULL };


#define M777_SET_END(set) ((M777_TREENODE *)&(set)->root)
#define M777_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M777_TREENODE *M777_TreeMin(M777_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M777_TREENODE *M777_TreeNext(M777_TREENODE *node)
{
    M777_TREENODE *parent;
    if (node->right) {
        return M777_TreeMin(node->right);
    }
    while (node != (parent = M777_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M777_TreeLink(u32 *size, M777_TREENODE **rootp, M777_TREENODE **leftmostp, M777_TREENODE *parent, u8 left,
    u8 leftmost, M777_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M777_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_DD60(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M777_BroadcasterInit(M777_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M777_VECTOR empty;
    fn_1_14FF4(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_17F64(&bc->queue, &qcomp, &empty);
    fn_1_174E0(&empty, 0);
    lbl_1_bss_180 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M777_BROADCASTER *fn_1_12ED8(M777_BROADCASTER *bc)
{
    M777_BroadcasterInit(bc);
    return bc;
}

M777_EVQUEUE *fn_1_12F90(M777_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_174E0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_E7E0(queue);
        }
    }
    return queue;
}

M777_EVQUEUE *fn_1_12FF8(M777_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_174E0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_E7E0(queue);
        }
    }
    return queue;
}

M777_VECTOR *fn_1_13058(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_174E0(vec, 0);
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_TREE *fn_1_130B0(M777_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_146C0(map, (M777_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

static inline void M777_BroadcasterKill(M777_BROADCASTER *bc)
{
    lbl_1_bss_180 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_174E0(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_146C0(&bc->channels, (M777_CHNODE *)bc->channels.root);
    }
}

M777_BROADCASTER *fn_1_13134(M777_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M777_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_E7E0(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_13200(M777_TREE *map, s32 ch, void *value)
{
    M777_INSRESULT result;
    M777_CHNODE *it;
    fn_1_144FC(&it, map, &ch);
    if (it == (M777_CHNODE *)M777_TREE_END(map)) {
        M777_SET set;
        M777_CHPAIR pair;
        M777_CHPAIR copy;
        M777_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_156D4(&set, &comp, &alloc);
        fn_1_17130(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_155D0(&copy.set, &pair.set);
        fn_1_14EA0(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_15034(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_15034(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_15034(&set, set.root);
        }
    }
    fn_1_15494(&result, &it->set, &value);
}

M777_CHPAIR *fn_1_133AC(M777_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_15034(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_E7E0(pair);
        }
    }
    return pair;
}

M777_CHPAIR *fn_1_13440(M777_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_15034(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_E7E0(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_134D4(M777_TREE *map, void *value)
{
    M777_TREENODE *it = map->leftmost;
    M777_TREENODE *end = M777_TREE_END(map);
    while (it != end) {
        fn_1_14460(&((M777_CHNODE *)it)->set, &value);
        fn_1_14608(&it);
    }
}

void *fn_1_13564(void *owner)
{
    M777_BROADCASTER *bc;
    lbl_1_bss_24 = owner;
    bc = fn_1_E6E0(sizeof(M777_BROADCASTER));
    if (bc) {
        M777_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_13638(void *owner, s16 del)
{
    if (owner) {
        M777_BROADCASTER *bc = lbl_1_bss_180;
        if (bc) {
            M777_BroadcasterKill(bc);
            fn_1_E7E0(bc);
        }
        if (owner) {
            lbl_1_bss_24 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1373C(void)
{
    M777_BROADCASTER *bc = lbl_1_bss_180;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_172C0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M777_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1380C(bc, (M777_EVMSG *)event);
            fn_1_17E4C(&bc->queue);
        }
    }
}

static inline void M777_Dispatch(M777_BROADCASTER *bc, M777_EVMSG *msg)
{
    M777_CHNODE *it;
    fn_1_144FC(&it, &bc->channels, &msg->ch);
    if (it != (M777_CHNODE *)M777_TREE_END(&bc->channels) && it->set.size) {
        M777_EVFUNC func;
        M777_TREENODE *node;
        M777_TREENODE *end = M777_SET_END(&it->set);
        func.func = fn_1_139D4;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_14608(&node)) {
            func.func((M777_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1380C(M777_BROADCASTER *bc, M777_EVMSG *msg)
{
    M777_Dispatch(bc, msg);
}

u8 fn_1_139D4(M777_EVRECV *recv, M777_EVMSG *msg)
{
    ((void (*)(M777_EVRECV *, M777_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M777_Send(M777_EVMSG *msg, float delay)
{
    M777_BROADCASTER *bc = lbl_1_bss_180;
    if (bc) {
        if (delay > 0.0f) {
            M777_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_17ED0(&bc->queue, &event);
        }
        else {
            M777_Dispatch(bc, msg);
        }
    }
}

void fn_1_13A14(M777_EVMSG *msg, float delay)
{
    M777_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M777_EVRECV *fn_1_13C90(M777_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1148;
    recv->vtbl = lbl_1_data_1138;
    return recv;
}

M777_EVRECV *fn_1_13CAC(M777_EVRECV *recv, s16 del)
{
    if (recv) {
        M777_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1138;
        bc = lbl_1_bss_180;
        if (bc) {
            fn_1_134D4(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1148;
        }
        if (del > 0) {
            fn_1_E7E0(recv);
        }
    }
    return recv;
}

void fn_1_13D98(M777_EVRECV *recv, s32 ch)
{
    fn_1_13200(&lbl_1_bss_180->channels, ch, recv);
}

void fn_1_13DEC(s32 ch, s32 p1, s32 p2, float delay)
{
    M777_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M777_Send(&msg, delay);
}

void fn_1_140B0(s32 ch, s32 p1, float delay)
{
    M777_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M777_Send(&msg, delay);
}

M777_TREE *fn_1_14368(M777_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_146C0(map, (M777_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

M777_SET *fn_1_143E4(M777_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_15034(set, set->root);
        }
        if (del > 0) {
            fn_1_E7E0(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_14460(M777_SET *set, void **value)
{
    M777_TREENODE *it;
    fn_1_15714(&it, set, value);
    if (it == M777_SET_END(set)) {
        return 0;
    }
    fn_1_16214(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_144FC(M777_CHNODE **result, M777_TREE *map, s32 *ch)
{
    M777_CHNODE *node = (M777_CHNODE *)map->root;
    M777_CHNODE *lower = (M777_CHNODE *)M777_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M777_CHNODE *)M777_TREE_END(map) || *ch < lower->ch) {
        *result = (M777_CHNODE *)M777_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_14608(M777_TREENODE **it)
{
    *it = M777_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_146C0(M777_TREE *map, M777_CHNODE *node)
{
    if (node->left) {
        fn_1_146C0(map, node->left);
    }
    if (node->right) {
        fn_1_146C0(map, node->right);
    }
    fn_1_133AC((M777_CHPAIR *)&node->ch, -1);
    fn_1_E7E0(node);
}

void *fn_1_14E88(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_14E90(void *tree)
{
    return tree;
}

void *fn_1_14E94(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_14E9C(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_14EA0(M777_INSRESULT *result, M777_TREE *map, void *pair)
{
    M777_CHPAIR *value = pair;
    M777_CHNODE *found = NULL;
    M777_CHNODE *parent = (M777_CHNODE *)M777_TREE_END(map);
    M777_CHNODE *node = (M777_CHNODE *)map->root;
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
        result->node = fn_1_157FC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_14FF4(M777_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M777_TREE_END(map);
    return map;
}

void fn_1_15034(M777_SET *set, M777_TREENODE *node)
{
    if (node->left) {
        fn_1_15034(set, node->left);
    }
    if (node->right) {
        fn_1_15034(set, node->right);
    }
    fn_1_E7E0(node);
}

/* set::insert(value) */
void fn_1_15494(M777_INSRESULT *result, M777_SET *set, void **value)
{
    M777_TREENODE *found = NULL;
    M777_TREENODE *parent = M777_SET_END(set);
    M777_TREENODE *node = set->root;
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
        result->node = fn_1_1593C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M777_SET *fn_1_155D0(M777_SET *dst, M777_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_15A88(dst, src->root);
        M777_SET_PARENT(dst->root, M777_SET_END(dst));
        dst->leftmost = M777_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M777_SET_END(dst);
    }
    return dst;
}

void *fn_1_156D4(M777_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M777_SET_END(set);
    return set;
}

/* set::find */
void fn_1_15714(M777_TREENODE **result, M777_SET *set, void **value)
{
    M777_TREENODE *node = set->root;
    M777_TREENODE *lower = M777_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M777_SET_END(set) || (u32)*value < lower->key) {
        *result = M777_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M777_CHNODE *fn_1_157FC(M777_TREE *map, M777_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M777_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M777_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E6E0(sizeof(M777_CHNODE));
    if (node == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1736C(&map->root, (M777_CHPAIR *)&node->ch, pair);
    M777_TreeLink(&map->size, &map->root, &map->leftmost, (M777_TREENODE *)parent, left, leftmost, (M777_TREENODE *)node);
    return node;
}

M777_TREENODE *fn_1_1593C(M777_SET *set, M777_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M777_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M777_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E6E0(sizeof(M777_TREENODE));
    if (node == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M777_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M777_TREENODE *fn_1_15A88(M777_SET *set, M777_TREENODE *src)
{
    M777_TREENODE *node = fn_1_E6E0(sizeof(M777_TREENODE));
    if (node == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_15A88(set, src->left);
        M777_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_15A88(set, src->right);
        M777_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_16178(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_161A4(M777_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_161D0(M777_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_16200(u32 *parentColor, M777_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_16214(M777_SET *set, M777_TREENODE **it)
{
    M777_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M777_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_16350(node, set->root);
    fn_1_E7E0(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_16350(M777_TREENODE *z, M777_TREENODE *root)
{
    M777_TREENODE *y = z;
    M777_TREENODE *x;
    M777_TREENODE *xParent;
    M777_TREENODE *w;
    M777_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M777_TreeMin(y->right);
        x = y->right;
    }
    zParent = M777_TREE_PARENT(z);
    if (y != z) {
        M777_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M777_TREE_PARENT(y);
            if (x) {
                M777_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M777_SET_PARENT(z->right, y);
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
            M777_SET_PARENT(x, xParent);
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
    if (M777_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M777_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M777_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_E268(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M777_TREE_RED(w->left)) && (w->right == NULL || !M777_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M777_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M777_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_E1A0(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_E268(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M777_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_E1A0(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M777_TREE_RED(w->right)) && (w->left == NULL || !M777_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M777_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M777_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_E268(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_E1A0(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_17130(void *pair, s32 ch, M777_SET *set)
{
    M777_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_155D0(&p->set, set);
    return p;
}

M777_SET *fn_1_17188(M777_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_15034(set, set->root);
        }
        if (del > 0) {
            fn_1_E7E0(set);
        }
    }
    return set;
}

void *fn_1_1720C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_E7E0(owner);
        }
    }
    return owner;
}

M777_EVRECV *fn_1_17268(M777_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1148;
        if (del > 0) {
            fn_1_E7E0(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_172C0(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_172D8(void *alloc) { }
void fn_1_172DC(void *alloc) { }
void fn_1_172E0(void *alloc) { }
void fn_1_172E4(void *alloc) { }
void fn_1_172E8(void *alloc) { }

void fn_1_172EC(void *alloc, void *ptr)
{
    fn_1_E7E0(ptr);
}

void fn_1_17314(void *alloc) { }

void fn_1_17318(void *alloc, void *ptr)
{
    fn_1_E7E0(ptr);
}

void fn_1_17340(void *alloc, void *pair)
{
    fn_1_133AC(pair, -1);
}


void fn_1_1736C(void *alloc, M777_CHPAIR *dst, M777_CHPAIR *src)
{
    if (dst) {
        fn_1_173C0(dst, src);
    }
}


void *fn_1_173C0(M777_CHPAIR *dst, M777_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1740C(&dst->set, &src->set);
    return dst;
}

M777_SET *fn_1_1740C(M777_SET *dst, M777_SET *src)
{
    fn_1_155D0(dst, src);
    return dst;
}

void fn_1_17448(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1747C(void *alloc, u32 num)
{
    void *ptr = fn_1_E6E0(num * sizeof(M777_TREENODE));
    if (ptr == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_174E0(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1756C(vec);
        if (vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

void fn_1_1756C(M777_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_175C8(M777_VECTOR *vec, M777_EVENT *first, M777_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M777_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M777_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_E6E0(num * sizeof(M777_EVENT));
        if (data == NULL) {
            fprintf(M777_STDERR, "Memory allocation failure");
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

void fn_1_17748(M777_VECTOR *vec, M777_EVENT *pos, s32 num, M777_EVENT *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(M777_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_17E4C(M777_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M777_EVENT *data = queue->events.data;
    fn_1_18170(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_17ED0(M777_EVQUEUE *queue, M777_EVENT *event)
{
    u8 comp;
    M777_EVENT *data;
    fn_1_17748(&queue->events, (M777_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_18048(data, data + queue->events.size, &comp);
}

M777_EVQUEUE *fn_1_17F64(M777_EVQUEUE *queue, u8 *comp, M777_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M777_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_175C8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_18294(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_18048(M777_EVENT *first, M777_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M777_EVENT value;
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
void fn_1_18170(M777_EVENT *first, M777_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M777_EVENT value;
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
        fn_1_1841C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_18294(M777_EVENT *first, M777_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M777_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1841C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1841C(M777_EVENT *first, s32 len, s32 hole, M777_EVENT *value, u8 *comp)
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

M777_GOBJMAN *lbl_1_bss_7C;


void *lbl_1_data_11C8[4] = { NULL, NULL, fn_1_18628, NULL };
void *lbl_1_data_1240[4] = { NULL, NULL, fn_1_1AB34, NULL };

void *fn_1_18508(void *a, void *b)
{
    return b;
}

void fn_1_18510(char *msg)
{
    fprintf(M777_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M777_LISTENER *fn_1_1854C(M777_LISTENER *obj, s32 eventId)
{
    fn_1_1ADA8(&obj->node);
    obj->vtbl = lbl_1_data_11C8;
    obj->eventId = eventId;
    fn_1_189D0(lbl_1_bss_7C, obj);
    return obj;
}

M777_LISTENER *fn_1_185D0(M777_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1ADB4(&obj->node, 0);
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

M777_LISTENER *fn_1_18628(M777_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_11C8;
        if (obj) {
            fn_1_1ADB4(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

M777_GOBJMAN *fn_1_18694(M777_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_7C = man;
    fn_1_19E88(&man->lists, &comp[4], &comp[5]);
    fn_1_1A488(&man->pre, &comp[2], &comp[3]);
    fn_1_1A488(&man->post, &comp[0], &comp[1]);
    return man;
}

M777_TREE *fn_1_18720(M777_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_19EC8(map, map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M777_GOBJMAN *fn_1_187A4(M777_GOBJMAN *man, s16 del)
{
    if (man) {
        M777_TREENODE *it = man->lists.leftmost;
        M777_TREENODE *end = M777_TREE_END(&man->lists);
        while (it != end) {
            M777_LINKNODE *head = it->value;
            M777_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M777_LISTENER *obj = (M777_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M777_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1ADB4(head2, 0);
                fn_1_E7E0(head2);
            }
            fn_1_14608(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_19EC8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_19EC8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_198C8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_7C = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_189D0(M777_GOBJMAN *man, M777_LISTENER *obj)
{
    M777_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_19444(&it, &man->lists, &id);
    if (it == M777_TREE_END(&man->lists)) {
        M777_LINKNODE *head = fn_1_E6E0(sizeof(M777_LINKNODE));
        M777_TREEPAIR pair;
        M777_INSRESULT result;
        if (head) {
            fn_1_1ADA8(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_19D34(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1AE6C(&obj->node, it->value);
}

void fn_1_18AB8(M777_LINKNODE *node)
{
    M777_LISTENER *obj = (M777_LISTENER *)node;
    ((void (*)(M777_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_18AEC(M777_GOBJMAN *man, M777_TREEPAIR *pair)
{
    s32 id = pair->key;
    M777_TREENODE *it;
    if (fn_1_190A4(id)) {
        fn_1_197BC(&it, &man->pre, &id);
        if (it != M777_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_19550(&man->pre, &id)->value)();
        }
        fn_1_1A930(pair->value, fn_1_18AB8);
        fn_1_197BC(&it, &man->post, &id);
        if (it != M777_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_19550(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_18C58(void)
{
    M777_GOBJMAN *man = lbl_1_bss_7C;
    M777_TREENODE *it = man->lists.leftmost;
    M777_TREENODE *end = M777_TREE_END(&man->lists);
    while (it != end) {
        fn_1_18AEC(man, (M777_TREEPAIR *)&it->key);
        fn_1_14608(&it);
    }
}

static inline void M777_HookSet(M777_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_19678(map, &id);
    }
    else {
        M777_TREENODE *it;
        fn_1_197BC(&it, map, &id);
        if (it == M777_TREE_END(map)) {
            M777_TREEPAIR pair;
            M777_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1A334(&result, map, &pair);
        }
        else {
            fn_1_19550(map, &id)->value = func;
        }
    }
}

void fn_1_18E08(s32 id, void (*func)(void))
{
    M777_HookSet(&lbl_1_bss_7C->pre, id, func);
}

void fn_1_18F10(s32 id, void (*func)(void))
{
    M777_HookSet(&lbl_1_bss_7C->post, id, func);
}

static inline M777_LINKNODE *M777_ListGet(s32 id)
{
    M777_GOBJMAN *man = lbl_1_bss_7C;
    M777_TREENODE *it;
    fn_1_19444(&it, &man->lists, &id);
    if (it == M777_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M777_LINKNODE *fn_1_19018(s32 id)
{
    return M777_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_190A4(s32 id)
{
    M777_LINKNODE *head = M777_ListGet(id);
    M777_LINKNODE *node;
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
void fn_1_19198(s32 id, M777_VECTOR *out)
{
    M777_LINKNODE *head;
    M777_LINKNODE *node;
    out->size = 0;
    head = M777_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M777_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M777_TREE *fn_1_192C8(M777_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_19EC8(map, map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

M777_TREE *fn_1_19344(M777_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_198C8(map, map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

M777_TREE *fn_1_193C8(M777_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_198C8(map, map->root);
        }
        if (del > 0) {
            fn_1_E7E0(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M777_MapFindS32(M777_TREENODE **result, M777_TREE *map, s32 *key)
{
    M777_TREENODE *node = map->root;
    M777_TREENODE *lower = M777_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M777_TREE_END(map) || *key < (s32)lower->key) {
        *result = M777_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M777_TREENODE *M777_MapInsertPosS32(M777_TREE *map, s32 key, M777_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M777_TREENODE *found = NULL;
    M777_TREENODE *parent = M777_TREE_END(map);
    M777_TREENODE *node = map->root;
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

void fn_1_19444(M777_TREENODE **result, M777_TREE *map, s32 *key)
{
    M777_MapFindS32(result, map, key);
}

/* operator[] */
M777_TREEPAIR *fn_1_19550(M777_TREE *map, s32 *key)
{
    M777_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M777_TREENODE *found = M777_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M777_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M777_TREEPAIR *)&fn_1_1A630(map, parent, left, leftmost, &pair)->key;
    }
    return (M777_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_19678(M777_TREE *map, s32 *key)
{
    M777_TREENODE *it;
    M777_MapFindS32(&it, map, key);
    if (it == M777_TREE_END(map)) {
        return 0;
    }
    fn_1_1A798(map, &it);
    return 1;
}

void fn_1_197BC(M777_TREENODE **result, M777_TREE *map, s32 *key)
{
    M777_MapFindS32(result, map, key);
}


void fn_1_198C8(M777_TREE *map, M777_TREENODE *node)
{
    if (node->left) {
        fn_1_198C8(map, node->left);
    }
    if (node->right) {
        fn_1_198C8(map, node->right);
    }
    fn_1_E7E0(node);
}

void *fn_1_19D28(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_19D30(void *tree)
{
    return tree;
}

void fn_1_19D34(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair)
{
    M777_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M777_TREENODE *found = M777_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1A4C8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_19E88(M777_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M777_TREE_END(map);
}

void fn_1_19EC8(M777_TREE *map, M777_TREENODE *node)
{
    if (node->left) {
        fn_1_19EC8(map, node->left);
    }
    if (node->right) {
        fn_1_19EC8(map, node->right);
    }
    fn_1_E7E0(node);
}

void *fn_1_1A328(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1A330(void *tree)
{
    return tree;
}

void fn_1_1A334(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair)
{
    M777_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M777_TREENODE *found = M777_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1A630(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1A488(M777_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M777_TREE_END(map);
}

static inline M777_TREENODE *M777_MapNodeNew(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair)
{
    M777_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M777_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E6E0(sizeof(M777_TREENODE));
    if (node == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M777_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M777_TREENODE *fn_1_1A4C8(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair)
{
    return M777_MapNodeNew(map, parent, left, leftmost, pair);
}

M777_TREENODE *fn_1_1A630(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair)
{
    return M777_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1A798(M777_TREE *map, M777_TREENODE **it)
{
    M777_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M777_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_16350(node, map->root);
    fn_1_E7E0(node);
    map->size--;
}

void *fn_1_1A8D4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_7C = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1A930(M777_LINKNODE *list, void (*func)(M777_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M777_LINKNODE tmp;
        fn_1_1ADA8(&tmp);
        fn_1_1AE9C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M777_LINKNODE *node = tmp.next;
            fn_1_1AE18(node);
            fn_1_1AE6C(node, list);
            func(node);
        }
        fn_1_1ADB4(&tmp, 0);
    }
}

M777_LINKNODE *fn_1_1AA20(M777_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1ADB4(node, 0);
        if (del > 0) {
            fn_1_E7E0(node);
        }
    }
    return node;
}

void fn_1_1AA78(void *alloc) { }
void fn_1_1AA7C(void *alloc) { }
void fn_1_1AA80(void *alloc) { }
void fn_1_1AA84(void *alloc) { }

void fn_1_1AA88(void *alloc, void *ptr)
{
    fn_1_E7E0(ptr);
}

void fn_1_1AAB0(void *alloc) { }

void fn_1_1AAB4(void *alloc, void *ptr)
{
    fn_1_E7E0(ptr);
}

void fn_1_1AADC(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M777_HOOKOBJ *fn_1_1AAE0(M777_HOOKOBJ *obj)
{
    fn_1_1CD2C(&obj->model, fn_1_1ABA8);
    obj->vtbl = lbl_1_data_1240;
    fn_1_1D634(&obj->model, obj);
    return obj;
}

M777_HOOKOBJ *fn_1_1AB34(M777_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1240;
        if (obj && obj) {
            fn_1_1D0AC(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

void fn_1_1ABA8(HU3D_MODEL *model, Mtx *mtx)
{
    M777_HOOKOBJ *obj = model->hookData;
    ((void (*)(M777_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

/* ---- texture helpers ---- */
void fn_1_1ABEC(GXTexObj *obj, void *image, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode wrapS, GXTexWrapMode wrapT, s32 mips, s32 aniso)
{
    GXBool mipmap = mips > 1;
    float maxLod;

    GXInitTexObj(obj, image, w, h, fmt, wrapS, wrapT, mipmap);
    if (mipmap) {
        maxLod = mips - 1;
        GXInitTexObjLOD(obj, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, maxLod, 0.0f, GX_FALSE, aniso != 0 ? GX_TRUE : GX_FALSE, aniso);
    } else {
        GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}

void fn_1_1AD4C(GXTexObj *obj, GXTexMapID map)
{
    GXLoadTexObj(obj, map);
}

GXTexFmt fn_1_1AD7C(GXTexObj *obj)
{
    return GXGetTexObjFmt(obj);
}

void fn_1_1ADA4(void) { }

void fn_1_1ADA8(M777_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M777_LINKNODE *fn_1_1ADB4(M777_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_E7E0(node);
        }
    }
    return node;
}

void fn_1_1AE18(M777_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1AE3C(M777_LINKNODE *node, M777_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1AE6C(M777_LINKNODE *node, M777_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1AE9C(M777_LINKNODE *src, M777_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M777_LINKNODE *first = src->next;
        M777_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1AF24(M777_LINKNODE *list, u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M777_LINKNODE *node;
        M777_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1AFDC(comp, list->next);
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
M777_LINKNODE *fn_1_1AFDC(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *list)
{
    M777_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1B684(&list);
    list = fn_1_1AFDC(comp, list);
    second = fn_1_1AFDC(comp, second);
    return fn_1_1B6D8(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M777_LINKNODE *fn_1_1B684(M777_LINKNODE **list)
{
    M777_LINKNODE *fast = *list;
    M777_LINKNODE *second;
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

M777_LINKNODE *fn_1_1B6D8(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *a, M777_LINKNODE *b)
{
    M777_LINKNODE head;
    M777_LINKNODE *tail = &head;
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

M777_MGCORE *lbl_1_bss_80;
u8 lbl_1_bss_194;
u8 lbl_1_bss_195;
s32 lbl_1_bss_18C;

void *lbl_1_data_1250[6] = { NULL, NULL, fn_1_1B808, NULL, fn_1_1C2BC, NULL };


#define M777_GW_MGNO (GwSystem.mgNo)

M777_MGCORE *fn_1_1B784(M777_MGCORE *core)
{
    s32 i;
    lbl_1_bss_80 = core;
    core->vtbl = lbl_1_data_1250;
    core->timer = 0;
    core->retVal = 1;
    fn_1_247A0();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M777_MGCORE *fn_1_1B808(M777_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1250;
        if (MgDataTbl[M777_GW_MGNO].type != 3) {
            M777_MGCORE *cur = lbl_1_bss_80;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_80 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(core);
        }
    }
    return core;
}

void fn_1_1B910(M777_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M777_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1BA10);
}

void fn_1_1B994(M777_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M777_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1BA10);
}

/* Leave the music playing on exit. */
void fn_1_1B9FC(void)
{
    lbl_1_bss_195 = 1;
}

void fn_1_1BA10(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1C0CC();
        if (!lbl_1_bss_195) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1BB20;
    }
    else {
        fn_1_1BAB4(lbl_1_bss_80);
    }
}

static inline u8 M777_CoreUpdate(M777_MGCORE *core)
{
    u8 done;
    ((void (*)(M777_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1BAB4(M777_MGCORE *core)
{
    return M777_CoreUpdate(core);
}

void fn_1_1BB20(OMOBJ *obj)
{
    M777_MGCORE *core = lbl_1_bss_80;
    if (WipeCheckEnd()) {
        M777_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M777_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M777_MGCORE *, s16))core->vtbl[2])(core, 1);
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
void fn_1_1BC1C(s32 player)
{
    s32 *players = lbl_1_bss_80->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1BC90(s32 player)
{
    s32 *players = lbl_1_bss_80->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1BD04(void)
{
    M777_MGCORE *core = lbl_1_bss_80;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1BD64(void)
{
    M777_MGCORE *core = lbl_1_bss_80;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1BDC4(void)
{
    M777_MGCORE *core = lbl_1_bss_80;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1BE40(void)
{
    M777_MGCORE *core = lbl_1_bss_80;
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

void fn_1_1C020(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M777_MGCORE *core = lbl_1_bss_80;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1C0A0(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1C0CC(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1C0F8(void)
{
    lbl_1_bss_194 = 1;
    omSysExitReq = 1;
}

void fn_1_1C11C(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1C120(M777_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_24974(thread, 0);
    }
}

void fn_1_1C180(M777_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_24974(thread, 0);
    }
}

void *fn_1_1C1E0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_80 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_188;
s32 lbl_1_bss_190;

void fn_1_1C23C(void)
{
    lbl_1_bss_188 = fn_1_380(2);
    lbl_1_bss_18C = fn_1_2CC(3.5);
    lbl_1_bss_190 = fn_1_2CC(3.5);
}

void fn_1_1C2BC(M777_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */
u8 lbl_1_bss_198;
u8 lbl_1_bss_199;
u8 lbl_1_bss_19A;
u8 lbl_1_bss_19B;

/* ANIM_BMP_* format to GXTexFmt, -1 for the palette formats. */
s32 fn_1_1C2C0(u8 dataFmt)
{
    switch (dataFmt & ANIM_BMP_FMTMASK) {
        case ANIM_BMP_RGBA8:
            return GX_TF_RGBA8;
        case ANIM_BMP_RGB565:
        case ANIM_BMP_RGB5A3:
            return GX_TF_RGB5A3;
        case ANIM_BMP_IA8:
            return GX_TF_IA8;
        case ANIM_BMP_IA4:
            return GX_TF_IA4;
        case ANIM_BMP_I8:
            return GX_TF_I8;
        case ANIM_BMP_I4:
            return GX_TF_I4;
        case ANIM_BMP_A8:
            return GX_CTF_A8;
        case ANIM_BMP_CMPR:
            return GX_TF_CMPR;
        default:
            return -1;
    }
}

/* Copies every bitmap of anim into buf as the levels of one mipmapped texture. */
void fn_1_1C330(GXTexObj *obj, ANIMDATA *anim, M777_VECTOR *buf, s32 aniso)
{
    ANIMBMP *bmp = anim->bmp;
    s32 fmt = fn_1_1C2C0(bmp->dataFmt);
    u16 w = bmp->sizeX;
    u16 h = bmp->sizeY;
    s16 levels = anim->bmpNum;
    s32 i;

    fn_1_1CA1C(buf, GXGetTexBufferSize(w, h, fmt, GX_TRUE, levels));
    buf->size = 0;
    for (i = 0; i < levels; i++, bmp++) {
        u8 *first = bmp->data;
        u8 *last = (u8 *)bmp->data + bmp->dataSize;
        u8 tag = lbl_1_bss_198;
        fn_1_1C5AC(buf, (u8 *)buf->data + buf->size, &first, &last, &tag);
    }
    DCFlushRangeNoSync(buf->data, buf->size);
    fn_1_1ABEC(obj, buf->data, w, h, fmt, GX_REPEAT, GX_REPEAT, levels, aniso);
}

/* vector<u8>::insert(pos, first, last) */
void fn_1_1C5AC(M777_VECTOR *vec, u8 *pos, u8 **first, u8 **last, u8 *tag)
{
    u32 num = *last - *first;
    u32 max;
    u8 *src;
    u8 *dst;

    if (num == 0) {
        return;
    }
    max = (u32)-1;
    if (num > max || vec->size > max - num) {
        fprintf(M777_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    if (vec->size + num <= vec->cap) {
        u8 *end = (u8 *)vec->data + vec->size;
        if (end - pos) {
            memmove(end + num - (end - pos), pos, end - pos);
        }
        for (dst = pos, src = *first; src != *last; src++, dst++) {
            *dst = *src;
        }
        vec->size += num;
    } else {
        u32 off = pos - (u8 *)vec->data;
        u8 *old = vec->data;
        u32 size = vec->size + num;
        u32 cap = vec->cap ? vec->cap : 1;
        u8 *data;

        while (size > cap) {
            if (cap < max / 2) {
                cap *= 2;
            } else {
                cap = max;
            }
        }
        data = fn_1_E6E0(cap);
        if (data == NULL) {
            fprintf(M777_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, off);
            memcpy((u8 *)vec->data + off + num, old + off, vec->size - off);
            fn_1_E7E0(old);
        }
        for (dst = (u8 *)vec->data + off, src = *first; src != *last; src++, dst++) {
            *dst = *src;
        }
        vec->size = size;
        vec->cap = cap;
    }
}

/* vector<u8>::reserve(num) */
void fn_1_1CA1C(M777_VECTOR *vec, u32 num)
{
    u8 *old;
    u8 *data;

    if (num <= vec->cap) {
        return;
    }
    if (num > (u32)-1) {
        fprintf(M777_STDERR, "vector::reserve length error\n");
        fn_800F6464();
    }
    old = vec->data;
    data = fn_1_E6E0(num);
    if (data == NULL) {
        fprintf(M777_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    if (old) {
        memcpy(vec->data, old, vec->size);
        fn_1_E7E0(old);
    }
    vec->cap = num;
}

u8 lbl_1_bss_1A0;
u8 lbl_1_bss_1A1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M777_ModelAttrInit(M777_MODEL *model)
{
    if (lbl_1_bss_1A0) {
        fn_1_1D0F4(model, 0x4000);
    }
    if (lbl_1_bss_1A1) {
        fn_1_1D0F4(model, 0x40000040);
        fn_1_1D0F4(model, 0x40000001);
    }
}

void fn_1_1CB30(M777_MODEL *model)
{
    M777_ModelAttrInit(model);
}

M777_MODEL *fn_1_1CBAC(M777_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M777_ModelAttrInit(model);
    return model;
}


M777_MODEL *fn_1_1CC48(M777_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1CC8C(model, dataNum);
    return model;
}

void fn_1_1CC8C(M777_MODEL *model, u32 dataNum)
{
    fn_1_1D0AC(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M777_ModelAttrInit(model);
}

M777_MODEL *fn_1_1CD2C(M777_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M777_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1CDC8(s32 type)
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

M777_MODEL *fn_1_1CE34(M777_MODEL *model, s32 charNo, s32 type)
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
    M777_ModelAttrInit(model);
    return model;
}

M777_MODEL *fn_1_1CF48(M777_MODEL *model, M777_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M777_ModelAttrInit(model);
    return model;
}

M777_MODEL *fn_1_1CFF8(M777_MODEL *model, M777_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M777_ModelAttrInit(model);
    return model;
}

void fn_1_1D0AC(M777_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1D0F4(M777_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1D12C(M777_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1D164(M777_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1D198(M777_MODEL *model, M777_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1D214(M777_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1D25C(M777_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1D2A4(M777_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1D2EC(M777_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1D334(M777_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1D384(M777_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1D3C0(M777_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1D408(M777_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1D450(M777_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1D488(M777_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1D4C0(M777_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1D4F8(M777_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1D544(M777_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1D5AC(M777_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1D5F0(M777_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1D634(M777_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1D654(M777_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1D674(M777_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1D6DC(M777_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1D720(M777_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M777_ModelObjNames(M777_MODEL *model, M777_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_2D58(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1D76C(M777_MODEL *model, M777_VECTOR *out)
{
    M777_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1D818(M777_MODEL *model, M777_VECTOR *out, char *exclude)
{
    M777_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_709C(&names, 1, &exclude);
    fn_1_1D9D0(model, out, &names);
    if (names.data) {
        fn_1_E7E0(names.data);
    }
}

M777_VECTOR *fn_1_1D8B0(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_1D944(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1D9D0(M777_MODEL *model, M777_VECTOR *out, M777_VECTOR *exclude)
{
    u32 i;
    M777_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2CC8(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1DB4C(M777_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M777_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_1DB7C(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1DBE0(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1DC44(M777_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_1DC74(M777_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1DCA4(M777_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1DCDC(M777_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1DD0C(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1DD70(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1DDD0(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1DE30(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M777_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_1DEC4(M777_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M777_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_1DF58(M777_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_1DFA8(M777_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_1DFE0(M777_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_1E018(M777_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_1E050(M777_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_1E0C8(M777_MODEL *model)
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

float fn_1_1E14C(M777_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_1E180(M777_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_1E1B4(M777_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_1E1E8(M777_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_1E21C(M777_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_1E250(M777_MODEL *model, float speed, u8 perSecond)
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

void fn_1_1E358(M777_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_1E3F8(M777_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_1E460(M777_MODEL *model)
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

u8 fn_1_1E588(M777_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_1E5CC(M777_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_1E5FC(M777_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_1E62C(M777_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_1E66C(M777_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_1E6AC(M777_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_1E6DC(M777_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_1E730(void)
{
    lbl_1_bss_1A0 = 1;
}

void fn_1_1E744(void)
{
    lbl_1_bss_1A1 = 1;
}


/* ---- a model with its own loaded motions (M777_MOTMODEL) ---- */
M777_MOTMODEL *fn_1_1E758(M777_MOTMODEL *mm, u32 dataNum)
{
    fn_1_1CC48(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M777_VECTOR *fn_1_1E7C4(M777_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_1F66C(vec, 0);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_1E824(M777_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1F66C(vec, 0);
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_MOTMODEL *fn_1_1E87C(M777_MOTMODEL *mm, M777_MODEL *src)
{
    fn_1_1CFF8(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M777_MOTMODEL *fn_1_1E8E8(M777_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_1F66C(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_1D0AC(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(mm);
        }
    }
    return mm;
}

/* Loads a joint motion for the model and remembers it. */
void fn_1_1E974(M777_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M777_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_1F034(&mm->mots, (M777_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

void fn_1_1EA10(M777_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M777_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_1F034(&mm->mots, (M777_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* Plays the motion (loading it first if needed) unless it is already playing. */
void fn_1_1EAD4(M777_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_1EEB8(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_1D12C(&mm->model, reset);
        fn_1_1D0F4(&mm->model, set);
    }
}

/* Blends into the motion unless it is already playing or being blended to. */
void fn_1_1EBC8(M777_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_1EEB8(mm, dataNum);
    if (motId != target) {
        fn_1_1D0F4(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

void fn_1_1ECDC(M777_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_1EEB8(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

void fn_1_1ED54(M777_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_1EEB8(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_1D12C(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_1D0F4(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_1E018(&mm->model, fn_1_1E21C(&mm->model));
    }
}

void fn_1_1EE24(M777_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1EEB8(mm, dataNum), attr);
}

u8 fn_1_1EE60(M777_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* find_if predicate: the entry for this data number. */
u8 fn_1_1EEA4(M777_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* The motion id for a data number, loading the motion the first time. */
s16 fn_1_1EEB8(M777_MOTMODEL *mm, u32 dataNum)
{
    M777_MOTENT *ent = mm->mots.data;
    M777_MOTENT *end = (M777_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M777_MOTENT *, u32) = fn_1_1EEA4;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M777_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_1F034(&mm->mots, (M777_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M777_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* vector<M777_MOTENT>::insert(pos, num, value) */
void fn_1_1F034(M777_VECTOR *vec, M777_MOTENT *pos, u32 num, M777_MOTENT *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(M777_MOTENT), 0x1FFFFFFF);
}

M777_VECTOR *fn_1_1F66C(M777_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1F6F8(vec);
        if (vec->data != NULL) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

void fn_1_1F6F8(M777_VECTOR *vec)
{
    vec->size = 0;
}

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_1F754(M777_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_1F7C8(M777_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M777_MTNext(M777_MT *mt)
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

u32 fn_1_1F98C(M777_MT *mt)
{
    return M777_MTNext(mt);
}

s32 fn_1_1FB18(M777_MT *mt)
{
    return M777_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_1FCB0(M777_MT *mt)
{
    return 2.3283064e-10f * (float)M777_MTNext(mt);
}

/* [0, 1) */
float fn_1_1FE74(M777_MT *mt)
{
    return 2.3283064e-10f * (float)M777_MTNext(mt);
}

/* (0, 1) */
float fn_1_20038(M777_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M777_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_2020C(M777_MT *mt)
{
    u32 a = M777_MTNext(mt) >> 5;
    u32 b = M777_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_20584(M777_MT *mt)
{
    return 1.1920929e-07f * (float)(M777_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M777_PlayerPad(M777_PLAYER *player)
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

M777_MT lbl_1_bss_1A8;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_13A2 = 0;

u8 lbl_1_data_13A0 = TRUE;

M777_PLAYER *fn_1_20754(M777_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_20814(player, playerNo);
    fn_1_11C50(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M777_PLAYER *fn_1_207BC(M777_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_11DEC(&player->chr, 0);
        if (del > 0) {
            fn_1_E7E0(player);
        }
    }
    return player;
}

void fn_1_20814(M777_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_2081C(M777_PLAYER *player)
{
    s32 pad;
    if (fn_1_208BC(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_20884(M777_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_208A0(M777_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_208BC(M777_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_208E8(M777_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_20904(M777_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_13A0) {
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

BOOL fn_1_209D4(void)
{
    M777_VECTOR pads;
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
    fn_1_217AC(&pads, 4, (u16 *)&lbl_1_data_13A2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_218A8(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_E7E0(pads.data);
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
        fn_1_E7E0(pads.data);
    }
    return result;
}

M777_VECTOR *fn_1_20B8C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_20C20(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

u16 fn_1_20CAC(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_20D5C(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_20E0C(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_20EBC(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_20F84(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_2104C(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_21114(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_211DC(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_212A4(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_2136C(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_21418(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_214C4(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_21570(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_2161C(M777_PLAYER *player)
{
    s32 pad = M777_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_216C8(M777_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_21718(u8 on)
{
    lbl_1_data_13A0 = on;
}

M777_VECTOR *fn_1_21728(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_E7E0(vec->data);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

void fn_1_217AC(M777_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M777_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_E6E0(2 * (num * 2));
        if (data == NULL) {
            fprintf(M777_STDERR, "Memory allocation failure");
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

void fn_1_218A8(M777_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_21C58(u32 seed)
{
    fn_1_1F754(&lbl_1_bss_1A8, seed);
}

s32 fn_1_21C88(void)
{
    return fn_1_1FB18(&lbl_1_bss_1A8);
}

/* [0, max) */
s32 fn_1_21CB0(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_1FB18(&lbl_1_bss_1A8) % max;
    }
    return value;
}

float fn_1_21D0C(void)
{
    return fn_1_20584(&lbl_1_bss_1A8);
}

float fn_1_21D34(float max)
{
    return max * fn_1_2020C(&lbl_1_bss_1A8);
}

float fn_1_21D6C(float min, float max)
{
    return min + (max - min) * fn_1_1FCB0(&lbl_1_bss_1A8);
}

void fn_1_21DBC(void)
{
    fn_1_1F754(&lbl_1_bss_1A8, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
