/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AiController_ResetPickupDelay();

void AiController_OnPickupReceived(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    AiController_ResetPickupDelay(p0, 0);
}

#pragma thumb reset
