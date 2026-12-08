#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

void func_0208e3c8(s32 a, void *task);
u32 func_0208e360(s32 a, void (*cb)(void *), s32 b, s32 c);
void func_0208a428(void *task);

void func_0208a214(void *task) {
    data_02120378->f1b = -1;
    data_02120378->f18++;
    if (data_02120378->f18 >= 0x78) {
        func_0208e3c8(0, task);
        data_02120378->f14 = func_0208e360(1, func_0208a428, 0, 0x78);
    }
}

#pragma thumb reset
