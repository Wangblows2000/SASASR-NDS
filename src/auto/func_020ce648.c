/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

void func_020ce648(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)p0;
        if ((*(u32 *)p0 & 3) != 0) {
            *(u32 *)((u8 *)p0 + 0x10) = 1;
        }
    }
    *(u8 *)*(u32 *)p0 = p1;
}
