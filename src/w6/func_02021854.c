#include <nitro/types.h>

#pragma thumb on

void func_02021678(void *, s32, s32);
void func_0202167c(void *, s32, s32);
void func_02021674(void *, s32, s32);

void func_02021854(void *p) {
    func_02021678(p, -32, 7);
    func_0202167c(p, -32, 8);
    func_02021674(p, -32, 9);
}

#pragma thumb reset
