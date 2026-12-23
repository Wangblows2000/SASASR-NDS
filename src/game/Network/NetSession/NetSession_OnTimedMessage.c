#include <nitro/types.h>

#pragma thumb on

extern u32 data_027e018c;
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u8 *NetManager_GetSession(u32 x);

void NetSession_OnTimedMessage(u8 *o, u8 *m)
{
    u8 idx = m[5];
    u8 b = m[6];
    u32 v;
    u32 t;
    MI_CpuCopy8(m + 7, &v, 4);
    t = v;
    v = t - *(u32 *)(NetManager_GetSession(data_027e018c) + idx * 0x50 + 0x198);
    *(vu32 *)0x02fffc3c;
    if (*(u32 *)(NetManager_GetSession(data_027e018c) + 0x408) == 0 ||
        v > *(u32 *)(NetManager_GetSession(data_027e018c) + 0x408)) {
        *(u32 *)(o + 0x40c) = v;
        *(u32 *)(o + 0x410) = b;
        *(u32 *)(o + 0x414) = idx;
    }
}

#pragma thumb reset
