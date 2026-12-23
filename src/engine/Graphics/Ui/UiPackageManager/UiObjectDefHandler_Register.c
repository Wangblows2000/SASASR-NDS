/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiCurrentPackage[];
s32 UiObjectDefList_AddBlock();

void UiObjectDefHandler_Register(s32 p0, s32 p1) {
    UiObjectDefList_AddBlock((*(u32 *)gUiCurrentPackage + 0x2b4), p1, *(u32 *)gUiCurrentPackage);
}

#pragma thumb reset
