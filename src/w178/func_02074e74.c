#include <nitro/types.h>

s32 func_02074d8c(void *o);
s32 func_02074d9c(void *p);
void func_02074e48(void *o, s32 v);

#pragma thumb on
void func_02074e74(void *o) {
    if (func_02074d9c(o) == 3) {
        s32 t = func_02074d8c(o);
        s32 v = 4;
        v |= t;
        func_02074e48(o, v);
    }
}
#pragma thumb reset
