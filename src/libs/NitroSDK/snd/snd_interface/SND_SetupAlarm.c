#include <nitro/types.h>

u32 SNDi_SetAlarmHandler(u32 a, u32 b, u32 c);
void PushCommand_impl(u32 id, u32 a, u32 b, u32 c, u32 d);

#pragma thumb on
void SND_SetupAlarm(u32 a, u32 b, u32 c, u32 d, u32 e) {
    PushCommand_impl(0x12, a, b, c, SNDi_SetAlarmHandler(a, d, e));
}
#pragma thumb reset
