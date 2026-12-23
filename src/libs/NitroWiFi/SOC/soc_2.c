#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_poll.h"
#include "libs/NitroWiFi/SOC/socl_read.h"
#include "libs/NitroWiFi/SOC/socl_resolve.h"
#include "libs/NitroWiFi/SOC/socl_startup.h"

typedef struct UnkStruct_020b8ce4 UnkStruct_020b8ce4;
typedef struct W68NetState W68NetState;

struct UnkStruct_020b8ce4 {
    u8 pad[0xc];
    u32 *(*alloc)(u32 a, u32 size);
};

struct W68NetState {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad10[0x40];
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    void *f68;
    void *f6c;
    u32 f70;
};

#define W40_SWAP16(x) ((u16)(((u8)((x) >> 8)) | (((x) << 8) & 0xff00)))
#define W40_SWAP32(x) ((u32)(((u8)((x) >> 24)) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000)))

#pragma thumb on

static inline u16 HtoNs(u32 x) {
    return W40_SWAP16((u16)x);
}

s32 SOC_GetSockName(UnkStruct_Sock_SOC_GetSockName *s, SOCSockAddrIn *sa) {
    u32 ip;
    u16 port;

    if (s == NULL) {
        return -39;
    }
    ip = (u32)SOCL_GetHostID();
    port = s != NULL ? s->port : 0;
    if (ip == 0) {
        port = 0;
    }
    sa->len = 8;
    sa->family = 2;
    sa->port = HtoNs(port);
    sa->addr = W40_SWAP32(ip);
    return 0;
}

u32 SOC_GetHostID(void) {
    u32 ip = (u32)SOCL_GetHostID();
    return W40_SWAP32(ip);
}

s32 SOC_SetResolver(const u32 *a, const u32 *b) {
    return SOCL_SetResolver(W40_SWAP32(*a), W40_SWAP32(*b));
}

s32 SOC_Fcntl(UnkStruct_Sock_SOC_Fcntl *s, s32 cmd, s32 arg) {
    if (s == NULL) {
        return -1;
    }
    switch (cmd) {
    case 3:
        if (s->blocking == 1) {
            return 0;
        }
        return 4;
    case 4:
        if (arg & 4) {
            s->blocking = 0;
        } else {
            s->blocking = 1;
        }
        break;
    }
    return 0;
}

void *AllocFunc_SOCL(u32 size) {
    u32 n = size + 4;
    u32 *p = (*(UnkStruct_020b8ce4 *)&data_02121c4c).alloc(0, n);
    if (p != 0) {
        *p = n;
        p++;
    }
    return p;
}

void FreeFunc_SOCL(s32 p0) {
    if ((s32)p0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)((u8 *)&data_02121c4c) + 0x4))(0, ((u8 *)p0 + -0x4), *(u32 *)((u8 *)p0 + -0x4));
    }
}

#define W68_SWAP32(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void SOC_Startup(const W68NetCfg *c) {
    (*(W68NetState *)&data_02121c4c).f50 = (c->fc == 1) ? 1 : 0;
    (*(W68NetState *)&data_02121c4c).f54 = W68_SWAP32(c->f10);
    (*(W68NetState *)&data_02121c4c).f58 = W68_SWAP32(c->f14);
    (*(W68NetState *)&data_02121c4c).f5c = W68_SWAP32(c->f18);
    (*(W68NetState *)&data_02121c4c).f60 = W68_SWAP32(c->f1c);
    (*(W68NetState *)&data_02121c4c).f64 = W68_SWAP32(c->f20);
    (*(W68NetState *)&data_02121c4c).f68 = AllocFunc_SOCL;
    (*(W68NetState *)&data_02121c4c).f6c = FreeFunc_SOCL;
    (*(W68NetState *)&data_02121c4c).fc = c->f4;
    (*(W68NetState *)&data_02121c4c).f4 = c->f8;
    (*(W68NetState *)&data_02121c4c).f70 = 0x40;
    data_02121ccc.f0 = c->f2c;
    data_02121ccc.f4 = c->f30;
    SOCL_Startup(sSOCLConfig_soc);
}

void SOC_Cleanup(void) {
    SOCL_Cleanup();
}

char *SOC_InetNtoA(UnkStruct_InAddr in) {
    SOC_InetNtoP(2, &in, sInetNtoABuffer_soc, 16);
    return sInetNtoABuffer_soc;
}

BOOL SOC_InetAtoN(const char *name, u32 *out) {
    u32 a = SOCL_InetAtoH((s32)name);

    if (a == 0) {
        return FALSE;
    }
    if (out != NULL) {
        *out = W40_SWAP32(a);
    }
    return TRUE;
}

char *SOC_InetNtoP(s32 af, const void *src, char *dst, u32 size) {
    u32 addr;
    u8 b[4];

    if (af != 2) {
        return NULL;
    }
    if (size < 16) {
        return NULL;
    }
    MI_CpuCopy8(src, &addr, 4);
    SOC_U32to4U8(addr, b);
    OS_SNPrintf(dst, 16, data_02113720, b[3], b[2], b[1], b[0]);
    return dst;
}

void SOC_U32to4U8(s32 p0, u8 *p1) {
    *(u8 *)p1 = ((u32)(s32)p0 >> 0x18);
    *(u8 *)((u8 *)p1 + 0x1) = ((u32)(s32)p0 >> 0x10);
    *(u8 *)((u8 *)p1 + 0x2) = ((u32)(s32)p0 >> 8);
    *(u8 *)((u8 *)p1 + 0x3) = p0;
}

s32 SOC_Poll(UnkStruct_PollFd *fds, u32 nfds, s64 timeout) {
    BOOL hasTimeout;
    s32 n;
    u32 i;
    UnkStruct_PollFd *p;

    if (nfds == 0 || fds == NULL) {
        return 0;
    }
    hasTimeout = (timeout != -1) ? TRUE : FALSE;
    for (;;) {
        p = fds;
        n = 0;
        for (i = 0; i < nfds; i++) {
            s32 ev = p->events | 0xe0;
            s32 r = SOCL_GetStatus((SOCLSocket *)p->fd) & ev;
            if (r != 0) {
                n++;
            }
            p->revents = r;
            p++;
        }
        if (n > 0) {
            break;
        }
        if (hasTimeout && timeout <= 0) {
            break;
        }
        OS_Sleep(1);
        timeout -= 0x20b;
    }
    return n;
}

#pragma thumb reset

