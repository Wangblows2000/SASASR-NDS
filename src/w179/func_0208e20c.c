#include <nitro/types.h>

#pragma thumb on

s32 func_020daa9c(s32 *out);
void func_020daa88(s32 v);

void func_0208e20c(void) {
    s32 v;
    if (func_020daa9c(&v) == 0 && v != 0xf) {
        func_020daa88(0xf);
    }
}

#pragma thumb reset
