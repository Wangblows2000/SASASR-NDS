/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

void NetStatus_Reset(void) {
    *(u32 *)((u8 *)sNetStatus + 0xc) = 0;
    *(u32 *)((u8 *)sNetStatus + 0x10) = 0;
    *(u32 *)((u8 *)sNetStatus + 0x8) = 0;
    *(u8 *)((u8 *)sNetStatus + 0x1) = 0;
    *(u8 *)((u8 *)sNetStatus + 0x3) = 0;
    *(u32 *)((u8 *)sNetStatus + 0x14) = 0;
    *(u32 *)((u8 *)sNetStatus + 0x4) = 0;
    *(u32 *)((u8 *)sNetStatus + 0x18) = 0;
    *(u8 *)sNetStatus = 0;
}

#pragma thumb reset
