/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 wcmw[];
s32 OS_CancelAlarm();
void WcmKeepAliveAlarm();
s32 OS_SetAlarm();
s32 OS_RestoreInterrupts();

void WCMi_ResetKeepAliveAlarm(void) {
    s32 t0 = OS_DisableInterrupts();
    OS_CancelAlarm((*(u32 *)((u8 *)wcmw + 0x4) + 0x1294));
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12de) == 9) {
        OS_SetAlarm((t1 + 0x1294), 0x22f5341, 0, (u32)WcmKeepAliveAlarm, 0);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
