#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != (u32)-1) {
        MIi_DmaCopy32Async(GXi_DmaId, src, (void *)(0x06898000 + offset), size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, (void *)(0x06898000 + offset), size);
    }
}

#pragma thumb reset
