#include <nitro/types.h>

#pragma thumb on

BOOL func_0208cc0c(s32 a);
s32 func_0207f184(void);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_0207f8a8(void);
void func_020864cc(void);

void func_0207f858(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    switch (func_0207f184()) {
    case 0:
        func_0207f128(0, 1);
        func_0207f11c(func_0207f8a8);
        break;
    case 1:
        func_0207f128(1, 1);
        func_0207f11c(func_020864cc);
        break;
    }
}

#pragma thumb reset
