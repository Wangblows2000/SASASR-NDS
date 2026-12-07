/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02004bfc();
s32 func_0200ef70();

void func_0201f6bc(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x49) == 0) {
            if (*(u32 *)((u8 *)p0 + 0x5c) != 0) {
                s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10);
                *(u32 *)((u8 *)t0 + 0x14) = 0;
                *(u32 *)((u8 *)t0 + 0x4) = 0;
                func_02004bfc(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10), *(u32 *)((u8 *)p0 + 0x58));
            }
            *(u32 *)((u8 *)p0 + 0x64) = *(u32 *)((u8 *)p0 + 0x58);
        }
    }
    func_0200ef70(p0, p1);
}

#pragma thumb reset
