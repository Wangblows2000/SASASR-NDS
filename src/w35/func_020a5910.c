#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a5910;

typedef struct {
    u8 pad0[8];
    u32 sock;
    u16 port;
    u8 pad1[0x2c - 0xe];
    Buf_020a5910 buf;
    s32 pos;
    void *q;
} Conn_020a5910;

BOOL func_0209ae5c(void *q);
u16 func_0209ea3c(u32 sock, u16 port);
void func_0209e6d4(u32 sock, u16 port, void *dst, const char *src, s32 n, int f);
int func_020a5770(void *p, Buf_020a5910 *b, const char *s, s32 n);

int func_020a5910(u8 **p, Conn_020a5910 *c, const char *src, s32 n) {
    u8 *o = *p;
    s32 done = 0;
    int r;
    if (n == 0)
        return 0;
    if (c->buf.len - c->pos == 0 && !func_0209ae5c(c->q)) {
        if (n <= func_0209ea3c(c->sock, c->port) - 0x17) {
            func_0209e6d4(c->sock, c->port, o + 0x220, src, n, 1);
            done = n;
            n = 0;
        } else {
            u16 avail = func_0209ea3c(c->sock, c->port);
            if (avail > 0x17) {
                done = avail - 0x17;
                func_0209e6d4(c->sock, c->port, o + 0x220, src, done, 1);
                n -= done;
            }
        }
    }
    if (n != 0) {
        r = func_020a5770(p, &c->buf, src + done, n);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset
