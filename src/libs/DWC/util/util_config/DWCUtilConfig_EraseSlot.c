/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
s32 MI_CpuFill8();
s32 DWCUtilConfig_WriteSlot();

void DWCUtilConfig_EraseSlot(s32 p0) {
    u32 t0 = *(u32 *)sWork_util_config;
    MI_CpuFill8((t0 + ((s32)p0 << 8)), 0, 0xef);
    *(u8 *)((t0 + ((s32)p0 << 8)) + 0xe7) = 0xff;
    DWCUtilConfig_WriteSlot(p0, 0xff);
}

#pragma thumb reset
