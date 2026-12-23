#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void send_arprequest(u32 ip);
void OS_Sleep(s32 ms);
u64 OS_GetTick(void);

BOOL check_ip_conflict(void) {
    u32 t;
    send_arprequest(wfailed.ip);
    OS_Sleep(100);
    send_arprequest(wfailed.ip);
    t = (u32)(OS_GetTick() >> 16);
    while (wfailed.poll() != 0 && (s32)((u32)(OS_GetTick() >> 16) - t) < 0x17) {
        if (wfailed.abort != 0) return FALSE;
        OS_Sleep(100);
    }
    return TRUE;
}

#pragma thumb reset
