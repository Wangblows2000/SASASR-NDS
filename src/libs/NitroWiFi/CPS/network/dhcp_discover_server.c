#include <nitro/types.h>

#pragma thumb on

void CPS_SocUse(void);
void CPS_SocDatagramMode(void);
void CPS_SocBind(s32 lport, s32 rport, u32 ip);
u32 dhcp_send_discover(void);
s32 dhcp_analyze_response(u32 xid, s32 n);
void CPS_SocRelease(void);

BOOL dhcp_discover_server(void) {
    s32 r;
    s32 i;
    CPS_SocUse();
    CPS_SocDatagramMode();
    CPS_SocBind(0x44, 0x43, (u32)-1);
    for (i = 0; i < 5; i++) {
        r = dhcp_analyze_response(dhcp_send_discover(), i);
        if (r == 1) break;
    }
    CPS_SocRelease();
    return r == 1 ? TRUE : FALSE;
}

#pragma thumb reset
