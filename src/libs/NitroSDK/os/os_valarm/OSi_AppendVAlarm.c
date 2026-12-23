/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseVAlarm[];
s32 OSi_SetNextVAlarm();

void OSi_AppendVAlarm(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)OSi_UseVAlarm + 0x10);
    *(u32 *)((u8 *)p0 + 0x14) = t0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)OSi_UseVAlarm + 0x10) = (u32)p0;
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x18) = (u32)p0;
        return;
    }
    *(u32 *)((u8 *)OSi_UseVAlarm + 0xc) = (u32)p0;
    OSi_SetNextVAlarm(p0, OSi_UseVAlarm, 0, t0);
}

#pragma thumb reset
