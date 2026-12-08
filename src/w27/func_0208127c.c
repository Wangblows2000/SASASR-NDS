#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e0;

extern UnkStruct_021202e0 data_021202e0;
BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_020803bc(void);
void func_0208159c(void);

void func_0208127c(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    func_0208d0dc(0);
    if (data_021202e0.f1 == 0) {
        func_0207c790();
        func_0208d388(1, 1);
    }
    func_0208d388(0, 0x15);
    if (data_021202e0.f1 == 0) {
        func_0207f128(0, 1);
        func_0207f11c(func_020803bc);
    } else {
        func_0207f128(0, 1);
        func_0207f11c(func_0208159c);
    }
}

#pragma thumb reset
