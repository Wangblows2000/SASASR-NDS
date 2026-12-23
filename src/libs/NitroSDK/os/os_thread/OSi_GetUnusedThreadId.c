/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_SystemCallbackInSwitchThread[];

void OSi_GetUnusedThreadId(void) {
    *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x18) = (*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x18) + 0x1);
}

#pragma thumb reset
