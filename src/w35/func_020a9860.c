#include <nitro/types.h>

#pragma thumb on

extern char data_02110e70[];
void func_0209c578(int a, int b, int c, const char *fmt, ...);
typedef struct { u32 addr; } InAddr_020a9860;
char *func_020b8e1c(InAddr_020a9860 ip);

static inline InAddr_020a9860 MkAddr_020a9860(u32 v) {
    InAddr_020a9860 a;
    a.addr = v;
    return a;
}

typedef struct {
    s32 state;
    u8 pad[0xc];
    u32 id;
} Conn_020a9860;

Conn_020a9860 *func_020a9564(void *p, u32 sock, u16 port);

void func_020a9860(u32 sock, u16 port, int a2, void *p) {
    Conn_020a9860 *c = func_020a9564(p, sock, port);
    if (c != 0) {
        func_0209c578(1, 0, 8, data_02110e70, func_020b8e1c(MkAddr_020a9860(sock)), port, c->id);
        c->state = 0x6a;
    }
}

#pragma thumb reset
