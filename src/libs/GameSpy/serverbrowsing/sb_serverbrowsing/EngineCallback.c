#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 addr;
    u16 port;
} UnkAddr_020b2f9c;

typedef struct UnkStruct_020b2f9c {
    u8 pad[0x830];
    u32 addr;
    u16 port;
    u16 pad836;
    void (*cb)(struct UnkStruct_020b2f9c *c, s32 code, UnkAddr_020b2f9c *a, void *arg);
    void *arg;
} UnkStruct_020b2f9c;

void EngineCallback(void *unused, u32 ev, UnkAddr_020b2f9c *a, UnkStruct_020b2f9c *c) {
    switch (ev) {
    case 1:
        c->cb(c, 2, a, c->arg);
        break;
    case 0:
        c->cb(c, 1, a, c->arg);
        break;
    case 2:
        c->cb(c, 4, a, c->arg);
        break;
    case 3:
        c->cb(c, 6, a, c->arg);
        return;
    }
    if (a != 0 && a->addr == c->addr && a->port == c->port) {
        c->addr = 0;
    }
}

#pragma thumb reset
