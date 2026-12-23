#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u8 *cur;
} UnkStruct_0211bf5c;

extern UnkStruct_0211bf5c sMemory_ac_main;
u32 DWCi_AC_GetState(void);

u8 DWC_AC_GetApType(void) {
    u8 r = 0xff;
    u32 st = DWCi_AC_GetState();
    if (st >= 10 && st <= 0x10) {
        r = sMemory_ac_main.cur[0x17];
    }
    return r;
}

#pragma thumb reset
