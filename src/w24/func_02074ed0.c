#include <nitro/types.h>

#pragma thumb on

u32 func_02074d8c(void *o);
void func_02074e48(void *o, u32 v);

void func_02074ed0(void *o, BOOL on) {
    u32 v;
    if (on) {
        v = func_02074d8c(o) | 0x10;
    } else {
        v = func_02074d8c(o) & ~0x10;
    }
    func_02074e48(o, v);
}

#pragma thumb reset
