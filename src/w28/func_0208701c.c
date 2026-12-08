#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

extern UnkStruct_02120334 data_02120334;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_02087230(void);
void func_0207f11c(void (*cb)(void));
void func_02087054(void);

void func_0208701c(void) {
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        break;
    case 1:
        func_02089254(6);
        func_02087230();
        data_02120334.f2 = 1;
        break;
    default:
        return;
    }
    func_0207f11c(func_02087054);
}

#pragma thumb reset
