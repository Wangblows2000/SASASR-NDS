#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

extern u8 data_021222fa[];
u8 *dhcp_setcommon(u8 *buf, s32 type);
u8 *pad_mem(s32 fill, u32 min, u8 *p, u32 len);
u32 CPS_SocWrite(u8 *d, u32 len);

u32 dhcp_send_request(s32 renew) {
    u8 *buf = data_021222fa;
    u8 *p = dhcp_setcommon(buf, 3);
    if (renew == 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (u16)(wfailed.reqip >> 16) >> 8;
        p[3] = wfailed.reqip >> 16;
        p[4] = (u16)wfailed.reqip >> 8;
        p[5] = wfailed.reqip;
        p[6] = 0x36;
        p[7] = 4;
        p[8] = (u16)(wfailed.server >> 16) >> 8;
        p[9] = wfailed.server >> 16;
        p[10] = (u16)wfailed.server >> 8;
        p[11] = wfailed.server;
        p += 12;
    }
    *p++ = 0xff;
    CPS_SocWrite(buf, pad_mem(0, 0x12c, p, p - buf) - buf);
    return wfailed.xid;
}

#pragma thumb reset
