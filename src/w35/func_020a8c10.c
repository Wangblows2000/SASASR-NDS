#include <nitro/types.h>

#pragma thumb on

typedef struct Req_020a8c10 {
    u8 pad[0x20];
    struct Req_020a8c10 *next;
} Req_020a8c10;

void func_020a8bc4(void *p, Req_020a8c10 *r);

void func_020a8c10(u8 **p, Req_020a8c10 *r) {
    u8 *o = *p;
    Req_020a8c10 *prev = 0;
    Req_020a8c10 *c;
    for (c = *(Req_020a8c10 **)(o + 0x5c4); c != 0; c = c->next) {
        if (c == r) {
            if (prev == 0)
                *(Req_020a8c10 **)(o + 0x5c4) = c->next;
            else
                prev->next = r->next;
            func_020a8bc4(p, r);
            return;
        }
        prev = c;
    }
}

#pragma thumb reset
