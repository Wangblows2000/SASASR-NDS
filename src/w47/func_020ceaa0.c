#include <nitro/types.h>

#pragma thumb on

extern u32 data_02113a80;

void func_020d4b6c(u32 dma, volatile void *dst, u32 val, u32 size, void *cb, void *arg, BOOL flag);
void func_020d4a48(u32 dma, volatile void *dst, u32 val, u32 size, BOOL flag);
void func_020d5074(u32 val, volatile void *dst, u32 size);

void func_020ceaa0(void) {
    s32 i;
    if (data_02113a80 != (u32)-1) {
        func_020d4b6c(data_02113a80, (volatile void *)0x04000330, 0, 0x10, NULL, NULL, TRUE);
        func_020d4a48(data_02113a80, (volatile void *)0x04000360, 0, 0x60, TRUE);
    } else {
        func_020d5074(0, (volatile void *)0x04000330, 0x10);
        func_020d5074(0, (volatile void *)0x04000360, 0x60);
    }
    for (i = 0; i < 32; i++) {
        *(vu32 *)0x040004d0 = 0;
    }
}

#pragma thumb reset
