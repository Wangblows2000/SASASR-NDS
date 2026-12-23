#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 count;
    s32 pulled;
    BOOL (*cb)(void);
} UnkStruct_02129240;

extern UnkStruct_02129240 sPulledOutState_card_pullOut;
void CARDi_NotifyEvent(u32 a, u32 b);
void CARD_TerminateForPulledOut(void);
void OS_Terminate(void);

void CARDi_PulledOutCallback(u32 tag, u32 data) {
    u32 cmd = data & 0x3f;
    if (cmd == 0x11) {
        if (sPulledOutState_card_pullOut.pulled == 0) {
            BOOL r = TRUE;
            sPulledOutState_card_pullOut.pulled = r;
            CARDi_NotifyEvent(1, 0);
            if (sPulledOutState_card_pullOut.cb != 0) {
                r = sPulledOutState_card_pullOut.cb();
            }
            if (r) {
                CARD_TerminateForPulledOut();
            }
        }
    } else if (cmd == 2) {
        sPulledOutState_card_pullOut.count++;
        sPulledOutState_card_pullOut.pulled = 0;
        CARDi_NotifyEvent(2, 0);
    } else {
        OS_Terminate();
    }
}

#pragma thumb reset
