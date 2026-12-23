/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void TrackInfoMapEntry_ctor();
s32 __cxa_vec_new();

s32 TrackInfoMap_ctor(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = 0;
    s32 t0 = __cxa_vec_new(*(u32 *)((u8 *)p0 + 0x4), 0x28, 0, (u32)TrackInfoMapEntry_ctor, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return (s32)p0;
}

#pragma thumb reset
