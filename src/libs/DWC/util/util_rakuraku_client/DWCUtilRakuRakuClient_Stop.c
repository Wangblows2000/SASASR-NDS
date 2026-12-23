/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RakuRaku_Stop();
s32 OS_Terminate();
extern u8 sStatus_util_rakuraku_client[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilRakuRakuClient_Stop(void) {
    s32 t0 = RakuRaku_Stop();
    if (t0 != 1) {
        OS_Terminate();
    }
    DWCUtilHeap_FreeAndClear(sStatus_util_rakuraku_client);
}

#pragma thumb reset
