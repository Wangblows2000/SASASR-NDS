#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x7d8];
    void *head;
} UnkCtx_020b3760;

void *func_020b29e0(void *p);
void func_020b284c(void **pp);

void func_020b3760(UnkCtx_020b3760 *c) {
    void *cur;
    void *next;
    if (c->head == 0) {
        return;
    }
    cur = c->head;
    while (cur != 0) {
        next = func_020b29e0(cur);
        func_020b284c(&cur);
        cur = next;
    }
    c->head = 0;
}

#pragma thumb reset
