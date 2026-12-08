#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e0;

extern UnkStruct_021202e0 data_021202e0;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02081220(void);

void func_020811ec(void) {
    s32 n;
    switch (func_0207c3ac()) {
    case 1:
        data_021202e0.f1 = 1;
        n = 6;
        break;
    case 0:
        data_021202e0.f1 = 0;
        n = 7;
        break;
    default:
        return;
    }
    func_02089254(n);
    func_0207f11c(func_02081220);
}

#pragma thumb reset
