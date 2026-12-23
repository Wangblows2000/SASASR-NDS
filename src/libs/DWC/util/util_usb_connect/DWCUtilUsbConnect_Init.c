#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[11];
    u16 nickLen;
    u16 comment[27];
    u16 commentLen;
} UnkOwnerInfo;

extern u8 sResult_util_usb_connect;
void DWCUtilUsbConnect_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_ShowStepBar(s32 a);
void OS_GetOwnerInfo(UnkOwnerInfo *info);
void MIi_CpuClear16(u16 v, void *dst, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
void DWCUtil_DrawMessageWithName(u16 *name, s32 n);
void DWCUtilIcon_Create(s32 a);
void DWCUtilUsbSearch_Start(u32 fn);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(u32 fn);
void DWCUtilUsbConnect_OnUsbResult(void);
void DWCUtilUsbConnect_StartFadeIn(void);

void DWCUtilUsbConnect_Init(void) {
    UnkOwnerInfo info;
    u16 name[11];
    sResult_util_usb_connect = 0;
    DWCUtilUsbConnect_LoadGraphics();
    DWCUtilHeadline_Show(8);
    DWCUtil_ShowStepBar(2);
    OS_GetOwnerInfo(&info);
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info.nick, name, info.nickLen * 2);
    DWCUtil_DrawMessageWithName(name, 0x28);
    DWCUtilIcon_Create(0);
    DWCUtilUsbSearch_Start((u32)DWCUtilUsbConnect_OnUsbResult);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilUsbConnect_StartFadeIn);
}

#pragma thumb reset
