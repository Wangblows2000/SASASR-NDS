#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u8 *cur;
} UnkStruct_0211bf5c;

extern UnkStruct_0211bf5c sMemory_ac_main;
u32 DWCi_AC_GetState(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

BOOL DWC_AC_GetApSpotInfo(void *dst) {
    BOOL r = FALSE;
    u32 st = DWCi_AC_GetState();
    if (st >= 10 && st <= 0x10) {
        u8 *p = sMemory_ac_main.cur;
        if (p[0x17] == 4 || p[0x17] == 8) {
            MI_CpuCopy8(p + 0x18, dst, 10);
            r = TRUE;
        }
    }
    return r;
}

#pragma thumb reset
