#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf8];
    int size;
    u8 *base;
    u16 used;
    u8 pad102[0x10c - 0x102];
    void *ifp;
} W68SockCtx8;

typedef struct {
    u8 pad0[0xa];
    u16 fa;
    u8 padc[0xa4 - 0xc];
    W68SockCtx8 *ctx;
    u8 pada8[0xaf - 0xa8];
    s8 type;
    u16 fb0;
    u16 fb2;
    u32 fb4;
} W68Sock8;

typedef struct {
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
} W68SendMsg;

W68SendMsg *SOCLi_CreateCommandPacket(void (*cb)(void), void *ifp, int flags);
void SOCLi_WriteCallBack(void);
void MI_CpuCopy(const void *src, void *dst, u32 n);
u16 CPS_SocGetEport(void);
int SOCLi_ExecCommandPacketInSendPipe(void *ifp, W68SendMsg *m);

int SOCLi_ExecWriteCommand(W68Sock8 *s, const u8 *buf, int len, int off, u16 port, u32 addr, int flags) {
    W68SockCtx8 *ctx = s->ctx;
    W68SendMsg *m;
    u8 *base;
    int size;
    int end;
    int first;
    u16 saved;
    m = SOCLi_CreateCommandPacket(SOCLi_WriteCallBack, ctx->ifp, flags);
    if (m == 0) {
        return -33;
    }
    m->fd = ((flags & 1) && s->type != 1) ? 3 : 0;
    base = ctx->base;
    size = ctx->size;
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
        MI_CpuCopy(buf + first, base, off);
    }
    MI_CpuCopy(buf, m->p1, m->n1);
    saved = ctx->used;
    m->f20 = off;
    ctx->used = m->f20;
    if (s->type == 1) {
        if (s->fb0 == 0) {
            s->fb0 = CPS_SocGetEport();
            s->fa = s->fb0;
        }
        m->f24 = s->fb0;
        if (s->fb4 == 0 || addr != 0) {
            m->f28 = addr;
            m->f26 = port;
        } else {
            m->f28 = s->fb4;
            m->f26 = s->fb2;
        }
    } else {
        m->f28 = 0;
    }
    if (SOCLi_ExecCommandPacketInSendPipe(ctx->ifp, m)) {
        ctx->used = saved;
        len = 0;
    }
    return len;
}

#pragma thumb reset
