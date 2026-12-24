#include "REL/m779DLL.h"

/* sub1.cpp: a row of icons on a score box, num of them, value lit (a lives or stars meter). */

const double lbl_1_rodata_C10 = 4.0;
const char lbl_1_rodata_C18[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_C50[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

void fn_1_28070(void *hook, s16 del);
void *lbl_1_data_918[7] = { NULL, NULL, fn_1_26C4C, fn_1_272B4, NULL, NULL, fn_1_28070 };

/* The most icons a vector can hold (0xFFFFFFFF / sizeof(M779_ICON)). */
#define M779_ICON_MAX 0x1999999

static inline void M779_IconRowInit(M779_ICONROW *row, s32 num)
{
    M779_VECTOR *vec;
    row->listener.vtbl = lbl_1_data_918;
    row->box.vtbl = lbl_1_data_918 + 4;
    vec = &row->icons;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    row->num = num;
}

M779_ICONROW *fn_1_267C0(M779_ICONROW *row, s32 num, u32 *dataNums)
{
    fn_1_1C718(&row->listener, 0x3EC);
    fn_1_25E68(&row->box, num * 24, 48);
    M779_IconRowInit(row, num);
    fn_1_26AB8(row, num, dataNums);
    return row;
}

M779_VECTOR *fn_1_26878(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_27FAC(vec, 0);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_268D8(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_27FAC(vec, 0);
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_ICONROW *fn_1_26930(M779_ICONROW *row, s32 num, s32 charNo, u32 *dataNums)
{
    fn_1_1C718(&row->listener, 0x3EC);
    fn_1_25F24(&row->box, num * 24, 48, charNo);
    M779_IconRowInit(row, num);
    fn_1_26AB8(row, num, dataNums);
    return row;
}

M779_ICONROW *fn_1_269F0(M779_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums)
{
    fn_1_1C718(&row->listener, 0x3EC);
    fn_1_25FD8(&row->box, num * 24, 48, charTbl, charNum);
    M779_IconRowInit(row, num);
    fn_1_26AB8(row, num, dataNums);
    return row;
}

/* Makes the num icons: each a dark back (dataNums[0]) and a lit front (dataNums[1]). */
void fn_1_26AB8(M779_ICONROW *row, s32 num, u32 *dataNums)
{
    M779_ICON icon;
    M779_ICON *ip;
    s32 i;

    row->value = 0;
    ip = &icon;
    fn_1_287BC(&ip->spr[0], dataNums == NULL ? MP7_DATANUM(0xBA000E) : dataNums[0], 0);
    fn_1_287BC(&ip->spr[1], dataNums == NULL ? MP7_DATANUM(0xBA000F) : dataNums[1], 1);
    fn_1_28E78(&icon.spr[0], 4.0f);
    fn_1_28E90(&icon.spr[0], 0.0f, 0.0f);
    fn_1_27CE0(&row->icons, num);
    fn_1_27F2C(&row->icons);
    for (i = 0; i < num; i++) {
        M779_ICON *end = (M779_ICON *)row->icons.data + row->icons.size;
        fn_1_273A0(&row->icons, end, 1, &icon);
    }
    fn_1_28B98(&icon.spr[1], -1);
    fn_1_28B98(&icon.spr[0], -1);
}

M779_ICON *fn_1_26BE8(M779_ICON *icon, s16 del)
{
    if (icon) {
        fn_1_28B98(&icon->spr[1], -1);
        fn_1_28B98(&icon->spr[0], -1);
        if (del > 0) {
            fn_1_13A6C(icon);
        }
    }
    return icon;
}

M779_ICONROW *fn_1_26C4C(M779_ICONROW *row, s16 del);
void fn_1_28070(void *hook, s16 del)
{
    fn_1_26C4C((M779_ICONROW *)((u8 *)hook - offsetof(M779_ICONROW, box)), del);
}

M779_ICONROW *fn_1_26C4C(M779_ICONROW *row, s16 del)
{
    if (row) {
        row->listener.vtbl = lbl_1_data_918;
        row->box.vtbl = lbl_1_data_918 + 4;
        if (&row->icons && &row->icons) {
            fn_1_27FAC(&row->icons, 0);
        }
        fn_1_26154(&row->box, 0);
        fn_1_1C7F4(&row->listener, 0);
        if (del > 0) {
            fn_1_13A6C(row);
        }
    }
    return row;
}

s32 fn_1_26CF0(M779_ICONROW *row)
{
    return row->value;
}

static inline M779_SPR2D *M779_IconFront(M779_ICONROW *row, s32 i)
{
    void **data = &row->icons.data;
    M779_ICON *icon = (M779_ICON *)*data + i;
    return &icon->spr[0];
}

/* Lights icons up to n (fading the changed ones), and returns the new count. */
static inline s32 M779_IconRowSet(M779_ICONROW *row, s32 n)
{
    s32 num = row->num;
    s32 target;
    s32 diff;
    s32 i;

    if (n < 0) {
        target = 0;
    }
    else if (n > num) {
        target = num;
    }
    else {
        target = n;
    }
    diff = target - row->value;
    if (diff > 0) {
        for (i = 0; i < diff; i++) {
            fn_1_28E90(M779_IconFront(row, row->value + i), 1.0f, 0.5f);
        }
    }
    else if (diff < 0) {
        for (i = 1; i <= -diff; i++) {
            fn_1_28E90(M779_IconFront(row, row->value - i), 0.0f, 0.5f);
        }
    }
    row->value += diff;
    return row->value;
}

s32 fn_1_26CF8(M779_ICONROW *row, s32 n)
{
    return M779_IconRowSet(row, n);
}

s32 fn_1_26E24(M779_ICONROW *row)
{
    return M779_IconRowSet(row, row->value + 1);
}

s32 fn_1_26F54(M779_ICONROW *row)
{
    return M779_IconRowSet(row, row->value - 1);
}

/* Places the box at x, y and centres the icons in it. */
void fn_1_27084(M779_ICONROW *row, float x, float y)
{
    float iy;
    float ofs;
    float ix;
    M779_ICON *it;
    M779_ICON *end;

    fn_1_26354(&row->box, x, y);
    iy = fn_1_261B8(&row->box);
    ofs = (fn_1_262E4(&row->box) - row->num * 24) * 0.5;
    it = (M779_ICON *)row->icons.data;
    end = (M779_ICON *)row->icons.data + row->icons.size;
    ix = 12.0f + (ofs + fn_1_261C0(&row->box));
    for (; it != end; it++) {
        fn_1_28E60(&it->spr[0], ix, iy);
        fn_1_28E60(&it->spr[1], ix, iy);
        fn_1_28E6C(&it->spr[0], 24.0f, 24.0f);
        fn_1_28E6C(&it->spr[1], 24.0f, 24.0f);
        ix += 24.0f;
    }
}

BOOL fn_1_27214(M779_ICONROW *row)
{
    return row->value >= row->num;
}

BOOL fn_1_27230(M779_ICONROW *row)
{
    return row->value <= 0;
}

/* Shows every sprite. */
void fn_1_27244(void)
{
    fn_1_28F48(1.0f, 0.2f);
}

/* Hides every sprite. */
void fn_1_2727C(void)
{
    fn_1_28F48(0.0f, 0.2f);
}

/* Follows the global fade, and pops each icon down to size as it lights. */
void fn_1_272B4(M779_ICONROW *row)
{
    s32 i;

    fn_1_2674C(&row->box, fn_1_28FFC());
    for (i = 0; i < row->num; i++) {
        M779_SPR2D *spr = M779_IconFront(row, i);
        float t = fn_1_28CEC(spr);
        float scale = (1.0 - t) * lbl_1_rodata_C10 + t * 1.0;
        fn_1_28E78(spr, scale);
    }
}

static inline void M779_IconCopy(M779_ICON *dst, M779_ICON *src)
{
    if (dst) {
        fn_1_28984(&dst->spr[0], &src->spr[0]);
        fn_1_28984(&dst->spr[1], &src->spr[1]);
    }
}

static inline void M779_IconDestroy(M779_ICON *icon)
{
    if (icon) {
        fn_1_28B98(&icon->spr[1], -1);
        fn_1_28B98(&icon->spr[0], -1);
    }
}

/* vector<M779_ICON>::insert(pos, num, *value) */
void fn_1_273A0(M779_VECTOR *vec, M779_ICON *pos, u32 num, M779_ICON *value)
{
    M779_ICON *data;
    M779_ICON *end;
    u32 index;
    u32 i;

    if (num == 0) {
        return;
    }
    if (num > M779_ICON_MAX || vec->size > M779_ICON_MAX - num) {
        fprintf(M779_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    data = (M779_ICON *)vec->data;
    index = pos - data;
    if (vec->size + num <= vec->cap) {
        M779_ICON tmp = *value;
        end = data + vec->size;
        /* make room: copy-construct the tail past the end, then move the rest up */
        for (i = vec->size; i > index; i--) {
            if (i - 1 + num >= vec->size) {
                M779_IconCopy(&data[i - 1 + num], &data[i - 1]);
            }
            else {
                data[i - 1 + num] = data[i - 1];
            }
        }
        for (i = 0; i < num; i++) {
            if (index + i >= vec->size) {
                M779_IconCopy(&data[index + i], &tmp);
            }
            else {
                data[index + i] = tmp;
            }
        }
        vec->size += num;
    }
    else {
        u32 newCap = vec->cap ? vec->cap : 1;
        M779_ICON *newData;
        M779_ICON *it;
        while (vec->size + num > newCap) {
            if (newCap < M779_ICON_MAX / 2) {
                newCap *= 2;
            }
            else {
                newCap = M779_ICON_MAX;
            }
        }
        newData = fn_1_1396C(newCap * sizeof(M779_ICON));
        if (newData == NULL) {
            fprintf(M779_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        for (i = 0; i < index; i++) {
            M779_IconCopy(&newData[i], &data[i]);
        }
        for (i = 0; i < num; i++) {
            M779_IconCopy(&newData[index + i], value);
        }
        for (i = index; i < vec->size; i++) {
            M779_IconCopy(&newData[i + num], &data[i]);
        }
        end = data + vec->size;
        for (it = end; it > data;) {
            it--;
            M779_IconDestroy(it);
        }
        if (data) {
            fn_1_13A6C(data);
        }
        vec->data = newData;
        vec->size += num;
        vec->cap = newCap;
    }
}

/* vector<M779_ICON>::reserve(num) */
void fn_1_27CE0(M779_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        M779_ICON *newData;
        M779_ICON *it;
        M779_ICON *src;
        M779_ICON *end;
        u32 size = 0;
        if (num > M779_ICON_MAX) {
            fprintf(M779_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        newData = fn_1_1396C(num * sizeof(M779_ICON));
        if (newData == NULL) {
            fprintf(M779_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        it = newData;
        src = (M779_ICON *)vec->data;
        end = (M779_ICON *)vec->data + vec->size;
        for (; src < end; src++, it++) {
            M779_IconCopy(it, src);
            size++;
        }
        {
            void *oldData = vec->data;
            u32 oldSize = vec->size;
            vec->data = newData;
            vec->size = size;
            vec->cap = num;
            for (it = (M779_ICON *)oldData + oldSize; it > (M779_ICON *)oldData;) {
                it--;
                M779_IconDestroy(it);
            }
            if (oldData) {
                fn_1_13A6C(oldData);
            }
        }
    }
}

/* vector<M779_ICON>::clear() */
void fn_1_27F2C(M779_VECTOR *vec)
{
    M779_ICON *data = (M779_ICON *)vec->data;
    M779_ICON *it = data + vec->size;

    while (it > data) {
        it--;
        M779_IconDestroy(it);
    }
    vec->size = 0;
}

M779_VECTOR *fn_1_27FAC(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        M779_ICON *data = (M779_ICON *)vec->data;
        M779_ICON *it = data + vec->size;
        while (it > data) {
            it--;
            M779_IconDestroy(it);
        }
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

#ifdef __MWERKS__
asm void fn_1_28070(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_26C4C
}
#endif
