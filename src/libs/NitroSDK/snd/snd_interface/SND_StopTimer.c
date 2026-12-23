#include <nitro/types.h>

void SNDi_IncAlarmId(s32 i);
void PushCommand_impl(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void SND_StopTimer(u32 a, u32 b, u32 mask, u32 d) {
    s32 i;
    u32 m = mask;
    for (i = 0; i < 8 && m != 0; i++, m >>= 1) {
        if (m & 1) {
            SNDi_IncAlarmId(i);
        }
    }
    PushCommand_impl(0xd, a, b, mask, d);
}
#pragma thumb reset
