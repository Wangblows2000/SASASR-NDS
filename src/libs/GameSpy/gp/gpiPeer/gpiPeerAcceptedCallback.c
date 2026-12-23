#include <nitro/types.h>

#pragma thumb on

extern char data_02110f2c[];
extern char data_02110f54[];
extern char data_02110f80[];
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);
typedef struct { u32 addr; } InAddr_020a997c;
char *SOC_InetNtoA(InAddr_020a997c ip);

static inline InAddr_020a997c MkAddr_020a997c(u32 v) {
    InAddr_020a997c a;
    a.addr = v;
    return a;
}

typedef struct {
    s32 state;
} Conn_020a997c;

Conn_020a997c *gpiGetPeerByAddr(void *p, u32 sock, u16 port);

void gpiPeerAcceptedCallback(u32 sock, u16 port, int a2, BOOL close, void *p) {
    Conn_020a997c *c = gpiGetPeerByAddr(p, sock, port);
    InAddr_020a997c a = MkAddr_020a997c(sock);
    if (c == 0) {
        gsDebugFormat(1, 0, 1, data_02110f2c, SOC_InetNtoA(a), port);
    } else if (close) {
        c->state = 0x6a;
        gsDebugFormat(1, 0, 8, data_02110f54, SOC_InetNtoA(a), port);
        return;
    }
    gsDebugFormat(1, 0, 8, data_02110f80, SOC_InetNtoA(a), port);
}

#pragma thumb reset
