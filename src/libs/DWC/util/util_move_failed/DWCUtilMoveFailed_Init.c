/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveFailed_LoadGraphics();
s32 DWCUtil_DrawMessage();
s32 DWCUtil_DrawTopMessage();
extern u8 sWork_util_move_failed[];
void DWCUtilMoveFailed_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveFailed_Init(void) {
    DWCUtilMoveFailed_LoadGraphics();
    DWCUtil_DrawMessage(0x20);
    s32 t0 = DWCUtil_DrawTopMessage(0x3c, -1, 0);
    *(u8 *)sWork_util_move_failed = t0;
    DWCUtil_SetState((u32)DWCUtilMoveFailed_StartFadeIn, sWork_util_move_failed);
}

#pragma thumb reset
