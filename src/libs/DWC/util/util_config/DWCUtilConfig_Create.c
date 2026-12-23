/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sWork_util_config[];
s32 MATHi_CRC16InitTableRev();
s32 DWCi_BACKUPlRead();

void DWCUtilConfig_Create(void) {
    s32 t0 = DWCUtilHeap_Alloc(0x6f8, 0x20);
    *(u32 *)sWork_util_config = t0;
    MATHi_CRC16InitTableRev((t0 + 0x4f8), 0xa001);
    DWCi_BACKUPlRead(*(u32 *)sWork_util_config);
}

#pragma thumb reset
