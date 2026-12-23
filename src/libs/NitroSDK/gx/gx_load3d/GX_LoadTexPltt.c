#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot sTexLoad_gx_load3d;

void GX_LoadTexPltt(const void *src, u32 offset, u32 size) {
    u32 base = sTexLoad_gx_load3d.base;
    if (GXi_DmaId != (u32)-1) {
        MIi_DmaCopy32Async(GXi_DmaId, src, (void *)(base + offset), size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, (void *)(base + offset), size);
    }
}

#pragma thumb reset
