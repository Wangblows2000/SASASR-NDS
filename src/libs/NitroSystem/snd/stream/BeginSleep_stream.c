/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_StopTimer();
s32 SND_GetCurrentCommandTag();
s32 SND_FlushCommand();
s32 SND_WaitForCommandProc();

void BeginSleep_stream(u8 *p0) {
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) != 0) {
        SND_StopTimer(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
        s32 t0 = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(t0);
    }
}

#pragma thumb reset
