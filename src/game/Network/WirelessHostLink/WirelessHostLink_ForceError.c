/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetEventQueue_PushSimple();

void WirelessHostLink_ForceError(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x31a8) == 0) {
        NetEventQueue_PushSimple(*(u32 *)((u8 *)p0 + 0xc), 0xf);
        *(u32 *)((u8 *)p0 + 0x31a8) = 1;
    }
}

#pragma thumb reset
