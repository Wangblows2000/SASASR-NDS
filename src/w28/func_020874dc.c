#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212033c;
s32 func_0206ee24(void);
void func_0207cbe4(void);
void func_02089298(void);
void func_0206eec0(void);
void func_02083e9c(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_0208e3c8(void *p, void *cb);
void func_02087430(void);

void func_020874dc(void *cb) {
    s32 r = func_0206ee24();
    if (r == 0) {
        return;
    }
    func_0207cbe4();
    func_02089298();
    if (r > 0) {
        data_0212033c = 1;
        func_02089254(0x11);
    } else {
        func_0206eec0();
        func_02083e9c();
        func_02089254(0x12);
    }
    func_0207f11c(func_02087430);
    func_0208e3c8(NULL, cb);
}

#pragma thumb reset
