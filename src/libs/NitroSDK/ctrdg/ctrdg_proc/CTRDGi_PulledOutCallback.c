#include <nitro/types.h>

typedef struct {
    u8 _0[8];
    u32 initialized;  /* 0x08 */
    u32 done;         /* 0x0c */
    u8 _10[8];
    BOOL (*cb)(void); /* 0x18 */
} UnkState_020e0340;

extern UnkState_020e0340 sWork_ctrdg_proc;

void CTRDG_TerminateForPulledOut(void);
void OS_Terminate(void);

#pragma thumb on
void CTRDGi_PulledOutCallback(u32 tag, u32 data, BOOL err) {
    if ((data & 0x3f) == 0x11) {
        if (sWork_ctrdg_proc.done == 0) {
            BOOL r = FALSE;
            if (sWork_ctrdg_proc.cb != NULL) {
                r = sWork_ctrdg_proc.cb();
            }
            if (r) {
                CTRDG_TerminateForPulledOut();
            }
            sWork_ctrdg_proc.done = 1;
        }
    } else {
        OS_Terminate();
    }
}
#pragma thumb reset
