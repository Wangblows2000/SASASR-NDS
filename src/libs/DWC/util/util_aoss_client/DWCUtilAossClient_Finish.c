/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AOSS_Shutdown();
extern u8 sWork_util_aoss_client[];
s32 DWCUtilConfig_ImportAoss();
extern u8 data_02120288[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilAossClient_Finish(s32 p0) {
    AOSS_Shutdown();
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)sWork_util_aoss_client + 0x4);
        s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_util_aoss_client + 0x4) + 0x116);
        if (t1 == 0) {
            s32 t2 = *(u8 *)sWork_util_aoss_client;
            if (t2 == 1) {
                DWCUtilConfig_ImportAoss((t0 + 0x117), t2, t1, t0);
            }
        }
    }
    DWCUtilHeap_FreeAndClear(data_02120288);
}

#pragma thumb reset
