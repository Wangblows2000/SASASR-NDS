/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02105924[];

void func_02023e50(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)p0 = (u32)data_02105924;
}

#pragma thumb reset
