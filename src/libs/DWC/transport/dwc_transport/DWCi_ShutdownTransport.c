/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];
s32 DWCi_FreeSendQueue();

void DWCi_ShutdownTransport(void) {
    *(u32 *)sTransWork_dwc_transport = 0;
    DWCi_FreeSendQueue(sTransWork_dwc_transport, 0);
}

#pragma thumb reset
