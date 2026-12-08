#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202c4;
BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_020803bc(void);
void func_0207ff10(void);

void func_0207fe40(void) {
    if (func_0208cc0c(0)) {
        return;
    }
    if (data_021202c4 == 0 && func_0208cc0c(1)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    func_0208d0dc(0);
    if (data_021202c4 == 0) {
        func_0207c790();
        func_0208d388(1, 1);
    }
    func_0208d388(0, 0x15);
    if (data_021202c4 == 0) {
        func_0207f128(0, 1);
        func_0207f11c(func_020803bc);
    } else {
        func_0207f128(0, 1);
        func_0207f11c(func_0207ff10);
    }
}

#pragma thumb reset
