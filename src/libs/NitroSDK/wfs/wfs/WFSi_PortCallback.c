#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 data;
    u32 size;
    u32 bit;
    u32 aid;
    u8 mac[6];
    u8 pad[2];
} UnkInfo_020486e4;

typedef struct {
    void *buf;
    s32 n;
    u32 mask;
} UnkSend_020486e4;

typedef struct {
    u8 pad0[8];
    u32 b0 : 1;
    u32 ready : 1;
    u32 b2 : 1;
    u32 active : 1;
    u32 busy : 1;
    u8 padc[0x20 - 0xc];
    void (*cb)(u32 arg, s32 kind, void *info);
    u32 arg;
    u8 pad28[0x3c - 0x28];
    u32 port;
    u8 buf[0x474 - 0x40];
    u16 f474;
    u16 f476;
    u8 pad478[0x5c8 - 0x478];
    u16 f5c8;
} UnkCtx_020486e4;

typedef struct {
    u8 pad0[4];
    u16 type;
    u8 pad6[0xc - 6];
    u32 data;
    u16 size;
    u16 aid;
    u8 mac[6];
    u8 pad1a[2];
    UnkCtx_020486e4 *ctx;
} UnkEvent_020486e4;

void WFSi_SendCallback(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u32 WM_SetMPDataToPortEx(void (*cb)(void), void *a, void *buf, u16 size, u16 mask, u16 port, u16 flag);

void WFSi_PortCallback(UnkEvent_020486e4 *ev) {
    UnkCtx_020486e4 *ctx = ev->ctx;
    UnkInfo_020486e4 info;
    UnkSend_020486e4 s;
    if (!ctx->ready || !ctx->active) {
        return;
    }
    info.aid = ev->aid;
    MI_CpuCopy8(ev->mac, info.mac, 6);
    info.data = ev->data;
    info.size = ev->size;
    info.bit = 1 << info.aid;
    switch (ev->type) {
    case 7:
        ctx->cb(ctx->arg, 2, &info.aid);
        break;
    case 9:
    case 0x1a:
        ctx->cb(ctx->arg, 3, &info.aid);
        break;
    case 0x15:
        ctx->cb(ctx->arg, 5, &info);
        if (ctx->ready && ctx->active && !ctx->busy) {
            u32 mask = 1;
            s.buf = ctx->buf;
            if (ctx->f5c8 == 0) {
                mask = 0xfffe;
            }
            s.mask = mask;
            s.n = ctx->f5c8 == 0 ? ctx->f474 : ctx->f476;
            ctx->cb(ctx->arg, 4, &s);
            if (s.n > 0) {
                ctx->busy = WM_SetMPDataToPortEx(WFSi_SendCallback, ctx, s.buf, *(volatile s32 *)&s.n, s.mask, ctx->port, 3) == 2;
            }
        }
        break;
    }
}

#pragma thumb reset
