/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndFaderGet();

void NNSi_SndFaderSet(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NNSi_SndFaderGet();
    *(u32 *)p0 = t0;
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p0 + 0xc) = p2;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

#pragma thumb reset
