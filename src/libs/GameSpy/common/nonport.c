#include <nitro/types.h>
#include "libs/GameSpy/common/nonport.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct W33Poll W33Poll;

struct W33Poll {
    s32 fd;
    s16 events;
    s16 revents;
};

#pragma thumb on

s32 CheckRcode(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 < 0) {
        *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x4) = v0;
        v0 = (s32)p1;
    }
    return v0;
}

void socket(void) {
    s32 t0 = ((s32 (*)())SOC_Socket)();
    CheckRcode(t0, -1);
}

void closesocket(void) {
    s32 t0 = ((s32 (*)())SOC_Close)();
    CheckRcode(t0, -1);
}

void shutdown(void) {
    s32 t0 = ((s32 (*)())SOC_Shutdown)();
    CheckRcode(t0, -1);
}

#pragma thumb reset

/* generic 8-byte socket address (byte aligned) */

#pragma thumb on

s32 bind(s32 s, const SOCSockAddrIn *addr, s32 len) {
    W33SockAddr tmp;
    if (addr->port == 0) {
        return 0;
    }
    tmp = *(const W33SockAddr *)addr;
    tmp.len = len;
    return CheckRcode(SOC_Bind((void *)s, (const UnkStruct_SockAddr *)&tmp), -1);
}

#pragma thumb reset

/* generic 8-byte socket address (byte aligned) */

#pragma thumb on

s32 connect(s32 s, const W33SockAddr *addr, s32 len) {
    W33SockAddr tmp = *addr;
    tmp.len = len;
    return CheckRcode(SOC_Connect((void *)s, (const UnkStruct_SockAddr *)&tmp), -1);
}

void recv(void) {
    s32 t0 = ((s32 (*)())SOC_Read)();
    CheckRcode(t0, -1);
}

#pragma thumb reset

/* generic 8-byte socket address (byte aligned) */

#pragma thumb on

s32 recvfrom(s32 s, void *buf, s32 len, s32 flags, SOCSockAddrIn *from, s32 *fromlen) {
    s32 r;
    from->len = *fromlen;
    r = SOC_RecvFrom((void *)s, buf, len, flags, from);
    *fromlen = from->len;
    return CheckRcode(r, -1);
}

void send(void) {
    s32 t0 = ((s32 (*)())SOC_Send)();
    CheckRcode(t0, -1);
}

#pragma thumb reset

/* generic 8-byte socket address (byte aligned) */

#pragma thumb on

s32 sendto(s32 s, const void *buf, s32 len, s32 flags, const SOCSockAddrIn *to, s32 tolen) {
    SOCSockAddrIn tmp;
    __memcpy(&tmp, to, sizeof(tmp));
    tmp.len = tolen;
    return CheckRcode(SOC_SendTo((void *)s, buf, len, flags, (const UnkStruct_SockAddr *)&tmp), -1);
}

void setsockopt(void) {
    CheckRcode(0, -1);
}

void getsockname(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u8 *)p1 = t0;
    s32 t1 = ((s32 (*)())SOC_GetSockName)(p0, p1, t0);
    *(u32 *)p2 = *(u8 *)p1;
    CheckRcode(t1, -1);
}

u32 inet_addr(const char *name) {
    u32 v;
    if (SOC_InetAtoN(name, &v) == 0) {
        return (u32)-1;
    } else {
        return v;
    }
}

s32 GOAGetLastError(void) {
    return *(u32 *)((u8 *)((u8 *)&sStatics_nonport) + 0x4);
}

s32 GSISocketSelect(s32 s, BOOL *rd, BOOL *wr, BOOL *ex) {
    W33Poll p;
    s32 r;
    p.fd = s;
    p.events = 0;
    if (rd != NULL) {
        p.events |= 1;
    }
    if (wr != NULL) {
        p.events |= 8;
    }
    p.revents = 0;
    r = SOC_Poll((UnkStruct_PollFd *)&p, 1, 0);
    if (r < 0) {
        return -1;
    }
    if (rd != NULL) {
        if (r > 0 && (p.revents & 0x41)) {
            *rd = 1;
        } else {
            *rd = 0;
        }
    }
    if (wr != NULL) {
        if (r > 0 && (p.revents & 8)) {
            *wr = 1;
        } else {
            *wr = 0;
        }
    }
    if (ex != NULL) {
        if (r > 0 && (p.revents & 0x20)) {
            *ex = 1;
        } else {
            *ex = 0;
        }
    }
    return r;
}

s32 SetSockBlocking(s32 p0, s32 p1) {
    s32 t0 = SOC_Fcntl((UnkStruct_Sock_SOC_Fcntl *)p0, 3, 0);
    s32 v1;
    if ((s32)p1 != 0) {
        v1 = (t0 & ~4);
    } else {
        v1 = (t0 | 4);
    }
    s32 t2 = SOC_Fcntl((UnkStruct_Sock_SOC_Fcntl *)p0, 4, v1);
    if (t2 == 0) {
        s32 v3 = (s32)data_0210f0dc;
        if ((s32)p1 == 0) {
            v3 = (s32)data_0210f0e8;
        }
        gsDebugFormat(0xa, 0, 0x10, data_0210f0f8, p0, v3);
        return 1;
    }
    s32 v4 = (s32)data_0210f0dc;
    if ((s32)p1 == 0) {
        v4 = (s32)data_0210f0e8;
    }
    gsDebugFormat(0xa, 0, 0x10, data_0210f120, p0, v4);
    return 0;
}

BOOL SetReceiveBufferSize(s32 s, s32 val) {
    if (((s32 (*)(s32, s32, s32, const void *, s32))setsockopt)(s, 0xffff, 0x1002, &val, 4) != -1) {
        return TRUE;
    }
    return FALSE;
}

s32 CanReceiveOnSocket(s32 sock) {
    s32 rd = 0;
    if (GSISocketSelect(sock, (BOOL *)&rd, 0, 0) == 1) {
        return rd;
    }
    return 0;
}

s32 CanSendOnSocket(s32 sock) {
    s32 wr = 0;
    if (GSISocketSelect(sock, 0, (BOOL *)&wr, 0) == 1) {
        return wr;
    }
    return 0;
}

#pragma thumb reset

