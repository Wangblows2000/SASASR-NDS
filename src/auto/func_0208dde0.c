/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203c8[];
s32 func_0208cb98();

void func_0208dde0(s32 p0) {
    func_0208cb98(*(u32 *)((u8 *)(*(u32 *)data_021203c8 + ((s32)p0 << 2)) + 0x800), (*(u32 *)data_021203c8 + ((s32)p0 << 2)));
}

#pragma thumb reset
