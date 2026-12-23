/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sStatus_util_rakuraku_client[];
void DWCUtilRakuRakuClient_OnStatus();
void DWCUtilRakuRakuClient_Free();
void DWCUtilRakuRakuClient_Alloc();
s32 RakuRaku_Start();
s32 OS_Terminate();
s32 OS_Sleep();

void DWCUtilRakuRakuClient_Start(void) {
    s32 t0 = DWCUtilHeap_Alloc(0xc, -4);
    *(u32 *)sStatus_util_rakuraku_client = t0;
    s32 t1 = RakuRaku_Start(0xf, 0x40, (u32)DWCUtilRakuRakuClient_OnStatus, (u32)DWCUtilRakuRakuClient_Alloc, (u32)DWCUtilRakuRakuClient_Free, 0x800);
    if (t1 != 1) {
        OS_Terminate();
    }
    OS_Sleep(0xa);
}

#pragma thumb reset
