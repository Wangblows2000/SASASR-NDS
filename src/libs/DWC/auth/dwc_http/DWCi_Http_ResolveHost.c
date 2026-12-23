/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPS_Resolve();

void DWCi_Http_ResolveHost(s32 p0) {
    CPS_Resolve(*(u32 *)((u8 *)p0 + 0x1124), 0x1124);
}

#pragma thumb reset
