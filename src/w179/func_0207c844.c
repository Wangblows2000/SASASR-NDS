#include <nitro/types.h>

#pragma thumb on

void func_0207f134(u32 *a, u32 *b);
void func_0207c2f0(void *p);

void func_0207c844(void *p) {
    u32 v;
    func_0207f134(0, &v);
    if (v == 1) {
        func_0207c2f0(p);
    }
}

#pragma thumb reset
