#include <nitro/types.h>

extern void *CPSMyIp;
extern u32 SOCLiDhcpState;
extern void *SOCLiRequestedIP;
s32 OS_GetProcMode(void);
void OS_Sleep(u32 ms);

#pragma thumb on

void *SOCL_GetHostID(void) {
    if (CPSMyIp == NULL) {
        if ((SOCLiDhcpState & 3) == 1 && OS_GetProcMode() != 0x12) {
            OS_Sleep(10);
        }
    } else if (SOCLiRequestedIP == NULL) {
        SOCLiRequestedIP = CPSMyIp;
    }
    return CPSMyIp;
}

#pragma thumb reset
