#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_read.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_list.h"

typedef struct UnkStruct_Msg_SOCLi_ExecReadCommand UnkStruct_Msg_SOCLi_ExecReadCommand;
typedef struct UnkStruct_RecvInfo UnkStruct_RecvInfo;
typedef struct UnkStruct_SockCtx_SOCLi_ReadCPSBuffer UnkStruct_SockCtx_SOCLi_ReadCPSBuffer;
typedef struct W68SockCtx W68SockCtx;

struct UnkStruct_Msg_SOCLi_ExecReadCommand {
    u8 pad[0x10];
    void *buf;
    s32 len;
    s32 a3;
    s32 a4;
};

struct UnkStruct_RecvInfo {
    u8 pad[8];
    u8 state;
    u8 pad9;
    u16 port;
    u8 padc[0xc];
    u16 port2;
    u8 pad1a[2];
    u32 addr;
    u8 pad20[0x2c];
    u8 *buf;
    s32 len;
};

struct UnkStruct_SockCtx_SOCLi_ReadCPSBuffer {
    u8 pad[0xc4];
    UnkStruct_RecvInfo *info;
    u8 pad2[0x30];
    s32 offset;
};

struct W68SockCtx {
    u8 pad0[0xe0];
    u8 mutex[0x18];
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

int SOCLi_ReadFrom(SOCLSocket *s, void *buf, int len, int a3, int a4, int flags) {
    int blk;
    W68SockCtx *ctx;
    int r;
    if (SOCL_SocketIsInvalid((s32)s)) {
        return -28;
    }
    if ((flags & 4) || s->isBlocking == 0) {
        if (s->type == 4) {
            return -28;
        }
        blk = 0;
    } else {
        if (OS_GetProcMode() == 0x12) {
            return -28;
        }
        blk = 1;
    }
    if (!W68_IsOpen(s)) {
        return -39;
    }
    if (W68_IsStream(s)) {
        if (!(s->flags & 4) || (s->flags & 8)) {
            return -56;
        }
    }
    ctx = (W68SockCtx *)s->rcvPipe;
    if (!(blk & 1)) {
        if (!OS_TryLockMutex((W49MutexRaw *)ctx->mutex)) {
            return -6;
        }
    } else {
        OS_LockMutex((OSMutex *)ctx->mutex);
    }
    r = SOCLi_ReadAndConsumeBuffer(s, buf, len, a3, a4, blk, flags);
    OS_UnlockMutex((s32)ctx->mutex);
    return r;
}

s32 SOCLi_ReadAndConsumeBuffer(SOCLSocket *s, void *buf, s32 len, s32 a3, s32 a4, s32 a5, s32 flags) {
    SOCLRecvPipe *ctx = s->rcvPipe;
    BOOL use = ((flags & 2) && ctx != NULL) ? TRUE : FALSE;
    s8 saved;
    s32 ret;

    if (use) {
        saved = ctx->isPeek;
        ctx->isPeek = 1;
    }
    if (s->type == 1) {
        ret = SOCLi_ReadUdpBuffer(s, buf, len, (u16 *)a3, (u32 *)a4, a5);
    } else {
        ret = SOCLi_ReadBuffer(s, buf, len, a3, a4, a5);
        if (ret >= 0) {
            SOCLi_ConsumeBuffer(s);
        }
    }
    if (use) {
        ctx->isPeek = saved;
    }
    return ret;
}

s32 SOCLi_ReadBuffer(SOCLSocket *s, void *buf, s32 len, s32 a3, s32 a4, s32 flags) {
    s32 ret;

    if (s->type == 4) {
        return SOCLi_ExecReadCommand(s, buf, len, a3, a4);
    }
    ret = SOCLi_CopyCPSBuffer(s, buf, len, (u16 *)a3, (u32 *)a4);
    if (ret == -6 && (flags & 1)) {
        ret = SOCLi_ExecReadCommand(s, buf, len, a3, a4);
    }
    return ret;
}

int SOCLi_CopyCPSBuffer(SOCLSocket *s, void *buf, int len, u16 *port, u32 *addr) {
    int n;
    u32 a;
    u16 ports[2];
    int en = OS_DisableInterrupts();
    void *p;
    int r;
    SOCLRecvPipe *ctx;
    p = SOCLi_ReadCPSBuffer(s, (s32 *)&n, &ports[1], &ports[0], &a);
    if (p != 0) {
        r = n;
        if (r == 0) {
            r = -6;
        } else {
            if (len > r) {
                len = r;
            }
            if (W68_IsStream(s)) {
                r = len;
            }
            ((void (*)(const void *, void *, u32))MI_CpuCopy)(p, buf, len);
            ctx = s->rcvPipe;
            if (ctx->isPeek == 0) {
                ctx->consumed += r;
            }
        }
    } else {
        if (n == 0) {
            r = 0;
        } else {
            r = -28;
        }
        s->flags &= ~6;
    }
    if (r >= 0) {
        if (port != 0 && addr != 0) {
            *port = ports[0];
            *addr = a;
        }
        if (s->localPort == 0) {
            s->localPort = ports[1];
        }
    }
    OS_RestoreInterrupts(en);
    return r;
}

u8 *SOCLi_ReadCPSBuffer(SOCLSocket *s, s32 *outLen, u16 *outPort, u16 *outPort2, u32 *outAddr) {
    UnkStruct_SockCtx_SOCLi_ReadCPSBuffer *ctx = (UnkStruct_SockCtx_SOCLi_ReadCPSBuffer *)s->rcvPipe;
    UnkStruct_RecvInfo *info = ctx->info;
    s32 off = ctx->offset;
    s32 n = info->len - off;

    if (n >= 0) {
        *outPort = info->port;
        *outPort2 = info->port2;
        *outAddr = info->addr;
        *outLen = n;
        if (n == 0 && info->state != 4) {
            return NULL;
        }
    } else {
        *outLen = -1;
        return NULL;
    }
    return info->buf + off;
}

s32 SOCLi_ExecReadCommand(void *s, void *buf, s32 len, s32 a3, s32 a4) {
    UnkStruct_Msg_SOCLi_ExecReadCommand *msg = ((UnkStruct_Msg_SOCLi_ExecReadCommand * (*)(void *, void *, s32))SOCLi_CreateCommandPacket)(SOCLi_ReadCallBack, s, 1);
    msg->buf = buf;
    msg->len = len;
    msg->a3 = a3;
    msg->a4 = a4;
    return ((s32 (*)(void *, UnkStruct_Msg_SOCLi_ExecReadCommand *))SOCLi_ExecCommandPacketInRecvPipe)(s, msg);
}

int SOCLi_ReadCallBack(SOCLCommandPacket *m) {
    SOCLSocket *s = m->socket;
    u32 len = m->arg.bind.remoteIp;
    SOCLRecvPipe *ctx = s->rcvPipe;
    void *buf = m->arg.read.buf;
    u16 *port = m->arg.read.port;
    u32 *addr = m->arg.read.addr;
    int start = *(volatile int *)&ctx->consumed;
    int n;
    void *p;
    int r;
    for (;;) {
        p = (void *)CPS_SocRead((u8 *)&n);
        if (p == 0) {
            break;
        }
        if (n - start > 0) {
            break;
        }
        if (W68_IsStream(s) && s->soc.state != 4) {
            p = 0;
            break;
        }
        OS_Sleep(10);
    }
    if (s->flags & 0x80) {
        return -15;
    }
    if (s->type == 4) {
        if (p == 0) {
            return 0;
        }
        if (len > n) {
            len = n;
        }
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(p, buf, len);
        CPS_SocConsume(len);
        return len;
    }
    if (p != 0) {
        r = SOCLi_CopyCPSBuffer(s, buf, len, port, addr);
    } else {
        r = 0;
    }
    if (r <= 0) {
        return r;
    }
    if (ctx->consumed >= ctx->consumeThreshold) {
        SOCLi_ConsumeCPSBuffer((s32)s);
    }
    return r;
}

s32 SOCLi_ConsumeBuffer(SOCLSocket *s) {
    void *msg;

    if (s->rcvPipe->consumed < s->rcvPipe->consumeThreshold) {
        return 0;
    }
    s32 ret = 0;
    msg = ((void * (*)(void *, void *, s32))SOCLi_CreateCommandPacket)(SOCLi_ConsumeCallBack, s, 0);
    if (msg == NULL) {
        return -33;
    }
    ret = ((s32 (*)(void *, void *))SOCLi_ExecCommandPacketInRecvPipe)(s, msg);
    return ret;
}

void SOCLi_ConsumeCallBack(u8 *p0) {
    SOCLi_ConsumeCPSBuffer(*(u32 *)((u8 *)p0 + 0x4));
}

s32 SOCLi_ConsumeCPSBuffer(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0xa0);
    s32 t1 = OS_DisableInterrupts();
    u32 t2 = *(u32 *)(t0 + 0xf8);
    if (t2 != 0) {
        *(u32 *)(t0 + 0xf8) = 0;
        CPS_SocConsume(t2);
    }
    OS_RestoreInterrupts(t1);
    return t2;
}

int SOCLi_ReadUdpBuffer(SOCLSocket *s, void *buf, int len, u16 *port, u32 *addr, int flags) {
    SOCLRecvPipe *ctx = s->rcvPipe;
    int en = OS_DisableInterrupts();
    SOCLUdpPacket *pkt = ctx->udpHead;
    int ret;
    if (pkt == 0) {
        int blk = flags & 1;
        do {
            if (!blk) {
                ret = -6;
                break;
            }
            OS_SleepThread((s32)((u8 *)&ctx->udpQueue));
            if (SOCL_SocketIsInvalid((s32)s) || !W68_IsOpen(s)) {
                ret = -56;
                break;
            }
            pkt = ctx->udpHead;
        } while (pkt == 0);
    }
    if (pkt != 0) {
        if (len > pkt->length) {
            len = pkt->length;
        }
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(pkt->data, buf, len);
        if (port != 0) {
            *port = pkt->port;
        }
        if (addr != 0) {
            *addr = pkt->addr;
        }
        ret = pkt->length;
        if (ctx->isPeek == 0) {
            ctx->udpHead = pkt->next;
            if (pkt->next == 0) {
                ctx->udpTail = 0;
            }
            SOCLiConfigPtr->free(pkt);
            ctx->udpUsed -= (u16)ret;
        }
    }
    OS_RestoreInterrupts(en);
    return ret;
}

int SOCLi_UdpRecvCallback(const void *data, u32 len, SOCLSocket *s) {
    SOCLRecvPipe *ctx = s->rcvPipe;
    int en = OS_DisableInterrupts();
    SOCLUdpPacket *pkt;
    if (ctx->udpMax >= ctx->udpUsed + len) {
        pkt = SOCLiConfigPtr->alloc(len + 0xc);
        if (pkt != 0) {
            ctx->udpUsed += (u16)len;
            pkt->next = 0;
            pkt->length = len;
            pkt->port = s->soc.remotePort;
            pkt->addr = s->soc.remoteIp;
            ((void (*)(const void *, void *, u32))MI_CpuCopy)(data, pkt->data, len);
            if (ctx->udpTail != 0) {
                (*(SOCLUdpPacket *volatile *)&ctx->udpTail)->next = pkt;
            }
            ctx->udpTail = pkt;
            if (ctx->udpHead == 0) {
                ctx->udpHead = pkt;
            }
        } else {
            SOCLi_CheckCount.noMemory++;
        }
    } else {
        SOCLi_CheckCount.bufferFull++;
    }
    if (s->localPort == 0) {
        s->localPort = s->soc.localPort;
    }
    s->soc.remotePort = s->soc.boundRemotePort;
    s->soc.remoteIp = s->soc.boundRemoteIp;
    OS_WakeupThread((OSThreadQueue *)((u8 *)&ctx->udpQueue));
    OS_RestoreInterrupts(en);
    return 1;
}

#pragma thumb reset

