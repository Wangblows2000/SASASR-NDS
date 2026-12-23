#include <nitro/types.h>
#include "libs/NitroSDK/os/os_boot_type.h"

#pragma thumb on

s32 OS_GetBootType(void) {
    s32 t0 = OS_GetBootInfo();
    return *(u16 *)t0;
}

s32 OS_GetBootInfo(void) {
    return 0x2fffc40;
}

#pragma thumb reset

