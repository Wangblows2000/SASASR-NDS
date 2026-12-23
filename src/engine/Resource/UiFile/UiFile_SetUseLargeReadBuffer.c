/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sUseLargeReadBuffer[];

void UiFile_SetUseLargeReadBuffer(s32 p0) {
    *(u8 *)sUseLargeReadBuffer = p0;
}

#pragma thumb reset
