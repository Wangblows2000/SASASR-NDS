#include <nitro/types.h>

#pragma thumb on

void func_0208cc24(s32 a, s32 b, s32 c, s32 d);
void func_0208d33c(s32 a, s32 b);
void func_0207f15c(s32 *a, s32 *b);
void func_0207f11c(void (*cb)(void));
void func_020873f0(void);

void func_020873a8(void) {
    s32 v;
    func_0208cc24(2, 0, 0x15, 8);
    func_0208d33c(0, 0x15);
    func_0207f15c(NULL, &v);
    if (v == 0) {
        func_0208cc24(2, 1, 1, 8);
        func_0208d33c(1, 1);
    }
    func_0207f11c(func_020873f0);
}

#pragma thumb reset
