#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot data_02129504;

void func_020cf618(const void *src, u32 offset, u32 size) {
    u32 base = data_02129504.base;
    if (data_02113a80 != (u32)-1) {
        func_020d4c0c(data_02113a80, src, (void *)(base + offset), size, NULL, NULL, TRUE);
    } else {
        func_020d5088(src, (void *)(base + offset), size);
    }
}

#pragma thumb reset
