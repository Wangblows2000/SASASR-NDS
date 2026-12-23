/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gt2Send();
s32 DWCi_ProcessSendQueue();

void DWCi_FlushSendQueue(void) {
    DWCi_ProcessSendQueue((u32)gt2Send);
}

#pragma thumb reset
