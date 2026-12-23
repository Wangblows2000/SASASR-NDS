#include <nitro/types.h>

#pragma thumb on

typedef struct Req_020a8c48 {
    u8 pad[0x18];
    s32 id;
    u32 f1c;
    struct Req_020a8c48 *next;
} Req_020a8c48;

BOOL gpiFindOperation(u8 **p, Req_020a8c48 **out, s32 id) {
    Req_020a8c48 *c;
    for (c = *(Req_020a8c48 **)(*p + 0x5c4); c != 0; c = c->next) {
        if (c->id == id) {
            if (out != 0)
                *out = c;
            return TRUE;
        }
    }
    if (out != 0)
        *out = 0;
    return FALSE;
}

#pragma thumb reset
