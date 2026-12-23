#include <nitro/types.h>

#pragma thumb on

u8 *NetLink_NewDataMessage(void *, u32, u32);
void MI_CpuCopy8(const void *, void *, u32);
void NetLink_PostMessage(void *, u8 *, u32);

void WirelessClientLink_SendData(void *o, const void *src, u32 size, u32 x) {
    u8 *p;
    size = (size + 1) & ~1;
    p = NetLink_NewDataMessage(o, 5, size);
    MI_CpuCopy8(src, p + 4, size);
    NetLink_PostMessage(o, p, x);
}

#pragma thumb reset
