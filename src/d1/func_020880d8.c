// bss: 0x02120350-0x02120354
#include <nitro/types.h>

#pragma thumb on

u32 *data_02120350 = 0;
void func_0208e3e0(s32 a, u32 b);
void func_0208d650(u32 **p);

void func_020880d8(void) {
    func_0208e3e0(1, *data_02120350);
    func_0208d650(&data_02120350);
}

#pragma thumb reset
