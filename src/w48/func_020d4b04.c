#include <nitro/types.h>

#pragma thumb on

void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void func_020d4dfc(u32 ch, u32 src, u32 size, u32 mode);

static inline void waitDma_w48(u32 ch) {
    vu32 *reg = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
    while (*reg & 0x80000000) {
    }
}

void func_020d4b04(u32 ch, u32 src, u32 dest, u32 size, BOOL flag) {
    if (size == 0) {
        return;
    }
    func_020d4dfc(ch, src, size, 0);
    waitDma_w48(ch);
    if (flag) {
        func_01fff9a8(ch, src, dest, 0x80000000 | (size >> 1), 2);
    } else {
        func_01fff9a8(ch, src, dest, 0x00000000 | (size >> 1), 6);
    }
    waitDma_w48(ch);
}

#pragma thumb reset
