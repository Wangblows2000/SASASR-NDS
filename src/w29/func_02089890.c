#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

extern u32 *data_02120370;
void func_0208e3c8(s32 a, void *task);
void func_0208c7f0(u32 h);
void func_0208d650(void *p);

void func_02089890(void *task) {
    s32 y;
    s32 x;
    s32 i;
    func_0208ca1c(data_0212036c.f4[0], 0, &y, &x);
    y -= 8;
    for (i = 0; i < 5; i++) {
        func_0208c940(data_0212036c.f4[i], -1, y, data_020fdd9e[i].b);
    }
    if (y <= 0x1d6 && y >= 0x100) {
        func_0208e3c8(0, task);
        for (i = 0; i < 5; i++) {
            func_0208c7f0(data_0212036c.f4[i]);
        }
        func_0208d650(&data_02120370);
    }
}

#pragma thumb reset
