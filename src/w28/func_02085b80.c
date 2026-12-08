#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212031c;
BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0207c240(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f584(void);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_02086d18(void);
void func_02085cc8(void);

void func_02085b80(void) {
    if (func_0208cc0c(0)) {
        return;
    }
    if (data_0212031c == 0 && func_0208cc0c(1)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    func_0207c240();
    func_0208d0dc(0);
    if (data_0212031c == 0) {
        func_0207c790();
        func_0208d388(1, 1);
    }
    func_0207f584();
    if (data_0212031c == 0) {
        func_0207f128(2, 1);
        func_0207f11c(func_02086d18);
        return;
    }
    func_0207f128(0, 0);
    func_0207f11c(func_02085cc8);
}

#pragma thumb reset
