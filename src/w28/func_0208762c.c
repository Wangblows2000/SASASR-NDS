#include <nitro/types.h>

#pragma thumb on

BOOL func_0208cc0c(s32 a);
BOOL func_02089910(void);
void func_0208d0dc(s32 a);
void func_0207c790(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f15c(s32 *a, s32 *b);
void func_0207f150(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_02083ea8(void);
void func_0207f8a8(void);

void func_0208762c(void) {
    s32 v;
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_02089910()) {
        return;
    }
    func_0208d0dc(0);
    func_0207c790();
    func_0208d388(1, 1);
    func_0208d388(0, 0x15);
    func_0207f128(2, 1);
    func_0207f15c(NULL, &v);
    if (v == 0) {
        func_0207f150(0, 0);
        func_0207f11c(func_02083ea8);
        return;
    }
    func_0207f11c(func_0207f8a8);
}

#pragma thumb reset
