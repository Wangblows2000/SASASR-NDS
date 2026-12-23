/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 session[];
s32 MI_CpuFill8();

void CPSi_SslCleanup(void) {
    MI_CpuFill8(session, 0, 0x170);
}

#pragma thumb reset
