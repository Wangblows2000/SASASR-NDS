/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSendQueue_dwc_send_queue[];

void DWCi_InitSendQueue(void) {
    *(u32 *)sSendQueue_dwc_send_queue = 0;
    *(u32 *)((u8 *)sSendQueue_dwc_send_queue + 0x4) = 0;
}

#pragma thumb reset
