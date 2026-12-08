#include <nitro/types.h>

#pragma thumb on

void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void func_020d4d60(u32 ch, u32 mode);
void func_020d4dfc(u32 ch, u32 src, u32 size, u32 mode);

void func_020d5b78(u32 ch, u32 src, u32 dest, u32 size) {
    func_020d4d60(ch, 0xffffffff);
    func_020d4dfc(ch, src, size, 0x01000000);
    if (size != 0) {
        vu32 *reg = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
        while (*reg & 0x80000000) {
        }
        func_01fff9a8(ch, src, dest, 0xaf000001, 0);
    }
}

#pragma thumb reset
