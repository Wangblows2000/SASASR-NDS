#include <nitro/types.h>

#pragma thumb on

extern u16 data_021294e4;
extern u16 data_02113a7c;

void func_020ce3d0(u32 mode, u32 bg, u32 dim) {
    u32 cnt = *(volatile u32 *)0x04000000;
    data_021294e4 = mode;
    if (data_02113a7c == 0) {
        mode = 0;
    }
    *(volatile u32 *)0x04000000 = ((cnt & 0xfff0fff0) | (mode << 16)) | bg | (dim << 3);
    if (data_021294e4 == 0) {
        data_02113a7c = 0;
    }
}

#pragma thumb reset
