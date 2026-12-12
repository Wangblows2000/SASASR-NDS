#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    s32 state;
    u8 pad10[0x18 - 0x10];
    s32 result;
    u8 pad1c[0x20 - 0x1c];
    s32 f20;
    s32 busy;
} Conn_020ad554;

BOOL func_020af1f8(const char *url, u32 *ip, u16 *port);
int func_020ad1b4(void *ctx, Conn_020ad554 **out, u32 ip, u16 port);
int func_020ad1ec(Conn_020ad554 *c, s32 a, s32 b, s32 d);
void func_020aef28(Conn_020ad554 *c);
void func_020ad51c(void *ctx);
void func_0209c1d4(s32 ms);

int func_020ad554(void *ctx, Conn_020ad554 **out, const char *url, s32 a3, s32 a4, s32 a5, s32 a6, BOOL block) {
    Conn_020ad554 *c;
    u32 ip;
    u16 port;
    u32 h;
    int r;
    BOOL done;
    if (!func_020af1f8(url, &ip, &port) || ip == 0 || port == 0)
        return 4;
    h = ((ip >> 24) & 0xff) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    if ((h & 0xe0000000) == 0xe0000000)
        return 4;
    r = func_020ad1b4(ctx, &c, ip, port);
    if (r != 0)
        return r;
    c->f20 = a5;
    r = func_020ad1ec(c, a3, a4, a6);
    if (r != 0) {
        func_020aef28(c);
        return r;
    }
    if (!block) {
        if (out != 0)
            *out = c;
        return 0;
    }
    c->busy++;
    do {
        func_020ad51c(ctx);
        done = TRUE;
        if (c->state < 5)
            done = FALSE;
        if (!done)
            func_0209c1d4(1);
    } while (!done);
    c->busy--;
    if (c->state == 5)
        *out = c;
    return c->result;
}

#pragma thumb reset
