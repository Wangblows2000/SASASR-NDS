#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 aid;
    u8 mac[6];
    u8 pad[2];
} UnkPeer_02048aa4;

typedef struct {
    u32 init : 1;
    u32 ready : 1;
    u32 connected : 1;
    u32 active : 1;
    u32 busy : 1;
} UnkFlags_02048aa4;

typedef struct {
    void *buf;
    s32 n;
    u32 mask;
} UnkSend_02048aa4;

typedef struct {
    u8 pad0[8];
    UnkFlags_02048aa4 fl;
    u8 padc[0x20 - 0xc];
    void (*cb)(u32 arg, s32 kind, void *info);
    u32 arg;
    u8 pad28[0x3c - 0x28];
    u32 port;
    u8 buf[0x440 - 0x40];
    u8 f440[0x474 - 0x440];
    u16 f474;
    u16 f476;
    u8 pad478[0x520 - 0x478];
    u8 mac[6];
    u8 pad526[0x5c8 - 0x526];
    u16 aid;
} UnkCtx_02048aa4;

extern UnkCtx_02048aa4 data_02117860;
void func_020486e4(void);
void func_02048634(void);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_020de654(u16 port, void (*cb)(void), void *arg);
s32 func_020de6e8(void *p);
void func_020d86f4(void);
void func_020d5208(const void *src, void *dst, u32 n);
u32 func_020df19c(void (*cb)(void), void *a, void *buf, u16 size, u16 mask, u16 port, u16 flag);

void func_02048aa4(void) {
    UnkCtx_02048aa4 *ctx = &data_02117860;
    UnkPeer_02048aa4 peer;
    UnkSend_02048aa4 s;
    u32 en = func_020d83fc();
    if (data_02117860.fl.init && !data_02117860.fl.ready) {
        if (func_020de654(ctx->port, func_020486e4, ctx)) {
            func_020d86f4();
        }
        if (func_020de6e8(ctx->f440)) {
            func_020d86f4();
        }
        ctx->fl.ready = 1;
        if (ctx->fl.ready && ctx->fl.connected && !ctx->fl.active) {
            peer.aid = ctx->aid;
            func_020d5208(ctx->mac, peer.mac, 6);
            ctx->cb(ctx->arg, 1, &peer);
            ctx->fl.active = 1;
        }
        if (ctx->fl.ready && ctx->fl.active && !ctx->fl.busy) {
            s.buf = ctx->buf;
            s.mask = ctx->aid == 0 ? 0xfffe : 1;
            s.n = ctx->aid == 0 ? ctx->f474 : ctx->f476;
            ctx->cb(ctx->arg, 4, &s);
            if (s.n > 0) {
                ctx->fl.busy = func_020df19c(func_02048634, ctx, s.buf, *(volatile s32 *)&s.n, s.mask, ctx->port, 3) == 2;
            }
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
