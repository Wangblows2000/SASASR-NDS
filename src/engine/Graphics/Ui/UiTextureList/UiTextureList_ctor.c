/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210af18[];
s32 strlen();
s32 Hash_Lookup2();
extern u8 sUiVramQueue[];

s32 UiTextureList_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    s32 t0 = strlen(data_0210af18);
    s32 t1 = Hash_Lookup2(data_0210af18, t0, 0x4c11db7);
    *(u32 *)((u8 *)sUiVramQueue + 0x10) = t1;
    *(u32 *)((u8 *)sUiVramQueue + 0x14) = 0;
    *(u32 *)((u8 *)sUiVramQueue + 0x4) = 1;
    return (s32)p0;
}

#pragma thumb reset
