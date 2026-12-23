/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWirelessHostLink[];
s32 WirelessHostLink_HandlePortReceive();

void WirelessHostLink_OnPortReceive(s32 p0) {
    WirelessHostLink_HandlePortReceive(*(u32 *)gWirelessHostLink, p0);
}

#pragma thumb reset
