/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _ZdaPv();

s32 FrontEndModel_dtor(s32 p0) {
    _ZdaPv(*(u32 *)((u8 *)p0 + 0xb4));
    *(u32 *)((u8 *)p0 + 0xb4) = 0;
    return (s32)p0;
}

#pragma thumb reset
