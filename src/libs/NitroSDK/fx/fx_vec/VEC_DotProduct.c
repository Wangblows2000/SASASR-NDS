#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_020cdacc;

fx32 VEC_DotProduct(const UnkVec_020cdacc *a, const UnkVec_020cdacc *b) {
    return (fx32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z + 0x800) >> 12);
}
