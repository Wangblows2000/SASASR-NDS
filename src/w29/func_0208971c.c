#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void func_02089798(void *task);

void func_0208971c(void *task) {
    s32 y;
    s32 x;
    s32 i;
    func_0208ca1c(data_0212036c.f4[3], 0, &y, &x);
    y -= 8;
    if (y > 0x68) {
        for (i = 3; i < 5; i++) {
            func_0208c940(data_0212036c.f4[i], -1, y, data_020fdd9e[i].b);
        }
        return;
    }
    y = 0x68;
    for (i = 3; i < 5; i++) {
        func_0208c940(data_0212036c.f4[i], -1, y, data_020fdd9e[i].b);
    }
    func_0208e3c4(task, func_02089798);
}

#pragma thumb reset
