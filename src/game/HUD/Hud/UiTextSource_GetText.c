/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021031bc[];
s32 sprintf();

void UiTextSource_GetText(u8 *p0, u8 *p1) {
    sprintf(*(u32 *)p1, data_021031bc, *(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
