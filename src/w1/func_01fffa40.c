// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

void func_020d4dfc(u32 ch, const void *src, u32 size, u32 x);
void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);

void func_01fffa40(u32 ch, const void *src, u32 size) {
    vu32 *cnt;
    u32 len;

    if (size == 0) {
        return;
    }
    func_020d4dfc(ch, src, size, 0);
    cnt = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
    while (*cnt & 0x80000000) {
    }
    while (size != 0) {
        len = (size > 0x1d8) ? 0x1d8 : size;
        func_01fff9a8(ch, (u32)src, 0x04000400, 0x84400000 | (len >> 2), 0);
        size -= len;
        src = (const u8 *)src + len;
    }
    while (*cnt & 0x80000000) {
    }
}

#pragma thumb reset
