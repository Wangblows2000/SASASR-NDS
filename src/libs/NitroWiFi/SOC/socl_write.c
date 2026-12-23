#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_write.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_read.h"
#include "libs/NitroWiFi/SOC/socl_shutdown.h"

typedef struct UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen;
typedef struct UnkStruct_02129724_SOCLi_GetOptimumSendBufLen UnkStruct_02129724_SOCLi_GetOptimumSendBufLen;
typedef struct UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen;
typedef struct W68SendMsg W68SendMsg;
typedef struct W68SockCtx7 W68SockCtx7;

struct W68SockCtx7 {
    u8 pad0[0xe0];
    u8 mutex[0x18];
};

struct W68SendMsg {
    u8 pad0[0xd];
    u8 fd;
    u8 pade[2];
    u8 *p1;
    int n1;
    u8 *p2;
    int n2;
    u16 f20;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    u32 f28;
};

struct UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen {
    u8 pad[0x38];
    u16 mss;
    u16 win;
};

struct UnkStruct_02129724_SOCLi_GetOptimumSendBufLen {
    u8 pad[4];
    struct { u8 pad[0xa4]; UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen *tcb; } *sock;
};

struct UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen {
    u8 pad[0x24];
    s32 mtu;
};

#pragma thumb on

static inline BOOL W68_IsOpen(SOCLSocket *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(SOCLSocket *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCL_WriteTo(SOCLSocket *s, const void *buf, int len, u16 port, int a4, int flags) {
    W68SockCtx7 *ctx;
    int blk;
    int r;
    if (SOCL_SocketIsInvalid((s32)s)) {
        return -28;
    }
    if (!W68_IsOpen(s)) {
        return -39;
    }
    if (W68_IsStream(s)) {
        if (!(s->flags & 4) || (s->flags & 8)) {
            return -56;
        }
    }
    ctx = (W68SockCtx7 *)s->sndPipe;
    if ((flags & 4) || s->isBlocking == 0) {
        if (!OS_TryLockMutex((W49MutexRaw *)ctx->mutex)) {
            return -6;
        }
        blk = 0;
    } else {
        OS_LockMutex((OSMutex *)ctx->mutex);
        blk = 1;
    }
    r = SOCLi_WriteBuffer((UnkStruct_Sock_SOCLi_WriteBuffer *)s, buf, len, port, a4, blk);
    OS_UnlockMutex((s32)ctx->mutex);
    return r;
}

s32 SOCLi_WriteBuffer(UnkStruct_Sock_SOCLi_WriteBuffer *s, u8 *buf, s32 len, u16 a3, s32 a4, s32 flags) {
    s32 mtu;
    u32 port;
    s32 total;
    s32 chunk;
    BOOL block;
    s32 n;

    total = 0;
    mtu = s->ctx->ifp->mtu;

    if (s->type == 1) {
        mtu -= 42;
        if (len > mtu) {
            return -35;
        }
        chunk = len;
    } else {
        mtu -= 54;
        chunk = len <= mtu ? len : mtu;
    }
    while (len > 0) {
        block = flags & 1;
        n = SOCLi_AllocWriteBuffer((SOCLSocket *)s, len, chunk, &port, flags);
        if (n > 0) {
            if (((s32 (*)(UnkStruct_Sock_SOCLi_WriteBuffer *, u8 *, s32, u32, s32, s32, s32))SOCLi_ExecWriteCommand)(s, buf, n, port, a3, a4, flags) <= 0) {
                return -6;
            }
            buf += n;
            len -= n;
            total += n;
        }
        if (!block) {
            if (n <= 0) {
                return -6;
            }
            break;
        }
    }
    return total;
}

s32 SOCLi_AllocWriteBuffer(SOCLSocket *s, s32 len, s32 min, u32 *outPort, s32 flags) {
    SOCLSendPipe *ctx = s->sndPipe;
    s32 ret;
    u32 e;

    if (min > len) {
        min = len;
    }
    e = OS_DisableInterrupts();
    for (;;) {
        ret = SOCLi_GetWriteBufferFreeSize(s);
        if (ret >= min) {
            if (ret >= len) {
                ret = len;
            }
            *outPort = ctx->writePos;
            break;
        }
        if (!(flags & 1)) {
            ret = 0;
            break;
        }
        OS_SleepThread((s32)((u8 *)&ctx->waitQueue));
    }
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma opt_propagation off

s32 SOCLi_GetWriteBufferFreeSize(SOCLSocket *p) {
    SOCLSendPipe *q = p->sndPipe;
    s32 size = q->ring.size;
    s32 rd = q->writePos;
    s32 n = q->readPos - rd - 1;
    if (n < 0) {
        n += size;
    }
    return n;
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

int SOCLi_ExecWriteCommand(SOCLSocket *s, const u8 *buf, int len, int off, u16 port, u32 addr, int flags) {
    SOCLSendPipe *ctx = s->sndPipe;
    W68SendMsg *m;
    u8 *base;
    int size;
    int end;
    int first;
    u16 saved;
    m = ((W68SendMsg * (*)(void (*)(void), void *, int))SOCLi_CreateCommandPacket)(((void (*)(void))SOCLi_WriteCallBack), ctx->socket, flags);
    if (m == 0) {
        return -33;
    }
    m->fd = ((flags & 1) && s->type != 1) ? 3 : 0;
    base = ctx->ring.ptr;
    size = ctx->ring.size;
    end = off + len;
    if (end < size) {
        m->p1 = base + off;
        m->n1 = len;
        m->p2 = 0;
        off = end;
        m->n2 = 0;
    } else {
        m->p1 = base + off;
        first = size - off;
        m->n1 = first;
        off = len - first;
        m->p2 = base;
        m->n2 = off;
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(buf + first, base, off);
    }
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(buf, m->p1, m->n1);
    saved = ctx->writePos;
    m->f20 = off;
    ctx->writePos = m->f20;
    if (s->type == 1) {
        if (s->localPort == 0) {
            s->localPort = CPS_SocGetEport();
            s->soc.localPort = s->localPort;
        }
        m->f24 = s->localPort;
        if (s->remoteIp == 0 || addr != 0) {
            m->f28 = addr;
            m->f26 = port;
        } else {
            m->f28 = s->remoteIp;
            m->f26 = s->remotePort;
        }
    } else {
        m->f28 = 0;
    }
    if (((int (*)(void *, W68SendMsg *))SOCLi_ExecCommandPacketInSendPipe)(ctx->socket, m)) {
        ctx->writePos = saved;
        len = 0;
    }
    return len;
}

int SOCLi_WriteCallBack(W68SendMsg9 *m) {
    SOCLSocket *s = m->s;
    SOCLSendPipe *ctx = s->sndPipe;
    int mss;
    int total = 0;
    u8 *buf;
    int hdr;
    int r;
    if (s->type == 2 && (s->flags & 8)) {
        return -28;
    }
    if ((s->type != 0 && s->type != 4) || (s->flags & 4)) {
    if (m->f28 != 0) {
        CPS_SocBind(m->f24, m->f26, m->f28);
    }
    hdr = W68_IsStream(s) ? 0x36 : 0x2a;
    buf = s->soc.sendBuffer;
    if (s->type == 0 || s->type == 4) {
        mss = SOCLi_GetOptimumSendBufLen(s->soc.sendBufferSize - hdr);
    } else {
        mss = s->soc.sendBufferSize - hdr;
    }
    for (;;) {
        int n = SOCLi_MemCpy((s32)(buf + hdr), mss, (u8 *)m);
        if (n <= 0) {
            break;
        }
        r = CPS_SocWrite(buf + hdr, n);
        if (r <= 0) {
            if (W68_IsStream(s)) {
                s->flags &= ~0xe;
                s->flags |= 0x80;
                CPS_TcpClose();
            }
            total = -76;
            break;
        }
        total += r;
    }
    } else {
        total = -76;
    }
    ctx->readPos = m->f20;
    OS_WakeupThread((OSThreadQueue *)((u8 *)&ctx->waitQueue));
    return total;
}

static inline s32 GetUnit(UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen *tcb) {
    if (tcb != NULL) {
        if (tcb->win != 0 && tcb->mss != 0) {
            s32 n = tcb->win;
            s32 m = tcb->mss;
            s32 lim = (*(UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen *)&SOCLiCPSConfig).mtu;
            if (n > m) {
                n = m;
            }
            if (n > lim) {
                n = lim;
            }
            return n * 2;
        } else {
            return (*(UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen *)&SOCLiCPSConfig).mtu * 2;
        }
    }
    return (*(UnkStruct_02121be0_SOCLi_GetOptimumSendBufLen *)&SOCLiCPSConfig).mtu * 2;
}

s32 SOCLi_GetOptimumSendBufLen(s32 size) {
    UnkStruct_Tcb_SOCLi_GetOptimumSendBufLen *tcb = (*(UnkStruct_02129724_SOCLi_GetOptimumSendBufLen *)&OSi_ThreadInfo).sock->tcb;
    u32 e = OS_DisableInterrupts();
    s32 unit = GetUnit(tcb);

    OS_RestoreInterrupts(e);
    if (unit > 0) {
        s32 q = size / unit;
        if (q > 0) {
            return unit * q;
        }
    }
    return size;
}

s32 SOCLi_MemCpy(s32 p0, s32 p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p2 + 0x14);
    s32 t1 = *(u32 *)((u8 *)p2 + 0x1c);
    s32 v2 = t0;
    s32 v3 = t1;
    if (t0 > (s32)p1) {
        v2 = (s32)p1;
        v3 = 0;
    } else {
        s32 v4 = v3;
        if (v3 > ((s32)p1 - v2)) {
            v4 = ((s32)p1 - v2);
        }
        v3 = v4;
    }
    if (v2 > 0) {
        ((s32 (*)())MI_CpuCopy)(*(u32 *)((u8 *)p2 + 0x10), p0, v2);
        *(u32 *)((u8 *)p2 + 0x10) = (*(u32 *)((u8 *)p2 + 0x10) + v2);
        *(u32 *)((u8 *)p2 + 0x14) = (*(u32 *)((u8 *)p2 + 0x14) - v2);
    }
    if (v3 > 0) {
        ((s32 (*)())MI_CpuCopy)(*(u32 *)((u8 *)p2 + 0x18), ((s32)p0 + v2), v3);
        *(u32 *)((u8 *)p2 + 0x18) = (*(u32 *)((u8 *)p2 + 0x18) + v3);
        *(u32 *)((u8 *)p2 + 0x1c) = (*(u32 *)((u8 *)p2 + 0x1c) - v3);
    }
    return (v2 + v3);
}

#pragma thumb reset

