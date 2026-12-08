#include <nitro/types.h>

#pragma thumb on

void func_0207f15c(s32 *a, s32 *b);
void func_020895fc(void);
void func_0208cc24(s32 a, s32 b, s32 c, s32 d);
void func_0207f11c(void (*cb)(void));
void func_0208762c(void);

void func_020875f4(void) {
    s32 v;
    func_0207f15c(NULL, &v);
    if (v != 0) {
        func_020895fc();
    }
    func_0208cc24(3, 1, 1, 8);
    func_0208cc24(3, 0, 0x15, 8);
    func_0207f11c(func_0208762c);
}

#pragma thumb reset
