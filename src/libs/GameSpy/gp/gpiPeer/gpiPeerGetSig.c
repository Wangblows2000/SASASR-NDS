#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x18];
    u32 id;
} Req_020a9604;

typedef struct {
    s32 state;
    u8 pad[0xc];
    u32 id;
} Conn_020a9604;

int gpiAddOperation(void *p, u32 a, u32 b, Req_020a9604 **out, u32 c, u32 d, u32 e);
int gpiSendGetInfo(void *p, u32 a1, u32 a2);

int gpiPeerGetSig(void *p, Conn_020a9604 *c) {
    Req_020a9604 *r;
    int ret = gpiAddOperation(p, 2, 0, &r, 0, 0, 0);
    if (ret != 0)
        return ret;
    ret = gpiSendGetInfo(p, c->id, r->id);
    if (ret != 0)
        return ret;
    c->state = 0x65;
    return 0;
}

#pragma thumb reset
