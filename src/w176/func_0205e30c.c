#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02118b74 {
    u8 pad0[4];
    void *f4;
} UnkStruct_02118b74;

extern UnkStruct_02118b74 data_02118b74;
void func_020585d0(void *o, void *a);

s32 func_0205e30c(void *a) {
    void *p = data_02118b74.f4;
    if (p) {
        func_020585d0(p, a);
        return 0;
    }
}

#pragma thumb reset
