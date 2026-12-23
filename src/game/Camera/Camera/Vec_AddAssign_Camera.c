#include <nitro/types.h>

typedef struct UnkStruct_020102c4_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkStruct_020102c4_Vec;

UnkStruct_020102c4_Vec *Vec_AddAssign_Camera(UnkStruct_020102c4_Vec *a, const UnkStruct_020102c4_Vec *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
    return a;
}
