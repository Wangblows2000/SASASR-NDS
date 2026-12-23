#include <nitro/types.h>
#include "game/Save/GameData.h"

#pragma thumb on

s32 _ZdlPv();

s32 SaveBlock_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void SaveBlock_ClearDirty(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0xc) = 0;
}

s32 SaveBlock_GetSize(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x8);
}

s32 SaveBlock_GetData(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

void SaveBlock_dtor(void) {
}

#pragma thumb reset

