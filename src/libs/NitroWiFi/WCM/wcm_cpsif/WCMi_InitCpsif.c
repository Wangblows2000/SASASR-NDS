/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wcmCpsifw[];
extern u8 data_02121bb4[];
s32 MI_CpuFill8();
extern u8 data_02121b90[];
s32 OS_InitMutex();

void WCMi_InitCpsif(void) {
    if (*(u8 *)wcmCpsifw == 0) {
        *(u8 *)wcmCpsifw = 1;
        *(u16 *)((u8 *)wcmCpsifw + 0x24) = 0;
        MI_CpuFill8(data_02121bb4, 0, 6);
        *(u32 *)((u8 *)wcmCpsifw + 0x8) = 0;
        *(u32 *)((u8 *)wcmCpsifw + 0x4) = 0;
        OS_InitMutex(data_02121b90);
    }
}

#pragma thumb reset
