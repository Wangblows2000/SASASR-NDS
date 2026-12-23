// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags) {
    u32 noIrq = flags & 1;
    u32 e;
    vu32 *reg;
    u32 wait;

    if (!noIrq) {
        e = OS_DisableInterrupts();
    }
    reg = (vu32 *)(DSREG(0x040000b0) + ch * 12);
    if (flags & 0x10) {
        *(vu32 *)(DSREG(0x040000e0) + ch * 4) = src;
        src = DSREG(0x040000e0) + ch * 4;
    } else if (flags & 0x20) {
        *(vu16 *)(DSREG(0x040000e0) + ch * 4) = (u16)src;
        src = DSREG(0x040000e0) + ch * 4;
    }
    reg[0] = src;
    reg[1] = dest;
    reg[2] = ctrl;
    wait = flags & 2;
    if (wait) {
        *(vu32 *)DSREG(0x040000b0);
        *(vu32 *)DSREG(0x040000b0);
        if (!(flags & 4) && ch == 0) {
            reg[0] = 0;
            reg[1] = 0;
            reg[2] = 0x81400001;
        }
    }
    if (!noIrq) {
        OS_RestoreInterrupts(e);
    }
    if (wait) {
        *(vu32 *)DSREG(0x040000b0);
        *(vu32 *)DSREG(0x040000b0);
    }
}

#pragma thumb reset
