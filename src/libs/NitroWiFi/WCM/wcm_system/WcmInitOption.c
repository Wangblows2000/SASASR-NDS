/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wcmw[];

void WcmInitOption(void) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12d4) = 0xaaa082;
}

#pragma thumb reset
