/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_StartTimer();
s32 PM_PrependPreSleepCallback();
s32 PM_AppendPostSleepCallback();

void NNS_SndStrmStart(u8 *p0) {
    SND_StartTimer(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) == 0) {
        PM_PrependPreSleepCallback(((u8 *)p0 + 0x8));
        PM_AppendPostSleepCallback(((u8 *)p0 + 0x18));
        *(u32 *)((u8 *)p0 + 0x2c) = (2 | *(u32 *)((u8 *)p0 + 0x2c));
    }
}

#pragma thumb reset
