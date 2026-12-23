#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 len;
    u16 text[1];
} UnkName_020812f8;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 sWork_util_move_confirm;
UnkName_020812f8 *DWCUtilChildSender_GetChildUser(void);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
void DWCUtilMoveConfirm_LoadGraphics(void);
void MIi_CpuClear16(u16 v, void *dst, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u16 *text);
void DWCUtilText_RequestUpload(void *w);
void DWCUtilChildSender_SetCallback(void (*cb)(void));
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveConfirm_OnMultibootEvent(void);
void DWCUtilMoveConfirm_StartFadeIn(void);

void DWCUtilMoveConfirm_Init(void) {
    u16 buf[11];
    UnkName_020812f8 *name = DWCUtilChildSender_GetChildUser();
    void *win = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_move_confirm.f1 = 0;
    sWork_util_move_confirm.f0 = 0;
    DWCUtilMoveConfirm_LoadGraphics();
    MIi_CpuClear16(0, buf, sizeof(buf));
    MIi_CpuCopy16(name->text, buf, name->len * 2);
    DWCUtilText_DrawTextRect(win, 8, 0x35, 0xf0, 0x1c, 2, 0x480, buf);
    DWCUtilText_RequestUpload(win);
    DWCUtilChildSender_SetCallback(DWCUtilMoveConfirm_OnMultibootEvent);
    DWCUtilMessageBox_Open(0x1d, 4, 0, -1, 0);
    DWCUtil_SetState(DWCUtilMoveConfirm_StartFadeIn);
}

#pragma thumb reset
