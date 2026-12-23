#include <nitro/types.h>
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSDK/ctrdg/ctrdg_common.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_boot_type.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"

typedef struct UnkDmaCnt_020da690 UnkDmaCnt_020da690;
typedef struct UnkPm_020da6fc UnkPm_020da6fc;
typedef struct UnkStruct_020da90c UnkStruct_020da90c;
typedef struct W188PmState W188PmState;

struct UnkPm_020da6fc {
    u8 pad0[0xc];
    u32 wake;   /* 0x0c */
    void *pre;  /* 0x10 */
    u32 f14;
    void *post; /* 0x18 */
};

struct W188PmState {
    u16 init;                                         /* 0x00 */
    u16 _02;
    u32 offTime;                                      /* 0x04 */
    u32 onTime;                                       /* 0x08 */
    u32 flagC;                                        /* 0x0c */
    u8 _10[0x2c - 0x10];
    u32 busy;                                         /* 0x2c */
    void (*cb)(s32 result, void *arg, void *st, u32); /* 0x30 */
    void *cbArg;                                      /* 0x34 */
    u16 *data;                                        /* 0x38 */
};

struct UnkStruct_020da90c {
    u32 _0;
    u32 offTime;   /* 0x04 */
    u32 onTime;    /* 0x08 */
    u32 _c;
    u32 _10;
    u32 arg14;     /* 0x14 */
};

struct UnkDmaCnt_020da690 {
    vu32 cnt;
    vu32 _4;
    vu32 _8;
};

#define REG_IME_020da214 (*(volatile u16 *)0x04000208)

#pragma thumb on
void PMi_WaitBusy(void) {
    volatile u32 *cnt = &data_0212b70c;
    while (*cnt != 0) {
        if (((sWaitBusyFlags_pm & 2) && OS_GetProcMode() == 0x12) ||
            ((sWaitBusyFlags_pm & 4) && OS_GetCpsrIrq() == 0x80) ||
            ((sWaitBusyFlags_pm & 8) && REG_IME_020da214 == 0)) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}

void PMi_DummyCallback(s32 p0, u8 *p1) {
    if ((s32)p1 != 0) {
        *(u32 *)p1 = p0;
    }
}

void PMi_CallCallbackAndUnlock(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_pm) + 0x30);
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sWork_pm) + 0x34);
    *(u32 *)((u8 *)((u8 *)&sWork_pm) + 0x2c) = 0;
    if (t0 != 0) {
        *(u32 *)((u8 *)((u8 *)&sWork_pm) + 0x30) = 0;
        ((s32 (*)())t0)(p0, t1, ((u8 *)&sWork_pm), 0);
    }
}

void PMi_WaitVBlank(void) {
    volatile u32 old = *(volatile u32 *)0x02fffc3c;
    for (;;) {
        u32 cur = *(volatile u32 *)0x02fffc3c;
        if (old != cur) {
            break;
        }
    }
}
#pragma thumb reset

/* power-manager state at sWork_pm */

#pragma thumb on
void PM_Init(void) {
    u32 v;
    if (sWork_pm.initialized) {
        return;
    }
    sWork_pm.initialized = 1;
    sWork_pm.isLocked = 0;
    sWork_pm.callback = NULL;
    PXI_Init();
    while (!PXI_IsCallbackReady(8, 1)) {
        WaitByLoop(100);
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    v = *(volatile u32 *)0x02fffc3c;
    sWork_pm.dispOffCount = v;
    sWork_pm.lcdOffCount = v;
}
#pragma thumb reset

/* power-manager state at sWork_pm */

#pragma thumb on
void PMi_CommonCallback(u32 tag, u32 data, BOOL err) {
    u16 cmd = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        PMi_CallCallbackAndUnlock((cmd == 0x61 || cmd == 0x62) ? 1 : 2);
        return;
    }
    switch (cmd) {
    case 0x61:
        if (sWork_pm.returnValue != NULL) {
            *sWork_pm.returnValue = result;
        }
        result = 0;
        break;
    case 0x60:
        result = 0;
        break;
    case 0x63:
        sWork_pm.isSleepEnd = 1;
        break;
    case 0x62:
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}
#pragma thumb reset

/* power-manager state at sWork_pm */

#pragma thumb on
s32 PMi_SendCommandWordsAsync(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg) {
    u32 e = OS_DisableInterrupts();
    s32 i;

    if ((*(W188PmState *)&sWork_pm).busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    (*(W188PmState *)&sWork_pm).busy = 1;
    (*(W188PmState *)&sWork_pm).data = data;
    (*(W188PmState *)&sWork_pm).cb = cb;
    (*(W188PmState *)&sWork_pm).cbArg = arg;
    for (i = 0; i < n; i++) {
        PMi_SendPxiData(words[i]);
    }
    OS_RestoreInterrupts(e);
    return 0;
}

void PMi_SendCommandWords(const u32 *words, s32 n) {
    volatile u32 result;
    for (;;) {
        result = 0xffff0000;
        while (PMi_SendCommandWordsAsync(words, n, NULL, ((void (*)(s32, void *, void *, u32))PMi_DummyCallback), (void *)&result)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        while (result == 0xffff0000) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        if (result == 0) {
            break;
        }
        OS_SpinWaitSysCycles(0x51d23);
    }
}

s32 PMi_SendSleepStart(u16 a, u16 b) {
    u32 words[2];

    words[0] = 0x03006000;
    PMi_SendCommandWords(words, 1);
    while (PMi_SetLCDPower(0, 2, 0, 1) != 1) {
    }
    words[0] = 0x02006200 | (a & 0xff);
    words[1] = 0x01010000 | (b & 0xffff);
    PMi_SendCommandWords(words, 2);
    return 0;
}

s32 PM_SendUtilityCommandAsync(u32 reg, u32 val, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg) {
    u32 words[2];

    words[0] = 0x02006100 | (u8)reg;
    words[1] = 0x01010000 | (u16)val;
    return PMi_SendCommandWordsAsync(words, 2, data, cb, arg);
}

s32 PM_SendUtilityCommand(u32 reg, u32 val, u16 *data) {
    s32 result;
    s32 r = PM_SendUtilityCommandAsync(reg, val, data, ((void (*)(s32, void *, void *, u32))PMi_DummyCallback), &result);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return result;
}

s32 PMi_SetLEDAsync(u32 mode, PmCb_w188 cb, void *arg) {
    u32 reg;
    switch (mode) {
    case 1:
        reg = 1;
        break;
    case 3:
        reg = 2;
        break;
    case 2:
        reg = 3;
        break;
    default:
        reg = 0;
        break;
    }
    if (reg != 0) {
        return PM_SendUtilityCommandAsync(reg, 0, NULL, cb, arg);
    }
    return 0xffff;
}

s32 PMi_SetLED(u32 mode) {
    s32 result;
    s32 r = PMi_SetLEDAsync(mode, ((void (*)(s32, void *, void *, u32))PMi_DummyCallback), &result);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return result;
}

s32 PM_SetBackLightAsync(u32 a, u32 b, PmCb_w188 cb, void *arg) {
    u32 reg = 0;
    if (a == 0) {
        if (b == 1) {
            reg = 6;
        }
        if (b == 0) {
            reg = 7;
        }
    } else if (a == 1) {
        if (b == 1) {
            reg = 4;
        }
        if (b == 0) {
            reg = 5;
        }
    } else if (a == 2) {
        if (b == 1) {
            reg = 8;
        }
        if (b == 0) {
            reg = 9;
        }
    }
    if (reg != 0) {
        return PM_SendUtilityCommandAsync(reg, 0, NULL, cb, arg);
    }
    return 0xffff;
}

s32 PM_SetBackLight(u32 a, u32 b) {
    s32 result;
    s32 r = PM_SetBackLightAsync(a, b, ((void (*)(s32, void *, void *, u32))PMi_DummyCallback), &result);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return result;
}

void PM_ForceToPowerOffAsync(s32 p0, s32 p1) {
    PMi_PrepareForPowerOff();
    PM_SendUtilityCommandAsync(0xe, 0, 0, p0, (void *)p1);
}

s32 PMi_ForceToPowerOff(void) {
    s32 result;
    s32 r = ((s32 (*)(PmCb_w188, void *))PM_ForceToPowerOffAsync)(((void (*)(s32, void *, void *, u32))PMi_DummyCallback), &result);
    if (r != 0) {
        return r;
    }
    sWaitBusyFlags_pm = 0xc;
    PMi_WaitBusy();
    sWaitBusyFlags_pm = 2;
    return result;
}

void PM_ForceToPowerOff(void) {
    while (PMi_ForceToPowerOff() != 0) {
        OS_SpinWaitSysCycles(0x51d23);
    }
    OS_DisableInterrupts();
    MI_StopAllDma();
    for (;;) {
        OS_Halt();
    }
}

s32 PMi_SetAmp(s32 p0) {
    s32 t0 = PM_GetLCDPower();
    if (t0 != 0) {
        s32 t1 = PM_SendUtilityCommand(0x10, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
        return t1;
    }
    return 0;
}

s32 PM_GetBackLight(BOOL *a, BOOL *b) {
    u16 v;
    s32 r = PM_SendUtilityCommand(0xf, 3, &v);
    if (r == 0) {
        if (a != NULL) {
            *a = (v & 8) ? TRUE : FALSE;
        }
        if (b != NULL) {
            *b = (v & 4) ? TRUE : FALSE;
        }
    }
    return r;
}

void PMi_SendPxiData(u32 word) {
    while (PXI_SendWordByFifo(8, word, 0) != 0) {
    }
}
#pragma thumb reset

#define DMA_CNT_020da690 ((UnkDmaCnt_020da690 *)0x040000b8)
#define REG_ROMCNT_020da690 (*(vu32 *)0x040001a4)

#pragma thumb on
void PMi_StopDma(void) {
    u32 i;
    for (i = 0; i <= 3; i++) {
        u32 timing;
        data_0212b6fc[i] = DMA_CNT_020da690[i].cnt;
        timing = DMA_CNT_020da690[i].cnt & 0x38000000;
        switch (timing) {
        case 0x28000000:
            while (REG_ROMCNT_020da690 & 0x80000000) {
            }
            break;
        case 0x18000000:
        case 0x20000000:
            MI_WaitDma(i);
            break;
        default:
            if (!(DMA_CNT_020da690[i].cnt & 0x02000000)) {
                MI_WaitDma(i);
            } else {
                MI_StopDma(i);
            }
            break;
        }
    }
}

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

    PMi_ExecuteList((*(UnkPm_020da6fc *)&sWork_pm).pre);
    ime = SetIme_020da6fc(0);
    irq = OS_DisableInterrupts();
    mask = OS_DisableIrqMask(0x003fffff);
    OS_SetIrqMask(0x40000 | (OS_IsTickAvailable() ? 8 : 0));
    OS_RestoreInterrupts(irq);
    SetIme_020da6fc(1);
    if (trigger & 8) {
        u16 t = ((u16 (*)(void))OS_GetBootType)();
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
    while (PM_GetBackLight((BOOL *)&a, (BOOL *)&b)) {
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
    (*(UnkPm_020da6fc *)&sWork_pm).wake = 0;
    f1 = b ? 0x80 : 0;
    f2 = a ? 0x40 : 0;
    OS_SetIrqMask(0x40000);
    PMi_SendSleepStart((u16)(trigger | f2 | f1), (u16)(logic | key));
    while ((*(UnkPm_020da6fc *)&sWork_pm).wake == 0) {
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
            while (((BOOL (*)(u32))PMi_SetLED)(1)) {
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
    PMi_ExecuteList((*(UnkPm_020da6fc *)&sWork_pm).post);
}

#pragma thumb reset

#define VBLANK_COUNT (*(vu32 *)0x02fffc3c)
#define REG_POWCNT (*(vu16 *)0x04000304)

#pragma thumb on
BOOL PMi_SetLCDPower(u32 mode, u32 sub, BOOL force, BOOL alt) {
    switch (mode) {
    case 1:
        if (!force && VBLANK_COUNT - (*(UnkStruct_020da90c *)&sWork_pm).offTime <= 7) {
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
        while (PMi_SetAmp((*(UnkStruct_020da90c *)&sWork_pm).arg14)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        break;
    case 0:
        while (PMi_SetAmp(0)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        if (VBLANK_COUNT - (*(UnkStruct_020da90c *)&sWork_pm).onTime <= 2) {
            PMi_WaitVBlank();
            PMi_WaitVBlank();
        }
        REG_POWCNT &= 0xfffe;
        (*(UnkStruct_020da90c *)&sWork_pm).offTime = VBLANK_COUNT;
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

BOOL PM_SetLCDPower(u32 mode) {
    if (mode != 1) {
        mode = 0;
        if (GX_IsDispOn()) {
            GX_DispOff();
        }
    }
    return PMi_SetLCDPower(mode, 0, 0, 1);
}

s32 PM_GetLCDPower(void) {
    u16 t0 = *(volatile u16 *)0x4000304;
    s32 v1 = 1;
    if ((t0 & 1) == 0) {
        v1 = 0;
    }
    return v1;
}

void PMi_SendLEDPatternCommand(s32 p0) {
    PM_SendUtilityCommand(0x12, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
}

s32 PM_GetLEDPattern(u32 *out)
{
    u16 v;
    s32 r = PM_SendUtilityCommand(0xf, 8, &v);
    if (r == 0 && out != NULL) {
        *out = v;
    }
    return r;
}

void PMi_InsertList(PMSleepCallbackInfo **head, PMSleepCallbackInfo *n, s32 key, s32 mode)
{
    u32 e;
    PMSleepCallbackInfo *cur;
    PMSleepCallbackInfo *prev;
    if (head != NULL) {
        (*(s32 *)&n->unk_8) = key;
        e = OS_DisableInterrupts();
        cur = *head;
        prev = NULL;
        while (cur != NULL) {
            if (mode == 0 && (s32)cur->unk_8 > key) break;
            if (mode == 1 && (s32)cur->unk_8 >= key) break;
            prev = cur;
            cur = (PMSleepCallbackInfo *)cur->unk_c;
        }
        if (cur != NULL) {
            (*(PMSleepCallbackInfo * *)&n->unk_c) = cur;
        } else {
            (*(PMSleepCallbackInfo * *)&n->unk_c) = NULL;
        }
        if (prev != NULL) {
            (*(PMSleepCallbackInfo * *)&prev->unk_c) = n;
        } else {
            *head = n;
        }
        OS_RestoreInterrupts(e);
    }
}

void PMi_DeleteList(CbNode_w189 **head, CbNode_w189 *n)
{
    u32 e;
    CbNode_w189 *cur;
    CbNode_w189 *prev;
    if (head != NULL) {
        e = OS_DisableInterrupts();
        prev = cur = *head;
        while (cur != NULL) {
            if (cur == n) {
                if (cur == prev) {
                    *head = cur->next;
                } else {
                    prev->next = cur->next;
                }
                break;
            }
            prev = cur;
            cur = cur->next;
        }
        OS_RestoreInterrupts(e);
    }
}

void PMi_ExecuteList(PMSleepCallbackInfo *n)
{
    while (n != NULL) {
        n->callback(n->arg);
        n = (PMSleepCallbackInfo *)n->unk_c;
    }
}

void PM_AppendPreSleepCallback(s32 p0) {
    PMi_InsertList((PMSleepCallbackInfo **)data_0212b6f0, (PMSleepCallbackInfo *)p0, 0xff, 0);
}

void PM_PrependPreSleepCallback(s32 p0) {
    PMi_InsertList((PMSleepCallbackInfo **)data_0212b6f0, (PMSleepCallbackInfo *)p0, -255, 1);
}

void PM_AppendPostSleepCallback(s32 p0) {
    PMi_InsertList((PMSleepCallbackInfo **)data_0212b6f8, (PMSleepCallbackInfo *)p0, 0xff, 0);
}

void PM_InsertPreSleepCallback(s32 p0, s32 p1) {
    PMi_InsertList((PMSleepCallbackInfo **)data_0212b6f0, (PMSleepCallbackInfo *)p0, p1, 0);
}

void PM_DeletePreSleepCallback(s32 p0) {
    PMi_DeleteList((CbNode_w189 **)data_0212b6f0, (CbNode_w189 *)p0);
}

void PM_DeletePostSleepCallback(s32 p0) {
    PMi_DeleteList((CbNode_w189 **)data_0212b6f8, (CbNode_w189 *)p0);
}

void PMi_PrepareForPowerOff(void)
{
    s32 saved;
    OS_SpinWaitSysCycles(0x360000);
    saved = sWaitBusyFlags_pm;
    sWaitBusyFlags_pm = 0xe;
    if (PM_GetLCDPower() != 1) {
        while (PM_SetBackLight(2, 0) != 0) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        while (PM_SetLCDPower(1) == 0) {
            OS_SpinWaitSysCycles(5);
        }
    }
    sWaitBusyFlags_pm = saved;
}

void PMi_SetDispOffCount(void) {
    *(u32 *)((u8 *)((u8 *)&sWork_pm) + 0x8) = *(u32 *)0x2fffc3c;
}

#pragma thumb reset

