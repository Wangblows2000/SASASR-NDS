/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Model_unk_02039a34(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x2c) != 0) {
        return *(u32 *)((u8 *)p0 + 0x20);
    }
    return 0;
}

#pragma thumb reset
