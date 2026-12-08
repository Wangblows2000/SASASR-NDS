#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *list;
} UnkStruct_020b3e90;

int func_0209ae5c(void *l);
u32 *func_0209ae60(void *l, int i);
void func_0209ae30(void *l);
void func_020b3830(UnkStruct_020b3e90 *o, u32 key);

void func_020b3e90(UnkStruct_020b3e90 *o) {
    if (o->list != 0) {
        int i;
        for (i = 0; i < func_0209ae5c(o->list); i++) {
            func_020b3830(o, *func_0209ae60(o->list, i));
        }
        func_0209ae30(o->list);
        o->list = 0;
    }
}

#pragma thumb reset
