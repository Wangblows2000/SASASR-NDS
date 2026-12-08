#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xa8];
    void (*cb)(u32 ip, u16 port, void *arg);
    u8 padac[0x58];
    u32 ip;
    u16 port;
    u16 pad10a;
    void *arg;
} UnkStruct_020b0fd4;

extern char data_02112b94[];
extern char data_02112ba0[];
s32 func_020dae88(const char *s, const char *fmt, ...);
typedef struct { u32 addr; } InAddr_020b0fd4;
char *func_020b8e1c(InAddr_020b0fd4 ip);

static inline InAddr_020b0fd4 MkAddr_020b0fd4(u32 v) {
    InAddr_020b0fd4 a;
    a.addr = v;
    return a;
}
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

void func_020b0fd4(UnkStruct_020b0fd4 *c, const char *str) {
    u32 ip;
    s32 p;
    u16 port;
    func_020dae88(str, data_02112b94, &ip, &p);
    port = p;
    ip = (u8)(ip >> 24) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    if (ip != 0 && port != 0) {
        func_0209c578(3, 0, 8, data_02112ba0, func_020b8e1c(MkAddr_020b0fd4(ip)), port);
        if (c->ip != ip || c->port != port) {
            c->ip = ip;
            c->port = port;
            c->cb(ip, port, c->arg);
        }
    }
}

#pragma thumb reset
