#include <nitro/types.h>

#pragma thumb on

extern u8 *data_02120350;
void func_020d5058(const void *src, void *dst, u32 size);

void func_0208810c(const u16 *src, s32 x, s32 w, s32 h) {
    s32 i;
    u16 *dst = (u16 *)(data_02120350 + 4) + x;
    for (i = 0; i < h; i++) {
        func_020d5058(src, dst, w * 2);
        src += 0x20;
        dst += 0x20;
    }
}

#pragma thumb reset
