/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dInitAnimCallBackFunctor();

void NNS_G2dInitAnimCtrl(u8 *p0) {
    NNS_G2dInitAnimCallBackFunctor(((u8 *)p0 + 0x20));
    *(u32 *)((u8 *)p0 + 0xc) = 1;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0x1000;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
}

#pragma thumb reset
