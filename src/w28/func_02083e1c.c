#include <nitro/types.h>

#pragma thumb on

BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f15c(s32 *a, s32 *b);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_02085558(s32 a);
void func_0207f11c(void (*cb)(void));
void func_020864cc(void);
void func_02083ea8(void);

void func_02083e1c(void) {
    s32 v;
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
    func_0207c790();
    func_0208d388(1, 1);
    func_0208d388(0, 0x15);
    func_0207f15c(NULL, &v);
    if (v != 0) {
        func_0207f128(2, 1);
        func_0207f11c(func_020864cc);
        return;
    }
    func_0207f128(2, 0);
    func_0207f150(0, 0);
    func_02085558(0);
    func_0207f11c(func_02083ea8);
}

#pragma thumb reset
