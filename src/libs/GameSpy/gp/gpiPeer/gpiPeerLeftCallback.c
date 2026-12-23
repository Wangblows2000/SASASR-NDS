#include <nitro/types.h>

#pragma thumb on

extern char data_02110e70[];
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);
typedef struct { u32 addr; } InAddr_020a9860;
char *SOC_InetNtoA(InAddr_020a9860 ip);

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

Conn_020a9860 *gpiGetPeerByAddr(void *p, u32 sock, u16 port);

void gpiPeerLeftCallback(u32 sock, u16 port, int a2, void *p) {
    Conn_020a9860 *c = gpiGetPeerByAddr(p, sock, port);
    if (c != 0) {
        gsDebugFormat(1, 0, 8, data_02110e70, SOC_InetNtoA(MkAddr_020a9860(sock)), port, c->id);
        c->state = 0x6a;
    }
}

#pragma thumb reset
