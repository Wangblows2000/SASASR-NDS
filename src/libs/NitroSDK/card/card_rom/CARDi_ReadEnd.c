/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_ReadRomIDCore();
s32 CARDi_CheckPulledOutCore();
s32 CARDi_RefreshRom();
extern u8 cardi_common[];
s32 CARDi_EndTask();

void CARDi_ReadEnd(void) {
    CARDi_ReadRomIDCore();
    CARDi_CheckPulledOutCore();
    CARDi_RefreshRom(8);
    s32 t0 = *(u32 *)cardi_common;
    *(u32 *)t0 = 0;
    CARDi_EndTask(cardi_common, t0, 0);
}

#pragma thumb reset
