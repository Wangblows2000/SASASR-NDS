/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 data_02113c9c[];

void func_020d7aa4(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)data_02113c9c + ((s32)p0 << 2)))(p1, p1, *(u32 *)((u8 *)data_02113c9c + ((s32)p0 << 2)));
}
