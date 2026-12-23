#include <nitro/types.h>
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/types.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct UnkHostEnt_0209c6b0 UnkHostEnt_0209c6b0;

struct UnkHostEnt_0209c6b0 {
    u8 pad0[0xc];
    u32 **addrList;
};

#pragma thumb on

BOOL get_sockaddrin(const char *host, s32 port0, SOCKADDR_IN *sa) {
    UnkHostEnt_0209c6b0 *he;
    u16 port = port0;
    sa->family = 2;
    sa->port = (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00));
    sa->addr = inet_addr(host);
    if (sa->addr == (u32)-1) {
        he = (UnkHostEnt_0209c6b0 *)SOC_GetHostByName(host);
        if (he == 0) {
            return FALSE;
        }
        sa->addr = **he->addrList;
    }
    return TRUE;
}

void SendPacket_gsAvailable(void) {
    sendto(*(u32 *)((u8 *)&sAC_gsAvailable), data_02120ef0, *(u32 *)((u8 *)((u8 *)&sAC_gsAvailable) + 0x4c), 0, (const SOCSockAddrIn *)((u8 *)&data_02120ee8), 8);
    s32 t0 = current_time();
    *(u32 *)((u8 *)((u8 *)&sAC_gsAvailable) + 0x50) = t0;
}

#pragma thumb reset

/* sAC_gsAvailable: availability-check state (fields at +4/+8/+0xc/+0x11 also have own symbols) */

#pragma thumb on

void GSIStartAvailableCheck(const char *gamename) {
    char buf[0x40];
    char c;
    u32 len;
    strcpy(__GSIACGamename, gamename);
    sAC_gsAvailable.sock = -1;
    SocketStartUp();
    c = GSIACHostname[0];
    if (c == 0) {
        OS_SPrintf(buf, data_0210f1a0, gamename);
    }
    if (get_sockaddrin(c != 0 ? GSIACHostname : buf, 0x6cfc, &data_02120ee8)) {
        sAC_gsAvailable.sock = ((s32 (*)(s32, s32, s32))socket)(2, 2, 0);
        if (sAC_gsAvailable.sock != -1) {
            sAC_gsAvailable.packet[0] = 9;
            len = strlen(gamename);
            memcpy(data_02120ef5, gamename, len + 1);
            sAC_gsAvailable.packetLen = len + 6;
            SendPacket_gsAvailable();
            sAC_gsAvailable.retryCount = 0;
        }
    }
}

#pragma thumb reset

/* sAC_gsAvailable: availability-check state (fields at +4/+8/+0xc/+0x11 also have own symbols) */

#pragma thumb on

s32 HandlePacket_gsAvailable(const char *buf, s32 len, SOCKADDR_IN *from, u32 *result) {
    u32 v;
    if (len < 7) {
        return 1;
    }
    if (memcmp(&from->addr, &data_02120eec, 4) != 0) {
        return 1;
    }
    if (from->port != sAC_gsAvailable.address.port) {
        return 1;
    }
    if (memcmp(buf, data_0210f1c4, 3) != 0) {
        return 1;
    }
    v = ((buf[3] << 24) & 0xff000000) | ((buf[4] << 16) & 0xff0000);
    v |= (buf[5] << 8) & 0xff00;
    v |= (u8)buf[6];
    *result = v;
    return 0;
}

#pragma thumb reset

/* sAC_gsAvailable: availability-check state (fields at +4/+8/+0xc/+0x11 also have own symbols) */

#pragma thumb on

s32 GSIAvailableCheckThink(void) {
    char buf[0x40];
    SOCKADDR_IN from;
    s32 fromLen = 8;
    u32 result;
    s32 n;
    if (sAC_gsAvailable.sock == -1) {
        __GSIACResult = 1;
        return 1;
    }
    if (((BOOL (*)(void))CanReceiveOnSocket)()) {
        n = recvfrom(sAC_gsAvailable.sock, buf, 0x40, 0, (SOCSockAddrIn *)&from, &fromLen);
        if (HandlePacket_gsAvailable(buf, n, &from, &result) == 0) {
            ((void (*)(s32))closesocket)(sAC_gsAvailable.sock);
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
    if (((u32 (*)(void))current_time)() > sAC_gsAvailable.sendTime + 2000) {
        if (sAC_gsAvailable.retryCount == 1) {
            ((void (*)(s32))closesocket)(sAC_gsAvailable.sock);
            __GSIACResult = 1;
            return 1;
        }
        SendPacket_gsAvailable();
        sAC_gsAvailable.retryCount++;
    }
    return 0;
}

#pragma thumb reset

