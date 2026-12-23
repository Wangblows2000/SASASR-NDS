#include <nitro/types.h>

#pragma thumb on

typedef struct UnkGx_021294e4 {
    u16 f0;
    u16 lockId; /* 0x2 */
} UnkGx_021294e4;

typedef struct UnkGx_02113a7c {
    u32 f0;
    u32 dma; /* 0x4 */
} UnkGx_02113a7c;

extern UnkGx_021294e4 sDispMode;
extern UnkGx_02113a7c sIsDispOn;

void GX_InitGXState(void);
s32 OS_GetLockID(void);
void OS_Terminate(void);
void MIi_DmaFill32(u32 dma, void *dst, u32 val, u32 size, u32 f);
void MIi_CpuClear32(u32 val, void *dst, u32 size);

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))

void GX_Init(void) {
    REG16(0x04000304) |= 0x8000;
    REG16(0x04000304) = (REG16(0x04000304) & ~0x20e) | 0x20e;
    REG16(0x04000304) |= 1;
    GX_InitGXState();
    while (sDispMode.lockId == 0) {
        s32 id = OS_GetLockID();
        if (id == -3) {
            OS_Terminate();
        }
        sDispMode.lockId = id;
    }
    REG16(0x04000004) = 0;
    REG32(0x04000000) = 0;
    if (sIsDispOn.dma != (u32)-1) {
        MIi_DmaFill32(sIsDispOn.dma, (void *)0x04000008, 0, 0x60, 1);
        REG16(0x0400006c) = 0;
        MIi_DmaFill32(sIsDispOn.dma, (void *)0x04001000, 0, 0x70, 1);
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

#pragma thumb reset
