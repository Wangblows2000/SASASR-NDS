#include <nitro/types.h>

#pragma thumb on

extern u32 data_02113a80;

void func_020d4a9c(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
void func_020d5088(const void *src, void *dst, u32 size);

void func_020cf04c(const void *src, u32 offset, u32 size) {
    u8 *dst = (u8 *)0x06600000;
    u32 dma = data_02113a80;
    dst += offset;
    if (dma != (u32)-1 && size > 0x30) {
        func_020d4a9c(dma, src, dst, size, TRUE);
    } else {
        func_020d5088(src, dst, size);
    }
}

#pragma thumb reset
