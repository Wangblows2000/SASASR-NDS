#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

extern u8 data_020fdd80[][5];
extern u8 data_020fdd8f[][5];
u32 func_0208c84c(u32 h, s32 a);
void func_0208ca74(s32 a, s32 b, u32 c);
void func_0208c9d8(u32 h, s32 a, s32 b);
void func_0208c8d8(u32 h, s32 a, s32 b, s32 c);
void func_02089930(s32 sel);

void func_02089620(s32 sel) {
    s32 i;
    for (i = 0; i < 5; i += 2) {
        func_0208ca74(1, data_020fdd80[sel][i], func_0208c84c(data_0212036c.f4[i], 0));
        func_0208c9d8(data_0212036c.f4[i], -1, 0);
        func_0208c940(data_0212036c.f4[i], -1, data_020fdd9e[i].a, data_020fdd9e[i].b);
        func_0208c8d8(data_0212036c.f4[i], -1, 0, data_020fdd8f[sel][i]);
    }
    func_02089930(sel);
}

#pragma thumb reset
