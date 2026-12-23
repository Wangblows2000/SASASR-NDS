#include <nitro/types.h>

typedef struct UnkStruct_0201177c_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkStruct_0201177c_Vec;

BOOL Vec_IsNonZero_Camera(const UnkStruct_0201177c_Vec *v) {
    return v->x != 0 || v->y != 0 || v->z != 0;
}
