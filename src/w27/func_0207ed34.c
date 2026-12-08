#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

extern u8 data_0210da08[];
BOOL func_0207edac(s32 a, u32 b);
s32 func_02071120(void);
void func_02071114(s32 a);
void func_0207edfc(void);
void func_0207eea0(void);
void func_020891b0(void);
void func_0207f11c(void (*cb)(void));
void func_0207f6d4(void);
void func_0208d71c(void);
void func_0208e2fc(s32 a);
void func_0208db88(void);
void func_0208e20c(void);
void func_020d8488(void);
void func_0207f0cc(void);

s32 func_0207ed34(void *p, s32 a, u32 b) {
    s32 old;
    s32 ret;
    data_0212028c.f4 = p;
    if (!func_0207edac(a, b)) {
        return -1;
    }
    old = func_02071120();
    func_02071114((s32)data_0210da08);
    data_0212028c.done = 0;
    func_0207edfc();
    func_0207eea0();
    func_020891b0();
    func_0207f11c(func_0207f6d4);
    ret = 0;
    do {
        func_0208d71c();
        data_0212028c.cb();
        func_0208e2fc(ret);
        func_0208db88();
        func_0208e20c();
        func_020d8488();
    } while (data_0212028c.done == 0);
    func_0207f0cc();
    func_02071114(old);
    return ret;
}

#pragma thumb reset
