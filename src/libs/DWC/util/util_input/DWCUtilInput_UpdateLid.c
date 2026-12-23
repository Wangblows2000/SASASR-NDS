#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 closed;
} UnkStruct_021203a8;

extern UnkStruct_021203a8 sInput_util_input;
extern BOOL PM_SetLCDPower(s32 a);
extern void OS_WaitVBlankIntr(void);
extern void GX_DispOn(void);
extern void GX_DispOff(void);

void DWCUtilInput_UpdateLid(void) {
    if (sInput_util_input.closed) {
        if (!((*(vu16 *)0x02ffffa8 & 0x8000) >> 15)) {
            if (PM_SetLCDPower(1)) {
                OS_WaitVBlankIntr();
                GX_DispOn();
                *(vu32 *)0x04001000 |= 1 << 16;
                OS_WaitVBlankIntr();
                sInput_util_input.closed = 0;
            }
        }
    } else {
        if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
            OS_WaitVBlankIntr();
            GX_DispOff();
            *(vu32 *)0x04001000 &= 0xfffeffff;
            OS_WaitVBlankIntr();
            if (PM_SetLCDPower(0)) {
                sInput_util_input.closed = 1;
            }
        }
    }
}

#pragma thumb reset
