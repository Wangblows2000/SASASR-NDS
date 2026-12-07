/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_02060224(u8 *p0) {
    return *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x90) << 2)) + 0x88);
}
