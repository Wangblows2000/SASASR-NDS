#include <nitro/types.h>

#pragma thumb on

extern u32 GXi_DmaId;

void MIi_DmaFill32Async(u32 dma, volatile void *dst, u32 val, u32 size, void *cb, void *arg, BOOL flag);
void MIi_DmaFill32(u32 dma, volatile void *dst, u32 val, u32 size, BOOL flag);
void MIi_CpuClear32(u32 val, volatile void *dst, u32 size);

void G3X_InitTable(void) {
    s32 i;
    if (GXi_DmaId != (u32)-1) {
        MIi_DmaFill32Async(GXi_DmaId, (volatile void *)0x04000330, 0, 0x10, NULL, NULL, TRUE);
        MIi_DmaFill32(GXi_DmaId, (volatile void *)0x04000360, 0, 0x60, TRUE);
    } else {
        MIi_CpuClear32(0, (volatile void *)0x04000330, 0x10);
        MIi_CpuClear32(0, (volatile void *)0x04000360, 0x60);
    }
    for (i = 0; i < 32; i++) {
        *(vu32 *)0x040004d0 = 0;
    }
}

#pragma thumb reset
