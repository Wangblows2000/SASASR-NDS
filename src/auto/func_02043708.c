/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c0730();
s32 func_020436c4();

s32 func_02043708(u8 *p0) {
    func_020c0730(*(u32 *)((u8 *)p0 + 0x8));
    func_020436c4(*(u32 *)p0, *(u32 *)((u8 *)p0 + 0x4));
    return (s32)p0;
}

#pragma thumb reset
