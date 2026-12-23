#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_state.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/spi/pm.h"

typedef struct UnkGx_02113a7c UnkGx_02113a7c;
typedef struct UnkGx_021294e4 UnkGx_021294e4;

struct UnkGx_021294e4 {
    u16 f0;
    u16 lockId; /* 0x2 */
};

struct UnkGx_02113a7c {
    u32 f0;
    u32 dma; /* 0x4 */
};

#pragma thumb on

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))

void GX_Init(void) {
    REG16(0x04000304) |= 0x8000;
    REG16(0x04000304) = (REG16(0x04000304) & ~0x20e) | 0x20e;
    REG16(0x04000304) |= 1;
    GX_InitGXState();
    while ((*(UnkGx_021294e4 *)sDispMode).lockId == 0) {
        s32 id = OS_GetLockID();
        if (id == -3) {
            OS_Terminate();
        }
        (*(UnkGx_021294e4 *)sDispMode).lockId = id;
    }
    REG16(0x04000004) = 0;
    REG32(0x04000000) = 0;
    if ((*(UnkGx_02113a7c *)sIsDispOn).dma != (u32)-1) {
        MIi_DmaFill32((*(UnkGx_02113a7c *)sIsDispOn).dma, (u32)0x04000008, 0, 0x60, 1);
        REG16(0x0400006c) = 0;
        MIi_DmaFill32((*(UnkGx_02113a7c *)sIsDispOn).dma, (u32)0x04001000, 0, 0x70, 1);
    } else {
        MIi_CpuClear32(0, (void *)0x04000008, 0x60);
        REG16(0x0400006c) = 0;
        MIi_CpuClear32(0, (void *)0x04001000, 0x70);
    }
    REG16(0x04000020) = 0x100;
    REG16(0x04000026) = 0x100;
    REG16(0x04000030) = 0x100;
    REG16(0x04000036) = 0x100;
    REG16(0x04001020) = 0x100;
    REG16(0x04001026) = 0x100;
    REG16(0x04001030) = 0x100;
    REG16(0x04001036) = 0x100;
}

void GX_SetVCountEqVal(s32 v) {
    *(volatile u16 *)0x04000004 = (u16)((*(volatile u16 *)0x04000004 & 0x3f) | ((v & 0xff) << 8) | ((v & 0x100) >> 1));
}

u32 GX_VBlankIntr(BOOL on) {
    u32 old = *(volatile u16 *)0x04000004 & 8;
    if (on) {
        *(volatile u16 *)0x04000004 = (u16)(*(volatile u16 *)0x04000004 | 8);
    } else {
        *(volatile u16 *)0x04000004 = (u16)(*(volatile u16 *)0x04000004 & 0xfff7);
    }
    return old;
}

s32 GX_IsDispOn(void) {
    return *(u16 *)sIsDispOn;
}

void GX_DispOff(void) {
    s32 t0 = *(volatile u32 *)0x4000000;
    *(u16 *)sIsDispOn = 0;
    *(u16 *)sDispMode = ((u32)(0x30000 & t0) >> 0x10);
    *(volatile u32 *)0x4000000 = (t0 & 0xfffcffff);
    ((s32 (*)())PMi_SetDispOffCount)((t0 & 0xfffcffff), 0x4000000, 0xfffcffff);
}

s32 GX_DispOn(void) {
    *(u16 *)sIsDispOn = 1;
    u16 t0 = *(u16 *)sDispMode;
    if (t0 != 0) {
        u32 t1 = *(volatile u32 *)0x4000000;
        *(volatile u32 *)0x4000000 = ((t0 << 0x10) | (t1 & 0xfffcffff));
        return ((t0 << 0x10) | (t1 & 0xfffcffff));
    }
    u32 t2 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (((u32)0x4000000 >> 0xa) | t2);
    return (((u32)0x4000000 >> 0xa) | t2);
}

void GX_SetGraphicsMode(u32 mode, u32 bg, u32 dim) {
    u32 cnt = *(volatile u32 *)0x04000000;
    (*(u16 *)sDispMode) = mode;
    if ((*(u16 *)sIsDispOn) == 0) {
        mode = 0;
    }
    *(volatile u32 *)0x04000000 = ((cnt & 0xfff0fff0) | (mode << 16)) | bg | (dim << 3);
    if ((*(u16 *)sDispMode) == 0) {
        (*(u16 *)sIsDispOn) = 0;
    }
}

void GXS_SetGraphicsMode(s32 p0) {
    *(volatile u32 *)0x4001000 = ((s32)p0 | (*(volatile u32 *)0x4001000 & ~7));
}

void GXx_SetMasterBrightness_(u16 *dst, s32 v) {
    if (v == 0) {
        *dst = 0;
    } else if (v > 0) {
        *dst = v | 0x4000;
    } else {
        *dst = -v | 0x8000;
    }
}

#pragma thumb reset

