#include <w12/wl.h>

#pragma thumb on

BOOL DWC_IsServerMyself(UnkStruct_wl *);
BOOL DWC_CloseConnectionHard(u8);

void WfcLink_CloseTimedOutPeers(UnkStruct_wl *o) {
    u32 i;
    if (DWC_IsServerMyself(o)) {
        for (i = 0; i < 4; i++) {
            if (((u8 *)o)[i + 0x3359] != 0) {
                ((u8 *)o)[i + 0x3359] = 0;
                if (DWC_CloseConnectionHard(i)) {
                    if (WfcLink_PollError(o)) {
                        WfcLink_HandleError(o);
                    }
                }
            }
        }
    }
}

#pragma thumb reset
