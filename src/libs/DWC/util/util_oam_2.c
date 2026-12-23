#include <nitro/types.h>
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_stack.h"

#pragma thumb on

void DWCUtilOam_Alloc(s32 p0) {
    ((s32 (*)())DWCUtilStack_Pop)(*(u32 *)((u8 *)(*(u32 *)((u8 *)&sWork_util_oam) + ((s32)p0 << 2)) + 0x800), (*(u32 *)((u8 *)&sWork_util_oam) + ((s32)p0 << 2)));
}

void DWCUtilOam_Free(u32 *o) {
    s32 idx = 0;
    *o = (*o & 0xc1fffcff) | 0x200;
    if ((u8 *)o >= (*(UnkStruct_021203c8 * *)&sWork_util_oam)->pools[1]) {
        idx = 1;
    }
    DWCUtilStack_Push((*(UnkStruct_021203c8 * *)&sWork_util_oam)->queues[idx], (s32)o);
}

void *DWCUtilOam_GetEntry(s32 a, s32 b) {
    return (*(u8 * *)&sWork_util_oam) + (a << 10) + (b << 3);
}

#pragma thumb reset

