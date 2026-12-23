#include <nitro/types.h>

typedef struct {
    u32 _0;
    u32 offTime;   /* 0x04 */
    u32 onTime;    /* 0x08 */
    u32 _c;
    u32 _10;
    u32 arg14;     /* 0x14 */
} UnkStruct_020da90c;

extern UnkStruct_020da90c sWork_pm;
s32 PMi_SetLED(u32 x);
void OS_SpinWaitSysCycles(u32 cycles);
s32 PMi_SetLEDAsync(u32 x, u32 a, u32 b);
s32 PMi_SetAmp(u32 x);
void PMi_WaitVBlank(void);

#define VBLANK_COUNT (*(vu32 *)0x02fffc3c)
#define REG_POWCNT (*(vu16 *)0x04000304)

#pragma thumb on
BOOL PMi_SetLCDPower(u32 mode, u32 sub, BOOL force, BOOL alt) {
    switch (mode) {
    case 1:
        if (!force && VBLANK_COUNT - sWork_pm.offTime <= 7) {
            return FALSE;
        }
        if (sub != 0) {
            if (alt) {
                while (PMi_SetLED(sub)) {
                    OS_SpinWaitSysCycles(0x51d23);
                }
            } else {
                while (PMi_SetLEDAsync(sub, 0, 0)) {
                    OS_SpinWaitSysCycles(0x51d23);
                }
            }
        }
        REG_POWCNT |= 1;
        while (PMi_SetAmp(sWork_pm.arg14)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        break;
    case 0:
        while (PMi_SetAmp(0)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        if (VBLANK_COUNT - sWork_pm.onTime <= 2) {
            PMi_WaitVBlank();
            PMi_WaitVBlank();
        }
        REG_POWCNT &= 0xfffe;
        sWork_pm.offTime = VBLANK_COUNT;
        if (sub != 0) {
            if (alt) {
                while (PMi_SetLED(sub)) {
                    OS_SpinWaitSysCycles(0x51d23);
                }
            } else {
                while (PMi_SetLEDAsync(sub, 0, 0)) {
                    OS_SpinWaitSysCycles(0x51d23);
                }
            }
        }
        break;
    }
    return TRUE;
}
#pragma thumb reset
