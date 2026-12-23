#include <nitro/types.h>

#pragma thumb on

u8 DWCi_AC_ToPublicApType(u8 v);
u32 DWCi_AC_ReadIpAddr(const u8 *p);
void SOC_SetResolver(u32 *addr, u32 *mask);

void DWCi_AC_SetDnsServers(u8 *o) {
    if (o[0xd0d] < 6) {
        u32 off = DWCi_AC_ToPublicApType(o[0xd0d]) << 8;
        u32 sum = o[off + 0xc8] + o[off + 0xc9] + o[off + 0xca] + o[off + 0xcb];
        if (o[off + 0xc0] == 0 && sum != 0) {
            u32 addr = DWCi_AC_ReadIpAddr(o + off + 0xc8);
            u32 mask = DWCi_AC_ReadIpAddr(o + off + 0xcc);
            SOC_SetResolver(&addr, &mask);
        }
    }
}

#pragma thumb reset
