/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFades_util_fade[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilFade_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sFades_util_fade);
}

#pragma thumb reset
