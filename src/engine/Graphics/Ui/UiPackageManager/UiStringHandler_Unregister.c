/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiCurrentPackage[];
s32 UiStringTable_RemoveBlock();

void UiStringHandler_Unregister(s32 p0, s32 p1) {
    UiStringTable_RemoveBlock((*(u32 *)gUiCurrentPackage + 0x2a4), p1, *(u32 *)gUiCurrentPackage);
}

#pragma thumb reset
