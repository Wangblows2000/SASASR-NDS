#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} UnkVec_020ccff4;

void func_020ccff4(const UnkVec_020ccff4 *v, const fx32 *m, UnkVec_020ccff4 *out) {
    fx32 ty;
    fx32 y = v->y;
    fx32 z = v->z;
    fx32 tz;
    fx32 x = v->x;
    fx32 tx;
    tx = (fx32)(((s64)x * m[0] + (s64)y * m[3] + (s64)z * m[6]) >> 12);
    ty = (fx32)(((s64)x * m[1] + (s64)y * m[4] + (s64)z * m[7]) >> 12);
    tz = (fx32)(((s64)x * m[2] + (s64)y * m[5] + (s64)z * m[8]) >> 12);
    tx += m[9];
    ty += m[10];
    tz += m[11];
    out->x = tx;
    out->y = ty;
    out->z = tz;
}
