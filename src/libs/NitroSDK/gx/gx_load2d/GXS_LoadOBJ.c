#include <nitro/types.h>

#pragma thumb on

extern u32 GXi_DmaId;

void MIi_DmaCopy32(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);

void GXS_LoadOBJ(const void *src, u32 offset, u32 size) {
    u8 *dst = (u8 *)0x06600000;
    u32 dma = GXi_DmaId;
    dst += offset;
    if (dma != (u32)-1 && size > 0x30) {
        MIi_DmaCopy32(dma, src, dst, size, TRUE);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

#pragma thumb reset
