#include <nitro/types.h>

#pragma thumb on

extern u8 data_021096f4[];

void func_02058f24(u8 *o, s32 a) {
    *(void **)o = data_021096f4;
    *(s32 *)(o + 0x24) = a;
    *(u8 *)(o + 4) = 0;
    *(s32 *)(o + 0x2c) = 0;
}

#pragma thumb reset
