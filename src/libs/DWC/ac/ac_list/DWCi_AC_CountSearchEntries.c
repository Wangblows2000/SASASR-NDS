#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

u8 DWCi_AC_CountSearchEntries(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u8 i;
    for (i = 0; i < 9; i++) {
        if (((W23Slot *)(o + 0x300))[i].len == 0) {
            break;
        }
    }
    return i;
}

#pragma thumb reset
