/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad6f4();

void func_020ad700(u8 *p0) {
    func_020ad6f4(*(u32 *)p0);
}

#pragma thumb reset
