/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiCurrentPackage[];
s32 UiKeyframeBank_RemoveBlock();

void UiKeyframeHandler_Unregister(s32 p0, s32 p1) {
    UiKeyframeBank_RemoveBlock((*(u32 *)gUiCurrentPackage + 0x2ac), p1, *(u32 *)gUiCurrentPackage);
}

#pragma thumb reset
