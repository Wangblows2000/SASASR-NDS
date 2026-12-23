#include <nitro/types.h>

extern u8 sCommandQueue_wm_system[];
BOOL OS_ReceiveMessage(void *q, void **out, u32 block);
void OS_JamMessage(void *q, void *msg, u32 block);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on

u16 *WmGetCommandBuffer4Arm7(void) {
    u16 *msg;
    if (!OS_ReceiveMessage(sCommandQueue_wm_system, (void **)&msg, 0)) {
        return NULL;
    }
    DC_InvalidateRange(msg, 2);
    if (!(*msg & 0x8000)) {
        OS_JamMessage(sCommandQueue_wm_system, msg, 1);
        return NULL;
    }
    return msg;
}

#pragma thumb reset
