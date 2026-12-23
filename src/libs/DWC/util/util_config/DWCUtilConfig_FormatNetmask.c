/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
extern u8 data_0210e280[];
s32 OS_SPrintf();

void DWCUtilConfig_FormatNetmask(s32 p0) {
    OS_SPrintf(p0, data_0210e280, *(u8 *)(*(u32 *)sWork_util_config + 0x4f0), *(u8 *)((u8 *)(*(u32 *)sWork_util_config + 0x4f0) + 0x1), *(u8 *)((u8 *)(*(u32 *)sWork_util_config + 0x4f0) + 0x2), *(u8 *)((u8 *)(*(u32 *)sWork_util_config + 0x4f0) + 0x3));
}

#pragma thumb reset
