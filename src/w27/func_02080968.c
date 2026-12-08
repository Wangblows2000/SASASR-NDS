#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202d4;
BOOL func_0208cc0c(s32 a);
BOOL func_0207f370(void);
void func_0207cbe4(void);
void func_0207c240(void);
void func_0208d0dc(s32 a);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_0208109c(void);
void func_02080f4c(void);
void func_02080a1c(void);

void func_02080968(void) {
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_0207f370()) {
        return;
    }
    func_0207cbe4();
    func_0207c240();
    func_0208d0dc(0);
    func_0208d388(0, 0x15);
    func_0207f128(0, 1);
    if (data_021202d4 == 0) {
        func_0207f11c(func_0208109c);
    } else if (data_021202d4 == 2) {
        func_0207f11c(func_02080f4c);
    } else {
        func_0207f11c(func_02080a1c);
    }
}

#pragma thumb reset
