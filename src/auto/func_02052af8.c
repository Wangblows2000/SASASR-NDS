/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_020158a8();
s32 func_0201306c();

void func_02052af8(s32 p0, u8 *p1) {
    func_020158a8(((*(u32 *)data_027e0064 + 0x10) + (0x18 * *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1484))), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), (0x18 * *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1484)), (*(u32 *)data_027e0064 + 0x10));
    func_0201306c((*(u32 *)data_027e0064 + 0x174), *(u32 *)((u8 *)(*(u32 *)data_027e0064 + (0x18 * *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1484))) + 0x24));
}

#pragma thumb reset
