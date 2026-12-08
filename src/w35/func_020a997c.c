#include <nitro/types.h>

#pragma thumb on

extern char data_02110f2c[];
extern char data_02110f54[];
extern char data_02110f80[];
void func_0209c578(int a, int b, int c, const char *fmt, ...);
typedef struct { u32 addr; } InAddr_020a997c;
char *func_020b8e1c(InAddr_020a997c ip);

static inline InAddr_020a997c MkAddr_020a997c(u32 v) {
    InAddr_020a997c a;
    a.addr = v;
    return a;
}

typedef struct {
    s32 state;
} Conn_020a997c;

Conn_020a997c *func_020a9564(void *p, u32 sock, u16 port);

void func_020a997c(u32 sock, u16 port, int a2, BOOL close, void *p) {
    Conn_020a997c *c = func_020a9564(p, sock, port);
    InAddr_020a997c a = MkAddr_020a997c(sock);
    if (c == 0) {
        func_0209c578(1, 0, 1, data_02110f2c, func_020b8e1c(a), port);
    } else if (close) {
        c->state = 0x6a;
        func_0209c578(1, 0, 8, data_02110f54, func_020b8e1c(a), port);
        return;
    }
    func_0209c578(1, 0, 8, data_02110f80, func_020b8e1c(a), port);
}

#pragma thumb reset
