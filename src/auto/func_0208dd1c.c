/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208dcf0();

void func_0208dd1c(u8 *p0) {
    func_0208dcf0(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
