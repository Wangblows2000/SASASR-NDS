/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDWCUtil[];

void DWCUtil_RequestExit(void) {
    *(u8 *)((u8 *)gDWCUtil + 0x1) = 1;
}

#pragma thumb reset
