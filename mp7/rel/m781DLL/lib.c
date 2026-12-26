#include "REL/m781DLL.h"
#include "mp6_ppc_math.h"
#include "REL/m781DLL_vec.h"


static inline s16 M781_CharMotAdd(M781_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M781_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_150A4(&chr->motions, (M781_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M781_PANINFO lbl_1_data_368[16] = { { 48, 80, 1.2f } };
M781_VOLINFO lbl_1_data_428 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M781_CameraGet(u16 mask)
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

static inline M781_PANINFO *M781_PanInfoGet(u16 mask)
{
    s32 i;
    M781_PANINFO *info = lbl_1_data_368;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_368;
}

static inline s32 M781_VolumeCalc(float dist)
{
    M781_VOLINFO *vol = &lbl_1_data_428;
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

static inline void M781_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M781_PANINFO *info = lbl_1_data_368;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M781_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M781_PANINFO *info)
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

static inline s16 M781_PanCalc(HuVecF *screen, M781_PANINFO *info)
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

static inline float M781_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M781_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M781_PanGet(u16 mask, HuVecF *pos)
{
    M781_PANINFO *info = M781_PanInfoGet(mask);
    HU3D_CAMERA *cam = M781_CameraGet(mask);
    HuVecF screen;
    M781_Project(pos, &screen, cam, info);
    return M781_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_D0D0(u16 mask)
{
    return M781_CameraGet(mask);
}

M781_PANINFO *fn_1_D134(u16 mask)
{
    return M781_PanInfoGet(mask);
}

float fn_1_D198(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M781_PANINFO *info)
{
    return M781_Project(pos, out, cam, info);
}

s32 fn_1_D2EC(float dist)
{
    return M781_VolumeCalc(dist);
}

s16 fn_1_D3E0(HuVecF *screen, M781_PANINFO *info)
{
    return M781_PanCalc(screen, info);
}

s32 fn_1_D4D0(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_D4F8(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_D520(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M781_VOLINFO *vol = &lbl_1_data_428;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_D54C(void) { }

void fn_1_D550(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M781_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_D5B0(s32 layout)
{
    switch (layout) {
        case 0:
            M781_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M781_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M781_PanSet(1, 48, 64, 0.6f);
            M781_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M781_PanSet(5, 48, 64, 1.2f);
            M781_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M781_PanSet(1, 48, 56, 0.3f);
            M781_PanSet(2, 56, 64, 0.3f);
            M781_PanSet(4, 64, 72, 0.3f);
            M781_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_D9D8(u16 camMask, HuVecF *pos)
{
    return M781_VolumeCalc(M781_CameraDist(camMask, pos));
}

s16 fn_1_DB5C(u16 mask, HuVecF *pos)
{
    return M781_PanGet(mask, pos);
}

void fn_1_DDF4(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M781_PANINFO *info = M781_PanInfoGet(mask);
    HU3D_CAMERA *cam = M781_CameraGet(mask);
    HuVecF screen;
    float dist = M781_Project(pos, &screen, cam, info);
    *vol = (s16)M781_VolumeCalc(dist);
    *pan = M781_PanCalc(&screen, info);
}

s32 fn_1_E1D4(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M781_PanGet(mask, pos));
}

void fn_1_E494(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M781_PanGet(mask, pos), delay);
}

s32 fn_1_E75C(u16 mask, s32 seId, HuVecF *pos)
{
    M781_PANINFO *info = M781_PanInfoGet(mask);
    HU3D_CAMERA *cam = M781_CameraGet(mask);
    HuVecF screen;
    float dist = M781_Project(pos, &screen, cam, info);
    s32 vol = M781_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M781_PanCalc(&screen, info));
}

void fn_1_EB54(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M781_PANINFO *info = M781_PanInfoGet(mask);
    HU3D_CAMERA *cam = M781_CameraGet(mask);
    HuVecF screen;
    float dist = M781_Project(pos, &screen, cam, info);
    s32 vol = M781_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M781_PanCalc(&screen, info), delay);
}

s16 fn_1_EF54(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M781_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_F224(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M781_PanGet(mask, pos));
}

BOOL fn_1_F4E4(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M781_VolumeCalc(M781_CameraDist(mask, pos))) == 0;
}

void fn_1_F684(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M781_VolumeCalc(M781_CameraDist(mask, pos)));
}

void fn_1_F81C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M781_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M781_VolumeCalc(M781_CameraDist(mask, pos)));
}

BOOL fn_1_FC68(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M781_TREE *lbl_1_bss_F0;


#define M781_TREE_PARENT(node) ((M781_TREENODE *)((node)->parentColor & ~1))
#define M781_TREE_RED(node) ((node)->parentColor & 1)
#define M781_TREE_END(tree) ((M781_TREENODE *)&(tree)->root)

static inline M781_TREE *M781_AnimCacheCreate(void)
{
    M781_TREE *tree = lbl_1_bss_F0;
    if (tree == NULL) {
        tree = fn_1_10FA4(sizeof(M781_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_F0 = tree;
            fn_1_10A4C(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M781_TreeClear(M781_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_105E0(tree, tree->root);
    }
}

static inline ANIMDATA *M781_AnimCacheGet(u32 dataNum)
{
    M781_TREE *tree = lbl_1_bss_F0;
    M781_TREENODE *it;
    ANIMDATA *anim;
    fn_1_104D4(&it, tree, &dataNum);
    if (it != M781_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_103AC(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























M781_TREE *fn_1_FCA0(void)
{
    return M781_AnimCacheCreate();
}

M781_TREE *fn_1_FD20(M781_TREE *tree, s16 del)
{
    if (tree) {
        M781_TreeClear(tree);
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

void fn_1_FDA4(void)
{
    M781_TREE *tree = lbl_1_bss_F0;
    if (tree) {
        M781_TreeClear(tree);
        if (tree) {
            lbl_1_bss_F0 = NULL;
        }
        fn_1_110A4(tree);
    }
}

ANIMDATA *fn_1_FE40(u32 dataNum)
{
    return M781_AnimCacheGet(dataNum);
}

M781_TREE *fn_1_FF00(void)
{
    return M781_AnimCacheCreate();
}

void fn_1_FF80(void)
{
    M781_TREE *tree = lbl_1_bss_F0;
    if (tree) {
        M781_TreeClear(tree);
        if (tree) {
            lbl_1_bss_F0 = NULL;
        }
        fn_1_110A4(tree);
    }
}

void fn_1_1001C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M781_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1010C(u32 dataNum)
{
    return M781_AnimCacheGet(dataNum);
}

void fn_1_101E8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M781_AnimCacheGet(dataNum);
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

M781_TREE *fn_1_10330(M781_TREE *tree, s16 del)
{
    if (tree) {
        M781_TreeClear(tree);
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M781_TREEPAIR *fn_1_103AC(M781_TREE *tree, u32 *key)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_TREE_END(tree);
    M781_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M781_TREEPAIR pair;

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
        return (M781_TREEPAIR *)&fn_1_10A8C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M781_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_104D4(M781_TREENODE **result, M781_TREE *tree, u32 *key)
{
    M781_TREENODE *node = tree->root;
    M781_TREENODE *lower = M781_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_TREE_END(tree) || *key < lower->key) {
        *result = M781_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_10C54(M781_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_105E0(M781_TREE *tree, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_105E0(tree, node->left);
    }
    if (node->right) {
        fn_1_105E0(tree, node->right);
    }
    fn_1_10C80(fn_1_10A48(tree), &node->key);
    fn_1_10C58(fn_1_10A40(tree), node, 1);
}

void *fn_1_10A40(M781_TREE *tree)
{
    return &tree->root;
}

void *fn_1_10A48(M781_TREE *tree)
{
    return tree;
}

M781_TREE *fn_1_10A4C(M781_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M781_TREE_END(tree);
    return tree;
}

M781_TREENODE *fn_1_10A8C(M781_TREE *tree, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair)
{
    M781_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(sizeof(M781_TREENODE));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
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
    fn_1_68F4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}




M781_TREE *fn_1_10BF4(M781_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_F0 = NULL;
        if (del > 0) {
            fn_1_110A4(tree);
        }
    }
    return tree;
}

void fn_1_10C50(void *alloc) { }

void fn_1_10C54(M781_TREE *tree) { }

void fn_1_10C58(void *alloc, M781_TREENODE *node, s32 num)
{
    fn_1_110A4(node);
}

void fn_1_10C80(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_10; /* heap size (game.c) */
const s32 lbl_1_rodata_3B8 = 1; /* heap kind */

M781_MEMMAN *lbl_1_bss_F8;


static inline void *M781_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_3B8) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_10C84(s32 size)
{
    return M781_HeapAlloc(size);
}

void fn_1_10D08(void)
{
    if (lbl_1_bss_F8 == NULL) {
        s32 size = lbl_1_rodata_10;
        lbl_1_bss_F8 = fn_1_11200(M781_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M781_DTORLINK *lbl_1_bss_100;

void fn_1_10DD4(void *obj, void (*dtor)(void *, s32), M781_DTORLINK *link)
{
    link->next = lbl_1_bss_100;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_100 = link;
}

/* __destroy_global_chain */
void fn_1_10DFC(void)
{
    M781_DTORLINK *link;
    while ((link = lbl_1_bss_100) != NULL) {
        lbl_1_bss_100 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
s32 fn_1_10E5C(void *ptmf)
{
    M781_PTMF *p = ptmf;
    return p->thisOfs != 0 || p->vtblOfs != 0 || p->func != NULL;
}

s32 fn_1_10E8C(void *a, void *b)
{
    M781_PTMF *p = a;
    M781_PTMF *q = b;
    return p->thisOfs != q->thisOfs || p->vtblOfs != q->vtblOfs || p->func != q->func;
}

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_10FA4(u32 size)
{
    void *ptr;
    if (lbl_1_bss_F8 == NULL) {
        fn_1_10D08();
    }
    ptr = fn_1_113F0(lbl_1_bss_F8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_11024(u32 size)
{
    void *ptr;
    if (lbl_1_bss_F8 == NULL) {
        fn_1_10D08();
    }
    ptr = fn_1_113F0(lbl_1_bss_F8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_110A4(void *ptr)
{
    if (!lbl_1_bss_F8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11250(lbl_1_bss_F8, ptr);
}

void fn_1_11108(void *ptr)
{
    if (!lbl_1_bss_F8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11250(lbl_1_bss_F8, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_1116C(M781_MEMMAN *man, M781_MEMBLOCK *block, s32 size)
{
    M781_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < (s32)sizeof(*rest)) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M781_MEMBLOCK *)((u8 *)block + size);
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

M781_MEMMAN *fn_1_11200(void *buf, s32 size)
{
    M781_MEMMAN *man = buf;
    fn_1_11378(man, man + 1, size - sizeof(M781_MEMMAN));
    return man;
}

void fn_1_11250(M781_MEMMAN *man, void *ptr)
{
    M781_MEMBLOCK *block;
    M781_MEMBLOCK *next;
    M781_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M781_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_11334(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_11334(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_11334(M781_MEMMAN *man, M781_MEMBLOCK *block)
{
    M781_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_11378(M781_MEMMAN *man, void *start, s32 size)
{
    M781_MEMBLOCK *first = (M781_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_113F0(M781_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M781_MEMBLOCK);
    return fn_1_1116C(man, fn_1_11458(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M781_MEMBLOCK *fn_1_11458(M781_MEMMAN *man, u32 size)
{
    M781_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M781_MEMBLOCK *block = *link;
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
void fn_1_114B0(M781_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_11894(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_11574(M781_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_11894(cam, &right, &up, &back);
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
void fn_1_117CC(M781_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_11838(M781_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_11894(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_11894(M781_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1193C(M781_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_11990(M781_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_119F8(cam, &world);
}

void fn_1_119F8(M781_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_11A4C(M781_CAMERA *cam)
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
void fn_1_11AE0(M781_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_11B4C(M781_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_11C04(M781_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_11C44(M781_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_11C84(M781_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M781_CamFitInit(M781_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M781_CamFitKill(M781_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_110A4(fit->rad.data);
    }
    fn_1_138E8(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_11CBC(M781_CAMERA *cam, M781_FITVIEW *view, M781_VECTOR *targets)
{
    M781_CAMFIT fit;
    float dist;
    M781_CamFitInit(&fit);
    fn_1_120B0(&fit, cam, view, targets);
    dist = fit.dist;
    M781_CamFitKill(&fit);
    return dist;
}

M781_CAMFIT *fn_1_11D88(M781_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_110A4(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_138E8(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_110A4(fit);
        }
    }
    return fit;
}

M781_VECTOR *fn_1_11E54(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_11EE8(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

/* As fn_1_11CBC for one target. */
float fn_1_11F74(M781_CAMERA *cam, M781_FITVIEW *view, M781_FITTARGET *target)
{
    M781_VECTOR targets;
    M781_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_12E48(&targets, 1, &target);
    M781_CamFitInit(&fit);
    fn_1_120B0(&fit, cam, view, &targets);
    dist = fit.dist;
    M781_CamFitKill(&fit);
    if (targets.data) {
        fn_1_110A4(targets.data);
    }
    return dist;
}




void fn_1_120B0(M781_CAMFIT *fit, M781_CAMERA *cam, M781_FITVIEW *view, M781_VECTOR *targets)
{
    if (fn_1_12140(fit, cam, targets) > 0) {
        fn_1_12308(fit, view);
        fn_1_124A8(fit);
        fn_1_12780(fit);
        fn_1_12854(fit, view);
        fn_1_12B64(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_12140(M781_CAMFIT *fit, M781_CAMERA *cam, M781_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_1388C(&fit->pts);
    fit->rad.size = 0;
    fn_1_13668(&fit->pts, num);
    fn_1_12F40(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M781_FITTARGET *target = ((M781_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_13074(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_7058(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_12308(M781_CAMFIT *fit, M781_FITVIEW *view)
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
void fn_1_124A8(M781_CAMFIT *fit)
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

void fn_1_12780(M781_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_12854(M781_CAMFIT *fit, M781_FITVIEW *view)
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

void fn_1_12B64(M781_CAMFIT *fit, M781_CAMERA *cam)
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

void fn_1_12C2C(M781_FITVIEW *view)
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
void fn_1_12CC0(M781_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_12D38(M781_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M781_VECTOR *fn_1_12D90(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_138E8(vec, 0);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_12DF0(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_138E8(vec, 0);
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}


/* vector<u32>(num, value) (m777 had it in game.c as fn_1_709C). */
void fn_1_12E48(M781_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M781_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_10FA4(2 * (num * 4));
    if (data == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

void fn_1_12F40(M781_VECTOR *vec, u32 num)
{
    M781_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_13074(M781_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M781_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_13668(M781_VECTOR *vec, u32 num)
{
    M781_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_1388C(M781_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_138E8(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M781_CamFromQuat(M781_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_1398C(M781_CAMERA *cam, M781_CAMQUAT *src)
{
    M781_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_13A2C(M781_CAMERA *cam, M781_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1193C(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_13A90(M781_CAMERA *cam, M781_CAMQUAT *a, M781_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M781_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_13BA0(M781_CAMERA *cam, M781_CAMERA *a, M781_CAMERA *b, float t)
{
    Mtx m;
    M781_CAMQUAT qa;
    M781_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1193C(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1193C(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M781_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M781_TAGPT) ---- */
M781_TAGPT *lbl_1_bss_108;

M781_TAGPT *fn_1_13D10(M781_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_14178(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M781_TAGPT *fn_1_13D88(M781_TAGPT *pt, M781_TAGPT *src)
{
    fn_1_13EFC(pt, src);
    fn_1_14178(pt);
    return pt;
}

M781_TAGPT *fn_1_13DCC(M781_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_14178(pt);
    return pt;
}

M781_TAGPT *fn_1_13E60(M781_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_14178(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_13EFC(M781_TAGPT *pt, M781_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_13F64(M781_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_13F88(M781_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M781_TAGPT *fn_1_13FA4(M781_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_14198(pt);
        if (del > 0) {
            fn_1_110A4(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_13FF8(M781_VECTOR *out, s32 id)
{
    M781_TAGPT *pt;
    for (pt = lbl_1_bss_108; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            M781_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_140B8(M781_VECTOR *out, s32 id)
{
    M781_TAGPT *pt;
    for (pt = lbl_1_bss_108; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            M781_VectorInsert(out, (void **)out->data + out->size, 1, &pt, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

void fn_1_14178(M781_TAGPT *pt)
{
    pt->next = lbl_1_bss_108;
    lbl_1_bss_108 = pt;
}

void fn_1_14198(M781_TAGPT *pt)
{
    M781_TAGPT **link = &lbl_1_bss_108;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_141D4(M781_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_141E4(M781_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_141F8(M781_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_1420C(M781_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_14220(M781_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_540[8] = { NULL, NULL, NULL, NULL, fn_1_145AC, fn_1_145A4, fn_1_142CC, fn_1_14544 };

M781_CAMMOTION *fn_1_14234(M781_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1AEF0(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_540;
    cam->listener.vtbl = &lbl_1_data_540[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1435C(cam, camBit);
    fn_1_1F2BC(&cam->model, 0x40000002);
    return cam;
}

M781_CAMMOTION *fn_1_142CC(M781_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_540;
        cam->listener.vtbl = &lbl_1_data_540[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1AFCC(&cam->listener, 0);
        if (cam) {
            fn_1_1F274(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_110A4(cam);
        }
    }
    return cam;
}

void fn_1_1435C(M781_CAMMOTION *cam, u16 camBit)
{
    fn_1_1F274(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1F650(&cam->model, 0);
    fn_1_20418(&cam->model, 1.0f, 1);
}

void fn_1_143E8(M781_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_14498(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_14444(M781_CAMMOTION *cam)
{
    if (fn_1_14498(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_14498(M781_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_144CC(M781_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_2037C(&cam->model);
    return fn_1_20290(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_14544(M781_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_205C0(&cam->model)) {
        fn_1_1F274(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_145A4(M781_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_14544
}
#else
void fn_1_145A4(M781_LISTENER *listener)
{
    fn_1_14544((M781_CAMMOTION *)((u8 *)listener - offsetof(M781_CAMMOTION, listener)));
}
#endif

#ifdef __MWERKS__
asm M781_CAMMOTION *fn_1_145AC(M781_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_142CC
}
#else
M781_CAMMOTION *fn_1_145AC(M781_LISTENER *listener, s16 del)
{
    return fn_1_142CC((M781_CAMMOTION *)((u8 *)listener - offsetof(M781_CAMMOTION, listener)), del);
}
#endif

M781_MODEL *fn_1_145B4(M781_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1F274(model, -1);
        if (del > 0) {
            fn_1_110A4(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_DCC[196] = {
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

M781_CHARMODEL *fn_1_1460C(M781_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1EFFC(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M781_VECTOR *fn_1_14698(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_156DC(vec, 0);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_146F8(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_156DC(vec, 0);
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}


M781_CHARMODEL *fn_1_14750(M781_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M781_CHARMODEL *fn_1_147A8(M781_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M781_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1502C(chr->motions.data, (M781_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_156DC(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1F274(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_110A4(chr);
        }
    }
    return chr;
}

void fn_1_148BC(M781_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1F274(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_14900(M781_CHARMODEL *chr, u32 dataNum)
{
    M781_CharMotAdd(chr, dataNum);
}

void fn_1_14990(M781_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M781_CharMotAdd(chr, *p);
    }
}

void fn_1_14A48(M781_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_14E98(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1F2F4(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1F2BC(&chr->model, attr & 0x40000007);
    }
}

void fn_1_14B18(M781_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_14E98(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_14C08(M781_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_14E98(chr, dataNum), attr);
}

void fn_1_14C44(M781_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_14C80(M781_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_14CEC(M781_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_14D20(M781_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_14D64(M781_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_14DA0(M781_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_14E98(chr, dataNum));
}

void fn_1_14DF4(M781_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_14E3C(M781_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_14E84(M781_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_14E98(M781_CHARMODEL *chr, u32 dataNum)
{
    M781_CHARMOT *begin = chr->motions.data;
    M781_CHARMOT *end = begin + chr->motions.size;
    M781_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_14E84(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_DCC[dataNum & 0xFFFF]);
        M781_CharMotAdd(chr, dataNum);
        return ((M781_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_1502C(M781_CHARMOT *begin, M781_CHARMOT *end, M781_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_150A4(M781_VECTOR *vec, M781_CHARMOT *pos, s32 num, M781_CHARMOT *value)
{
    M781_VectorInsert(vec, pos, num, value, sizeof(M781_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_156DC(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_15768(vec);
        if (vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

void fn_1_15768(M781_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_157C4(void) { }

void fn_1_157C8(void) { }

M781_DEBUGCAM *fn_1_157CC(M781_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_11A4C(&dbg->cam);
    return dbg;
}

void fn_1_15830(M781_DEBUGCAM *dbg, s32 a, s32 b) { }

M781_CAMERA *fn_1_15834(M781_CAMERA *dst, M781_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M781_BROADCASTER *lbl_1_bss_110;
void *lbl_1_bss_114;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1178[4] = { NULL, NULL, fn_1_16668, NULL };
void *lbl_1_data_1188[4] = { NULL, NULL, fn_1_19C24, NULL };


#define M781_SET_END(set) ((M781_TREENODE *)&(set)->root)
#define M781_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M781_TREENODE *M781_TreeMin(M781_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M781_TREENODE *M781_TreeNext(M781_TREENODE *node)
{
    M781_TREENODE *parent;
    if (node->right) {
        return M781_TreeMin(node->right);
    }
    while (node != (parent = M781_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M781_TreeLink(u32 *size, M781_TREENODE **rootp, M781_TREENODE **leftmostp, M781_TREENODE *parent, u8 left,
    u8 leftmost, M781_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M781_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_68F4(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M781_BroadcasterInit(M781_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M781_VECTOR empty;
    fn_1_179B0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1A908(&bc->queue, &qcomp, &empty);
    fn_1_19E84(&empty, 0);
    lbl_1_bss_110 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M781_BROADCASTER *fn_1_15894(M781_BROADCASTER *bc)
{
    M781_BroadcasterInit(bc);
    return bc;
}

M781_EVQUEUE *fn_1_1594C(M781_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_19E84(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_110A4(queue);
        }
    }
    return queue;
}

M781_EVQUEUE *fn_1_159B4(M781_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_19E84(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_110A4(queue);
        }
    }
    return queue;
}

M781_VECTOR *fn_1_15A14(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19E84(vec, 0);
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_TREE *fn_1_15A6C(M781_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1707C(map, (M781_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

static inline void M781_BroadcasterKill(M781_BROADCASTER *bc)
{
    lbl_1_bss_110 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_19E84(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1707C(&bc->channels, (M781_CHNODE *)bc->channels.root);
    }
}

M781_BROADCASTER *fn_1_15AF0(M781_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M781_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_110A4(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_15BBC(M781_TREE *map, s32 ch, void *value)
{
    M781_INSRESULT result;
    M781_CHNODE *it;
    fn_1_16EB8(&it, map, &ch);
    if (it == (M781_CHNODE *)M781_TREE_END(map)) {
        M781_SET set;
        M781_CHPAIR pair;
        M781_CHPAIR copy;
        M781_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_18090(&set, &comp, &alloc);
        fn_1_19AEC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_17F8C(&copy.set, &pair.set);
        fn_1_1785C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_179F0(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_179F0(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_179F0(&set, set.root);
        }
    }
    fn_1_17E50(&result, &it->set, &value);
}

M781_CHPAIR *fn_1_15D68(M781_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_179F0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_110A4(pair);
        }
    }
    return pair;
}

M781_CHPAIR *fn_1_15DFC(M781_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_179F0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_110A4(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_15E90(M781_TREE *map, void *value)
{
    M781_TREENODE *it = map->leftmost;
    M781_TREENODE *end = M781_TREE_END(map);
    while (it != end) {
        fn_1_16E1C(&((M781_CHNODE *)it)->set, &value);
        fn_1_16FC4(&it);
    }
}

void *fn_1_15F20(void *owner)
{
    M781_BROADCASTER *bc;
    lbl_1_bss_114 = owner;
    bc = fn_1_10FA4(sizeof(M781_BROADCASTER));
    if (bc) {
        M781_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_15FF4(void *owner, s16 del)
{
    if (owner) {
        M781_BROADCASTER *bc = lbl_1_bss_110;
        if (bc) {
            M781_BroadcasterKill(bc);
            fn_1_110A4(bc);
        }
        if (owner) {
            lbl_1_bss_114 = NULL;
        }
        if (del > 0) {
            fn_1_110A4(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_160F8(void)
{
    M781_BROADCASTER *bc = lbl_1_bss_110;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_2C7C(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M781_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_161C8(bc, (M781_EVMSG *)event);
            fn_1_1A7F0(&bc->queue);
        }
    }
}

static inline void M781_Dispatch(M781_BROADCASTER *bc, M781_EVMSG *msg)
{
    M781_CHNODE *it;
    fn_1_16EB8(&it, &bc->channels, &msg->ch);
    if (it != (M781_CHNODE *)M781_TREE_END(&bc->channels) && it->set.size) {
        M781_EVFUNC func;
        M781_TREENODE *node;
        M781_TREENODE *end = M781_SET_END(&it->set);
        func.func = fn_1_16390;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_16FC4(&node)) {
            func.func((M781_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_161C8(M781_BROADCASTER *bc, M781_EVMSG *msg)
{
    M781_Dispatch(bc, msg);
}

u8 fn_1_16390(M781_EVRECV *recv, M781_EVMSG *msg)
{
    ((void (*)(M781_EVRECV *, M781_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M781_Send(M781_EVMSG *msg, float delay)
{
    M781_BROADCASTER *bc = lbl_1_bss_110;
    if (bc) {
        if (delay > 0.0f) {
            M781_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1A874(&bc->queue, &event);
        }
        else {
            M781_Dispatch(bc, msg);
        }
    }
}

void fn_1_163D0(M781_EVMSG *msg, float delay)
{
    M781_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M781_EVRECV *fn_1_1664C(M781_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1188;
    recv->vtbl = lbl_1_data_1178;
    return recv;
}

M781_EVRECV *fn_1_16668(M781_EVRECV *recv, s16 del)
{
    if (recv) {
        M781_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1178;
        bc = lbl_1_bss_110;
        if (bc) {
            fn_1_15E90(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1188;
        }
        if (del > 0) {
            fn_1_110A4(recv);
        }
    }
    return recv;
}

void fn_1_16754(M781_EVRECV *recv, s32 ch)
{
    fn_1_15BBC(&lbl_1_bss_110->channels, ch, recv);
}

void fn_1_167A8(s32 ch, s32 p1, s32 p2, float delay)
{
    M781_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M781_Send(&msg, delay);
}

void fn_1_16A6C(s32 ch, s32 p1, float delay)
{
    M781_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M781_Send(&msg, delay);
}

M781_TREE *fn_1_16D24(M781_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1707C(map, (M781_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

M781_SET *fn_1_16DA0(M781_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_179F0(set, set->root);
        }
        if (del > 0) {
            fn_1_110A4(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_16E1C(M781_SET *set, void **value)
{
    M781_TREENODE *it;
    fn_1_180D0(&it, set, value);
    if (it == M781_SET_END(set)) {
        return 0;
    }
    fn_1_18BD0(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_16EB8(M781_CHNODE **result, M781_TREE *map, s32 *ch)
{
    M781_CHNODE *node = (M781_CHNODE *)map->root;
    M781_CHNODE *lower = (M781_CHNODE *)M781_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M781_CHNODE *)M781_TREE_END(map) || *ch < lower->ch) {
        *result = (M781_CHNODE *)M781_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_16FC4(M781_TREENODE **it)
{
    *it = M781_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1707C(M781_TREE *map, M781_CHNODE *node)
{
    if (node->left) {
        fn_1_1707C(map, node->left);
    }
    if (node->right) {
        fn_1_1707C(map, node->right);
    }
    fn_1_15D68((M781_CHPAIR *)&node->ch, -1);
    fn_1_110A4(node);
}

void *fn_1_17844(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1784C(void *tree)
{
    return tree;
}

void *fn_1_17850(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_17858(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1785C(M781_INSRESULT *result, M781_TREE *map, void *pair)
{
    M781_CHPAIR *value = pair;
    M781_CHNODE *found = NULL;
    M781_CHNODE *parent = (M781_CHNODE *)M781_TREE_END(map);
    M781_CHNODE *node = (M781_CHNODE *)map->root;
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
        result->node = fn_1_181B8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_179B0(M781_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M781_TREE_END(map);
    return map;
}

void fn_1_179F0(M781_SET *set, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_179F0(set, node->left);
    }
    if (node->right) {
        fn_1_179F0(set, node->right);
    }
    fn_1_110A4(node);
}

/* set::insert(value) */
void fn_1_17E50(M781_INSRESULT *result, M781_SET *set, void **value)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_SET_END(set);
    M781_TREENODE *node = set->root;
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
        result->node = fn_1_182F8(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M781_SET *fn_1_17F8C(M781_SET *dst, M781_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_18444(dst, src->root);
        M781_SET_PARENT(dst->root, M781_SET_END(dst));
        dst->leftmost = M781_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M781_SET_END(dst);
    }
    return dst;
}

void *fn_1_18090(M781_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M781_SET_END(set);
    return set;
}

/* set::find */
void fn_1_180D0(M781_TREENODE **result, M781_SET *set, void **value)
{
    M781_TREENODE *node = set->root;
    M781_TREENODE *lower = M781_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_SET_END(set) || (u32)*value < lower->key) {
        *result = M781_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M781_CHNODE *fn_1_181B8(M781_TREE *map, M781_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M781_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(sizeof(M781_CHNODE));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_19D10(&map->root, (M781_CHPAIR *)&node->ch, pair);
    M781_TreeLink(&map->size, &map->root, &map->leftmost, (M781_TREENODE *)parent, left, leftmost, (M781_TREENODE *)node);
    return node;
}

M781_TREENODE *fn_1_182F8(M781_SET *set, M781_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M781_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(sizeof(M781_TREENODE));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M781_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M781_TREENODE *fn_1_18444(M781_SET *set, M781_TREENODE *src)
{
    M781_TREENODE *node = fn_1_10FA4(sizeof(M781_TREENODE));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_18444(set, src->left);
        M781_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_18444(set, src->right);
        M781_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_18B34(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_18B60(M781_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_18B8C(M781_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_18BBC(u32 *parentColor, M781_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_18BD0(M781_SET *set, M781_TREENODE **it)
{
    M781_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M781_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_18D0C(node, set->root);
    fn_1_110A4(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
/* Rotations as the erase inlines them (out of line in game.c: fn_1_6D34, fn_1_6DFC). */
static inline void M781_TreeRotR(M781_TREENODE *x, M781_TREENODE **root)
{
    M781_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M781_TREE_PARENT(x)->left) {
        M781_TREE_PARENT(x)->left = y;
    }
    else {
        M781_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

static inline void M781_TreeRotL(M781_TREENODE *x, M781_TREENODE **root)
{
    M781_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M781_TREE_PARENT(x)->left) {
        M781_TREE_PARENT(x)->left = y;
    }
    else {
        M781_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

void fn_1_18D0C(M781_TREENODE *z, M781_TREENODE *root)
{
    M781_TREENODE *y = z;
    M781_TREENODE *x;
    M781_TREENODE *xParent;
    M781_TREENODE *w;
    M781_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M781_TreeMin(y->right);
        x = y->right;
    }
    zParent = M781_TREE_PARENT(z);
    if (y != z) {
        M781_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M781_TREE_PARENT(y);
            if (x) {
                M781_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M781_SET_PARENT(z->right, y);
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
            M781_SET_PARENT(x, xParent);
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
    if (M781_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M781_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M781_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M781_TreeRotL(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M781_TREE_RED(w->left)) && (w->right == NULL || !M781_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M781_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M781_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M781_TreeRotR(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                M781_TreeRotL(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M781_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M781_TreeRotR(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M781_TREE_RED(w->right)) && (w->left == NULL || !M781_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M781_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M781_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M781_TreeRotL(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                M781_TreeRotR(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_19AEC(void *pair, s32 ch, M781_SET *set)
{
    M781_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_17F8C(&p->set, set);
    return p;
}

M781_SET *fn_1_19B44(M781_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_179F0(set, set->root);
        }
        if (del > 0) {
            fn_1_110A4(set);
        }
    }
    return set;
}

void *fn_1_19BC8(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_114 = NULL;
        if (del > 0) {
            fn_1_110A4(owner);
        }
    }
    return owner;
}

M781_EVRECV *fn_1_19C24(M781_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1188;
        if (del > 0) {
            fn_1_110A4(recv);
        }
    }
    return recv;
}


void fn_1_19C7C(void *alloc) { }
void fn_1_19C80(void *alloc) { }
void fn_1_19C84(void *alloc) { }
void fn_1_19C88(void *alloc) { }
void fn_1_19C8C(void *alloc) { }

void fn_1_19C90(void *alloc, void *ptr)
{
    fn_1_110A4(ptr);
}

void fn_1_19CB8(void *alloc) { }

void fn_1_19CBC(void *alloc, void *ptr)
{
    fn_1_110A4(ptr);
}

void fn_1_19CE4(void *alloc, void *pair)
{
    fn_1_15D68(pair, -1);
}


void fn_1_19D10(void *alloc, M781_CHPAIR *dst, M781_CHPAIR *src)
{
    if (dst) {
        fn_1_19D64(dst, src);
    }
}


void *fn_1_19D64(M781_CHPAIR *dst, M781_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_19DB0(&dst->set, &src->set);
    return dst;
}

M781_SET *fn_1_19DB0(M781_SET *dst, M781_SET *src)
{
    fn_1_17F8C(dst, src);
    return dst;
}

void fn_1_19DEC(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_19E20(void *alloc, u32 num)
{
    void *ptr = fn_1_10FA4(num * sizeof(M781_TREENODE));
    if (ptr == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_19E84(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19F10(vec);
        if (vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

void fn_1_19F10(M781_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_19F6C(M781_VECTOR *vec, M781_EVENT *first, M781_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M781_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M781_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_10FA4(num * sizeof(M781_EVENT));
        if (data == NULL) {
            fprintf(M781_STDERR, "Memory allocation failure");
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

void fn_1_1A0EC(M781_VECTOR *vec, M781_EVENT *pos, s32 num, M781_EVENT *value)
{
    M781_VectorInsert(vec, pos, num, value, sizeof(M781_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1A7F0(M781_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M781_EVENT *data = queue->events.data;
    fn_1_1AB14(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1A874(M781_EVQUEUE *queue, M781_EVENT *event)
{
    u8 comp;
    M781_EVENT *data;
    fn_1_1A0EC(&queue->events, (M781_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1A9EC(data, data + queue->events.size, &comp);
}

M781_EVQUEUE *fn_1_1A908(M781_EVQUEUE *queue, u8 *comp, M781_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M781_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_19F6C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1AC38(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1A9EC(M781_EVENT *first, M781_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M781_EVENT value;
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
void fn_1_1AB14(M781_EVENT *first, M781_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M781_EVENT value;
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
        fn_1_1ADC0(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1AC38(M781_EVENT *first, M781_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M781_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1ADC0(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1ADC0(M781_EVENT *first, s32 len, s32 hole, M781_EVENT *value, u8 *comp)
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

M781_GOBJMAN *lbl_1_bss_B0;


void *lbl_1_data_1208[4] = { NULL, NULL, fn_1_1AFCC, NULL };

void *fn_1_1AEAC(void *a, void *b)
{
    return b;
}

void fn_1_1AEB4(char *msg)
{
    fprintf(M781_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M781_LISTENER *fn_1_1AEF0(M781_LISTENER *obj, s32 eventId)
{
    fn_1_1D484(&obj->node);
    obj->vtbl = lbl_1_data_1208;
    obj->eventId = eventId;
    fn_1_1B374(lbl_1_bss_B0, obj);
    return obj;
}

M781_LISTENER *fn_1_1AF74(M781_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1D490(&obj->node, 0);
        if (del > 0) {
            fn_1_110A4(obj);
        }
    }
    return obj;
}

M781_LISTENER *fn_1_1AFCC(M781_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1208;
        if (obj) {
            fn_1_1D490(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_110A4(obj);
        }
    }
    return obj;
}

M781_GOBJMAN *fn_1_1B038(M781_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_B0 = man;
    fn_1_1C82C(&man->lists, &comp[4], &comp[5]);
    fn_1_1CE2C(&man->pre, &comp[2], &comp[3]);
    fn_1_1CE2C(&man->post, &comp[0], &comp[1]);
    return man;
}

M781_TREE *fn_1_1B0C4(M781_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C86C(map, map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M781_GOBJMAN *fn_1_1B148(M781_GOBJMAN *man, s16 del)
{
    if (man) {
        M781_TREENODE *it = man->lists.leftmost;
        M781_TREENODE *end = M781_TREE_END(&man->lists);
        while (it != end) {
            M781_LINKNODE *head = it->value;
            M781_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M781_LISTENER *obj = (M781_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M781_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1D490(head2, 0);
                fn_1_110A4(head2);
            }
            fn_1_16FC4(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1C86C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1C86C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1C26C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_B0 = NULL;
        }
        if (del > 0) {
            fn_1_110A4(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1B374(M781_GOBJMAN *man, M781_LISTENER *obj)
{
    M781_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1BDE8(&it, &man->lists, &id);
    if (it == M781_TREE_END(&man->lists)) {
        M781_LINKNODE *head = fn_1_10FA4(sizeof(M781_LINKNODE));
        M781_TREEPAIR pair;
        M781_INSRESULT result;
        if (head) {
            fn_1_1D484(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1C6D8(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1D548(&obj->node, it->value);
}

void fn_1_1B45C(M781_LINKNODE *node)
{
    M781_LISTENER *obj = (M781_LISTENER *)node;
    ((void (*)(M781_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1B490(M781_GOBJMAN *man, M781_TREEPAIR *pair)
{
    s32 id = pair->key;
    M781_TREENODE *it;
    if (fn_1_1BA48(id)) {
        fn_1_1C160(&it, &man->pre, &id);
        if (it != M781_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1BEF4(&man->pre, &id)->value)();
        }
        fn_1_1D2D4(pair->value, fn_1_1B45C);
        fn_1_1C160(&it, &man->post, &id);
        if (it != M781_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1BEF4(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1B5FC(void)
{
    M781_GOBJMAN *man = lbl_1_bss_B0;
    M781_TREENODE *it = man->lists.leftmost;
    M781_TREENODE *end = M781_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1B490(man, (M781_TREEPAIR *)&it->key);
        fn_1_16FC4(&it);
    }
}

static inline void M781_HookSet(M781_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1C01C(map, &id);
    }
    else {
        M781_TREENODE *it;
        fn_1_1C160(&it, map, &id);
        if (it == M781_TREE_END(map)) {
            M781_TREEPAIR pair;
            M781_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1CCD8(&result, map, &pair);
        }
        else {
            fn_1_1BEF4(map, &id)->value = func;
        }
    }
}

void fn_1_1B7AC(s32 id, void (*func)(void))
{
    M781_HookSet(&lbl_1_bss_B0->pre, id, func);
}

void fn_1_1B8B4(s32 id, void (*func)(void))
{
    M781_HookSet(&lbl_1_bss_B0->post, id, func);
}

static inline M781_LINKNODE *M781_ListGet(s32 id)
{
    M781_GOBJMAN *man = lbl_1_bss_B0;
    M781_TREENODE *it;
    fn_1_1BDE8(&it, &man->lists, &id);
    if (it == M781_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M781_LINKNODE *fn_1_1B9BC(s32 id)
{
    return M781_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1BA48(s32 id)
{
    M781_LINKNODE *head = M781_ListGet(id);
    M781_LINKNODE *node;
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
void fn_1_1BB3C(s32 id, M781_VECTOR *out)
{
    M781_LINKNODE *head;
    M781_LINKNODE *node;
    out->size = 0;
    head = M781_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            M781_VectorInsert(out, (void **)out->data + out->size, 1, &node, sizeof(void *), 0x1FFFFFFF);
        }
    }
}

M781_TREE *fn_1_1BC6C(M781_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C86C(map, map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

M781_TREE *fn_1_1BCE8(M781_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C26C(map, map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

M781_TREE *fn_1_1BD6C(M781_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C26C(map, map->root);
        }
        if (del > 0) {
            fn_1_110A4(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M781_MapFindS32(M781_TREENODE **result, M781_TREE *map, s32 *key)
{
    M781_TREENODE *node = map->root;
    M781_TREENODE *lower = M781_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M781_TREE_END(map) || *key < (s32)lower->key) {
        *result = M781_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M781_TREENODE *M781_MapInsertPosS32(M781_TREE *map, s32 key, M781_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M781_TREENODE *found = NULL;
    M781_TREENODE *parent = M781_TREE_END(map);
    M781_TREENODE *node = map->root;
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

void fn_1_1BDE8(M781_TREENODE **result, M781_TREE *map, s32 *key)
{
    M781_MapFindS32(result, map, key);
}

/* operator[] */
M781_TREEPAIR *fn_1_1BEF4(M781_TREE *map, s32 *key)
{
    M781_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M781_TREENODE *found = M781_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M781_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M781_TREEPAIR *)&fn_1_1CFD4(map, parent, left, leftmost, &pair)->key;
    }
    return (M781_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1C01C(M781_TREE *map, s32 *key)
{
    M781_TREENODE *it;
    M781_MapFindS32(&it, map, key);
    if (it == M781_TREE_END(map)) {
        return 0;
    }
    fn_1_1D13C(map, &it);
    return 1;
}

void fn_1_1C160(M781_TREENODE **result, M781_TREE *map, s32 *key)
{
    M781_MapFindS32(result, map, key);
}


void fn_1_1C26C(M781_TREE *map, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_1C26C(map, node->left);
    }
    if (node->right) {
        fn_1_1C26C(map, node->right);
    }
    fn_1_110A4(node);
}

void *fn_1_1C6CC(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1C6D4(void *tree)
{
    return tree;
}

void fn_1_1C6D8(M781_INSRESULT *result, M781_TREE *map, M781_TREEPAIR *pair)
{
    M781_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M781_TREENODE *found = M781_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CE6C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1C82C(M781_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M781_TREE_END(map);
}

void fn_1_1C86C(M781_TREE *map, M781_TREENODE *node)
{
    if (node->left) {
        fn_1_1C86C(map, node->left);
    }
    if (node->right) {
        fn_1_1C86C(map, node->right);
    }
    fn_1_110A4(node);
}

void *fn_1_1CCCC(void *tree)
{
    return (u8 *)tree + sizeof(void *);
}

void *fn_1_1CCD4(void *tree)
{
    return tree;
}

void fn_1_1CCD8(M781_INSRESULT *result, M781_TREE *map, M781_TREEPAIR *pair)
{
    M781_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M781_TREENODE *found = M781_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CFD4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1CE2C(M781_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M781_TREE_END(map);
}

static inline M781_TREENODE *M781_MapNodeNew(M781_TREE *map, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair)
{
    M781_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M781_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10FA4(sizeof(M781_TREENODE));
    if (node == NULL) {
        fprintf(M781_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M781_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M781_TREENODE *fn_1_1CE6C(M781_TREE *map, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair)
{
    return M781_MapNodeNew(map, parent, left, leftmost, pair);
}

M781_TREENODE *fn_1_1CFD4(M781_TREE *map, M781_TREENODE *parent, u8 left, u8 leftmost, M781_TREEPAIR *pair)
{
    return M781_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1D13C(M781_TREE *map, M781_TREENODE **it)
{
    M781_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M781_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_18D0C(node, map->root);
    fn_1_110A4(node);
    map->size--;
}

void *fn_1_1D278(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_B0 = NULL;
        if (del > 0) {
            fn_1_110A4(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1D2D4(M781_LINKNODE *list, void (*func)(M781_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M781_LINKNODE tmp;
        fn_1_1D484(&tmp);
        fn_1_1D578(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M781_LINKNODE *node = tmp.next;
            fn_1_1D4F4(node);
            fn_1_1D548(node, list);
            func(node);
        }
        fn_1_1D490(&tmp, 0);
    }
}

M781_LINKNODE *fn_1_1D3C4(M781_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D490(node, 0);
        if (del > 0) {
            fn_1_110A4(node);
        }
    }
    return node;
}

void fn_1_1D41C(void *alloc) { }
void fn_1_1D420(void *alloc) { }
void fn_1_1D424(void *alloc) { }
void fn_1_1D428(void *alloc) { }

void fn_1_1D42C(void *alloc, void *ptr)
{
    fn_1_110A4(ptr);
}

void fn_1_1D454(void *alloc) { }

void fn_1_1D458(void *alloc, void *ptr)
{
    fn_1_110A4(ptr);
}

void fn_1_1D480(void *alloc) { }









void fn_1_1D484(M781_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M781_LINKNODE *fn_1_1D490(M781_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_110A4(node);
        }
    }
    return node;
}

void fn_1_1D4F4(M781_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1D518(M781_LINKNODE *node, M781_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1D548(M781_LINKNODE *node, M781_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1D578(M781_LINKNODE *src, M781_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M781_LINKNODE *first = src->next;
        M781_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1D600(M781_LINKNODE *list, u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M781_LINKNODE *node;
        M781_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1D6B8(comp, list->next);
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
M781_LINKNODE *fn_1_1D6B8(u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *), M781_LINKNODE *list)
{
    M781_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1DD60(&list);
    list = fn_1_1D6B8(comp, list);
    second = fn_1_1D6B8(comp, second);
    return fn_1_1DDB4(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M781_LINKNODE *fn_1_1DD60(M781_LINKNODE **list)
{
    M781_LINKNODE *fast = *list;
    M781_LINKNODE *second;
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

M781_LINKNODE *fn_1_1DDB4(u8 (*comp)(M781_LINKNODE *, M781_LINKNODE *), M781_LINKNODE *a, M781_LINKNODE *b)
{
    M781_LINKNODE head;
    M781_LINKNODE *tail = &head;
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

M781_MGCORE *lbl_1_bss_C;
u8 lbl_1_bss_124;
u8 lbl_1_bss_125;
s32 lbl_1_bss_11C;

void *lbl_1_data_1280[6] = { NULL, NULL, fn_1_1DEE4, NULL, fn_1_1E998, NULL };


#define M781_GW_MGNO (GwSystem.mgNo)

M781_MGCORE *fn_1_1DE60(M781_MGCORE *core)
{
    s32 i;
    lbl_1_bss_C = core;
    core->vtbl = lbl_1_data_1280;
    core->timer = 0;
    core->retVal = 1;
    fn_1_25BFC();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M781_MGCORE *fn_1_1DEE4(M781_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1280;
        if (MgDataTbl[M781_GW_MGNO].type != 3) {
            M781_MGCORE *cur = lbl_1_bss_C;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(player) & 3].mgCoinBonus = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_110A4(core);
        }
    }
    return core;
}

void fn_1_1DFEC(M781_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M781_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E0EC);
}

void fn_1_1E070(M781_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M781_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E0EC);
}

/* Leave the music playing on exit. */
void fn_1_1E0D8(void)
{
    lbl_1_bss_125 = 1;
}

void fn_1_1E0EC(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1E7A8();
        if (!lbl_1_bss_125) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1E1FC;
    }
    else {
        fn_1_1E190(lbl_1_bss_C);
    }
}

static inline u8 M781_CoreUpdate(M781_MGCORE *core)
{
    u8 done;
    ((void (*)(M781_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1E190(M781_MGCORE *core)
{
    return M781_CoreUpdate(core);
}

void fn_1_1E1FC(OMOBJ *obj)
{
    M781_MGCORE *core = lbl_1_bss_C;
    if (WipeCheckEnd()) {
        M781_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M781_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M781_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_124) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1E2F8(s32 player)
{
    s32 *players = lbl_1_bss_C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1E36C(s32 player)
{
    s32 *players = lbl_1_bss_C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1E3E0(void)
{
    M781_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1E440(void)
{
    M781_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1E4A0(void)
{
    M781_MGCORE *core = lbl_1_bss_C;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1E51C(void)
{
    M781_MGCORE *core = lbl_1_bss_C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_11C;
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

void fn_1_1E6FC(s32 mes)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        M781_MGCORE *core = lbl_1_bss_C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1E77C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1E7A8(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1E7D4(void)
{
    lbl_1_bss_124 = 1;
    omSysExitReq = 1;
}

void fn_1_1E7F8(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1E7FC(M781_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_25DD0(thread, 0);
    }
}

void fn_1_1E85C(M781_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_25DD0(thread, 0);
    }
}

void *fn_1_1E8BC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_110A4(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_118;
s32 lbl_1_bss_120;

void fn_1_1E918(void)
{
    lbl_1_bss_118 = fn_1_F4(2);
    lbl_1_bss_11C = fn_1_E0(3.5);
    lbl_1_bss_120 = fn_1_E0(3.5);
}

void fn_1_1E998(M781_MGCORE *core) { }






/* math.h's sqrt (four Newton steps), written out so the argument is re-evaluated each time
 * as the target does. */
extern int __float_nan[];
extern int __float_huge[];

/* The rotation (quaternion x, y, z, w) taking direction from onto direction to:
 * w = s / 2 and xyz = (from x to) / s with s = sqrt(2 + 2 (from . to)). */
void fn_1_1E99C(M781_QUAT *q, HuVecF *from, HuVecF *to)
{
    HuVecF axis;
    HuVecF b;
    HuVecF a;
    float dot;
    double s;
    double inv;

    PSVECNormalize(from, &a);
    PSVECNormalize(to, &b);
    dot = PSVECDotProduct(&a, &b);
    if (2.0 + 2.0 * dot > 0.0) {
        double guess = __frsqrte(2.0 + 2.0 * dot);
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        s = (2.0 + 2.0 * dot) * guess;
    }
    else if (0.0 == 2.0 + 2.0 * dot) {
        s = 0.0;
    }
    else if (2.0 + 2.0 * dot != 0.0) {
        s = *(float *)__float_nan;
    }
    else {
        s = *(float *)__float_huge;
    }
    q->w = s * 0.5;
    inv = 1.0 / s;
    PSVECCrossProduct(&a, &b, &axis);
    q->x = axis.x * inv;
    q->y = axis.y * inv;
    q->z = axis.z * inv;
}

u8 lbl_1_bss_128;
u8 lbl_1_bss_129;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M781_ModelAttrInit(M781_MODEL *model)
{
    if (lbl_1_bss_128) {
        fn_1_1F2BC(model, 0x4000);
    }
    if (lbl_1_bss_129) {
        fn_1_1F2BC(model, 0x40000040);
        fn_1_1F2BC(model, 0x40000001);
    }
}

void fn_1_1ECF8(M781_MODEL *model)
{
    M781_ModelAttrInit(model);
}

M781_MODEL *fn_1_1ED74(M781_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M781_ModelAttrInit(model);
    return model;
}


M781_MODEL *fn_1_1EE10(M781_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1EE54(model, dataNum);
    return model;
}

void fn_1_1EE54(M781_MODEL *model, u32 dataNum)
{
    fn_1_1F274(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M781_ModelAttrInit(model);
}

M781_MODEL *fn_1_1EEF4(M781_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M781_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1EF90(s32 type)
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

M781_MODEL *fn_1_1EFFC(M781_MODEL *model, s32 charNo, s32 type)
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
    M781_ModelAttrInit(model);
    return model;
}

M781_MODEL *fn_1_1F110(M781_MODEL *model, M781_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M781_ModelAttrInit(model);
    return model;
}

M781_MODEL *fn_1_1F1C0(M781_MODEL *model, M781_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M781_ModelAttrInit(model);
    return model;
}

void fn_1_1F274(M781_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1F2BC(M781_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F2F4(M781_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F32C(M781_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F360(M781_MODEL *model, M781_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F3DC(M781_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F424(M781_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1F46C(M781_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1F4B4(M781_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1F4FC(M781_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1F54C(M781_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1F588(M781_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1F5D0(M781_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1F618(M781_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1F650(M781_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1F688(M781_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1F6C0(M781_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1F70C(M781_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1F774(M781_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1F7B8(M781_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1F7FC(M781_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1F81C(M781_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1F83C(M781_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1F8A4(M781_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1F8E8(M781_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M781_ModelObjNames(M781_MODEL *model, M781_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_7058(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1F934(M781_MODEL *model, M781_VECTOR *out)
{
    M781_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1F9E0(M781_MODEL *model, M781_VECTOR *out, char *exclude)
{
    M781_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_12E48(&names, 1, &exclude);
    fn_1_1FB98(model, out, &names);
    if (names.data) {
        fn_1_110A4(names.data);
    }
}

M781_VECTOR *fn_1_1FA78(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_1FB0C(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1FB98(M781_MODEL *model, M781_VECTOR *out, M781_VECTOR *exclude)
{
    u32 i;
    M781_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_20920(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1FD14(M781_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M781_OBJ_SCALE(obj) (&(obj)->mesh.base.scale)

void fn_1_1FD44(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1FDA8(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1FE0C(M781_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_1FE3C(M781_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1FE6C(M781_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1FEA4(M781_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1FED4(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1FF38(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1FF98(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1FFF8(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M781_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_2008C(M781_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M781_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_20120(M781_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_20170(M781_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_201A8(M781_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_201E0(M781_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_20218(M781_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_20290(M781_MODEL *model)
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

float fn_1_20314(M781_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_20348(M781_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_2037C(M781_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_203B0(M781_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_203E4(M781_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_20418(M781_MODEL *model, float speed, u8 perSecond)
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

void fn_1_20520(M781_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_205C0(M781_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_20628(M781_MODEL *model)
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

u8 fn_1_20750(M781_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_20794(M781_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_207C4(M781_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_207F4(M781_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_20834(M781_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_20874(M781_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_208A4(M781_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_208F8(void)
{
    lbl_1_bss_128 = 1;
}

void fn_1_2090C(void)
{
    lbl_1_bss_129 = 1;
}




















/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

/* vector<char *>::erase(pos) (m777 had it in game.c as fn_1_2CC8). */
char **fn_1_20920(M781_VECTOR *vec, char **pos)
{
    size_t *end = (size_t *)vec->data + vec->size;
    size_t *dst;
    size_t *src;
    if (end - (size_t *)pos - 1) {
        dst = (size_t *)pos;
        for (src = (size_t *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

void fn_1_209B0(M781_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_20A24(M781_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M781_MTNext(M781_MT *mt)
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

u32 fn_1_20BE8(M781_MT *mt)
{
    return M781_MTNext(mt);
}

s32 fn_1_20D74(M781_MT *mt)
{
    return M781_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_20F0C(M781_MT *mt)
{
    return 2.3283064e-10f * (float)M781_MTNext(mt);
}

/* [0, 1) */
float fn_1_210D0(M781_MT *mt)
{
    return 2.3283064e-10f * (float)M781_MTNext(mt);
}

/* (0, 1) */
float fn_1_21294(M781_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M781_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_21468(M781_MT *mt)
{
    u32 a = M781_MTNext(mt) >> 5;
    u32 b = M781_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_217E0(M781_MT *mt)
{
    return 1.1920929e-07f * (float)(M781_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M781_PlayerPad(M781_PLAYER *player)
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

M781_MT lbl_1_bss_130;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_12EA = 0;

u8 lbl_1_data_12E8 = TRUE;

/* The plane through three points: normal (a - b) x (b - c), then fn_1_21A34. */
void fn_1_219B0(M781_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c)
{
    HuVecF ab;
    HuVecF bc;
    PSVECSubtract(a, b, &ab);
    PSVECSubtract(b, c, &bc);
    PSVECCrossProduct(&ab, &bc, &plane->n);
    fn_1_21A34(plane, &plane->n, a);
}

/* The plane with the given normal through point: n = normalize(normal), d = -(n . point). */
void fn_1_21A34(M781_PLANE *plane, HuVecF *normal, HuVecF *point)
{
    float d;
    PSVECNormalize(normal, &plane->n);
    d = PSVECDotProduct(&plane->n, point);
    plane->d = -d;
}

M781_PLAYER *fn_1_21A90(M781_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_21B50(player, playerNo);
    fn_1_1460C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M781_PLAYER *fn_1_21AF8(M781_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_147A8(&player->chr, 0);
        if (del > 0) {
            fn_1_110A4(player);
        }
    }
    return player;
}

void fn_1_21B50(M781_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_21B58(M781_PLAYER *player)
{
    s32 pad;
    if (fn_1_21BF8(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_21BC0(M781_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_21BDC(M781_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_21BF8(M781_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_21C24(M781_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_21C40(M781_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_12E8) {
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

BOOL fn_1_21D10(void)
{
    M781_VECTOR pads;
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
    fn_1_22AE8(&pads, 4, (u16 *)&lbl_1_data_12EA);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_22BE4(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_110A4(pads.data);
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
        fn_1_110A4(pads.data);
    }
    return result;
}

M781_VECTOR *fn_1_21EC8(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

M781_VECTOR *fn_1_21F5C(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

u16 fn_1_21FE8(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_22098(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_22148(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_221F8(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_222C0(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_22388(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_22450(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_22518(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_225E0(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_226A8(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_22754(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_22800(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_228AC(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_22958(M781_PLAYER *player)
{
    s32 pad = M781_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_22A04(M781_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_22A54(u8 on)
{
    lbl_1_data_12E8 = on;
}

M781_VECTOR *fn_1_22A64(M781_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_110A4(vec->data);
        }
        if (del > 0) {
            fn_1_110A4(vec);
        }
    }
    return vec;
}

void fn_1_22AE8(M781_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M781_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_10FA4(2 * (num * 2));
        if (data == NULL) {
            fprintf(M781_STDERR, "Memory allocation failure");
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

void fn_1_22BE4(M781_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M781_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_22F94(u32 seed)
{
    fn_1_209B0(&lbl_1_bss_130, seed);
}

s32 fn_1_22FC4(void)
{
    return fn_1_20D74(&lbl_1_bss_130);
}

/* [0, max) */
s32 fn_1_22FEC(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_20D74(&lbl_1_bss_130) % max;
    }
    return value;
}

float fn_1_23048(void)
{
    return fn_1_217E0(&lbl_1_bss_130);
}

float fn_1_23070(float max)
{
    return max * fn_1_21468(&lbl_1_bss_130);
}

float fn_1_230A8(float min, float max)
{
    return min + (max - min) * fn_1_20F0C(&lbl_1_bss_130);
}

void fn_1_230F8(void)
{
    fn_1_209B0(&lbl_1_bss_130, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
