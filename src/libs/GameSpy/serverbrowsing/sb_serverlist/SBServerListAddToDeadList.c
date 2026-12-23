#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x7d8];
    void *head;
} UnkCtx_020b36f0;

void SBServerSetNext(void *p, void *next);

void SBServerListAddToDeadList(UnkCtx_020b36f0 *c, void *p) {
    if (c->head == 0) {
        SBServerSetNext(p, 0);
    } else {
        SBServerSetNext(p, c->head);
    }
    c->head = p;
}

#pragma thumb reset
