/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212037c[];
s32 func_0208ad1c();

void func_0208a548(s32 p0) {
    *(u32 *)data_0212037c = p0;
    func_0208ad1c(((u8 *)p0 + 0x1b160));
    *(u32 *)((u8 *)*(u32 *)data_0212037c + 0x1b140) = 0;
    *(u32 *)((u8 *)*(u32 *)data_0212037c + 0x1b144) = 0;
}

#pragma thumb reset
