#include <nitro/types.h>

#pragma thumb on

void func_020d5058(const void *src, void *dst, u32 n);

void func_0204178c(u8 *o, const u8 *s)
{
    u16 buf[12] = {0};
    u8 i;
    for (i = 0; i < 11; i++) {
        buf[i] = s[i];
    }
    func_020d5058(buf, o + 0x58, 0x18);
    *(u16 *)(o + 0x6e) = 0;
}

#pragma thumb reset
