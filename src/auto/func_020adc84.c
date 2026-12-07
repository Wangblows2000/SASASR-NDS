/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad7a0();

void func_020adc84(u8 *p0, u8 *p1) {
    func_020ad7a0(*(u16 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
