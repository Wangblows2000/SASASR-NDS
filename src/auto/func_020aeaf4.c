/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020aeb04();

void func_020aeaf4(u8 *p0) {
    func_020aeb04(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
