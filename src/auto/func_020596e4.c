/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205971c();

s32 func_020596e4(u8 *p0) {
    func_0205971c();
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
