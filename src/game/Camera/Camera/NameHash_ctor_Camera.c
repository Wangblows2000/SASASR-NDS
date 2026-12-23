/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NameHash_FromString();

s32 NameHash_ctor_Camera(u8 *p0) {
    s32 t0 = NameHash_FromString();
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset
