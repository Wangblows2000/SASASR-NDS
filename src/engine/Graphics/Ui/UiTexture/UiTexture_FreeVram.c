/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiVramQueue_CancelTexture();
s32 UiVramQueue_CancelPalette();
extern u8 NNS_GfdDefaultFuncFreePlttVram[];
extern u8 NNS_GfdDefaultFuncFreeTexVram[];

void UiTexture_FreeVram(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14) + 0x14) != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x18);
        if (t1 != 0) {
            UiVramQueue_CancelTexture(t1, 0x11c);
            UiVramQueue_CancelPalette(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)())*(u32 *)NNS_GfdDefaultFuncFreePlttVram)(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)())*(u32 *)NNS_GfdDefaultFuncFreeTexVram)(*(u32 *)((u8 *)t0 + 0x18));
        }
    }
    *(u32 *)((u8 *)t0 + 0x14) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
}

#pragma thumb reset
