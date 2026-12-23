/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseVAlarm[];

void OSi_DetachVAlarm(u8 *p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
        s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x14) = t0;
        } else {
            *(u32 *)((u8 *)OSi_UseVAlarm + 0x10) = t0;
        }
        if (t0 != 0) {
            *(u32 *)((u8 *)t0 + 0x18) = t1;
            return;
        }
        *(u32 *)((u8 *)OSi_UseVAlarm + 0xc) = t1;
    }
}

#pragma thumb reset
