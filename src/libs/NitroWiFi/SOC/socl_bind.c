#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_read.h"

#pragma thumb on

s32 SOCL_Bind(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())SOCL_SocketIsInvalid)();
    if (t0 != 0) {
        return -28;
    }
    s32 v1 = 0;
    if ((s32)p0 != 0) {
        s32 v2 = v1;
        if ((*(s16 *)((u8 *)p0 + 0xac) & 1) != 0) {
            v2 = 1;
        }
        v1 = v2;
    }
    if (v1 == 0) {
        return -39;
    }
    if ((*(s16 *)((u8 *)p0 + 0xac) & 2) != 0) {
        return -7;
    }
    *(u16 *)((u8 *)p0 + 0xb0) = p1;
    if (*(s8 *)((u8 *)p0 + 0xaf) == 1) {
        s32 t3 = SOCLi_ExecBindCommand(p0);
        return t3;
    }
    return 0;
}

static inline BOOL W68_SockValid(W68Sock *s) {
    BOOL r = FALSE;
    if (s != 0) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

static inline BOOL W68_IsBcast(u32 a) {
    if (((a ^ CPSMyIp) & CPSNetMask) != 0) {
        if (a == 0xffffffff) {
            return TRUE;
        }
        return FALSE;
    }
    if (~CPSNetMask == (a & ~CPSNetMask)) {
        return TRUE;
    }
    return FALSE;
}

int SOCL_Connect(W68Sock *s, u16 port, u32 addr) {
    int r;
    if (SOCL_SocketIsInvalid((s32)s) != 0 || (s->flags & 8)) {
        return -28;
    }
    if (!W68_SockValid(s)) {
        return -39;
    }
    if (W68_IsStream(s)) {
        if ((addr & 0xf0000000) == 0xe0000000 || W68_IsBcast(addr)) {
            return -28;
        }
        if (s->flags & 4) {
            if (s->fae == 1) {
                return -30;
            }
            return 0;
        }
        if (s->flags & 2) {
            if (s->flags & 0x40) {
                return s->fa8;
            }
            return SOCLiResultCodeInConnecting;
        }
        s->port = port;
        s->addr = addr;
        r = SOCLi_ExecBindCommand((s32)s);
        if (s->fae != 1 && r >= 0) {
            r = -26;
        }
        return r;
    }
    s->port = port;
    s->addr = addr;
    return 0;
}

s32 SOCLi_ExecBindCommand(s32 p0) {
    s32 t0 = ((s32 (*)())SOCLi_CreateCommandPacket)((u32)SOCLi_BindCallBack, p0, *(s8 *)((u8 *)p0 + 0xae));
    if (t0 == 0) {
        return -33;
    }
    *(u16 *)((u8 *)t0 + 0x10) = *(u16 *)((u8 *)p0 + 0xb0);
    *(u16 *)((u8 *)t0 + 0x12) = *(u16 *)((u8 *)p0 + 0xb2);
    *(u32 *)((u8 *)t0 + 0x14) = *(u32 *)((u8 *)p0 + 0xb4);
    s32 t1 = (*(s16 *)((u8 *)p0 + 0xac) | 2);
    *(u16 *)((u8 *)p0 + 0xac) = t1;
    s32 t2 = ((s32 (*)())SOCLi_ExecCommandPacketInRecvPipe)(p0, t0, t1);
    return t2;
}

s32 SOCLi_BindCallBack(SOCLCommandPacket *msg) {
    SOCLSocket *s = msg->socket;
    s32 err = 0;
    SOCLRecvPipe *ctx = s->rcvPipe;

    OS_LockMutex((OSMutex *)((u8 *)&ctx->pipe.mutex));
    CPS_SocBind(msg->arg.bind.localPort, msg->arg.bind.remotePort, msg->arg.bind.remoteIp);
    ctx->consumed = 0;
    if (msg->type == 0 || msg->type == 4) {
        err = CPS_TcpConnect();
    }
    OS_UnlockMutex((s32)((u8 *)&ctx->pipe.mutex));
    if (err != 0) {
        s->flags |= 0x40;
        return -76;
    }
    s->flags |= 4;
    return 0;
}

#pragma thumb reset

