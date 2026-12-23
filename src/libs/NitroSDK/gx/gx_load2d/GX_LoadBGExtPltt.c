#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot sExtPlttLoad_gx_load2d;

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    void *dst = (void *)(sExtPlttLoad_gx_load2d.addr + offset - sExtPlttLoad_gx_load2d.offset);
    if (GXi_DmaId != (u32)-1) {
        MIi_DmaCopy32Async(GXi_DmaId, src, dst, size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

#pragma thumb reset
