#include <nitro/types.h>

s32 func_02074d8c(void *o);
void func_02074e48(void *o, s32 v);

#pragma thumb on
void func_02074e58(void *o, s32 v) {
    s32 t = func_02074d8c(o);
    t &= ~3;
    t |= v;
    func_02074e48(o, t);
}
#pragma thumb reset
