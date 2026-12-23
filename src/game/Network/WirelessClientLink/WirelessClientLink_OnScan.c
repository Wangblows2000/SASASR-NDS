/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWirelessClientLink[];
s32 WirelessClientLink_HandleScan();

void WirelessClientLink_OnScan(s32 p0) {
    WirelessClientLink_HandleScan(*(u32 *)gWirelessClientLink, p0);
}

#pragma thumb reset
