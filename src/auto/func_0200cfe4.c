/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02006c18();

void func_0200cfe4(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    if (t0 != 0) {
        func_02006c18(t0);
    }
}

#pragma thumb reset
