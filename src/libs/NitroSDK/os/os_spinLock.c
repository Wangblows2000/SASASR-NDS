#include <nitro/types.h>
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/mi/mi_swap.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

s32 OSi_DoLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        WaitByLoop(0x400);
    }
    return lastLockFlag;
}

void OS_LockByWord(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())OSi_DoLockByWord)(p0, p1, p2, 0);
}

s32 OSi_DoUnlockByWord(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u16 *)((u8 *)p1 + 0x4);
    if ((s32)p0 != t0) {
        return -2;
    }
    s32 v1 = (s32)p0;
    if ((s32)p3 != 0) {
        s32 t2 = ((s32 (*)())OS_DisableInterrupts_IrqAndFiq)(v1, t0);
        v1 = t2;
    } else {
        s32 t3 = OS_DisableInterrupts();
        v1 = t3;
    }
    *(u16 *)((u8 *)p1 + 0x4) = 0;
    if ((s32)p2 != 0) {
        ((s32 (*)())(s32)p2)(0);
    }
    *(u32 *)p1 = 0;
    if ((s32)p3 != 0) {
        OS_RestoreInterrupts_IrqAndFiq(v1);
    } else {
        OS_RestoreInterrupts(v1);
    }
    return 0;
}

void OS_UnlockByWord(s32 p0, s32 p1, s32 p2) {
    OSi_DoUnlockByWord(p0, (u8 *)p1, p2, 0);
}

s32 OSi_DoTryLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    u32 enabled = disableFiq ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();
    lastLockFlag = MI_SwapWord(lockID, (u32 *)lockp);
    if (lastLockFlag == 0) {
        if (ctrlFuncp) {
            ctrlFuncp();
        }
        lockp->ownerID = lockID;
    }
    if (disableFiq) {
        OS_RestoreInterrupts_IrqAndFiq(enabled);
    } else {
        OS_RestoreInterrupts(enabled);
    }
    return lastLockFlag;
}

void OS_TryLockByWord(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())OSi_DoTryLockByWord)(p0, p1, p2, 0);
}

void OS_UnlockCartridge(s32 p0) {
    OSi_DoUnlockByWord(p0, (u8 *)0x2ffffe8, (u32)OSi_FreeCartridgeBus, 1);
}

#pragma thumb reset

// asm: hand-written thumb jump veneer via r1 (CW tail calls always use r3: 232 of 232 others in the ROM)

#pragma thumb on

asm void OS_UnLockCartridge_veneer(s32 lockId) {
    ldr r1, =OS_UnlockCartridge
    bx r1
}

void OS_TryLockCartridge(s32 p0) {
    ((s32 (*)())OSi_DoTryLockByWord)(p0, 0x2ffffe8, (u32)OSi_AllocateCartridgeBus, 1);
}

void OSi_AllocateCartridgeBus(void) {
    *(volatile u16 *)0x4000204 = (*(volatile u16 *)0x4000204 & ~0x80);
}

void OSi_FreeCartridgeBus(void) {
    *(volatile u16 *)0x4000204 = (0x80 | *(volatile u16 *)0x4000204);
}

void OS_UnlockCard(s32 p0) {
    OS_UnlockByWord(p0, 0x2ffffe0, (u32)OSi_FreeCardBus);
}

void OS_TryLockCard(s32 p0) {
    OS_TryLockByWord(p0, 0x2ffffe0, (u32)OSi_AllocateCardBus);
}

void OSi_AllocateCardBus(void) {
    *(volatile u16 *)0x4000204 = (-2049 & *(volatile u16 *)0x4000204);
}

void OSi_FreeCardBus(void) {
    *(volatile u16 *)0x4000204 = (((u32)0x4000204 >> 0xf) | *(volatile u16 *)0x4000204);
}

s32 OS_ReadOwnerOfLockWord(u8 *p0) {
    return *(u16 *)((u8 *)p0 + 0x4);
}

#pragma thumb reset

// asm: OS lock-ID alloc: clz

asm s32 OS_GetLockID(void) {
    ldr r3, =0x02ffffb0
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    movne r0, #0x40
    bne @1
    add r3, r3, #4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, =0xfffffffd
    bxeq lr
    mov r0, #0x60
@1:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
}

// asm: OS lock-ID release: NitroSDK asm, pl/mi conditional chain CW never emits

asm void OS_ReleaseLockID(u16 lockID) {
    ldr r3, =0x02ffffb0
    cmp r0, #0x60
    addpl r3, r3, #4
    subpl r0, r0, #0x60
    submi r0, r0, #0x40
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
}

