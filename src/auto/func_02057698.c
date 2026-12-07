/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02056238();

s32 func_02057698(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xe0) != 2) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0xd4) == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = *(u8 *)(t0 + 0x34);
    if (t1 == 0) {
        return 1;
    }
    func_02056238(t0, t1);
    func_02056238(*(u32 *)((u8 *)p0 + 0xd0));
    return 0;
}

#pragma thumb reset
