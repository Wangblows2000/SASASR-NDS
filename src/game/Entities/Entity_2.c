#include <nitro/types.h>
#include "game/Entities/Entity.h"

#pragma thumb on

void Entity_SetTrackSection(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x8) = p1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t1 != 0) {
        *(u32 *)((u8 *)t1 + 0x8) = p1;
    }
}

s32 Entity_GetTrackSection(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x8);
    }
    return -1;
}

s32 Entity_PostInit(void) {
    return 1;
}

#pragma thumb reset

