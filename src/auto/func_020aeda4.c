/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209bd10();
s32 func_0209b150();
s32 func_0209ae30();
s32 func_0209c69c();
s32 func_0209c194();

void func_020aeda4(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x14) = 1;
        return;
    }
    func_0209bd10(*(u32 *)p0);
    func_0209b150(*(u32 *)((u8 *)p0 + 0xc));
    func_0209ae30(*(u32 *)((u8 *)p0 + 0x10));
    func_0209c69c(p0);
    func_0209c194();
}

#pragma thumb reset
