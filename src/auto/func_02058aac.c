/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020596fc();

void func_02058aac(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x80) = 3;
    func_020596fc(p0);
}

#pragma thumb reset
