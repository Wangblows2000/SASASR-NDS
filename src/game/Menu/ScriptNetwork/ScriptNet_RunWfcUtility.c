/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gPad[];
s32 Pad_DisableTouch();
extern u8 data_027e018c[];
s32 NetManager_RunWfcUtility();
s32 OS_EnableInterrupts();
s32 Pad_EnableTouch();
extern u8 gFrontEndEntryPoint[];
extern u8 gFrontEndEntryOption[];
s32 MainLoop_SetNextState();

void ScriptNet_RunWfcUtility(void) {
    u32 t0 = *(u32 *)gPad;
    Pad_DisableTouch(t0);
    u16 t1 = *(volatile u16 *)0x4000304;
    u32 t2 = *(u32 *)data_027e018c;
    NetManager_RunWfcUtility(t2);
    u16 t3 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    OS_EnableInterrupts(1);
    u32 t4 = *(u32 *)gPad;
    Pad_EnableTouch(t4);
    *(u32 *)gFrontEndEntryPoint = 2;
    *(u32 *)gFrontEndEntryOption = 0;
    MainLoop_SetNextState(2, gFrontEndEntryOption, 0);
}

#pragma thumb reset
