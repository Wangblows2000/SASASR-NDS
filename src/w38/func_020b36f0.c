#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x7d8];
    void *head;
} UnkCtx_020b36f0;

void func_020b29dc(void *p, void *next);

void func_020b36f0(UnkCtx_020b36f0 *c, void *p) {
    if (c->head == 0) {
        func_020b29dc(p, 0);
    } else {
        func_020b29dc(p, c->head);
    }
    c->head = p;
}

#pragma thumb reset
