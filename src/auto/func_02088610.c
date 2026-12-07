/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212035c[];
s32 func_0208c940();

void func_02088610(s32 p0) {
    func_0208c940(*(u32 *)*(u32 *)data_0212035c, -1, *(u16 *)((u8 *)*(u32 *)data_0212035c + 0x10), ((s32)p0 + *(u16 *)((u8 *)*(u32 *)data_0212035c + 0x12)));
    *(u8 *)((u8 *)*(u32 *)data_0212035c + 0x1a) = p0;
}

#pragma thumb reset
