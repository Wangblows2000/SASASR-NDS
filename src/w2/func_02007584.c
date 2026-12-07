// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

extern u8 data_02118c0c[];
void func_02064aa0(void *a, u32 b, u32 c, s32 d);

#pragma thumb on
void func_02007584(void) {
    func_02064aa0(data_02118c0c, 0xcbcd81d2, 0x5e391a57, 1);
    func_02064aa0(data_02118c0c, 0x89d577e9, 0x5e391a57, 1);
}
#pragma thumb reset
