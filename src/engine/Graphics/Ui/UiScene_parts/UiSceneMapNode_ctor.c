#include <nitro/types.h>
#include "engine/Graphics/Ui/UiScene.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void UiSceneMapNode_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset
