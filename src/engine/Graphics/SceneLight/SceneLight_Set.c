#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039444_Vec {
    s32 x;
    s32 y;
    s32 z;
} UnkStruct_02039444_Vec;

typedef struct UnkStruct_02039444 {
    UnkStruct_02039444_Vec dir;
    u16 color;
} UnkStruct_02039444;

extern void VEC_Normalize(UnkStruct_02039444_Vec *src, UnkStruct_02039444_Vec *dst);

void SceneLight_Set(UnkStruct_02039444 *self, const UnkStruct_02039444_Vec *dir, u16 color) {
    s32 i;
    self->color = color;
    self->dir.x = dir->x;
    self->dir.y = dir->y;
    self->dir.z = dir->z;
    VEC_Normalize(&self->dir, &self->dir);
    for (i = 0; i < 3; i++) {
        if (((s32 *)&self->dir)[i] == 0x1000) ((s32 *)&self->dir)[i]--;
    }
}

#pragma thumb reset
