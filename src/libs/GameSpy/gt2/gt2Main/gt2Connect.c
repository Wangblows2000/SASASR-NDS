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

BOOL gt2StringToAddress(const char *url, u32 *ip, u16 *port);
int gti2NewOutgoingConnection(void *ctx, Conn_020ad554 **out, u32 ip, u16 port);
int gti2StartConnectionAttempt(Conn_020ad554 *c, s32 a, s32 b, s32 d);
void gti2FreeSocketConnection(Conn_020ad554 *c);
void gt2Think(void *ctx);
void msleep(s32 ms);

int gt2Connect(void *ctx, Conn_020ad554 **out, const char *url, s32 a3, s32 a4, s32 a5, s32 a6, BOOL block) {
    Conn_020ad554 *c;
    u32 ip;
    u16 port;
    u32 h;
    int r;
    BOOL done;
    if (!gt2StringToAddress(url, &ip, &port) || ip == 0 || port == 0)
        return 4;
    h = ((ip >> 24) & 0xff) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    if ((h & 0xe0000000) == 0xe0000000)
        return 4;
    r = gti2NewOutgoingConnection(ctx, &c, ip, port);
    if (r != 0)
        return r;
    c->f20 = a5;
    r = gti2StartConnectionAttempt(c, a3, a4, a6);
    if (r != 0) {
        gti2FreeSocketConnection(c);
        return r;
    }
    if (!block) {
        if (out != 0)
            *out = c;
        return 0;
    }
    c->busy++;
    do {
        gt2Think(ctx);
        done = TRUE;
        if (c->state < 5)
            done = FALSE;
        if (!done)
            msleep(1);
    } while (!done);
    c->busy--;
    if (c->state == 5)
        *out = c;
    return c->result;
}

#pragma thumb reset
