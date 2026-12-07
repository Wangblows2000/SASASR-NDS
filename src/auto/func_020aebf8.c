/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad49c();

void func_020aebf8(u8 *p0) {
    func_020ad49c(*(u32 *)p0);
}

#pragma thumb reset
