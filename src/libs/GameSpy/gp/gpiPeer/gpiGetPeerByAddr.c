#include <nitro/types.h>

#pragma thumb on

typedef struct Conn_020a9564 {
    u8 pad0[8];
    u32 sock;
    u16 port;
    u8 pad1[0x4c - 0xe];
    struct Conn_020a9564 *next;
} Conn_020a9564;

Conn_020a9564 *gpiGetPeerByAddr(u8 **p, u32 sock, u16 port) {
    u8 *o = *p;
    Conn_020a9564 *c;
    if (sock == 0 && port == 0)
        return 0;
    for (c = *(Conn_020a9564 **)(o + 0x5d4); c != 0; c = c->next) {
        if (c->sock == sock && c->port == port)
            return c;
    }
    return 0;
}

#pragma thumb reset
