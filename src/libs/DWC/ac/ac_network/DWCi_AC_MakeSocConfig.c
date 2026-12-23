#include <nitro/types.h>

#pragma thumb on

extern u8 kDefaultSocConfig_ac_network[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u8 DWCi_AC_ToPublicApType(u8 v);
u32 DWCi_AC_ReadIpAddr(const u8 *p);
u32 DWCi_AC_PrefixToNetmask(u8 v);

void DWCi_AC_MakeSocConfig(const u32 *id, u8 *o, u32 *cfg) {
    MI_CpuCopy8(kDefaultSocConfig_ac_network, cfg, 0x58);
    cfg[1] = id[0];
    cfg[2] = id[1];
    if (o[0xd0d] < 6) {
        u32 off = DWCi_AC_ToPublicApType(o[0xd0d]) << 8;
        if (o[off + 0xc0] != 0) {
            cfg[3] = 0;
            cfg[4] = DWCi_AC_ReadIpAddr(o + off + 0xc0);
            cfg[5] = DWCi_AC_PrefixToNetmask(o[off + 0xd0]);
            cfg[6] = DWCi_AC_ReadIpAddr(o + off + 0xc4);
            cfg[7] = DWCi_AC_ReadIpAddr(o + off + 0xc8);
            cfg[8] = DWCi_AC_ReadIpAddr(o + off + 0xcc);
        } else {
            cfg[3] = 1;
            cfg[4] = 0;
            cfg[5] = 0;
            cfg[6] = 0;
            cfg[7] = 0;
            cfg[8] = 0;
        }
        cfg[11] = 0x240;
        cfg[12] = 0;
    }
}

#pragma thumb reset
