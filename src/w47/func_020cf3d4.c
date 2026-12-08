#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot data_021294e8;

void func_020cf3d4(const void *src, u32 offset, u32 size) {
    void *dst = (void *)(data_021294e8.addr + offset - data_021294e8.offset);
    if (data_02113a80 != (u32)-1) {
        func_020d4c0c(data_02113a80, src, dst, size, NULL, NULL, TRUE);
    } else {
        func_020d5088(src, dst, size);
    }
}

#pragma thumb reset
