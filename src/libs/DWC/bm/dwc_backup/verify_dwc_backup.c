/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_BACKUPlReadPages();
s32 memcmp();

s32 verify_dwc_backup(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_BACKUPlReadPages(p2, p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = memcmp(p0, p2, 0x100);
    s32 v2 = 1;
    if (t1 != 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
