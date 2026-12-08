#include <nitro/types.h>

extern u8 data_02118c0c[];

void func_02064b84(void *, u32, s32);
void func_02064ba8(void *, u32, s32);

#pragma thumb on

void func_0200733c(void *unused, BOOL on)
{
    if (on) {
        func_02064b84(data_02118c0c, 0x635df977, 1);
        func_02064b84(data_02118c0c, 0x0b8b652e, 1);
        func_02064b84(data_02118c0c, 0x91081d04, 1);
        func_02064b84(data_02118c0c, 0xbc254e16, 1);
        func_02064b84(data_02118c0c, 0x9bcb8d2b, 1);
        func_02064b84(data_02118c0c, 0xcbcd81d2, 1);
        func_02064b84(data_02118c0c, 0x89d577e9, 1);
        func_02064b84(data_02118c0c, 0x635b0e5b, 1);
    } else {
        func_02064ba8(data_02118c0c, 0x635df977, 1);
        func_02064ba8(data_02118c0c, 0x0b8b652e, 1);
        func_02064ba8(data_02118c0c, 0xc60fe87a, 1);
        func_02064ba8(data_02118c0c, 0x91081d04, 1);
        func_02064ba8(data_02118c0c, 0xbc254e16, 1);
        func_02064ba8(data_02118c0c, 0x9bcb8d2b, 1);
        func_02064ba8(data_02118c0c, 0xcbcd81d2, 1);
        func_02064ba8(data_02118c0c, 0x89d577e9, 1);
        func_02064ba8(data_02118c0c, 0x635b0e5b, 1);
    }
}

#pragma thumb reset
