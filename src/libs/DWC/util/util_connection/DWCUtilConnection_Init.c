#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c sState_util_connection;
UnkWork_0212032c *DWCUtilHeap_Alloc(s32 size, s32 align);
void DWCUtilConnection_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilConnection_CreateIcons(void);
void DWCUtilConnection_UpdateCursor(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnection_StartFadeIn(void);

void DWCUtilConnection_Init(void) {
    UnkWork_0212032c *w = DWCUtilHeap_Alloc(0x20, 4);
    sState_util_connection.f4 = w;
    w->f1d = 0;
    DWCUtilConnection_LoadGraphics();
    DWCUtilHeadline_Show(1);
    DWCUtil_DrawTopMessage(0x2f, -1, 0);
    DWCUtil_ShowStepBar(0);
    DWCUtilConnection_CreateIcons();
    DWCUtilConnection_UpdateCursor();
    DWCUtil_SetState(DWCUtilConnection_StartFadeIn);
}

#pragma thumb reset
