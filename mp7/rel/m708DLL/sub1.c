#include "REL/m708DLL.h"

/* sub1.cpp: a row of icons on a score box, num of them, value lit (a lives or stars meter). */

const double lbl_1_rodata_C10 = 4.0;
const char lbl_1_rodata_C18[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_C50[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

M708_ICONROW * fn_1_225F8(M708_ICONROW *row, s16 del);
M708_ICONROW * fn_1_23A1C(void *sub, s16 del);
void *lbl_1_data_1460[7] = { NULL, NULL, fn_1_225F8, fn_1_22C60, NULL, NULL, fn_1_23A1C };

/* The most icons a vector can hold (0xFFFFFFFF / sizeof(M708_ICON)). */
#define M708_ICON_MAX 0x1999999

static inline void M708_IconRowInit(M708_ICONROW *row, s32 num)
{
    M708_VECTOR *vec;
    row->listener.vtbl = lbl_1_data_1460;
    row->box.vtbl = lbl_1_data_1460 + 4;
    vec = &row->icons;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    row->num = num;
}

M708_ICONROW *fn_1_2216C(M708_ICONROW *row, s32 num, u32 *dataNums)
{
    fn_1_1619C(&row->listener, 0x3EC);
    fn_1_21814(&row->box, num * 24, 48);
    M708_IconRowInit(row, num);
    fn_1_22464(row, num, dataNums);
    return row;
}

M708_VECTOR *fn_1_22224(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_23958(vec, 0);
        }
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_VECTOR *fn_1_22284(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_23958(vec, 0);
        if (del > 0) {
            fn_1_C444(vec);
        }
    }
    return vec;
}

M708_ICONROW *fn_1_222DC(M708_ICONROW *row, s32 num, s32 charNo, u32 *dataNums)
{
    fn_1_1619C(&row->listener, 0x3EC);
    fn_1_218D0(&row->box, num * 24, 48, charNo);
    M708_IconRowInit(row, num);
    fn_1_22464(row, num, dataNums);
    return row;
}

M708_ICONROW *fn_1_2239C(M708_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums)
{
    fn_1_1619C(&row->listener, 0x3EC);
    fn_1_21984(&row->box, num * 24, 48, charTbl, charNum);
    M708_IconRowInit(row, num);
    fn_1_22464(row, num, dataNums);
    return row;
}

/* Makes the num icons: each a dark back (dataNums[0]) and a lit front (dataNums[1]). */
void fn_1_22464(M708_ICONROW *row, s32 num, u32 *dataNums)
{
    M708_ICON icon;
    M708_ICON *ip;
    s32 i;

    row->value = 0;
    ip = &icon;
    fn_1_24168(&ip->spr[0], dataNums == NULL ? MP7_DATANUM(0xBA000E) : dataNums[0], 0);
    fn_1_24168(&ip->spr[1], dataNums == NULL ? MP7_DATANUM(0xBA000F) : dataNums[1], 1);
    fn_1_24824(&icon.spr[0], 4.0f);
    fn_1_2483C(&icon.spr[0], 0.0f, 0.0f);
    fn_1_2368C(&row->icons, num);
    fn_1_238D8(&row->icons);
    for (i = 0; i < num; i++) {
        M708_ICON *end = (M708_ICON *)row->icons.data + row->icons.size;
        fn_1_22D4C(&row->icons, end, 1, &icon);
    }
    fn_1_24544(&icon.spr[1], -1);
    fn_1_24544(&icon.spr[0], -1);
}

M708_ICON *fn_1_22594(M708_ICON *icon, s16 del)
{
    if (icon) {
        fn_1_24544(&icon->spr[1], -1);
        fn_1_24544(&icon->spr[0], -1);
        if (del > 0) {
            fn_1_C444(icon);
        }
    }
    return icon;
}

M708_ICONROW *fn_1_225F8(M708_ICONROW *row, s16 del)
{
    if (row) {
        row->listener.vtbl = lbl_1_data_1460;
        row->box.vtbl = lbl_1_data_1460 + 4;
        if (&row->icons && &row->icons) {
            fn_1_23958(&row->icons, 0);
        }
        fn_1_21B00(&row->box, 0);
        fn_1_16278(&row->listener, 0);
        if (del > 0) {
            fn_1_C444(row);
        }
    }
    return row;
}

s32 fn_1_2269C(M708_ICONROW *row)
{
    return row->value;
}

static inline M708_SPR2D *M708_IconFront(M708_ICONROW *row, s32 i)
{
    void **data = &row->icons.data;
    M708_ICON *icon = (M708_ICON *)*data + i;
    return &icon->spr[0];
}

/* Lights icons up to n (fading the changed ones), and returns the new count. */
static inline s32 M708_IconRowSet(M708_ICONROW *row, s32 n)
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
            fn_1_2483C(M708_IconFront(row, row->value + i), 1.0f, 0.5f);
        }
    }
    else if (diff < 0) {
        for (i = 1; i <= -diff; i++) {
            fn_1_2483C(M708_IconFront(row, row->value - i), 0.0f, 0.5f);
        }
    }
    row->value += diff;
    return row->value;
}

s32 fn_1_226A4(M708_ICONROW *row, s32 n)
{
    return M708_IconRowSet(row, n);
}

s32 fn_1_227D0(M708_ICONROW *row)
{
    return M708_IconRowSet(row, row->value + 1);
}

s32 fn_1_22900(M708_ICONROW *row)
{
    return M708_IconRowSet(row, row->value - 1);
}

/* Places the box at x, y and centres the icons in it. */
void fn_1_22A30(M708_ICONROW *row, float x, float y)
{
    float iy;
    float ofs;
    float ix;
    M708_ICON *it;
    M708_ICON *end;

    fn_1_21D00(&row->box, x, y);
    iy = fn_1_21B64(&row->box);
    ofs = (fn_1_21C90(&row->box) - row->num * 24) * 0.5;
    it = (M708_ICON *)row->icons.data;
    end = (M708_ICON *)row->icons.data + row->icons.size;
    ix = 12.0f + (ofs + fn_1_21B6C(&row->box));
    for (; it != end; it++) {
        fn_1_2480C(&it->spr[0], ix, iy);
        fn_1_2480C(&it->spr[1], ix, iy);
        fn_1_24818(&it->spr[0], 24.0f, 24.0f);
        fn_1_24818(&it->spr[1], 24.0f, 24.0f);
        ix += 24.0f;
    }
}

BOOL fn_1_22BC0(M708_ICONROW *row)
{
    return row->value >= row->num;
}

BOOL fn_1_22BDC(M708_ICONROW *row)
{
    return row->value <= 0;
}

/* Shows every sprite. */
void fn_1_22BF0(void)
{
    fn_1_248F4(1.0f, 0.2f);
}

/* Hides every sprite. */
void fn_1_22C28(void)
{
    fn_1_248F4(0.0f, 0.2f);
}

/* Follows the global fade, and pops each icon down to size as it lights. */
void fn_1_22C60(M708_ICONROW *row)
{
    s32 i;

    fn_1_220F8(&row->box, fn_1_249A8());
    for (i = 0; i < row->num; i++) {
        M708_SPR2D *spr = M708_IconFront(row, i);
        float t = fn_1_24698(spr);
        float scale = (1.0 - t) * lbl_1_rodata_C10 + t * 1.0;
        fn_1_24824(spr, scale);
    }
}

static inline void M708_IconCopy(M708_ICON *dst, M708_ICON *src)
{
    if (dst) {
        fn_1_24330(&dst->spr[0], &src->spr[0]);
        fn_1_24330(&dst->spr[1], &src->spr[1]);
    }
}

static inline void M708_IconDestroy(M708_ICON *icon)
{
    if (icon) {
        fn_1_24544(&icon->spr[1], -1);
        fn_1_24544(&icon->spr[0], -1);
    }
}

/* vector<M708_ICON>::insert(pos, num, *value) */
void fn_1_22D4C(M708_VECTOR *vec, M708_ICON *pos, u32 num, M708_ICON *value)
{
    M708_ICON *data;
    M708_ICON *end;
    u32 index;
    u32 i;

    if (num == 0) {
        return;
    }
    if (num > M708_ICON_MAX || vec->size > M708_ICON_MAX - num) {
        fprintf(M708_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    data = (M708_ICON *)vec->data;
    index = pos - data;
    if (vec->size + num <= vec->cap) {
        M708_ICON tmp = *value;
        end = data + vec->size;
        /* make room: copy-construct the tail past the end, then move the rest up */
        for (i = vec->size; i > index; i--) {
            if (i - 1 + num >= vec->size) {
                M708_IconCopy(&data[i - 1 + num], &data[i - 1]);
            }
            else {
                data[i - 1 + num] = data[i - 1];
            }
        }
        for (i = 0; i < num; i++) {
            if (index + i >= vec->size) {
                M708_IconCopy(&data[index + i], &tmp);
            }
            else {
                data[index + i] = tmp;
            }
        }
        vec->size += num;
    }
    else {
        u32 newCap = vec->cap ? vec->cap : 1;
        M708_ICON *newData;
        M708_ICON *it;
        while (vec->size + num > newCap) {
            if (newCap < M708_ICON_MAX / 2) {
                newCap *= 2;
            }
            else {
                newCap = M708_ICON_MAX;
            }
        }
        newData = fn_1_C344(newCap * sizeof(M708_ICON));
        if (newData == NULL) {
            fprintf(M708_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        for (i = 0; i < index; i++) {
            M708_IconCopy(&newData[i], &data[i]);
        }
        for (i = 0; i < num; i++) {
            M708_IconCopy(&newData[index + i], value);
        }
        for (i = index; i < vec->size; i++) {
            M708_IconCopy(&newData[i + num], &data[i]);
        }
        end = data + vec->size;
        for (it = end; it > data;) {
            it--;
            M708_IconDestroy(it);
        }
        if (data) {
            fn_1_C444(data);
        }
        vec->data = newData;
        vec->size += num;
        vec->cap = newCap;
    }
}

/* vector<M708_ICON>::reserve(num) */
void fn_1_2368C(M708_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        M708_ICON *newData;
        M708_ICON *it;
        M708_ICON *src;
        M708_ICON *end;
        u32 size = 0;
        if (num > M708_ICON_MAX) {
            fprintf(M708_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        newData = fn_1_C344(num * sizeof(M708_ICON));
        if (newData == NULL) {
            fprintf(M708_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        it = newData;
        src = (M708_ICON *)vec->data;
        end = (M708_ICON *)vec->data + vec->size;
        for (; src < end; src++, it++) {
            M708_IconCopy(it, src);
            size++;
        }
        {
            void *oldData = vec->data;
            u32 oldSize = vec->size;
            vec->data = newData;
            vec->size = size;
            vec->cap = num;
            for (it = (M708_ICON *)oldData + oldSize; it > (M708_ICON *)oldData;) {
                it--;
                M708_IconDestroy(it);
            }
            if (oldData) {
                fn_1_C444(oldData);
            }
        }
    }
}

/* vector<M708_ICON>::clear() */
void fn_1_238D8(M708_VECTOR *vec)
{
    M708_ICON *data = (M708_ICON *)vec->data;
    M708_ICON *it = data + vec->size;

    while (it > data) {
        it--;
        M708_IconDestroy(it);
    }
    vec->size = 0;
}

M708_VECTOR *fn_1_23958(M708_VECTOR *vec, s16 del)
{
    if (vec) {
        M708_ICON *data = (M708_ICON *)vec->data;
        M708_ICON *it = data + vec->size;
        while (it > data) {
            it--;
            M708_IconDestroy(it);
        }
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


M708_ICONROW * fn_1_23A1C(void *sub, s16 del)
{
    return fn_1_225F8((M708_ICONROW *)((u8 *)sub - offsetof(M708_ICONROW, box)), del);
}
