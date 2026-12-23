/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetBootType();
extern u8 kDeviceTypes_os_emulator[];

s32 OSi_DetectDeviceType(void) {
    s32 t0 = OS_GetBootType();
    return *(u32 *)((u8 *)kDeviceTypes_os_emulator + (t0 << 2));
}

#pragma thumb reset
