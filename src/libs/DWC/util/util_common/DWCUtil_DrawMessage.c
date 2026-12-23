/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilText_CreateBgCanvas();
extern u8 gDWCUtilMessages[];
s32 DWCUtil_GetMessage();
s32 DWCUtil_GetMessageTextFlags();
s32 DWCUtilText_DrawTextRect();
s32 DWCUtilText_RequestUpload();

void DWCUtil_DrawMessage(s32 p0) {
    s32 t0 = DWCUtilText_CreateBgCanvas(0, 0);
    s32 t1 = DWCUtil_GetMessage(*(u32 *)gDWCUtilMessages, p0);
    s32 t2 = DWCUtil_GetMessageTextFlags();
    DWCUtilText_DrawTextRect(t0, 0xd, 0x28, 0xe6, 0x70, 2, t2, t1);
    DWCUtilText_RequestUpload(t0);
}

#pragma thumb reset
