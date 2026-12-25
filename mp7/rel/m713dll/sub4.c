#include "REL/m713dll.h"

/* Memory and collision helpers (the collision part is m747's). */

/* operator new */
void *fn_1_A4EC(u32 size)
{
    void *p = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

/* operator new[] */
void *fn_1_A51C(u32 size)
{
    void *p = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

/* operator delete */
void fn_1_A54C(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_A574(void *p)
{
    HuMemDirectFree(p);
}

/* Sphere a against sphere b. */
u8 fn_1_A59C(M713_COLOBJ *a, M713_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}
/* Sphere a resting on box b: touches its edge and is not above it. */
u8 fn_1_A658(M713_COLOBJ *a, M713_COLOBJ *b)
{
    float diff;

    if (!fn_1_A8B0(a, b)) {
        return 0;
    }
    diff = (a->pos.y - a->end.x) - b->pos.y;
    if (0.0f < diff) {
        return 0;
    }
    return 1;
}

/* Is pos inside the circle of c (xz plane)? */
u8 fn_1_A6F0(HuVecF *pos, M713_COLOBJ *c)
{
    float dx = pos->x - c->pos.x;
    float dz = pos->z - c->pos.z;
    float radius = c->end.x;

    if (dx * dx + dz * dz > radius * radius) {
        return 0;
    }
    return 1;
}
static inline u8 M713_PointInCircle(HuVecF *pos, M713_COLOBJ *c)
{
    float dx = pos->x - c->pos.x;
    float dz = pos->z - c->pos.z;
    float radius = c->end.x;

    if (dx * dx + dz * dz > radius * radius) {
        return 0;
    }
    return 1;
}
void fn_1_A76C(HuVecF *in, HuVecF *out)
{
    float scale = 1.0f / sqrtf(in->x * in->x + in->z * in->z);

    out->x = in->x * scale;
    out->z = in->z * scale;
}

static inline void M713_Normalize(HuVecF *in, HuVecF *out)
{
    float scale = 1.0f / sqrtf(in->x * in->x + in->z * in->z);

    out->x = in->x * scale;
    out->z = in->z * scale;
}

static inline float M713_Fabsf(float x)
{
    return fabs(x);
}
/* Does circle a (xz plane) touch the box edge from b->pos to b->end? */
u8 fn_1_A8B0(M713_COLOBJ *a, M713_COLOBJ *b)
{
    float cross;
    HuVecF edge;
    HuVecF ofs;
    HuVecF normal;
    HuVecF dir;
    HuVecF diff;
    HuVecF near;
    float dist;

    if (M713_PointInCircle(&b->pos, a)) {
        return 1;
    }
    if (M713_PointInCircle(&b->end, a)) {
        return 1;
    }
    cross = 0.0f;
    edge.x = edge.y = edge.z = 0.0f;
    ofs.x = ofs.y = ofs.z = 0.0f;
    normal.x = normal.y = normal.z = 0.0f;
    dir.x = dir.y = dir.z = 0.0f;
    diff.x = diff.y = diff.z = 0.0f;
    near.x = near.y = near.z = 0.0f;
    edge.x = b->end.x - b->pos.x;
    edge.z = b->end.z - b->pos.z;
    ofs.x = a->pos.x - b->pos.x;
    ofs.z = a->pos.z - b->pos.z;
    cross = edge.x * ofs.z + edge.z * ofs.x;
    if (0.0f == cross) {
        near.x = a->pos.x;
        near.z = a->pos.z;
    }
    else {
        normal.x = edge.z * cross;
        normal.z = -(edge.x * cross);
        M713_Normalize(&normal, &dir);
        diff.x = b->pos.x - a->pos.x;
        diff.z = b->pos.z - a->pos.z;
        dist = M713_Fabsf(dir.x * diff.x + dir.z * diff.z);
        if (dist > a->end.x) {
            return 0;
        }
        near.x = a->pos.x + dir.x * dist;
        near.z = a->pos.z + dir.z * dist;
    }
    if (b->pos.x < near.x && near.x < b->end.x) {
        return 1;
    }
    if (b->end.x < near.x && near.x < b->pos.x) {
        return 1;
    }
    if (b->pos.z < near.z && near.z < b->end.z) {
        return 1;
    }
    if (b->end.z < near.z && near.z < b->pos.z) {
        return 1;
    }
    return 0;
}
static inline u8 M713_HitSphere(M713_COLOBJ *a, M713_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

static inline u8 M713_HitBoxTop(M713_COLOBJ *a, M713_COLOBJ *b)
{
    float diff;

    if (!fn_1_A8B0(a, b)) {
        return 0;
    }
    diff = (a->pos.y - a->end.x) - b->pos.y;
    if (0.0f < diff) {
        return 0;
    }
    return 1;
}

/* Checks every pair of active bodies and sets their hit masks. */
void fn_1_ADBC(M713_COLMAN *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < this->num; i++) {
        this->col[i]->checked = 0;
        this->col[i]->hit = 0;
    }
    for (i = 0; i < this->num; i++) {
        if (this->col[i]->active && this->col[i]->mask) {
            for (j = 0; j < this->num; j++) {
                if (!(this->col[i]->checked & this->col[j]->group) && this->col[j]->active && i != j
                    && (this->col[i]->mask & this->col[j]->group)) {
                    if (this->col[i]->type == 0 && this->col[j]->type == 0) {
                        if (M713_HitSphere(this->col[i], this->col[j]) == 1) {
                            this->col[i]->hit |= this->col[j]->group;
                            this->col[j]->hit |= this->col[i]->group;
                        }
                    } else if (this->col[i]->type == 0 && this->col[j]->type == 1) {
                        if (M713_HitBoxTop(this->col[i], this->col[j]) == 1) {
                            this->col[i]->hit |= this->col[j]->group;
                            this->col[j]->hit |= this->col[i]->group;
                        }
                    }
                    this->col[i]->checked |= this->col[j]->group;
                    this->col[j]->checked |= this->col[i]->group;
                }
            }
        }
    }
}
