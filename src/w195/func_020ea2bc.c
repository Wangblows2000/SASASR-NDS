#include <nitro/types.h>

typedef struct DtorChain {
    struct DtorChain *next;
    void (*dtor)(void *obj, s32 flag);
    void *obj;
} DtorChain;

extern DtorChain *data_0212ce58;

#pragma thumb on

void func_020ea2bc(void) {
    DtorChain *p;
    while ((p = data_0212ce58) != NULL) {
        data_0212ce58 = p->next;
        p->dtor(p->obj, -1);
    }
}

#pragma thumb reset
