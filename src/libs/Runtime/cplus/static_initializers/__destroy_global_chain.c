#include <nitro/types.h>

typedef struct DtorChain {
    struct DtorChain *next;
    void (*dtor)(void *obj, s32 flag);
    void *obj;
} DtorChain;

extern DtorChain *__global_destructor_chain;

#pragma thumb on

void __destroy_global_chain(void) {
    DtorChain *p;
    while ((p = __global_destructor_chain) != NULL) {
        __global_destructor_chain = p->next;
        p->dtor(p->obj, -1);
    }
}

#pragma thumb reset
