#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkStruct_021202bc sWork_util_top_menu;
BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilFile_Unload(void *p);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnection_Init(void);
void DWCUtilOptMenu_Init(void);

void DWCUtilTopMenu_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilFile_Unload(sWork_util_top_menu.data);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    switch (sWork_util_top_menu.f0) {
    case 0:
        DWCUtil_SetTransition(1, 0);
        DWCUtil_SetState(DWCUtilConnection_Init);
        break;
    case 1:
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState(DWCUtilOptMenu_Init);
        break;
    }
}

#pragma thumb reset
