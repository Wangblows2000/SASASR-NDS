/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 UiRenderer_SetLayer();
extern u8 GXi_DmaId[];
s32 MI_SendGXCommand();

void UiDevice_CallDisplayList(s32 p0, s32 p1, s32 p2) {
    UiRenderer_SetLayer(p2);
    MI_SendGXCommand(*(u32 *)GXi_DmaId, p0, ((s32)p1 << 2));
}
