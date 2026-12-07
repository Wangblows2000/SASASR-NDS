/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_020cb160();

void func_020604b4(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        func_020cb160(*(u32 *)((u8 *)p0 + 0xc));
    }
    *(u8 *)((u8 *)p0 + 0x10) = 0;
}
