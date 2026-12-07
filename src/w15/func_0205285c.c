#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e0064;
void func_02015dd8(u8 *p);

void func_0205285c(s32 p0, u8 *p1) {
    u8 v = **(u32 **)(p1 + 0xc);
    if (v != data_027e0064[0x123]) {
        data_027e0064[0x123] = v;
        func_02015dd8(data_027e0064);
    }
}

#pragma thumb reset
