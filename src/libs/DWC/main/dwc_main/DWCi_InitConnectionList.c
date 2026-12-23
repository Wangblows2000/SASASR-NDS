/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sConnections_dwc_main[];
s32 MIi_CpuClear32();
extern u8 sConnectionRecords_dwc_main[];

void DWCi_InitConnectionList(void) {
    MIi_CpuClear32(0, sConnections_dwc_main, 0x80);
    MIi_CpuClear32(0, sConnectionRecords_dwc_main, 0x100);
}

#pragma thumb reset
