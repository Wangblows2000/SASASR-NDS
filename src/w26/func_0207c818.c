#include <nitro/types.h>

#pragma thumb on

void func_0207f134(int *out, int a);
void func_020892b4(void *p);
void func_02089620(void *p);

void func_0207c818(void *p) {
    int kind;
    func_0207f134(&kind, 0);
    if (kind == 1) {
        func_020892b4(p);
    } else if (kind == 2) {
        func_02089620(p);
    }
}

#pragma thumb reset
