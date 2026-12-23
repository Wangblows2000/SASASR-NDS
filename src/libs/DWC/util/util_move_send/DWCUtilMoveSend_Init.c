/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveSend_LoadGraphics();
s32 DWCUtil_DrawMessage();
s32 DWCUtilIcon_Create();
s32 DWCUtilLinkIcon_Create();
s32 DWCUtilSound_PlaySe();
void DWCUtilMoveSend_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveSend_Init(void) {
    DWCUtilMoveSend_LoadGraphics();
    DWCUtil_DrawMessage(0x1e);
    DWCUtilIcon_Create(0);
    DWCUtilLinkIcon_Create(1);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilMoveSend_StartFadeIn);
}

#pragma thumb reset
