#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x7d8];
    void *head;
} UnkCtx_020b3760;

void *SBServerGetNext(void *p);
void SBServerFree(void **pp);

void SBFreeDeadList(UnkCtx_020b3760 *c) {
    void *cur;
    void *next;
    if (c->head == 0) {
        return;
    }
    cur = c->head;
    while (cur != 0) {
        next = SBServerGetNext(cur);
        SBServerFree(&cur);
        cur = next;
    }
    c->head = 0;
}

#pragma thumb reset
