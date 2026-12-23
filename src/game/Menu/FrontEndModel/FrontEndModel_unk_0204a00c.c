/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void FrontEndModel_unk_0204a00c(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xa0) != 0) {
        *(u32 *)((u8 *)p0 + 0xa0) = (*(u32 *)((u8 *)p0 + 0xa0) - 0x1);
    }
}

#pragma thumb reset
