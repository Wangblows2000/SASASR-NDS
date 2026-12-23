#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

#pragma thumb on

static inline void waitDma_w48(u32 ch) {
    vu32 *reg = (vu32 *)(DSREG(0x040000b0) + (ch * 3 + 2) * 4);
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

void MIi_DmaCopy32(u32 ch, u32 src, u32 dest, u32 size, BOOL flag) {
    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    waitDma_w48(ch);
    if (flag) {
        MIi_DmaSetParameters(ch, src, dest, 0x84000000 | (size >> 2), 2);
    } else {
        MIi_DmaSetParameters(ch, src, dest, DSREG(0x04000000) | (size >> 2), 6);
    }
    waitDma_w48(ch);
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

void MIi_DmaFill32Async(u32 ch, u32 dest, u32 src, u32 size, DmaCb_w48 cb, void *arg, BOOL flag) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (cb) {
        OSi_EnterDmaCallback(ch, (u32)cb, (u32)arg);
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0xc5000000 | (size >> 2), 0x10);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x45000000 | (size >> 2), 0x14);
        }
    } else {
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0x85000000 | (size >> 2), 0x10);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x05000000 | (size >> 2), 0x14);
        }
    }
}

void MIi_DmaCopy32Async(u32 ch, u32 src, u32 dest, u32 size, DmaCb_w48 cb, void *arg, BOOL flag) {
    MIi_CheckDma0SourceAddress(ch, src, size, 0);
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (cb) {
        OSi_EnterDmaCallback(ch, (u32)cb, (u32)arg);
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0xc4000000 | (size >> 2), 0);
        } else {
            MIi_DmaSetParameters(ch, src, dest, 0x44000000 | (size >> 2), 4);
        }
    } else {
        if (flag) {
            MIi_DmaSetParameters(ch, src, dest, 0x84000000 | (size >> 2), 0);
        } else {
            MIi_DmaSetParameters(ch, src, dest, DSREG(0x04000000) | (size >> 2), 4);
        }
    }
}

void MI_WaitDma(u32 ch) {
    s32 e = OS_DisableInterrupts();
    while (*(vu32 *)(DSREG(0x040000b8) + ch * 12) & 0x80000000) {
    }
    if (ch == 0) {
        vu32 *reg = (vu32 *)(DSREG(0x040000b0) + ch * 12);
        reg[0] = 0;
        reg[1] = 0;
        reg[2] = 0x81400001;
    }
    OS_RestoreInterrupts(e);
}

void MI_StopDma(u32 ch) {
    s32 e = OS_DisableInterrupts();
    vu32 *cnt = (vu32 *)(DSREG(0x040000b8) + ch * 12);
    *cnt &= 0xc5ffffff;
    *cnt &= 0x7fffffff;
    *cnt;
    *cnt;
    if (ch == 0) {
        vu32 *reg = (vu32 *)(DSREG(0x040000b0) + ch * 12);
        reg[0] = 0;
        reg[1] = 0;
        reg[2] = 0x81400001;
    }
    OS_RestoreInterrupts(e);
}

void MI_StopAllDma(void) {
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
}

void MIi_CheckAnotherAutoDMA(u32 ch, u32 mode) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u32 cnt;
        u32 m;
        if (i == ch) {
            continue;
        }
        cnt = *(vu32 *)(DSREG(0x040000b8) + i * 12);
        if (!(cnt & 0x80000000)) {
            continue;
        }
        m = cnt & 0x38000000;
        if (m == mode) {
            continue;
        }
        if (m == 0x08000000 && mode == 0x10000000) {
            continue;
        }
        if (m == 0x10000000 && mode == 0x08000000) {
            continue;
        }
        if (m == 0x18000000 || m == 0x20000000 || m == 0x28000000 || m == 0x30000000 ||
            m == 0x38000000 || m == 0x08000000 || m == 0x10000000) {
            OS_Terminate();
        }
    }
}

void MIi_CheckDma0SourceAddress(u32 ch, u32 addr, u32 size, u32 dir) {
    u32 start;
    u32 end;
    if (ch != 0) {
        return;
    }
    start = addr & 0xff000000;
    switch (dir) {
    case 0:
        addr += size;
        break;
    case 0x00800000:
        addr -= size;
        break;
    }
    end = addr & 0xff000000;
    if (start == DSREG(0x04000000) || start >= 0x08000000 || end == DSREG(0x04000000) || end >= 0x08000000) {
        OS_Terminate();
    }
}

#pragma thumb reset

