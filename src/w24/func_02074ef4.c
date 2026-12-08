#include <nitro/types.h>

#pragma thumb on

u32 func_02074d8c(void *o);
void func_02074e48(void *o, u32 v);

void func_02074ef4(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = func_02074d8c(o) | 0x20;
    } else {
        v = func_02074d8c(o) & ~0x20;
    }
    func_02074e48(o, v);
}

#pragma thumb reset
