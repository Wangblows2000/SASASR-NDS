/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndFaderInit();
s32 NNSi_SndFaderSet();

void InitPlayer(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x2e) = 0;
    *(u8 *)((u8 *)p0 + 0x2d) = 0;
    *(u8 *)((u8 *)p0 + 0x2f) = 0;
    *(u8 *)((u8 *)p0 + 0x40) = 0x7f;
    *(u8 *)((u8 *)p0 + 0x41) = 0x7f;
    *(u16 *)((u8 *)p0 + 0x34) = 0;
    *(u16 *)((u8 *)p0 + 0x3e) = 0;
    NNSi_SndFaderInit(((u8 *)p0 + 0x1c), 0);
    NNSi_SndFaderSet(((u8 *)p0 + 0x1c), 0x7f00, 1);
}

#pragma thumb reset
