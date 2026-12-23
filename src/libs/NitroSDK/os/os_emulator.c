#include <nitro/types.h>
#include "libs/NitroSDK/os/os_emulator.h"
#include "libs/NitroSDK/os/os_boot_type.h"

#pragma thumb on

void OS_GetConsoleType(void) {
    if (*(u32 *)((u8 *)data_02113c94 + 0x4) == -1) {
        *(u32 *)((u8 *)data_02113c94 + 0x4) = 0x80000001;
        s32 t0 = ((s32 (*)())OSi_DetectDeviceType)(0x80000001, -1);
        *(u32 *)((u8 *)data_02113c94 + 0x4) = (t0 | *(u32 *)((u8 *)data_02113c94 + 0x4));
    }
}

s32 OSi_DetectDeviceType(void) {
    s32 t0 = OS_GetBootType();
    return *(u32 *)((u8 *)kDeviceTypes_os_emulator + (t0 << 2));
}

s32 OS_IsRunOnEmulator(void) {
    s32 t0 = ((s32 (*)())OS_GetConsoleType)();
    if ((t0 & 0x10000000) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

