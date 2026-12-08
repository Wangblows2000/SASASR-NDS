#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_020ccd04;

void func_020ccd04(const UnkVec_020ccd04 *v, const fx32 *m, UnkVec_020ccd04 *out) {
    fx32 x = v->x;
    fx32 y = v->y;
    fx32 z = v->z;
    out->x = (fx32)(((s64)x * m[0] + (s64)y * m[3] + (s64)z * m[6]) >> 12);
    out->y = (fx32)(((s64)x * m[1] + (s64)y * m[4] + (s64)z * m[7]) >> 12);
    out->z = (fx32)(((s64)x * m[2] + (s64)y * m[5] + (s64)z * m[8]) >> 12);
}
