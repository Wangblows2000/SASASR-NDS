/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RakuRaku_PushMessage();

void RakuRaku_OnAlarm(s32 p0) {
    RakuRaku_PushMessage(p0, 0);
}

#pragma thumb reset
