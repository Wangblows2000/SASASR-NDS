#include <nitro/types.h>
#include "libs/NitroSDK/os/os_interrupt.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/os/os_irqHandler.h"

typedef struct UnkStruct_021296a0_OS_GetIrqFunction UnkStruct_021296a0_OS_GetIrqFunction;
typedef struct UnkStruct_021296a0_OS_SetIrqFunction UnkStruct_021296a0_OS_SetIrqFunction;
typedef struct UnkStruct_021296a0_OSi_EnterDmaCallback UnkStruct_021296a0_OSi_EnterDmaCallback;

struct UnkStruct_021296a0_OS_GetIrqFunction {
    IrqFn_w48 fn;
    u32 enable;
    void *arg;
};

struct UnkStruct_021296a0_OS_SetIrqFunction {
    IrqFn_w48 fn;
    u32 enable;
    void *arg;
};

struct UnkStruct_021296a0_OSi_EnterDmaCallback { u32 w0, w1, w2; };

#pragma thumb on

void OS_InitIrqTable(void) {
    *(u32 *)((u8 *)OSi_IrqThreadQueue + 0x4) = 0;
    *(u32 *)OSi_IrqThreadQueue = 0;
}

void OS_SetIrqFunction(u32 mask, IrqFn_w48 fn) {
    s32 i;
    for (i = 0; i < 22; i++) {
        if (mask & 1) {
            UnkStruct_021296a0_OS_SetIrqFunction *info = NULL;
            s32 idx;
            if (i >= 8 && i <= 11) {
                idx = i - 8;
                info = &((UnkStruct_021296a0_OS_SetIrqFunction *)OSi_IrqCallbackInfo)[idx];
            } else if (i >= 3 && i <= 6) {
                idx = i + 1;
                info = &((UnkStruct_021296a0_OS_SetIrqFunction *)OSi_IrqCallbackInfo)[idx];
            } else {
                ((IrqFn_w48 *)OS_IRQTable)[i] = fn;
            }
            if (info) {
                info->fn = fn;
                info->arg = NULL;
                info->enable = TRUE;
            }
        }
        mask >>= 1;
    }
}

IrqFn_w48 OS_GetIrqFunction(u32 mask) {
    s32 i;
    IrqFn_w48 *p = (IrqFn_w48 *)OS_IRQTable;
    for (i = 0; i < 22; i++, p++) {
        if (mask & 1) {
            s32 idx;
            if (i >= 8 && i <= 11) {
                idx = i - 8;
                return ((UnkStruct_021296a0_OS_GetIrqFunction *)OSi_IrqCallbackInfo)[idx].fn;
            } else if (i >= 3 && i <= 6) {
                idx = i + 1;
                return ((UnkStruct_021296a0_OS_GetIrqFunction *)OSi_IrqCallbackInfo)[idx].fn;
            } else {
                return *p;
            }
        }
        mask >>= 1;
    }
    return NULL;
}

void OSi_EnterDmaCallback(u32 idx, u32 func, u32 arg) {
    u32 mask = 1 << (idx + 8);
    ((UnkStruct_021296a0_OSi_EnterDmaCallback *)OSi_IrqCallbackInfo)[idx].w0 = func;
    ((UnkStruct_021296a0_OSi_EnterDmaCallback *)data_021296a8)[idx].w0 = arg;
    ((UnkStruct_021296a0_OSi_EnterDmaCallback *)data_021296a4)[idx].w0 = OS_EnableIrqMask(mask) & mask;
}

void OSi_EnterTimerCallback(u32 idx, u32 func, u32 arg) {
    data_021296d0[idx].w0 = func;
    data_021296d8[idx].w0 = arg;
    OS_EnableIrqMask(1 << (idx + 3));
    data_021296d4[idx].w0 = 1;
}

s32 OS_SetIrqMask(s32 p0) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(volatile u32 *)0x4000210;
    *(volatile u32 *)0x4000210 = p0;
    u16 t2 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = t0;
    return t1;
}

s32 OS_EnableIrqMask(s32 p0) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(volatile u32 *)0x4000210;
    *(volatile u32 *)0x4000210 = ((s32)p0 | t1);
    u16 t2 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = t0;
    return t1;
}

s32 OS_DisableIrqMask(s32 p0) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(volatile u32 *)0x4000210;
    *(volatile u32 *)0x4000210 = (~(s32)p0 & t1);
    u16 t2 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = t0;
    return t1;
}

s32 OS_ResetRequestIrqMask(s32 p0) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(volatile u32 *)0x4000214;
    *(volatile u32 *)0x4000214 = p0;
    u16 t2 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = t0;
    return t1;
}

#pragma thumb reset

// asm: thumb stack canary init; link-time stack-size constants in pool

#pragma thumb on

asm void OS_SetIrqStackChecker(void) {
    ldr r3, =OS_IRQTable
    ldr r1, =0xfddb597d
    ldr r0, =0x3f7c
    ldr r2, =0x7bf9dd5b
    str r1, [r3, r0]
    add r0, r0, #4
    add r1, r3, r0
    ldr r0, =0x800
    sub r0, r1, r0
    str r2, [r0]
    bx lr
}

#pragma thumb reset

