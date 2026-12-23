#include <nitro/types.h>

extern s8 sNarrowText[];
extern void MIi_CpuClearFast(u32 v, void *dst, u32 size);

#pragma thumb on
s8 *Text_NarrowUtf16(const u16 *s)
{
    s8 *p = sNarrowText;
    MIi_CpuClearFast(0, p, 0x20);
    do {
        *p = *s++;
    } while (*p++ != 0);
    *p = 0;
    return sNarrowText;
}
#pragma thumb reset
