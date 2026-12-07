/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038344();

s32 func_02056e94(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x1c) = 0;
    }
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
