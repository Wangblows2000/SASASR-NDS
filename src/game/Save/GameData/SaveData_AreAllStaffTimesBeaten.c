/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SaveData_AreAllStaffTimesBeaten(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x56) == 0xff) {
        if (*(u8 *)((u8 *)p0 + 0x57) == 0xff) {
            if (*(u8 *)((u8 *)p0 + 0x58) == 0xff) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma thumb reset
