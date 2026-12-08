#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202e8;
BOOL func_0208cc0c(s32 a);
BOOL func_0207f370(void);
void func_0207c38c(void);
void func_0208cc24(s32 a, s32 b, s32 c, s32 d);
void func_0207f11c(void (*cb)(void));
void func_02081754(void);

void func_02081704(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (data_021202e8 == 0 && !func_0207f370()) {
        return;
    }
    func_0207c38c();
    if (data_021202e8 == 0) {
        func_0208cc24(3, 1, 1, 8);
    }
    func_0208cc24(3, 0, 0x15, 8);
    func_0207f11c(func_02081754);
}

#pragma thumb reset
