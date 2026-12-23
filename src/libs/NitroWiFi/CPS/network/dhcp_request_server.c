#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void CPS_SocUse(void);
void CPS_SocDatagramMode(void);
void CPS_SocBind(s32 lport, s32 rport, u32 ip);
u32 dhcp_send_request(s32 renew);
s32 dhcp_analyze_response(u32 xid, s32 n);
void CPS_SocRelease(void);

BOOL dhcp_request_server(u32 *out, s32 mode) {
    s32 r;
    s32 i;
    u32 t;
    CPS_SocUse();
    CPS_SocDatagramMode();
    if (mode == 1) {
        CPS_SocBind(0x44, 0x43, wfailed.server);
    } else {
        CPS_SocBind(0x44, 0x43, (u32)-1);
    }
    for (i = 0; i < 5; i++) {
        r = dhcp_analyze_response(dhcp_send_request(mode), i);
        if (r != 0 && r != 1) break;
    }
    CPS_SocRelease();
    if (r == 2) {
        *out = wfailed.lease >> 1;
        wfailed.renew = wfailed.lease * 3 >> 3;
        return TRUE;
    }
    t = wfailed.renew >> 1;
    wfailed.renew = t;
    *out = t;
    switch (mode) {
    case 1:
        if (t < 0x3c) {
            *out = 1;
            wfailed.renew = wfailed.lease >> 3;
        }
        break;
    case 2:
        if (t < 0x3c) *out = 1;
        break;
    }
    return FALSE;
}

#pragma thumb reset
