// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiTextureList.h"

#pragma thumb on

void UiTexture_FreeVram(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14) + 0x14) != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x18);
        if (t1 != 0) {
            ((s32 (*)(...))UiVramQueue_CancelTexture)(t1, 0x11c);
            UiVramQueue_CancelPalette(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)(...))*(u32 *)NNS_GfdDefaultFuncFreePlttVram)(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)(...))*(u32 *)((u8 *)&NNS_GfdDefaultFuncFreeTexVram))(*(u32 *)((u8 *)t0 + 0x18));
        }
    }
    *(u32 *)((u8 *)t0 + 0x14) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
extern "C" u8 UiTexture_IsUploadPending(UiTexture *o) {
    UiTextureEntry *s = o->textureDef->texture;
    BOOL a = UiVramQueue_IsTextureQueued(s->textureVramKey);
    BOOL b = UiVramQueue_IsPaletteQueued(s->paletteVramKey);
    if (a || b) {
        o->isUploadPending = 1;
    } else {
        o->isUploadPending = 0;
    }
    return o->isUploadPending;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiTexture_GetHeight(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x1c) + 0x10);
}

s32 UiTexture_GetWidth(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x1c) + 0xc);
}

#pragma thumb reset

