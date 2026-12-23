#include <nitro/types.h>
#include "libs/NitroSDK/os/os_arena.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/os/os_emulator.h"
#include "libs/NitroSDK/os/os_protectionRegion.h"

typedef struct UnkStruct_0212997c UnkStruct_0212997c;

struct UnkStruct_0212997c { BOOL initialized; BOOL mainExInitialized; };

#pragma thumb on

void OS_InitArena(void) {
    if ((*(BOOL *)OSi_Initialized)) {
        return;
    }
    (*(BOOL *)OSi_Initialized) = TRUE;
    OS_SetArenaHi(0, (s32)OS_GetInitArenaHi(0));
    OS_SetArenaLo(0, (s32)OS_GetInitArenaLo(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, (s32)OS_GetInitArenaHi(3));
    OS_SetArenaLo(3, (s32)OS_GetInitArenaLo(3));
    OS_SetArenaHi(4, (s32)OS_GetInitArenaHi(4));
    OS_SetArenaLo(4, (s32)OS_GetInitArenaLo(4));
    OS_SetArenaHi(5, (s32)OS_GetInitArenaHi(5));
    OS_SetArenaLo(5, (s32)OS_GetInitArenaLo(5));
    OS_SetArenaHi(6, (s32)OS_GetInitArenaHi(6));
    OS_SetArenaLo(6, (s32)OS_GetInitArenaLo(6));
}

void OS_InitArenaEx(void) {
    OS_GetConsoleType();
    s32 t0 = (s32)OS_GetInitArenaHi(2);
    OS_SetArenaHi(2, t0);
    s32 t1 = (s32)OS_GetInitArenaLo(2);
    OS_SetArenaLo(2, t1);
    OS_SetProtectionRegion(1, 0x2000000, 0x2a);
}

s32 OS_GetArenaHi(s32 p0) {
    return *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffdc4);
}

s32 OS_GetArenaLo(s32 p0) {
    return *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffda0);
}

#pragma thumb reset

// asm: thumb arena-hi lookup; link-time constants (no reloc) + jump table

#pragma thumb on

/* Arena-hi lookup; the DTCM case uses linker-defined absolute constants
   (stack sizes) that the compiler cannot emit as pool words, hence asm.
   The jump-table halfwords are written as the instructions that encode them. */
asm void *OS_GetInitArenaHi(u32 id) {
    push {r3, lr}
    cmp r0, #6
    bhi @ret0
    add r0, r0, r0
    add r0, pc
    ldrh r0, [r0, #6]
    lsl r0, r0, #0x10
    asr r0, r0, #0x10
    add pc, r0
    lsl r4, r1, #0
    lsl r0, r5, #1
    lsl r0, r2, #0
    lsl r2, r6, #0
    lsl r0, r7, #0
    lsl r0, r4, #1
    lsl r4, r4, #1
    ldr r0, =0x023e0000
    pop {r3, pc}
    ldr r0, =OSi_Initialized
    ldr r0, [r0, #4]
    cmp r0, #0
    bne @1
    mov r0, #0
    pop {r3, pc}
@1:
    bl OS_GetConsoleType
    mov r1, #0xf
    and r0, r1
    cmp r0, #1
    bne @2
    mov r0, #0
    pop {r3, pc}
@2:
    mov r0, #0x27
    lsl r0, r0, #0x14
    pop {r3, pc}
    mov r0, #2
    lsl r0, r0, #0x18
    pop {r3, pc}
    mov r1, #0xfe
    ldr r0, =OS_IRQTable
    lsl r1, r1, #6
    add r2, r0, r1
    ldr r1, =0x800
    sub r2, r2, r1
    ldr r1, =0x0
    cmp r1, #0
    bne @3
    ldr r1, =0x027e01a0
    cmp r0, r1
    bhs @end
    add r0, r1, #0
    pop {r3, pc}
@3:
    bge @4
    ldr r0, =0x027e01a0
    sub r0, r0, r1
    pop {r3, pc}
@4:
    sub r0, r2, r1
    pop {r3, pc}
    ldr r0, =0x02fff680
    pop {r3, pc}
    ldr r0, =0x037f8000
    pop {r3, pc}
@ret0:
    mov r0, #0
@end:
    pop {r3, pc}
}

void *OS_GetInitArenaLo(u32 id) {
    switch (id) {
    case 0:
        return (void *)0x0212ce60;
    case 2:
        if (!(*(UnkStruct_0212997c *)OSi_Initialized).mainExInitialized) {
            return 0;
        }
        if ((((u32 (*)(void))OS_GetConsoleType)() & 0xf) == 1) {
            return 0;
        }
        return (void *)0x023e0000;
    case 3:
        return (void *)0x01ffffa0;
    case 4:
        return (void *)0x027e01a0;
    case 5:
        return (void *)0x02fff000;
    case 6:
        return (void *)0x037f8000;
    default:
        return 0;
    }
}

void OS_SetArenaHi(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffdc4) = p1;
}

void OS_SetArenaLo(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffda0) = p1;
}

#pragma thumb reset

