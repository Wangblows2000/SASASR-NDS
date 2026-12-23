#include <nitro/types.h>

#pragma thumb on

void MI_CpuFill8(void *p, u32 v, u32 n);
void CPS_SocRegister(void *p);

void DWCi_Http_InitSocket(u8 *o) {
    MI_CpuFill8(o + 0x1138, 0, 0xa0);
    *(u32 *)(o + 0x1180) = 0xb68;
    *(u32 *)(o + 0x1184) = *(u32 *)(o + 0x1a08);
    *(u32 *)(o + 0x118c) = 0x5ea;
    *(u32 *)(o + 0x1190) = *(u32 *)(o + 0x1a0c);
    CPS_SocRegister(o + 0x1138);
}

#pragma thumb reset
