#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_020cdb08;

void VEC_CrossProduct(const UnkVec_020cdb08 *a, const UnkVec_020cdb08 *b, UnkVec_020cdb08 *out) {
    fx32 x = (fx32)(((s64)a->y * b->z - (s64)a->z * b->y + 0x800) >> 12);
    fx32 y = (fx32)(((s64)a->z * b->x - (s64)a->x * b->z + 0x800) >> 12);
    fx32 z = (fx32)(((s64)a->x * b->y - (s64)a->y * b->x + 0x800) >> 12);
    out->x = x;
    out->y = y;
    out->z = z;
}
