#include <nitro/types.h>

#pragma thumb on

void MIi_CpuCopy16(const void *src, void *dst, u32 n);

void NetSession_SetLocalNameFromChars(u8 *o, const u8 *s)
{
    u16 buf[12] = {0};
    u8 i;
    for (i = 0; i < 11; i++) {
        buf[i] = s[i];
    }
    MIi_CpuCopy16(buf, o + 0x58, 0x18);
    *(u16 *)(o + 0x6e) = 0;
}

#pragma thumb reset
