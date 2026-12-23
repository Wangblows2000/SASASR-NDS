#include <nitro/types.h>

#pragma thumb on

typedef struct Conn_020a9544 {
    u8 pad0[0x10];
    u32 id;
    u8 pad1[0x4c - 0x14];
    struct Conn_020a9544 *next;
} Conn_020a9544;

Conn_020a9544 *gpiGetPeerByProfile(u8 **p, u32 id) {
    Conn_020a9544 *c;
    for (c = *(Conn_020a9544 **)(*p + 0x5d4); c != 0; c = c->next) {
        if (c->id == id)
            return c;
    }
    return 0;
}

#pragma thumb reset
