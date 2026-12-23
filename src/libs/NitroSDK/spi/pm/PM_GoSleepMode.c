#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 wake;   /* 0x0c */
    void *pre;  /* 0x10 */
    u32 f14;
    void *post; /* 0x18 */
} UnkPm_020da6fc;

extern UnkPm_020da6fc sWork_pm;

void PMi_ExecuteList(void *list);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u32 OS_DisableIrqMask(u32 mask);
BOOL OS_IsTickAvailable(void);
u32 OS_SetIrqMask(u32 mask);
u16 OS_GetBootType(void);
BOOL CTRDG_IsExisting(void);
u32 PM_GetLCDPower(void);
BOOL PM_GetBackLight(u32 *a, u32 *b);
void OS_SpinWaitSysCycles(u32 t);
BOOL PM_SetBackLight(u32 a, u32 b);
void PMi_WaitVBlank(void);
void PMi_StopDma(void);
void PMi_SendSleepStart(u16 trigger, u16 key);
void OS_Halt(void);
u32 PMi_SetLCDPower(u32 a, u32 b, u32 c, u32 d);
BOOL PMi_SetLED(u32 a);
void PM_ForceToPowerOff(void);

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IF (*(volatile u32 *)0x04000214)
#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

static inline u16 SetIme_020da6fc(u16 v) {
    u16 old = REG_IME;
    REG_IME = v;
    return old;
}

void PM_GoSleepMode(u32 trigger, u32 logic, u16 key) {
    u32 a;
    u32 b;
    u32 irq;
    u32 mask;
    u32 dispA;
    u32 dispB;
    u32 lcd;
    u16 ime;
    BOOL aborted = FALSE;
    u32 f1;
    u32 f2;

    PMi_ExecuteList(sWork_pm.pre);
    ime = SetIme_020da6fc(0);
    irq = OS_DisableInterrupts();
    mask = OS_DisableIrqMask(0x003fffff);
    OS_SetIrqMask(0x40000 | (OS_IsTickAvailable() ? 8 : 0));
    OS_RestoreInterrupts(irq);
    SetIme_020da6fc(1);
    if (trigger & 8) {
        u16 t = OS_GetBootType();
        if (t == 2 || t == 3) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (!CTRDG_IsExisting()) {
            trigger &= ~0x10;
        }
    }
    dispA = REG_DISPCNT;
    dispB = REG_DB_DISPCNT;
    lcd = PM_GetLCDPower();
    while (PM_GetBackLight(&a, &b)) {
        OS_SpinWaitSysCycles(0x51d23);
    }
    while (PM_SetBackLight(2, 0)) {
        OS_SpinWaitSysCycles(0x51d23);
    }
    PMi_WaitVBlank();
    REG_DISPCNT &= 0xfffcffff;
    REG_DB_DISPCNT &= 0xfffeffff;
    PMi_WaitVBlank();
    PMi_WaitVBlank();
    PMi_StopDma();
    sWork_pm.wake = 0;
    f1 = b ? 0x80 : 0;
    f2 = a ? 0x40 : 0;
    OS_SetIrqMask(0x40000);
    PMi_SendSleepStart((u16)(trigger | f2 | f1), (u16)(logic | key));
    while (sWork_pm.wake == 0) {
        OS_Halt();
    }
    OS_SetIrqMask(0x40000 | (OS_IsTickAvailable() ? 8 : 0));
    if ((trigger & 8) && (REG_IF & 0x100000)) {
        aborted = TRUE;
    }
    if (!aborted) {
        if (lcd == 1) {
            while (PMi_SetLCDPower(1, 1, 1, 1) != 1) {
            }
        } else {
            while (PMi_SetLED(1)) {
                OS_SpinWaitSysCycles(0x51d23);
            }
        }
        REG_DISPCNT = dispA;
        REG_DB_DISPCNT = dispB;
    }
    OS_SpinWaitSysCycles(0x360000);
    SetIme_020da6fc(0);
    OS_SetIrqMask(mask);
    OS_RestoreInterrupts(irq);
    SetIme_020da6fc(ime);
    if (aborted) {
        PM_ForceToPowerOff();
    }
    PMi_ExecuteList(sWork_pm.post);
}

#pragma thumb reset
