/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e011c[];
extern u8 gG3dState[];
s32 NNS_G3dGeBufferOP_N();
extern u8 data_027e00ec[];

void G3dState_Flush(void) {
    if (*(u32 *)((u8 *)data_027e011c + 0x68) != 0) {
        NNS_G3dGeBufferOP_N(*(u32 *)gG3dState, ((u8 *)gG3dState + 0x4), 0x30);
        *(u32 *)((u8 *)data_027e011c + 0x68) = 0;
        return;
    }
    NNS_G3dGeBufferOP_N(*(u32 *)((u8 *)gG3dState + 0x50), ((u8 *)data_027e00ec + 0x4), 0x1c);
}

#pragma thumb reset
