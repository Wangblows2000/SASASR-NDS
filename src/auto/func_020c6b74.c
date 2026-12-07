/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d9074();
s32 func_020d9020();
s32 func_020c6bf4();

void func_020c6b74(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2c) == 2) {
        func_020d9074(*(u8 *)((u8 *)p0 + 0x3c), -723);
    }
    func_020d9020(*(u8 *)((u8 *)p0 + 0x3c));
    func_020c6bf4(p0);
}

#pragma thumb reset
