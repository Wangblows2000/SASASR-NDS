#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

extern u8 data_021222fa[];
u8 *dhcp_setcommon(u8 *buf, s32 type);
u8 *pad_mem(s32 fill, u32 min, u8 *p, u32 len);
u32 CPS_SocWrite(u8 *d, u32 len);

static inline u32 W41_Rand(void) {
    wfailed.seed = data_02121e58.mul * wfailed.seed + data_02121e58.add;
    return (u32)(wfailed.seed >> 32);
}

u32 dhcp_send_discover(void) {
    u8 *buf = data_021222fa;
    u8 *p;
    wfailed.xid = W41_Rand();
    p = dhcp_setcommon(buf, 1);
    if (wfailed.reqip != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (u16)(wfailed.reqip >> 16) >> 8;
        p[3] = wfailed.reqip >> 16;
        p[4] = (u16)wfailed.reqip >> 8;
        p[5] = wfailed.reqip;
        p += 6;
    }
    *p++ = 0xff;
    CPS_SocWrite(buf, pad_mem(0, 0x12c, p, p - buf) - buf);
    return wfailed.xid;
}

#pragma thumb reset
