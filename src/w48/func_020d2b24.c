#include <nitro/types.h>

#pragma thumb on

void func_020d5058(const void *src, void *dst, u32 size);

void func_020d2b24(u8 *work, const void *src, u16 mask, u16 x) {
    u8 n = 1;
    s32 i;
    func_020d5058(src, work + 0x35e, 0x14a);
    for (i = 0; i < 15; i++) {
        if (mask & (2 << i)) {
            n++;
        }
    }
    work[0x358] = n;
    *(u16 *)(work + 0x35a) = mask | 1;
    *(u16 *)(work + 0x35c) = x;
    work[0x4b4]++;
}

#pragma thumb reset
