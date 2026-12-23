/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_RecvPing();

void DWCi_GT2PingCallback_dwc_main(void) {
    DWCi_RecvPing();
}

#pragma thumb reset
