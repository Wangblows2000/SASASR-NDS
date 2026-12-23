#include <nitro/types.h>

#pragma thumb on

typedef struct Req_020a8c78 {
    s32 a;
    u32 b;
    u32 c;
    u8 pad[0x20 - 0xc];
    struct Req_020a8c78 *next;
} Req_020a8c78;

BOOL gpiOperationsAreBlocking(u8 **p) {
    Req_020a8c78 *c;
    for (c = *(Req_020a8c78 **)(*p + 0x5c4); c != 0; c = c->next) {
        if (c->c != 0 && c->a != 3)
            return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
