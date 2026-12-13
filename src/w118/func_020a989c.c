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

Conn_020a989c *func_020a9564(u8 **p, u32 ip, u16 port);
Conn_020a989c *func_020a95a4(u8 **p, u32 id, u32 a2);
typedef struct {
    u32 addr;
} InAddr_020a989c;

const char *func_020b8e1c(InAddr_020a989c ip);

static inline InAddr_020a989c MkAddr_020a989c(u32 v) {
    InAddr_020a989c a;
    a.addr = v;
    return a;
}
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *func_0209c68c(void *p, u32 size);
void func_0209c69c(void *p);
void func_020abe88(void *p, const char *msg);
void func_020a5dac(u8 **p, u32 a, s32 type);
void func_020e1294(void *dst, const void *src, u32 n);

void func_020a989c(u32 ip, u16 port, const char *data, s32 len, s32 unused, void *arg) {
    u8 **p = arg;
    Conn_020a989c *c;
    char *buf;
    char *nb;
    s32 used;
    s32 cap;
    s32 grow;
    InAddr_020a989c a;
    a = MkAddr_020a989c(ip);
    c = func_020a9564(p, ip, port);
    if (c == 0) {
        c = func_020a95a4(p, -1, 0);
        if (c != 0) {
            c->state = 0x68;
            c->ip = ip;
            c->port = port;
        } else {
            func_0209c578(1, 2, 1, data_02110e98, func_020b8e1c(a), port);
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
        nb = func_0209c68c(buf, cap + 1);
        if (nb == 0) {
            func_0209c578(1, 2, 1, data_02110ee0, func_020b8e1c(a), port);
            func_0209c69c(buf);
            func_020abe88(p, data_02110d8c);
            func_020a5dac(p, 1, 0);
            return;
        }
        buf = nb;
    }
    func_020e1294(buf + used, data, len);
    c->buf = buf;
    c->used += len;
    c->cap = cap;
    buf[c->used] = 0;
}

#pragma thumb reset
