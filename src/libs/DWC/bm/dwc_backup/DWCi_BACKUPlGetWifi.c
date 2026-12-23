/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWiFi_dwc_backup[];

s32 DWCi_BACKUPlGetWifi(void) {
    return (s32)sWiFi_dwc_backup;
}

#pragma thumb reset
