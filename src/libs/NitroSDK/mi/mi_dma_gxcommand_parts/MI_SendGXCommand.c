// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_dma.h"

#pragma thumb on

void MI_SendGXCommand(u32 ch, const void *src, u32 size) {
    vu32 *cnt;
    u32 len;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(ch, (u32)src, size, 0);
    cnt = (vu32 *)(DSREG(0x040000b0) + (ch * 3 + 2) * 4);
    while (*cnt & 0x80000000) {
    }
    while (size != 0) {
        len = (size > 0x1d8) ? 0x1d8 : size;
        MIi_DmaSetParameters(ch, (u32)src, DSREG(0x04000400), 0x84400000 | (len >> 2), 0);
        size -= len;
        src = (const u8 *)src + len;
    }
    while (*cnt & 0x80000000) {
    }
}

#pragma thumb reset
