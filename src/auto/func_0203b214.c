/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bb34[];
s32 func_02065f14();
extern u8 data_02114fcd[];
extern u8 data_02114fcc[];

void func_0203b214(void) {
    *(u32 *)data_0211bb34 = -20480;
    *(u8 *)data_02114fcd = 1;
    *(u8 *)data_02114fcc = 1;
    func_02065f14(1, data_02114fcc);
}

#pragma thumb reset
