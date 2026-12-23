/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWirelessHostLink[];
s32 WirelessHostLink_HandleParentEvent();

void WirelessHostLink_OnParentEvent(s32 p0) {
    WirelessHostLink_HandleParentEvent(*(u32 *)gWirelessHostLink, p0);
}

#pragma thumb reset
