/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiResourceHandlerMap_EndForRegister(u8 *p0, s32 p1) {
    *(u32 *)p0 = (u32)((u8 *)p1 + 0x4);
}

#pragma thumb reset
