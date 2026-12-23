#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} UnkBits_02070e50;

s32 SOC_GetHostID(void);
void DWCi_AC_SetDnsServers(u8 *o);
u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);

u32 DWCi_AC_WaitForIpAddress(u8 *o) {
    if (SOC_GetHostID() != 0) {
        DWCi_AC_SetDnsServers(o);
        if (((UnkBits_02070e50 *)(o + 0xd0c))->b4 == 1) {
            return 0xf;
        }
        return 0xd;
    }
    if (_ll_udiv((OS_GetTick() - *(u64 *)(o + 0xcb0)) << 6, 0x1ff6210) >= 10) {
        (o + o[0xd13] * 4)[0x444] = 1;
        return 0xb;
    }
    return 0xc;
}

#pragma thumb reset
