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

int func_020a8b54(void *p, u32 a, u32 b, Req_020a9604 **out, u32 c, u32 d, u32 e);
int func_020a831c(void *p, u32 a1, u32 a2);

int func_020a9604(void *p, Conn_020a9604 *c) {
    Req_020a9604 *r;
    int ret = func_020a8b54(p, 2, 0, &r, 0, 0, 0);
    if (ret != 0)
        return ret;
    ret = func_020a831c(p, c->id, r->id);
    if (ret != 0)
        return ret;
    c->state = 0x65;
    return 0;
}

#pragma thumb reset
