#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

void func_020cf45c(const void *src, u32 offset, u32 size) {
    if (data_02113a80 != (u32)-1) {
        func_020d4c0c(data_02113a80, src, (void *)(0x06898000 + offset), size, NULL, NULL, TRUE);
    } else {
        func_020d5088(src, (void *)(0x06898000 + offset), size);
    }
}

#pragma thumb reset
