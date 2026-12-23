#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u8 pad4[4];
    u32 ip;
    u16 port;
    u8 padE[0x1c - 0xe];
    char *buf;
    s32 cap;
    s32 used;
} Conn_020a989c;

extern char data_02110e98[];
extern char data_02110ee0[];
extern char data_02110d8c[];

Conn_020a989c *gpiGetPeerByAddr(u8 **p, u32 ip, u16 port);
Conn_020a989c *gpiAddPeer(u8 **p, u32 id, u32 a2);
typedef struct {
    u32 addr;
} InAddr_020a989c;

const char *SOC_InetNtoA(InAddr_020a989c ip);

static inline InAddr_020a989c MkAddr_020a989c(u32 v) {
    InAddr_020a989c a;
    a.addr = v;
    return a;
}
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *gsirealloc(void *p, u32 size);
void gsifree(void *p);
void gpiSetErrorString(void *p, const char *msg);
void gpiCallErrorCallback(u8 **p, u32 a, s32 type);
void memcpy(void *dst, const void *src, u32 n);

void gpiPeerMessageCallback(u32 ip, u16 port, const char *data, s32 len, s32 unused, void *arg) {
    u8 **p = arg;
    Conn_020a989c *c;
    char *buf;
    char *nb;
    s32 used;
    s32 cap;
    s32 grow;
    InAddr_020a989c a;
    a = MkAddr_020a989c(ip);
    c = gpiGetPeerByAddr(p, ip, port);
    if (c == 0) {
        c = gpiAddPeer(p, -1, 0);
        if (c != 0) {
            c->state = 0x68;
            c->ip = ip;
            c->port = port;
        } else {
            gsDebugFormat(1, 2, 1, data_02110e98, SOC_InetNtoA(a), port);
            return;
        }
    }
    buf = c->buf;
    used = c->used;
    cap = c->cap;
    if (len > cap - used) {
        grow = 0x800;
        if (len >= 0x800)
            grow = len;
        cap = used + grow;
        nb = gsirealloc(buf, cap + 1);
        if (nb == 0) {
            gsDebugFormat(1, 2, 1, data_02110ee0, SOC_InetNtoA(a), port);
            gsifree(buf);
            gpiSetErrorString(p, data_02110d8c);
            gpiCallErrorCallback(p, 1, 0);
            return;
        }
        buf = nb;
    }
    memcpy(buf + used, data, len);
    c->buf = buf;
    c->used += len;
    c->cap = cap;
    buf[c->used] = 0;
}

#pragma thumb reset
