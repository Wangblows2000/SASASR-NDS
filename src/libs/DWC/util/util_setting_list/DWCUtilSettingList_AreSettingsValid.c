/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConfig_GetEdited();
s32 DWC_BACKUPlCheckAddress();
s32 DWC_BACKUPlCheckIp();

s32 DWCUtilSettingList_AreSettingsValid(void) {
    s32 t0 = DWCUtilConfig_GetEdited();
    if (*(u8 *)(t0 + 0x40) == 0) {
        return 0;
    }
    if (*(u8 *)(t0 + 0xf6) == 0) {
        s32 t1 = DWC_BACKUPlCheckAddress((t0 + 0xc8));
        if (t1 == 0) {
            s32 t2 = DWC_BACKUPlCheckAddress((t0 + 0xcc));
            if (t2 == 0) {
                return 0;
            }
        }
    }
    if (*(u8 *)(t0 + 0xf5) == 0) {
        s32 t3 = DWC_BACKUPlCheckAddress((t0 + 0xc0));
        if (t3 == 0) {
            return 0;
        }
        s32 t4 = DWC_BACKUPlCheckAddress((t0 + 0xc4));
        if (t4 == 0) {
            return 0;
        }
        s32 t5 = DWC_BACKUPlCheckIp((t0 + 0xc0), (t0 + 0xf0));
        if (t5 == 0) {
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
