#include <nitro/types.h>

#pragma thumb on

typedef struct Conn_020a95a4 {
    s32 state;
    u32 f4;
    u8 pad0[8];
    u32 id;
    s32 timeout;
    u8 pad1[0x3c - 0x18];
    void *q;
    u32 f40;
    u32 f44;
    u32 f48;
    struct Conn_020a95a4 *next;
} Conn_020a95a4;

void *gsimalloc(u32 size);
void memset(void *dst, int v, u32 n);
s32 gsiTimeInSec(int a);
void gpiFreeMessage(void);
void *ArrayNew(int a, int b, void (*cb)(void));

Conn_020a95a4 *gpiAddPeer(u8 **p, u32 id, u32 a2) {
    u8 *o = *p;
    Conn_020a95a4 *c = gsimalloc(0x50);
    if (c == 0)
        return 0;
    memset(c, 0, 0x50);
    c->state = 0x64;
    c->f4 = a2;
    c->id = id;
    c->timeout = gsiTimeInSec(0) + 10000;
    c->next = *(Conn_020a95a4 **)(o + 0x5d4);
    c->q = ArrayNew(0x18, 0, gpiFreeMessage);
    *(Conn_020a95a4 **)(o + 0x5d4) = c;
    c->f44 = 0;
    c->f48 = 0;
    c->f40 = 0;
    return c;
}

#pragma thumb reset
