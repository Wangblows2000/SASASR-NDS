/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_config[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilConfig_Destroy(void) {
    DWCUtilHeap_FreeAndClear(sWork_util_config);
}

#pragma thumb reset
