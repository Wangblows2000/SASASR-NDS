#include <nitro/types.h>

typedef struct {
    s32 f0;
    u8 pad4[0x14 - 4];
    u8 f14[8];
    char f1c[0x20];
} Obj_02009300;

extern u8 gUiSceneManager[];
extern char data_021034a8[];
extern char data_021034b0[];

void UiSceneManager_ShowObject(void *, u32, s32);
void UiSceneManager_HideObject(void *, u32, s32);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);
void UiSceneManager_SetText(void *, u32, u32);
void UiSceneManager_SetTextSource(void *, u32, void *);
const char *UiSceneManager_GetString(void *, u32, u32);
u32 NetStatus_GetErrorTextKey(void);
s32 NetStatus_GetErrorCode(void);
s32 NetStatus_GetErrorType(void);
void OS_SNPrintf(char *, u32, const char *, ...);

#pragma thumb on

void NetErrorMenu_ShowPopup(Obj_02009300 *o)
{
    const char *s;

    UiSceneManager_ShowObject(gUiSceneManager, 0x4835d131, 1);
    UiSceneManager_PlayAnim(gUiSceneManager, 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
    UiSceneManager_SetText(gUiSceneManager, 0x9cfb0031, NetStatus_GetErrorTextKey());
    UiSceneManager_SetTextSource(gUiSceneManager, 0xed65f608, o->f14);
    if (NetStatus_GetErrorCode() > 0) {
        s = UiSceneManager_GetString(gUiSceneManager, 0x81b5abbd, 0x50ca2ca7);
        OS_SNPrintf(o->f1c, 0x20, data_021034a8, s, NetStatus_GetErrorCode());
    } else {
        OS_SNPrintf(o->f1c, 0x20, data_021034b0, UiSceneManager_GetString(gUiSceneManager, 0x81b5abbd, 0xefd9e60d));
    }
    UiSceneManager_HideObject(gUiSceneManager, 0x4dc048d1, 1);
    UiSceneManager_HideObject(gUiSceneManager, 0x5d6fa064, 1);
    UiSceneManager_HideObject(gUiSceneManager, 0x84aba7e8, 1);
    UiSceneManager_HideObject(gUiSceneManager, 0xa1572318, 1);
    if (NetStatus_GetErrorType() != 7) {
        UiSceneManager_SetText(gUiSceneManager, 0x84aba7e8, 0xa0fa5ea4);
    }
    o->f0 = 1;
}

#pragma thumb reset
