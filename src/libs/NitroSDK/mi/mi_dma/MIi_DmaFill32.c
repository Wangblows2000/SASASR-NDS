#include <nitro/types.h>

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);

static inline void waitDma_w48(u32 ch) {
    vu32 *reg = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
    while (*reg & 0x80000000) {
    }
}

void MIi_DmaFill32(u32 ch, u32 dest, u32 src, u32 size, BOOL flag) {
    if (size == 0) {
        return;
    }
    waitDma_w48(ch);
    if (flag) {
        MIi_DmaSetParameters(ch, src, dest, 0x85000000 | (size >> 2), 0x12);
    } else {
        MIi_DmaSetParameters(ch, src, dest, 0x05000000 | (size >> 2), 0x16);
    }
    waitDma_w48(ch);
}

#pragma thumb reset
