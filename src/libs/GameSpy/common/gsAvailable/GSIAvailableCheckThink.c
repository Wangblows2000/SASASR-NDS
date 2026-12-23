#include <nitro/types.h>
#include "w34/avail.h"

#pragma thumb on

BOOL CanReceiveOnSocket(void);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, W34SockAddr *from, s32 *fromLen);
s32 HandlePacket_gsAvailable(const char *buf, s32 len, W34SockAddr *from, u32 *result);
void closesocket(s32 sock);
u32 current_time(void);
void SendPacket_gsAvailable(void);

s32 GSIAvailableCheckThink(void) {
    char buf[0x40];
    W34SockAddr from;
    s32 fromLen = 8;
    u32 result;
    s32 n;
    if (sAC_gsAvailable.sock == -1) {
        __GSIACResult = 1;
        return 1;
    }
    if (CanReceiveOnSocket()) {
        n = recvfrom(sAC_gsAvailable.sock, buf, 0x40, 0, &from, &fromLen);
        if (HandlePacket_gsAvailable(buf, n, &from, &result) == 0) {
            closesocket(sAC_gsAvailable.sock);
            /* the dead length local is reused for the first flag test */
            fromLen = result & 1;
            if (fromLen != 0) {
                __GSIACResult = 2;
                return 2;
            }
            if ((result & 2) != 0) {
                __GSIACResult = 3;
                return 3;
            }
            __GSIACResult = 1;
            return 1;
        }
    }
    if (current_time() > sAC_gsAvailable.lastSend + 2000) {
        if (sAC_gsAvailable.tries == 1) {
            closesocket(sAC_gsAvailable.sock);
            __GSIACResult = 1;
            return 1;
        }
        SendPacket_gsAvailable();
        sAC_gsAvailable.tries++;
    }
    return 0;
}

#pragma thumb reset
