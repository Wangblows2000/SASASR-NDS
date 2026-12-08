#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void func_02089580(void *task);

void func_020894f8(void *task) {
    s32 y;
    s32 x;
    s32 i;
    func_0208ca1c(data_0212036c.f4[3], 0, &y, &x);
    y += 8;
    if (y < 0x98 || y > 0x100) {
        for (i = 3; i < 5; i++) {
            func_0208c940(data_0212036c.f4[i], -1, y, data_020fdd9e[i].b);
        }
        return;
    }
    y = 0x98;
    for (i = 3; i < 5; i++) {
        func_0208c940(data_0212036c.f4[i], -1, y, data_020fdd9e[i].b);
    }
    func_0208e3c4(task, func_02089580);
}

#pragma thumb reset
