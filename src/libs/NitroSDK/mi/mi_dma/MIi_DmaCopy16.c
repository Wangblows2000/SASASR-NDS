#include <nitro/types.h>

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MIi_CheckDma0SourceAddress(u32 ch, u32 src, u32 size, u32 mode);

static inline void waitDma_w48(u32 ch) {
    vu32 *reg = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
    while (*reg & 0x80000000) {
    }
}

void MIi_DmaCopy16(u32 ch, u32 src, u32 dest, u32 size, BOOL flag) {
    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    waitDma_w48(ch);
    if (flag) {
        MIi_DmaSetParameters(ch, src, dest, 0x80000000 | (size >> 1), 2);
    } else {
        MIi_DmaSetParameters(ch, src, dest, 0x00000000 | (size >> 1), 6);
    }
    waitDma_w48(ch);
}

#pragma thumb reset
