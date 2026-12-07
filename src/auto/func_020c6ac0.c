/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c93e4();
s32 func_020c93f0();

void func_020c6ac0(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x2e) = 0;
    *(u8 *)((u8 *)p0 + 0x2d) = 0;
    *(u8 *)((u8 *)p0 + 0x2f) = 0;
    *(u8 *)((u8 *)p0 + 0x40) = 0x7f;
    *(u8 *)((u8 *)p0 + 0x41) = 0x7f;
    *(u16 *)((u8 *)p0 + 0x34) = 0;
    *(u16 *)((u8 *)p0 + 0x3e) = 0;
    func_020c93e4(((u8 *)p0 + 0x1c), 0);
    func_020c93f0(((u8 *)p0 + 0x1c), 0x7f00, 1);
}

#pragma thumb reset
