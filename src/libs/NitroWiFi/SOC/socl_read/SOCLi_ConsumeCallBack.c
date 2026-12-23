/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_ConsumeCPSBuffer();

void SOCLi_ConsumeCallBack(u8 *p0) {
    SOCLi_ConsumeCPSBuffer(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
